#include "overlays/1067-00/sprite_grid_effect.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/cell_drift_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "include_asm.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "main/object.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_random.h"
#include "main/utility.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/player_actor.h"

FieldPrecipitationGrid::~FieldPrecipitationGrid()
{
}

/**
 * @brief Report the cell features the emitters may fill in.
 * @return The mask 0x3.
 */
u32 FieldPrecipitationBatch::feature_mask()
{
    return 0x3;
}

/**
 * @brief Restart the row cursor and take the sprite scale from an image model.
 * @param source Image model whose scale is copied.
 */
void FieldPrecipitationGrid::reset_cursor(const FieldScaledImageModel* source)
{
    cursor = 0;
    sprite_scale = source->sprite_scale;
}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always 2500.
 */
float FieldPrecipitationBatch::bounds_padding()
{
    return FIELD_PARTICLE_BOUNDS_PADDING;
}

/**
 * @brief Report whether the cells changed since the last pass.
 * @return Always true.
 */
bool FieldPrecipitationBatch::cells_changed()
{
    return true;
}

/**
 * @brief Reallocate the cells and the bit set for a new size, on the default heap.
 * @param rows Bit count.
 * @param columns Cells per row; one extra row of cells is allocated.
 */
void FieldPrecipitationGrid::resize(s32 rows, s32 columns)
{
    cells = 0;
    sub_elements = 0;
    void* heap = resident_exchange_allocation_heap(0);
    delete[] cell_storage;
    cell_storage = 0;
    cell_storage = new (0) FieldPrecipitationCell[rows * columns + columns];

    if (cell_storage == 0)
    {
        resident_exchange_allocation_heap(heap);
        return;
    }

    delete live_cells;
    live_cells = 0;

    if (g_field_allocation_heap != 0)
    {
        resident_exchange_allocation_heap(g_field_allocation_heap);
        live_cells = new (0) FieldGridBitset(rows);
    }
    else
    {
        live_cells = new (0) FieldGridBitset(rows);

        if (live_cells == 0)
        {
            resident_exchange_allocation_heap(heap);
            delete cells;
            cells = 0;
            return;
        }
    }

    resident_exchange_allocation_heap(heap);

    if (cell_storage != 0)
    {
        cells = cell_storage + 1;
    }

    sub_elements = 0;
    sub_element_storage = 0;
    cell_count = rows;
    this->columns = columns;
    live_cells->clear();
}

