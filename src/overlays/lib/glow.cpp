#include "include_asm.h"
#include "overlays/lib/movie_player.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/glow.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/disc_effects.h"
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
void LibClass172630::set_default_draw_bucket()
{
    draw_bucket = 7;
}

/**
 * @brief Return the bounding sphere Lib culls against.
 * @return Sphere in a local of this function: zero centre and a radius of 1e30, so the object is never culled.
 */
const LibVector4* LibClass172630::get_bounding_sphere()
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
void LibClass172630::destroy()
{
    owner = 0;
    LibTransformOwner::destroy();
}

/**
 * @brief Send the packet on VIF1 in normal mode.
 * @param channel DMA channel; unused.
 */
void LibClass172630::submit_dma(u32 channel)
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
void LibClass172630::complete_dma(u32 channel)
{
    lib_finish_packet(this);
}

/** @brief Queue the object's DMA submission on VIF1. */
void LibClass172630::render()
{
    resident_dma_queue_push(g_vif1_dma_queue, this);
}

extern "C" u8 D_001B61AF[5];
extern "C" const u8 D_004EC5F0[][4];

/**
 * @brief Build the glow packet: allocate a chain of halving VRAM images (retrying once after freeing unstamped
 *        textures), copy the display into the first one keeping only what is brighter than the colour's threshold,
 *        downsample through the chain, then add the mode's levels back into the first image and draw that over the
 *        display.
 * @param matrix View matrix; unused.
 * @param context Packet building context; unused.
 */
