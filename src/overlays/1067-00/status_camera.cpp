#include "include_asm.h"
#include "main/resident_data.h"
#include "sdk/main/libcdvd_00130000.h"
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

/** Steps of FieldDiscChangeScreen::update: tear the field down, load the disc screen, ask for the disc and check it. */
enum DiscChangeStage
{
    DISC_STAGE_START = 0,
    DISC_STAGE_RELEASE_FIELD = 1,
    DISC_STAGE_WAIT_RELEASE = 2,
    DISC_STAGE_REQUEST_SCREEN = 3,
    DISC_STAGE_WAIT_SCREEN = 4,
    DISC_STAGE_DECODE_SCREEN = 5,
    DISC_STAGE_SHOW_SCREEN = 6,
    DISC_STAGE_PROMPT = 7,
    DISC_STAGE_WAIT_FLAG_SET = 8,
    DISC_STAGE_WAIT_FLAG_CLEAR = 9,
    DISC_STAGE_SETTLE = 10,
    DISC_STAGE_CHECK_DISC = 11,
    DISC_STAGE_VERIFY_DISC = 12,
    DISC_STAGE_FADE_OUT = 0x7D,
    DISC_STAGE_WAIT_SUSPEND = 0x7E,
    DISC_STAGE_FINISH = 0x7F
};

/** Marker kinds besides the disc prompt, whose kind is the disc index. */
enum DiscChangeMarker
{
    DISC_MARKER_WRONG_DISC = 2,
    DISC_MARKER_CHECKING = 3,
    DISC_MARKER_NO_DISC = 4,
    DISC_MARKER_5 = 5
};

/** sceCdGetDiskType results this screen tells apart. */
enum CdDiskType
{
    SCECdNODISC = 0x00,
    SCECdDETCT = 0x01,
    SCECdPS2DVD = 0x14
};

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
s32 FieldDiscChangeScreen::get_default_list_kind()
{
    return 3;
}

/** @brief Draw in bucket 9. */
void FieldDiscChangeScreen::set_default_draw_bucket()
{
    draw_bucket = 9;
}

/** @brief Detach the object and add it to the resident release queue. */
void FieldDiscChangeScreen::destroy()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Free a marker slot.
 * @param marker Marker to clear.
 */
static inline void clear_marker(FieldScreenMarker* marker)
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
 */
void FieldScreenMarker::advance_timer()
{
    if (kind == -1)
    {
        return;
    }

    if (expiring)
    {
        timer -= g_frame_ticks;

        if (timer <= 0.0f)
        {
            clear_marker(this);
        }
    }
    else if (pulsing)
    {
        if (fading)
        {
            timer -= 0.25f * g_frame_ticks;

            if (timer <= 15.0f)
            {
                timer = 15.0f;
                fading = 0;
            }
        }
        else
        {
            timer += 0.25f * g_frame_ticks;

            if (timer >= 30.0f)
            {
                timer = 30.0f;
                fading = 1;
            }
        }
    }
    else if (timer < 30.0f)
    {
        timer += g_frame_ticks;

        if (timer > 30.0f)
        {
            timer = 30.0f;
        }
    }
}

/**
 * @brief Show a marker of the given kind unless one is already up, in the first free slot.
 * @param kind Marker kind; picks the height.
 * @param pulsing Whether the marker pulses.
 */
