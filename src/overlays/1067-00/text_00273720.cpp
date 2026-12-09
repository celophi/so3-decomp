#include "overlays/1067-00/text_00273720.h"
#include "overlays/1067-00/cell_drift_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "include_asm.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "main/object.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/text_00257750.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_random.h"
#include "main/utility.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"

extern "C" void func_004D1320(LibRenderer* renderer);

FieldClass154F30::~FieldClass154F30()
{
}

u32 func_002737A0(void* object)
{
    return 0x3;
}

void func_002737B0(FieldClass154F30* object, const FieldFloatSourceAF0* source)
{
    object->unk28 = 0;
    object->unkE4 = source->unkAF0;
}

float func_002737C0(void* object)
{
    return 2500.0f;
}

bool func_002737E0(void* object)
{
    return true;
}

/**
 * @brief Reallocate the cells and the bit set for a new size, on the default heap.
 * @param rows Bit count.
 * @param columns Cells per row; one extra row of cells is allocated.
 */
void FieldClass154F30::resize(s32 rows, s32 columns)
{
    unk14 = 0;
    unk20 = 0;
    void* heap = resident_exchange_allocation_heap(0);
    delete[] unk18;
    unk18 = 0;
    unk18 = new (0) FieldClass1550E8[rows * columns + columns];

    if (unk18 == 0)
    {
        resident_exchange_allocation_heap(heap);
        return;
    }

    delete unk1C;
    unk1C = 0;

    if (g_field_allocation_heap != 0)
    {
        resident_exchange_allocation_heap(g_field_allocation_heap);
        unk1C = new (0) FieldBitset154E80(rows);
    }
    else
    {
        unk1C = new (0) FieldBitset154E80(rows);

        if (unk1C == 0)
        {
            resident_exchange_allocation_heap(heap);
            delete unk14;
            unk14 = 0;
            return;
        }
    }

    resident_exchange_allocation_heap(heap);

    if (unk18 != 0)
    {
        unk14 = unk18 + 1;
    }

    unk20 = 0;
    unk24 = 0;
    unk0C = rows;
    unk10 = columns;
    unk1C->clear();
}

