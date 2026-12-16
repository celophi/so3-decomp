#include "include_asm.h"
#include "overlays/1067-00/fountain_effect.h"
#include "overlays/1067-00/particle_effects.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "overlays/lib/camera_context.h"
#include "overlays/lib/heap_probe.h"
#include "main/utility.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "ee.h"
#include "overlays/1067-00/field_random.h"

struct FieldInputMode2C29D0
{
    u8 pad[0x2C];
    u8* input;
    u32 unk30;
    u8 mode;
};

struct FieldCollection
{
    u8 pad00[0xC];
    s32 unk0C;
    s32 unk10;
    char* unk14;
    u8 pad18[4];
    s32 unk1C;
    char* unk20;
};

/** @brief Destroy the object. */
FieldClass15A300::~FieldClass15A300()
{
}

extern "C" int func_002C2000(void* object)
{
    return 3;
}

extern "C" void func_002C2010(FieldWord28* object)
{
    object->value = 0;
}

extern "C" float func_002C2020(void* object)
{
    return 2500.0f;
}

extern "C" int func_002C2040(void* object)
{
    return 1;
}

/** The fields FieldClass15A300's pass reads from each 0xA0-byte FieldClass15A5B0 cell. */
struct FieldFadingCell15A300
{
    u8 unk00[0x10];
    FieldVec4B position;
    FieldVec4A colour;
    u8 unk30[0x30];
    float size;
    float growth;
    float delay;
    float alpha;
    float fade;
    u8 unk74[0xC];
    FieldVec4B velocity;
    FieldVec4B acceleration;
};

/**
 * @brief Count a cell's delay down, then fade it out.
 * @param cell Cell to advance.
 * @return True once the cell is fully transparent.
 */
static inline bool fade_cell(FieldFadingCell15A300* cell)
{
    bool retire = false;

    if (cell->delay > 0.0f)
    {
        float ticks = g_frame_ticks;
        cell->delay -= ticks;
    }
    else
    {
        float ticks = g_frame_ticks;
        cell->alpha -= cell->fade * ticks;

        if (cell->alpha <= 0.0f)
        {
            cell->alpha = 0.0f;
            retire = true;
        }

        cell->colour.w = cell->alpha;
    }

    return retire;
}

/**
 * @brief Move and grow the live cells, copy them into the output, grow the vf26/vf27 bounds, and once their delay runs
 *        out fade them and retire the transparent ones.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records.
 * @return Entries used.
 */
s32 FieldClass15A300::func_slot18(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;

    while (processed < capacity && unk28 < unk0C)
    {
        if (!unk1C->test(unk28))
        {
            unk28++;
            continue;
        }

        FieldFadingCell15A300* cell = reinterpret_cast<FieldFadingCell15A300*>(unk14 + unk28 * 160);
        vu0_add_scaled_xyz(&cell->velocity, &cell->acceleration, &cell->velocity, g_frame_seconds);
        FieldVec4B* origin = &cell->position;
        vu0_add_scaled_xyz(&cell->position, &cell->velocity, origin, g_frame_seconds);
        float ticks = g_frame_ticks;
        cell->size += cell->growth * ticks;
        bool retire = fade_cell(cell);
        FieldVec4B* position = &cell->position;
        record->unk00.set(*position);
        vu0_load_vf1(&record->unk00);
        FieldVec4A* colour = &cell->colour;
        record->unk10.set(*colour);
        record->unk20.x = 0.0f;
        record->unk20.y = record->unk20.z = cell->size;
        record->unk20.w = 0.0f;
        vu0_extend_bounds_vf1();

        if (retire)
        {
            unk1C->reset(unk28);
        }

        processed += unk10;
        record += unk10;
        unk28++;
    }

    return processed;
}

extern "C" void func_002C2240(void* object)
{
}

/**
 * @brief Start a claimed cell moving and fading.
 * @param cell Claimed cell.
 * @param velocity Starting velocity.
 * @param acceleration Acceleration.
 * @param size Starting size.
 * @param growth Size added per tick.
 * @param delay Ticks before the fade starts.
 * @param alpha Starting alpha.
 * @param fade Alpha removed per tick.
 */
static inline void start_fading_cell(FieldFadingCell15A300* cell, const FieldVec4A& velocity, const FieldVec4A& acceleration,
                                     float size, float growth, float delay, float alpha, float fade)
{
    reinterpret_cast<FieldVec4A&>(cell->velocity) = velocity;
    reinterpret_cast<FieldVec4A&>(cell->acceleration) = acceleration;
    cell->size = size;
    cell->growth = growth;
    cell->delay = delay;
    cell->alpha = alpha;
    cell->fade = fade;
    cell->colour.w = cell->alpha;
}