void LibClass172630::build_packet(const void* matrix, void* context)
{
    if (!unkaf)
    {
        return;
    }

    resident_packet_rewind(packet);
    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));
    cursor[0] = 0;
    u32* vif = reinterpret_cast<u32*>(cursor + 1);
    u32* direct = vif + 1;
    vif[0] = 0x06008000;
    s32 size = 0x100;
    s32 log2 = 8;
    u8 cleared = 0;
    u32 addresses[8];
    LibTextureRequest request;
    owner = (LibUpdateList*)g_renderer;
    g_texture_cache->stamp = 1;
    LibDisplayArea* area = &display->display_area;
    s32 psm;

    if (unkad == 0)
    {
        psm = 0;
    }
    else
    {
        psm = 2;
    }

    s32 attempts = 0;
    request.psm = psm;
    s32 levels = D_001B61AF[unkac];

    do
    {
        for (s32 i = 0; i < levels; i++)
        {
            s32 width = size < 0x40 ? 0x40 : size;
            request.size = (unkad == 0 ? 4 : 2) * (width * width);
            request.width = size < 0x40 ? 0x40 : size;
            request.height = size;
            request.width_log2 = log2;
            size >>= 1;
            request.height_log2 = log2;
            log2--;
            addresses[i] = g_texture_cache->find_texture(&request, 0x4C694067, i + 1, 0, 0, 1, 0);

            if (addresses[i] == 1 && !cleared)
            {
                cleared = 1;
                g_texture_cache->clear_stamps();
                g_texture_cache->release_unstamped();
                break;
            }

            if (addresses[i] <= 1)
            {
                return;
            }
        }
    } while (cleared && ++attempts < 2);

    g_texture_cache->clear_stamps();
    s32 left = (0x800 - area->width / 2) * 16;
    s32 top = (0x800 - area->height / 2) * 16;
    cursor[2] = GIF_TAG_NREG(1) | 6;
    cursor[3] = 0;
    reinterpret_cast<GsGifTag*>(cursor + 2)->fields.register0 = GIF_REGISTER_AD;
    cursor[4] = 0x32000000 | ((u64)1 << 32);
    cursor[5] = GS_REGISTER_ZBUF_1;
    cursor[6] = ((0x800 - (area->width >> 1)) << 4) | ((s64)0x800 - (s64)(area->height >> 1)) * 16 << 32;
    cursor[7] = GS_REGISTER_XYOFFSET_1;
    cursor[8] = 0xFFFFFFFF5ULL;
    cursor[9] = GS_REGISTER_CLAMP_1;
    cursor[10] = 1;
    cursor[11] = GS_REGISTER_FBA_1;
    cursor[12] = 0x30000;
    cursor[13] = GS_REGISTER_TEST_1;
    cursor[14] = GS_RGBA_NEUTRAL;
    cursor[15] = GS_REGISTER_RGBAQ;
    cursor += 16;
    s32 red = color & 0xFF;
    s32 green = (color >> 8) & 0xFF;
    s32 blue = (color >> 16) & 0xFF;
    s32 threshold = 0;

    if (0 < red)
    {
        threshold = red;
    }

    if (threshold < green)
    {
        threshold = green;
    }

    if (threshold < blue)
    {
        threshold = blue;
    }

    threshold = (threshold - 200) / 3;

    if (threshold < 0)
    {
        threshold = 0;
    }

    log2 = 8;
    size = 0x100;

    if (unkae)
    {
        *cursor++ = GIF_TAG_NREG(1) | 5;
        *cursor = 0;
        reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
        cursor++;
        *cursor++ = (u32)(addresses[0] >> 11 | 0x40000 | psm << 24);
        *cursor++ = GS_REGISTER_FRAME_1;
        *cursor++ = 0;
        *cursor++ = GS_REGISTER_RGBAQ;
        *cursor++ = 0;
        *cursor++ = GS_REGISTER_FBA_1;
        *cursor++ = GS_PRIM_SPRITE;
        *cursor++ = GS_REGISTER_PRIM;
        *cursor++ = 0xFF0000 | 0xFF0000ULL << 32;
        *cursor++ = GS_REGISTER_SCISSOR_1;
        *cursor++ = 4 | GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST;
        *cursor = 0;
        GsGifTag* fill_tag = reinterpret_cast<GsGifTag*>(cursor - 1);
        fill_tag->fields.register0 = GIF_REGISTER_XYZ2;
        fill_tag->fields.register1 = GIF_REGISTER_XYZ2;
        cursor++;

        s32 i = 0;

        do
        {
            *cursor++ = gs_xyz2(left + i * 0x400, top, 0xFFFFFF);
            *cursor++ = gs_xyz2(left + (i + 1) * 0x400, top + 0x1000, 0xFFFFFF);
        } while (++i < 4);

        *cursor++ = GIF_TAG_NREG(1) | 3;
        *cursor = 0;
        reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
        cursor++;
        *cursor++ = 0x3000D;
        *cursor++ = GS_REGISTER_TEST_1;
        *cursor++ = 1;
        *cursor++ = GS_REGISTER_FBA_1;
        *cursor++ = GS_RGBA_NEUTRAL;
        *cursor++ = GS_REGISTER_RGBAQ;
    }

    for (s32 level = 0; level < levels; level++)
    {
        *cursor++ = GIF_TAG_NREG(1) | 4;
        *cursor = 0;
        reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
        cursor++;
        *cursor++ = 0;
        *cursor++ = GS_REGISTER_TEXFLUSH;
        *cursor++ = (u32)(psm << 24 | (addresses[level] >> 11 | ((size < 0x40 ? 0x40 : size) / 64) << 16));
        *cursor++ = GS_REGISTER_FRAME_1;
        *cursor++ = (size - 1) << 16 | ((s64)size - 1ULL) << 48;
        *cursor++ = GS_REGISTER_SCISSOR_1;
        u64 tex0;

        if (level == 0)
        {
            u32 base = (u32)(func_004DBC70(display) << 13) >> 8;
            tex0 = (s64)(s32)(area->unk10 << 20 | (base | (area->width / 64) << 14) | 0x28000000) |
                   (0x8000ULL << 16 | 6ULL << 32);
        }
        else
        {
            u32 previous = addresses[level - 1] >> 6;
            tex0 = ((s64)log2 + 1) << 30 |
                   (u32)((log2 + 1) << 26 |
                         (psm << 20 | (previous | ((size * 2 < 0x40 ? 0x40 : size * 2) / 64) << 14))) |
                   4ULL << 32;
        }

        *cursor++ = tex0;
        *cursor++ = GS_REGISTER_TEX0_1;
        s32 strips;
        s32 source_width;
        s32 source_height;

        if (level == 0)
        {
            source_width = area->width;
            source_height = area->height;
        }
        else
        {
            source_width = size * 2;
            source_height = source_width;
        }

        strips = source_width / 32;

        if (strips <= 0)
        {
            strips = 1;
        }

        if (unkae && level == 1)
        {
            *cursor++ = GIF_TAG_NREG(1) | 1;
            *cursor = 0;
            reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
            cursor++;
            *cursor++ = 0;
            *cursor++ = GS_REGISTER_FBA_1;
        }

        *cursor++ = GIF_TAG_NREG(1) | 2;
        *cursor = 0;
        reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
        cursor++;

        if (unkae && level == 0)
        {
            *cursor++ = 0x3000D;
        }
        else
        {
            *cursor++ = 0x30000;
        }

        *cursor++ = GS_REGISTER_TEST_1;
        *cursor++ = 0x116;
        *cursor++ = GS_REGISTER_PRIM;
        *cursor++ = (s64)strips | GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST;
        *cursor = 0;
        GsGifTag* strip_tag = reinterpret_cast<GsGifTag*>(cursor - 1);
        strip_tag->fields.register0 = GIF_REGISTER_UV;
        strip_tag->fields.register1 = GIF_REGISTER_XYZ2;
        strip_tag->fields.register2 = GIF_REGISTER_UV;
        strip_tag->fields.register3 = GIF_REGISTER_XYZ2;
        cursor++;

        if (level == 0)
        {
            for (s32 i = 0; i < strips; i++)
            {
                *cursor++ = (s64)(s32)((8 + i * 0x200) | 0x80000);
                *cursor++ = gs_xyz2(left + i * (size * 16) / strips, top, 0xFFFFFF);
                *cursor++ = (s64)(s32)((source_height * 16 + 8) << 16 | ((i + 1) * 0x200 + 8));
                *cursor++ = gs_xyz2(left + (i + 1) * (size * 16) / strips, top + size * 16, 0xFFFFFF);
            }
        }
        else
        {
            for (s32 i = 0; i < strips; i++)
            {
                *cursor++ = (s64)(s32)((16 + i * 0x200) | 0x100000);
                *cursor++ = gs_xyz2(left + i * (size * 16) / strips, top, 0xFFFFFF);
                *cursor++ = (s64)(s32)((source_height * 16 + 16) << 16 | ((i + 1) * 0x200 + 16));
                *cursor++ = gs_xyz2(left + (i + 1) * (size * 16) / strips, top + size * 16, 0xFFFFFF);
            }
        }

        if (level == 0)
        {
            *cursor++ = GIF_TAG_NREG(1) | 3;
            *cursor = 0;
            reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
            cursor++;
            *cursor++ = 0x42;
            *cursor++ = GS_REGISTER_ALPHA_1;
            *cursor++ = 0x46;
            *cursor++ = GS_REGISTER_PRIM;
            *cursor++ = (u32)(color | 0x80000000);
            *cursor++ = GS_REGISTER_RGBAQ;
            s32 columns = size / 64;
            *cursor++ = (s64)columns | GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST;
            *cursor = 0;
            GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor - 1);
            tag->fields.register0 = GIF_REGISTER_XYZ2;
            tag->fields.register1 = GIF_REGISTER_XYZ2;
            cursor++;

            for (s32 i = 0; i < columns; i++)
            {
                *cursor++ = gs_xyz2(left + i * 0x400, top, 0xFFFFFF);
                // TODO: gs_xyz2 puts y first in the OR; these two column passes need x first.
                *cursor++ = (u64)(left + (i + 1) * 0x400) | (u64)(top + size * 16) << 16 | 0xFFFFFFULL << 32;
            }

            *cursor++ = GIF_TAG_NREG(1) | 2;
            *cursor = 0;
            reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
            cursor++;
            *cursor++ = 0x49;
            *cursor++ = GS_REGISTER_ALPHA_1;
            *cursor++ = GS_RGBA_NEUTRAL;
            *cursor++ = GS_REGISTER_RGBAQ;
            *cursor++ = (s64)columns | GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST;
            *cursor = 0;
            tag = reinterpret_cast<GsGifTag*>(cursor - 1);
            tag->fields.register0 = GIF_REGISTER_XYZ2;
            tag->fields.register1 = GIF_REGISTER_XYZ2;
            cursor++;

            for (s32 i = 0; i < columns; i++)
            {
                *cursor++ = gs_xyz2(left + i * 0x400, top, 0xFFFFFF);
                *cursor++ = (u64)(left + (i + 1) * 0x400) | (u64)(top + size * 16) << 16 | 0xFFFFFFULL << 32;
            }

            *cursor++ = GIF_TAG_NREG(1) | 1;
            *cursor = 0;
            reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
            cursor++;
            *cursor++ = (u32)((threshold + 0x80) << 16 | ((threshold + 0x80) | 0x80000000 | (threshold + 0x80) << 8));
            *cursor++ = GS_REGISTER_RGBAQ;
        }

        log2--;
        size >>= 1;
    }

    *cursor++ = GIF_TAG_NREG(1) | 8;
    *cursor = 0;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
    cursor++;
    *cursor++ = 0;
    *cursor++ = GS_REGISTER_TEXFLUSH;
    *cursor++ = (u32)(addresses[0] >> 11 | 0x40000 | psm << 24) | (s64)0xFF000000 << 32;
    *cursor++ = GS_REGISTER_FRAME_1;
    *cursor++ = 0xFF0000 | 0xFF0000ULL << 32;
    *cursor++ = GS_REGISTER_SCISSOR_1;
    *cursor++ = 0;
    *cursor++ = GS_REGISTER_FBA_1;
    *cursor++ = 0x30000;
    *cursor++ = GS_REGISTER_TEST_1;
    *cursor++ = 0x46;
    *cursor++ = GS_REGISTER_ALPHA_1;
    *cursor++ = GS_PRIM_SPRITE;
    *cursor++ = GS_REGISTER_PRIM;
    *cursor++ = 0;
    *cursor++ = GS_REGISTER_RGBAQ;
    float weight = 1.0f;
    s32 used = 0;
    size = 0x80;
    log2 = 7;
    *cursor++ = GIF_TAG_NREG(1) | 2;
    *cursor = 0;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
    cursor++;
    *cursor++ = 0x48;
    *cursor++ = GS_REGISTER_ALPHA_1;
    *cursor++ = (u32)(addresses[0] >> 11 | 0x40000 | psm << 24);
    *cursor++ = GS_REGISTER_FRAME_1;

    for (s32 i = 1; i < unkac + 1; i++)
    {
        if (i != D_004EC5F0[unkac - 1][used])
        {
            size >>= 1;
            log2--;
        }
        else
        {
            *cursor++ = GIF_TAG_NREG(1) | 3;
            *cursor = 0;
            reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
            used++;
            cursor++;
            u32 source = addresses[i] >> 6;
            s32 width = size < 0x40 ? 0x40 : size;
            *cursor++ = (s64)log2 << 30 | (u32)(log2 << 26 | (psm << 20 | (source | (width / 64) << 14))) | 4ULL << 32;
            *cursor++ = GS_REGISTER_TEX0_1;
            *cursor++ = 0x156;
            *cursor++ = GS_REGISTER_PRIM;
            float amount = 1.0f / (unkac + 1);
            amount *= weight;
            weight *= 1.0f + unka4;
            u32 alpha = (u32)(128.0f * amount);
            *cursor++ = (u32)(alpha << 16 | (alpha | 0x80000000 | alpha << 8));
            *cursor++ = GS_REGISTER_RGBAQ;
            *cursor++ = 8 | GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST;
            *cursor = 0;
            GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor - 1);
            tag->fields.register0 = GIF_REGISTER_UV;
            tag->fields.register1 = GIF_REGISTER_XYZ2;
            tag->fields.register2 = GIF_REGISTER_UV;
            tag->fields.register3 = GIF_REGISTER_XYZ2;
            cursor++;

            for (s32 k = 0; k < 8; k++)
            {
                *cursor++ = k * size * 16 / 8;
                *cursor++ = gs_xyz2(left + k * 0x200, top, 0xFFFFFF);
                *cursor++ = size << 20 | size * ((k + 1) * 16) / 8;
                *cursor++ = gs_xyz2(left + (k + 1) * 0x200, top + 0x1000, 0xFFFFFF);
            }

            size >>= 1;
            log2--;
        }
    }

    *cursor++ = GIF_TAG_NREG(1) | 9;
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
    *cursor++ = 0x48;
    *cursor++ = GS_REGISTER_ALPHA_1;

    if (unkae)
    {
        *cursor++ = 0x3000D;
    }
    else
    {
        *cursor++ = 0x30000;
    }

    *cursor++ = GS_REGISTER_TEST_1;
    *cursor++ = (u32)(addresses[0] >> 6 | 0x10000 | psm << 20 | 0x20000000) | 6ULL << 32;
    *cursor++ = GS_REGISTER_TEX0_1;
    *cursor++ = 0x156;
    *cursor++ = GS_REGISTER_PRIM;
    *cursor++ = (u32)((u32)(128.0f * unka0) << 24 | 0xFFFFFF);
    *cursor++ = GS_REGISTER_RGBAQ;
    s32 strips = area->width / 32;
    *cursor++ = (s64)strips | GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST;
    *cursor = 0;
    GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor - 1);
    tag->fields.register0 = GIF_REGISTER_UV;
    tag->fields.register1 = GIF_REGISTER_XYZ2;
    tag->fields.register2 = GIF_REGISTER_UV;
    tag->fields.register3 = GIF_REGISTER_XYZ2;
    cursor++;

    for (s32 i = 0; i < strips; i++)
    {
        *cursor++ = i * 0x1000 / strips;
        *cursor++ = (u64)top << 16 | (u64)(left + i * 0x200) | 0xFFFFFFULL << 32;
        *cursor++ = (i + 1) * 0x1000 / strips | 0x10000000;
        *cursor++ = (u64)(top + area->height * 16) << 16 | (u64)(left + (i + 1) * 0x200) | 0xFFFFFFULL << 32;
    }

    *cursor++ = GIF_TAG_NREG(1) | 4;
    *cursor = 0;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
    cursor++;
    *cursor++ = 0x44;
    *cursor++ = GS_REGISTER_ALPHA_1;
    *cursor++ = func_004DBCA0(display, 4);
    *cursor++ = GS_REGISTER_TEST_1;
    *cursor++ = func_004DBCA0(display, 1);
    *cursor++ = GS_REGISTER_ZBUF_1;
    *cursor++ = 0xFULL << 32 | 0xFFFFFFF0;
    *cursor++ = GS_REGISTER_CLAMP_1;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
    packet_quadwords = resident_packet_end_unmask_path3(packet);
    *direct = VIF_DIRECTHL(packet_quadwords - 2);
    unk63 = 1;
}

