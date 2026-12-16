#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/status_camera.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/dma_queue.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "main/archive.h"
#include "main/decode.h"
#include "main/resource_queue.h"
#include "overlays/lib/image_header.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/lib/color_fade.h"

extern "C" void* D_001B6610;

/** GS A+D packet that flushes the texture cache and sets context 2's texture, blend and test state. */
struct FieldTextureStatePacket
{
    GsGifTag tag;
    GsRegisterValue registers[6];
};

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldClass15BBB0::get_default_list_kind()
{
    return 3;
}

/** @brief Draw in bucket 9. */
void FieldClass15BBB0::set_default_draw_bucket()
{
    draw_bucket = 9;
}

/** @brief Detach the object and add it to the resident release queue. */
void FieldClass15BBB0::destroy()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Free a marker slot.
 * @param marker Marker to clear.
 */
static inline void clear_marker(FieldClass15BBB0Marker* marker)
{
    marker->kind = -1;
    marker->timer = 0.0f;
    marker->pulsing = 0;
    marker->fading = 0;
    marker->expiring = 0;
}

/**
 * @brief Advance a marker's timer: count an expiring marker down, swing a pulsing one between 15 and 30, or fade a
 * plain one in up to 30.
 * @param marker Marker to advance.
 */
extern "C" void func_002FE8C0(FieldClass15BBB0Marker* marker)
{
    if (marker->kind == -1)
    {
        return;
    }

    if (marker->expiring)
    {
        marker->timer -= g_frame_ticks;

        if (marker->timer <= 0.0f)
        {
            clear_marker(marker);
        }
    }
    else if (marker->pulsing)
    {
        if (marker->fading)
        {
            marker->timer -= 0.25f * g_frame_ticks;

            if (marker->timer <= 15.0f)
            {
                marker->timer = 15.0f;
                marker->fading = 0;
            }
        }
        else
        {
            marker->timer += 0.25f * g_frame_ticks;

            if (marker->timer >= 30.0f)
            {
                marker->timer = 30.0f;
                marker->fading = 1;
            }
        }
    }
    else if (marker->timer < 30.0f)
    {
        marker->timer += g_frame_ticks;

        if (marker->timer > 30.0f)
        {
            marker->timer = 30.0f;
        }
    }
}

/**
 * @brief Show a marker of the given kind unless one is already up, in the first free slot.
 * @param object Window that owns the markers.
 * @param kind Marker kind; picks the height.
 * @param pulsing Whether the marker pulses.
 */
extern "C" void func_002FEA60(FieldClass15BBB0* object, s8 kind, bool pulsing)
{
    for (s32 i = 0; i < 4; i++)
    {
        if (object->markers[i].kind == kind)
        {
            return;
        }
    }

    for (s32 i = 0; i < 4; i++)
    {
        if (object->markers[i].kind == -1)
        {
            object->markers[i].kind = -1;
            object->markers[i].timer = 0.0f;
            object->markers[i].pulsing = false;
            object->markers[i].fading = false;
            object->markers[i].expiring = false;
            object->markers[i].kind = kind;
            object->markers[i].pulsing = pulsing;

            if (object->unk9c4 != 0x8D0)
            {
                switch (kind)
                {
                case 2:
                    object->markers[i].x = 0x2C;
                    object->markers[i].y = 0x144;
                    return;
                case 4:
                case 5:
                    object->markers[i].x = 0x2C;
                    object->markers[i].y = 0x124;
                    return;
                default:
                    object->markers[i].x = 0x2C;
                    object->markers[i].y = 0x2C;
                    return;
                }
            }
            else
            {
                switch (kind)
                {
                case 2:
                    object->markers[i].x = 0x149;
                    object->markers[i].y = 0x144;
                case 4:
                case 5:
                    object->markers[i].x = 0x149;
                    object->markers[i].y = 0x124;
                    return;
                default:
                    object->markers[i].x = 0x149;
                    object->markers[i].y = 0x2C;
                    return;
                }
            }

            return;
        }
    }
}

/**
 * @brief Add the texture state packet to the object's packet: TEXFLUSH, TEXCLUT, TEX1_2, ALPHA_2, TEST_2 and TEXA.
 * @param object Field camera overlay whose packet to extend.
 */
