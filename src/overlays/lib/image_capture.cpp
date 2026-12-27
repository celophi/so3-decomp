#include "include_asm.h"
#include "vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "clamp.h"
#include "overlays/lib/blend_transform.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "main/resident_data.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/image_animation.h"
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

/** @brief Delete the semaphore, then the thread. */
LibVramStoreThread::~LibVramStoreThread()
{
}

/** @brief Mark the packet being stored as done and finish the capture. */
void LibImageCapture::on_store_complete()
{
    stored[storing] = 1;
    lib_finish_packet(this);
}

extern const char D_00505960[];
extern const char g_sce_gs_exec_store_image_enough_data_does_text[];
extern unsigned __int128 D_004ED120;

/**
 * @brief Turn a pointer into a DMA source or destination: the physical address, with the scratchpad flag for
 *        scratchpad memory.
 * @param address Pointer.
 * @return DMA address.
 */
static inline void lib_dma_set_address(volatile u32* madr, const void* address)
{
    if (((u32)address & EE_SCRATCHPAD) == EE_SCRATCHPAD)
    {
        *madr = ((u32)address & 0x0FFFFFFF) | DMA_ADDRESS_SCRATCHPAD;
    }
    else
    {
        *madr = (u32)address & 0x0FFFFFFF;
    }
}

/**
 * @brief Thread body: store each packet a capture hands over, then finish the capture.
 *
 * The store is Sony's sceGsExecStoreImage with the DMA waits on the thread's semaphore: the packet goes to the GS
 * over VIF1, the rectangle comes back through the VIF1 FIFO, whole blocks of eight quadwords by DMA and the rest
 * read by hand.
 */