/** @brief Start with a zero vector and a zero scalar. */
FieldPrecipitationCell::FieldPrecipitationCell()
{
    floor = 0.0f;
    velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

FieldPrecipitationCell::~FieldPrecipitationCell()
{
}

/**
 * @brief Move the live cells by their velocity, copy them into an output batch with the column offsets applied,
 *        grow the vf26/vf27 bounds and retire cells whose time runs out above their height limit.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records, one per column.
 * @return Entries used.
 */
s32 FieldPrecipitationGrid::fill_batch(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;
    float frame = g_frame_seconds;
    FieldVec4A step;
    step.w = 60.0f * frame;
    // TODO: Named constants in this order are the only shape I found that gives the target's float registers.
    float zero = 0.0f;
    float decay = 2.0f * frame;
    float offset = 500.0f;
    float first_rise = 125.0f;
    float third_rise = 50.0f;
    float second_rise = 75.0f;
    vu0_load_drift_step(&step);

    while (processed < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldPrecipitationCell* cell = &cells[cursor];
        FieldVec4A* position = &cell->position;
        FieldVec4A* velocity = &cell->velocity;
        vu0_load_cell_motion(position, velocity);
        FieldVec4A* colour = &cell->color;
        record->colour.set(*colour);
        float life = cell->life;
        record->colour.w = sprite_scale * life;
        vu0_scale_cell_velocity();
        record->size.y = record->size.z = cell->size;
        vu0_move_cell();
        *(u32*)&record->size.w = cell->variant & 0xFF;
        vu0_store_vf1_twice(position, &record->position);
        record->size.x = velocity->w;
        vu0_extend_bounds_vf1();

        for (s32 i = 1; i < columns; i++)
        {
            record[i].position = record[0].position;
            record[i].colour = record[0].colour;
            record[i].size = record[0].size;
            FieldParticleOutput* copy = &record[i];

            switch (i)
            {
            case 1:
                copy->position.x -= offset;
                copy->position.y += first_rise;
                break;

            case 2:
                copy->position.z -= offset;
                copy->position.y += second_rise;
                break;

            case 3:
                copy->position.x -= offset;
                copy->position.y += third_rise;
                copy->position.z -= offset;
                break;
            }

            if (columns - 1 == i)
            {
                vu0_load_vf1(&record[i]);
                vu0_extend_bounds_vf1();
            }
        }

        float limit = cell->floor;

        if (cell->position.y > limit)
        {
            cell->life -= decay;

            if (cell->life <= zero)
            {
                live_cells->reset(cursor);
            }
        }

        processed += columns;
        record += columns;
        cursor++;
    }

    return processed;
}

/**
 * @brief Leave the callback's buffer unchanged.
 * @param count Number of entries supplied by the caller.
 * @param buffer Scratch buffer supplied by the caller.
 * @param flag Callback option flag.
 */
void FieldPrecipitationBatch::skip_second_stream(s32 count, void* buffer, bool flag)
{
}

/** @brief Subtract b's x, y and z from v in place. */
static inline FieldVec4B field_subtract(FieldVec4B& v, const FieldVec4A& b)
{
    v.x -= b.x;
    v.y -= b.y;
    v.z -= b.z;
    return v;
}

/** @brief Subtract b's x, y and z from v in place. */
static inline FieldVec4B operator-=(FieldVec4B& v, const FieldVec4A& b)
{
    field_subtract(v, b);
    return v;
}

/** @brief Step the effect: move its cells about with random spread and claim grid cells for them. */
void FieldPrecipitationEffect::emit_step()
{
    s32 count = spawn_count;

    if (count == 0)
    {
        return;
    }

    if (start_delay > 0.0f)
    {
        start_delay -= g_frame_ticks;
        return;
    }

    if (ramp_and_wind.y < ramp_and_wind.x)
    {
        ramp_and_wind.y += g_frame_ticks;

        if (ramp_and_wind.y > ramp_and_wind.x)
        {
            ramp_and_wind.y = ramp_and_wind.x;
        }

        count = spawn_count * ramp_and_wind.y / ramp_and_wind.x;
    }
    else
    {
        // TODO: count already holds this; the dead store is what keeps the target's branch over this arm.
        count = spawn_count;
    }

    count /= 2;

    if (count == 0)
    {
        count = 1;
    }

    FieldCamera* owner = g_field_context_ref->context->camera;
    FieldLoader* loader = g_field_context_ref->context->loader;
    FieldCameraMotion* eye = &owner->motion;
    FieldTransformMotion* focus = &owner->focus;
    FieldPrecipitationCell* cell = 0;
    float drift_x = 100.0f * (-ramp_and_wind.w * lib_cosine_degree9(wind_heading));
    float drift_z = 100.0f * (-ramp_and_wind.w * lib_sine_degree9(wind_heading));
    float pitch;

    if (!use_fixed_centre)
    {
        const FieldVec4A* focus_position = &focus->current_position;
        FieldDelta delta;
        delta = field_delta(eye->current_position, *focus_position);
        float distance = ee_sqrt_in_place(delta.x * delta.x + delta.z * delta.z);

        if (distance > 0.01f || distance < -0.01f)
        {
            pitch = atanf(delta.y / distance);
        }
        else
        {
            pitch = 0.0f;
        }

        pitch = ee_abs(pitch);
    }

    FieldVec4B offset(g_field_context_ref->context->player->displacement);
    offset *= 400.0f;
    offset.y = 0.0f;
    // TODO: The target keeps height_at's area loop as dead code reading a null point; a null argument is the only way
    // I found to get it.
    float floor = static_cast<FieldPrecipitationGrid*>(particle_grid)->height_at(0);

    for (s32 i = 0; i < count; i++)
    {
        FieldVec4A position;

        if (use_fixed_centre)
        {
            position = fixed_centre;
            position.w = 1.0f;
            const FieldVec4A& eye_position = eye->current_position;
            position.y = eye_position.y - 250.0f + resident_random_range(-250, 250);
            position.x += drift_x + resident_random_range(-fixed_centre.w, fixed_centre.w);
            position.z += drift_z + resident_random_range(-fixed_centre.w, fixed_centre.w);
        }
        else
        {
            position = focus->current_position;
            const FieldVec4A& eye_position = eye->current_position;
            position.y = eye_position.y - 250.0f + resident_random_range(-250, 250);
            position.x += drift_x + resident_random_range(-3500, 3500);
            position.z += drift_z + resident_random_range(-3500, 3500);

            if (pitch < 0.25)
            {
                const FieldVec4A* focus_position = &focus->current_position;
                FieldDelta spread = field_delta(position, *focus_position);
                float drop = 0.5f * field_length(spread);
                position.y -= drop;
            }

            reinterpret_cast<FieldVec4B&>(position) += offset;
        }

        cell = 0;
        s32 value = 0;

        if (image_model->claim_cell(reinterpret_cast<LibVector4*>(&position), reinterpret_cast<LibCommonGridCell**>(&cell), &value) != -1)
        {
            FieldGridFrameMotion* motion = &static_cast<FieldGridFrameMotion&>(*cell);
            float frame_seconds = 1.0f / 60.0f;
            FieldGridFrameState* frame = &motion->frame;
            *reinterpret_cast<FieldQword*>(frame) = 0;
            FieldGridFrameRecord* records = image_model->image ? reinterpret_cast<FieldGridFrameRecord*>(image_model->image->pixels) : 0;
            frame->remaining_time = frame_seconds * records->duration_frames;

            const FieldVec4A* viewer = &eye->current_position;
            reinterpret_cast<FieldVec4B&>(position) -= *viewer;

            if (field_vector_length(position) < 1000.0f)
            {
                reinterpret_cast<FieldVec4B&>(cell->color) = FieldVec4A(205.0f, 205.0f, 255.0f, 128.0f);
            }
            else
            {
                reinterpret_cast<FieldVec4B&>(cell->color) = FieldVec4A(155.0f, 155.0f, 205.0f, 108.0f);
            }

            if (land_on_ground)
            {
                position.y = floor;
                float ground = loader->lowest_ground_height(&position);

                if (ground < floor)
                {
                    cell->floor = ground;
                }
                else
                {
                    cell->floor = floor;
                }
            }
            else
            {
                cell->floor = floor;
            }

            float velocity_x = ramp_and_wind.w * lib_cosine_degree9(wind_heading + field_random_spread(10) / 40.0f);
            float velocity_z = ramp_and_wind.w * lib_sine_degree9(wind_heading + field_random_spread(10) / 40.0f);
            FieldPrecipitationCell* claimed = cell;
            claimed->velocity.x = velocity_x;
            claimed->velocity.y = 6.0f;
            claimed->velocity.z = velocity_z;
            claimed->velocity.w = 3.1415927f * field_random_spread(2);
            claimed->size = 0.4f + field_random_spread(20) / 10.0f;
            claimed->variant = field_random_spread(3);
            claimed->life = 1.0f;
        }
    }
}

/** @brief Create the linked objects once the field has a current object, then run the queued steps after the delay. */
void FieldPrecipitationEffect::update()
{
    if (!model_created)
    {
        if (g_field_context_ref->context->loader->current_object)
        {
            create_model();
            model_created = 1;
        }
    }
    else
    {
        if (prewarm_pending)
        {
            if (ramp_and_wind.z > 0.0f)
            {
                ramp_and_wind.z -= g_frame_ticks;
                return;
            }

            if (image_model != 0)
            {
                image_model->update_transform_matrix();
            }

            for (s32 i = 0; i < GRID_EFFECT_EXTRA_MODEL_COUNT; i++)
            {
                if (extra_models[i] != 0)
                {
                    extra_models[i]->update_transform_matrix();
                }
            }

            lib_renderer_update_lights(static_cast<LibRenderer*>(g_renderer));

            for (s32 step = 0; step < prewarm_step_count(); step++)
            {
                emit_step();

                if (image_model != 0 && !(image_model->draw_flags & LIB_DRAW_CULLED))
                {
                    image_model->update();
                }

                for (s32 j = 0; j < GRID_EFFECT_EXTRA_MODEL_COUNT; j++)
                {
                    if (extra_models[j] != 0 && !(extra_models[j]->draw_flags & LIB_DRAW_CULLED))
                    {
                        extra_models[j]->update();
                    }
                }
            }

            prewarm_pending = 0;
        }

        emit_step();
    }
}

/**
 * @brief Report the fixed value.
 * @return Always 240.
 */
s32 FieldPrecipitationEffect::prewarm_step_count()
{
    return 240;
}

/**
 * @brief Set up the linked image model: primitive scaled by primitive_scale (its sign picks the mode), fog on, flags and
 *        FISP image 0.
 * @param target Linked image model.
 */
void FieldPrecipitationEffect::setup_model(LibImageModel* target)
{
    target->set_primitive(3, !(primitive_scale < 0.0f), 1, primitive_scale);
    target->set_fog_enabled(1);
    target->pauses_when_culled = 0;
    target->culled_grace_time = 0.0f;
    target->blend_bucket = 1;
    target->bounds_padding = 1.0f;

    void* data = g_field_context_ref->context->archives->find_entry_data(LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), 0);
    }
}