void FieldDiscChangeScreen::show_marker(s8 kind, bool pulsing)
{
    for (s32 i = 0; i < 4; i++)
    {
        if (markers[i].kind == kind)
        {
            return;
        }
    }

    for (s32 i = 0; i < 4; i++)
    {
        if (markers[i].kind == -1)
        {
            markers[i].kind = -1;
            markers[i].timer = 0.0f;
            markers[i].pulsing = false;
            markers[i].fading = false;
            markers[i].expiring = false;
            markers[i].kind = kind;
            markers[i].pulsing = pulsing;

            if (screen_resource != 0x8D0)
            {
                switch (kind)
                {
                case DISC_MARKER_WRONG_DISC:
                    markers[i].x = 0x2C;
                    markers[i].y = 0x144;
                    return;
                case DISC_MARKER_NO_DISC:
                case DISC_MARKER_5:
                    markers[i].x = 0x2C;
                    markers[i].y = 0x124;
                    return;
                default:
                    markers[i].x = 0x2C;
                    markers[i].y = 0x2C;
                    return;
                }
            }
            else
            {
                switch (kind)
                {
                case DISC_MARKER_WRONG_DISC:
                    markers[i].x = 0x149;
                    markers[i].y = 0x144;
                case DISC_MARKER_NO_DISC:
                case DISC_MARKER_5:
                    markers[i].x = 0x149;
                    markers[i].y = 0x124;
                    return;
                default:
                    markers[i].x = 0x149;
                    markers[i].y = 0x2C;
                    return;
                }
            }

            return;
        }
    }
}

/**
 * @brief Add the texture state packet to the object's packet: TEXFLUSH, TEXCLUT, TEX1_2, ALPHA_2, TEST_2 and TEXA.
 */
void FieldDiscChangeScreen::add_texture_state()
{
    FieldTextureStatePacket* state = reinterpret_cast<FieldTextureStatePacket*>(resident_packet_reserve(packet, 7));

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
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(state + 1));
}

/**
 * @brief Start the object's DMA chain on channel 1 (VIF1).
 * @param channel DMA channel; unused.
 */
void FieldDiscChangeScreen::submit_dma(u32 channel)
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
void FieldDiscChangeScreen::complete_dma(u32 channel)
{
    lib_finish_packet(this);
}

