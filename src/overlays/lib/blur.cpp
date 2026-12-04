#include "include_asm.h"
#include "overlays/lib/movie_player.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/blur.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/glow.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/light_glare.h"
#include "main/resident_data.h"
#include "ee.h"
#include "overlays/lib/image_capture.h"
#include "vu0.h"
#include "clamp.h"
#include "angle.h"
#include "main/utility.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/link_vu0.h"
#include "overlays/lib/link_system_vu0.h"
#include "overlays/lib/light_random.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/direction_vu0.h"

/** @brief Detach and destroy the image capture, if there is one. */
inline void LibClass1728A0::release_capture()
{
    if (capture)
    {
        lib_object_detach_owner(capture);
        capture->destroy();
        capture = 0;
    }
}

/** @brief Draw in bucket 7. */
void LibClass1727E0::set_default_draw_bucket()
{
    draw_bucket = 7;
}

/**
 * @brief Return the bounding sphere Lib culls against.
 * @return Sphere in a local of this function: zero centre and a radius of 1e30, so the object is never culled.
 */
const LibVector4* LibClass1727E0::get_bounding_sphere()
{
    s32 stack[4];
    stack[0] = 0;
    stack[3] = 0x7149F2CA;
    stack[1] = 0;
    s32* result = stack;
    stack[2] = 0;
    return reinterpret_cast<const LibVector4*>(result);
}

/** @brief Clear the owner and queue the object for release. */
void LibClass1727E0::destroy()
{
    owner = 0;
    LibTransformOwner::destroy();
}

/**
 * @brief Send the packet on VIF1 in normal mode.
 * @param channel DMA channel; unused.
 */
void LibClass1727E0::submit_dma(u32 channel)
{
    dma_pending = 1;
    *D1_QWC = packet_quadwords;
    *D1_MADR = resident_packet_get_address(packet);
    *D_STAT = D_STAT_CIS1;
    *D1_CHCR = DMA_CHCR_START | DMA_CHCR_DIR_FROM_MEMORY;
}

/**
 * @brief Finish the packet.
 * @param channel DMA channel; unused.
 */
void LibClass1727E0::complete_dma(u32 channel)
{
    lib_finish_packet(this);
}

/** @brief Queue the object's DMA submission on VIF1. */
void LibClass1727E0::render()
{
    resident_dma_queue_push(g_vif1_dma_queue, this);
}

/**
 * @brief Build the blur packet: capture the display into the object's VRAM image (or, when unk9a is set, filter the
 *        image through a second texture first), draw it back over the display, then blend it in unk9e weighted,
 *        offset passes and restore TEST_1, ZBUF_1 and CLAMP_1.
 * @param matrix View matrix; unused.
 * @param context Packet building context; unused.
 */