extern "C" void func_002FEC10(FieldClass15BBB0* object)
{
    FieldTextureStatePacket* state = reinterpret_cast<FieldTextureStatePacket*>(resident_packet_reserve(object->packet, 7));

    if (state == 0)
    {
        return;
    }

    state->tag.tag = GIF_TAG_NREG(1) | GIF_TAG_EOP | 6;
    state->tag.registers = 0;
    state->tag.fields.register0 = GIF_REGISTER_AD;
    state->registers[0].data = 1;
    state->registers[0].address = GS_REGISTER_TEXFLUSH;
    state->registers[1].data = 4;
    state->registers[1].address = GS_REGISTER_TEXCLUT;
    state->registers[2].data = 0x61;
    state->registers[2].address = GS_REGISTER_TEX1_2;
    state->registers[3].data = 0x44;
    state->registers[3].address = GS_REGISTER_ALPHA_2;
    state->registers[4].data = 0x5000D;
    state->registers[4].address = GS_REGISTER_TEST_2;
    state->registers[5].data = 0x8000008080ULL;
    state->registers[5].address = GS_REGISTER_TEXA;
    resident_packet_align_cursor(object->packet, reinterpret_cast<u8*>(state + 1));
}

/**
 * @brief Start the object's DMA chain on channel 1 (VIF1).
 * @param channel DMA channel; unused.
 */
void FieldClass15BBB0::submit_dma(u32 channel)
{
    dma_pending = 1;
    *D1_QWC = 0;
    *D1_TADR = reinterpret_cast<u32>(chain) & 0x0FFFFFFF;
    *D_STAT = D_STAT_CIS1;
    *D1_CHCR = DMA_CHCR_START | DMA_CHCR_MODE_CHAIN | DMA_CHCR_DIR_FROM_MEMORY;
}

/**
 * @brief Finish the object's packet.
 * @param channel DMA channel; unused.
 */
void FieldClass15BBB0::complete_dma(u32 channel)
{
    lib_finish_packet(this);
}

/** @brief Queue the object's DMA submission. */
void FieldClass15BBB0::render()
{
    resident_dma_queue_push(reinterpret_cast<ResidentDmaQueue*>(D_001B6610), this);
}

/** Glyph of the disc change prompt: its texture rectangle in 4096ths, packed as u and v halves, and its size. */
struct FieldPromptGlyph
{
    u32 first;
    u32 second;
    u16 width;
    u16 height;
    u32 unk0c;
};

extern "C" const FieldPromptGlyph D_31A5C4[];

extern "C" const FieldPromptGlyph D_31A6A4[];

/**
 * @brief Build a grey RGBAQ colour with the same level in every component.
 * @param level Component level.
 * @return Packed colour.
 */
static inline u32 grey_colour(u32 level)
{
    return level << 24 | (level << 16 | (level | level << 8));
}

/**
 * @brief Build a marker's grey level from its timer.
 * @param timer Marker timer, full at 30.
 * @param strength Level scale.
 * @return Packed colour.
 */
static inline u32 prompt_colour(float timer, float strength)
{
    return grey_colour((u32)(128.0f * (timer / 30.0f) * strength));
}

/**
 * @brief Build an XYZ2 value for a point of the screen.
 * @param depth Depth value.
 * @param x Horizontal position in pixels.
 * @param y Vertical position in pixels.
 * @return XYZ2 register value.
 */
static inline u64 screen_point(s32 depth, s32 x, s32 y)
{
    return ((s64)depth << 32) | ((s64)(x << 4) | ((s64)(y << 4) << 16));
}

/**
 * @brief Find a texture's slot, freeing unstamped textures and then the whole cache when it doesn't fit.
 * @param image Image to upload.
 * @param name Image name.
 * @param id Image ID.
 * @param slot Texture slot.
 * @param flags Texture flags.
 * @return VRAM word address, or less than two when nothing fits.
 */
static inline u32 find_prompt_texture(LibImageInfo* image, u32 name, s32 id, s32 slot, u16 flags)
{
    u32 address = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(image), name, id, slot, flags, 1, 0);

    if (address < 2)
    {
        g_texture_cache->release_unstamped();
        address = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(image), name, id, slot, flags, 1, 0);

        if (address < 2)
        {
            g_texture_cache->reset();
            address = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(image), name, id, slot, flags, 1, 0);
        }
    }

    return address;
}

/**
 * @brief Build the disc change screen's packet: upload the five background strips and draw them, upload the prompt
 *        image, then draw each marker's prompt with a shadow.
 * @param matrix View matrix; unused.
 * @param context Packet building context; unused.
 */
