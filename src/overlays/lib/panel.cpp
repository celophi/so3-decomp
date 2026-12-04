#include "angle.h"
#include "ee.h"
#include "gs.h"
#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "overlays/lib/segment_vu0.h"
#include "overlays/lib/box_cull_vu0.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/trig_vu0.h"
#include "overlays/lib/vector_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/light_vu0.h"
#include "overlays/lib/render_channel.h"
#include "overlays/lib/scene.h"
#include "main/resident_data.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "clamp.h"
#include "overlays/lib/vector_inlines.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/lib/item_allocation.h"

/** Partial widget view with its retained container owner. */
struct LibWidgetContainerLink
{
    u8 unk00[0x14];
    LibContainer* container;
};

typedef struct LibPanelAssociation
{
    u8 pad00[0x9C];
    LibPanel* panel;
} LibPanelAssociation;

typedef struct LibPanelAssociationState
{
    u8 pad00[0x60];
    LibPanelAssociation* association;
} LibPanelAssociationState;

/** @brief Queue a widget outside any container for release, once, and stop it being active. */
void LibWidget::destroy()
{
    if (!unk3a)
    {
        if (!container)
        {
            resident_enqueue_object(g_resident_release_queues, this);
        }

        unk39 = 0;
        unk3a = 1;
    }
}

/** @brief Unlink the widget from its container before detaching its owner. */
LibWidget::~LibWidget()
{
    if (container)
    {
        func_004C6120(container, this);
    }
}

/** @brief Initialize the widget rectangle, container reference, and state bytes. */
LibWidget::LibWidget()
{
    unk18.unk0c = 0.0f;
    unk18.unk08 = 0.0f;
    unk18.unk04 = 0.0f;
    unk18.unk00 = 0.0f;
    unk38 = 0;
    container = 0;
    draw_alpha = 128.0f;
    packet_tag = 0;
    packet = 0;
    unk34 = 0;
    unk39 = 0;
    unk3a = 0;
    unk3d = 1;
    unk3e = 1;
    visible = 1;
    unk3b = 0;
    needs_redraw = 0;
}

// TODO: The game inlines this into LibPanel's destructor copy, which the vtable emits at the end of the unit, so
// it was an inline candidate there; scoped auto_inline is the only way I've found to get that.
#pragma push
#pragma auto_inline on
extern "C" void lib_panel_detach(LibPanel* object)
{
    LibPanelAssociationState* state = (LibPanelAssociationState*)object;

    if (state->association != 0)
    {
        state->association->panel = 0;
        state->association = 0;
    }
}
#pragma pop

/** Panel transform with its callback interface at 0x90. */
class FieldClass15BA90 : public LibTransformOwner, public LibDmaCallbacks
{
public:
    /** @brief Initialize the panel transform and its callback interface. */
    FieldClass15BA90();

    /** @brief Release the association and destroy the transform. */
    virtual ~FieldClass15BA90();

    /**
     * @brief Set the transform translation.
     * @param x Horizontal component.
     * @param y Vertical component.
     * @param z Third component.
     */
    virtual void set_translation(float x, float y, float z);

    void* unk94;
    u8 unk98[4];
    LibPanel* panel;
    u8 pending;
    u8 unka1[0xF];
};

extern "C" s32 func_002F99F0(FieldClass15BA90*, LibPanel*);

extern "C" s32 lib_panel_init_transform(LibPanel* object, float z)
{
    object->unk60 = new (0) FieldClass15BA90;
    if (object->unk60 == 0)
        return 0;
    if (func_002F99F0((FieldClass15BA90*)object->unk60, object) == 0)
        return 0;
    ((FieldClass15BA90*)object->unk60)->set_translation(0.0f, 0.0f, z);

    if (object->unk8c != 0)
    {
        ((FieldClass15BA90*)object->unk60)->pending = 1;
        object->unk8c = 0;
    }

    ((LibUpdateList*)g_renderer)->append_node(object->unk60, -1);
    return 1;
}

/** Arguments func_004C4B90 builds a panel's packet from. */
struct LibPanelDrawArgs
{
    const LibVector4* position;
    const LibUiRect16* rect;
    u32 address;
    u32* colors;
    float alpha;
    float unk84;
    u8 unk8b;
    u8 unk8a;
};