FieldClass1550E8::FieldClass1550E8()
{
    unk70 = 0.0f;
    unk60 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

FieldClass1550E8::~FieldClass1550E8()
{
}

/**
 * @brief Move the live cells by their velocity, copy them into an output batch with the column offsets applied,
 *        grow the vf26/vf27 bounds and retire cells whose time runs out above their height limit.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldCellOutput154F30 records, one per column.
 * @return Entries used.
 */
s32 FieldClass154F30::func_slot18(s32 capacity, void* output)
{
    FieldCellOutput154F30* record = static_cast<FieldCellOutput154F30*>(output);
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

    while (processed < capacity && unk28 < unk0C)
    {
        if (!unk1C->test(unk28))
        {
            unk28++;
            continue;
        }

        FieldClass1550E8* cell = &unk14[unk28];
        FieldVec4A* position = &cell->unk10;
        FieldVec4A* velocity = &cell->unk60;
        vu0_load_cell_motion(position, velocity);
        FieldVec4A* attributes = &cell->unk20;
        record->unk10.set(*attributes);
        float time = cell->unk78;
        record->unk10.w = unkE4 * time;
        vu0_scale_cell_velocity();
        record->unk20.y = record->unk20.z = cell->unk74;
        vu0_move_cell();
        *(u32*)&record->unk20.w = cell->unk7C & 0xFF;
        vu0_store_vf1_twice(position, &record->unk00);
        record->unk20.x = velocity->w;
        vu0_extend_bounds_vf1();

        for (s32 i = 1; i < unk10; i++)
        {
            record[i].unk00 = record[0].unk00;
            record[i].unk10 = record[0].unk10;
            record[i].unk20 = record[0].unk20;
            FieldCellOutput154F30* copy = &record[i];

            switch (i)
            {
            case 1:
                copy->unk00.x -= offset;
                copy->unk00.y += first_rise;
                break;

            case 2:
                copy->unk00.z -= offset;
                copy->unk00.y += second_rise;
                break;

            case 3:
                copy->unk00.x -= offset;
                copy->unk00.y += third_rise;
                copy->unk00.z -= offset;
                break;
            }

            if (unk10 - 1 == i)
            {
                vu0_load_vf1(&record[i]);
                vu0_extend_bounds_vf1();
            }
        }

        float limit = cell->unk70;

        if (cell->unk10.y > limit)
        {
            cell->unk78 -= decay;

            if (cell->unk78 <= zero)
            {
                unk1C->reset(unk28);
            }
        }

        processed += unk10;
        record += unk10;
        unk28++;
    }

    return processed;
}

void func_00273F20(void* object, s32 count, void* buffer, bool flag)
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
void FieldClass1552A0::func_slot20()
{
    s32 count = unk28;

    if (count == 0)
    {
        return;
    }

    if (unk48 > 0.0f)
    {
        unk48 -= g_frame_ticks;
        return;
    }

    if (unk30.y < unk30.x)
    {
        unk30.y += g_frame_ticks;

        if (unk30.y > unk30.x)
        {
            unk30.y = unk30.x;
        }

        count = unk28 * unk30.y / unk30.x;
    }
    else
    {
        // TODO: count already holds this; the dead store is what keeps the target's branch over this arm.
        count = unk28;
    }

    count /= 2;

    if (count == 0)
    {
        count = 1;
    }

    FieldClass152410* owner = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);
    FieldClass153CD0* loader = reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08);
    FieldClass1514D0* eye = &owner->unk30;
    FieldClass151460* focus = &owner->unk250;
    FieldClass1550E8* cell = 0;
    float drift_x = 100.0f * (-unk30.w * lib_cosine_degree9(unk40));
    float drift_z = 100.0f * (-unk30.w * lib_sine_degree9(unk40));
    float pitch;

    if (!unk68_0)
    {
        const FieldVec4A* focus_position = &focus->unk10;
        FieldDelta delta;
        delta = field_delta(eye->unk10, *focus_position);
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

    FieldVec4B offset(static_cast<FieldClass152430*>(g_field_context_ref->context->unk18)->unk180);
    offset *= 400.0f;
    offset.y = 0.0f;
    // TODO: The target keeps height_at's area loop as dead code reading a null point; a null argument is the only way
    // I found to get it.
    float floor = static_cast<FieldClass154F30*>(unk1c)->height_at(0);

    for (s32 i = 0; i < count; i++)
    {
        FieldVec4A position;

        if (unk68_0)
        {
            position = unk50;
            position.w = 1.0f;
            const FieldVec4A& eye_position = eye->unk10;
            position.y = eye_position.y - 250.0f + resident_random_range(-250, 250);
            position.x += drift_x + resident_random_range(-unk50.w, unk50.w);
            position.z += drift_z + resident_random_range(-unk50.w, unk50.w);
        }
        else
        {
            position = focus->unk10;
            const FieldVec4A& eye_position = eye->unk10;
            position.y = eye_position.y - 250.0f + resident_random_range(-250, 250);
            position.x += drift_x + resident_random_range(-3500, 3500);
            position.z += drift_z + resident_random_range(-3500, 3500);

            if (pitch < 0.25)
            {
                const FieldVec4A* focus_position = &focus->unk10;
                FieldDelta spread = field_delta(position, *focus_position);
                float drop = 0.5f * field_length(spread);
                position.y -= drop;
            }

            reinterpret_cast<FieldVec4B&>(position) += offset;
        }

        cell = 0;
        s32 value = 0;

        if (unk18->claim_cell(reinterpret_cast<LibVector4*>(&position), reinterpret_cast<LibClass174228**>(&cell), &value) != -1)
        {
            FieldGridFrameMotion* motion = &static_cast<FieldGridFrameMotion&>(*cell);
            float frame_seconds = 1.0f / 60.0f;
            FieldGridFrameState* frame = &motion->frame;
            *reinterpret_cast<FieldQword*>(frame) = 0;
            FieldResourceRecord273720* records = unk18->image ? reinterpret_cast<FieldResourceRecord273720*>(unk18->image->pixels) : 0;
            frame->remaining_time = frame_seconds * records->duration_frames;

            const FieldVec4A* viewer = &eye->unk10;
            reinterpret_cast<FieldVec4B&>(position) -= *viewer;

            if (field_vector_length(position) < 1000.0f)
            {
                reinterpret_cast<FieldVec4B&>(cell->unk20) = FieldVec4A(205.0f, 205.0f, 255.0f, 128.0f);
            }
            else
            {
                reinterpret_cast<FieldVec4B&>(cell->unk20) = FieldVec4A(155.0f, 155.0f, 205.0f, 108.0f);
            }

            if (unk68_1)
            {
                position.y = floor;
                float ground = func_00258F80(loader, &position);

                if (ground < floor)
                {
                    cell->unk70 = ground;
                }
                else
                {
                    cell->unk70 = floor;
                }
            }
            else
            {
                cell->unk70 = floor;
            }

            float velocity_x = unk30.w * lib_cosine_degree9(unk40 + field_random_spread(10) / 40.0f);
            float velocity_z = unk30.w * lib_sine_degree9(unk40 + field_random_spread(10) / 40.0f);
            FieldClass1550E8* claimed = cell;
            claimed->unk60.x = velocity_x;
            claimed->unk60.y = 6.0f;
            claimed->unk60.z = velocity_z;
            claimed->unk60.w = 3.1415927f * field_random_spread(2);
            claimed->unk74 = 0.4f + field_random_spread(20) / 10.0f;
            claimed->unk7C = field_random_spread(3);
            claimed->unk78 = 1.0f;
        }
    }
}

