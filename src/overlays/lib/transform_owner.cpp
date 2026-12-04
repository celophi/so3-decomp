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
#include "overlays/lib/renderer.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/image_animation.h"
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

/**
 * @brief Copy the source transform through its virtual setters, then copy its manager and flags.
 * @param source Transform source.
 */
void LibTransformOwner::copy_transform_state(const LibTransformOwner* source)
{
    set_translation_vector(&source->translation);
    set_orientation(&source->orientation);
    set_scale_vector(&source->scale);
    display_manager = source->display_manager;
    draw_flags = source->draw_flags;
}

/** @brief Detach and queue the owner. */
void LibTransformOwner::destroy()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);

    u32 mask = ~unk8c;
    u32 previous = D_001B65BC;
    unk8c &= mask;
    D_001B65BC &= mask;

    if (previous != D_001B65BC)
    {
        D_001B65C0 = 1;
    }

    unk8c = 0;
}

/** @brief Mark the base transform's matrix state ready. */
void LibTransformOwner::update_transform_matrix()
{
    matrix_ready = 1;
}

/**
 * @brief Return the base transform's null matrix pointer.
 * @return Null; the base has no matrix storage.
 */
const LibMatrix44Value* LibTransformOwner::get_transform_matrix()
{
    return 0;
}

/**
 * @brief Finish an object's packet once its DMA completes.
 *
 * If the object's packet is the one the renderer has in flight, clear that slot's busy flag and record how many timer
 * ticks it took. A main-list packet lets the packet queue start again; a bucket-list packet flags the display.
 * @param object Object whose packet completed.
 */
extern "C" void lib_finish_packet(LibTransformOwner* object)
{
    object->dma_pending = 0;
    object->unk62 = 1;

    if (object->unk65 == 0)
    {
        LibRenderer* renderer = static_cast<LibRenderer*>(g_renderer);

        if (renderer->main_packet == object)
        {
            renderer->main_packet_busy = 0;
            renderer->packet_ticks = TIMER0_COUNT - renderer->packet_start_time;
            func_004DC420(g_packet_queue, 1);
            renderer->main_packet = 0;
        }
    }
    else
    {
        LibRenderer* renderer = static_cast<LibRenderer*>(g_renderer);

        if (renderer->bucket_packet == object)
        {
            renderer->bucket_packet_busy = 0;
            renderer->packet_ticks = TIMER0_COUNT - renderer->packet_start_time;

            if (renderer->display != 0)
            {
                renderer->display->unk3E6A = 1;
            }
        }
    }
}

// TODO: The renderer's destructor inlines this member's destructor, so it's inline here; its out-of-line copy still
// comes from the vtable.
/** @brief Destroy the list. */
inline LibClass178B30::~LibClass178B30()
{
}
extern "C" void lib_object_detach_owner(void* object);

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

/** @brief Destroy the list receiver and its sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}
void func_004DC420(LibPacketQueue* queue, s32 enable);