/** One sprite of a panel frame: two UV corners and the screen points to draw them at. */
struct LibPanelSprite
{
    s16 u0;
    s16 v0;
    s16 u1;
    s16 v1;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
};

extern "C" LibPanelSprite D_00507110[8];

struct LibScreenPoint32
{
    LibScreenPoint32()
    {
        y = 0;
        x = 0;
    }

    s32 x;
    s32 y;
};

/**
 * @brief Write a panel's drawing packet.
 * @param panel Panel.
 * @param packet Where the packet's contents start.
 * @param args What to draw.
 * @return The end of the packet.
 */
extern "C" u8* func_004C4B90(LibPanel* panel, u8* packet, const LibPanelDrawArgs* args)
{
    LibScreenPoint32 points[6];
    u64* cursor = reinterpret_cast<u64*>(packet);
    u32 colors[4];
    LibPanelSprite* sprite;
    s32 i;
    float width;

    const LibVector4* position = args->position;
    float x = position->x + args->rect->unk00;
    float y = position->y + args->rect->unk04;
    float scale_x = g_field_runtime->screen_scale_x;
    float offset_x = g_field_runtime->screen_offset_x;
    width = args->rect->unk08;
    float height = args->rect->unk0c;
    points[0].x = offset_x + x * scale_x;
    points[1].x = offset_x + (4.0f + x) * scale_x;
    points[2].x = offset_x + (24.0f + x) * scale_x;
    x += width;
    points[5].x = offset_x + x * scale_x;
    points[4].x = offset_x + (x - 4.0f) * scale_x;
    points[3].x = offset_x + (x - 24.0f) * scale_x;
    float scale_y = g_field_runtime->screen_scale_y;
    float offset_y = g_field_runtime->screen_offset_y;
    points[0].y = offset_y + y * scale_y;
    points[1].y = offset_y + (4.0f + y) * scale_y;
    points[2].y = offset_y + (24.0f + y) * scale_y;
    y += height;
    points[5].y = offset_y + y * scale_y;
    points[4].y = offset_y + (y - 4.0f) * scale_y;
    points[3].y = offset_y + (y - 24.0f) * scale_y;
    u64 zbuf = args->unk8b ? 1ULL << 32 : 0;
    zbuf |= *reinterpret_cast<const u32*>(&g_display->buffers[0].environment.context1.depth_buffer) & 0xFFFFFFFFULL;
    cursor[0] = GIF_TAG_NREG(1) | 1;
    cursor[1] = GIF_REGISTER_AD;
    cursor[2] = zbuf;
    cursor[3] = GS_REGISTER_ZBUF_2;

    s32 address = (s32)args->address;

    if (!args->unk8a)
    {
        u32 alpha = (u32)((args->alpha * args->unk84) / 128.0f) << 24;
        const u32* source = args->colors;
        u32* out = colors;

        for (s32 i = 0; i < 4; i++)
        {
            u32 color = source[i];
            out[i] = color | alpha;
        }
    }
    else
    {
        float scale = args->unk84 / 128.0f;
        u32 alpha = args->alpha;
        const u32* source = args->colors;
        u32* out = colors;

        for (s32 i = 0; i < 4; i++)
        {
            u32 color = source[i];
            out[i] = (u64)(u32)(alpha << 24) | ((s64)(s32)(((color >> 16) & 0xFF) * scale) << 16 |
                              ((s64)(s32)((color & 0xFF) * scale) | (s64)(s32)(((color >> 8) & 0xFF) * scale) << 8));
        }
    }

    u64 z = (u64)address << 32;
    cursor[4] = 0xA400000000000001ULL;
    cursor[5] = 0x15151510 | 0xF5ULL << 32;
    cursor[6] = 0x24C;
    cursor[7] = colors[0];
    cursor[8] = z | (points[1].x | (u64)points[1].y << 16);
    cursor[9] = colors[1];
    cursor[10] = z | (points[4].x | (u64)points[1].y << 16);
    cursor[11] = colors[2];
    cursor[12] = z | (points[1].x | (u64)points[4].y << 16);
    cursor[13] = colors[3];
    cursor[14] = z | (points[4].x | (u64)points[4].y << 16);
    cursor[15] = 0;
    cursor[16] = GIF_TAG_NREG(1) | 2;
    cursor[17] = GIF_REGISTER_AD;
    cursor[18] = *reinterpret_cast<const u32*>(&g_display->buffers[0].environment.context1.depth_buffer) & 0xFFFFFFFFULL;
    cursor[19] = GS_REGISTER_ZBUF_2;
    cursor[20] = 1;
    cursor[21] = GS_REGISTER_TEX1_2;
    cursor[22] = GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST | 1;
    cursor[23] = 0x1077;
    cursor[24] = 0x8007FF0001300000ULL;
    cursor[25] = 0x22C10400 | 0x7FF06ULL << 32;
    cursor[26] = 0x356;
    cursor[27] = (s64)(s32)args->alpha << 24 | 0x808080;
    cursor[28] = GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST | 8;
    cursor[29] = 0x5353;
    cursor += 30;
    sprite = D_00507110;
    i = 0;

    do
    {
        cursor[0] = sprite->u0 | (s64)sprite->v0 << 16;
        cursor[1] = z | (points[sprite->x0].x | (s64)points[sprite->y0].y << 16);
        cursor[2] = sprite->u1 | (s64)sprite->v1 << 16;
        cursor[3] = z | (points[sprite->x1].x | (s64)points[sprite->y1].y << 16);
        cursor += 4;
        sprite++;
        i++;
    } while (i < 8);

    cursor[0] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 1;
    cursor[1] = GIF_REGISTER_AD;
    cursor[2] = 0x61;
    cursor[3] = GS_REGISTER_TEX1_2;
    return reinterpret_cast<u8*>(cursor + 4);
}

