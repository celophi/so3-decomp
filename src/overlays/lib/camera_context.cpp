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
#include "overlays/lib/occluder.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/disc_effects.h"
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
#include "angle.h"
#include "overlays/lib/look_at_transform_inlines.h"
#include "overlays/lib/camera_vu0.h"
#include "overlays/lib/light_vu0.h"
#include "overlays/lib/height_grid.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/tooltip_frame.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/dma_callbacks_inlines.h"
#include "main/debug.h"

// TODO: The renderer's destructor inlines this member's destructor, so it's inline here; its out-of-line copy still
// comes from the vtable.
/** @brief Destroy the list. */
inline LibClass178B30::~LibClass178B30()
{
}

/** Lib heap, or null to use the C library. */
extern "C" ResidentHeap* D_001B6698;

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
#define LIB_VRAM_NEW_SLOT -1

/**
 * @brief Allocate an aligned area from the texture side of the VRAM allocator.
 * @param vram Allocator.
 * @param size Size in bytes.
 * @param alignment Alignment in bytes.
 * @param slot Slot to reuse, or LIB_VRAM_NEW_SLOT.
 * @return Slot of the area, or -1 when VRAM is full.
 */
extern "C" s16 func_004DCA70(LibVramAllocator* vram, u32 size, u32 alignment, s16 slot);

/** 0x80-byte packet a ring slot holds: two float quadwords around ten doubleword fields. */
struct LibRingPacket
{
    float unk00[4];
    u64 unk10;
    u64 unk18;
    u64 unk20;
    u64 unk28;
    u64 unk30;
    u64 unk38;
    u64 unk40;
    u64 unk48;
    u64 unk50;
    u64 unk58;
    float unk60[4];
    u64 unk70;
    u64 unk78;
};

/**
 * @brief Copy a packet into the ring's next slot (wrapping from 254 back to one), clear its words at 0x60 and 0x68 and
 * store a value at 0x20, all through the uncached accelerated view.
 * @param ring Packet ring.
 * @param packet Packet to copy.
 * @param value Doubleword stored at 0x20.
 * @return The slot.
 */
extern "C" LibRingPacket* func_004DB410(LibPacketRing* ring, const LibRingPacket* packet, u64 value)
{
    if (++ring->next_slot >= 0xFF)
    {
        ring->next_slot = 1;
    }

    LibRingPacket* slot = reinterpret_cast<LibRingPacket*>(ring->slots[ring->next_slot]);
    LibRingPacket* uncached = reinterpret_cast<LibRingPacket*>((u32)slot | EE_UNCACHED_ACCELERATED);
    *uncached = *packet;
    *reinterpret_cast<u64*>((u32)&slot->unk60 | EE_UNCACHED_ACCELERATED) = 0;
    *reinterpret_cast<u64*>((u32)&slot->unk60[2] | EE_UNCACHED_ACCELERATED) = 0;
    *reinterpret_cast<u64*>((u32)&slot->unk20 | EE_UNCACHED_ACCELERATED) = value;
    return slot;
}

/** @brief Flush the data cache and start writing at slot one. */
LibPacketRing::LibPacketRing()
{
    FlushCache(0);
    next_slot = 1;
}

/**
 * @brief Free memory from the Lib heap when one is installed, otherwise from the C library.
 * @param memory Allocation, or null.
 */
extern "C" void func_004DB570(void* memory)
{
    if (memory != 0)
    {
        if (D_001B6698 != 0)
        {
            resident_heap_release(memory);
        }
        else
        {
            free_guess(memory);
        }
    }
}

/**
 * @brief Allocate memory from the Lib heap when one is installed, otherwise from the C library.
 * @param size Size in bytes.
 * @return Allocation, or null.
 */
extern "C" void* func_004DB5B0(u32 size)
{
    void* memory;

    if (D_001B6698 != 0)
    {
        memory = resident_heap_allocate(D_001B6698, size);
    }
    else
    {
        memory = malloc_guess(size);
    }

    if (memory == 0)
    {
        return 0;
    }

    return memory;
}

/**
 * @brief Build a clear packet like build_clear, for the second drawing context (TEST_2, PRIM context bit).
 * @param clear Packet to fill.
 * @param depth_method Depth test restored after the clear; 0 leaves depth testing off.
 * @param x Left edge in GS coordinates.
 * @param y Top edge in GS coordinates.
 * @param width Width in pixels.
 * @param height Height in pixels.
 * @param red Red component.
 * @param green Green component.
 * @param blue Blue component.
 * @param alpha Alpha component.
 * @param depth Depth the cleared pixels get.
 */
void LibCameraContext::func_004DB600(LibScreenClear* clear, s16 depth_method, s16 x, s16 y, s16 width, s16 height, u8 red,
                                     u8 green, u8 blue, u8 alpha, u32 depth)
{
    clear->test.address = GS_REGISTER_TEST_2;
    clear->test.data = 0x30000;
    clear->prim.address = GS_REGISTER_PRIM;
    clear->prim.data = GS_PRIM_SPRITE | 0x200;
    clear->color.address = GS_REGISTER_RGBAQ;
    clear->color.data = (u64)red | (u64)green << 8 | (u64)blue << 16 | (u64)alpha << 24 | (u64)0x3F800000 << 32;
    s32 strips = width / 32;
    s32 i;
    GsRegisterValue* vertex;

    for (i = 0; i < strips; i++)
    {
        vertex = &clear->vertices[i * 2];
        vertex->address = GS_REGISTER_XYZ2;
        vertex->data = (u64)depth << 32 | ((u64)(y << 4) << 16 | ((x + i * 32) << 4));
        vertex = &clear->vertices[i * 2 + 1];
        vertex->address = GS_REGISTER_XYZ2;
        vertex->data = (u64)depth << 32 | ((x + i * 32 + 32) << 4 | (u64)((y + height) << 4) << 16);
    }

    // TODO: Padding vertices go to XYZ3, which doesn't draw; only holding the address in a local matches.
    u64 no_kick = GS_REGISTER_XYZ3;

    for (; i < LIB_SCREEN_CLEAR_STRIP_COUNT; i++)
    {
        vertex = &clear->vertices[i * 2];
        vertex->address = no_kick;
        vertex->data = (u64)depth << 32 | (x << 4 | (u64)(y << 4) << 16);
        vertex = &clear->vertices[i * 2 + 1];
        vertex->address = no_kick;
        vertex->data = (u64)depth << 32 | (x << 4 | (u64)(y << 4) << 16);
    }

    clear->restore_test.address = GS_REGISTER_TEST_2;

    if (depth_method)
    {
        clear->restore_test.data = (u64)(depth_method & 3) << 17 | 0x10000;
    }
    else
    {
        clear->restore_test.data = 0x30000;
    }

    ee_sync();
}

/**
 * @brief Build a packet that clears a rectangle in 32-pixel-wide sprite strips with depth testing off, then restores
 *        the depth test.
 * @param clear Packet to fill.
 * @param depth_method Depth test restored after the clear; 0 leaves depth testing off.
 * @param x Left edge in GS coordinates.
 * @param y Top edge in GS coordinates.
 * @param width Width in pixels.
 * @param height Height in pixels.
 * @param red Red component.
 * @param green Green component.
 * @param blue Blue component.
 * @param alpha Alpha component.
 * @param depth Depth the cleared pixels get.
 */
void LibCameraContext::build_clear(LibScreenClear* clear, s16 depth_method, s16 x, s16 y, s16 width, s16 height, u8 red,
                                   u8 green, u8 blue, u8 alpha, u32 depth)
{
    clear->test.address = GS_REGISTER_TEST_1;
    clear->test.data = 0x30000;
    clear->prim.address = GS_REGISTER_PRIM;
    clear->prim.data = GS_PRIM_SPRITE;
    clear->color.address = GS_REGISTER_RGBAQ;
    clear->color.data = (u64)red | (u64)green << 8 | (u64)blue << 16 | (u64)alpha << 24 | (u64)0x3F800000 << 32;
    s32 strips = width / 32;
    s32 i;
    GsRegisterValue* vertex;

    for (i = 0; i < strips; i++)
    {
        clear->vertices[i * 2].address = GS_REGISTER_XYZ2;
        clear->vertices[i * 2].data = (u64)depth << 32 | ((u64)(y << 4) << 16 | ((x + i * 32) << 4));
        clear->vertices[i * 2 + 1].address = GS_REGISTER_XYZ2;
        // TODO: The game computes this value before the vertex address; only this assignment form does that.
        (vertex = &clear->vertices[i * 2 + 1])->data =
            (u64)depth << 32 | ((x + i * 32 + 32) << 4 | (u64)((y + height) << 4) << 16);
    }

    u64 no_kick = GS_REGISTER_XYZ3;

    for (; i < LIB_SCREEN_CLEAR_STRIP_COUNT; i++)
    {
        clear->vertices[i * 2].address = no_kick;
        clear->vertices[i * 2].data = (u64)depth << 32 | (x << 4 | (u64)(y << 4) << 16);
        clear->vertices[i * 2 + 1].address = no_kick;
        vertex = &clear->vertices[i * 2 + 1];
        vertex->data = (u64)depth << 32 | (x << 4 | (u64)(y << 4) << 16);
    }

    clear->restore_test.address = GS_REGISTER_TEST_1;

    if (depth_method)
    {
        clear->restore_test.data = (u64)(depth_method & 3) << 17 | 0x10000;
    }
    else
    {
        clear->restore_test.data = 0x30000;
    }

    ee_sync();
}

/**
 * @brief Queue the packets that draw a rectangle into both draw buffers, using the next free pair of packets.
 * @param display Display.
 * @param x Rectangle left edge.
 * @param y Rectangle top edge.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @return Nonzero when the packets were queued; zero when all six pairs are in use or the rectangle is empty.
 */
extern "C" s32 func_004DB9E0(LibCameraContext* display, s32 x, s32 y, s32 width, s32 height)
{
    if (display->unk3E78 >= 6)
    {
        return 0;
    }

    if (width <= 0 || height <= 0)
    {
        return 0;
    }

    u32 depth_mask = 0xFFFF;

    if (display->display_area.depth_format == 0x30)
    {
        depth_mask = 0xFFFFFFFF;
    }
    else if (display->display_area.depth_format == 0x31)
    {
        depth_mask = 0xFFFFFF;
    }

    s32 set = display->unk3E7A;

    for (s32 i = 0; i < 2; i++)
    {
        s32 index = display->unk3E78 * 2 + i + 6;
        display->packet_sizes[set][index] = func_004DEA70(
            display, display->packets[set][index] + 0x40, i != 0,
            display->buffers[0].environment.context2.frame.base_pointer, display->display_area.unk10,
            display->display_area.width, display->display_area.height, display->display_area.base_width,
            display->display_area.base_height, depth_mask, 0, 0x80, 0, 0, 0, 1, x, y, width, height);
    }

    display->unk3E78++;
    FlushCache(0);
    return 1;
}

void func_004DBB70(LibCameraContext* display)
{
    display->unk3E78 = 0;
    display->unk3E7A ^= 1;
}

/**
 * @brief Get the scale from screen pixels to the draw area. Interlaced output draws one field, so it counts y in
 *        field lines.
 * @param x Receives the horizontal scale.
 * @param y Receives the vertical scale.
 */