/** @brief Delete the packet and destroy the object. */
LibClass172630::~LibClass172630()
{
    delete packet;
}

/** @brief Set the object up and allocate its packet. */
LibClass172630::LibClass172630()
{
    unka0 = 0.5f;
    unka4 = 0;
    color = 0xF0F0F0;
    unkac = 3;
    unkad = 0;
    unkae = 0;
    unkaf = 0;
    unk65 = 0;
    set_type_id(0xE02);
    set_draw_flags(LIB_DRAW_FLAG_0400);
    packet = new (0) LibPacketBuffer(0x1E0);
}

/**
 * @brief Send the packet on VIF1 in normal mode.
 * @param channel DMA channel; unused.
 */
void LibClass1726C0::submit_dma(u32 channel)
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
void LibClass1726C0::complete_dma(u32 channel)
{
    lib_finish_packet(this);
}

/** @brief Queue the object's DMA submission on VIF1. */
void LibClass1726C0::render()
{
    resident_dma_queue_push(g_vif1_dma_queue, this);
}

extern "C" u8 D_001B61A7[5];
extern "C" u8 D_004EC5D0[][5];

/**
 * @brief Build the glow packet: allocate a chain of halving VRAM images (retrying once after freeing unstamped
 *        textures), downsample the display through the chain, then blend the mode's levels back over the display and
 *        restore ALPHA_1, TEST_1, ZBUF_1 and CLAMP_1.
 * @param matrix View matrix; unused.
 * @param context Packet building context; unused.
 */