typedef struct LibPanelColorState
{
    u8 pad00[0x3C];
    u8 redraw;
    u8 pad3d[0x27];
    u32 colors[4];
} LibPanelColorState;

/**
 * @brief Set the four panel colors and mark the panel for redraw.
 * @param object Panel widget.
 * @param colors Packed colors whose low 24 bits are stored.
 */
extern "C" void lib_panel_set_colors(LibPanel* object, const LibWidgetColors4C5590* colors)
{
    LibPanelColorState* state = (LibPanelColorState*)object;
    state->colors[0] = colors->values[0] & 0xFFFFFF;
    state->colors[1] = colors->values[1] & 0xFFFFFF;
    state->colors[2] = colors->values[2] & 0xFFFFFF;
    state->colors[3] = colors->values[3] & 0xFFFFFF;
    state->redraw = 1;
}

/** @brief Build the panel's packet once until it is marked for redrawing; a hidden panel just clears the flag. */
void LibPanel::draw()
{
    if (!unk8c)
    {
        unk3b = 0;
    }
    else if (!unk3b)
    {
        LibPanelDrawArgs args;
        u64* buffer = reinterpret_cast<u64*>(unk40.dma_address);

        packet = packet_tag = buffer;
        args.position = &container->translation;
        args.rect = transition_state == 0 ? &unk18 : &unk50;
        args.address = container->unka4 + unk34;
        args.colors = colors;
        args.alpha = draw_alpha * container_alpha(container) / 128.0f;
        args.unk84 = unk84;
        args.unk8b = unk8b;
        args.unk8a = unk8a;
        u8* end = func_004C4B90(this, reinterpret_cast<u8*>(buffer) + 0x10, &args);
        *packet_tag = DMA_TAG((u32)(end - reinterpret_cast<u8*>(packet_tag) - 0x10) >> 4, DMA_TAG_ID_END, 0);
        unk3b = 1;
    }
}