/** @brief Create the linked objects once the field has a current object, then run the queued steps after the delay. */
void FieldClass1552A0::update()
{
    if (!unk20_2)
    {
        if (g_field_context_ref->context->unk08->current_object)
        {
            func_slot34();
            unk20_2 = 1;
        }
    }
    else
    {
        if (unk20_0)
        {
            if (unk30.z > 0.0f)
            {
                unk30.z -= g_frame_ticks;
                return;
            }

            if (unk18 != 0)
            {
                unk18->update_transform_matrix();
            }

            for (s32 i = 0; i < 2; i++)
            {
                if (unk60[i] != 0)
                {
                    unk60[i]->update_transform_matrix();
                }
            }

            func_004D1320(static_cast<LibRenderer*>(g_renderer));

            for (s32 step = 0; step < func_slot24(); step++)
            {
                func_slot20();

                if (unk18 != 0 && !(unk18->draw_flags & 0x10))
                {
                    unk18->update();
                }

                for (s32 j = 0; j < 2; j++)
                {
                    if (unk60[j] != 0 && !(unk60[j]->draw_flags & 0x10))
                    {
                        unk60[j]->update();
                    }
                }
            }

            unk20_0 = 0;
        }

        func_slot20();
    }
}

/**
 * @brief Report the fixed value.
 * @return Always 240.
 */
s32 FieldClass1552A0::func_slot24()
{
    return 240;
}

/**
 * @brief Set up the linked image model: primitive valued by the sign of unk2c, fog on, flags, and FISP image 0.
 * @param target Linked image model.
 */
void FieldClass1552A0::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(3, !(unk2c < 0.0f), 1, unk2c);
    target->set_fog_enabled(1);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;

    void* data = func_00201EA0(g_field_context_ref->context->unk2c, LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), 0);
    }
}

/**
 * @brief Recreate the two halo models at doubling scales and the main model, each on the grid and in the renderer.
 * @return The main model.
 */
LibObject1751A0* FieldClass1552A0::func_slot34()
{
    void* heap = resident_exchange_allocation_heap(0);
    func_slot30();
    float scale = 32.0f;

    for (s32 i = 0; i < 2; i++)
    {
        if (unk60[i])
        {
            lib_object_detach_owner(unk60[i]);
            unk60[i]->destroy();
            unk60[i] = 0;
        }

        unk60[i] = new (0) FieldClass155000;
        func_0046B480(unk60[i], reinterpret_cast<LibGridBase*>(unk1c));
        static_cast<FieldClass155000*>(unk60[i])->unkaf0 = scale;

        if (i == 0)
        {
            unk60[i]->unkac0 = 0.4f;
        }
        else
        {
            unk60[i]->unkac0 = 0.3f;
        }

        static_cast<LibRenderer*>(g_renderer)->append_node(unk60[i], -1);
        func_slot1c(unk60[i]);
        scale *= 2.0f;
    }

    if (unk18)
    {
        unk18->destroy();
        unk18 = 0;
    }

    FieldClass155000* model = new (0) FieldClass155000;
    func_0046B480(model, reinterpret_cast<LibGridBase*>(unk1c));
    model->unkaf0 = 128.0f;
    model->unkac0 = 0.3f;
    static_cast<LibRenderer*>(g_renderer)->append_node(model, -1);
    func_slot1c(model);
    unk18 = model;
    resident_exchange_allocation_heap(heap);
    return unk18;
}

