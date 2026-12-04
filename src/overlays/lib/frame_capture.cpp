#include "overlays/lib/dma_callbacks_inlines.h"
#include "overlays/lib/ripple_vu0.h"
#include "overlays/lib/env_map_vu0.h"
#include "overlays/lib/link_vu0.h"
#include "overlays/lib/uv_scroll_vu0.h"
#include "overlays/lib/color_tint_vu0.h"
#include "include_asm.h"
#include "overlays/lib/frame_capture.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/text_widget.h"
#include "angle.h"
#include "vu0.h"
#include "clamp.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/render_buffer.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/image_header.h"
#include "main/resident_data.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transform_inlines.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/dma_queue.h"
#include "overlays/lib/model.h"
#include "overlays/lib/model_packet.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/screen_strip_vu0.h"

class LibCameraContext;

/** Hardware address register of DMA channel 1 (VIF1). Proposed for ee.h next to D1_QWC. */
#define D1_MADR ((volatile u32*)0x10009010)

#pragma inline_depth(7)

LibClass1747C0::~LibClass1747C0()
{
}

/** @brief Draw in bucket 8. */
void LibClass1747C0::set_default_draw_bucket()
{
    draw_bucket = 8;
}

/** @brief Do nothing. */
void LibClass1747C0::render()
{
}

extern "C" float D_00508230[];

/**
 * @brief Return the shared bounding sphere every object of this class uses.
 * @return Bounding sphere.
 */
const LibVector4* LibClass1747C0::get_bounding_sphere()
{
    return reinterpret_cast<const LibVector4*>(&D_00508230[4]);
}

/**
 * @brief Expire every cached copy of texture 1.
 * @param matrix Unused.
 * @param context Unused.
 */
void LibClass1747C0::build_packet(const void* matrix, void* context)
{
    g_texture_cache->expire_texture(1);
}

/**
 * @brief Send the packet's pending data on VIF1 in normal mode.
 * @param channel DMA channel; unused.
 */
void LibClass174840::submit_dma(u32 channel)
{
    dma_pending = 1;
    *D1_QWC = qwc;
    *D1_MADR = resident_packet_get_address(packet);
    *D_STAT = D_STAT_CIS1;
    *D1_CHCR = DMA_CHCR_START | DMA_CHCR_DIR_FROM_MEMORY;
}

/**
 * @brief Finish the packet once its transfer is done.
 * @param channel DMA channel; unused.
 */
void LibClass174840::complete_dma(u32 channel)
{
    lib_finish_packet(this);
}

/** @brief Queue the receiver's DMA callback interface. */
extern "C" s32 func_0044C110(LibCallbackTransform* object)
{
    LibDmaCallbacks* submission = static_cast<LibDmaCallbacks*>(object);
    return resident_dma_queue_push(g_vif1_dma_queue, reinterpret_cast<DmaSubmission*>(submission));
}

/**
 * @brief Copy the current frame into a texture: draw it into a reserved area in vertical strips, then restore the
 *        first drawing context.
 * @param matrix Camera whose screen offset shifts the copy, or null.
 * @param context Opaque caller context; unused.
 */