/** @brief Run the open/close transition: grow or shrink the frame about its centre and fade it in or out. */
void LibPanel::func_00413D20()
{
    s32 state = transition_state;

    if (!state)
    {
        return;
    }

    switch (state)
    {
    case 1:
        centre_x = unk18.unk08 / 2.0f + unk18.unk00;
        centre_y = unk18.unk0c / 2.0f + unk18.unk04;
        unk50.unk08 = 48.0f;
        unk50.unk0c = 48.0f;
        step_width = (unk18.unk08 - 48.0f) / 4.7999997f;
        step_height = (unk18.unk0c - 48.0f) / 4.7999997f;
        draw_alpha = 0.0f;
        unk89 = 1;
        unk8c = 1;
        transition_state++;
        break;
    case 2:
        unk50.unk08 += step_width * field_rate(g_field_runtime);

        if (!(unk50.unk08 < unk18.unk08))
        {
            unk50.unk08 = unk18.unk08;
            transition_state++;
        }

        break;
    case 3:
        unk50.unk0c += step_height * field_rate(g_field_runtime);

        if (!(unk50.unk0c < unk18.unk0c))
        {
            unk50.unk0c = unk18.unk0c;
            transition_state++;
        }

        break;
    case 4:
        if (draw_alpha == 128.0f)
        {
            unk89 = 0;
            transition_state = 0;

            if (unk60)
            {
                static_cast<FieldClass15BA90*>(unk60)->pending = 1;
            }
        }

        break;
    case 5:
        if (unk60)
        {
            static_cast<FieldClass15BA90*>(unk60)->pending = 0;
        }

        centre_x = unk18.unk08 / 2.0f + unk18.unk00;
        centre_y = unk18.unk0c / 2.0f + unk18.unk04;
        unk50.unk08 = unk18.unk08;
        unk50.unk0c = unk18.unk0c;
        step_width = (unk50.unk08 - 48.0f) / 4.7999997f;
        step_height = (unk50.unk0c - 48.0f) / 4.7999997f;
        unk89 = 2;
        transition_state++;
        break;
    case 6:
        unk50.unk0c -= step_height * field_rate(g_field_runtime);

        if (unk50.unk0c <= 48.0f)
        {
            unk50.unk0c = 48.0f;
            transition_state++;
        }

        break;
    case 7:
        unk50.unk08 -= step_width * field_rate(g_field_runtime);

        if (unk50.unk08 <= 48.0f)
        {
            unk50.unk08 = 48.0f;
            transition_state++;
        }

        break;
    case 8:
        if (draw_alpha == 0.0f)
        {
            unk8c = 0;
            unk89 = 0;
            transition_state = 0;
        }

        break;
    }

    float alpha = draw_alpha;
    float rate = g_field_runtime->rate;

    if (unk89 == 1)
    {
        alpha += 13.333334f * rate;

        if (!(alpha <= 128.0f))
        {
            alpha = 128.0f;
        }
    }
    else if (unk89 == 2)
    {
        alpha -= 13.333334f * rate;

        if (alpha < 0.0f)
        {
            alpha = 0.0f;
        }
    }

    draw_alpha = alpha;
    unk50.unk00 = centre_x - unk50.unk08 / 2.0f;
    unk50.unk04 = centre_y - unk50.unk0c / 2.0f;
    needs_redraw = 1;
}

/** Partial resident panel defaults containing the four packed colors. */
struct LibPanelDefaults
{
    u8 pad00[0x10];
    u32 colors[4];
};
struct LibPanelContext
{
    u8 pad00[0x554];
    LibPanelDefaults* defaults;
};
struct LibPanelInitState
{
    u8 pad00[0x64];
    u32 colors[4];
    u8 pad74[0x10];
    float extra;
    u8 unk88;
    u8 unk89;
    u8 mode;
    u8 unk8b;
    u8 pending;
};

/**
 * @brief Allocate panel drawing storage and initialize its rectangle and colors.
 * @param object Panel widget.
 * @param mode Drawing mode, stored as a byte.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @param extra Additional drawing coordinate.
 * @return One on successful setup, or zero if storage cannot be allocated.
 */
extern "C" s32 lib_panel_init_rectangle(LibPanel* object, s32 mode, float x, float y, float width, float height, float extra)
{
    object->unk18.unk00 = x;
    object->unk18.unk04 = y;
    object->unk18.unk08 = width;
    object->unk18.unk0c = height;

    if (!lib_allocate_drawing_storage(&object->unk40, 0x44))
    {
        return 0;
    }

    LibPanelDefaults* defaults = ((LibPanelContext*)g_field_runtime)->defaults;
    LibPanelInitState* state = (LibPanelInitState*)object;
    state->colors[0] = defaults->colors[0] & 0xFFFFFF;
    state->colors[1] = defaults->colors[1] & 0xFFFFFF;
    state->colors[2] = defaults->colors[2] & 0xFFFFFF;
    state->colors[3] = defaults->colors[3] & 0xFFFFFF;
    object->needs_redraw = 1;
    object->unk34 = 0;
    state->extra = extra;
    state->mode = mode;
    state->unk88 = 0;
    state->unk8b = 0;
    state->pending = 1;
    object->unk60 = 0;
    object->unk39 = 1;
    return 1;
}