/** @brief Update the base; until the lifetime runs out, claim a cell per interval and send it off in a random direction. */
void FieldClass15A570::update()
{
    FieldClass154EF0::update();

    if (unk20_2)
    {
        if (settings.unk04 <= 0.0f)
        {
            if (!has_set_bits())
            {
                func_001DD7B0();
            }

            return;
        }

        settings.unk04 -= g_frame_ticks;
        unkc0 += g_frame_ticks;

        if (unkc0 < settings.unk00)
        {
            return;
        }

        u32 color = settings.unk28;
        FieldVec4A colour(color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, 128.0f);

        while (unkc0 > 0.0f)
        {
            LibClass174228* claimed;
            s32 index = 0;

            if (unk18->claim_cell(reinterpret_cast<const LibVector4*>(&position), &claimed, &index) != -1)
            {
                reinterpret_cast<FieldFadingCell15A300*>(claimed)->colour = colour;
                float alpha = ((u32)settings.unk28 >> 24) * (0.01f * resident_random_range(90, 110));
                float fade = alpha / settings.unk0c;
                FieldVec4A direction(0.0f, 0.0f, 0.0f, 1.0f);
                float angle = 0.01f * resident_random_range(-314, 314);
                direction.x = lib_cosine_degree9(angle);
                direction.y = 0.01f * (field_random_spread(20) + 90);
                direction.z = lib_sine_degree9(angle);
                func_00433730(&unk30, &direction, &direction);
                func_004CF640(&direction.x);
                FieldVec4A velocity;
                velocity.x = direction.x * settings.unk10;
                velocity.y = direction.y * settings.unk20;
                velocity.z = direction.z * settings.unk10;
                FieldVec4A acceleration;
                acceleration.x = direction.x * settings.unk14;
                acceleration.y = direction.y * settings.unk24;
                acceleration.z = direction.z * settings.unk14;
                start_fading_cell(reinterpret_cast<FieldFadingCell15A300*>(claimed), velocity, acceleration, settings.unk18,
                                  settings.unk1c, settings.unk08, alpha, fade);
            }

            unkc0 -= settings.unk00;
        }
    }
}

/**
 * @brief Set up the linked image model: primitive, fog off, flags, and the FISP image the settings select.
 * @param target Linked image model.
 */
void FieldClass15A570::func_slot1c(LibObject1751A0* target)
{
    target->set_primitive(3, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;

    void* data = func_00201EA0(g_field_context_ref->context->unk2c, LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        u32 image;

        switch ((u8)settings.unk2c)
        {
        case 0:
            image = 1;
            break;
        case 1:
            image = 5;
            break;
        default:
            image = 4;
            break;
        }

        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), image);
    }
}

/** @brief Destroy the object. */
FieldClass15A570::~FieldClass15A570()
{
}

/** @brief Create the grid, sized from the settings and capped at 500 cells. */
void FieldClass15A570::func_slot30()
{
    FieldClass15A300* grid = new (0) FieldClass15A300;

    if (grid)
    {
        s32 count = (settings.unk08 + settings.unk0c) / settings.unk00;

        if (count > 500)
        {
            count = 500;
        }

        grid->resize(count, 1);
        unk1c = grid;
    }
}

extern "C" void func_002C29D0(FieldInputMode2C29D0* state, u8* input, u32 unk30)
{
    state->input = input;
    state->unk30 = unk30;

    if (state->input[0] == 1)
    {
        state->mode = 1;
    }
    else
    {
        state->mode = 0;
    }
}

extern "C" int func_002C2A10(void* object)
{
    return 0;
}

extern "C" void func_002C2A20(void* object)
{
}

extern "C" float func_002C2A30(void* object)
{
    return 100.0f;
}

extern "C" void func_002C2A40(void* object)
{
}

extern "C" void func_002C2A50(void* object)
{
}

extern "C" void func_002C2A60(void* object)
{
}

extern "C" void func_002C2A70(void* object)
{
}

extern "C" void func_002C2A80(void* object)
{
}

extern "C" void func_002C2A90(void* object)
{
}

extern "C" int func_002C2AA0(void* object)
{
    return 0;
}

extern "C" void func_002C2AB0(void* object)
{
}

extern "C" void func_002C2AC0(void* object)
{
}