void LibCameraContext::get_area_scale(float* x, float* y)
{
    *x = (float)display_area.width / display_area.base_width;
    ResidentSystem* system = resident_get_system();
    float ratio = (float)display_area.height / display_area.base_height;
    *y = ratio * (1.0f + system->progressive);
}

/**
 * @brief Return the frame buffer page of the draw buffer the display is on.
 * @param display Display to read.
 * @return FRAME base pointer of the second drawing context of draw buffer 0 or 1.
 */
extern "C" s32 func_004DBC70(LibCameraContext* display)
{
    return display->current_buffer == 0 ? (s32)display->buffers[0].environment.context2.frame.base_pointer :
                                          (s32)display->buffers[1].environment.context2.frame.base_pointer;
}

/**
 * @brief Read one register of the first drawing context of the draw buffer the display is on, as its raw word.
 * @param display Display to read.
 * @param index 0 FRAME, 1 ZBUF, 2 XYOFFSET, 3 SCISSOR, 4 TEST.
 * @return The register, or zero for another index.
 */
extern "C" u64 func_004DBCA0(LibCameraContext* display, s32 index)
{
    if (display->current_buffer == 0)
    {
        switch (index)
        {
        case 0:
            return *reinterpret_cast<const u64*>(&display->buffers[0].environment.context1.frame);
        case 1:
            return *reinterpret_cast<const u64*>(&display->buffers[0].environment.context1.depth_buffer);
        case 2:
            return display->buffers[0].environment.context1.offset;
        case 3:
            return *reinterpret_cast<const u64*>(&display->buffers[0].environment.context1.scissor);
        case 4:
            return *reinterpret_cast<const u64*>(&display->buffers[0].environment.context1.test);
        }
    }
    else
    {
        switch (index)
        {
        case 0:
            return *reinterpret_cast<const u64*>(&display->buffers[1].environment.context1.frame);
        case 1:
            return *reinterpret_cast<const u64*>(&display->buffers[1].environment.context1.depth_buffer);
        case 2:
            return display->buffers[1].environment.context1.offset;
        case 3:
            return *reinterpret_cast<const u64*>(&display->buffers[1].environment.context1.scissor);
        case 4:
            return *reinterpret_cast<const u64*>(&display->buffers[1].environment.context1.test);
        }
    }

    return 0;
}

/**
 * @brief Test whether any slot after the write index, up to the read index, holds an operation other than 5.
 * @param queue Packet queue.
 * @return One when such an operation is found, otherwise zero.
 */
s32 func_004DBD80(LibPacketQueue* queue)
{
    LibInterruptLock interrupts;
    s16 index = queue->write_index + 1;

    if (index >= queue->capacity)
    {
        index = 0;
    }

    if (index == queue->read_index)
    {
        return 0;
    }

    do
    {
        if (queue->entries[index].operation != 5)
        {
            return 1;
        }

        index++;

        if (index >= queue->capacity)
        {
            index = 0;
        }
    } while (index != queue->read_index);

    return 0;
}

/**
 * @brief Sync the GS path once the packet queue is full; with a zero flag, wait for that.
 * @param queue Packet queue.
 * @param flag Nonzero checks once and syncs with that value; zero waits until the queue is full and syncs with zero.
 * @return The sync result, or 0x8000 when the queue had room.
 */
s32 func_004DBEE0(LibPacketQueue* queue, s32 flag)
{
    do
    {
        s16 next = queue->write_index + 1;

        if (next >= queue->capacity)
        {
            next = 0;
        }

        if (next == queue->read_index)
        {
            if (flag)
            {
                return resident_sync_gs_path(resident_system_get_input(resident_get_system()), (u8)flag, 0);
            }

            return resident_sync_gs_path(resident_system_get_input(resident_get_system()), 0, 0);
        }
    } while (!flag);

    return 0x8000;
}

/**
 * @brief Finish the packet operation at the queue's head: release an image upload's buffers when asked and tell
 * the operation's completion object.
 * @param queue Packet queue.
 */
void func_004DBFB0(LibPacketQueue* queue)
{
    if (!queue->unk0E)
    {
        return;
    }

    s32 read_index = queue->read_index;

    if (read_index >= queue->capacity)
    {
        read_index = 0;
    }

    s16 next = queue->write_index + 1;

    if (next >= queue->capacity)
    {
        next = 0;
    }

    if (next == read_index)
    {
        queue->unk0E = 0;
    }

    s32 operation = queue->entries[queue->write_index].operation;
    u16 flags = queue->entries[queue->write_index].flags;
    queue->entries[queue->write_index].flags = 0;
    const void* packet = queue->entries[queue->write_index].packet;
    ResidentReleaseQueues* release = resident_system_get_release_queues(&g_system);

    switch (operation)
    {
    case LIB_PACKET_LOAD_IMAGE:
        if (flags & LIB_PACKET_FREE_PIXELS)
        {
            resident_queue_allocation_release(release, (void*)static_cast<const LibImageUpload*>(packet)->pixels);
        }

        if (flags & LIB_PACKET_FREE_RECORD)
        {
            resident_queue_allocation_release(release, (void*)packet);
        }

        break;
    }

    if (queue->entries[queue->write_index].completion)
    {
        queue->entries[queue->write_index].completion->on_packet_complete((u32)packet);
    }

    queue->unk11 = 0;
}

/**
 * @brief DMA channel 2 interrupt handler: finish the current packet operation and start the next.
 * @param channel DMA channel.
 * @return One.
 */
s32 func_004DC140(s32 channel)
{
    if (channel == 2)
    {
        func_004DBFB0(g_interrupt_packet_queue);
        func_004DC200(g_interrupt_packet_queue, 1);
    }

    ee_exit_handler();
    return 1;
}

/**
 * @brief Test whether a live entry holds an operation for a packet.
 * @param queue Packet queue.
 * @param operation Operation number.
 * @param packet Packet or object the operation is for.
 * @return One when such an entry is queued.
 */
s32 func_004DC180(LibPacketQueue* queue, u16 operation, const void* packet)
{
    for (s32 i = 0; i < queue->capacity; i++)
    {
        if ((queue->entries[i].flags & LIB_PACKET_ENTRY_LIVE) && queue->entries[i].operation == operation && queue->entries[i].packet == packet)
        {
            return 1;
        }
    }

    return 0;
}

extern "C" const char lib_packet_queue_bad_operation_error[];
extern "C" const char lib_packet_queue_bad_operation_detail[];

/**
 * @brief Start the next queued packet operation when the queue has work and is enabled.
 * @param queue Packet queue.
 * @param value Passed on by the DMA completion path; func_004DC420 passes zero.
 */
void func_004DC200(LibPacketQueue* queue, s32 value)
{
    if (!queue->unk0E)
    {
        return;
    }

    if (!queue->enabled)
    {
        return;
    }

    s16 next = queue->write_index + 1;
    queue->write_index = next;

    if (next >= queue->capacity)
    {
        queue->write_index = 0;
    }

    s32 operation = queue->entries[queue->write_index].operation;
    const void* packet = queue->entries[queue->write_index].packet;

    if ((u32)packet >= EE_SCRATCHPAD)
    {
        packet = (const void*)((u32)packet | DMA_ADDRESS_SCRATCHPAD);
    }

    u32 size = queue->entries[queue->write_index].value;
    queue->unk11 = 1;

    switch (operation)
    {
    case LIB_PACKET_LOAD_IMAGE:
        sceGsExecLoadImage((GsLoadImage*)&static_cast<const LibImageUpload*>(packet)->packet, (void*)static_cast<const LibImageUpload*>(packet)->pixels);
        break;

    case 2:
        sceDmaSendN(sceDmaGetChan(2), (void*)packet, size);
        break;

    case 3:
    {
        DmaChannel* channel = sceDmaGetChan(2);
        channel->chcr.tag_transfer_enable = 0;
        sceDmaSend(channel, (void*)packet);
        break;
    }

    case 4:
    {
        DmaChannel* channel = sceDmaGetChan(2);

        if (!size)
        {
            size = (*(const u64*)packet & 0x7FFF) + 1;
        }

        sceDmaSendN(channel, (void*)packet, size);
        break;
    }

    case 5:
        resident_stream_dma_take_channel((ResidentStreamDma*)packet);
        func_004DBFB0(queue);
        func_004DC200(queue, 1);
        break;

    case 6:
        func_004332F0((LibImageCapture*)packet);
        func_004DBFB0(queue);
        break;

    default:
        scePrintf(lib_packet_queue_bad_operation_error, operation, queue->write_index, queue->entries[queue->write_index].operation);
        scePrintf(lib_packet_queue_bad_operation_detail, packet, size, queue->read_index);
        break;
    }
}

/**
 * @brief Let queued packets start, or hold them back.
 *
 * Enabling a queue that has work waiting and isn't sending kicks the next operation.
 * @param queue Packet queue.
 * @param enable Nonzero lets packets start.
 */
void func_004DC420(LibPacketQueue* queue, s32 enable)
{
    LibInterruptLock interrupts;

    if (enable)
    {
        queue->enabled = 1;

        if (queue->unk0E && !queue->unk11)
        {
            func_004DC200(queue, 0);
        }
    }
    else
    {
        queue->enabled = 0;
    }
}

/**
 * @brief Queue a packet operation, and start the queue if it's idle.
 * @param queue Packet queue.
 * @param operation Operation number.
 * @param flags Operation flags.
 * @param packet Packet to send, or the object the operation is for.
 * @param value Operation value, such as a quadword count.
 * @param completion Object told when the operation finishes, or null.
 * @return One when queued, zero when the queue is full.
 */
u8 func_004DC4F0(LibPacketQueue* queue, u32 operation, u32 flags, const void* packet, u32 value, void* completion)
{
    if (queue->write_index == queue->read_index)
    {
        return 0;
    }

    LibInterruptLock interrupts;
    queue->entries[queue->read_index].operation = operation;
    queue->entries[queue->read_index].flags = (u16)flags | LIB_PACKET_ENTRY_LIVE;
    queue->entries[queue->read_index].packet = packet;
    queue->entries[queue->read_index].value = value;
    queue->entries[queue->read_index].completion = static_cast<LibDmaCallbacks*>(completion);
    queue->read_index++;

    if (queue->read_index >= queue->capacity)
    {
        queue->read_index = 0;
    }

    if (!queue->unk0E)
    {
        queue->unk0E = 1;
        func_004DC200(queue, 0);
    }

    return 1;
}

/** @brief Remove the interrupt handler, stop the channel and finish the operation in flight. */
LibPacketQueue::~LibPacketQueue()
{
    if (unk0F)
    {
        DisableDmac(2);
    }

    RemoveDmacHandler(2, unk00);
    unk0E = 0;
    DmaChannel* channel = sceDmaGetChan(2);
    read_index = write_index + 1;

    if (read_index >= capacity)
    {
        read_index = 0;
    }

    sceDmaPause(channel);
    func_004DBFB0(this);
    delete[] entries;
}

/**
 * @brief Allocate the entries and install the DMA channel 2 interrupt handler.
 * @param capacity Number of entries.
 */
LibPacketQueue::LibPacketQueue(s16 capacity)
{
    this->capacity = capacity;
    entries = new (0) LibPacketQueueEntry[this->capacity];
    enabled = 1;
    write_index = this->capacity - 1;
    read_index = 0;
    unk0E = 0;
    unk11 = 0;
    g_interrupt_packet_queue = this;
    unk00 = AddDmacHandler(2, func_004DC140, 0);
    unk0F = EnableDmac(2) != 0;
}