/**
 * @brief Recreate the two halo models at doubling scales and the main model, each on the grid and in the renderer.
 * @return The main model.
 */
LibImageModel* FieldPrecipitationEffect::create_model()
{
    void* heap = resident_exchange_allocation_heap(0);
    create_grid();
    float scale = 32.0f;

    for (s32 i = 0; i < GRID_EFFECT_EXTRA_MODEL_COUNT; i++)
    {
        if (extra_models[i])
        {
            lib_object_detach_owner(extra_models[i]);
            extra_models[i]->destroy();
            extra_models[i] = 0;
        }

        extra_models[i] = new (0) FieldScaledImageModel;
        lib_image_model_hold(extra_models[i], reinterpret_cast<LibGridBase*>(particle_grid));
        static_cast<FieldScaledImageModel*>(extra_models[i])->sprite_scale = scale;

        if (i == 0)
        {
            extra_models[i]->unkac0 = 0.4f;
        }
        else
        {
            extra_models[i]->unkac0 = 0.3f;
        }

        static_cast<LibRenderer*>(g_renderer)->append_node(extra_models[i], -1);
        setup_model(extra_models[i]);
        scale *= 2.0f;
    }

    if (image_model)
    {
        image_model->destroy();
        image_model = 0;
    }

    FieldScaledImageModel* model = new (0) FieldScaledImageModel;
    lib_image_model_hold(model, reinterpret_cast<LibGridBase*>(particle_grid));
    model->sprite_scale = 128.0f;
    model->unkac0 = 0.3f;
    static_cast<LibRenderer*>(g_renderer)->append_node(model, -1);
    setup_model(model);
    image_model = model;
    resident_exchange_allocation_heap(heap);
    return image_model;
}