void LibClass1727E0::build_packet(const void* matrix, void* context)
{
    if (!unk96)
    {
        return;
    }

    resident_packet_rewind(packet);
    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));
    cursor[0] = 0;
    u32* vif = reinterpret_cast<u32*>(cursor + 1);
    u32* direct = vif + 1;
    vif[0] = 0x06008000;
    owner = (LibUpdateList*)g_renderer;
    LibDisplayArea* area = &display->display_area;
    s32 psm = unk9d == 0 ? 0 : 2;
    s32 left = (0x800 - display->display_area.width / 2) * 16;
    s32 top = (0x800 - area->height / 2) * 16;
    GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor + 2);
    tag->tag = GIF_TAG_NREG(1) | 8;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_AD;
    cursor[4] = 0x32000000 | ((u64)1 << 32);
    cursor[5] = GS_REGISTER_ZBUF_1;
    cursor[6] = ((0x800 - (area->width >> 1)) << 4) | ((s64)0x800 - (s64)(area->height >> 1)) * 16 << 32;
    cursor[7] = GS_REGISTER_XYOFFSET_1;
    cursor[8] = 0xFFFFFFFF5ULL;
    cursor[9] = GS_REGISTER_CLAMP_1;
    cursor[10] = 0;
    cursor[11] = GS_REGISTER_FBA_1;
    cursor[12] = 0;
    cursor[13] = GS_REGISTER_TEXFLUSH;
    u32 frame_psm = psm << 24;
    cursor[14] = (u32)(frame_psm | (vram_address >> 11 | ((1 << width_log2) / 64) << 16));
    cursor[15] = GS_REGISTER_FRAME_1;
    cursor[16] = ((1 << width_log2) - 1) << 16 | ((1 << height_log2) - 1ULL) << 48;
    cursor[17] = GS_REGISTER_SCISSOR_1;
    cursor[18] = 0x44;
    cursor[19] = GS_REGISTER_ALPHA_1;
    cursor += 20;

    if (!unk97)
    {
        unk97 = 1;
        *cursor++ = GIF_TAG_NREG(1) | 3;
        *cursor = 0;
        reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
        cursor++;
        *cursor++ = 0x30000;
        *cursor++ = GS_REGISTER_TEST_1;
        *cursor++ = GS_PRIM_SPRITE;
        *cursor++ = GS_REGISTER_PRIM;
        *cursor++ = 0;
        *cursor++ = GS_REGISTER_RGBAQ;
        s32 strips = (1 << width_log2) / 64;
        *cursor++ = (s64)strips | GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST;
        *cursor = 0;
        reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_XYZ2;
        reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register1 = GIF_REGISTER_XYZ2;
        cursor++;

        for (s32 i = 0; i < strips; i++)
        {
            *cursor++ = gs_xyz2(left + i * 0x400, top, 0xFFFFFF);
            *cursor++ = gs_xyz2(left + (i + 1) * 0x400, top + (1 << height_log2) * 16, 0xFFFFFF);
        }
    }
    else if (unk9a)
    {
        if (unk98)
        {
            LibTextureRequest request;
            request.psm = psm;
            request.size = (unk9d == 0 ? 4 : 2) * ((1 << width_log2) * (1 << height_log2));
            request.width = 1 << width_log2;
            request.height = 1 << height_log2;
            request.width_log2 = width_log2;
            request.height_log2 = height_log2;
            u32 address = g_texture_cache->find_texture(&request, 0x50734074, 1, 0, 0, 1, 0);

            if (address)
            {
                *cursor++ = GIF_TAG_NREG(1) | 7;
                *cursor = 0;
                reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
                cursor++;
                *cursor++ = 0x30000;
                *cursor++ = GS_REGISTER_TEST_1;
                *cursor++ = 0;
                *cursor++ = GS_REGISTER_TEXFLUSH;
                u64 tex0 = (s64)(s32)(vram_address >> 6) |
                           ((u64)height_log2 << 30 | (u32)(width_log2 << 26 | (((1 << width_log2) / 64) << 14 | psm << 20)) | 4ULL << 32);
                *cursor++ = (u32)(frame_psm | (address >> 11 | ((1 << width_log2) / 64) << 16));
                *cursor++ = GS_REGISTER_FRAME_1;
                *cursor++ = tex0;
                *cursor++ = GS_REGISTER_TEX0_1;
                *cursor++ = 0x8080ULL << 16 | 0x8080;
                *cursor++ = GS_REGISTER_RGBAQ;
                *cursor++ = 0x30000;
                *cursor++ = GS_REGISTER_TEST_1;
                *cursor++ = 0x116;
                *cursor++ = GS_REGISTER_PRIM;
                s32 strips = (1 << width_log2) / 32;
                *cursor++ = (s64)strips | GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST;
                *cursor = 0;
                GsGifTag* strip_tag = reinterpret_cast<GsGifTag*>(cursor - 1);
                strip_tag->fields.register0 = GIF_REGISTER_UV;
                strip_tag->fields.register1 = GIF_REGISTER_XYZ2;
                strip_tag->fields.register2 = GIF_REGISTER_UV;
                strip_tag->fields.register3 = GIF_REGISTER_XYZ2;
                cursor++;

                for (s32 i = 0; i < strips; i++)
                {
                    *cursor++ = (s64)(s32)((8 + i * 0x200) | 0x80000);
                    *cursor++ = gs_xyz2(left + i * 0x200, top, 0xFFFFFF);
                    *cursor++ = (s64)(s32)(((1 << height_log2) * 16 + 8) << 16 | ((i + 1) * 0x200 + 8));
                    *cursor++ = gs_xyz2(left + (i + 1) * 0x200, top + (1 << height_log2) * 16, 0xFFFFFF);
                }

                *cursor++ = GIF_TAG_NREG(1) | 5;
                *cursor = 0;
                reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
                cursor++;
                *cursor++ = 0;
                *cursor++ = GS_REGISTER_TEXFLUSH;
                tex0 =
                    (s64)(s32)(address >> 6) | ((u64)height_log2 << 30 | (u32)(width_log2 << 26 | (((1 << width_log2) / 64) << 14 | psm << 20)) | 4ULL << 32);
                *cursor++ = (u32)(frame_psm | (vram_address >> 11 | ((1 << width_log2) / 64) << 16));
                *cursor++ = GS_REGISTER_FRAME_1;
                *cursor++ = tex0;
                *cursor++ = GS_REGISTER_TEX0_1;
                *cursor++ = 0x156;
                *cursor++ = GS_REGISTER_PRIM;
                *cursor++ = unkb0;
                *cursor++ = GS_REGISTER_RGBAQ;
                *cursor++ = 1 | GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST;
                *cursor = 0;
                strip_tag = reinterpret_cast<GsGifTag*>(cursor - 1);
                strip_tag->fields.register0 = GIF_REGISTER_UV;
                strip_tag->fields.register1 = GIF_REGISTER_XYZ2;
                strip_tag->fields.register2 = GIF_REGISTER_UV;
                strip_tag->fields.register3 = GIF_REGISTER_XYZ2;
                cursor++;
                *cursor++ = 0x80008;
                s32 x = left + (s32)(16.0f * unka0[0]);
                s32 y = top + (s32)(16.0f * unka0[1]);
                *cursor++ = (u64)x | (u64)y << 16 | 0xFFFFFFULL << 32;
                *cursor++ = (s64)(s32)(((1 << width_log2) * 16 + 8) | ((1 << height_log2) * 16 + 8) << 16);
                x = (s32)(16.0f * unka0[2]) + (left + (1 << width_log2) * 16);
                y = (s32)(16.0f * unka0[3]) + (top + (1 << height_log2) * 16);
                *cursor++ = (u64)x | (u64)y << 16 | 0xFFFFFFULL << 32;
            }
        }
        else
        {
            *cursor++ = GIF_TAG_NREG(1) | 5;
            *cursor = 0;
            reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
            cursor++;
            *cursor++ = 0;
            *cursor++ = GS_REGISTER_TEXFLUSH;
            *cursor++ =
                (s64)(s32)(vram_address >> 6) | ((u64)height_log2 << 30 | (u32)(width_log2 << 26 | (((1 << width_log2) / 64) << 14 | psm << 20)) | 4ULL << 32);
            *cursor++ = GS_REGISTER_TEX0_1;
            *cursor++ = unkb0;
            *cursor++ = GS_REGISTER_RGBAQ;
            *cursor++ = 0x30000;
            *cursor++ = GS_REGISTER_TEST_1;
            *cursor++ = 0x156;
            *cursor++ = GS_REGISTER_PRIM;
            s32 strips = (1 << width_log2) / 32;
            *cursor++ = (s64)strips | GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST;
            *cursor = 0;
            GsGifTag* strip_tag = reinterpret_cast<GsGifTag*>(cursor - 1);
            strip_tag->fields.register0 = GIF_REGISTER_UV;
            strip_tag->fields.register1 = GIF_REGISTER_XYZ2;
            strip_tag->fields.register2 = GIF_REGISTER_UV;
            strip_tag->fields.register3 = GIF_REGISTER_XYZ2;
            cursor++;

            for (s32 i = 0; i < strips; i++)
            {
                *cursor++ = (s64)(s32)((8 + i * 0x200) | 0x80000);
                *cursor++ = gs_xyz2(left + i * 0x200, top, 0xFFFFFF);
                *cursor++ = (s64)(s32)(((1 << height_log2) * 16 + 8) << 16 | ((i + 1) * 0x200 + 8));
                *cursor++ = gs_xyz2(left + (i + 1) * 0x200, top + (1 << height_log2) * 16, 0xFFFFFF);
            }
        }
    }

    *cursor++ = GIF_TAG_NREG(1) | 5;
    *cursor = 0;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
    cursor++;
    u32 base = (u32)(func_004DBC70(display) << 13) >> 8;
    *cursor++ = (s64)(s32)(area->unk10 << 20 | (base | (area->width / 64) << 14) | 0x28000000) | (0x8000ULL << 16 | 6ULL << 32);
    *cursor++ = GS_REGISTER_TEX0_1;
    *cursor++ = unkb4;
    *cursor++ = GS_REGISTER_RGBAQ;
    *cursor++ = 0x30805;
    *cursor++ = GS_REGISTER_TEST_1;
    s32 height = area->height;
    s32 strips = area->width / 32;
    *cursor++ = (s64)(s32)(128.0f * unk11c) << 32 | 0x29;
    *cursor++ = GS_REGISTER_ALPHA_1;
    *cursor++ = 0x156;
    *cursor++ = GS_REGISTER_PRIM;

    if (unk99)
    {
        *cursor++ = (s64)strips | GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST;
        *cursor = 0;
        GsGifTag* strip_tag = reinterpret_cast<GsGifTag*>(cursor - 1);
        strip_tag->fields.register0 = GIF_REGISTER_UV;
        strip_tag->fields.register1 = GIF_REGISTER_XYZ2;
        strip_tag->fields.register2 = GIF_REGISTER_UV;
        strip_tag->fields.register3 = GIF_REGISTER_XYZ2;
        cursor++;

        for (s32 i = 0; i < strips; i++)
        {
            *cursor++ = (s64)(s32)(i * 0x200);
            *cursor++ = gs_xyz2(left + i * ((1 << width_log2) * 16) / strips, top, 0xFFFFFF);
            *cursor++ = (s64)(s32)(height << 20 | (i + 1) << 9);
            *cursor++ = gs_xyz2(left + (i + 1) * ((1 << width_log2) * 16) / strips, top + (1 << height_log2) * 16, 0xFFFFFF);
        }
    }

    *cursor++ = GIF_TAG_NREG(1) | 8;
    *cursor = 0;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
    cursor++;
    *cursor++ = 0;
    *cursor++ = GS_REGISTER_TEXFLUSH;
    *cursor++ = func_004DBCA0(display, 0);
    *cursor++ = GS_REGISTER_FRAME_1;
    *cursor++ = func_004DBCA0(display, 2);
    *cursor++ = GS_REGISTER_XYOFFSET_1;
    *cursor++ = func_004DBCA0(display, 3);
    *cursor++ = GS_REGISTER_SCISSOR_1;
    *cursor++ = (s64)(s32)(vram_address >> 6) | ((u64)height_log2 << 30 | (u32)(width_log2 << 26 | (((1 << width_log2) / 64) << 14 | psm << 20)) | 4ULL << 32);
    *cursor++ = GS_REGISTER_TEX0_1;
    *cursor++ = 0x3C00D;
    *cursor++ = GS_REGISTER_TEST_1;
    *cursor++ = 0x156;
    *cursor++ = GS_REGISTER_PRIM;
    *cursor++ = 0x44;
    *cursor++ = GS_REGISTER_ALPHA_1;
    float weight = unkd8 / unk9e;

    for (s32 i = 0; i < unk9e - 1; i++)
    {
        weight /= 1.0f - weight;
    }

    strips = area->width / 32;

    for (s32 pass = 0; pass < unk9e; pass++)
    {
        *cursor++ = GIF_TAG_NREG(1) | 1;
        *cursor = 0;
        reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
        cursor++;
        *cursor++ = (u32)(unkb8[pass] | (u32)(128.0f * weight) << 24);
        *cursor++ = GS_REGISTER_RGBAQ;
        weight *= 1.0f - unkd8 / unk9e;
        *cursor++ = (s64)strips | GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST;
        *cursor = 0;
        GsGifTag* strip_tag = reinterpret_cast<GsGifTag*>(cursor - 1);
        strip_tag->fields.register0 = GIF_REGISTER_UV;
        strip_tag->fields.register1 = GIF_REGISTER_XYZ2;
        strip_tag->fields.register2 = GIF_REGISTER_UV;
        strip_tag->fields.register3 = GIF_REGISTER_XYZ2;
        cursor++;
        s32 offset_x = 16.0f * unkdc[pass];
        s32 offset_y = 16.0f * unkfc[pass];

        for (s32 i = 0; i < strips; i++)
        {
            *cursor++ = (s64)(s32)((1 << width_log2) * (i * 16) / strips);
            *cursor++ = gs_xyz2(offset_x + (left + i * 0x200), top + offset_y, 0xFFFFFF);
            *cursor++ = (s64)(s32)((1 << height_log2) << 20 | (1 << width_log2) * ((i + 1) * 16) / strips);
            *cursor++ = gs_xyz2(offset_x + (left + (i + 1) * 0x200), offset_y + (top + area->height * 16), 0xFFFFFF);
        }
    }

    *cursor++ = GIF_TAG_NREG(1) | 3;
    *cursor = 0;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
    cursor++;
    *cursor++ = func_004DBCA0(display, 4);
    *cursor++ = GS_REGISTER_TEST_1;
    *cursor++ = func_004DBCA0(display, 1);
    *cursor++ = GS_REGISTER_ZBUF_1;
    *cursor++ = 0xFFFFFFFF0ULL;
    *cursor++ = GS_REGISTER_CLAMP_1;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
    packet_quadwords = resident_packet_end_unmask_path3(packet);
    *direct = VIF_DIRECTHL(packet_quadwords - 2);
    unk63 = 1;
}

