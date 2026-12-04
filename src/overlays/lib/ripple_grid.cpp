#include "include_asm.h"
#include "vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "clamp.h"
#include "overlays/lib/blend_transform.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "main/resident_data.h"
#include "overlays/lib/ripple_grid.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/light_vu0.h"
#include "overlays/lib/memory_card.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/occluder_vu0.h"
#include "overlays/lib/ripple_vu0.h"
#include "overlays/lib/light_random.h"
#include "sdk/main/libkernl_00121940.h"
#include "ee.h"
#include "sdk/main/libmc_0012BB10.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "main/sound_set.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_0013C6D0.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/resource_queue.h"

/** @brief Leave the element uninitialized. */
inline LibClass173490Entry::LibClass173490Entry()
{
}

/**
 * @brief Return the entry's type code.
 * @return 34.
 */
s32 LibClass173490::func_slot14()
{
    return 34;
}

extern "C" {

s32 func_0042DCE0(LibClass173490* entry, const LibVector4* position, s32* cell, float* x, float* y);

/**
 * @brief Multiply the first three components of a vector by another vector's.
 * @param vector Vector to scale.
 * @param scale Per-component factors; w is unused.
 * @return The scaled vector.
 */
static inline FieldVec4B scale_components(const FieldVec4B& vector, const LibVector4& scale)
{
    FieldVec4B result = vector;
    result.x *= scale.x;
    result.y *= scale.y;
    result.z *= scale.z;
    return result;
}

/**
 * @brief Add a vector at a position, spread bilinearly over the four cells around it.
 * @param entry Grid entry.
 * @param position Position to add at.
 * @param amount Vector to add.
 */
void func_0042D9B0(LibClass173490* entry, const LibVector4* position, const LibVector4* amount)
{
    s32 stride = entry->unk30[0] + 2;
    s32 cell;
    float x;
    float y;

    if (func_0042DCE0(entry, position, &cell, &x, &y))
    {
        // TODO: The second cell array holds vectors here; LibClass173490Entry may really be a FieldVec4B.
        FieldVec4B* cells = reinterpret_cast<FieldVec4B*>(entry->unk44);
        float weight;

        weight = (1.0f - x) * (1.0f - y);
        cells[cell] += scale_components(FieldVec4B(weight, weight, weight, weight), *amount);
        weight = x * (1.0f - y);
        cells[cell + 1] += scale_components(FieldVec4B(weight, weight, weight, weight), *amount);
        weight = (1.0f - x) * y;
        cells[cell + stride] += scale_components(FieldVec4B(weight, weight, weight, weight), *amount);
        weight = x * y;
        cells[cell + stride + 1] += scale_components(FieldVec4B(weight, weight, weight, weight), *amount);
    }
}

/**
 * @brief Find the grid cell a position falls in, in the space of the entry's transform, and where in the cell.
 * @param entry Grid entry.
 * @param position Position to look up.
 * @param cell Receives the cell index (one cell of border on every side).
 * @param x Receives the position across the cell, from 0 to 1.
 * @param y Receives the position down the cell, from 0 to 1.
 * @return One when the position is over the grid, otherwise zero.
 */
s32 func_0042DCE0(LibClass173490* entry, const LibVector4* position, s32* cell, float* x, float* y)
{
    LibVector4 local;

    if (entry->unk3c == 0)
    {
        return 0;
    }

    if (!entry->unk3c->matrix_ready)
    {
        entry->unk3c->update_transform_matrix();
        mark_transpose_current(entry->unk3c);
        func_004D9E70(entry->unk3c);
    }
    else if (!entry->unk3c->unk20e_0)
    {
        transpose_transform(entry->unk3c);
        func_004D9E70(entry->unk3c);
    }
    else if (!entry->unk3c->unk20e_2)
    {
        func_004D9E70(entry->unk3c);
    }

    entry->unk3c->to_local(position, &local);
    s32 width = entry->unk30[0];
    s32 height = entry->unk30[1];
    float size = *(float*)&entry->unk30[4];
    float left = *(float*)&entry->unk30[2];
    float top = *(float*)&entry->unk30[3];
    float right = left + size * (width - 1);
    float bottom = top + size * (height - 1);

    if (local.x < left || !(local.x <= right) || local.z < top || !(local.z <= bottom))
    {
        return 0;
    }

    s32 column = (local.x - left) / size;
    s32 row = (local.z - top) / size;
    width += 2;
    *x = (local.x - column * size - left) / size;
    *y = (local.z - row * size - top) / size;
    *cell = (column + 1) + (row + 1) * width;
    return 1;
}

/**
 * @brief Copy each vertex's cell element into the output, or, when unk4c is clear, the output's values back into
 *        the cells and set unk4d.
 * @param output Output to fill or read.
 * @param index Bit index, which picks the record of cell indices.
 */
void LibClass173490::func_slot10(LibEntryOutput* output, s32 index)
{
    LibClass173490Entry* values = output->values;
    u16* cells = static_cast<u16*>(output->records[index]);
    s32 count = output->count;
    LibClass173490Entry* entries = unk40;

    if (unk4c)
    {
        for (s32 i = 0; i < count; i++)
        {
            *values = entries[*cells];
            cells++;
            values++;
        }
    }
    else
    {
        unk4d = 1;

        for (s32 i = 0; i < count; i++)
        {
            entries[*cells] = *values;
            cells++;
            values++;
        }
    }
}

/**
 * @brief Run one step of the ripple grid on VU0: drop a random ripple when enabled, spread the heights into the
 *        velocities (only on masked cells unless the grid is unmasked), then move the masked heights. Rewind the
 *        records; while the grid is idle only rewind them.
 * @param root Model transform the grid belongs to.
 * @return One.
 */
s32 LibClass173490::func_slot1C(LibTransform* root)
{
    if (unk4d)
    {
        unk4c = 1;
    }

    if (!unk4c)
    {
        unk38 = reinterpret_cast<u32>(unk34);
        return 1;
    }

    unk3c = root;
    LibClass174C20Header* header = reinterpret_cast<LibClass174C20Header*>(unk30);
    s32 depth = header->rows + 2;
    s32 width = header->columns + 2;
    LibClass173490Entry* heights = unk40;
    LibClass173490Entry* velocities = unk44;

    if (header->random_drops)
    {
        s32 x = resident_random_below(width - 2) + 1;
        s32 y = resident_random_below(depth - 2) + 1;
        float* v = reinterpret_cast<float*>(velocities);
        v[(x + y * width) * 4 + 0] += reinterpret_cast<LibClass174C20Header*>(unk30)->drop_strength * (0.02f * (resident_random_fraction() - 0.5f));
        v[(x + y * width) * 4 + 1] += reinterpret_cast<LibClass174C20Header*>(unk30)->drop_strength * (0.02f * (resident_random_fraction() - 0.5f));
        v[(x + y * width) * 4 + 2] += reinterpret_cast<LibClass174C20Header*>(unk30)->drop_strength * (0.02f * (resident_random_fraction() - 0.5f));
    }

    float step = reinterpret_cast<LibClass174C20Header*>(unk30)->speed * g_frame_seconds;
    u32* mask = unk48;

    if (reinterpret_cast<LibClass174C20Header*>(unk30)->unmasked)
    {
        vu0_ripple_set_steps(step, 4.0f * step);

        if (2 < width)
        {
            for (s32 y = 1; y < depth - 1; y++)
            {
                s32 cell = y * width + 1;
                LibClass173490Entry* left = &heights[cell - 1];
                LibClass173490Entry* velocity = &velocities[cell];
                u32* weights = &mask[cell];
                vu0_ripple_load_row(left);
                s32 count = width - 2;
                left++;

                do
                {
                    vu0_ripple_rotate(left);
                    LibClass173490Entry* out = velocity;
                    vu0_ripple_spread(out, left - width, left + width);
                    count--;
                    left++;
                    velocity++;
                    s32 done = ee_movz(0, 1, count);
                    vu0_ripple_store_velocity(out);

                    if (done)
                    {
                        break;
                    }
                } while (true);
            }
        }
    }
    else
    {
        vu0_ripple_set_steps(step, 4.0f * step);

        if (2 < width)
        {
            for (s32 y = 1; y < depth - 1; y++)
            {
                s32 cell = y * width + 1;
                LibClass173490Entry* left = &heights[cell - 1];
                LibClass173490Entry* velocity = &velocities[cell];
                u32* weights = &mask[cell];
                vu0_ripple_load_row(left);
                s32 count = width - 2;
                left++;

                for (;;)
                {
                    vu0_ripple_rotate(left);
                    u32 weight = *weights++;

                    if (weight == 0)
                    {
                        count--;
                        left++;
                        velocity++;

                        if (count == 0)
                        {
                            break;
                        }

                        continue;
                    }

                    LibClass173490Entry* out = velocity;
                    vu0_ripple_spread_masked(out, left - width, left + width, weight);
                    left++;
                    velocity++;
                    vu0_ripple_weight_spread();
                    count--;
                    s32 done = ee_movz(0, 1, count);
                    vu0_ripple_store_velocity(out);

                    if (done)
                    {
                        break;
                    }
                }
            }
        }
    }

    vu0_ripple_set_frame(g_frame_seconds);

    if (width != 0)
    {
        for (s32 y = 0; y < depth; y++)
        {
            s32 count = width;
            s32 row = y * width;
            u32* weights = &mask[row];
            LibClass173490Entry* height = &heights[row];
            LibClass173490Entry* velocity = &velocities[row];

            for (;;)
            {
                u32 weight = *weights++;

                if (weight == 0)
                {
                    count--;
                    height++;
                    velocity++;

                    if (count == 0)
                    {
                        break;
                    }

                    continue;
                }

                vu0_ripple_load_cell(height, velocity);
                count--;
                velocity++;
                vu0_ripple_integrate();
                s32 done = ee_movz(0, 1, count);
                vu0_ripple_store_height(height);
                height++;

                if (done)
                {
                    break;
                }
            }
        }
    }

    unk38 = reinterpret_cast<u32>(unk34);
    return 1;
}

/**
 * @brief Return the record at the cursor and move past it; the size is given in halfwords and rounded up to 16 bytes.
 * @param index Bit index; unused.
 * @param size Size in halfwords; receives the size in bytes.
 * @return Record.
 */
u8* LibClass173490::read_record(u32 index, u32* size)
{
    *size = (*size * 2 + 15) & ~15;
    u8* record = reinterpret_cast<u8*>(unk38);
    unk38 += *size;
    return record;
}

/** @brief Clear both element arrays and the two flags. */
void LibClass173490::clear_entries()
{
    if (!unk40)
    {
        return;
    }

    s32 rows = unk30[1] + 2;
    s32 columns = unk30[0] + 2;
    LibClass173490Entry zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    zero.w = 0.0f;
    LibClass173490Entry* first = unk40;
    LibClass173490Entry* second = unk44;

    for (s32 y = 0; y < rows; y++)
    {
        for (s32 x = 0; x < columns; x++)
        {
            *first = zero;
            *second = zero;
            first++;
            second++;
        }
    }

    unk4c = 0;
    unk4d = 0;
}

/**
 * @brief Use borrowed grid data: find its header, row words and records, and allocate and clear both element arrays.
 * @param value Borrowed data.
 */
void LibClass173490::set_borrowed_data(void* value)
{
    data = value;
    data_is_borrowed = 1;
    unk30 = reinterpret_cast<u32*>(static_cast<u8*>(value) + 0x10);
    u32* header = unk30;
    s32 columns = header[0] + 2;
    s32 rows = header[1] + 2;
    unk48 = reinterpret_cast<u32*>(reinterpret_cast<u8*>(header) + 0x20);
    s32 count = columns * rows + 1;
    unk34 = unk48 + ((count + 2) & ~3);
    unk44 = new (0) LibClass173490Entry[count];
    unk40 = new (0) LibClass173490Entry[count];

    if (!unk40 || !unk44)
    {
        delete[] unk40;
        delete[] unk44;
        unk40 = 0;
        unk44 = 0;
    }

    clear_entries();
}
}

/** @brief Free both entry arrays, then destroy the entry. */
LibClass173490::~LibClass173490()
{
    delete[] unk40;
    delete[] unk44;
}

/** @brief Start with no entry arrays. */
LibClass173490::LibClass173490()
{
    unk19 = 1;
    unk0f = 8;
    unk40 = 0;
    unk44 = 0;
    unk3c = 0;
    unk4c = 0;
    unk4d = 0;
}

/**
 * @brief Return the entry's type code.
 * @return Three.
 */
s32 LibClass1734B0::func_slot14()
{
    return 3;
}

/**
 * @brief Use data the entry doesn't own.
 * @param value Borrowed data.
 */
void LibClass1779F0::set_borrowed_data(void* value)
{
    data = value;
    data_is_borrowed = 1;
}

/**
 * @brief Return the next record when the entry has one for a bit; the base entry has none.
 * @param index Bit index.
 * @param size Receives the record's size.
 * @return Record, or null.
 */
u8* LibClass1779F0::read_record(u32 index, u32* size)
{
    return 0;
}