void LibClass1726C0::build_packet(const void* matrix, void* context)
{
    if (!unkaf)
    {
        return;
    }

    resident_packet_rewind(packet);
    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));
    cursor[0] = 0;
    u32* vif = reinterpret_cast<u32*>(cursor + 1);
    u32* direct = vif + 1;
    vif[0] = 0x06008000;
    s32 size = 0x100;
    s32 log2 = 8;
    u8 cleared = 0;
    owner = (LibUpdateList*)g_renderer;
    g_texture_cache->stamp = 1;
    s32 psm = unkad == 0 ? 0 : 2;
    LibDisplayArea* area = &display->display_area;
    s32 attempts = 0;
    s32 levels = D_001B61A7[unkac];
    u32 addresses[5];

    do
    {
        for (s32 i = 0; i < levels; i++)
        {
            LibTextureRequest request;
            s32 width = size < 0x40 ? 0x40 : size;
            request.size = (unkad == 0 ? 4 : 2) * (width * width);
            request.width = size < 0x40 ? 0x40 : size;
            request.height = size;
            request.psm = psm;
            request.width_log2 = log2;
            size >>= 1;
            request.height_log2 = log2;
            log2--;
            addresses[i] = g_texture_cache->find_texture(&request, 0x4C694067, i + 1, 0, 0, 1, 0);

            if (addresses[i] == 1 && !cleared)
            {
                cleared = 1;
                g_texture_cache->clear_stamps();
                g_texture_cache->release_unstamped();
                break;
            }

            if (addresses[i] <= 1)
            {
                return;
            }
        }
    } while (cleared && ++attempts < 2);

    g_texture_cache->clear_stamps();
    GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor + 2);
    tag->tag = GIF_TAG_NREG(1) | 7;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_AD;
    cursor[4] = 0x32000000 | ((u64)1 << 32);
    cursor[5] = GS_REGISTER_ZBUF_1;
    cursor[6] = ((0x800 - (area->width >> 1)) << 4) | ((s64)0x800 - (s64)(area->height >> 1)) * 16 << 32;
    cursor[7] = GS_REGISTER_XYOFFSET_1;
    cursor[8] = 0xFFFFFFFF5ULL;
    cursor[9] = GS_REGISTER_CLAMP_1;
    cursor += 10;

    if (unkae)
    {
        *cursor++ = 1;
    }
    else
    {
        *cursor++ = 0;
    }

    *cursor++ = GS_REGISTER_FBA_1;

    if (unkae)
    {
        *cursor++ = 0x3000D;
    }
    else
    {
        *cursor++ = 0x30000;
    }

    *cursor++ = GS_REGISTER_TEST_1;
    *cursor++ = 0x61;
    *cursor++ = GS_REGISTER_TEX1_1;
    reinterpret_cast<u32*>(cursor)[0] = 0x80808080;
    reinterpret_cast<float*>(cursor)[1] = 1.0f;
    cursor++;
    *cursor++ = GS_REGISTER_RGBAQ;
    size = 0x100;
    log2 = 8;

    for (s32 level = 0; level < levels; level++)
    {
        *cursor++ = GIF_TAG_NREG(1) | 4;
        *cursor = 0;
        reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
        cursor++;
        *cursor++ = 0;
        *cursor++ = GS_REGISTER_TEXFLUSH;
        *cursor++ = (u32)(psm << 24 | (addresses[level] >> 11 | ((size < 0x40 ? 0x40 : size) / 64) << 16));
        *cursor++ = GS_REGISTER_FRAME_1;
        *cursor++ = (size - 1) << 16 | ((s64)size - 1ULL) << 48;
        *cursor++ = GS_REGISTER_SCISSOR_1;
        u64 tex0;

        if (level == 0)
        {
            u32 base = (u32)(func_004DBC70(display) << 13) >> 8;
            tex0 = (s64)(s32)(area->unk10 << 20 | (base | (area->width / 64) << 14) | 0x28000000) |
                   (0x8000ULL << 16 | 6ULL << 32);
        }
        else
        {
            u32 previous = addresses[level - 1] >> 6;
            tex0 = ((s64)log2 + 1) << 30 |
                   (u32)((log2 + 1) << 26 | (psm << 20 | (previous | ((size * 2 < 0x40 ? 0x40 : size * 2) / 64) << 14))) |
                   4ULL << 32;
        }

        *cursor++ = tex0;
        *cursor++ = GS_REGISTER_TEX0_1;
        s32 strips;
        s32 source_width;
        s32 source_height;

        if (level == 0)
        {
            source_width = area->width;
            source_height = area->height;
        }
        else
        {
            source_width = size * 2;
            source_height = source_width;
        }

        strips = source_width / 32;

        if (strips <= 0)
        {
            strips = 1;
        }

        s32 left = (0x800 - area->width / 2) * 16;
        s32 top = (0x800 - area->height / 2) * 16;

        if (unkae)
        {
            if (level == 0)
            {
                *cursor++ = GIF_TAG_NREG(1) | 4;
                *cursor = 0;
                reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
                cursor++;
                reinterpret_cast<u32*>(cursor)[0] = 0xFFFFFF;
                reinterpret_cast<float*>(cursor)[1] = 1.0f;
                cursor++;
                *cursor++ = GS_REGISTER_RGBAQ;
                *cursor++ = 0;
                *cursor++ = GS_REGISTER_FBA_1;
                *cursor++ = 0x30000;
                *cursor++ = GS_REGISTER_TEST_1;
                *cursor++ = GS_PRIM_SPRITE;
                *cursor++ = GS_REGISTER_PRIM;
                *cursor++ = (s64)strips | GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST;
                *cursor = 0;
                reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_XYZ2;
                reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register1 = GIF_REGISTER_XYZ2;
                cursor++;

                for (s32 i = 0; i < strips; i++)
                {
                    *cursor++ = gs_xyz2(left + i * (size * 16) / strips, top, 0xFFFFFF);
                    *cursor++ = gs_xyz2(left + (i + 1) * (size * 16) / strips, top + size * 16, 0xFFFFFF);
                }

                *cursor++ = GIF_TAG_NREG(1) | 1;
                *cursor = 0;
                reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
                cursor++;
                reinterpret_cast<u32*>(cursor)[0] = 0x80808080;
                reinterpret_cast<float*>(cursor)[1] = 1.0f;
                cursor++;
                *cursor++ = GS_REGISTER_RGBAQ;
            }
            else
            {
                *cursor++ = GIF_TAG_NREG(1) | 1;
                *cursor = 0;
                reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
                cursor++;
                *cursor++ = 0;
                *cursor++ = GS_REGISTER_FBA_1;
            }
        }

        *cursor++ = GIF_TAG_NREG(1) | 2;
        *cursor = 0;
        reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
        cursor++;

        if (unkae && level == 0)
        {
            *cursor++ = 0x3000D;
        }
        else
        {
            *cursor++ = 0x30000;
        }

        *cursor++ = GS_REGISTER_TEST_1;
        *cursor++ = 0x116;
        *cursor++ = GS_REGISTER_PRIM;
        *cursor++ = (s64)strips | GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST;
        *cursor = 0;
        GsGifTag* strip_tag = reinterpret_cast<GsGifTag*>(cursor - 1);
        strip_tag->fields.register0 = GIF_REGISTER_UV;
        strip_tag->fields.register1 = GIF_REGISTER_XYZ2;
        strip_tag->fields.register2 = GIF_REGISTER_UV;
        strip_tag->fields.register3 = GIF_REGISTER_XYZ2;
        cursor++;

        if (level == 0)
        {
            for (s32 i = 0; i < strips; i++)
            {
                *cursor++ = (s64)(s32)((8 + i * 0x200) | 0x80000);
                *cursor++ = gs_xyz2(left + i * (size * 16) / strips, top, 0xFFFFFF);
                *cursor++ = (s64)(s32)((source_height * 16 + 8) << 16 | ((i + 1) * 0x200 + 8));
                *cursor++ = gs_xyz2(left + (i + 1) * (size * 16) / strips, top + size * 16, 0xFFFFFF);
            }
        }
        else
        {
            for (s32 i = 0; i < strips; i++)
            {
                *cursor++ = (s64)(s32)((0x10 + i * 0x200) | 0x100000);
                *cursor++ = gs_xyz2(left + i * (size * 16) / strips, top, 0xFFFFFF);
                *cursor++ = (s64)(s32)((source_height * 16 + 0x10) << 16 | ((i + 1) * 0x200 + 0x10));
                *cursor++ = gs_xyz2(left + (i + 1) * (size * 16) / strips, top + size * 16, 0xFFFFFF);
            }
        }

        size >>= 1;
        log2--;
    }

    *cursor++ = GIF_TAG_NREG(1) | 8;
    *cursor = 0;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
    cursor++;
    *cursor++ = 0x61;
    *cursor++ = GS_REGISTER_TEX1_1;
    *cursor++ = 0;
    *cursor++ = GS_REGISTER_TEXFLUSH;
    *cursor++ = func_004DBCA0(display, 0);
    *cursor++ = GS_REGISTER_FRAME_1;
    *cursor++ = func_004DBCA0(display, 2);
    *cursor++ = GS_REGISTER_XYOFFSET_1;
    *cursor++ = func_004DBCA0(display, 3);
    *cursor++ = GS_REGISTER_SCISSOR_1;
    *cursor++ = 0x44;
    *cursor++ = GS_REGISTER_ALPHA_1;
    *cursor++ = 0;
    *cursor++ = GS_REGISTER_FBA_1;

    if (unkae)
    {
        *cursor++ = 0x3000D;
    }
    else
    {
        *cursor++ = 0x30000;
    }

    *cursor++ = GS_REGISTER_TEST_1;
    size = 0x100;
    log2 = 8;
    float strength = unka0;
    float weight = strength / unkac;

    for (s32 i = 0; i < unkac; i++)
    {
        weight /= 1.0f - weight;
    }

    s32 used = 0;

    for (s32 level = 0; level < 5; level++)
    {
        if (level != D_004EC5D0[unkac - 1][used])
        {
            size >>= 1;
            log2--;
        }
        else
        {
            used++;
            *cursor++ = GIF_TAG_NREG(1) | 3;
            *cursor = 0;
            reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
            cursor++;
            u32 address = addresses[level] >> 6;
            s32 width = size < 0x40 ? 0x40 : size;
            *cursor++ = (s64)log2 << 30 | (u32)(log2 << 26 | (psm << 20 | (address | (width / 64) << 14))) | 4ULL << 32;
            *cursor++ = GS_REGISTER_TEX0_1;
            *cursor++ = 0x156;
            *cursor++ = GS_REGISTER_PRIM;
            *cursor++ = (u32)((color & 0xFFFFFF) | (s32)(128.0f * weight) << 24);
            *cursor++ = GS_REGISTER_RGBAQ;
            weight *= (1.0f + unka4) * (1.0f - strength / unkac);
            s32 strips = area->width / 32;

            if (strips <= 0)
            {
                strips = 1;
            }

            s32 left = (0x800 - area->width / 2) * 16;
            s32 top = (0x800 - area->height / 2) * 16;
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
                *cursor++ = (s64)(s32)(i * size * 16 / strips);
                *cursor++ = gs_xyz2(left + i * 0x200, top, 0xFFFFFF);
                *cursor++ = (s64)(s32)(size << 20 | size * ((i + 1) * 16) / strips);
                *cursor++ = gs_xyz2(left + (i + 1) * 0x200, top + area->height * 16, 0xFFFFFF);
            }

            size >>= 1;
            log2--;
        }
    }

    *cursor++ = GIF_TAG_NREG(1) | GIF_TAG_EOP | 4;
    *cursor = 0;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
    cursor++;
    *cursor++ = 0x44;
    *cursor++ = GS_REGISTER_ALPHA_1;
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