extern "C" void func_002C2AD0(void* object)
{
}

extern "C" int func_002C2AE0(void* object)
{
    return 0;
}

extern "C" void func_002C2AF0(void* object)
{
}

extern "C" void func_002C2B00(void* object)
{
}

extern "C" void func_002C2B10(void* object)
{
}

extern "C" void func_002C2B20(void* object)
{
}

extern "C" void func_002C2B30(void* object)
{
}

extern "C" int func_002C2B40(void* object)
{
    return 0;
}

extern "C" void func_002C2B50(void* object)
{
}

extern "C" int func_002C2B60(void* object)
{
    return 0;
}

extern "C" void func_002C2B70(void* object)
{
}

extern "C" float func_002C2B80(void* object)
{
    return 0.0f;
}

extern "C" void func_002C2B90(void* object)
{
}

extern "C" void func_002C2BA0(void* object)
{
}

extern "C" int func_002C2BB0(void* object)
{
    return 0;
}

extern "C" void func_002C2BC0(void* object)
{
}

extern "C" int func_002C2BD0(void* object)
{
    return 0;
}

extern "C" void func_002C2BE0(void* object)
{
}

extern "C" float func_002C2BF0(void* object)
{
    return 0.0f;
}

extern "C" void func_002C2C00(void* object)
{
}

/** @brief Clear the links, owner and buffers. */
FieldClass15A5C0::FieldClass15A5C0()
{
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
}

extern "C" char* func_002C2C70(FieldCollection* object, s32 index)
{
    return object->unk14 + index * 160;
}

extern "C" char* func_002C2C90(FieldCollection* object, s32 row, s32 column)
{
    return object->unk20 + (column + row * (object->unk10 - 1)) * 64;
}

extern "C" s32 func_002C2CB0(FieldCollection* object)
{
    return object->unk1C;
}

extern "C" s32 func_002C2CC0(FieldCollection* object)
{
    return object->unk0C;
}

extern "C" s32 func_002C2CD0(FieldCollection* object)
{
    return object->unk10;
}

extern "C" int func_002C2CE0(void* object)
{
    return 32;
}

extern "C" bool func_002C2CF0(FieldCollection* object)
{
    return object->unk14 != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
extern "C" void func_002C2D00(FieldClass15A5C0* object, const FieldClass15A5C0* other)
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
extern "C" void func_002C2D40(FieldClass15A5C0* object, s32 rows, s32 columns)
{
    object->unk14 = 0;
    object->unk20 = 0;
    delete[] object->unk18;
    object->unk18 = new (0) FieldClass15A5B0[rows + 2];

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
        object->unk14 = (u8*)(object->unk18 + 1);
    }

    if (object->unk24 != 0)
    {
        object->unk20 = (u8*)(object->unk24 + 1);
    }

    object->unk0C = rows;
    object->unk10 = columns;
    object->unk1C->clear();
}

/** @brief Construct the empty base. */
FieldClass15A5B0::FieldClass15A5B0()
{
}

/** @brief Destroy the object. */
FieldClass15A5B0::~FieldClass15A5B0()
{
}

/** @brief Free the buffers, then destroy the object. */
FieldClass15A5C0::~FieldClass15A5C0()
{
    delete[] unk18;
    delete unk1C;
    delete[] unk24;
}

/**
 * @brief Advance the active cells' frame vectors and playback state into an output batch.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records, each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
 */
void FieldClass15A4A0::func_002729A0(s32 capacity, void* output, s32 preserve_row_vector)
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

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass15A5B0*>(unk14)[index];
                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&reinterpret_cast<FieldClass15A5B0*>(unk14)[index]);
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

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass15A5B0*>(unk14)[index];

                if (unk20 != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldObject154E60*>(unk20)[index * (columns - 1)].unk30;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = 0;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&reinterpret_cast<FieldClass15A5B0*>(unk14)[index]);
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

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass15A5B0*>(unk14)[index];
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
                ee_prefetch(&reinterpret_cast<FieldClass15A5B0*>(unk14)[index]);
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

                FieldGridFrameMotion* state = &reinterpret_cast<FieldClass15A5B0*>(unk14)[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;

                if (unk20 != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldObject154E60*>(unk20)[index * (columns - 1)].unk30;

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
                ee_prefetch(&reinterpret_cast<FieldClass15A5B0*>(unk14)[index]);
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

extern "C" float func_002C3AC0(void* object)
{
    return 1.0f;
}