void LibVramStoreThread::run()
{
    for (;;)
    {
        if (wake_failed)
        {
            wake_failed = 0;
        }
        else
        {
            resident_thread_sleep();
        }

        u32 timeout = 0;
        s32 blocks = 0;
        s32 drain = 0;
        s32 rest = 0;
        s32 rest_bytes = 0;
        GsStoreImage* image = packet;
        s32 format = image->bitbltbuf.source_format;
        s32 width = image->trxreg.width;
        s32 height = image->trxreg.height;
        s32 rounded_height = 0;
        s32 bytes;
        s32 quadwords;
        s32 i;
        unsigned __int128 last;

        switch (format)
        {
            case GS_PSMCT32:
            case GS_PSMZ32:
                bytes = width * height * 4;
                rest_bytes = bytes & 0xF;
                quadwords = bytes >> 4;
                blocks = quadwords & ~7;
                rest = quadwords & 7;

                if (rest_bytes == 0)
                {
                    rounded_height = height;
                    drain = 0;
                }
                else
                {
                    rounded_height = (height + 3) & ~3;
                    drain = (width * rounded_height >> 2) - blocks - rest - 1;
                }

                break;
            case GS_PSMCT24:
            case GS_PSMZ24:
                bytes = width * height * 3;
                rest_bytes = bytes & 0xF;
                quadwords = bytes >> 4;
                blocks = quadwords & ~7;
                rest = quadwords & 7;

                if (rest_bytes == 0)
                {
                    rounded_height = height;
                    drain = 0;
                }
                else
                {
                    rounded_height = (height + 15) & ~15;
                    drain = (width * rounded_height * 3 >> 4) - blocks - rest - 1;
                }

                break;
            case GS_PSMCT16:
            case GS_PSMCT16S:
            case GS_PSMZ16:
            case GS_PSMZ16S:
                bytes = width * height * 2;
                rest_bytes = bytes & 0xF;
                quadwords = bytes >> 4;
                rest = quadwords & 7;
                blocks = quadwords & ~7;

                if (rest_bytes == 0)
                {
                    rounded_height = height;
                    drain = 0;
                }
                else
                {
                    rounded_height = (height + 7) & ~7;
                    drain = (width * rounded_height >> 3) - blocks - rest - 1;
                }

                break;
            case GS_PSMT8:
            case GS_PSMT8H:
                bytes = width * height;
                rest_bytes = bytes & 0xF;
                quadwords = bytes >> 4;
                rest = quadwords & 7;
                blocks = quadwords & ~7;

                if (rest_bytes == 0)
                {
                    rounded_height = height;
                    drain = 0;
                }
                else
                {
                    rounded_height = (height + 7) & ~7;
                    drain = (width * rounded_height >> 4) - blocks - rest - 1;
                }

                break;
            case GS_PSMT4:
            case GS_PSMT4HL:
            case GS_PSMT4HH:
                bytes = width * height >> 1;
                rest_bytes = bytes & 0xF;
                quadwords = bytes >> 4;
                rest = quadwords & 7;
                blocks = quadwords & ~7;

                if (rest_bytes == 0)
                {
                    rounded_height = height;
                    drain = 0;
                }
                else
                {
                    rounded_height = (height + 7) & ~7;
                    drain = (width * rounded_height >> 5) - blocks - rest - 1;
                }

                break;
        }

        if (rest_bytes != 0)
        {
            *reinterpret_cast<u64*>(reinterpret_cast<u32>(&packet->trxreg) | UNCACHED_SEGMENT) =
                (u64)(u16)width | ((u64)rounded_height << 32);
        }

        u64 mask = GsPutIMR(GsGetIMR() | 0x200);
        GS_CSR = GS_CSR_FINISH;
        *D1_QWC = 7;
        lib_dma_set_address(D1_MADR, packet);
        *D1_CHCR = DMA_CHCR_START | DMA_CHCR_DIR_FROM_MEMORY;
        semaphore.wait();

        while ((GS_CSR & GS_CSR_FINISH) == 0)
        {
            if (timeout++ > 0x1000000)
            {
                scePrintf(D_00505960);
                VIF1_FIFO = D_004ED120;
                goto done;
            }
        }

        VIF1_STAT = VIF1_STAT_FDR;
        GS_BUSDIR = GS_BUSDIR_LOCAL_TO_HOST;

        if (blocks != 0)
        {
            DmaSubmission* submission = capture;
            ResidentDmaQueue* queue = g_vif1_dma_queue;
            queue->current = submission;
            queue->busy = 1;
            *D1_QWC = blocks;
            lib_dma_set_address(D1_MADR, destination);
            *D1_CHCR = DMA_CHCR_START;
            semaphore.wait();
        }

        for (i = 0; i < rest; i++)
        {
            while ((VIF1_STAT & VIF1_STAT_FQC) == 0)
            {
                if (timeout++ > 0x1000000)
                {
                    scePrintf(g_sce_gs_exec_store_image_enough_data_does_text);
                    GS_CSR = GS_CSR_RESET;
                    GS_BUSDIR = 0;
                    GIF_CTRL = GIF_CTRL_RESET;
                    VIF1_FBRST = VIF1_FBRST_RESET;
                    goto done;
                }
            }

            static_cast<unsigned __int128*>(destination)[blocks + i] = VIF1_FIFO;
        }

        if (rest_bytes != 0)
        {
            while ((VIF1_STAT & VIF1_STAT_FQC) == 0)
            {
                if (timeout++ > 0x1000000)
                {
                    scePrintf(g_sce_gs_exec_store_image_enough_data_does_text);
                    GS_CSR = GS_CSR_RESET;
                    GS_BUSDIR = 0;
                    GIF_CTRL = GIF_CTRL_RESET;
                    VIF1_FBRST = VIF1_FBRST_RESET;
                    goto done;
                }
            }

            last = VIF1_FIFO;

            for (i = 0; i < rest_bytes; i++)
            {
                reinterpret_cast<u8*>(static_cast<unsigned __int128*>(destination) + (blocks + rest))[i] =
                    reinterpret_cast<u8*>(&last)[i];
            }

            for (i = 0; i < drain; i++)
            {
                while ((VIF1_STAT & VIF1_STAT_FQC) == 0)
                {
                    if (timeout++ > 0x1000000)
                    {
                        scePrintf(g_sce_gs_exec_store_image_enough_data_does_text);
                        GS_CSR = GS_CSR_RESET;
                        GS_BUSDIR = 0;
                        GIF_CTRL = GIF_CTRL_RESET;
                        VIF1_FBRST = VIF1_FBRST_RESET;
                        goto done;
                    }
                }

                last = VIF1_FIFO;
            }
        }

        VIF1_STAT = 0;
        GS_BUSDIR = 0;
        GsPutIMR(mask);
        GS_CSR = GS_CSR_FINISH;
        VIF1_FIFO = D_004ED120;

    done:
        resident_sync_gs_path(g_input_system, 0, 0);
        capture->on_store_complete();
        resident_dma_queue_resume(g_vif1_dma_queue);

        if (capture->build_pass == 1)
        {
            g_packet_queue->set_enabled(1);
        }
    }
}