/** Archive resources holding the shared font's chunk list and its texture block. */
enum
{
    LIB_SHARED_FONT_CHUNKS_KEY = 8,
    LIB_SHARED_FONT_TEXTURES_KEY = 9
};

#define LIB_SHARED_FONT_REQUEST_TAG 0x80000000
#define LIB_SHARED_FONT_REQUEST_PRIORITY 0x34BC0
#define LIB_SHARED_FONT_REQUEST_READ 1
#define LIB_SHARED_FONT_ALIGNMENT 0x80
#define LIB_FONT_CHUNK_END 'END'

/** VRAM block addresses of the font palettes and of the glyph pages. */
enum
{
    LIB_SHARED_FONT_PALETTE_BLOCK = 0x3FF4,
    LIB_SHARED_FONT_IMAGE_BLOCK = 0x800,
    LIB_FONT_CHUNK0_PALETTE_BLOCK = 0x3FFC,
    LIB_FONT_CHUNK0_IMAGE_BLOCK = 0,
    LIB_FONT_CHUNK1_PALETTE_BLOCK = 0x3FF8,
    LIB_FONT_CHUNK1_IMAGE_BLOCK = 0x400
};

/**
 * @brief Upload a font resource's glyph pages to VRAM.
 * @param source Decoded font resource.
 * @param start First VRAM page.
 * @param count Number of glyph pages to upload.
 * @return First byte after the uploaded pages.
 */
extern "C" u8* func_00451C00(void* source, s32 start, s32 count);

/** Stored image transfer packet: tags and transfer registers, with the pixels after them. */
struct LibImagePacket
{
    u8 unk00[0x10];
    GsGifTag tag;
    GsRegisterValue bitbltbuf;
    GsRegisterValue trxpos;
    GsRegisterValue trxreg;
    GsRegisterValue trxdir;
    GsGifTag image_tag;
    u8 unk70[0x10];
    u8 pixels[1];
};

/** Glyph page image of a font texture block. */
struct LibFontImage
{
    s16 width;
    s16 height;
    u8 unk04[4];
    s32 packet_offset;
};

/** Header of a decoded font texture block, 0x10 bytes into the block. */
struct LibFontTextureHeader
{
    u8 unk00[0xC];
    s32 image_offset;
    u8 unk10[4];
    s32 palette_offset;
    s16 palette_format;
};

/** Decoded glyph table chunk. */
struct LibFontGlyphHeader
{
    u8 unk00[0x1C];
    u32 table_size;
    s32 glyph_count;
};

/** One entry of the shared font's chunk list, followed by its compressed resource. */
struct LibFontChunk
{
    u32 tag;
    u8 unk04[8];
    s32 next_offset;
    ResidentResourceHeader resource;
};

/** The shared font stored in the resident entry table. */
struct LibSharedFont
{
    void* glyphs;
    void* metrics;
    u8 unk08[0x78];
    u8 glyph_data[0x200];
    u8 metric_data[0x2A00];
};

/**
 * @brief Upload a font texture block's palette and glyph page to VRAM and wait for the packets.
 * @param block Decoded texture block.
 * @param palette_block VRAM block address for the palette, or zero to skip it.
 * @param image_block VRAM block address for the glyph page.
 */