/** @brief Queue the object's DMA submission. */
void FieldDiscChangeScreen::render()
{
    resident_dma_queue_push(g_vif1_dma_queue, this);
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

extern const FieldPromptGlyph D_31A5C4[];

extern const FieldPromptGlyph D_31A6A4[];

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
void FieldDiscChangeScreen::build_packet(const void* matrix, void* context)
{
    unk63 = 0;
    dma_pending = 0;

    if (!screen_shown)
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
    *reinterpret_cast<u32*>(cursor + 6) = grey_colour((u32)(128.0f * (fade_timer / 20.0f)));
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
    LibImageHeader* header = reinterpret_cast<LibImageHeader*>(((reinterpret_cast<u32>(screen_blocks[0]) + 127) & ~127) + 0x10);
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
        header = reinterpret_cast<LibImageHeader*>((((reinterpret_cast<u32>(screen_blocks[i]) + 127) & ~127) + 0x10) | UNCACHED_SEGMENT);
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

    LibImageHeader* file = reinterpret_cast<LibImageHeader*>(((reinterpret_cast<u32>(screen_blocks[5]) + 127) & ~127) + 0x10);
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

    header = reinterpret_cast<LibImageHeader*>((((reinterpret_cast<u32>(screen_blocks[5]) + 127) & ~127) + 0x10) | UNCACHED_SEGMENT);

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

        switch (g_field_context_ref->context->language)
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

    add_texture_state();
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

/**
 * @brief Start every marker of a kind counting down.
 * @param object Window that owns the markers.
 * @param kind Marker kind.
 */
static inline void expire_markers(FieldDiscChangeScreen* object, s8 kind)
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
static inline void release_motions(FieldMotionList* player)
{
    player->current = 0;

    for (s32 i = 0; i < 2; i++)
    {
        if (player->cache[i])
        {
            player->cache[i]->release();
            player->cache[i] = 0;
        }
    }
}

/**
 * @brief Run the disc change screen: free the field, decode the prompt images, wait for the other disc, then start the
 * scene load.
 */
void FieldDiscChangeScreen::update()
{
    ResidentCheckedRecord* record = reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));

    for (s32 i = 0; i < 4; i++)
    {
        markers[i].advance_timer();
    }

    if (stage > DISC_STAGE_SHOW_SCREEN && stage < 0x60 && fade_timer < 20.0f)
    {
        fade_timer += g_frame_ticks;
    }

    switch (stage)
    {
    case DISC_STAGE_START:
        if (map_index >= 0)
        {
            if (resident_archive_has_resource(g_resource_archive, record->map_mode + 1) == 1)
            {
                stage = DISC_STAGE_FINISH;
            }
            else
            {
                stage = DISC_STAGE_RELEASE_FIELD;
            }
        }
        else
        {
            stage = DISC_STAGE_RELEASE_FIELD;
        }

        break;
    case DISC_STAGE_RELEASE_FIELD:
    {
        if (g_field_context_ref->context->state_flags.menu_open)
        {
            break;
        }

        g_program_running = 0;
        FieldChangeRequest* change = new FieldChangeRequest(-1, 2);

        if (!change)
        {
            break;
        }

        if (disc_index < 0)
        {
            disc_index = record->map_mode == 0;
        }

        record->map_mode = disc_index;
        g_field_context_ref->context->controllers->release_nodes();
        static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->release_character_shadows();
        reinterpret_cast<FieldListLinks*>(g_field_context_ref->context->object_manager)->field_release_objects(1);
        static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->release_nodes();
        change->done_callback = &receiver;
        g_update_list->append_node(change, -1);
        (static_cast<FieldCamera*>(g_field_context_ref->context->camera))->reset_to_default(0);
        FieldSoundList* music = reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds);
        music->stop_sounds();
        music->release_nodes();
        switch_music_track(music, -1, 60, 0);
        release_resource_buffers(reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader), 0, map_index < 0);
        static_cast<FieldActor*>(g_field_context_ref->context->player)->set_visible(0, 1);
        static_cast<FieldEventShapeList*>(g_field_context_ref->context->event_shapes)->release_nodes();
        release_script_label(reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script));
        reinterpret_cast<FieldItemPanel*>(g_field_context_ref->context->item_panel)->release_lib_container();
        static_cast<FieldDiscNotice*>(g_field_context_ref->context->disc_notice)->hidden = 1;
        stage = DISC_STAGE_WAIT_RELEASE;
        g_field_context_ref->context->state_flags.movie_finished = 1;

        if (map_index >= 0 && after_movie)
        {
            static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list)->field_request_loader_removal(1);
        }

        break;
    }
    case DISC_STAGE_WAIT_RELEASE:
    {
        if (!receiver.requested)
        {
            break;
        }

        FieldAnimatedActor* player = static_cast<FieldAnimatedActor*>(g_field_context_ref->context->player);
        player->unload(0);
        player->stop_motion();

        if (player->motion_list)
        {
            release_motions(player->motion_list);
        }

        g_field_context_ref->context->archives->destroy_listed(0);
        screen_resource = field_random_spread(3) + 0x8CF;
        stage = DISC_STAGE_REQUEST_SCREEN;
        break;
    }
    case DISC_STAGE_REQUEST_SCREEN:
    {
        func_00433AA0();
        u32 size = resident_get_resource_size(g_resource_archive, screen_resource);
        screen_file = reinterpret_cast<u32>(func_00433880(size, 0x40));

        if (!screen_file)
        {
            break;
        }

        receiver.requested = 0;
        resident_queue_resource_request(g_resource_queue, screen_resource, reinterpret_cast<void*>(screen_file), 0x80000000, 0x34BC0, &receiver, size, 0, 1);
        stage = DISC_STAGE_WAIT_SCREEN;
        break;
    }
    case DISC_STAGE_WAIT_SCREEN:
    {
        u32 size = resident_get_resource_size(g_resource_archive, screen_resource);

        if (!resident_find_resource_request(g_resource_queue, screen_resource, screen_file, 0x80000000, size, 0) || receiver.requested)
        {
            stage = DISC_STAGE_DECODE_SCREEN;
        }

        break;
    }
    case DISC_STAGE_DECODE_SCREEN:
    {
        s8 index = decoded_count;

        if (index == 5)
        {
            index += g_field_context_ref->context->language;
        }

        screen_blocks[decoded_count] = resident_allocate_decode_buffer(g_resident_resource_decoder, reinterpret_cast<ResidentResourceHeader*>(screen_file), index, 1);

        if (!screen_blocks[decoded_count])
        {
            break;
        }

        resident_decode_resource_block(g_resident_resource_decoder, reinterpret_cast<ResidentResourceHeader*>(screen_file),
                                       reinterpret_cast<void*>((reinterpret_cast<u32>(screen_blocks[decoded_count]) + 127) & ~127), index);
        decoded_count++;

        if (decoded_count < 6)
        {
            break;
        }

        delete[] reinterpret_cast<u8*>(screen_file);
        screen_file = 0;
        stage = DISC_STAGE_SHOW_SCREEN;
        break;
    }
    case DISC_STAGE_SHOW_SCREEN:
    {
        packet = new (0) FieldGsPacket(0x400);

        if (!packet)
        {
            break;
        }

        s32 i;
        FieldDisplayScript* field = reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script);

        for (i = 0; i < 8; i++)
        {
            if (field->effects.objects[i])
            {
                field->effects.objects[i]->release();
                field->effects.objects[i] = 0;
            }
        }

        if (field->texture_transition)
        {
            field->texture_transition->release();
            field->texture_transition = 0;
        }

        if (map_index >= 0)
        {
            reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script)->load_script(0, 0, 0);
        }

        rebuild_field_display(g_field_context_ref->context, 1, 0x7F000000);
        LibCameraContext* display = g_display;
        left = 2048 - display->display_area.width / 2;
        top = 2048 - display->display_area.height / 2;
        right = display->display_area.width / 2 + 2048;
        bottom = display->display_area.height / 2 + 2048;
        screen_shown = 1;
        stage = DISC_STAGE_PROMPT;
        resident_sound_play(g_sound, 8, 0, 0, 0x7F, 0x40, 0);
        break;
    }
    case DISC_STAGE_PROMPT:
        if (g_resource_archive->read_busy)
        {
            break;
        }

        show_marker(record->map_mode, false);
        stage = DISC_STAGE_WAIT_FLAG_SET;
        break;
    case DISC_STAGE_WAIT_FLAG_SET:
        if (!resident_archive_get_flag_cc(g_resource_archive))
        {
            break;
        }

        stage = DISC_STAGE_WAIT_FLAG_CLEAR;
        break;
    case DISC_STAGE_WAIT_FLAG_CLEAR:
        if (resident_archive_get_flag_cc(g_resource_archive))
        {
            break;
        }

        stage_timer = 120.0f;
        stage = DISC_STAGE_SETTLE;
        break;
    case DISC_STAGE_SETTLE:
        stage_timer -= g_frame_ticks;

        if (stage_timer <= 0.0f)
        {
            expire_markers(this, record->map_mode);
            expire_markers(this, DISC_MARKER_WRONG_DISC);
            expire_markers(this, DISC_MARKER_NO_DISC);
            expire_markers(this, DISC_MARKER_5);
            show_marker(DISC_MARKER_CHECKING, false);
            stage = DISC_STAGE_CHECK_DISC;
            stage_timer = 40.0f;
        }

        break;
    case DISC_STAGE_CHECK_DISC:
    {
        stage_timer -= g_frame_ticks;

        if (!(stage_timer <= 0.0f))
        {
            break;
        }

        sceCdDiskReady(0);
        s32 type = sceCdGetDiskType();

        if (type == SCECdDETCT)
        {
            break;
        }

        if (type != SCECdPS2DVD)
        {
            stage = DISC_STAGE_PROMPT;
            resident_sound_play(g_sound, 3, 0, 0, 0x7F, 0x40, 0);
            expire_markers(this, DISC_MARKER_CHECKING);

            if (type == SCECdNODISC)
            {
                show_marker(DISC_MARKER_NO_DISC, true);
            }
            else
            {
                show_marker(DISC_MARKER_WRONG_DISC, true);
            }

            break;
        }

        if (!resident_archive_read_table(g_resource_archive))
        {
            break;
        }

        expire_markers(this, DISC_MARKER_CHECKING);
        stage = DISC_STAGE_VERIFY_DISC;
    }
    case DISC_STAGE_VERIFY_DISC:
    {
        ResidentCheckedRecord* current = reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));

        if (resident_archive_has_resource(g_resource_archive, current->map_mode + 1) == 1)
        {
            stage = DISC_STAGE_FADE_OUT;
            resident_sound_play(g_sound, 4, 0, 0, 0x7F, 0x40, 0);
        }
        else
        {
            stage = DISC_STAGE_PROMPT;
            resident_sound_play(g_sound, 3, 0, 0, 0x7F, 0x40, 0);
            show_marker(DISC_MARKER_WRONG_DISC, true);
        }

        break;
    }
    case DISC_STAGE_FADE_OUT:
        fade_timer -= g_frame_ticks;

        if (!(fade_timer <= 0.0f))
        {
            break;
        }

        stage = DISC_STAGE_FINISH;
    case DISC_STAGE_FINISH:
        if (g_field_context_ref->context->state_flags.menu_open)
        {
            break;
        }

        if (screen_shown)
        {
            rebuild_field_display(g_field_context_ref->context, 0, 0x7F000000);
        }

        g_field_context_ref->context->state_flags.exit_pending = 0;
        reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script)->refresh_field_character_state();

        if (map_index >= 0)
        {
            FieldMapChange* callback = new FieldMapChange;

            if (!callback)
            {
                break;
            }

            callback->start_map_change(map_index, reinterpret_cast<const FieldVec4B*>(&start_position), heading, scene_value, map_mode, camera_name, after_movie);
            field_set_update_callback(g_field_context_ref->context, callback);
        }

        screen_shown = 0;
        stage_timer = 15.0f;
        stage = DISC_STAGE_WAIT_SUSPEND;
    case DISC_STAGE_WAIT_SUSPEND:
        if (!g_field_context_ref->context->is_suspended)
        {
            break;
        }

        g_program_running = 1;
        g_field_context_ref->context->state_flags.movie_finished = 0;
        destroy();
        break;
    }
}