/**
 * @brief Measure how far the allocator's unk14 address is past its base address.
 * @param vram VRAM allocator.
 * @return Distance in words.
 */
u32 func_004DC7F0(LibVramAllocator* vram)
{
    return vram->unk14 - vram->base_address;
}

/**
 * @brief Build the CLUT half of a TEX0 value for a VRAM slot.
 * @param vram Allocator holding the slot's CLUT address.
 * @param slot VRAM slot.
 * @param entry CLUT entry offset (CSA).
 * @param mode CLUT load mode.
 * @return CBP, CSA and CLD bits of TEX0.
 */
u64 func_004DC800(LibVramAllocator* vram, s16 slot, s16 entry, s32 mode)
{
    u64 csa = ((u64)entry & 0x1F) << 56;
    u64 cld;

    switch (mode)
    {
    case 0:
        // TODO: Only signed constants here leave out the zero extension the other cases get; maybe a macro.
        cld = (slot & 1) ? (s64)4 << 61 : (s64)5 << 61;
        break;
    case 1:
        cld = 2ULL << 61;
        break;
    case 2:
        cld = 0;
        break;
    default:
        cld = 4ULL << 61;
        break;
    }

    return cld | (csa | ((u64)vram->allocations[slot] << 32));
}

/**
 * @brief Allocate VRAM after the allocator's base address and record it in a slot.
 *
 * The slot gets the upper word of a TEX0 with the address as CBP, in 64-word blocks.
 * @param vram VRAM allocator.
 * @param size Size in words.
 * @param slot Slot to record the allocation in, or LIB_VRAM_NEW_SLOT for the next free one.
 * @return The slot, or -1 when there's no slot or room left.
 */
extern "C" s16 func_004DC8B0(LibVramAllocator* vram, u32 size, s16 slot)
{
    s32 index = slot;

    if (index == LIB_VRAM_NEW_SLOT)
    {
        index = vram->allocation_count++;

        if (vram->allocation_count >= vram->allocation_capacity)
        {
            return -1;
        }
    }

    if (vram->base_address + size >= vram->unk14)
    {
        return -1;
    }

    vram->allocations[index] = (((u64)vram->base_address & ~0x3F) << 31) >> 32;
    size = (size + 0x3F) & ~0x3F;
    vram->base_address += size;
    return index;
}

/**
 * @brief Words a CLUT entry takes in VRAM for a CLUT pixel format.
 * @param format CLUT pixel format (CPSM).
 * @return One for format 0, two for the rest.
 */
static inline s32 clut_entry_words(s16 format)
{
    switch (format)
    {
    case 0:
        return 1;
    default:
        return 2;
    }
}

/**
 * @brief Allocate VRAM for a CLUT after the allocator's base address and record its TEX0 CBP and CPSM in a slot.
 *
 * A slot holds the upper word of TEX0: CBP (the address in 64-word blocks) at bit 37 and CPSM at bit 51.
 * @param vram VRAM allocator.
 * @param format CLUT pixel format (CPSM); a nonzero format takes two words per entry.
 * @param size Entry count.
 * @param slot Slot to record the allocation in, or LIB_VRAM_NEW_SLOT for the next free one.
 * @return The slot, or -1 when there's no slot or room left.
 */
extern "C" s16 func_004DC970(LibVramAllocator* vram, s16 format, s16 size, s32 slot)
{
    s32 index = (s16)slot;

    if (index == LIB_VRAM_NEW_SLOT)
    {
        index = vram->allocation_count++;

        if (vram->allocation_count >= vram->allocation_capacity)
        {
            return -1;
        }
    }

    u32 words = clut_entry_words(format);
    words *= size;

    if (vram->base_address + words >= vram->unk14)
    {
        return -1;
    }

    vram->allocations[index] = ((((u64)vram->base_address & ~0x3F) << 31) | ((u64)format << 51)) >> 32;
    words = (words + 0x3F) & ~0x3F;
    vram->base_address += words;
    return index;
}

/**
 * @brief Allocate an aligned area from the texture side of the VRAM allocator.
 * @param vram Allocator.
 * @param size Size in bytes.
 * @param alignment Alignment in bytes.
 * @param slot Slot to reuse, or -1 for a new one.
 * @return Slot of the area, or -1 when VRAM is full.
 */
extern "C" s16 func_004DCA70(LibVramAllocator* vram, u32 size, u32 alignment, s16 slot)
{
    s32 index = slot;

    vram->base_address = (vram->base_address + alignment - 1) & -alignment;

    if (index == -1)
    {
        index = vram->unk04_count++;

        if (vram->unk04_count >= vram->unk04_capacity)
        {
            return -1;
        }
    }

    if (vram->base_address + size >= vram->unk14)
    {
        return -1;
    }

    vram->unk04[index] = (u64)(vram->base_address >> 6);
    vram->base_address += (size + 63) & ~63;
    return index;
}

/**
 * @brief Reserve VRAM for a width x height image and record it in the image table.
 *
 * An image slot holds the lower word of TEX0: TBP0 (the address in 64-word blocks), TBW and PSM.
 * @param vram VRAM allocator.
 * @param format Pixel format (PSM).
 * @param width Image width in pixels.
 * @param height Image height in pixels.
 * @param slot Slot to record the allocation in, or LIB_VRAM_NEW_SLOT for the next free one.
 * @return The slot, or -1 when there's no slot or room left.
 */
extern "C" s16 func_004DCB30(LibVramAllocator* vram, s16 format, s16 width, s16 height, s32 slot)
{
    s32 index = (s16)slot;

    if (index == LIB_VRAM_NEW_SLOT)
    {
        index = vram->unk04_count++;

        if (vram->unk04_count >= vram->unk04_capacity)
        {
            return -1;
        }
    }

    u32 size = width * height;

    if (vram->base_address + size >= vram->unk14)
    {
        return -1;
    }

    vram->unk04[index] = (u64)((format << 20) | ((vram->base_address >> 6) | ((width & ~63) << 8)));
    size = (size + 0x3F) & ~0x3F;
    vram->base_address += size;
    return index;
}

/**
 * @brief Empty the allocator and make it start allocating at a VRAM page.
 * @param vram Allocator.
 * @param page First VRAM page to hand out.
 */
void lib_vram_reset(LibVramAllocator* vram, u32 page)
{
    vram->base_address = page * GS_VRAM_PAGE_WORDS;

    for (s32 i = 0; i < vram->unk04_capacity; i++)
    {
        vram->unk04[i] = 0;
    }

    for (s32 i = 0; i < vram->allocation_capacity; i++)
    {
        vram->allocations[i] = 0;
    }

    vram->unk04_count = 0;
    vram->allocation_count = 0;
}

/** @brief Free the allocation tables. */
LibVramAllocator::~LibVramAllocator()
{
    delete[] unk04;
    delete[] allocations;
}

/**
 * @brief Allocate the two tables, with the end address at 0x100000 words.
 * @param first_capacity Entries in unk04.
 * @param allocation_capacity Entries in allocations.
 */
LibVramAllocator::LibVramAllocator(s16 first_capacity, s16 allocation_capacity)
{
    unk04 = new (0) u32[first_capacity];
    allocations = new (0) u32[allocation_capacity];
    unk04_capacity = first_capacity;
    this->allocation_capacity = allocation_capacity;
    unk14 = 0x100000;
}

/**
 * @brief Store a new unk3E40 and rewrite the word the context's unk3E38 points at from its top half and unk3E44.
 * @param display Camera context; nothing happens without a packet at unk3E34.
 * @param value New unk3E40.
 */
extern "C" void func_004DCDA0(LibCameraContext* display, s32 value)
{
    if (display->unk3E34)
    {
        display->unk3E40 = value;
        *display->unk3E38 = (u32)(display->unk3E44 | ((display->unk3E40 >> 16) << 24));
    }
}

#define LIB_EFFECT_BUFFER_SIZE 0x5460
#define LIB_EFFECT_LEVEL_MAX 6

/**
 * @brief Set up the display's effect with the scales its level picked.
 *
 * Level zero turns the effect off and levels above six are clamped. Turning it on the first time allocates the two
 * effect buffers; if either allocation fails both are freed and the effect stays off.
 * @param display Display.
 * @param enabled Turn the effect on.
 * @param first_flag Effect flag.
 * @param second_flag Effect flag.
 * @param level Effect level.
 * @param mask Effect mask.
 * @param first_scale First scale.
 * @param second_scale Second scale.
 */
void func_004DCDE0(LibCameraContext* display, bool enabled, bool first_flag, bool second_flag, s32 level, u32 mask,
                   float first_scale, float second_scale)
{
    if (level == 0)
    {
        enabled = false;
    }

    if (level > LIB_EFFECT_LEVEL_MAX)
    {
        level = LIB_EFFECT_LEVEL_MAX;
    }

    display->effect_enabled = enabled;
    display->effect_first_flag = first_flag;
    display->effect_second_flag = second_flag;
    display->effect_level = level;
    display->effect_first_scale = first_scale;
    display->effect_second_scale = second_scale;
    display->effect_mask = mask;

    if (enabled && display->effect_buffers[0] == 0)
    {
        display->effect_buffers[0] = new (0) u8[LIB_EFFECT_BUFFER_SIZE];
        display->effect_buffers[1] = new (0) u8[LIB_EFFECT_BUFFER_SIZE];

        if (display->effect_buffers[0] == 0 || display->effect_buffers[1] == 0)
        {
            ::operator delete(display->effect_buffers[0]);
            ::operator delete(display->effect_buffers[1]);
            display->effect_buffers[0] = 0;
            display->effect_buffers[1] = 0;
            display->effect_enabled = 0;
        }
    }
}

/**
 * @brief Turn the display output on or off. Circuit 1 only comes on when the display allows it (0x3E64).
 * @param enabled Show read circuit 2.
 * @param circuit1 Also show read circuit 1.
 */
void LibCameraContext::set_output(bool enabled, bool circuit1)
{
    s32 i;

    if (enabled)
    {
        for (i = 0; i < LIB_DISPLAY_BUFFER_COUNT; i++)
        {
            display_environments[i].pmode.circuit2 = 1;

            if (circuit1)
            {
                if (unk3E64)
                {
                    display_environments[i].pmode.circuit1 = 1;
                }
            }
            else
            {
                display_environments[i].pmode.circuit1 = 0;
            }
        }
    }
    else
    {
        for (i = 0; i < LIB_DISPLAY_BUFFER_COUNT; i++)
        {
            display_environments[i].pmode.circuit1 = 0;
            display_environments[i].pmode.circuit2 = 0;
        }
    }
}

/** @brief Rebuild the scaled display's packets, if it's scaled and has a draw area. */
void LibCameraContext::refresh_scaled_packets()
{
    if (display_area.scaled && display_area.width > 0 && display_area.height > 0)
    {
        build_scaled_packets();
    }
}

/**
 * @brief Offset a draw environment's contexts by half a pixel on odd fields.
 * @param environment Environment whose context-1 and context-2 offsets are set.
 * @param field Field being drawn.
 */