/** @brief Create the grid, sized from the count, and give it the effect's size. */
void FieldPrecipitationEffect::create_grid()
{
    FieldPrecipitationGrid* grid = new (0) FieldPrecipitationGrid;
    grid->resize(spawn_count * 75, 2);
    grid->default_height = floor_height;
    particle_grid = grid;
}

FieldScaledImageModel::~FieldScaledImageModel()
{
}

// TODO: The game keeps its own copies of these Lib model handlers here, next to the first derived model.
s32 LibImageModel::get_default_list_kind()
{
    return 7;
}

void* LibImageModel::resolve_offset(const u32* offset)
{
    return 0;
}

void* LibImageModel::get_data()
{
    if (image != 0)
    {
        return &record;
    }

    return 0;
}

/** @brief Release both extra image models, then destroy the object. */
FieldPrecipitationEffect::~FieldPrecipitationEffect()
{
    for (s32 i = 0; i < GRID_EFFECT_EXTRA_MODEL_COUNT; i++)
    {
        if (extra_models[i] != 0)
        {
            lib_image_model_release(extra_models[i]);

            if (extra_models[i] != 0)
            {
                lib_object_detach_owner(extra_models[i]);
                extra_models[i]->destroy();
                extra_models[i] = 0;
            }
        }
    }
}