void FieldClass15BBB0::build_packet(const void* matrix, void* context)
{
    unk63 = 0;
    dma_pending = 0;

    if (!unk9fd_1)
    {
        return;
    }

    resident_packet_rewind(packet);
    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));
    packet_start = cursor;
    vif_flush = reinterpret_cast<u32*>(cursor);
    *cursor = 0;
    cursor++;
    *vif_flush = VIF_FLUSH;
    *cursor = 0;
    *reinterpret_cast<u32*>(cursor) = 0x06008000;
    vif_direct = reinterpret_cast<u32*>(cursor) + 1;
    cursor++;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
    cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 7));

    if (!cursor)
    {
        return;
    }

    cursor[0] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 6;
    reinterpret_cast<GsGifTag*>(cursor)->fields.register0 = GIF_REGISTER_AD;
    cursor[2] = 0x61;
    cursor[3] = GS_REGISTER_TEX1_2;
    cursor[4] = 0x356;
    cursor[5] = GS_REGISTER_PRIM;
    *reinterpret_cast<u32*>(cursor + 6) = grey_colour((u32)(128.0f * (unk9bc / 20.0f)));
    cursor[7] = GS_REGISTER_RGBAQ;
    cursor[8] = 0x5000D;
    cursor[9] = GS_REGISTER_TEST_2;
    cursor[10] = 0x44;
    cursor[11] = GS_REGISTER_ALPHA_2;
    cursor[12] = 0x8000008080ULL;
    cursor[13] = GS_REGISTER_TEXA;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor + 14));
    // TODO: only the byte-offset address keeps this separate from the other uses of chain, as the game has it.
    chain_cursor = reinterpret_cast<DmaSourceTag*>(reinterpret_cast<u32>(reinterpret_cast<u8*>(this) + 0x130) | UNCACHED_SEGMENT);
    LibImageHeader* header = reinterpret_cast<LibImageHeader*>(((reinterpret_cast<u32>(unk980[0]) + 127) & ~127) + 0x10);
    LibImageInfo* image = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(header) + header->image_offset);
    g_texture_cache->stamp = 1;
    u32 address = find_prompt_texture(image, 0x4A6F686E, 0x3F, 0x3F, 0);
    g_texture_cache->stamp = 0;

    if (address > 1)
    {
        texture = address;
    }
    else
    {
        return;
    }

    s32 column = 0;

    for (s32 i = 0; i < 5; i++, column += 0x80)
    {
        header = reinterpret_cast<LibImageHeader*>((((reinterpret_cast<u32>(unk980[i]) + 127) & ~127) + 0x10) | UNCACHED_SEGMENT);
        LibImageInfo* strip_image = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(header) + header->image_offset);

        if ((((reinterpret_cast<u32>(chain_cursor) & 0x0FFFFFFF) - reinterpret_cast<u32>(chain)) >> 4) < 0x7E)
        {
            u64* upload = reinterpret_cast<u64*>(reinterpret_cast<u8*>(header) + strip_image->pixel_offset);
            reinterpret_cast<u32*>(upload)[0] = VIF_FLUSH;
            reinterpret_cast<u32*>(upload)[2] = 0x06008000;
            reinterpret_cast<u32*>(upload)[3] = VIF_DIRECTHL(((strip_image->data_size + 0x80) >> 4) - 1);
            upload[4] = (upload[4] & ~(0x3FFFULL << 32)) | ((u64)texture >> 6) << 32;
            *reinterpret_cast<u64*>(reinterpret_cast<u32>(upload + 12) | EE_UNCACHED_ACCELERATED) = 0;
            *reinterpret_cast<u64*>(reinterpret_cast<u32>(upload + 13) | EE_UNCACHED_ACCELERATED) = 0;
            (chain_cursor++)->control = DMA_TAG((u32)(((s32)strip_image->data_size >> 4) + 8), DMA_TAG_ID_REF, reinterpret_cast<u32>(upload) & 0x0FFFFFFF);
        }

        resident_packet_add_register(packet, GS_REGISTER_TEXFLUSH, 0);
        resident_packet_set_tex0_2(packet, g_texture_cache->entries[g_texture_cache->slot_entries[0x3F]].tex0);
        cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 3));

        if (!cursor)
        {
            return;
        }

        cursor[0] = GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register0 = GIF_REGISTER_UV;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register1 = GIF_REGISTER_XYZ2;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register2 = GIF_REGISTER_UV;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register3 = GIF_REGISTER_XYZ2;
        cursor[2] = texel_centre(0, 0);
        cursor[3] = ((s64)(top << 4) << 16 | ((column + left) << 4)) | (s64)(D_001B6694 - 0x10) << 32;
        cursor[4] = texel_centre(0x80, 0x1C0);
        cursor[5] = ((s64)((top + 0x1C0) << 4) << 16 | ((column + 0x80 + left) << 4)) | (s64)(D_001B6694 - 0x10) << 32;
        resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor + 6));
        cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));

        if (!cursor)
        {
            return;
        }

        if (reinterpret_cast<u8*>(cursor) != reinterpret_cast<u8*>(vif_flush) + 0x10)
        {
            *cursor++ = GIF_TAG_EOP;
            *cursor++ = 0;
            resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
            u32 start = reinterpret_cast<u32>(packet_start) & 0x0FFFFFFF;
            s32 qwords = ((reinterpret_cast<u32>(cursor) & 0x0FFFFFFF) - start) >> 4;
            u64 source = (u64)start << 32;
            (chain_cursor++)->control = (s64)qwords | DMA_TAG_ID_REF | source;
            *vif_direct = VIF_DIRECTHL(qwords - 1);
            packet_start = cursor;
            vif_flush = reinterpret_cast<u32*>(cursor);
            *cursor = 0;
            *vif_flush = VIF_FLUSH;
            cursor++;
            *cursor = 0;
            *reinterpret_cast<u32*>(cursor) = 0x06008000;
            vif_direct = reinterpret_cast<u32*>(cursor) + 1;
            cursor++;
            resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
        }
    }

    LibImageHeader* file = reinterpret_cast<LibImageHeader*>(((reinterpret_cast<u32>(unk980[5]) + 127) & ~127) + 0x10);
    LibImageInfo* prompt = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(file) + file->image_offset);
    g_texture_cache->stamp = 1;
    address = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(prompt), *reinterpret_cast<u32*>(file->name), file->id, 1, 0, 1, 0);

    if (address < 2)
    {
        g_texture_cache->release_unstamped();
        address = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(prompt), *reinterpret_cast<u32*>(file->name), file->id, 1, 0, 1, 0);

        if (address < 2)
        {
            g_texture_cache->reset();
            address = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(prompt), *reinterpret_cast<u32*>(file->name), file->id, 1, 0, 1, 0);
        }
    }

    g_texture_cache->stamp = 0;

    if (address > 1)
    {
        texture = address;
    }
    else
    {
        return;
    }

    header = reinterpret_cast<LibImageHeader*>((((reinterpret_cast<u32>(unk980[5]) + 127) & ~127) + 0x10) | UNCACHED_SEGMENT);

    if (header->unk02)
    {
        u32 clut = g_texture_cache->func_004A6EA0(header, 0, 0);

        if (clut)
        {
            u64* upload = reinterpret_cast<u64*>(reinterpret_cast<u8*>(header) + header->palette_offset);
            reinterpret_cast<u32*>(upload)[0] = VIF_FLUSH;
            reinterpret_cast<u32*>(upload)[2] = 0x06008000;
            reinterpret_cast<u32*>(upload)[3] = VIF_DIRECTHL(((u32)(header->palette_size + 0x80) >> 4) - 1);
            upload[4] = (upload[4] & ~(0x3FFFULL << 32)) | ((u64)clut >> 6) << 32;
            *reinterpret_cast<u64*>(reinterpret_cast<u32>(upload + 12) | EE_UNCACHED_ACCELERATED) = 0;
            *reinterpret_cast<u64*>(reinterpret_cast<u32>(upload + 13) | EE_UNCACHED_ACCELERATED) = 0;
            (chain_cursor++)->control = DMA_TAG((u32)((header->palette_size >> 4) + 8), DMA_TAG_ID_REF, reinterpret_cast<u32>(upload) & 0x0FFFFFFF);
        }
    }

    LibImageInfo* pixel_image = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(header) + header->image_offset);

    if ((((reinterpret_cast<u32>(chain_cursor) & 0x0FFFFFFF) - reinterpret_cast<u32>(chain)) >> 4) < 0x7E)
    {
        u64* upload = reinterpret_cast<u64*>(reinterpret_cast<u8*>(header) + pixel_image->pixel_offset);
        reinterpret_cast<u32*>(upload)[0] = VIF_FLUSH;
        reinterpret_cast<u32*>(upload)[2] = 0x06008000;
        reinterpret_cast<u32*>(upload)[3] = VIF_DIRECTHL(((pixel_image->data_size + 0x80) >> 4) - 1);
        upload[4] = (upload[4] & ~(0x3FFFULL << 32)) | ((u64)texture >> 6) << 32;
        *reinterpret_cast<u64*>(reinterpret_cast<u32>(upload + 12) | EE_UNCACHED_ACCELERATED) = 0;
        *reinterpret_cast<u64*>(reinterpret_cast<u32>(upload + 13) | EE_UNCACHED_ACCELERATED) = 0;
        (chain_cursor++)->control = DMA_TAG((u32)(((s32)pixel_image->data_size >> 4) + 8), DMA_TAG_ID_REF, reinterpret_cast<u32>(upload) & 0x0FFFFFFF);
    }

    resident_packet_add_register(packet, GS_REGISTER_TEXFLUSH, 0);
    u64 tex0 = g_texture_cache->entries[g_texture_cache->slot_entries[1]].tex0;
    u64 clut_tex0 = g_texture_cache->get_clut_tex0(0, 0, 1) | 0x621300000ULL;
    tex0 = tex0 | (4ULL << 32) | g_texture_cache->get_clut_tex0(0, 0, 2);
    resident_packet_set_tex0_2(packet, clut_tex0);
    resident_packet_set_tex0_2(packet, tex0);

    for (s32 i = 0; i < 4; i++)
    {
        if (markers[i].kind == -1)
        {
            continue;
        }

        s32 index = markers[i].kind * 2;
        s32 x = markers[i].x;
        s32 y = markers[i].y;
        u32 color = prompt_colour(markers[i].timer, 0.5f);
        const FieldPromptGlyph* glyphs;

        switch (g_field_context_ref->context->unkdc)
        {
        case 0:
            glyphs = D_31A5C4;
            break;
        case 1:
            glyphs = D_31A6A4;
            break;
        }

        float left_u = (float)(glyphs[index + 1].first & 0xFFFF) / 4096.0f;
        float top_v = (float)(glyphs[index + 1].first >> 16) / 4096.0f;
        float right_u = (float)(glyphs[index + 1].second & 0xFFFF) / 4096.0f;
        float bottom_v = (float)(glyphs[index + 1].second >> 16) / 4096.0f;
        resident_packet_set_alpha_2(packet, D_4ED330[1]);
        cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 4));

        if (!cursor)
        {
            return;
        }

        cursor[0] = GIF_TAG_NREG(6) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register0 = GIF_REGISTER_PRIM;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register1 = GIF_REGISTER_RGBAQ;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register2 = GIF_REGISTER_UV;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register3 = GIF_REGISTER_XYZ2;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register4 = GIF_REGISTER_UV;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register5 = GIF_REGISTER_XYZ2;
        cursor[2] = 0x356;
        *reinterpret_cast<u32*>(cursor + 3) = color;
        cursor[4] = texel_centre((s32)(512.0f * left_u), (s32)(512.0f * top_v));
        cursor[5] = screen_point(D_001B6694, x + 4 + left, y + 4 + top);
        cursor[6] = texel_centre((s32)(512.0f * right_u), (s32)(512.0f * bottom_v));
        cursor[7] = screen_point(D_001B6694, left + (x + 4 + glyphs[index + 1].width), top + (y + 4 + glyphs[index + 1].height));
        resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor + 8));
        resident_packet_set_alpha_2(packet, D_4ED330[0]);
        color = prompt_colour(markers[i].timer, 1.0f);
        left_u = (float)(glyphs[index].first & 0xFFFF) / 4096.0f;
        top_v = (float)(glyphs[index].first >> 16) / 4096.0f;
        right_u = (float)(glyphs[index].second & 0xFFFF) / 4096.0f;
        bottom_v = (float)(glyphs[index].second >> 16) / 4096.0f;
        cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 4));

        if (!cursor)
        {
            return;
        }

        cursor[0] = GIF_TAG_NREG(6) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register0 = GIF_REGISTER_PRIM;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register1 = GIF_REGISTER_RGBAQ;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register2 = GIF_REGISTER_UV;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register3 = GIF_REGISTER_XYZ2;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register4 = GIF_REGISTER_UV;
        reinterpret_cast<GsGifTag*>(cursor)->fields.register5 = GIF_REGISTER_XYZ2;
        cursor[2] = 0x356;
        *reinterpret_cast<u32*>(cursor + 3) = color;
        cursor[4] = texel_centre((s32)(512.0f * left_u), (s32)(512.0f * top_v));
        cursor[5] = screen_point(D_001B6694, x + left, y + top);
        cursor[6] = texel_centre((s32)(512.0f * right_u), (s32)(512.0f * bottom_v));
        cursor[7] = screen_point(D_001B6694, left + (x + glyphs[index].width), top + (y + glyphs[index].height));
        resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor + 8));
    }

    func_002FEC10(this);
    cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));
    cursor[0] = GIF_TAG_EOP;
    cursor[1] = 0;
    cursor[2] = 0;
    reinterpret_cast<u32*>(cursor)[6] = VIF_FLUSH;
    reinterpret_cast<u32*>(cursor)[7] = 0x06000000;
    cursor += 4;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
    u32 start = reinterpret_cast<u32>(packet_start) & 0x0FFFFFFF;
    s32 qwords = ((reinterpret_cast<u32>(cursor) & 0x0FFFFFFF) - start) >> 4;
    *vif_direct = VIF_DIRECTHL(qwords - 2);
    (chain_cursor++)->control = (s64)qwords | (u64)(reinterpret_cast<u32>(packet_start) & 0x0FFFFFFF) << 32;

    if (texture && ((reinterpret_cast<u32>(chain_cursor) & 0x0FFFFFFF) - reinterpret_cast<u32>(reinterpret_cast<u8*>(this) + 0x130)) >> 4)
    {
        unk63 = 1;
    }
}