static inline void set_half_offset(LibDrawEnvironment* environment, u32 field)
{
    sceGsSetHalfOffset(&environment->context1, GS_COORDINATE_CENTRE, GS_COORDINATE_CENTRE, field);
    sceGsSetHalfOffset2(&environment->context2, GS_COORDINATE_CENTRE, GS_COORDINATE_CENTRE, field);
}

/**
 * @brief Wait for the next field and set the draw buffers' half-pixel offsets for it.
 * @param frame Render iteration, which picks the draw buffer.
 * @return Field the frame is drawn for (always 0 for progressive output).
 */
u32 LibCameraContext::wait_for_field(s32 frame)
{
    ResidentInputSystem* input = resident_system_get_input(&g_system);
    u32 field;

    if (unk3E68 != 0)
    {
        unk3E68--;
    }

    if (unk3E65 != 0 && frame >= 0)
    {
        shown_buffers[unk3E69 ^ 1] = (frame - 1) % LIB_DISPLAY_BUFFER_COUNT;
    }

    if (unk3E66 != 0)
    {
        shown_buffers[0] = (frame - 1) % LIB_DISPLAY_BUFFER_COUNT;
    }

    unk3E6B = 1;
    field = resident_input_wait_vblank(input, 0) ^ 1;

    if (resident_get_system()->progressive)
    {
        field = 0;
    }

    if (display_area.scaled)
    {
        return field;
    }

    unk3E50 = field ^ 1;

    if (unk3E65 != 0)
    {
        field = unk3E69;
        unk3E69 = field ^ 1;
    }

    if (unk3E66 != 0)
    {
        unk3E69 = 0;
        field = 0;
    }

    // TODO: display_area.scaled was already handled above; this second test is the only shape I found that matches.
    if (!display_area.scaled)
    {
        unk3E4C = field;

        if (frame_buffer_count == LIB_DISPLAY_BUFFER_COUNT)
        {
            switch (frame % LIB_DISPLAY_BUFFER_COUNT)
            {
            case 0:
                set_half_offset(&buffers[0].environment, field);
                break;
            case 1:
                set_half_offset(&buffers[1].environment, field);
                break;
            case 2:
                set_half_offset(&buffers[2].environment, field);
                break;
            }
        }
        else if (frame & 1)
        {
            set_half_offset(&buffers[1].environment, field);
            set_half_offset(&environments[1], field);
        }
        else
        {
            set_half_offset(&buffers[0].environment, field);
            set_half_offset(&environments[0], field);
        }
    }

    return field;
}

/**
 * @brief Rebuild the clear packets of a screen's two draw buffers in a colour: the first at the screen's size, the
 *        second at its view size, both centred, with the depth test of the second buffer's first context.
 * @param display Display that owns the screen.
 * @param index Screen index.
 * @param red Red component.
 * @param green Green component.
 * @param blue Blue component.
 * @param alpha Alpha component.
 */
extern "C" void func_004DD310(LibCameraContext* display, s32 index, u8 red, u8 green, u8 blue, u8 alpha)
{
    s16 width = display->screens[index].width;
    s16 height = display->screens[index].height;
    s32 depth_method = display->screens[index].buffers[1].environment.context1.test.depth_method;

    display->func_004DB600(&display->screens[index].buffers[0].clear, depth_method,
                           GS_COORDINATE_CENTRE - (width >> 1), GS_COORDINATE_CENTRE - (height >> 1), width, height,
                           red, green, blue, alpha, 0);
    width = display->screens[index].view_width;
    height = display->screens[index].view_height;
    display->func_004DB600(&display->screens[index].buffers[1].clear, depth_method,
                           GS_COORDINATE_CENTRE - (width >> 1), GS_COORDINATE_CENTRE - (height >> 1), width, height,
                           red, green, blue, alpha, 0);
}

/** Number of A+D register writes that fill an object after its GIF tag. */
#define LIB_AD_WRITE_COUNT(type) ((sizeof(type) - sizeof(GsGifTag)) / sizeof(unsigned __int128))

/**
 * @brief Count the VRAM pages a buffer takes.
 * @param bytes Bytes per pixel.
 * @param width Width in pixels.
 * @param height Height in pixels.
 * @return Pages, rounded down.
 */
static inline s32 lib_vram_pages(s32 bytes, s16 width, s16 height)
{
    return height * (bytes * width) / GS_VRAM_PAGE_BYTES;
}

/**
 * @brief Count the VRAM pages a frame buffer takes. 16-bit formats take two bytes a pixel, the rest four.
 * @param pixel_format GS pixel format.
 * @param width Width in pixels.
 * @param height Height in pixels.
 * @return Pages, rounded down.
 */
static inline s32 lib_buffer_pages(s16 pixel_format, s16 width, s16 height)
{
    return lib_vram_pages(pixel_format == GS_PSMCT16 || pixel_format == GS_PSMCT16S ? 2 : 4, width, height);
}

/**
 * @brief Configure one of the display's screens. Progressive output has no second read circuit, so a circuit-2
 *        screen is left alone there.
 * @param index Screen index.
 * @param enabled Nonzero to show the screen.
 * @param unk3 Stored at 0xA53.
 * @param circuit1 Show the screen on read circuit 1.
 * @param circuit2 Show the screen on read circuit 2.
 * @param unk6 Stored at 0xA56.
 * @param field Interlaced field the screen is shown in.
 * @param pixel_format Pixel format of the screen's buffers.
 * @param width Screen width in pixels.
 * @param height Screen height in pixels.
 */
void LibCameraContext::configure_screen(s32 index, u8 enabled, u8 unk3, u8 circuit1, u8 circuit2, u8 unk6, u8 field, s16 pixel_format, s16 width, s16 height)
{
    if (resident_get_system()->progressive && circuit2)
    {
        return;
    }

    screens[index].unkA51 = 0;
    screens[index].unkA57 = 0;
    screens[index].enabled = enabled;
    screens[index].unkA53 = unk3;
    screens[index].circuit1 = circuit1;
    screens[index].circuit2 = circuit2;
    screens[index].unkA56 = unk6;
    screens[index].pixel_format = pixel_format;
    screens[index].width = width;
    screens[index].height = height;
    screens[index].field = field;
}

/**
 * @brief Show the field that's starting: point the read circuits at the screens drawn for it and, when the display
 *        is scaled and no screen is on circuit 2, send the packets that draw the scaled area.
 * @param field Interlaced field (0 or 1) from GS CSR.
 */
void LibCameraContext::vblank(s32 field)
{
    bool circuit2_screen;
    s32 i;
    LibDisplayRegisters* registers;

    if (resident_get_system()->progressive)
    {
        return;
    }

    if (display_area.scaled)
    {
        circuit2_screen = false;

        for (i = 0; i < LIB_DISPLAY_SCREEN_COUNT; i++)
        {
            if (screens[i].enabled && screens[i].circuit2)
            {
                circuit2_screen = true;

                if (screens[i].field == field)
                {
                    if (screens[i].unkA57)
                    {
                        GS_DISPFB2 = *(u64*)&screens[i].display_environment.framebuffer;
                        GS_DISPLAY2 = *(u64*)&screens[i].display_environment.display;
                    }
                    else
                    {
                        GS_DISPFB2 = *(u64*)&display_environments[0].framebuffer;
                        GS_DISPLAY2 = *(u64*)&display_environments[0].display;
                    }
                }
            }

            if (screens[i].enabled && screens[i].field == field && screens[i].unkA51 && screens[i].circuit1)
            {
                GS_DISPFB1 = *(u64*)&screens[i].display_environment.framebuffer;
                GS_DISPLAY1 = *(u64*)&screens[i].display_environment.display;
            }
        }

        if (!unk3E6B && unk3E6A && packet_queue != 0 && !circuit2_screen && !func_004DBD80(packet_queue) && packet_queue->enabled)
        {
            func_004DC4F0(packet_queue, 4, 0, &buffers[1], 0, 0);
            func_004DC4F0(packet_queue, 2, 0, packets[packet_set][field] + 0x40, packet_sizes[packet_set][field], 0);

            if (unk3E48)
            {
                func_004DC4F0(packet_queue, 2, 0, unk3E34, unk3E3C, 0);
            }

            if (unk3E30 == 2)
            {
                send_packet_list(field, false);
            }
        }
    }
    else if (unk3E66 && !unk3E68)
    {
        blend_environments[shown_buffers[0]].pmode.alpha = field ? (u8)(blend_field_alpha + 0x80) : blend_field_alpha;
        sceGsPutDispEnv(&blend_environments[shown_buffers[0]]);

        if (unk3E64)
        {
            registers = &blend_registers[shown_buffers[0]];
            GS_DISPFB1 = registers->framebuffer;
            GS_DISPLAY1 = registers->display;
        }
    }
    else
    {
        sceGsPutDispEnv(&display_environments[shown_buffers[field]]);

        if (unk3E64)
        {
            registers = &circuit1_registers[shown_buffers[field ^ 1]];
            GS_DISPFB1 = registers->framebuffer;
            GS_DISPLAY1 = registers->display;
        }
    }
}

/**
 * @brief Check whether a screen shows the other field.
 * @param screen Screen.
 * @param field Field being drawn.
 * @return True when the screen's field differs.
 */
static inline bool lib_screen_off_field(const LibDisplayScreen* screen, s32 field)
{
    return !(screen->field == field);
}

/**
 * @brief Finish a render iteration: send its draw packets to the queue and pick the buffers to show.
 * @param frame Render iteration.
 * @param queue Packet queue the frame's packets go to.
 */
