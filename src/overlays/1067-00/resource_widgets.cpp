#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/string_label.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/tooltip_frame.h"
#include "gs.h"

/**
 * @brief Store two floats and mark the attached state updated when present.
 * @param object Owner of the optional state.
 * @param first First float to store.
 * @param second Second float to store.
 */
void func_002D5260(FieldClass15B200* object, float first, float second)
{
    LibWidget* state = object->unk30;

    if (state != 0)
    {
        state->unk18.unk08 = first;
        state->unk18.unk0c = second;
        state->needs_redraw = 1;
    }
}

/** Partial LibWidget widget with vtable D_15B210 in main data. */
class FieldClass15B210 : public LibWidget
{
public:
    /** @brief Release the widget storage and destroy its base. */
    virtual ~FieldClass15B210();

    /** @brief Mark the widget for redraw. */
    virtual void func_00413D20();

    /** @brief Write the four-colour quad into the drawing packet once. */
    virtual void draw();

    LibStorageBlock0C unk40;
    u8 unk4c[4];
    u32 colors[4];
    float unk60;
};

/** Four packed quad colors copied as one aligned block. */
union FieldQuadColors
{
    unsigned __int128 packed;
    LibWidgetColors4C5590 colors;
} __attribute__((aligned(16)));

extern "C" const FieldQuadColors D_30EC40;

/**
 * @brief Set the quad's four colors from their low 24 bits and mark it for redraw.
 * @param quad Quad to color.
 * @param colors Packed colors.
 */
static inline void set_quad_colors(FieldClass15B210* quad, const LibWidgetColors4C5590* colors)
{
    quad->colors[0] = colors->values[0] & 0xFFFFFF;
    quad->colors[1] = colors->values[1] & 0xFFFFFF;
    quad->colors[2] = colors->values[2] & 0xFFFFFF;
    quad->colors[3] = colors->values[3] & 0xFFFFFF;
    quad->needs_redraw = 1;
}

/**
 * @brief Give the quad the default colors and a rectangle, and allocate its drawing storage.
 * @param quad Quad to set up.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @return One on success, or zero when the storage can't be allocated.
 */
static inline s32 init_quad(FieldClass15B210* quad, float x, float y, float width, float height)
{
    quad->unk60 = 128.0f;
    FieldQuadColors colors;
    // TODO: copying the defaults through a pointer keeps the copy addressed from a register, as the game has it.
    FieldQuadColors* defaults = &colors;
    *defaults = D_30EC40;
    set_quad_colors(quad, &defaults->colors);
    quad->unk18.unk00 = x;
    quad->unk18.unk04 = y;
    quad->unk18.unk08 = width;
    quad->unk18.unk0c = height;

    if (!lib_allocate_drawing_storage(&quad->unk40, 22))
    {
        return 0;
    }

    quad->unk34 = 2;
    quad->unk39 = 1;
    return 1;
}

/**
 * @brief Pack one grey level into all three colour channels.
 * @param level Grey level.
 * @return Packed colour.
 */
static inline u32 gray(u8 level)
{
    return ((u64)level << 16) | ((u64)level | ((u64)level << 8));
}

/**
 * @brief Store the owner's bounds and flags, then create its colored child panel.
 * @param object Resource owner; nothing is created when it has no parent.
 * @param first Byte stored at offset 0x14.
 * @param second Byte stored at offset 0x15.
 * @param colors Four packed panel colors.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Panel width.
 * @param height Panel height.
 * @return One once the panel is set up, or zero without a parent.
 */