/** @brief Create the grid, sized from the count, and give it the effect's size. */
void FieldClass1552A0::func_slot30()
{
    FieldClass154F30* grid = new (0) FieldClass154F30;
    grid->resize(unk28 * 75, 2);
    grid->unk38 = unk44;
    unk1c = grid;
}

FieldClass155000::~FieldClass155000()
{
}

// TODO: The game keeps its own copies of these Lib model handlers here, next to the first derived model.
s32 LibObject1751A0::get_default_list_kind()
{
    return 7;
}

void* LibObject1751A0::resolve_offset(const u32* offset)
{
    return 0;
}

void* LibObject1751A0::get_data()
{
    if (image != 0)
    {
        return &record;
    }

    return 0;
}

/** @brief Release both extra image models, then destroy the object. */
FieldClass1552A0::~FieldClass1552A0()
{
    for (s32 i = 0; i < 2; i++)
    {
        if (unk60[i] != 0)
        {
            func_0046B3F0(unk60[i]);

            if (unk60[i] != 0)
            {
                lib_object_detach_owner(unk60[i]);
                unk60[i]->destroy();
                unk60[i] = 0;
            }
        }
    }
}

/** @brief Release both extra image models, the linked image model and any unborrowed grid. */
void FieldClass1552A0::func_slot28()
{
    for (s32 i = 0; i < 2; i++)
    {
        if (unk60[i] != 0)
        {
            func_0046B3F0(unk60[i]);
        }

        if (unk60[i] != 0)
        {
            unk60[i]->destroy();
            unk60[i] = 0;
        }
    }

    if (unk18 != 0)
    {
        func_0046B3F0(unk18);

        if (unk18 != 0)
        {
            unk18->destroy();
            unk18 = 0;
        }
    }

    if (unk1c != 0 && unk1c->unk08 == 0)
    {
        delete unk1c;
        unk1c = 0;
    }
}

/**
 * @brief Set or clear bit 0 of the draw flags of every linked image model.
 * @param enabled Nonzero to set the flag.
 */