void LibCameraContext::flip(s32 frame, LibPacketQueue* queue)
{
    s32 field;

    packet_queue = queue;

    if (display_area.scaled)
    {
        unk3E6A = 0;
        unk3E6B = 0;
        field = resident_input_wait_vblank(resident_system_get_input(&g_system), -1);

        if (resident_get_system()->progressive)
        {
            field = 0;
        }

        if (unk3E67)
        {
            func_004DC4F0(queue, 4, 0, &buffers[1], 0, 0);
            func_004DC4F0(queue, 2, 0, packets[packet_set][field] + 0x40, packet_sizes[packet_set][field], 0);

            if (unk3E78)
            {
                for (s32 i = 0; i < unk3E78; i++)
                {
                    s32 slot = field + i * 2 + 6;

                    func_004DC4F0(queue, 2, 0, packets[unk3E7A][slot] + 0x40, packet_sizes[unk3E7A][slot], 0);
                }
            }

            if (unk3E48)
            {
                func_004DC4F0(queue, 2, 0, unk3E34, unk3E3C, 0);
            }
        }

        if (list_buffers[0] != 0)
        {
            send_list_set = unk3E18;
            send_list_count = unk3E14;
            send_packet_list(field, false);
        }

        sceGsPutDispEnv(&display_environments[0]);

        if (unk3E67)
        {
            for (s32 i = 0; i < LIB_DISPLAY_SCREEN_COUNT; i++)
            {
                if (screens[i].enabled && screens[i].circuit2 && lib_screen_off_field(&screens[i], field))
                {
                    func_004DC4F0(queue, 4, 0, &screens[i].buffers[0], 0, 0);
                    func_004DC4F0(queue, 2, 0, packets[packet_set][i + 2] + 0x40, packet_sizes[packet_set][i + 2], 0);

                    if (unk3E78)
                    {
                        for (s32 j = 0; j < unk3E78; j++)
                        {
                            s32 slot = (field ^ 1) + j * 2 + 6;

                            func_004DC4F0(queue, 2, 0, packets[unk3E7A][slot] + 0x40, packet_sizes[unk3E7A][slot], 0);
                        }
                    }

                    if (unk3E48)
                    {
                        func_004DC4F0(queue, 2, 0, unk3E34, unk3E3C, 0);
                    }

                    screens[i].unkA57 = 1;
                }
                else
                {
                    screens[i].unkA57 = 0;
                }
            }
        }
        else
        {
            for (s32 i = 0; i < LIB_DISPLAY_SCREEN_COUNT; i++)
            {
                if (screens[i].enabled && screens[i].circuit2 && lib_screen_off_field(&screens[i], field))
                {
                    screens[i].unkA57 = 1;
                }
                else
                {
                    screens[i].unkA57 = 0;
                }
            }
        }

        if (list_buffers[0] != 0)
        {
            if (unk3E30 == 1)
            {
                send_packet_list(field ^ 1, true);
            }

            unk3E18 ^= 1;
            unk3E14 = 0;
            unk3E20 = list_buffers[unk3E18 * 2] + 0x40;
            unk3E24 = list_buffers[unk3E18 * 2 + 1] + 0x40;

            for (s32 i = 0; i < unk3E10; i++)
            {
                list_sizes[unk3E18 * 2][i] = 0;
                list_sizes[unk3E18 * 2 + 1][i] = 0;
            }
        }

        func_004DC4F0(queue, 4, 0, &buffers[0], 0, 0);
        current_buffer = 0;

        for (s32 i = 0; i < LIB_DISPLAY_SCREEN_COUNT; i++)
        {
            if (screens[i].enabled && screens[i].field == field && screens[i].unkA51)
            {
                GS_DISPFB1 = *(u64*)&screens[i].display_environment.framebuffer;
                GS_DISPLAY1 = *(u64*)&screens[i].display_environment.display;
            }
        }

        return;
    }

    FlushCache(0);

    if (frame_buffer_count == 2)
    {
        if (frame & 1)
        {
            current_buffer = 1;
            sceGsPutDrawEnv(&buffers[1].environment.gif_tag);

            if (!unk3E65)
            {
                sceGsPutDispEnv(&display_environments[1]);
            }
        }
        else
        {
            current_buffer = 0;
            sceGsPutDrawEnv(&buffers[0].environment.gif_tag);

            if (!unk3E65)
            {
                sceGsPutDispEnv(&display_environments[0]);
            }
        }
    }
    else
    {
        s32 index = frame % 3;

        if (unk3E65)
        {
            switch (index)
            {
                case 0:
                    sceGsPutDrawEnv(&buffers[0].environment.gif_tag);
                    break;
                case 1:
                    sceGsPutDrawEnv(&buffers[1].environment.gif_tag);
                    break;
                case 2:
                    sceGsPutDrawEnv(&buffers[2].environment.gif_tag);
                    break;
            }
        }
        else if (unk3E66 && !unk3E68)
        {
            switch (index)
            {
                case 0:
                    if (unk3E64)
                    {
                        GS_DISPFB1 = blend_registers[0].framebuffer;
                        GS_DISPLAY1 = blend_registers[0].display;
                    }

                    sceGsPutDispEnv(&blend_environments[0]);
                    sceGsPutDrawEnv(&buffers[1].environment.gif_tag);
                    break;
                case 1:
                    if (unk3E64)
                    {
                        GS_DISPFB1 = blend_registers[1].framebuffer;
                        GS_DISPLAY1 = blend_registers[1].display;
                    }

                    sceGsPutDispEnv(&blend_environments[1]);
                    sceGsPutDrawEnv(&buffers[2].environment.gif_tag);
                    break;
                case 2:
                    if (unk3E64)
                    {
                        GS_DISPFB1 = blend_registers[2].framebuffer;
                        GS_DISPLAY1 = blend_registers[2].display;
                    }

                    sceGsPutDispEnv(&blend_environments[2]);
                    sceGsPutDrawEnv(&buffers[0].environment.gif_tag);
                    break;
            }
        }
        else
        {
            switch (index)
            {
                case 0:
                    if (unk3E64)
                    {
                        GS_DISPFB1 = circuit1_registers[2].framebuffer;
                        GS_DISPLAY1 = circuit1_registers[2].display;
                    }

                    sceGsPutDispEnv(&display_environments[0]);
                    sceGsPutDrawEnv(&buffers[1].environment.gif_tag);
                    break;
                case 1:
                    if (unk3E64)
                    {
                        GS_DISPFB1 = circuit1_registers[0].framebuffer;
                        GS_DISPLAY1 = circuit1_registers[0].display;
                    }

                    sceGsPutDispEnv(&display_environments[1]);
                    sceGsPutDrawEnv(&buffers[2].environment.gif_tag);
                    break;
                case 2:
                    if (unk3E64)
                    {
                        GS_DISPFB1 = circuit1_registers[1].framebuffer;
                        GS_DISPLAY1 = circuit1_registers[1].display;
                    }

                    sceGsPutDispEnv(&display_environments[2]);
                    sceGsPutDrawEnv(&buffers[0].environment.gif_tag);
                    break;
            }
        }
    }
}

/**
 * @brief Send one field's packet list from send_list_set. Entries flagged in unk3E08 are drawn with
 *        environments[0]; the draw environment is put back when the flagged run ends.
 * @param field Interlaced field whose list is sent.
 * @param per_screen Put back the environments of the field's circuit-2 screens instead of buffers[1]'s.
 */
void LibCameraContext::send_packet_list(s32 field, bool per_screen)
{
    s32 list = send_list_set * 2 + field;
    s32 count;
    s32 i;
    s32 j;
    bool alternate;

    if (list_buffers[list] == 0)
    {
        return;
    }

    count = send_list_count;
    alternate = false;

    for (i = 0; i < count; i++)
    {
        if (unk3E08[send_list_set][i] != 0)
        {
            if (!alternate)
            {
                func_004DC4F0(packet_queue, 2, 0, environments, sizeof(LibDrawEnvironment) / sizeof(unsigned __int128), 0);
                alternate = true;
            }
        }
        else if (alternate)
        {
            if (per_screen)
            {
                for (j = 0; j < LIB_DISPLAY_SCREEN_COUNT; j++)
                {
                    if (screens[j].enabled && screens[j].circuit2 && screens[j].field == field)
                    {
                        func_004DC4F0(packet_queue, 4, 0, &screens[j].buffers[0], 0, 0);
                    }
                }
            }
            else
            {
                func_004DC4F0(packet_queue, 4, 0, &buffers[1], 0, 0);
            }

            alternate = false;
        }

        func_004DC4F0(packet_queue, 2, 0, list_packets[list][i], list_sizes[list][i], 0);
    }
}

/** @brief Send the ready packet, once, if there is one and a packet queue to send it to. */
void LibCameraContext::send_ready_packet()
{
    if (packet_queue != 0 && ready_sizes[ready_index] != 0 && ready_packets[ready_index] != 0)
    {
        func_004DC4F0(packet_queue, 2, 0, ready_packets[ready_index], ready_sizes[ready_index], 0);
        ready_packets[ready_index] = 0;
    }
}

/**
 * @brief Set the rectangle of a screen that is drawn to.
 * @param index Screen index.
 * @param x Left edge.
 * @param y Top edge.
 * @param width Width in pixels.
 * @param height Height in pixels.
 */
void LibCameraContext::set_screen_view(s32 index, s32 x, s32 y, s32 width, s32 height)
{
    screens[index].view_x = x;
    screens[index].view_y = y;
    screens[index].view_width = width;
    screens[index].view_height = height;
}

/** @brief Build the packets that draw the scaled draw area onto each screen. */
void LibCameraContext::build_scaled_packets()
{
    s32 set = packet_set ^ 1;
    u32 depth_mask = 0xFFFF;

    if (display_area.depth_format == 0x30)
    {
        depth_mask = 0xFFFFFFFF;
    }
    else if (display_area.depth_format == 0x31)
    {
        depth_mask = 0xFFFFFF;
    }

    for (s32 i = 0; i < 2; i++)
    {
        packet_sizes[set][i] = func_004DEA70(
            this, packets[set][i] + 0x40, i != 0, buffers[0].environment.context2.frame.base_pointer,
            display_area.unk10, display_area.width, display_area.height, display_area.base_width,
            display_area.base_height, depth_mask, blend_enabled, (s32)(128.0f * blend_alpha), 0, 0, 0, 1, 0, 0, -1, -1);
    }

    for (s32 i = 0; i < LIB_DISPLAY_SCREEN_COUNT; i++)
    {
        LibDisplayScreen* screen = &screens[i];

        if (!screen->enabled)
        {
            continue;
        }

        u8* packet = packets[set][i + 2] + 0x40;

        if (screen->unkA53)
        {
            packet_sizes[set][i + 2] = func_004DEA70(
                this, packet, screen->field,
                screen->buffers[1].environment.context2.frame.base_pointer, screen->pixel_format, screen->view_width,
                screen->view_height, screen->width, screen->height, depth_mask, blend_enabled,
                (s32)(128.0f * blend_alpha), 0, 0, 0, 1, 0, 0, -1, -1);
        }
        else
        {
            packet_sizes[set][i + 2] = func_004DEA70(
                this, packet, screen->field, buffers[0].environment.context2.frame.base_pointer,
                display_area.unk10, screen->view_width, screen->view_height, screen->width, screen->height,
                depth_mask, blend_enabled, (s32)(128.0f * blend_alpha), 0, 0, 0, 1, 0, 0, -1, -1);
        }
    }

    FlushCache(0);
    packet_set ^= 1;
}

/** Packet head of func_004DF270: the context-2 setup and the sprite strips' GIF tag. */
struct LibAlphaFillHead
{
    GsGifTag setup_tag;
    GsRegisterValue frame;
    GsRegisterValue frame_alpha;
    GsRegisterValue test;
    GsRegisterValue depth_buffer;
    GsRegisterValue primitive;
    GsRegisterValue color;
    GsGifTag strip_tag;
};

/** Packet tail of func_004DF270: restores context 2's frame and depth buffers. */
struct LibAlphaFillTail
{
    GsGifTag tag;
    GsRegisterValue frame;
    GsRegisterValue depth_buffer;
};

extern "C" u32 func_004DF270(LibCameraContext* display, LibAlphaFillHead* head, s32 width, s32 height, s32 alpha,
                             u32 depth);

/**
 * @brief Build the display effect's packet in the next effect buffer: for each level, an alpha fill and a copy of the
 * frame offset around a circle, a first pass and an optional second pass with its own depths.
 * @param display Display.
 */
