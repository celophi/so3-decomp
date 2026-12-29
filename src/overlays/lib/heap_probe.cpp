#include "include_asm.h"
#include "vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "clamp.h"
#include "overlays/lib/blend_transform.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "main/resident_data.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/panel.h"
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
inline LibVectorEntry::LibVectorEntry()
{
}

/** @brief Free the shared font (archive resources 8 and 9) and remove it from the entry table. */
void lib_release_shared_font(void)
{
    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    void* font = (void*)resident_find_entry(table, RESIDENT_ENTRY_SHARED_FONT);
    resident_remove_entry(table, RESIDENT_ENTRY_SHARED_FONT);
    free(font);
}

/**
 * @brief Multiply a vector by the 4x4 matrix whose rows are already loaded in vf1-vf4.
 * @param vector 16-byte aligned source vector.
 * @param result 16-byte aligned destination; may equal vector.
 */
void lib_transform_vector_loaded(const void* vector, void* result)
{
    vu0_load_vf15(vector);
    vu0_dot_rows_vf15(result);
}

/**
 * @brief Load a 4x4 matrix into vf1-vf4, then multiply a vector by it as lib_transform_vector_loaded does.
 * @param matrix 16-byte aligned matrix of four rows.
 * @param vector 16-byte aligned source vector.
 * @param result 16-byte aligned destination.
 */
void lib_transform_vector(const void* matrix, const void* vector, void* result)
{
    vu0_load_vf15(vector);
    vu0_load_matrix(matrix);
    vu0_dot_rows_vf15(result);
}

/**
 * @brief Free a C library allocation when there is one.
 * @param block Allocation, or null.
 */
static inline void lib_free_block(void* block)
{
    if (block)
    {
        free(block);
    }
}

/**
 * @brief Allocate the largest block the C library heap can give, leaving room for a reserve.
 *
 * Halves in on the largest allocation size first. Room is also left after the block below 0x1EFD001; when the block
 * would end past that, it is allocated again 0x1400 bytes smaller.
 * @param reserve Bytes to leave free, besides 0x20.
 * @return The block, or null when the reserve doesn't fit.
 */
void* func_00433790(s32 reserve)
{
    s32 step = 0x2000000;
    s32 size = step;

    do
    {
        void* block = malloc(size);

        if (block == 0)
        {
            step /= 2;
            size -= step;
        }
        else
        {
            lib_free_block(block);
            step /= 2;
            size += step;
        }
    } while (step > 2);

    size -= reserve + 0x20;

    if (size < 0)
    {
        return 0;
    }

    void* block = malloc(size);

    if ((u32)(reserve + ((u32)block + size)) > 0x1EFD000)
    {
        lib_free_block(block);
        block = malloc(size - 0x1400);
    }

    return block;
}

/**
 * @brief Allocate an aligned buffer: take as many aligned blocks as fit, keep the highest one and free the rest.
 * @param size Requested buffer size in bytes.
 * @param alignment Buffer alignment in bytes.
 * @return The buffer, or null when allocation fails.
 */
void* lib_allocate_highest(u32 size, u32 alignment)
{
    void* blocks[0x400];

    blocks[0] = func_00433790(size + alignment * 2);

    if (blocks[0] == 0)
    {
        return 0;
    }

    s32 count = 1;
    s32 i = count;

    for (; count < 0x400; count++)
    {
        blocks[count] = memalign(alignment, size);

        if (blocks[count] == 0)
        {
            break;
        }
    }

    u32 highest = 0;
    s32 best = -1;

    for (; i < count; i++)
    {
        if (highest < (u32)blocks[i])
        {
            highest = (u32)blocks[i];
            best = i;
        }
    }

    void* result = 0;

    if (best != -1)
    {
        result = blocks[best];
    }

    for (i = 0; i < count; i++)
    {
        if (i != best)
        {
            lib_free_block(blocks[i]);
        }
    }

    blocks[0] = malloc(0x1400);
    lib_free_block(blocks[0]);
    return result;
}

/**
 * @brief Find, to within a few bytes, the largest block the heap can hand out below 0x1FE0000.
 * @return Block size.
 */
s32 lib_largest_free_block(void)
{
    s32 step = 0x1000000;
    s32 size = step;

    do
    {
        void* block = malloc(size);

        if (block == 0 || (u32)block >= 0x1FE0000)
        {
            if (block)
            {
                free(block);
            }

            step /= 2;
            size -= step;
        }
        else
        {
            if (block)
            {
                free(block);
            }

            step /= 2;
            size += step;
        }
    } while (step >= 3);

    return size;
}

/**
 * @brief Allocate blocks from the C library heap, halving the size whenever one fails, then free them all, the
 *        highest one last.
 */
void lib_settle_c_heap(void)
{
    void* blocks[0x100];
    s32 count;
    s32 size = 0x2000000;

    for (count = 0; count < 0x100; count++)
    {
        blocks[count] = malloc(size);

        if (blocks[count] == 0)
        {
            size /= 2;

            if (size < 4)
            {
                break;
            }
        }
    }

    s32 i;
    u32 highest = 0;
    s32 best;

    for (i = 0; i < count; i++)
    {
        if (highest < (u32)blocks[i])
        {
            highest = (u32)blocks[i];
            best = i;
        }
    }

    for (i = 0; i < count; i++)
    {
        if (i != best)
        {
            lib_free_block(blocks[i]);
        }
    }

    lib_free_block(blocks[best]);
}

/**
 * @brief Allocate an aligned buffer from the C heap.
 * @param alignment Buffer alignment in bytes.
 * @param size Buffer size in bytes.
 * @return The buffer, or null when the heap is full.
 */
void* lib_memalign(u32 alignment, u32 size) { return memalign(alignment, size); }