extern "C" s32 func_002D5290(FieldClass15B200* object, u8 first, u8 second, const LibWidgetColors4C5590* colors,
                             float x, float y, float width, float height)
{
    if (object->unk00 == 0)
    {
        return 0;
    }

    object->unk04 = x;
    object->unk08 = y;
    object->unk0c = width;
    object->unk10 = height;
    object->unk14 = first;
    object->unk15 = second;
    object->unk30 = new (0) FieldClass15B210;
    init_quad(static_cast<FieldClass15B210*>(object->unk30), x, y, width, height);
    set_quad_colors(static_cast<FieldClass15B210*>(object->unk30), colors);
    lib_container_attach_widget(object->unk00, object->unk30);

    if (object->unk28)
    {
        for (s32 i = 0; i < 4; i++)
        {
            FieldClass15B210* edge = new (0) FieldClass15B210;

            switch (i)
            {
            case 0:
                object->edge_colors.values[0] = gray(object->unk15);
                object->edge_colors.values[1] = gray(object->unk15);
                object->edge_colors.values[2] = gray(object->unk15);
                object->edge_colors.values[3] = gray(object->unk15);
                init_quad(edge, x, y + height - 2.0f, width, 2.0f);
                break;
            case 1:
                object->edge_colors.values[0] = gray(object->unk14);
                object->edge_colors.values[1] = gray(object->unk14);
                object->edge_colors.values[2] = gray(object->unk14);
                object->edge_colors.values[3] = gray(object->unk14);
                init_quad(edge, x, y, width - 1.0f, 2.0f);
                break;
            case 2:
                object->edge_colors.values[0] = gray(object->unk15);
                object->edge_colors.values[1] = gray(object->unk15);
                object->edge_colors.values[2] = gray(object->unk15);
                object->edge_colors.values[3] = gray(object->unk15);
                // TODO: two steps and a no-op cast keep the right edge's x out of the loop's hoisted values and
                // in the game's operand order.
                float left = width - 2.0f;
                left = x + (float)left;
                init_quad(edge, left, y, 2.0f, height - 2.0f);
                break;
            case 3:
                object->edge_colors.values[0] = gray(object->unk14);
                object->edge_colors.values[1] = gray(object->unk14);
                object->edge_colors.values[2] = gray(object->unk14);
                object->edge_colors.values[3] = gray(object->unk14);
                init_quad(edge, x, 2.0f + y, 2.0f, height - 2.0f);
                break;
            }

            set_quad_colors(edge, &object->edge_colors);
            edge->draw_alpha = object->unk2c;
            edge->needs_redraw = 1;
            lib_container_attach_widget(object->unk00, edge);
        }
    }

    return 1;
}

/** @brief Destroy the resource owner. */
FieldClass15B200::~FieldClass15B200()
{
}

/**
 * @brief Initialize the resource owner.
 * @param parent Associated owner.
 * @param flag Initial resource flag.
 */
FieldClass15B200::FieldClass15B200(LibContainer* parent, u8 flag)
{
    unk10 = 0;
    unk0c = 0;
    unk08 = 0;
    unk04 = 0;
    // TODO: The owner is cleared before it is set; maybe the first five words were a cleared block of their own.
    unk00 = 0;
    unk00 = parent;
    unk30 = 0;
    unk14 = 0;
    unk15 = 0;
    edge_colors.values[0] = 0;
    edge_colors.values[1] = 0;
    edge_colors.values[2] = 0;
    edge_colors.values[3] = 0;
    unk28 = flag;
    unk2c = 40.0f;
}