static inline void upload_font_texture(void* block, u16 palette_block, u16 image_block)
{
    LibFontTextureHeader* header = (LibFontTextureHeader*)((u8*)block + 0x10);

    if (palette_block)
    {
        LibImagePacket* palette = (LibImagePacket*)((u8*)header + header->palette_offset);
        LibImageUpload upload;
        sceGsSetDefLoadImage(&upload.packet, palette_block,
                             (palette->bitbltbuf.data >> GS_BITBLTBUF_DBW_SHIFT) & GS_BITBLTBUF_DBW_MASK,
                             header->palette_format, 0, 0, palette->trxreg.data & GS_TRXREG_SIZE_MASK,
                             (palette->trxreg.data >> GS_TRXREG_RRH_SHIFT) & GS_TRXREG_SIZE_MASK);
        upload.pixels = palette->pixels;
        FlushCache(0);
        func_004DC4F0(g_packet_queue, LIB_PACKET_LOAD_IMAGE, 0, &upload, 0, 0);
    }

    LibFontImage* image = (LibFontImage*)((u8*)header + header->image_offset);
    LibImagePacket* packet = (LibImagePacket*)((u8*)header + image->packet_offset);
    LibImageUpload upload;
    sceGsSetDefLoadImage(&upload.packet, image_block,
                         (packet->bitbltbuf.data >> GS_BITBLTBUF_DBW_SHIFT) & GS_BITBLTBUF_DBW_MASK, GS_PSMT4HH,
                         0, 0, image->width, image->height);
    upload.pixels = packet->pixels;
    FlushCache(0);
    func_004DC4F0(g_packet_queue, LIB_PACKET_LOAD_IMAGE, 0, &upload, 0, 0);
    func_004DBEE0(g_packet_queue, 0);
}

/**
 * @brief Load the shared font, upload its textures and store it in the resident entry table.
 * @param data_chunks Loaded chunk list, or null to read archive resources 8 and 9.
 * @param source Loaded texture block; read from the archive when data_chunks is null.
 * @return One when the font is loaded, or zero when an allocation or decode fails.
 */
extern "C" s32 lib_load_shared_font(LibFontChunk* data_chunks, ResidentResourceHeader* source)
{
    LibSharedFont* font = (LibSharedFont*)memalign(LIB_SHARED_FONT_ALIGNMENT, sizeof(LibSharedFont));

    if (!font)
    {
        return 0;
    }

    resident_store_entry(resident_get_entry_table(resident_get_system()), font, LIB_ENTRY_SHARED_FONT);
    u8* archive_data = 0;
    LibFontChunk* chunks;

    if (!data_chunks)
    {
        ResidentArchive* archive = resident_get_archive(resident_get_system());
        u32 chunk_size = resident_get_resource_size(archive, LIB_SHARED_FONT_CHUNKS_KEY);
        archive_data = (u8*)memalign(LIB_SHARED_FONT_ALIGNMENT,
                                     chunk_size + resident_get_resource_size(archive, LIB_SHARED_FONT_TEXTURES_KEY));

        if (!archive_data)
        {
            return 0;
        }

        FlushCache(0);
        chunks = (LibFontChunk*)archive_data;
        source = (ResidentResourceHeader*)(archive_data + chunk_size);
        resident_queue_resource_request(g_resource_queue, LIB_SHARED_FONT_CHUNKS_KEY, chunks, LIB_SHARED_FONT_REQUEST_TAG,
                                        LIB_SHARED_FONT_REQUEST_PRIORITY, 0, 0, 0, LIB_SHARED_FONT_REQUEST_READ);
        resident_queue_resource_request(g_resource_queue, LIB_SHARED_FONT_TEXTURES_KEY, source, LIB_SHARED_FONT_REQUEST_TAG,
                                        LIB_SHARED_FONT_REQUEST_PRIORITY, 0, 0, 0, LIB_SHARED_FONT_REQUEST_READ);

        while (resident_find_resource_request(g_resource_queue, LIB_SHARED_FONT_CHUNKS_KEY, (u32)chunks, LIB_SHARED_FONT_REQUEST_TAG,
                                              0xFFFFFFFF, 0))
        {
        }

        while (resident_find_resource_request(g_resource_queue, LIB_SHARED_FONT_TEXTURES_KEY, (u32)source,
                                              LIB_SHARED_FONT_REQUEST_TAG, 0xFFFFFFFF, 0))
        {
        }
    }
    else
    {
        chunks = data_chunks;
    }

    ResidentDecodeObject* decoder = resident_system_get_decoder(resident_get_system());
    void* block = memalign(LIB_SHARED_FONT_ALIGNMENT, source->decoded_size);

    if (!block)
    {
        return 0;
    }

    FlushCache(0);

    if (!resident_decode_resource_block(decoder, source, block, 0))
    {
        return 0;
    }

    upload_font_texture(block, LIB_SHARED_FONT_PALETTE_BLOCK, LIB_SHARED_FONT_IMAGE_BLOCK);
    free_guess(block);
    FlushCache(0);

    for (s32 index = 0;; index++)
    {
        source = &chunks->resource;
        void* chunk_block = memalign(LIB_SHARED_FONT_ALIGNMENT, source->decoded_size);

        if (!chunk_block)
        {
            return 0;
        }

        FlushCache(0);

        if (!resident_decode_resource_block(decoder, source, chunk_block, 0))
        {
            return 0;
        }

        u8* data;

        switch (index)
        {
        case 0:
        case 1:
            u16 palette_block;
            u16 image_block;

            if (index == 0)
            {
                image_block = LIB_FONT_CHUNK0_IMAGE_BLOCK;
                palette_block = LIB_FONT_CHUNK0_PALETTE_BLOCK;
            }
            else
            {
                image_block = LIB_FONT_CHUNK1_IMAGE_BLOCK;
                palette_block = LIB_FONT_CHUNK1_PALETTE_BLOCK;
            }

            upload_font_texture(chunk_block, palette_block, image_block);
            break;
        case 2:
            func_00451C00(chunk_block, 0, ((LibFontGlyphHeader*)chunk_block)->glyph_count);
            data = font->glyph_data;
            memcpy_guess(data, chunk_block, ((LibFontGlyphHeader*)chunk_block)->table_size);
            font->glyphs = data;
            break;
        case 3:
            data = font->metric_data;
            memcpy_guess(data, chunk_block, source->decoded_size);
            font->metrics = data;
            break;
        }

        free_guess(chunk_block);
        FlushCache(0);
        chunks = chunks->next_offset == 0 ? 0 : (LibFontChunk*)((u8*)chunks + chunks->next_offset);

        if (chunks->tag == LIB_FONT_CHUNK_END)
        {
            break;
        }
    }

    if (archive_data)
    {
        free_guess(archive_data);
        FlushCache(0);
    }

    return 1;
}