/** @brief Release both extra image models, the linked image model and any unborrowed grid. */
void FieldPrecipitationEffect::release_model_and_grid()
{
    for (s32 i = 0; i < GRID_EFFECT_EXTRA_MODEL_COUNT; i++)
    {
        if (extra_models[i] != 0)
        {
            lib_image_model_release(extra_models[i]);
        }

        if (extra_models[i] != 0)
        {
            extra_models[i]->destroy();
            extra_models[i] = 0;
        }
    }

    if (image_model != 0)
    {
        lib_image_model_release(image_model);

        if (image_model != 0)
        {
            image_model->destroy();
            image_model = 0;
        }
    }

    if (particle_grid != 0 && particle_grid->borrowed == 0)
    {
        delete particle_grid;
        particle_grid = 0;
    }
}

/**
 * @brief Set or clear bit 0 of the draw flags of every linked image model.
 * @param enabled Nonzero to set the flag.
 */
void FieldPrecipitationEffect::set_hidden(s32 enabled)
{
    s32 i;

    if (image_model != 0)
    {
        if (enabled)
        {
            image_model->draw_flags |= 1;
        }
        else
        {
            image_model->draw_flags = image_model->draw_flags & ~1;
        }
    }

    for (i = 0; i < GRID_EFFECT_EXTRA_MODEL_COUNT; i++)
    {
        if (extra_models[i] != 0)
        {
            if (enabled)
            {
                extra_models[i]->draw_flags |= 1;
            }
            else
            {
                extra_models[i]->draw_flags = extra_models[i]->draw_flags & ~1;
            }
        }
    }
}

/**
 * @brief Advance the active cells' frame vectors and playback state into an output batch.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records, each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
 */