extern "C" s32 sceCdDiskReady(s32 mode);

extern "C" s32 sceCdGetDiskType(void);

extern "C" void func_0027B6D0(FieldClass1557B0* list);

extern "C" void func_00226110(FieldClass152410* owner, s32 flag);

/**
 * @brief Start every marker of a kind counting down.
 * @param object Window that owns the markers.
 * @param kind Marker kind.
 */
static inline void expire_markers(FieldClass15BBB0* object, s8 kind)
{
    for (s32 i = 0; i < 4; i++)
    {
        if (object->markers[i].kind == kind)
        {
            object->markers[i].expiring = 1;
        }
    }
}

/**
 * @brief Drop the animation player's current node and release its two cached nodes.
 * @param player Animation player.
 */
static inline void release_motions(FieldClass1502E0* player)
{
    player->unk7c = 0;

    for (s32 i = 0; i < 2; i++)
    {
        if (player->unk80[i])
        {
            player->unk80[i]->func_001DD7B0();
            player->unk80[i] = 0;
        }
    }
}

/**
 * @brief Run the disc change screen: free the field, decode the prompt images, wait for the other disc, then start the
 * scene load.
 */
void FieldClass15BBB0::update()
{
    ResidentCheckedRecord* record = reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));

    for (s32 i = 0; i < 4; i++)
    {
        func_002FE8C0(&markers[i]);
    }

    if (unk9c8 > 6 && unk9c8 < 0x60 && unk9bc < 20.0f)
    {
        unk9bc += g_frame_ticks;
    }

    switch (unk9c8)
    {
    case 0:
        if (unk9c0 >= 0)
        {
            if (resident_archive_has_resource(g_resource_archive, record->unk23 + 1) == 1)
            {
                unk9c8 = 0x7F;
            }
            else
            {
                unk9c8 = 1;
            }
        }
        else
        {
            unk9c8 = 1;
        }

        break;
    case 1:
    {
        if (g_field_context_ref->context->unkdd.unk6)
        {
            break;
        }

        g_program_running = 0;
        FieldClass1530A0* change = new FieldClass1530A0(-1, 2);

        if (!change)
        {
            break;
        }

        if (unk9ca < 0)
        {
            unk9ca = record->unk23 == 0;
        }

        record->unk23 = unk9ca;
        g_field_context_ref->context->unk4c->func_001DD730();
        func_001DEF00(reinterpret_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04));
        func_001DEF70(reinterpret_cast<FieldClass150060*>(g_field_context_ref->context->unk04), 1);
        static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->func_001DD730();
        change->unk18 = &receiver;
        g_update_list->append_node(change, -1);
        func_00226110(static_cast<FieldClass152410*>(g_field_context_ref->context->unk14), 0);
        FieldClass1557B0* music = reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58);
        func_0027B6D0(music);
        music->func_001DD730();
        func_0027CB50(music, -1, 60, 0);
        func_00258860(reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08), 0, unk9c0 < 0);
        static_cast<FieldClass152430*>(g_field_context_ref->context->unk18)->func_00204370(0, 1);
        static_cast<FieldClass1505F0*>(g_field_context_ref->context->unk3c)->func_001DD730();
        func_001FEDF0(reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38));
        reinterpret_cast<FieldClass15B0E0*>(g_field_context_ref->context->unk64)->func_002D1D70();
        static_cast<FieldClass156B50*>(g_field_context_ref->context->unk20)->unk34_4 = 1;
        unk9c8 = 2;
        g_field_context_ref->context->unkdd.unk2 = 1;

        if (unk9c0 >= 0 && unk9fd_0)
        {
            field_request_loader_removal(static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30), 1);
        }

        break;
    }
    case 2:
    {
        if (!receiver.requested)
        {
            break;
        }

        FieldClass150EB0* player = static_cast<FieldClass150EB0*>(g_field_context_ref->context->unk18);
        player->func_00204E40(0);
        player->func_00228DD0();

        if (player->unk3a0)
        {
            release_motions(player->unk3a0);
        }

        func_00201FF0(g_field_context_ref->context->unk2c, 0);
        unk9c4 = field_random_spread(3) + 0x8CF;
        unk9c8 = 3;
        break;
    }
    case 3:
    {
        func_00433AA0();
        u32 size = resident_get_resource_size(g_resource_archive, unk9c4);
        unk998 = reinterpret_cast<u32>(func_00433880(size, 0x40));

        if (!unk998)
        {
            break;
        }

        receiver.requested = 0;
        resident_queue_resource_request(g_resource_queue, unk9c4, reinterpret_cast<void*>(unk998), 0x80000000, 0x34BC0, &receiver, size, 0, 1);
        unk9c8 = 4;
        break;
    }
    case 4:
    {
        u32 size = resident_get_resource_size(g_resource_archive, unk9c4);

        if (!resident_find_resource_request(g_resource_queue, unk9c4, unk998, 0x80000000, size, 0) || receiver.requested)
        {
            unk9c8 = 5;
        }

        break;
    }
    case 5:
    {
        s8 index = unk9c9;

        if (index == 5)
        {
            index += g_field_context_ref->context->unkdc;
        }

        unk980[unk9c9] = resident_allocate_decode_buffer(g_resident_resource_decoder, reinterpret_cast<ResidentResourceHeader*>(unk998), index, 1);

        if (!unk980[unk9c9])
        {
            break;
        }

        resident_decode_resource_block(g_resident_resource_decoder, reinterpret_cast<ResidentResourceHeader*>(unk998),
                                       reinterpret_cast<void*>((reinterpret_cast<u32>(unk980[unk9c9]) + 127) & ~127), index);
        unk9c9++;

        if (unk9c9 < 6)
        {
            break;
        }

        delete[] reinterpret_cast<u8*>(unk998);
        unk998 = 0;
        unk9c8 = 6;
        break;
    }
    case 6:
    {
        packet = new (0) FieldClass1525F0(0x400);

        if (!packet)
        {
            break;
        }

        s32 i;
        FieldClass1516A0* field = reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38);

        for (i = 0; i < 8; i++)
        {
            if (field->effects.objects[i])
            {
                field->effects.objects[i]->func_001DD7B0();
                field->effects.objects[i] = 0;
            }
        }

        if (field->unk5c4)
        {
            field->unk5c4->func_001DD7B0();
            field->unk5c4 = 0;
        }

        if (unk9c0 >= 0)
        {
            reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38)->func_00217AD0(0, 0, 0);
        }

        func_002B0D80(g_field_context_ref->context, 1, 0x7F000000);
        LibCameraContext* display = g_display;
        left = 2048 - display->display_area.width / 2;
        top = 2048 - display->display_area.height / 2;
        right = display->display_area.width / 2 + 2048;
        bottom = display->display_area.height / 2 + 2048;
        unk9fd_1 = 1;
        unk9c8 = 7;
        resident_sound_play(g_sound, 8, 0, 0, 0x7F, 0x40, 0);
        break;
    }
    case 7:
        if (g_resource_archive->read_busy)
        {
            break;
        }

        func_002FEA60(this, record->unk23, false);
        unk9c8 = 8;
        break;
    case 8:
        if (!resident_archive_get_flag_cc(g_resource_archive))
        {
            break;
        }

        unk9c8 = 9;
        break;
    case 9:
        if (resident_archive_get_flag_cc(g_resource_archive))
        {
            break;
        }

        unk9b8 = 120.0f;
        unk9c8 = 10;
        break;
    case 10:
        unk9b8 -= g_frame_ticks;

        if (unk9b8 <= 0.0f)
        {
            expire_markers(this, record->unk23);
            expire_markers(this, 2);
            expire_markers(this, 4);
            expire_markers(this, 5);
            func_002FEA60(this, 3, false);
            unk9c8 = 11;
            unk9b8 = 40.0f;
        }

        break;
    case 11:
    {
        unk9b8 -= g_frame_ticks;

        if (!(unk9b8 <= 0.0f))
        {
            break;
        }

        sceCdDiskReady(0);
        s32 type = sceCdGetDiskType();

        if (type == 1)
        {
            break;
        }

        if (type != 0x14)
        {
            unk9c8 = 7;
            resident_sound_play(g_sound, 3, 0, 0, 0x7F, 0x40, 0);
            expire_markers(this, 3);

            if (type == 0)
            {
                func_002FEA60(this, 4, true);
            }
            else
            {
                func_002FEA60(this, 2, true);
            }

            break;
        }

        if (!resident_archive_read_table(g_resource_archive))
        {
            break;
        }

        expire_markers(this, 3);
        unk9c8 = 12;
    }
    case 12:
    {
        ResidentCheckedRecord* current = reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));

        if (resident_archive_has_resource(g_resource_archive, current->unk23 + 1) == 1)
        {
            unk9c8 = 0x7D;
            resident_sound_play(g_sound, 4, 0, 0, 0x7F, 0x40, 0);
        }
        else
        {
            unk9c8 = 7;
            resident_sound_play(g_sound, 3, 0, 0, 0x7F, 0x40, 0);
            func_002FEA60(this, 2, true);
        }

        break;
    }
    case 0x7D:
        unk9bc -= g_frame_ticks;

        if (!(unk9bc <= 0.0f))
        {
            break;
        }

        unk9c8 = 0x7F;
    case 0x7F:
        if (g_field_context_ref->context->unkdd.unk6)
        {
            break;
        }

        if (unk9fd_1)
        {
            func_002B0D80(g_field_context_ref->context, 0, 0x7F000000);
        }

        g_field_context_ref->context->unkdd.unk5 = 0;
        reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38)->refresh_field_character_state();

        if (unk9c0 >= 0)
        {
            FieldClass150C10* callback = new FieldClass150C10;

            if (!callback)
            {
                break;
            }

            func_001FC400(callback, unk9c0, reinterpret_cast<const FieldVec4B*>(&unk9d0), unk9e0, unk9e4, unk9e8, name, unk9fd_0);
            field_set_update_callback(g_field_context_ref->context, callback);
        }

        unk9fd_1 = 0;
        unk9b8 = 15.0f;
        unk9c8 = 0x7E;
    case 0x7E:
        if (!g_field_context_ref->context->unkde_1)
        {
            break;
        }

        g_program_running = 1;
        g_field_context_ref->context->unkdd.unk2 = 0;
        destroy();
        break;
    }
}

