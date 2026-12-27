// Name the debug build gives particleobject.h in this file.
extern const char g_particleobject_h_name[];
#define LIB_PARTICLE_OBJECT_FILE g_particleobject_h_name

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
#include "overlays/lib/vector_inlines.h"
#include "overlays/1070-00/debug_build.h"

extern const char g_snow_particle_cpp_name[];
extern const char g_snow_particle_h_name[];
extern const char g_snow_particle_h_name_2[];

/**
 * @brief Report this actor's default list kind.
 * @return Always 0.
 */
s32 FieldPlayerActor::get_default_list_kind()
{
    return 0;
}

FieldPrecipitationGrid::~FieldPrecipitationGrid()
{
}

/**
 * @brief Start over at the first cell and take the size of the sprites from the model.
 * @param model FieldScaledImageModel that draws the particles.
 */
void FieldPrecipitationGrid::begin_pass(LibTransform* model)
{
    const FieldScaledImageModel* source = static_cast<const FieldScaledImageModel*>(model);
    cursor = 0;
    sprite_scale = source->sprite_scale;
}

/**
 * @brief Reallocate the cells and the bit set for a new size, on the default heap.
 * @param rows Bit count.
 * @param columns Cells per row; one extra row of cells is allocated.
 */
void FieldPrecipitationGrid::resize(s32 rows, s32 columns)
{
    cells = 0;
    trails = 0;
    void* heap = resident_exchange_allocation_heap(0);
    delete[] cell_storage;
    cell_storage = 0;
    cell_storage = new (341, g_snow_particle_cpp_name) FieldPrecipitationCell[rows * columns + columns];

    if (cell_storage == 0)
    {
        resident_exchange_allocation_heap(heap);
        return;
    }

    delete live_cells;
    live_cells = 0;

    if (g_field_allocation_heap != 0)
    {
        void* previous = resident_exchange_allocation_heap(g_field_allocation_heap);
        live_cells = new (350, g_snow_particle_cpp_name) LibGridBitset(rows);

        if (live_cells == 0)
        {
            debug_report_error(353, g_snow_particle_cpp_name, 0xA109, 0, 0, 0, 0);
            delete cells;
            cells = 0;
            return;
        }

        resident_exchange_allocation_heap(previous);
    }
    else
    {
        live_cells = new (360, g_snow_particle_cpp_name) LibGridBitset(rows);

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

    trails = 0;
    trail_storage = 0;
    cell_count = rows;
    this->columns = columns;
    live_cells->clear();
}

/**
 * @brief Move the live cells by their velocity, copy them into an output batch with the column offsets applied,
 *        grow the vf26/vf27 bounds and retire cells whose time runs out above their height limit.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records, one per column.
 * @return Entries used.
 */
s32 FieldPrecipitationGrid::fill_batch(s32 capacity, void* vertices)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(vertices);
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
        FieldVec4B* position = &cell->position;
        FieldVec4A* velocity = &cell->velocity;
        vu0_load_cell_motion(position, velocity);
        FieldVec4A* color = &cell->color;
        record->color.set(*color);
        float life = cell->life;
        record->color.w = sprite_scale * life;
        vu0_scale_cell_velocity();
        record->size.y = record->size.z = cell->size;
        vu0_move_cell();
        *(u32*)&record->size.w = cell->variant & 0xFF;
        vu0_store_vf1_twice(position, &record->position);
        record->size.x = velocity->w;
        vu0_extend_bounds_vf1();

        for (s32 i = 1; i < columns; i++)
        {
            record[i] = record[0];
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
                live_cells->clear_bit(cursor);
            }
        }

        processed += columns;
        record += columns;
        cursor++;
    }

    return processed;
}

/** @brief Step the effect: move its cells about with random spread and claim grid cells for them. */
void FieldPrecipitationEffect::emit_step()
{
    s32 count = spawn_count;

    if (count == 0)
    {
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
        pitch = atanf(delta.y / distance);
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
        LibSpriteMotion* motion = 0;

        if (image_model->claim_cell(reinterpret_cast<LibVector4*>(&position), reinterpret_cast<LibParticleCell**>(&cell), &motion) != -1)
        {
            LibSpriteMotion& sprite = cell->get_sprite();
            float frame_seconds = 1.0f / 60.0f;
            LibSpritePlayback* frame = &sprite.playback;
            *reinterpret_cast<FieldQword*>(frame) = 0;
            LibSpriteFrame* records = image_model->image ? image_model->image->frames : 0;
            frame->remaining_time = frame_seconds * records->duration_frames;

            const FieldVec4B& viewer = reinterpret_cast<const FieldVec4B&>(eye->current_position);
            reinterpret_cast<FieldVec4B&>(position) -= viewer;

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
 * @return The main model, or null when there is no memory for a model.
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

        extra_models[i] = new (25, g_snow_particle_cpp_name) FieldScaledImageModel;

        if (!extra_models[i])
        {
            debug_report_error(28, g_snow_particle_cpp_name, 0xA108, 0, 0, 0, 0);
            return 0;
        }

        lib_image_model_hold(extra_models[i], reinterpret_cast<LibGrid*>(particle_grid));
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

    FieldScaledImageModel* model = new (45, g_snow_particle_cpp_name) FieldScaledImageModel;

    if (!model)
    {
        debug_report_error(48, g_snow_particle_cpp_name, 0xA0A0, 0, 0, 0, 0);
        return 0;
    }

    lib_image_model_hold(model, reinterpret_cast<LibGrid*>(particle_grid));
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
    FieldPrecipitationGrid* grid = new (152, g_snow_particle_h_name_2) FieldPrecipitationGrid;

    if (grid == 0)
    {
        debug_report_error(155, g_snow_particle_h_name, 0xA11A, 0, 0, 0, 0);
        return;
    }

    grid->resize(spawn_count * 300, 3);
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

    if (particle_grid != 0 && particle_grid->user_count == 0)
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