// TODO: The target inlines all six Lib base destructors, one more level than the default depth allows.
#pragma push
#pragma inline_depth(6)

/** @brief Free the buffers and the packet buffer, and clear the context's camera flag. */
FieldDiscChangeScreen::~FieldDiscChangeScreen()
{
    for (s32 i = 0; i < 6; i++)
    {
        delete[] screen_blocks[i];
        screen_blocks[i] = 0;
    }

    delete[] reinterpret_cast<u8*>(screen_file);
    screen_file = 0;
    delete packet;
    packet = 0;
    g_field_context_ref->context->state_flags.exit_pending = 0;
}
#pragma pop

/** @brief Set up the camera overlay with free marker slots, no buffers, and an origin translation. */
FieldDiscChangeScreen::FieldDiscChangeScreen()
{
    stage = DISC_STAGE_START;

    for (s32 i = 0; i < 6; i++)
    {
        screen_blocks[i] = 0;
    }

    screen_file = 0;
    decoded_count = 0;
    screen_shown = 0;
    packet = 0;
    texture = 0;
    unk9fd_2 = 0;
    map_index = -1;
    memset_guess(camera_name, 0, sizeof(camera_name));
    fade_timer = 0;
    disc_index = -1;
    unk65 = 0;
    set_draw_flags(LIB_DRAW_FLAG_0400);
    LibVector4 origin;
    origin.w = 1.0f;
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    set_translation_vector(&origin);
    set_type_id(0x402C);
    g_field_context_ref->context->state_flags.exit_pending = 1;
}

/**
 * @brief Flag the stop request.
 * @param argument Unused.
 */
void FieldMarkerStopReceiver::on_notify(void* argument)
{
    requested = 1;
}