// TODO: The target inlines all six Lib base destructors, one more level than the default depth allows.
#pragma push
#pragma inline_depth(6)

/** @brief Free the buffers and the packet buffer, and clear the context's camera flag. */
FieldClass15BBB0::~FieldClass15BBB0()
{
    for (s32 i = 0; i < 6; i++)
    {
        delete[] unk980[i];
        unk980[i] = 0;
    }

    delete[] reinterpret_cast<u8*>(unk998);
    unk998 = 0;
    delete packet;
    packet = 0;
    g_field_context_ref->context->unkdd.unk5 = 0;
}
#pragma pop

/** @brief Set up the camera overlay with free marker slots, no buffers, and an origin translation. */
FieldClass15BBB0::FieldClass15BBB0()
{
    unk9c8 = 0;

    for (s32 i = 0; i < 6; i++)
    {
        unk980[i] = 0;
    }

    unk998 = 0;
    unk9c9 = 0;
    unk9fd_1 = 0;
    packet = 0;
    texture = 0;
    unk9fd_2 = 0;
    unk9c0 = -1;
    memset_guess(name, 0, sizeof(name));
    unk9bc = 0;
    unk9ca = -1;
    unk65 = 0;
    set_draw_flags(LIB_DRAW_FLAG_0400);
    LibVector4 origin;
    origin.w = 1.0f;
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    set_translation_vector(&origin);
    set_type_id(0x402C);
    g_field_context_ref->context->unkdd.unk5 = 1;
}

/**
 * @brief Flag the stop request.
 * @param argument Unused.
 */
void FieldClass15BC40::func_001DDB30(void* argument)
{
    requested = 1;
}
