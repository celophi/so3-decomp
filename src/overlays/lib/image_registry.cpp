#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_00137290.h"
#include "main/heap.h"
#include "main/dma_queue.h"
#include "overlays/lib/semaphore.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/stream_thread.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/palette_blend_channel.h"
#include "overlays/lib/model_base.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/matrix_vu0.h"
#include "vu0.h"
#include "overlays/lib/cull_vu0.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/direction_vu0.h"
#include "overlays/lib/quaternion_inlines.h"
#include "ee.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "clamp.h"
#include "main/resident_data.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "include_asm.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/render_channel.h"
#include "overlays/lib/model.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/palette_blend_vu0.h"
#include "overlays/lib/display_manager_inlines.h"
#include "overlays/lib/occluder_inlines.h"
#include "overlays/lib/counted_list_inlines.h"

/**
 * @brief Report the list kind used when registration requests the default.
 * @return Sixteen.
 */
s32 LibImageRegistry::get_default_list_kind()
{
    return 16;
}

/** @brief Clear each registered resource's second state byte. */
void LibImageRegistry::update()
{
    s32 total = count;

    for (s32 i = 0; i < total; i++)
    {
        entries[i]->unk01 = 0;
    }
}

/**
 * @brief Remove a resource from the registry, keeping the rest in order.
 * @param resource Resource to remove; nothing happens when it isn't registered.
 */
void LibImageRegistry::func_004D0260(LibRenderResource* resource)
{
    for (s32 i = 0; i < count; i++)
    {
        if (resource == entries[i])
        {
            s32 last = count - 1;

            for (; i < last; i++)
            {
                entries[i] = entries[i + 1];
            }

            count--;
            return;
        }
    }
}

/**
 * @brief Append a resource to the registry.
 * @param resource Resource to add.
 * @return One, or zero when the registry is full.
 */
s32 LibImageRegistry::func_004D02E0(LibRenderResource* resource)
{
    if (count >= capacity)
    {
        return 0;
    }

    entries[count++] = resource;
    return 1;
}

/** @brief Release the table, then detach from the owner. */
LibImageRegistry::~LibImageRegistry()
{
    delete[] entries;
}

/**
 * @brief Allocate an empty table.
 * @param capacity Number of resources the table can hold.
 */
LibImageRegistry::LibImageRegistry(s32 capacity)
{
    entries = new (0) LibRenderResource*[capacity];
    this->capacity = capacity;
    count = 0;
}

// TODO: The target unrolls the recursion eight calls deep and calls the node count getter's out-of-line copy (kept
// in text_0046AE20) at the last level, so the getter is inline in this unit and auto inlining runs at depth eight.
#pragma push
#pragma auto_inline on
#pragma inline_depth(8)

/**
 * @brief Return how many nodes the list holds.
 * @return Node count.
 */
inline u32 LibListReceiver::get_node_count() const
{
    return node_count;
}
#pragma pop