void FieldClass1552A0::func_slot3c(s32 enabled)
{
    s32 i;

    if (unk18 != 0)
    {
        if (enabled)
        {
            unk18->draw_flags |= 1;
        }
        else
        {
            unk18->draw_flags = unk18->draw_flags & ~1;
        }
    }

    for (i = 0; i < 2; i++)
    {
        if (unk60[i] != 0)
        {
            if (enabled)
            {
                unk60[i]->draw_flags |= 1;
            }
            else
            {
                unk60[i]->draw_flags = unk60[i]->draw_flags & ~1;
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
void FieldClass1551D0::func_002729A0(s32 capacity, void* output, s32 preserve_row_vector)
{
    if (frame_header == 0)
    {
        return;
    }

    FieldGridOutputRecord* record = static_cast<FieldGridOutputRecord*>(output);
    s32 columns = unk10;
    s32 index = unk28;
    s32 cells = unk0C;
    u64* words = unk1C->unk08;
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

                FieldGridFrameMotion* state = &unk14[index];
                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&unk14[index]);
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

                FieldGridFrameMotion* state = &unk14[index];

                if (unk20 != 0)
                {
                    FieldGridFrameVector* previous = &unk20[index * (columns - 1)].unk30;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = 0;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&unk14[index]);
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

                FieldGridFrameMotion* state = &unk14[index];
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
                ee_prefetch(&unk14[index]);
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

                FieldGridFrameMotion* state = &unk14[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;

                if (unk20 != 0)
                {
                    FieldGridFrameVector* previous = &unk20[index * (columns - 1)].unk30;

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
                ee_prefetch(&unk14[index]);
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

void func_00275AD0(FieldResourceOwner273720* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records)
{
    object->unk2C = header;
    object->unk30 = records;

    if (object->unk2C->frame_count == 1)
    {
        object->unk34 = 1;
    }
    else
    {
        object->unk34 = 0;
    }
}

s32 func_00275B10(void* object)
{
    return 0;
}

void func_00275B20(FieldClass1552E0* object)
{
}

float func_00275B30(FieldClass1552E0* object)
{
    return 100.0f;
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275B40(FieldClass1552E0* object, float value)
{
}

void func_00275B50(void* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records)
{
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275B60(FieldClass1552E0* object, u8 value)
{
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275B70(FieldClass1552E0* object, float value)
{
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275B80(FieldClass1552E0* object, float value)
{
}

void func_00275B90(void* object)
{
}

s32 func_00275BA0(FieldClass1552E0* object)
{
    return 0;
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275BB0(FieldClass1552E0* object, u8 value)
{
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275BC0(FieldClass1552E0* object, u8 value)
{
}

void func_00275BD0(void* object)
{
}

s32 func_00275BE0(FieldClass1552E0* object)
{
    return 0;
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275BF0(FieldClass1552E0* object, u8 value)
{
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275C00(FieldClass1552E0* object, float value)
{
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275C10(FieldClass1552E0* object, float value)
{
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275C20(FieldClass1552E0* object, u8 value)
{
}

void func_00275C30(void* object)
{
}

s32 func_00275C40(void* object)
{
    return 0;
}

void func_00275C50(void* object)
{
}

s32 func_00275C60(void* object)
{
    return 0;
}

void func_00275C70(void* object, float value)
{
}

/**
 * @brief Report the default floating-point value.
 * @param object Callback receiver.
 * @return Always zero.
 */
float func_00275C80(FieldClass1552E0* object)
{
    return 0.0f;
}

void func_00275C90(void* object)
{
}

void func_00275CA0(void* object)
{
}

u8 func_00275CB0(FieldClass1552E0* object)
{
    return 0;
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275CC0(FieldClass1552E0* object, u8 value)
{
}

/**
 * @brief Report the default byte value.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_00275CD0(FieldClass1552E0* object)
{
    return 0;
}

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275CE0(FieldClass1552E0* object, float value)
{
}

/**
 * @brief Report the default floating-point value.
 * @param object Callback receiver.
 * @return Always zero.
 */
float func_00275CF0(FieldClass1552E0* object)
{
    return 0.0f;
}

void func_00275D00(void* object)
{
}

FieldClass1552E0::FieldClass1552E0()
{
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
}

FieldClass1550E8* func_00275D70(FieldClass1552E0* object, s32 index)
{
    return &object->unk14[index];
}

FieldObject154E60* func_00275D80(FieldClass1552E0* object, s32 row, s32 column)
{
    return &object->unk20[row * (object->unk10 - 1) + column];
}

FieldBitset154E80* func_00275DA0(FieldClass1552E0* object)
{
    return object->unk1C;
}

s32 func_00275DB0(FieldClass1552E0* object)
{
    return object->unk0C;
}

s32 func_00275DC0(FieldClass1552E0* object)
{
    return object->unk10;
}

u32 func_00275DD0(FieldClass1552E0* object)
{
    return 0x20;
}

bool func_00275DE0(FieldClass1552E0* object)
{
    return object->unk14 != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00275DF0(FieldClass1552E0* object, const FieldClass1552E0* other)
{
    object->unk0C = other->unk0C;
    object->unk10 = other->unk10;
    object->resize(object->unk0C, object->unk10);
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_00275E30(FieldClass1552E0* object, s32 rows, s32 columns)
{
    object->unk14 = 0;
    object->unk20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass1550E8[rows + 2];

    if (object->unk18 == 0)
    {
        return;
    }

    delete object->unk1C;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        object->unk1C = new (0) FieldBitset154E80(rows);

        if (object->unk1C == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            return;
        }

        if (object->unk1C->unk08 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] object->unk24;
        object->unk24 = new (0) FieldClass154E60[rows * (columns - 1) + 2];

        if (object->unk24 == 0)
        {
            delete[] object->unk18;
            object->unk18 = 0;
            delete object->unk1C;
            object->unk1C = 0;
            return;
        }
    }
    else
    {
        delete[] object->unk24;
        object->unk24 = 0;
    }

    if (object->unk18 != 0)
    {
        object->unk14 = object->unk18 + 1;
    }

    if (object->unk24 != 0)
    {
        object->unk20 = (FieldObject154E60*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

FieldClass1552E0::~FieldClass1552E0()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

float func_00276460(FieldClass1552E0* object)
{
    return 1.0f;
}