void FieldAnimatedPrecipitationBatch::advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector)
{
    if (frame_header == 0)
    {
        return;
    }

    FieldGridOutputRecord* record = static_cast<FieldGridOutputRecord*>(output);
    s32 columns = this->columns;
    s32 index = cursor;
    s32 cells = cell_count;
    u64* words = live_cells->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word = words[word_index++];

    if (skip_frame_playback != 0)
    {
        s32 consumed = 0;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &this->cells[index];
                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&this->cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &this->cells[index];

                if (sub_elements != 0)
                {
                    FieldGridFrameVector* previous = &sub_elements[index * (columns - 1)].frame_vector;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = 0;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&this->cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
    else
    {
        s32 consumed = 0;
        s32 frame_count = frame_header->frame_count;
        s32 loop_mode = frame_header->loop_mode;
        float frame_seconds = 1.0f / 60.0f;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &this->cells[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&this->cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cells)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &this->cells[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;

                if (sub_elements != 0)
                {
                    FieldGridFrameVector* previous = &sub_elements[index * (columns - 1)].frame_vector;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = frame_index;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&this->cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
}

/**
 * @brief Bind the frame header and records, playing the frames unless the header holds a single frame.
 * @param header Frame header to bind.
 * @param records Frame records to bind.
 */
void FieldAnimatedPrecipitationBatch::bind_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
{
    frame_header = header;
    frame_records = records;

    if (frame_header->frame_count == 1)
    {
        skip_frame_playback = 1;
    }
    else
    {
        skip_frame_playback = 0;
    }
}

/**
 * @brief Report the value handed back with a claimed cell.
 * @return Always zero.
 */
s32 FieldPrecipitationBatch::cell_value()
{
    return 0;
}

/**
 * @brief Do nothing when an image model finishes a draw pass.
 */
void FieldPrecipitationCellArray::finish_pass()
{
}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always 100.
 */
float FieldPrecipitationCellArray::batch_bounds_padding()
{
    return FIELD_PARTICLE_BATCH_BOUNDS_PADDING;
}

/**
 * @brief Ignore a particle size; the bounds padding is fixed.
 * @param value Particle size; unused.
 */
void FieldPrecipitationCellArray::set_particle_size(float value)
{
}

/**
 * @brief Take a frame header and records without keeping them.
 * @param header Resource header supplied by the caller.
 * @param records Resource records supplied by the caller.
 */
void FieldPrecipitationBatch::ignore_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
{
}

/**
 * @brief Ignore a trail colour mode; these cells draw no trails.
 * @param value Trail colour mode; unused.
 */
void FieldPrecipitationCellArray::set_trail_color_mode(u8 value)
{
}

/**
 * @brief Ignore a trail alpha step; these cells draw no trails.
 * @param value Alpha step; unused.
 */
void FieldPrecipitationCellArray::set_trail_alpha_step(float value)
{
}

/**
 * @brief Ignore a trail spacing; these cells draw no trails.
 * @param value Trail spacing; unused.
 */
void FieldPrecipitationCellArray::set_trail_spacing(float value)
{
}

/**
 * @brief Ignore a primary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldPrecipitationCellArray::set_primary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no primary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldPrecipitationCellArray::get_primary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a primary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldPrecipitationCellArray::set_primary_emission_count(u8 value)
{
}

/**
 * @brief Ignore primary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldPrecipitationCellArray::set_primary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a secondary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldPrecipitationCellArray::set_secondary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no secondary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldPrecipitationCellArray::get_secondary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a secondary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldPrecipitationCellArray::set_secondary_emission_count(u8 value)
{
}

/**
 * @brief Ignore a secondary emission interval; this grid emits nothing.
 * @param value Interval in seconds; unused.
 */
void FieldPrecipitationCellArray::set_secondary_emission_interval(float value)
{
}

/**
 * @brief Ignore a secondary emission offset scale; this grid emits nothing.
 * @param value Offset scale; unused.
 */
void FieldPrecipitationCellArray::set_secondary_emission_scale(float value)
{
}

/**
 * @brief Ignore secondary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldPrecipitationCellArray::set_secondary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a light list; this grid keeps none.
 * @param value Light list; unused.
 */
void FieldPrecipitationCellArray::set_lights(FieldGridLightList* value)
{
}

/**
 * @brief Report that the grid keeps no light list.
 * @return Always null.
 */
FieldGridLightList* FieldPrecipitationCellArray::get_lights()
{
    return 0;
}

/**
 * @brief Ignore a collider list; this grid keeps none.
 * @param value Collider list; unused.
 */
void FieldPrecipitationCellArray::set_colliders(FieldGridColliderList* value)
{
}

/**
 * @brief Report that the grid keeps no collider list.
 * @return Always null.
 */
FieldGridColliderList* FieldPrecipitationCellArray::get_colliders()
{
    return 0;
}

/**
 * @brief Ignore an emission value; this grid emits nothing.
 * @param value Emission value; unused.
 */
void FieldPrecipitationCellArray::set_emission_value(float value)
{
}

/**
 * @brief Report the emission value of a grid that emits nothing.
 * @return Always zero.
 */
float FieldPrecipitationCellArray::get_emission_value()
{
    return 0.0f;
}

/**
 * @brief Ignore a request to step a secondary row out from its cell.
 * @param cell Cell; unused.
 * @param row First secondary element; unused.
 * @param index Size flag; unused.
 * @param position_step Position step; unused.
 * @param angle_pair Starting angles; unused.
 * @param axis_radii Axis radii; unused.
 * @param angle_step Angle step; unused.
 * @param radius_step Radius step; unused.
 */
void FieldPrecipitationCellArray::position_secondary_row(void* cell, FieldGridSubElement* row, s32 index,
                                                         const FieldVector4* position_step,
                                                         const FieldVector4* angle_pair,
                                                         const FieldVector4* axis_radii,
                                                         const FieldVector4* angle_step,
                                                         const FieldVector4* radius_step)
{
}

/**
 * @brief Ignore a request to fill a secondary row from its cell.
 * @param cell Cell; unused.
 * @param row First secondary element; unused.
 * @param index Unused.
 * @param source Vector to copy; unused.
 */
void FieldPrecipitationCellArray::fill_secondary_row(void* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source)
{
}

/**
 * @brief Report the trail colour mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldPrecipitationCellArray::get_trail_color_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail mode; these cells draw no trails.
 * @param value Trail mode; unused.
 */
void FieldPrecipitationCellArray::set_trail_mode(u8 value)
{
}

/**
 * @brief Report the trail mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldPrecipitationCellArray::get_trail_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail scale; these cells draw no trails.
 * @param value Trail scale; unused.
 */
void FieldPrecipitationCellArray::set_trail_scale(float value)
{
}

/**
 * @brief Report the trail scale of a grid without trails.
 * @return Always zero.
 */
float FieldPrecipitationCellArray::get_trail_scale()
{
    return 0.0f;
}

/**
 * @brief Do nothing when the image model clears its image.
 */
void FieldPrecipitationBatch::on_image_cleared()
{
}

/** @brief Start with no storage. */
FieldPrecipitationCellArray::FieldPrecipitationCellArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

/**
 * @brief Return a cell.
 * @param index Cell index.
 * @return The cell.
 */
FieldPrecipitationCell* FieldPrecipitationCellArray::cell(s32 index)
{
    return &cells[index];
}

/**
 * @brief Return a secondary element of a cell.
 * @param row Cell index.
 * @param column Secondary element index within the cell.
 * @return The element.
 */
FieldGridSubElementData* FieldPrecipitationCellArray::sub_element_at(s32 row, s32 column)
{
    return &sub_elements[row * (columns - 1) + column];
}

/**
 * @brief Return the bit set of live cells.
 * @return The bit set.
 */
FieldGridBitset* FieldPrecipitationCellArray::get_live_cells()
{
    return live_cells;
}

/**
 * @brief Report the cell count.
 * @return The row count.
 */
s32 FieldPrecipitationCellArray::get_cell_count()
{
    return cell_count;
}

/**
 * @brief Report the column count: secondary elements per cell plus one.
 * @return The column count.
 */
s32 FieldPrecipitationCellArray::get_columns()
{
    return columns;
}

/**
 * @brief Report the cell features the emitters may fill in.
 * @return The mask 0x20.
 */
u32 FieldPrecipitationCellArray::feature_mask()
{
    return 0x20;
}

/**
 * @brief Report whether the cells are allocated.
 * @return True once the grid has cells.
 */
bool FieldPrecipitationCellArray::has_storage()
{
    return cells != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param other Grid whose size is copied.
 */
void FieldPrecipitationCellArray::copy_settings(const FieldPrecipitationCellArray* other)
{
    cell_count = other->cell_count;
    columns = other->columns;
    resize(cell_count, columns);
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void FieldPrecipitationCellArray::resize(s32 rows, s32 columns)
{
    cells = 0;
    sub_elements = 0;
    delete[] cell_storage;
    cell_storage = new (0) FieldPrecipitationCell[rows + 2];

    if (cell_storage == 0)
    {
        return;
    }

    delete live_cells;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        live_cells = new (0) FieldGridBitset(rows);

        if (live_cells == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (live_cells->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete live_cells;
            live_cells = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        live_cells = new (0) FieldGridBitset(rows);

        if (live_cells == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            return;
        }

        if (live_cells->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete live_cells;
            live_cells = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] sub_element_storage;
        sub_element_storage = new (0) FieldGridSubElement[rows * (columns - 1) + 2];

        if (sub_element_storage == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete live_cells;
            live_cells = 0;
            return;
        }
    }
    else
    {
        delete[] sub_element_storage;
        sub_element_storage = 0;
    }

    if (cell_storage != 0)
    {
        cells = cell_storage + 1;
    }

    if (sub_element_storage != 0)
    {
        sub_elements = (FieldGridSubElementData*)(sub_element_storage + 1);
    }

    cell_count = rows;
    this->columns = columns;
    live_cells->clear();
}

FieldPrecipitationCellArray::~FieldPrecipitationCellArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always one.
 */
float FieldPrecipitationCellArray::bounds_padding()
{
    return 1.0f;
}