/**
 * @brief Unlink a widget from the container and clear its owner.
 * @param object Container receiver.
 * @param child Widget to detach.
 */
extern "C" void func_004C6120(LibContainer* object, LibWidget* child)
{
    object->LibListReceiver::unlink(child);
    child->container = 0;
}

/**
 * @brief Link a widget into the container after a position and record its owner.
 * @param object Container receiver.
 * @param position Node the widget follows.
 * @param child Widget to insert.
 */
extern "C" void func_004C6150(LibContainer* object, void* position, LibWidget* child)
{
    object->LibListReceiver::insert_after(position, child);
    child->container = object;
}

/**
 * @brief Link the widget into the container and record its owner.
 * @param object Container receiver.
 * @param child Widget to attach.
 */
extern "C" void lib_container_attach_widget(LibContainer* object, LibWidget* child)
{
    object->LibListReceiver::append(child);
    reinterpret_cast<LibWidgetContainerLink*>(child)->container = object;
}

extern "C" void func_004C61D0(void* object)
{
    lib_finish_packet(reinterpret_cast<LibTransformOwner*>((u8*)object + 0x20));
}

struct N54Owner84_004BD360 { u8 pad00[0x84]; u8 active; };

void func_004C61F0(N54Owner84_004BD360* object)
{
    object->active = 1;
    void* adjusted = object;

    if (object != 0)
    {
        adjusted = (u8*)adjusted + 0xB0;
    }

    func_00461830((u8*)object + 0xD0, adjusted);
}

/**
 * @brief Release the widgets marked for removal, then update and draw the rest and chain their packets behind a
 *        context-2 setup packet.
 * @param first Nonzero to chain the widget packets.
 * @param second Nonzero to update the widgets.
 * @param third Nonzero to draw the widgets.
 */