/**
 * @brief Allocate VRAM for a power-of-two image and record its size, slot and address.
 * @param object Object to set up.
 * @param width_log2 Image width, as a power of two.
 * @param height_log2 Image height, as a power of two.
 */
void func_004209C0(LibClass1727E0* object, s32 width_log2, s32 height_log2)
{
    object->width_log2 = width_log2;
    object->height_log2 = height_log2;
    object->vram_slot = func_004DCA70(g_vram_allocator, (1 << width_log2) * (1 << height_log2), 0x800, -1);
    object->vram_address = (g_vram_allocator->unk04[object->vram_slot] & 0x3FFF) << 6;
}

/** @brief Delete the packet and destroy the object. */
LibClass1727E0::~LibClass1727E0()
{
    delete packet;
}

/** @brief Set the object up and allocate its packet. */
LibClass1727E0::LibClass1727E0()
{
    s32 i;

    unk96 = 0;
    unk97 = 0;
    unk99 = 1;
    unk9a = 1;
    unk9d = 0;
    unk65 = 0;
    set_type_id(0xF00);
    set_draw_flags(LIB_DRAW_FLAG_0400);
    packet = new (0) LibPacketBuffer(0x400);
    unkb0 = 0x7C808080;
    unkb4 = 0x80808080;
    unka0[0] = 0.0f;
    unka0[1] = 0.0f;
    unka0[2] = 0.0f;
    unka0[3] = 0.0f;
    unk98 = 0;
    unkd8 = 0.5f;
    unk11c = 0.5f;
    unk9e = 1;

    for (i = 0; i < 8; i++)
    {
        unkb8[i] = 0x808080;
        unkdc[i] = 0.0f;
        unkfc[i] = 0.0f;
    }
}

/** @brief Destroy the list receiver and its embedded sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}