extern "C" void func_004DE500(LibCameraContext* display)
{
    if (!display->effect_enabled && display->effect_level != 0)
    {
        return;
    }

    display->unk3CB0 ^= 1;
    display->unk3C90[display->unk3CB0] = 0;
    u8* packet = display->effect_buffers[display->unk3CB0];

    if (packet == 0)
    {
        return;
    }

    u32 size = 0;
    u32 depth_mask = 0xFFFF;

    if (display->display_area.depth_format == GS_PSMZ32)
    {
        depth_mask = 0xFFFFFFFF;
    }
    else if (display->display_area.depth_format == GS_PSMZ24)
    {
        depth_mask = 0xFFFFFF;
    }

    if (display->effect_first_flag)
    {
        u32 count = func_004DF270(display, reinterpret_cast<LibAlphaFillHead*>(packet), display->display_area.width,
                                  display->display_area.height, 0, depth_mask);
        packet += count * 16;
        size += count;
    }

    for (s32 i = 0; i < display->effect_level; i++)
    {
        float radius = display->effect_first_scale +
            i * (display->effect_second_scale - display->effect_first_scale) / (display->effect_level - 1);
        float angle = TWO_PI * i;
        s32 x = radius * (16.0f * cosf_guess(angle / display->effect_level));
        s32 y = radius * (16.0f * sinf_guess(angle / display->effect_level));
        u32 count;

        if (display->effect_first_flag)
        {
            count = func_004DF270(display, reinterpret_cast<LibAlphaFillHead*>(packet), display->display_area.width,
                                  display->display_area.height, i + 0x40, display->effect_first_depths[i]);
            packet += count * 16;
            size += count;
            count = func_004DEA70(display, packet, 0, display->buffers[0].environment.context2.frame.base_pointer,
                                  display->display_area.unk10, display->display_area.width, display->display_area.height,
                                  display->display_area.width, display->display_area.height,
                                  display->effect_first_depths[i], 1, 0x80, x, y, i + 0x40,
                                  i == display->effect_level - 1 && !display->effect_second_flag, 0, 0, -1, -1);
        }
        else
        {
            count = func_004DEA70(display, packet, 0, display->buffers[0].environment.context2.frame.base_pointer,
                                  display->display_area.unk10, display->display_area.width, display->display_area.height,
                                  display->display_area.width, display->display_area.height,
                                  display->effect_first_depths[i], 1, 0x40, x, y, 0,
                                  i == display->effect_level - 1 && !display->effect_second_flag, 0, 0, -1, -1);
        }

        packet += count * 16;
        size += count;
    }

    if (display->effect_second_flag)
    {
        u32 count = func_004DF270(display, reinterpret_cast<LibAlphaFillHead*>(packet), display->display_area.width,
                                  display->display_area.height, 0x80, display->effect_mask);
        packet += count * 16;
        size += count;
        float alpha = 0.75f;

        for (s32 i = 0; i < display->effect_level; i++)
        {
            float radius = display->effect_first_scale +
                i * (display->effect_second_scale - display->effect_first_scale) / (display->effect_level - 1);
            float angle = TWO_PI * i;
            s32 x = radius * (24.0f * lib_cosine_degree9(angle / display->effect_level));
            s32 y = radius * (24.0f * lib_sine_degree9(angle / display->effect_level));
            count = func_004DF270(display, reinterpret_cast<LibAlphaFillHead*>(packet), display->display_area.width,
                                  display->display_area.height, 0, display->effect_second_depths[i]);
            packet += count * 16;
            size += count;
            count = func_004DEA70(display, packet, 0, display->buffers[0].environment.context2.frame.base_pointer,
                                  display->display_area.unk10, display->display_area.width, display->display_area.height,
                                  display->display_area.width, display->display_area.height, depth_mask, 1,
                                  (s32)(128.0f * alpha), x, y, 1, i == display->effect_level - 1 ? 1 : 0, 0, 0, -1, -1);
            packet += count * 16;
            size += count;
        }
    }

    display->unk3CA8[display->unk3CB0] = display->effect_buffers[display->unk3CB0];
    display->unk3C90[display->unk3CB0] = size;
    FlushCache(0);
}

/**
 * @brief Pack a sprite corner for the XYZ2 register.
 * @param x Horizontal position, in 1/16 pixels.
 * @param y Vertical position, in 1/16 pixels.
 * @param z Depth.
 * @return Register value.
 */
static inline u64 lib_copy_rect_xyz(s32 x, s32 y, u32 z)
{
    return (s64)x | (s64)y << 16 | (u64)z << 32;
}

/** Packet head of func_004DEA70: context 2's texture, blend and depth setup. */
struct LibCopyRectHead
{
    GsGifTag setup_tag;
    GsRegisterValue frame_alpha;
    GsRegisterValue texture1;
    GsRegisterValue clamp;
    GsRegisterValue alpha;
    GsRegisterValue depth_buffer;
    GsRegisterValue test;
};

/**
 * @brief Build a packet that draws a rectangle of one of the display's buffers back into it as 32-pixel textured
 * sprite strips, scaled from the buffer size to the draw size, optionally offset and alpha blended.
 * @param display Display.
 * @param packet Packet to fill.
 * @param field Interlaced field the packet draws.
 * @param frame_base Frame buffer page.
 * @param pixel_format Frame buffer pixel format.
 * @param width Width drawn.
 * @param height Height drawn.
 * @param base_width Width of the buffer drawn from.
 * @param base_height Height of the buffer drawn from.
 * @param depth_mask Depth the sprites are drawn at.
 * @param blend Nonzero to blend with the texture's alpha.
 * @param alpha Blend alpha, 0x80 for one.
 * @param unk12 Horizontal offset in 1/16 pixels.
 * @param unk13 Vertical offset in 1/16 pixels, halved.
 * @param unk14 Alpha test reference, or zero for no alpha test.
 * @param unk15 Nonzero to end the packet with an EOP tag.
 * @param x Rectangle left edge.
 * @param y Rectangle top edge.
 * @param rect_width Rectangle width, or -1 for the draw width.
 * @param rect_height Rectangle height, or -1 for the draw height.
 * @return Packet size in quadwords.
 */
extern "C" u32 func_004DEA70(LibCameraContext* display, u8* packet, u8 field, u32 frame_base, s16 pixel_format, s16 width,
                             s16 height, s16 base_width, s16 base_height, u32 depth_mask, u8 blend, s32 alpha, s32 unk12,
                             s32 unk13, s32 unk14, u8 unk15, s32 x, s32 y, s32 rect_width, s32 rect_height)
{
    u64* cursor = reinterpret_cast<u64*>(packet);

    if (rect_width == -1)
    {
        rect_width = width;
    }

    if (rect_height == -1)
    {
        rect_height = height;
    }

    s32 strips = (rect_width + 31) / 32;
    float strip_width = 512.0f * base_width / width;
    u32 texture_base = frame_base * GS_VRAM_PAGE_BYTES / 256;
    s32 scaled_height = rect_height * (base_height * 16) / height;
    s32 scaled_x = base_width * (x * 16) / width;
    s32 scaled_y = base_height * (y * 16) / height;
    s32 format = pixel_format;
    LibCopyRectHead* head = reinterpret_cast<LibCopyRectHead*>(packet);
    head->setup_tag.tag = GIF_TAG_NREG(1) | 10;
    head->setup_tag.registers = 0;
    head->setup_tag.fields.register0 = GIF_REGISTER_AD;
    head->frame_alpha.data = 0;
    head->frame_alpha.address = GS_REGISTER_FBA_2;
    head->texture1.data = display->display_area.unk17 ? (u64)0x61 : (u64)1;
    head->texture1.address = GS_REGISTER_TEX1_2;
    head->clamp.data = 5;
    head->clamp.address = GS_REGISTER_CLAMP_2;
    head->alpha.data = GS_ALPHA_NORMAL;
    head->alpha.address = GS_REGISTER_ALPHA_2;
    head->depth_buffer.data = *reinterpret_cast<const u32*>(&display->buffers[0].environment.context1.depth_buffer) | ((u64)1 << 32);
    head->depth_buffer.address = GS_REGISTER_ZBUF_2;

    if (unk14 != 0)
    {
        head->test.data = (s32)(unk14 << 4 | 0x5000B);
        head->test.address = GS_REGISTER_TEST_2;
        cursor += sizeof(LibCopyRectHead) / sizeof(u64);
    }
    else
    {
        head->test.data = 0x50000;
        head->test.address = GS_REGISTER_TEST_2;
        cursor += sizeof(LibCopyRectHead) / sizeof(u64);
    }

    *cursor++ = (s32)((blend ? 0x40 : 0) | 0x316);
    *cursor++ = GS_REGISTER_PRIM;

    if (blend && unk14 == 0)
    {
        *cursor++ = (s32)(format << 20 | (texture_base | (width / 64) << 14) | 10 << 26) | GS_TEX0_TH(10);
    }
    else
    {
        *cursor++ = (s32)(format << 20 | (texture_base | (width / 64) << 14) | 10 << 26) | GS_TEX0_TH(10) | GS_TEX0_TCC;
    }

    *cursor++ = GS_REGISTER_TEX0_2;
    *cursor++ = (u64)0x80 << 32 | 0x8080;
    *cursor++ = GS_REGISTER_TEXA;
    *cursor++ = (u32)(alpha << 24 | 0x808080);
    *cursor++ = GS_REGISTER_RGBAQ;
    s32 field_offset = field * 8 * height / base_height;
    s32 left = GS_COORDINATE_CENTRE - (base_width >> 1);
    float position = (left << 4) + unk12;
    s32 top = GS_COORDINATE_CENTRE - (base_height >> 1);
    top = (top << 4) + unk13 / 2;
    GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor);
    tag->tag = strips | GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_UV;
    tag->fields.register1 = GIF_REGISTER_XYZ2;
    tag->fields.register2 = GIF_REGISTER_UV;
    tag->fields.register3 = GIF_REGISTER_XYZ2;
    cursor += 2;

    if (unk12 != 0 || unk13 != 0)
    {
        for (s32 i = 0; i < strips; i++)
        {
            s32 offset = i * 32;
            s32 u = x + i * 32;

            if (rect_width < (i + 1) * 32)
            {
                s32 w = rect_width - offset;
                *cursor++ = (s32)(((field_offset + y * 16) << 16) | u * 16);
                *cursor++ = lib_copy_rect_xyz(position + scaled_x, top + scaled_y, depth_mask);
                *cursor++ = (s32)(((x + (w + offset)) * 16 - 8) | ((field_offset + height * 16 - 8 + y * 16) << 16));
                *cursor++ = lib_copy_rect_xyz(16.0f * w * base_width / width + (position + scaled_x), scaled_height + (top + scaled_y), depth_mask);
            }
            else
            {
                *cursor++ = (s32)(((field_offset + y * 16) << 16) | u * 16);
                *cursor++ = lib_copy_rect_xyz(position + scaled_x, top + scaled_y, depth_mask);
                *cursor++ = (s32)(((x + (i + 1) * 32) * 16 - 8) | ((field_offset + height * 16 - 8 + y * 16) << 16));
                *cursor++ = lib_copy_rect_xyz(strip_width + (position + scaled_x), scaled_height + (top + scaled_y), depth_mask);
            }

            position += strip_width;
        }
    }
    else
    {
        for (s32 i = 0; i < strips; i++)
        {
            s32 offset = i * 32;
            s32 u = x + i * 32;

            if (rect_width < (i + 1) * 32)
            {
                s32 w = rect_width - offset;
                *cursor++ = (s32)(((field_offset + y * 16) << 16) | u * 16);
                *cursor++ = lib_copy_rect_xyz(position + scaled_x, top + scaled_y, depth_mask);
                *cursor++ = (s32)((x + (w + offset)) * 16 | ((field_offset + (y + rect_height) * 16) << 16));
                *cursor++ = lib_copy_rect_xyz(16.0f * w * base_width / width + (position + scaled_x), scaled_y + (top + scaled_height), depth_mask);
            }
            else
            {
                *cursor++ = (s32)(((field_offset + y * 16) << 16) | u * 16);
                *cursor++ = lib_copy_rect_xyz(position + scaled_x, top + scaled_y, depth_mask);
                *cursor++ = (s32)((x + (i + 1) * 32) * 16 | ((field_offset + (y + rect_height) * 16) << 16));
                *cursor++ = lib_copy_rect_xyz(scaled_x + (position + strip_width), scaled_y + (top + scaled_height), depth_mask);
            }

            position += strip_width;
        }
    }

    tag = reinterpret_cast<GsGifTag*>(cursor);
    tag->tag = GIF_TAG_NREG(1) | 1;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_AD;
    cursor += 2;
    *cursor++ = 0x5000B;
    *cursor++ = GS_REGISTER_TEST_2;

    if (unk15)
    {
        *cursor++ = GIF_TAG_EOP;
        *cursor++ = 0;
    }

    return (u32)((u8*)cursor - packet) >> 4;
}