void LibClass174840::build_packet(const void* matrix, void* context)
{
    const LibCamera* camera = static_cast<const LibCamera*>(matrix);
    D_001B655C = unk9d;

    if (!unk9c)
    {
        unk63 = 0;
        return;
    }

    resident_packet_rewind(packet);
    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));
    cursor[0] = 0;
    u32* words = reinterpret_cast<u32*>(&cursor[1]);
    words[0] = 0x06008000;
    u32* tag = words + 1;
    owner = static_cast<LibRenderer*>(g_renderer);
    LibDisplayArea* area = &static_cast<LibCameraContext*>(unk94)->display_area;
    LibTextureRequest request;

    switch (unk9d)
    {
    case 0:
        request.size = area->width * ((area->height + 63) & ~63) * 2;
        request.width = area->width;
        request.height = area->height;
        break;
    case 1:
        request.size = 0x80000;
        request.width = 0x200;
        request.height = 0x200;
        break;
    case 2:
        request.size = 0x80000;
        request.width = 0x200;
        request.height = 0x100;
        break;
    }

    s32 psm = unk9d == 2 ? 0 : 2;

    request.psm = psm;
    request.width_log2 = unk9d == 0 ? 10 : 9;

    D_001B6554 = unk9d == 0 ? 1.0f / 1024.0f : 1.0f / area->width;

    D_00508210[0].x = 2045.0f / area->width;
    D_00508210[0].y = 2045.0f / area->height;
    D_00508220[0].x = 0.5f;
    D_00508220[0].y = 0.5f;

    switch (unk9d)
    {
    case 0:
    {
        D_00508210[0].x = (4090.0f * ((float)area->width / 2048.0f)) / (float)area->width;
        D_00508210[0].y = (4090.0f * ((float)area->height / 2048.0f)) / (float)area->height;
        D_00508220[0].x = 0.5f * (area->width / 1024.0f);
        D_00508220[0].y = 0.5f * (area->height / 1024.0f);
        D_001B6558 = 1.0f / 1024.0f;
        request.height_log2 = 10;
        break;
    }
    case 1:
        D_001B6558 = 1.0f / area->height;
        request.height_log2 = 9;
        break;
    case 2:
        D_001B6558 = 1.0f / area->height;
        request.height_log2 = 8;
        break;
    }

    g_texture_cache->release_area_end(request.size);
    g_texture_cache->stamp = 2;
    u32 address = g_texture_cache->find_texture(&request, LIB_TEXTURE_TAG_LATF, 1, 0, 0, 1, 0);

    if (address == 1)
    {
        g_texture_cache->release_unstamped();
        address = g_texture_cache->find_texture(&request, LIB_TEXTURE_TAG_LATF, 1, 0, 0, 1, 0);

        if (address < 2)
        {
            g_texture_cache->stamp = 0;
            unk63 = 0;
            return;
        }
    }

    g_texture_cache->stamp = 0;
    D_001B6560 = g_texture_cache->entries[g_texture_cache->slot_entries[0]].tex0;
    cursor[2] = GIF_TAG_NREG(1) | 10;
    cursor[3] = 0;
    reinterpret_cast<GsGifTag*>(&cursor[2])->fields.register0 = GIF_REGISTER_AD;
    cursor[4] = 0;
    cursor[5] = GS_REGISTER_TEXFLUSH;
    cursor[6] = (u32)(psm << 24 | (address >> 11 | ((u32)request.width >> 6) << 16));
    cursor[7] = GS_REGISTER_FRAME_1;
    cursor[8] = (u64)1 << 32 | 0x32000000;
    cursor[9] = GS_REGISTER_ZBUF_1;
    s32 offset_x = 0;
    s32 offset_y = 0;

    if (camera != 0)
    {
        offset_x = -16.0f * camera->unk3e0;
        offset_y = -16.0f * camera->unk3e4;
    }

    cursor[10] = (s64)(((GS_COORDINATE_CENTRE - (area->width >> 1)) << 4) + offset_x) |
                 ((((s64)GS_COORDINATE_CENTRE - (s64)(area->height >> 1)) << 4) + (s64)offset_y) << 32;
    cursor[11] = GS_REGISTER_XYOFFSET_1;
    cursor += 12;

    switch (unk9d)
    {
    case 0:
        *cursor++ = (area->width - 1) << 16 | ((s64)area->height - 1) << 48;
        break;
    case 1:
        *cursor++ = 0x1FF0000ULL << 32 | 0x1FF0000;
        break;
    case 2:
        *cursor++ = 0xFF0000ULL << 32 | 0x1FF0000;
        break;
    }

    *cursor++ = GS_REGISTER_SCISSOR_1;
    *cursor++ = 0x30000;
    *cursor++ = GS_REGISTER_TEST_1;
    *cursor++ = unk9d == 0 ? 1ULL : 0x61ULL;
    *cursor++ = GS_REGISTER_TEX1_1;
    u32 base = (u32)(func_004DBC70(static_cast<LibCameraContext*>(unk94)) << 13) >> 8;
    *cursor++ = (s64)(s32)(area->unk10 << 20 | (base | (area->width / 64) << 14) | 0x28000000) |
                (0x8000ULL << 16 | 2ULL << 32);
    *cursor++ = GS_REGISTER_TEX0_1;
    *cursor++ = 0x116;
    *cursor++ = GS_REGISTER_PRIM;
    *cursor++ = 0x8080ULL << 16 | 0x8080;
    *cursor++ = GS_REGISTER_RGBAQ;
    s32 strips = area->width / 32;
    s32 left = (GS_COORDINATE_CENTRE - area->width / 2) << 4;
    s32 top = (GS_COORDINATE_CENTRE - area->height / 2) << 4;
    *cursor++ = (s64)strips | GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST;
    *cursor = 0;
    GsGifTag* strip_tag = reinterpret_cast<GsGifTag*>(cursor - 1);
    strip_tag->fields.register0 = GIF_REGISTER_UV;
    strip_tag->fields.register1 = GIF_REGISTER_XYZ2;
    strip_tag->fields.register2 = GIF_REGISTER_UV;
    strip_tag->fields.register3 = GIF_REGISTER_XYZ2;
    cursor++;

    switch (unk9d)
    {
    case 0:
        for (s32 i = 0; i < strips; i++)
        {
            *cursor++ = (s64)(s32)(8 + i * 0x200);
            *cursor++ = ((s64)top << 16 | (s64)(left + i * 0x200)) | (u64)GS_DEPTH_NEAREST << 32;
            *cursor++ = (s64)(s32)(area->height << 20 | ((i + 1) * 0x200 + 8));
            *cursor++ = ((s64)(top + (area->height << 4)) << 16 | (s64)(left + (i + 1) * 0x200)) |
                        (u64)GS_DEPTH_NEAREST << 32;
        }

        break;
    case 1:
    {
        float scale_x = 512.0f / area->width;
        float scale_y = 512.0f / area->height;

        for (s32 i = 0; i < strips; i++)
        {
            *cursor++ = (s64)(s32)((8 + i * 0x200) | 0x80000);
            *cursor++ = ((s64)top << 16 | (s64)(left + (s32)(scale_x * (i * 0x200)))) | (u64)GS_DEPTH_NEAREST << 32;
            *cursor++ = (s64)(s32)(area->height << 20 | ((i + 1) * 0x200 + 8));
            *cursor++ = ((s64)(top + (s32)(8.0f + scale_y * (area->height << 4))) << 16 |
                         (s64)(left + (s32)(scale_x * ((i + 1) * 0x200)))) |
                        (u64)GS_DEPTH_NEAREST << 32;
        }

        break;
    }
    case 2:
    {
        float scale_x = 512.0f / area->width;
        float scale_y = 256.0f / area->height;

        for (s32 i = 0; i < strips; i++)
        {
            *cursor++ = (s64)(s32)((8 + i * 0x200) | 0x80000);
            *cursor++ = ((s64)top << 16 | (s64)(left + (s32)(scale_x * (i * 0x200)))) | (u64)GS_DEPTH_NEAREST << 32;
            *cursor++ = (s64)(s32)(area->height << 20 | ((i + 1) * 0x200 + 8));
            *cursor++ = ((s64)(top + (s32)(8.0f + scale_y * (area->height << 4))) << 16 |
                         (s64)(left + (s32)(scale_x * ((i + 1) * 0x200)))) |
                        (u64)GS_DEPTH_NEAREST << 32;
        }

        break;
    }
    }

    if (unk9d)
    {
        *cursor++ = GIF_TAG_NREG(1) | 2;
        *cursor = 0;
        reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
        cursor++;
        *cursor++ = 2;
        *cursor++ = GS_REGISTER_PRIM;
        *cursor++ = 0;
        *cursor++ = GS_REGISTER_RGBAQ;
        *cursor++ = 5 | GIF_TAG_NREG(1) | GIF_TAG_FLG_REGLIST;
        *cursor = 0;
        reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_XYZ2;
        cursor++;
        s32 right = ((0x7FF - area->width / 2) + request.width) << 4;
        s32 bottom = ((0x7FF - area->height / 2) + (u16)request.height) << 4;
        u64 near_left = ((s64)left | (s64)top << 16) | (u64)1 << 32;
        u64 near_right = ((s64)right | (s64)top << 16) | (u64)1 << 32;
        cursor[0] = near_left;
        cursor[1] = near_right;
        cursor[2] = ((s64)right | (s64)bottom << 16) | (u64)1 << 32;
        cursor[3] = ((s64)left | (s64)bottom << 16) | (u64)1 << 32;
        cursor[4] = near_left;
        cursor += 6;
    }

    *cursor++ = GIF_TAG_NREG(1) | GIF_TAG_EOP | 7;
    *cursor = 0;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
    cursor++;
    *cursor++ = 0x61;
    *cursor++ = GS_REGISTER_TEX1_1;
    *cursor++ = 0;
    *cursor++ = GS_REGISTER_TEXFLUSH;
    *cursor++ = func_004DBCA0(static_cast<LibCameraContext*>(unk94), 0);
    *cursor++ = GS_REGISTER_FRAME_1;
    *cursor++ = func_004DBCA0(static_cast<LibCameraContext*>(unk94), 1);
    *cursor++ = GS_REGISTER_ZBUF_1;
    *cursor++ = func_004DBCA0(static_cast<LibCameraContext*>(unk94), 2);
    *cursor++ = GS_REGISTER_XYOFFSET_1;
    *cursor++ = func_004DBCA0(static_cast<LibCameraContext*>(unk94), 3);
    *cursor++ = GS_REGISTER_SCISSOR_1;
    *cursor++ = func_004DBCA0(static_cast<LibCameraContext*>(unk94), 4);
    *cursor++ = GS_REGISTER_TEST_1;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
    qwc = resident_packet_end_unmask_path3(packet);
    *tag = VIF_DIRECTHL(qwc - 2);
    unk9c = 0;
    unk63 = 1;
}