/**
 * @brief Let the store thread know the store packet's transfer is over.
 * @param channel DMA channel number.
 */
void LibImageCapture::complete_dma(u32 channel)
{
    resident_dma_queue_pause(g_vif1_dma_queue);
    iSignalSema(D_005081D0.semaphore.id);
}

/**
 * @brief Hand the packet being stored to the store thread and wake it.
 * @param channel DMA channel number.
 */
void LibImageCapture::submit_dma(u32 channel)
{
    dma_pending = 1;
    u8 index = storing;
    void* destination = destinations[index];
    D_005081D0.packet = reinterpret_cast<GsStoreImage*>(reinterpret_cast<u32>(&packets[index]) | UNCACHED_SEGMENT);
    D_005081D0.destination = destination;
    D_005081D0.capture = this;

    if (!resident_thread_wakeup(&D_005081D0))
    {
        D_005081D0.wake_failed = 1;
    }
}

/**
 * @brief Packet-queue handler for a capture that render handed over: let queued packets start, then queue the
 *        capture's DMA.
 */
void LibImageCapture::func_004332F0()
{
    g_packet_queue->set_enabled(0);
    resident_dma_queue_push(g_vif1_dma_queue, this);
}

/** @brief Queue the capture's DMA, or hand it to the packet queue when it builds in the second pass. */
void LibImageCapture::render()
{
    if (!build_pass)
    {
        resident_dma_queue_push(g_vif1_dma_queue, this);
    }
    else
    {
        g_packet_queue->enqueue(LIB_PACKET_CAPTURE, 0, this, 0, 0);
    }
}

/**
 * @brief Queue a copy of a VRAM rectangle into memory, in the next of the capture's two store packets.
 * @param capture Capture object.
 * @param destination Memory the pixels are copied to.
 * @param base_pointer Source buffer address in 64-word blocks.
 * @param buffer_width Source buffer width in 64-pixel units.
 * @param pixel_format Source pixel format.
 * @param x Left edge of the rectangle.
 * @param y Top edge of the rectangle.
 * @param width Rectangle width.
 * @param height Rectangle height.
 */
void lib_image_capture_store(LibImageCapture* capture, void* destination, s16 base_pointer, s16 buffer_width,
                             s16 pixel_format, s16 x, s16 y, s16 width, s16 height)
{
    capture->current ^= 1;
    sceGsSetDefStoreImage(reinterpret_cast<GsStoreImage*>(reinterpret_cast<u32>(&capture->packets[capture->current]) | UNCACHED_SEGMENT),
                          base_pointer, buffer_width, pixel_format, x, y, width, height);
    capture->destinations[capture->current] = destination;
    capture->stored[capture->current] = 0;
    capture->pending = 1;
}

/**
 * @brief Pick the waiting packet to store, if there is one.
 * @param matrix Matrix supplied by the caller; unused.
 * @param context Opaque caller context; unused.
 */
void LibImageCapture::build_packet(const void* matrix, void* context)
{
    if (!pending)
    {
        packet_built = 0;
        return;
    }

    storing = current;
    packet_built = 1;
    pending = 0;
}

/** @brief Destroy the capture. */
LibImageCapture::~LibImageCapture()
{
}

/** @brief Construct the capture. */
LibImageCapture::LibImageCapture()
{
    set_type_id(0x1200);
    default_draw_bucket = 9;
    current = 0;
    pending = 0;
    build_pass = 0;
    set_draw_flags(draw_flags | LIB_DRAW_FLAG_0400);
    FlushCache(0);
}

/** @brief Use the capture's own draw bucket. */
void LibImageCapture::set_default_draw_bucket()
{
    draw_bucket = default_draw_bucket;
}