/**
 * @brief Build a packet that writes an alpha value into the frame buffer wherever the depth test against a depth
 * passes, with sprites 64 pixels wide over a centred area. Only the alpha channel and no depth are written.
 * @param display Display whose first buffer's frame and depth buffer context 2 uses.
 * @param head Packet to build.
 * @param width Area width in pixels.
 * @param height Area height in pixels.
 * @param alpha Alpha value to write.
 * @param depth Depth the sprites are drawn at.
 * @return Packet size in quadwords.
 */
extern "C" u32 func_004DF270(LibCameraContext* display, LibAlphaFillHead* head, s32 width, s32 height, s32 alpha,
                             u32 depth)
{
    u64* vertex = reinterpret_cast<u64*>(head);
    head->setup_tag.tag = GIF_TAG_NREG(1) | 6;
    head->setup_tag.registers = 0;
    head->setup_tag.fields.register0 = GIF_REGISTER_AD;
    head->frame.data =
        *reinterpret_cast<const u64*>(&display->buffers[0].environment.context1.frame) | ((u64)0xFFFFFF << 32);
    head->frame.address = GS_REGISTER_FRAME_2;
    head->frame_alpha.data = 0;
    head->frame_alpha.address = GS_REGISTER_FBA_2;
    head->test.data = 0x50000;
    head->test.address = GS_REGISTER_TEST_2;
    head->depth_buffer.data =
        *reinterpret_cast<const u32*>(&display->buffers[0].environment.context1.depth_buffer) | ((u64)1 << 32);
    head->depth_buffer.address = GS_REGISTER_ZBUF_2;
    head->primitive.data = 0x206;
    head->primitive.address = GS_REGISTER_PRIM;
    head->color.data = (u32)((alpha << 24) | 0x10101);
    head->color.address = GS_REGISTER_RGBAQ;
    s32 left = (GS_COORDINATE_CENTRE - (width >> 1)) * 16;
    s32 top = (GS_COORDINATE_CENTRE - (height >> 1)) * 16;
    head->strip_tag.tag = (width + 63) / 64 | GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST;
    head->strip_tag.registers = 0;
    head->strip_tag.fields.register0 = GIF_REGISTER_XYZ2;
    head->strip_tag.fields.register1 = GIF_REGISTER_XYZ2;
    vertex += sizeof(LibAlphaFillHead) / sizeof(u64);

    for (s32 x = 0; x < width; x += 64)
    {
        vertex[0] = (s64)(left + x * 16) | (s64)top << 16 | (u64)depth << 32;
        vertex[1] = (s64)(left + (x + 64) * 16) | (s64)(top + height * 16) << 16 | (u64)depth << 32;
        vertex += 2;
    }

    LibAlphaFillTail* tail = reinterpret_cast<LibAlphaFillTail*>(vertex);
    tail->tag.tag = GIF_TAG_NREG(1) | 2;
    tail->tag.registers = 0;
    tail->tag.fields.register0 = GIF_REGISTER_AD;
    tail->frame.data = *reinterpret_cast<const u64*>(&display->buffers[0].environment.context1.frame);
    tail->frame.address = GS_REGISTER_FRAME_2;
    tail->depth_buffer.data = *reinterpret_cast<const u32*>(&display->buffers[0].environment.context1.depth_buffer);
    tail->depth_buffer.address = GS_REGISTER_ZBUF_2;
    return (u32)((u8*)(tail + 1) - (u8*)head) >> 4;
}

/**
 * @brief Set the colour every draw buffer is cleared to.
 * @param red Red component.
 * @param green Green component.
 * @param blue Blue component.
 * @param alpha Alpha component.
 */
void LibCameraContext::set_clear_color(u8 red, u8 green, u8 blue, u8 alpha)
{
    s32 width = buffers[0].environment.context1.scissor.x1 + 1;
    s32 height = buffers[0].environment.context1.scissor.y1 + 1;
    s32 depth_method = buffers[1].environment.context1.test.depth_method;
    s32 y = GS_COORDINATE_CENTRE - (height >> 1);
    s32 x = GS_COORDINATE_CENTRE - (width >> 1);

    build_clear(&buffers[0].clear, depth_method, x, y, width, height, red, green, blue, alpha, 0);
    build_clear(&buffers[1].clear, depth_method, x, y, width, height, red, green, blue, alpha, 0);
    build_clear(&buffers[2].clear, depth_method, x, y, width, height, red, green, blue, alpha, 0);
    clear_color = red | (green << 8) | (blue << 16) | (alpha << 24);
}

/**
 * @brief Set up the draw buffers for a frame size and lay out VRAM: the depth buffer at vram_base_page, then the
 *        frame buffers. A scaled display also places the draw area and each enabled screen's buffers after them.
 * @param pixel_format Frame buffer pixel format.
 * @param width Frame width in pixels.
 * @param height Frame height in pixels (one field when interlaced).
 * @param depth_test Depth test method; 0 for no depth buffer.
 * @param depth_format Depth buffer pixel format.
 */
void LibCameraContext::configure_buffers(s16 pixel_format, s16 width, s16 height, s16 depth_test, s16 depth_format)
{
    s16 y;
    s32 fields;
    s32 field_height;
    s32 depth_bytes;
    s32 pages;
    s32 i;

    if (height > 256)
    {
        y = (448 - height) / 2;
    }
    else
    {
        y = 224 - height;
    }

    fields = 1;

    if (resident_get_system()->progressive)
    {
        fields = 2;
    }

    display_area.base_width = width;
    field_height = height * fields;
    display_area.base_height = field_height;
    display_area.depth_test = depth_test;
    display_area.depth_format = depth_format;

    if (display_area.unk10 == -1)
    {
        display_area.unk10 = pixel_format;
    }

    resize_display_area();

    if (display_area.scaled)
    {
        sceGsSetDefDrawEnv(&buffers[0].environment.context1, display_area.unk10, display_area.width, display_area.height, depth_test, depth_format);
        sceGsSetDefDrawEnv2(&buffers[0].environment.context2, display_area.unk10, display_area.width, display_area.height, depth_test, depth_format);
    }
    else
    {
        sceGsSetDefDrawEnv(&buffers[0].environment.context1, pixel_format, width, height, depth_test, depth_format);
        sceGsSetDefDrawEnv2(&buffers[0].environment.context2, pixel_format, width, height, depth_test, depth_format);
    }

    sceGsSetDefDrawEnv(&buffers[1].environment.context1, pixel_format, width, height, depth_test, depth_format);
    sceGsSetDefDrawEnv2(&buffers[1].environment.context2, pixel_format, width, height, depth_test, depth_format);
    sceGsSetDefDrawEnv(&buffers[2].environment.context1, pixel_format, width, height, depth_test, depth_format);
    sceGsSetDefDrawEnv2(&buffers[2].environment.context2, pixel_format, width, height, depth_test, depth_format);

    if (display_area.scaled)
    {
        buffers[1].environment.context1.depth_buffer.base_pointer = buffers[1].environment.context2.depth_buffer.base_pointer =
            buffers[0].environment.context1.depth_buffer.base_pointer = buffers[0].environment.context2.depth_buffer.base_pointer = vram_base_page;
        // TODO: This is overwritten before anything reads it, but the target still tests the area's format here.
        depth_bytes = display_area.unk10 == GS_PSMCT16 || display_area.unk10 == GS_PSMCT16S ? 2 : 4;
    }
    else
    {
        buffers[2].environment.context1.depth_buffer.base_pointer = buffers[2].environment.context2.depth_buffer.base_pointer =
            buffers[1].environment.context1.depth_buffer.base_pointer = buffers[1].environment.context2.depth_buffer.base_pointer =
                buffers[0].environment.context1.depth_buffer.base_pointer = buffers[0].environment.context2.depth_buffer.base_pointer = vram_base_page;
    }

    depth_bytes = depth_format == GS_PSMZ16 || depth_format == GS_PSMZ16S ? 2 : 4;

    if (display_area.scaled)
    {
        if (depth_test == 0)
        {
            pages = 0;
        }
        else
        {
            pages = display_area.height * (depth_bytes * display_area.width) / GS_VRAM_PAGE_BYTES;
        }

        depth_buffer_pages = pages;

        vram_free_page = vram_base_page + depth_buffer_pages + lib_buffer_pages(pixel_format, width, field_height) +
                         lib_buffer_pages(display_area.unk10, display_area.width, display_area.height);

        for (i = 0; i < LIB_DISPLAY_SCREEN_COUNT; i++)
        {
            if (screens[i].enabled)
            {
                sceGsSetDefDispEnv(&screens[i].display_environment, screens[i].pixel_format, screens[i].width, screens[i].height, 0, y);
                screens[i].display_environment.framebuffer.base_pointer = vram_free_page;
                lib_start_register_list(&screens[i].buffers[0].environment.gif_tag, LIB_AD_WRITE_COUNT(LibDrawEnvironment));
                lib_start_register_list(&screens[i].buffers[1].environment.gif_tag, LIB_AD_WRITE_COUNT(LibDrawEnvironment));
                sceGsSetDefDrawEnv(&screens[i].buffers[0].environment.context1, screens[i].pixel_format, screens[i].width, screens[i].height, depth_test,
                                   depth_format);
                sceGsSetDefDrawEnv2(&screens[i].buffers[0].environment.context2, screens[i].pixel_format, screens[i].width, screens[i].height, depth_test,
                                    depth_format);
                sceGsSetDefDrawEnv(&screens[i].buffers[1].environment.context1, screens[i].pixel_format, screens[i].view_width, screens[i].view_height,
                                   depth_test, depth_format);
                sceGsSetDefDrawEnv2(&screens[i].buffers[1].environment.context2, screens[i].pixel_format, screens[i].view_width, screens[i].view_height,
                                    depth_test, depth_format);
                screens[i].buffers[0].environment.context1.depth_buffer.base_pointer = screens[i].buffers[0].environment.context2.depth_buffer.base_pointer =
                    buffers[0].environment.context1.depth_buffer.base_pointer;
                screens[i].buffers[0].environment.context1.frame.base_pointer = screens[i].buffers[0].environment.context2.frame.base_pointer = vram_free_page;
                screens[i].buffers[1].environment.context1.depth_buffer.base_pointer = screens[i].buffers[1].environment.context2.depth_buffer.base_pointer =
                    buffers[0].environment.context1.depth_buffer.base_pointer;
                screens[i].buffers[1].environment.context1.frame.base_pointer = screens[i].buffers[1].environment.context2.frame.base_pointer =
                    vram_base_page + depth_buffer_pages + lib_buffer_pages(pixel_format, width, height);

                if (screens[i].unkA56)
                {
                    vram_free_page += lib_buffer_pages(screens[i].pixel_format, screens[i].width, screens[i].height);
                }
            }
        }
    }
    else
    {
        if (depth_test == 0)
        {
            pages = 0;
        }
        else
        {
            pages = height * (depth_bytes * width) / GS_VRAM_PAGE_BYTES;
        }

        depth_buffer_pages = pages;

        vram_free_page = vram_base_page + depth_buffer_pages + frame_buffer_count * lib_buffer_pages(pixel_format, width, field_height);
    }

    if (frame_buffer_count == 2)
    {
        buffers[0].environment.context2.frame.base_pointer = buffers[0].environment.context1.frame.base_pointer =
            vram_base_page + depth_buffer_pages + lib_buffer_pages(pixel_format, width, field_height);
        buffers[1].environment.context2.frame.base_pointer = buffers[1].environment.context1.frame.base_pointer = vram_base_page + depth_buffer_pages;
    }
    else
    {
        buffers[0].environment.context2.frame.base_pointer = buffers[0].environment.context1.frame.base_pointer = vram_base_page + depth_buffer_pages;
        buffers[1].environment.context2.frame.base_pointer = buffers[1].environment.context1.frame.base_pointer =
            vram_base_page + depth_buffer_pages + lib_buffer_pages(pixel_format, width, field_height);
        buffers[2].environment.context2.frame.base_pointer = buffers[2].environment.context1.frame.base_pointer =
            vram_base_page + depth_buffer_pages + lib_buffer_pages(pixel_format, width, field_height) * 2;
    }
}