/** @brief Delete the packet and destroy the object. */
LibClass174840::~LibClass174840()
{
    delete packet;
}

/**
 * @brief Set up the transform and allocate the packet.
 * @param unk94 Stored at unk94.
 */
LibClass174840::LibClass174840(void* unk94)
{
    this->unk94 = unk94;
    unk9c = 0;
    unk9d = 0;
    unk65 = 0;
    type_id = 0x900;
    draw_flags = 0x400;
    unka8 = 0;
    unkac = 0;
    unkae = 0;
    unkb0 = 15632.07421875f;
    unkb4 = 1;
    unkd4 = 10;
    unkd0 = unkd8;
    unkdc = 15632.07421875f;
    unke0 = 1;
    unkda = 0;
    unke4 = 0;
    packet = new (0) LibPacketBuffer(0x80);
    D_001B6560 = 0;
}

/**
 * @brief Set the receiver's byte at offset 0x60 to 8.
 * @param object Receiver to update.
 */
extern "C" void func_0044D070(LibObjectByte60* object)
{
    object->unk60 = 8;
}

/**
 * @brief Return the address of D_00508230.
 * @return The data symbol's address.
 */
extern "C" const void* func_0044D080(void)
{
    return D_00508230;
}

/**
 * @brief Clear the intrusive owner and invoke the base transform release.
 * @param object Transform owner to detach.
 */
extern "C" void func_0044D090(LibTransformOwner* object)
{
    object->owner = 0;
    object->LibTransformOwner::destroy();
}

// TODO: The resource widget's destructor inlines its base's, which other modules keep out of line, so the base
// destructor is only inline in this unit.
inline ItemCreationClass175110::~ItemCreationClass175110()
{
}