/** @brief Delete the packet and destroy the object. */
LibClass1726C0::~LibClass1726C0()
{
    delete packet;
}

/** @brief Set the object up and allocate its packet. */
LibClass1726C0::LibClass1726C0()
{
    unka0 = 0.5f;
    unka4 = 0;
    color = 0x80808080;
    unkac = 3;
    unkad = 0;
    unkae = 0;
    unkaf = 0;
    unk65 = 0;
    set_type_id(0xE01);
    set_draw_flags(LIB_DRAW_FLAG_0400);
    packet = new (0) LibPacketBuffer(0x1E0);
}

/**
 * @brief Send the data on VIF1 in normal mode.
 * @param channel DMA channel; unused.
 */
void LibClass172750::submit_dma(u32 channel)
{
    dma_pending = 1;
    *D1_QWC = packet_quadwords;
    *D1_MADR = packet_address;
    *D_STAT = D_STAT_CIS1;
    *D1_CHCR = DMA_CHCR_START | DMA_CHCR_DIR_FROM_MEMORY;
}

/**
 * @brief Finish the packet.
 * @param channel DMA channel; unused.
 */
void LibClass172750::complete_dma(u32 channel)
{
    lib_finish_packet(this);
}

/** @brief Queue the object's DMA submission on VIF1. */
void LibClass172750::render()
{
    resident_dma_queue_push(g_vif1_dma_queue, this);
}