/** @brief Write the four-colour quad into the drawing packet once. */
void FieldClass15B210::draw()
{
    if (!unk3b)
    {
        LibContainer* owner = container;
        float x = owner->translation.x + unk18.unk00;
        float y = owner->translation.y + unk18.unk04;
        float alpha = (draw_alpha * lib_widget_container_alpha(owner)) / 128.0f;
        FieldRuntime* runtime = g_field_runtime;
        s32 left = (s32)(runtime->screen_offset_x + x * runtime->screen_scale_x);
        s32 top = (s32)(runtime->screen_offset_y + y * runtime->screen_scale_y);
        s32 right = (s32)(runtime->screen_offset_x + runtime->screen_scale_x * (x + unk18.unk08));
        s32 bottom = (s32)(runtime->screen_offset_y + runtime->screen_scale_y * (y + unk18.unk0c));
        s32 depth = owner->unka4 + unk34;
        u32 shifted = (u32)alpha << 24;
        u32 tints[4];

        for (s32 i = 0; i < 4; i++)
        {
            tints[i] = colors[i] | shifted;
        }

        u64* cursor = reinterpret_cast<u64*>(unk40.dma_address);
        packet_tag = cursor;
        packet = cursor;
        cursor[2] = GIF_TAG_NREG(10) | GIF_TAG_FLG_REGLIST | 1;
        cursor[3] = 0x000000F515151510;
        cursor[4] = 0x24C;
        cursor[5] = tints[0];
        cursor[6] = lib_frame_xyz(left, top, depth);
        cursor[7] = tints[3];
        cursor[8] = lib_frame_xyz(right, top, depth);
        cursor[9] = tints[1];
        cursor[10] = lib_frame_xyz(left, bottom, depth);
        cursor[11] = tints[2];
        cursor[12] = lib_frame_xyz(right, bottom, depth);
        cursor[13] = 0;
        *packet_tag = DMA_TAG((reinterpret_cast<u32>(cursor + 14) - reinterpret_cast<u32>(packet_tag) - LIB_DRAW_QWORD_SIZE) / LIB_DRAW_QWORD_SIZE, DMA_TAG_ID_END, 0);
        unk3b = 1;
    }
}

/** @brief Mark the widget for redraw. */
void FieldClass15B210::func_00413D20()
{
    needs_redraw = 1;
}

/** Eight-byte resource descriptor copied by the resource drawing widget. */
struct FieldResourceDescriptor8
{
    u16 unk00;
    u16 unk02;
    u8 unk04;
    u8 unk05;
    u8 unk06;
    u8 unk07;
};

/**
 * @brief Set the resource record and optional descriptor, then request a refresh.
 * @param object Resource drawing widget.
 * @param record Resource record to store.
 * @param descriptor Descriptor to copy, or null to retain the existing descriptor.
 */
static inline void set_resource_record(ItemCreationClass175110* object, FieldResourceRecord* record,
                                      const FieldResourceDescriptor8* descriptor)
{
    object->unkb4 = record;

    if (descriptor != 0)
    {
        object->unkb8.unk00 = descriptor->unk00;
        object->unkb8.unk02 = descriptor->unk02;
        object->unkb8.unk04 = descriptor->unk04;
        object->unkb8.unk05 = descriptor->unk05;
        object->unkb8.unk06 = descriptor->unk06;
        object->unkb8.unk07 = descriptor->unk07;
    }

    object->unkc4 = 0;
    object->unkc9 = 1;
    object->needs_redraw = 1;
}

/**
 * @brief Replace non-null resource pointers and a nonzero resource index, then request an update.
 * @param allocation Allocation pointer, or null to keep the current pointer.
 * @param record Resource record, or null to keep the current record.
 * @param index Nonzero full word whose low byte replaces the resource index.
 */
void ItemCreationOptionResourceDisplay::func_002D5CF0(void* allocation, FieldResourceRecord* record, u32 index)
{
    if (allocation != 0)
    {
        unkcc = allocation;
    }

    if (record != 0)
    {
        unk108 = record;
    }

    if (index != 0)
    {
        unkd0 = index;
    }

    if (unkcc != 0 && record != 0)
    {
        set_resource_record(this, unk108, reinterpret_cast<const FieldResourceDescriptor8*>(&unk10c));
    }

    unk114 = 1;
}