/**
 * @brief Show only read circuit 1 with a fixed output alpha in every display environment, and keep the alpha.
 * @param display Camera context.
 * @param alpha Alpha from zero to one.
 */
extern "C" void func_004E02C0(LibCameraContext* display, float alpha)
{
    s32 value = (s32)(255.0f * alpha);

    if (value < 0)
    {
        value = 0;
    }

    if (value > 255)
    {
        value = 255;
    }

    for (s32 i = 0; i < LIB_DISPLAY_BUFFER_COUNT; i++)
    {
        display->display_environments[i].pmode.circuit1 = 1;
        display->display_environments[i].pmode.fixed_alpha = 1;
        display->display_environments[i].pmode.blend_background = 0;
        display->display_environments[i].pmode.alpha = value;
    }

    display->blend_field_alpha = value;
    display->unk3E64 = 1;
}

/**
 * @brief Set up the display environments for a frame size. The three frame buffers follow the depth buffer; each
 *        gets circuit-1 registers and a copy that blends both circuits.
 * @param pixel_format Frame buffer pixel format.
 * @param width Frame width in pixels.
 * @param height Frame height in pixels.
 */
void LibCameraContext::configure_display(s16 pixel_format, s16 width, s16 height)
{
    s16 y;
    s32 i;

    if (height > 256)
    {
        y = (448 - height) / 2;
    }
    else
    {
        y = 224 - height;
    }

    if (resident_get_system()->progressive)
    {
        height *= 2;
        y += 16;
    }

    sceGsSetDefDispEnv(&display_environments[0], pixel_format, width, height, 0, y);
    sceGsSetDefDispEnv(&display_environments[1], pixel_format, width, height, 0, y);
    sceGsSetDefDispEnv(&display_environments[2], pixel_format, width, height, 0, y);
    display_environments[2].framebuffer.base_pointer = vram_base_page + depth_buffer_pages + lib_buffer_pages(pixel_format, width, height) * 2;
    display_environments[1].framebuffer.base_pointer = vram_base_page + depth_buffer_pages + lib_buffer_pages(pixel_format, width, height);
    display_environments[0].framebuffer.base_pointer = vram_base_page + depth_buffer_pages;

    for (i = 0; i < LIB_DISPLAY_BUFFER_COUNT; i++)
    {
        circuit1_registers[i].framebuffer = *(u64*)&display_environments[i].framebuffer;
        circuit1_registers[i].display = *(u64*)&display_environments[i].display;
    }

    for (i = 0; i < LIB_DISPLAY_BUFFER_COUNT; i++)
    {
        blend_environments[i] = display_environments[i];
        blend_registers[i] = circuit1_registers[i];
        blend_registers[i].display = (blend_registers[i].display & ~GS_DISPLAY_Y_MASK) | (49 << GS_DISPLAY_Y_SHIFT);
        blend_environments[i].pmode.circuit1 = 1;
        blend_environments[i].pmode.fixed_alpha = 1;
        blend_environments[i].pmode.blend_background = 0;
    }

    blend_field_alpha = 0;

    if (display_area.scaled)
    {
        sceGsSetDefDrawEnv(&buffers[1].environment.context1, pixel_format, display_area.base_width, display_area.base_height, display_area.depth_test, display_area.depth_format);
        sceGsSetDefDrawEnv2(&buffers[1].environment.context2, pixel_format, display_area.base_width, display_area.base_height, display_area.depth_test, display_area.depth_format);
        buffers[1].environment.context1.depth_buffer.base_pointer = buffers[1].environment.context2.depth_buffer.base_pointer =
            buffers[0].environment.context1.depth_buffer.base_pointer;
        buffers[1].environment.context2.frame.base_pointer = buffers[1].environment.context1.frame.base_pointer = vram_base_page + depth_buffer_pages;
    }

    environments[0].context1 = buffers[0].environment.context1;
    environments[0].context2 = buffers[0].environment.context2;
    environments[1].context1 = buffers[1].environment.context1;
    environments[1].context2 = buffers[1].environment.context2;
}

/**
 * @brief Body of set_scale, which initialize also inlines.
 * @param unk3C77 Stored at 0x3C77.
 * @param scale_x Horizontal scale.
 * @param scale_y Vertical scale.
 * @param unk3C70 Stored at 0x3C70.
 */
inline void LibCameraContext::apply_scale(u8 unk3C77, float scale_x, float scale_y, s16 unk3C70)
{
    display_area.scale_x = scale_x;
    display_area.scale_y = scale_y;
    display_area.scaled = !(scale_x == 1.0f && scale_y == 1.0f);
    display_area.unk17 = unk3C77;
    unk3E65 = 0;
    unk3E66 = 0;
    unk3E68 = 0;
    display_area.unk10 = unk3C70;

    if (display_area.scaled)
    {
        lib_start_register_list(&buffers[1].environment.gif_tag, LIB_AD_WRITE_COUNT(LibDrawEnvironment));
    }

    resize_display_area();
}

/**
 * @brief Set up the display's GIF tags and default state, size the draw area and allocate its buffers.
 * @param frame_buffer_count Frame buffers the display cycles through.
 */
void LibCameraContext::initialize(s32 frame_buffer_count)
{
    s32 i;

    lib_start_register_list(&buffers[0].environment.gif_tag, LIB_AD_WRITE_COUNT(LibDisplayBuffer));
    lib_start_register_list(&buffers[1].environment.gif_tag, LIB_AD_WRITE_COUNT(LibDisplayBuffer));
    lib_start_register_list(&buffers[2].environment.gif_tag, LIB_AD_WRITE_COUNT(LibDisplayBuffer));
    lib_start_register_list(&environments[0].gif_tag, LIB_AD_WRITE_COUNT(LibDrawEnvironment));
    lib_start_register_list(&environments[1].gif_tag, LIB_AD_WRITE_COUNT(LibDrawEnvironment));
    this->frame_buffer_count = frame_buffer_count;
    vram_base_page = 0;
    unk3E64 = 0;
    shown_buffers[0] = 0;
    shown_buffers[1] = 0;
    unk3E4C = 0;
    unk3E69 = 0;
    unk3E50 = 0;
    unk3E78 = 0;
    unk3E7A = 0;
    apply_scale(0, 1.0f, 1.0f, -1);

    for (i = 0; i < LIB_DISPLAY_PACKET_COUNT; i++)
    {
        packets[0][i] = new (0) u8[0x530];
        packets[1][i] = new (0) u8[0x530];
    }

    FlushCache(0);
}

/**
 * @brief Set the draw area's scale and resize it. A scaled display draws its second buffer's environment on its own.
 * @param unk3C77 Stored at 0x3C77.
 * @param scale_x Horizontal scale.
 * @param scale_y Vertical scale.
 * @param unk3C70 Stored at 0x3C70.
 */
void LibCameraContext::set_scale(u8 unk3C77, float scale_x, float scale_y, s16 unk3C70)
{
    apply_scale(unk3C77, scale_x, scale_y, unk3C70);
}

/**
 * @brief Give an allocation back through the system's release queues, when there is one.
 * @param allocation Allocation, or null.
 */
static inline void lib_release_allocation(void* allocation)
{
    if (allocation != 0)
    {
        resident_queue_allocation_release(resident_system_get_release_queues(resident_get_system()), allocation);
    }
}

/** @brief Destroy the display. */
LibCameraContext::~LibCameraContext()
{
    for (s32 i = 0; i < LIB_DISPLAY_PACKET_COUNT; i++)
    {
        delete packets[0][i];
        delete packets[1][i];
    }

    for (s32 i = 0; i < LIB_DISPLAY_PACKET_LIST_COUNT; i++)
    {
        delete list_buffers[i];
        delete list_packets[i];
        delete list_sizes[i];
    }

    for (s32 i = 0; i < LIB_DISPLAY_PACKET_SET_COUNT; i++)
    {
        delete unk3E08[i];
    }

    lib_release_allocation(effect_buffers[0]);
    lib_release_allocation(effect_buffers[1]);
    delete unk3E34;
}

/** @brief Initialize the display. */
LibCameraContext::LibCameraContext()
{
    display_area.unk10 = -1;
    unk3E6A = 0;
    unk3E6B = 0;
    packet_queue = 0;

    for (s32 i = 0; i < LIB_DISPLAY_SCREEN_COUNT; i++)
    {
        memset_guess(&screens[i], 0, sizeof(LibDisplayScreen));
    }

    current_buffer = 0;

    for (s32 i = 0; i < LIB_DISPLAY_PACKET_COUNT; i++)
    {
        packets[0][i] = 0;
        packets[1][i] = 0;
    }

    for (s32 i = 0; i < LIB_DISPLAY_PACKET_LIST_COUNT; i++)
    {
        list_buffers[i] = 0;
        list_packets[i] = 0;
        list_sizes[i] = 0;
    }

    for (s32 i = 0; i < LIB_DISPLAY_PACKET_SET_COUNT; i++)
    {
        unk3E08[i] = 0;
    }

    unk3E34 = 0;
    unk3E48 = 0;
    unk3E10 = 0;
    blend_enabled = 0;
    packet_set = 0;
    unk3CB0 = 0;
    ready_index = 0;
    effect_enabled = 0;
    effect_buffers[0] = 0;
    effect_buffers[1] = 0;
    ready_packets[0] = 0;
    ready_packets[1] = 0;
    unk3CA8[0] = 0;
    unk3CA8[1] = 0;
    unk3E67 = 1;
}

// TODO: The camera's destructor inlines its base's, which text_0046AE20 and other modules keep out of line, so the
// base destructor is only inline in this unit.
inline LibLookAtTransform::~LibLookAtTransform()
{
}