/**
 * @brief Rebuild the packet when the display's frame changes: draw the whole display in 64-pixel sprite strips with
 *        the frame masked off, then restore FRAME_1, ZBUF_1 and TEST_1.
 * @param matrix View matrix; unused.
 * @param context Packet building context; unused.
 */
void LibClass172750::build_packet(const void* matrix, void* context)
{
    u64 frame = func_004DBCA0(display, 0) | ((u64)0xFFFFFF << 32);

    if (tex0 != frame)
    {
        tex0 = frame;
        resident_packet_rewind(packet);
        u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));
        cursor[0] = 0;
        u32* vif = reinterpret_cast<u32*>(cursor + 1);
        vif[0] = 0x06008000;
        u32* direct = vif + 1;
        owner = (LibUpdateList*)g_renderer;
        LibDisplayArea* area = &display->display_area;
        GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor + 2);
        tag->tag = GIF_TAG_NREG(1) | 6;
        tag->registers = 0;
        tag->fields.register0 = GIF_REGISTER_AD;
        cursor[4] = frame;
        cursor[5] = GS_REGISTER_FRAME_1;
        cursor[6] = 0x32000000 | ((u64)1 << 32);
        cursor[7] = GS_REGISTER_ZBUF_1;
        cursor[8] = 0x30000;
        cursor[9] = GS_REGISTER_TEST_1;
        cursor[10] = GS_PRIM_SPRITE;
        cursor[11] = GS_REGISTER_PRIM;
        cursor[12] = 0;
        cursor[13] = GS_REGISTER_FBA_1;
        cursor[14] = 0;
        cursor[15] = GS_REGISTER_RGBAQ;

        s32 strips = area->width / 64;
        s32 left = (0x800 - area->width / 2) * 16;
        s32 top = (0x800 - area->height / 2) * 16;

        tag = reinterpret_cast<GsGifTag*>(cursor + 16);
        tag->tag = GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST | strips;
        tag->registers = 0;
        tag->fields.register0 = GIF_REGISTER_XYZ2;
        tag->fields.register1 = GIF_REGISTER_XYZ2;
        cursor += 18;

        for (s32 i = 0; i < strips; i++)
        {
            cursor[0] = gs_xyz2(left + i * 0x400, top, 0xFFFFFF);
            cursor[1] = gs_xyz2(left + (i + 1) * 0x400, top + area->height * 16, 0xFFFFFF);
            cursor += 2;
        }

        tag = reinterpret_cast<GsGifTag*>(cursor);
        tag->tag = GIF_TAG_NREG(1) | GIF_TAG_EOP | 3;
        tag->registers = 0;
        tag->fields.register0 = GIF_REGISTER_AD;
        cursor[2] = func_004DBCA0(display, 0);
        cursor[3] = GS_REGISTER_FRAME_1;
        cursor[4] = func_004DBCA0(display, 1);
        cursor[5] = GS_REGISTER_ZBUF_1;
        cursor[6] = func_004DBCA0(display, 4);
        cursor[7] = GS_REGISTER_TEST_1;
        resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor + 8));
        packet_quadwords = resident_packet_end_unmask_path3(packet);
        *direct = VIF_DIRECTHL(packet_quadwords - 2);
        packet_address = resident_packet_get_address(packet);
    }

    unk63 = 1;
}