/** @brief Load the resource image's texture and palette, then draw the animation frame from them once. */
void ItemCreationOptionResourceDisplay::draw()
{
    if (unkcc != 0 && !unk3b)
    {
        unk50.set_position(unk18.unk00, unk18.unk04);
        unk50.unk50 = draw_alpha;
        LibImageHeader* header = reinterpret_cast<LibImageHeader*>(reinterpret_cast<u8*>(unkcc) + 0x10);
        LibImageInfo* image = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(header) + header->image_offset);

        if (g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(image),
                                          *reinterpret_cast<u32*>(header->name), header->id, 0, header->flags, 1,
                                          0) == 1)
        {
            g_texture_cache->release_unstamped();

            if (g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(image),
                                              *reinterpret_cast<u32*>(header->name), header->id, 0, header->flags, 1,
                                              0) == 1)
            {
                return;
            }
        }

        if (header->unk02)
        {
            g_texture_cache->func_004A6EA0(header, 0, 1);
        }

        LibTextureCache* cache = g_texture_cache;
        u64 tex0 = cache->entries[cache->slot_entries[0]].tex0;
        u64 clut = cache->cluts[cache->clut_slot_entries[0]].tex0;
        unk110 = (tex0 >> 14) & 0x3F;
        unk111 = (tex0 >> 20) & 0x3F;
        unk112 = (tex0 >> 26) & 0xF;
        unk113 = (tex0 >> 30) & 0xF;
        unk10c = tex0 & 0x3FFF;
        unk10e = (clut >> 37) & 0x3FFF;
        u16 texture_base = unk10c;
        u16 clut_base = unk10e;

        if (unk114)
        {
            unk114 = 0;
        }

        unk50.set_resource(unk108, reinterpret_cast<const LibImageFormat*>(&unk10c));
        LibImagePalette* palette =
            reinterpret_cast<LibImagePalette*>(reinterpret_cast<u8*>(header) + header->palette_offset);
        s32 palette_blocks = (header->palette_size + 15) / 16;
        u64* start = reinterpret_cast<u64*>(unk40.dma_address);
        u64* cursor = start;
        packet = start;
        *cursor = DMA_TAG(6, DMA_TAG_ID_CNT, 0);
        cursor += 2;
        *cursor = GIF_TAG_NREG(1) | 4;
        cursor++;
        *cursor = GIF_REGISTER_AD;
        cursor++;
        *cursor = ((u64)header->palette_format << 56) |
                  (((u64)clut_base << 32) | (((palette->bitbltbuf >> 48) & 0x3F) << 48));
        cursor++;
        *cursor = GS_REGISTER_BITBLTBUF;
        cursor++;
        *cursor = 0;
        cursor++;
        *cursor = GS_REGISTER_TRXPOS;
        cursor++;
        *cursor = (palette->trxreg & 0xFFF) | (((palette->trxreg >> 32) & 0xFFF) << 32);
        cursor++;
        *cursor = GS_REGISTER_TRXREG;
        cursor++;
        *cursor = 0;
        cursor++;
        *cursor = GS_REGISTER_TRXDIR;
        cursor++;
        *cursor = (s64)palette_blocks | (GIF_TAG_FLG_IMAGE | GIF_TAG_EOP);
        cursor++;
        *cursor = 0;
        cursor++;
        *cursor = (s64)palette_blocks | DMA_TAG_ID_REF |
                  (((u64)reinterpret_cast<u32>(palette->colors) & 0x0FFFFFFF) << 32);
        cursor += 2;
        s32 size = image->data_size;
        s32 width = image->width;
        LibImagePalette* pixels =
            reinterpret_cast<LibImagePalette*>(reinterpret_cast<u8*>(header) + image->pixel_offset);
        s32 pixel_blocks = (size + 15) / 16;
        *cursor = DMA_TAG(6, DMA_TAG_ID_CNT, 0);
        cursor += 2;
        *cursor = GIF_TAG_NREG(1) | 4;
        cursor++;
        *cursor = GIF_REGISTER_AD;
        cursor++;
        s32 code = (header->flags & LIB_IMAGE_SWIZZLED) ? 0 : image->texture_code;
        u64 buffer = ((u64)texture_base << 32) | (((pixels->bitbltbuf >> 48) & 0x3F) << 48);
        *cursor = buffer | ((s64)code << 56);
        cursor++;
        *cursor = GS_REGISTER_BITBLTBUF;
        cursor++;
        *cursor = 0;
        cursor++;
        *cursor = GS_REGISTER_TRXPOS;
        cursor++;
        *cursor = (s64)width | ((u64)image->height << 32);
        cursor++;
        *cursor = GS_REGISTER_TRXREG;
        cursor++;
        *cursor = 0;
        cursor++;
        *cursor = GS_REGISTER_TRXDIR;
        cursor++;
        *cursor = (s64)pixel_blocks | (GIF_TAG_FLG_IMAGE | GIF_TAG_EOP);
        cursor++;
        *cursor = 0;
        cursor++;
        *cursor = (s64)pixel_blocks | DMA_TAG_ID_REF |
                  (((u64)reinterpret_cast<u32>(pixels->colors) & 0x0FFFFFFF) << 32);
        cursor += 2;
        *cursor = DMA_TAG(2, DMA_TAG_ID_CNT, 0);
        cursor += 2;
        *cursor = GIF_TAG_NREG(1) | GIF_TAG_EOP | 1;
        cursor++;
        *cursor = GIF_REGISTER_AD;
        cursor++;
        *cursor = 0;
        cursor++;
        *cursor = GS_REGISTER_TEXFLUSH;
        cursor++;
        packet_tag = cursor;
        *cursor = DMA_TAG(7, DMA_TAG_ID_END, 0);
        cursor += 2;
        LibContainer* owner = container;
        LibCallbackTransform& transform = *owner;
        func_004535B0(&unk50, &cursor, &transform.translation, transform.unka4 + unk34, owner->unkE0, 0);
        unk3b = 1;
    }
}