void LibContainer::func_0044B100(bool first, bool second, bool third)
{
    if (first && second)
    {
        func_00412C40(first, second, third);

        if (unkaf)
        {
            return;
        }
    }

    LibListSentinel* previous = &sentinel;

    for (;;)
    {
        LibWidget* child = reinterpret_cast<LibWidget*>(previous->next);

        if (reinterpret_cast<LibWidget*>(this) == child)
        {
            break;
        }

        if (child->unk3a)
        {
            LibListReceiver::unlink(child);
            child->container = 0;
            resident_enqueue_object(g_resident_release_queues, child);
        }
        else
        {
            previous = child;
        }
    }

    if (first && unkab)
    {
        u32 head = 0;
        u64* tail;
        LibWidget* child = reinterpret_cast<LibWidget*>(this);

        for (;;)
        {
            child = reinterpret_cast<LibWidget*>(child->next);

            if (reinterpret_cast<LibWidget*>(this) == child)
            {
                break;
            }

            if (!child->unk39 || !child->unk3d)
            {
                continue;
            }

            if (second && unkac && child->unk3e)
            {
                child->func_00413D20();
            }

            if (!third || !unkad || !child->unk39 || !child->unk3d || !child->visible)
            {
                continue;
            }

            if (geometry_dirty)
            {
                child->needs_redraw = 1;
            }

            if (child->needs_redraw)
            {
                child->unk3b = 0;
                child->needs_redraw = 0;
            }

            child->draw();

            if (!child->unk3b)
            {
                continue;
            }

            u32 address = (u32)child->packet & 0x0FFFFFFF;

            if (head == 0)
            {
                head = address;
            }
            else
            {
                *tail = DMA_TAG(*(u16*)tail, DMA_TAG_ID_NEXT, address);
            }

            tail = reinterpret_cast<u64*>(((u32)child->packet_tag & 0x0FFFFFFF) | 0x20000000);
        }

        if (third && unkad && head)
        {
            *tail = DMA_TAG(*(u16*)tail, DMA_TAG_ID_END, 0);
            u64* packet = reinterpret_cast<u64*>(unkD0.dma_address);
            packet[0] = DMA_TAG(5, DMA_TAG_ID_NEXT, head);
            packet[2] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 4;
            packet[3] = 0xE;
            packet[4] = 0x1000F | ((u64)unkaa << 17);
            packet[5] = GS_REGISTER_TEST_2;
            // TODO: The target loads only the low word of ZBUF_1 (lwu); find the field it really reads.
            packet[6] = *reinterpret_cast<u32*>(&g_display->buffers[0].environment.context1.depth_buffer);
            packet[7] = GS_REGISTER_ZBUF_2;
            packet[8] = 0x61;
            packet[9] = GS_REGISTER_TEX1_2;
            packet[10] = GS_ALPHA_NORMAL;
            packet[11] = GS_REGISTER_ALPHA_2;
            unk63 = 1;
        }

        geometry_dirty = 0;
    }
}

/**
 * @brief Allocate container drawing storage and initialize its transform.
 * @param object Container receiver.
 * @param code Transform code.
 * @param first First byte value.
 * @param second Word value.
 * @param x First coordinate.
 * @param y Second coordinate.
 * @param z Third coordinate.
 * @return One on success, or zero if storage cannot be allocated.
 */
extern "C" s32 lib_container_init(LibContainer* object, s32 code, float x, float y, s32 first, float z, s32 second)
{
    if (!lib_allocate_drawing_storage(&object->unkD0, 12))
    {
        return 0;
    }

    object->LibCallbackTransform::translation.x = x;
    object->LibCallbackTransform::translation.y = y;
    object->LibCallbackTransform::translation.z = 0.0f;
    object->LibCallbackTransform::translation.w = 1.0f;
    object->set_codes_and_z(code, first, z, second, 0);
    object->unkE0 = 128.0f;
    return 1;
}

/** @brief Destroy the list receiver and its sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}

// TODO: The container's destructor inlines LibCallbackTransform's, which text_0044ABE0 keeps out of line, so the base
// destructor is only inline in this unit.
inline LibCallbackTransform::~LibCallbackTransform()
{
}

/** @brief Delete every attached widget, then release the drawing storage. */
LibContainer::~LibContainer()
{
    for (;;)
    {
        LibWidget* child = reinterpret_cast<LibWidget*>(sentinel.next);

        if (reinterpret_cast<LibWidget*>(this) == child)
        {
            break;
        }

        LibListReceiver::unlink(child);
        child->container = 0;
        delete child;
    }
}

/** @brief Delete the attached list object, then destroy the drawing widget. */
inline LibTextWidget::~LibTextWidget()
{
    if (unkfc != 0)
    {
        delete unkfc;
        unkfc = 0;
    }
}

// TODO: The light's destructor inlines its base's, which text_0046AE20 keeps out of line, so the base destructor is
// only inline in this unit.
/** @brief Destroy the look-at transform. */
inline LibLookAtTransform::~LibLookAtTransform()
{
}