/** @brief Delete the packet and destroy the object. */
LibClass172750::~LibClass172750()
{
    delete packet;
}

/** @brief Set the object up and allocate its packet. */
LibClass172750::LibClass172750()
{
    unk65 = 0;
    set_type_id(0xE00);
    set_draw_flags(LIB_DRAW_FLAG_0400);
    packet = new (0) LibPacketBuffer(0x40);
    FlushCache(0);
    tex0 = 0;
}

/** @brief Draw in bucket 7. */
void LibClass1726C0::set_default_draw_bucket()
{
    draw_bucket = 7;
}

/**
 * @brief Return the bounding sphere Lib culls against.
 * @return Sphere in a local of this function: zero centre and a radius of 1e30, so the object is never culled.
 */
const LibVector4* LibClass1726C0::get_bounding_sphere()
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
void LibClass1726C0::destroy()
{
    owner = 0;
    LibTransformOwner::destroy();
}

/** @brief Draw in bucket 7. */
void LibClass172750::set_default_draw_bucket()
{
    draw_bucket = 7;
}

/**
 * @brief Return the bounding sphere Lib culls against.
 * @return Sphere in a local of this function: zero centre and a radius of 1e30, so the object is never culled.
 */
const LibVector4* LibClass172750::get_bounding_sphere()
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
void LibClass172750::destroy()
{
    owner = 0;
    LibTransformOwner::destroy();
}

/** @brief Destroy the list receiver and its embedded sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}