/** @brief Mark the resource widget updated and refresh its base drawing state. */
void ItemCreationOptionResourceDisplay::func_00413D20()
{
    needs_redraw = 1;
    ItemCreationClass175110::func_00413D20();
}

/** @brief Clear the resource pointers, indices and trailing update flags. */
void ItemCreationOptionResourceDisplay::func_002D6410()
{
    unkcc = 0;
    unkd0 = 0;
    unk108 = 0;
    unk10c = 0;
    unk10e = 0;
    unk110 = 0;
    unk111 = 0;
    unk112 = 0;
    unk113 = 0;
    unk114 = 0;
}

/**
 * @brief Initialize the resource drawing storage, record and position.
 * @param x Horizontal coordinate.
 * @param y Vertical coordinate.
 * @param record Resource record to display.
 * @return One on success, or zero if the drawing storage cannot be initialized.
 */
s32 ItemCreationOptionResourceDisplay::func_002D6440(float x, float y, FieldResourceRecord* record)
{
    unk18.unk00 = x;
    unk18.unk04 = y;

    if (lib_allocate_drawing_storage(&unk40, 56) == 0)
    {
        return 0;
    }

    unkc0 = 0;
    unk108 = record;
    unkb4 = record;
    unkb8.unk00 = unk10c;
    unkb8.unk02 = unk10e;
    unkb8.unk04 = unk110;
    unkb8.unk05 = unk111;
    unkb8.unk06 = unk112;
    unkb8.unk07 = unk113;
    unkc9 = 1;
    unk34 = 6;
    unk39 = 1;

    if (unkcc == 0 && record == 0)
    {
        unk3b = 0;
    }
    else
    {
        set_resource_record(this, unk108, reinterpret_cast<const FieldResourceDescriptor8*>(&unk10c));
        unk3b = 1;
    }

    return 1;
}

/** @brief Release the widget storage and destroy its base. */
FieldClass15B210::~FieldClass15B210()
{
}

// TODO: The base widget's destructor is out of line in other units but inlined here, so it is only inline in this unit.
/** @brief Destroy the widget. */
inline ItemCreationClass175110::~ItemCreationClass175110()
{
}

/** @brief Destroy the resource widget. */
ItemCreationOptionResourceDisplay::~ItemCreationOptionResourceDisplay()
{
}
