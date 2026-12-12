#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/1067-00/text_002D5260.h"
#include "overlays/1067-00/text_001E6C50.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/tooltip_frame.h"
#include "vu0.h"
#include "gs.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/vector_inlines.h"

/** Registry prefix containing the two 32-entry container lists. */
struct FieldRegistry1B66A0
{
    u8 unk00[0x20];
    LibContainer* unk20[32];
    LibContainer* unka0[32];
};

extern "C" FieldRegistry1B66A0* D_001B66A0;

/** Partial scalar transition interface; the two callbacks occupy its original table slots. */
class FieldScalarTransition2D6AF0
{
public:
    float unk00;
    float unk04;
    u8 unk08_0 : 1;
    u8 unk08_1 : 1;
    u8 unk08_2 : 1;
    u8 unk08_3 : 1;
    u8 unk08_rest : 4;
    u8 unk09[3];

    /** @brief Start with no transition flagged. */
    FieldScalarTransition2D6AF0()
    {
        unk08_0 = 0;
        unk08_1 = 0;
        unk08_2 = 0;
        unk04 = 0;
        unk08_3 = 0;
    }

    /**
     * @brief Store the current scalar in the receiving object.
     * @param value Scalar to store.
     */
    virtual void func_slot08(float value) = 0;

    /**
     * @brief Store the callback's byte value.
     * @param value Byte to store.
     */
    virtual void func_slot0c(u8 value) = 0;
};

/** Field row container with its secondary scalar transition state, with vtable D_15B300 in main data. Partial. */
class FieldClass15B300 : public LibClass1721F0, public FieldScalarTransition2D6AF0
{
public:
    /** @brief Initialize the row container and add it to the second registry list. */
    FieldClass15B300();

    /** @brief Destroy the row container. */
    virtual ~FieldClass15B300();

    /**
     * @brief Called when the selected index changes; does nothing here.
     * @param index Selected index.
     */
    virtual void notify_index(s32 index);

    /** @brief Called when the selection is cancelled; does nothing here. */
    virtual void notify_cancel();

    /**
     * @brief Store a float and mark it present.
     * @param value Float to store.
     */
    virtual void func_slot08(float value);

    /**
     * @brief Store the row container's transform byte.
     * @param value Byte to store.
     */
    virtual void func_slot0c(u8 value);

    /**
     * @brief Apply controller input to the selection and scrolling state.
     * @return True when the selection or scrolling state changes.
     */
    virtual bool func_00413020();

    /** @brief Remove the container from the second registry list and queue it for release. */
    virtual void destroy();

    u32 unk4c0;
};

/** Field container with a panel and its secondary scalar transition state, with vtable D_15B670 in main data. */
class FieldClass15B670 : public LibContainer, public FieldScalarTransition2D6AF0
{
public:
    /** @brief Initialize the container and its panel, and add it to the first registry list. */
    FieldClass15B670();

    /** @brief Destroy the panel and the container. */
    virtual ~FieldClass15B670();

    /**
     * @brief Store a float and mark it present.
     * @param value Float to store.
     */
    virtual void func_slot08(float value);

    /**
     * @brief Store a byte in the scalar state.
     * @param value Byte to store.
     */
    virtual void func_slot0c(u8 value);

    /** @brief Remove the container from the first registry list and queue it for release. */
    virtual void destroy();

    LibPanel unk100;
    u32 unk190;
};

/**
 * @brief Refresh the aggregate's scalar display.
 * @param object Widget aggregate.
 */
extern "C" void func_413BB0(LibClass1723F0* object);

/**
 * @brief Dispatch a resident request.
 * @param receiver Request receiver.
 * @param arg1 Request kind.
 * @param arg2 Request argument.
 * @param arg3 Request argument.
 * @param arg4 Request argument.
 * @param arg5 Request argument.
 * @param arg6 Request argument.
 * @return Request result.
 */
extern "C" s32 resident_sound_play(ResidentSound* receiver, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

/**
 * @brief Set the movement target.
 * @param object Movement state.
 * @param x Horizontal coordinate.
 * @param y Vertical coordinate.
 * @param duration Movement duration.
 */
extern "C" void func_466E40(LibMovementState* object, float x, float y, float duration);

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

/** @brief Destroy the object. */
FieldClass15B270::~FieldClass15B270()
{
}

/**
 * @brief Multiply a transform's combined and base matrices by an extra matrix.
 * @param object Transform to update.
 * @param extra Extra matrix.
 */
static inline void apply_extra_matrix(LibTransform* object, const LibMatrix44Value* extra)
{
    LibMatrix44Value* transform = &object->transform;

    vu0_multiply_matrix(transform, transform, extra);
    vu0_multiply_matrix_vf5_vf8(&object->base_transform);
}

/** @brief Update the object transformation, then apply the enabled extra matrices to the base and combined matrices. */
void FieldClass15B270::update_transform_matrix()
{
    u8 was_dirty = unk51;

    LibTransform::update_transform_matrix();

    if (was_dirty == 0 && unk51 == 1)
    {
        if (unk290_0)
        {
            apply_extra_matrix(this, &unk210);
        }

        if (unk290_1)
        {
            apply_extra_matrix(this, &unk250);
        }
    }
}

/**
 * @brief Build the second extra matrix's rotation from three angles and mark the transform dirty.
 * @param object Transform to update.
 * @param angles Angles in radians about x, y and z.
 */
extern "C" void func_002D68F0(FieldClass15B270* object, const float* angles)
{
    FieldVec4B quaternion;

    lib_quaternion_from_euler(&quaternion, angles);
    vu0_start_microprogram_720_vf5(&quaternion);
    matrix_row_vector(object->unk250, 3).x = 0.0f;
    matrix_row_vector(object->unk250, 3).y = 0.0f;
    matrix_row_vector(object->unk250, 3).z = 0.0f;
    matrix_row_vector(object->unk250, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&object->unk250);
    object->unk290_1 = 1;
    object->transform_dirty = 1;
}

/** @brief Initialize the transform and its two extra matrices. */
FieldClass15B270::FieldClass15B270()
{
    unk210.set_identity();
    unk250.set_identity();
    unk290_0 = 0;
    unk290_1 = 0;
    type_id = 0x4000;
}

/**
 * @brief Called when the selected index changes; does nothing here.
 * @param index Selected index; unused.
 */
void FieldClass15B300::notify_index(s32 index)
{
}

/** @brief Called when the selection is cancelled; does nothing here. */
void FieldClass15B300::notify_cancel()
{
}

/** @brief Destroy the row container. */
FieldClass15B300::~FieldClass15B300()
{
}

/**
 * @brief Store the row container's transform byte.
 * @param value Byte to store.
 */
void FieldClass15B300::func_slot0c(u8 value)
{
    unkab = value;
}

/**
 * @brief Store a float and mark it present.
 * @param value Float to store.
 */
void FieldClass15B300::func_slot08(float value)
{
    unkE0 = value;
    geometry_dirty = 1;
}

/**
 * @brief Advance the flagged scalar transition and dispatch its updated value.
 * @param object Scalar transition state.
 * @return One when a transition flag is set, otherwise zero.
 */
s32 func_002D6AF0(FieldScalarTransition2D6AF0* object)
{
    if (object->unk08_0)
    {
        object->unk00 -= 16.0f * g_frame_ticks;

        if (object->unk00 <= object->unk04)
        {
            object->unk00 = object->unk04;
            object->unk08_0 = 0;

            if (object->unk04 == 0.0f)
            {
                object->func_slot0c(0);
            }
        }

        object->func_slot08(object->unk00);
        return 1;
    }

    if (object->unk08_1)
    {
        object->unk00 += 16.0f * g_frame_ticks;

        if (!(object->unk00 < 128.0f))
        {
            object->unk00 = 128.0f;
            object->unk08_1 = 0;
        }

        object->func_slot08(object->unk00);
        return 1;
    }

    if (object->unk08_2)
    {
        object->unk00 -= 16.0f * g_frame_ticks;

        if (object->unk00 <= 0.0f)
        {
            object->unk00 = 0.0f;
            object->unk08_3 = 1;
        }

        object->func_slot08(object->unk00);
        return 1;
    }

    return 0;
}

/**
 * @brief Apply controller input to the selection and scrolling state.
 * @return True when the selection or scrolling state changes.
 */
bool FieldClass15B300::func_00413020()
{
    bool changed = false;
    s32 selection = unk312;
    s32 row_step = 0;
    u16 buttons = g_field_runtime->inputs[unk315].unk04;
    s32 page_step = 0;

    if (buttons & 0x10)
    {
        if (selection < unk310)
        {
            row_step--;
        }
        else
        {
            selection -= unk310;
        }
    }
    else if (buttons & 0x40)
    {
        if (selection >= unk310 * (unk311 - 1))
        {
            row_step++;
        }
        else
        {
            selection += unk310;
        }
    }
    else if (buttons & 0x80)
    {
        if (unk310 > 1)
        {
            if (selection == 0)
            {
                selection = unk310 - 1;
                row_step--;
            }
            else
            {
                selection--;
            }
        }
    }
    else if (buttons & 0x20)
    {
        if (unk310 > 1)
        {
            if (selection == unk310 * unk311 - 1)
            {
                row_step++;
                selection = unk310 * (unk311 - 1);
            }
            else
            {
                selection++;
            }
        }
    }
    else if (buttons & 0x400)
    {
        if (unk304 > 0)
        {
            page_step--;
        }
        else
        {
            selection %= unk310;
        }
    }
    else if (buttons & 0x800)
    {
        if (unk304 < unk300)
        {
            page_step++;
        }
        else
        {
            selection = selection % unk310 + unk310 * (unk311 - 1);
        }
    }

    if (unk4c0 & 1)
    {
        bool wrapped = false;

        if (row_step < 0 && unk304 <= 0)
        {
            unk304 = unk300;
            selection = selection % unk310 + unk310 * (unk311 - 1);
            wrapped = true;
        }
        else if (row_step > 0 && unk304 >= unk300)
        {
            unk304 = 0;
            wrapped = true;
            selection %= unk310;
        }

        if (wrapped)
        {
            func_00412C10(unk304);
            func_413BB0(&static_cast<LibClass1723F0&>(*this));
            changed = true;
        }
    }

    if (selection != unk312)
    {
        unk312 = selection;
        float duration;

        if (row_step != 0)
        {
            duration = unk2c8 / 60.0f;
        }
        else
        {
            duration = 0.05f;
        }

        func_466E40(&unk190,
                     unk2cc + unk2c0 * (selection % unk310),
                     unk2d0 + unk2c4 * (selection / unk310), duration);
        changed = true;
    }

    if ((row_step < 0 && unk304 > 0) || (row_step > 0 && unk304 < unk300))
    {
        unk313 = row_step;
        unk314 = 1;
        changed = true;
    }

    if (page_step != 0)
    {
        if (page_step < 0)
        {
            unk304 -= unk311;

            if (unk304 < 0)
            {
                unk304 = 0;
            }
        }
        else
        {
            unk304 += unk311;

            if (unk304 > unk300)
            {
                unk304 = unk300;
            }
        }

        func_00412C10(unk304);
        func_413BB0(&static_cast<LibClass1723F0&>(*this));
        changed = true;
    }

    if (changed)
    {
        resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
    }

    return changed;
}

/** @brief Remove the container from the second registry list and queue it for release. */
void FieldClass15B300::destroy()
{
    FieldRegistry1B66A0* registry = D_001B66A0;

    if (registry != 0)
    {
        for (s32 i = 0; i < 32; i++)
        {
            if (registry->unka0[i] == this)
            {
                registry->unka0[i] = 0;
                break;
            }
        }
    }

    LibCallbackTransform::destroy();
}

// TODO: Other units call this constructor; here it is inlined, so it is only inline in this unit.
/** @brief Set the base type ID. */
inline LibClass1721F0::LibClass1721F0()
{
    set_type_id(0x6FF6);
}

/** @brief Initialize the row container and add it to the second registry list. */
FieldClass15B300::FieldClass15B300()
{
    type_id = 0x4043;
    FieldRegistry1B66A0* registry = D_001B66A0;

    if (registry != 0)
    {
        for (s32 i = 0; i < 32; i++)
        {
            if (registry->unka0[i] == 0)
            {
                registry->unka0[i] = this;
                break;
            }
        }
    }

    unk4c0 = 0;
    unk4a8 = 0;
    unk4a9 = 0;
}

/** @brief Destroy the aggregate and the container. */
LibClass172320::~LibClass172320()
{
}

/** @brief Release the widget storage and destroy its base. */
LibListIndicator::~LibListIndicator()
{
}

/** @brief Initialize the container and the widget aggregate. */
LibClass172320::LibClass172320()
{
}

#include "overlays/lib/list_indicator_inlines.h"

/**
 * @brief Move a widget horizontally and mark it for redraw.
 * @param widget Widget to move.
 * @param x New left edge.
 */
static inline void set_widget_x(LibWidget* widget, float x)
{
    widget->unk18.unk00 = x;
    widget->needs_redraw = 1;
}

/**
 * @brief Fit the panel around a text line, centred on the screen, shrinking the text when it is too wide.
 * @param object Container whose panel frames the text.
 * @param text Text line to measure and place.
 */
extern "C" void func_002D7540(FieldClass15B670* object, LibTextWidget* text)
{
    LibTextExtent* bounds = lib_text_measure_bounds(text);

    if (64.0f + bounds->width > 576.0f)
    {
        object->unk100.set_width(576.0f);
        set_widget_x(&object->unk100, 32.0f);
        float scale = 512.0f / bounds->width;

        set_widget_x(text, 64.0f);
        text->set_scale(scale);
    }
    else
    {
        float width = bounds->width;

        width += 64.0f;
        object->unk100.set_width(width);
        float x = 0.5f * (640.0f - width);

        set_widget_x(&object->unk100, x);
        set_widget_x(text, 32.0f + x);
    }
}

/** @brief Remove the container from the first registry list and queue it for release. */
void FieldClass15B670::destroy()
{
    FieldRegistry1B66A0* registry = D_001B66A0;

    if (registry != 0)
    {
        for (s32 i = 0; i < 32; i++)
        {
            if (registry->unk20[i] == this)
            {
                registry->unk20[i] = 0;
                break;
            }
        }
    }

    LibCallbackTransform::destroy();
}

/** @brief Initialize the container and its panel, and add it to the first registry list. */
FieldClass15B670::FieldClass15B670()
{
    type_id = 0x400E;
    FieldRegistry1B66A0* registry = D_001B66A0;

    if (registry != 0)
    {
        for (s32 i = 0; i < 32; i++)
        {
            if (registry->unk20[i] == 0)
            {
                registry->unk20[i] = this;
                break;
            }
        }
    }
}

/**
 * @brief Configure the container transform and panel, then attach the panel and store the supplied value.
 * @param object Container to initialize.
 * @param value Word to store after panel setup succeeds.
 * @param mode Signed byte passed to the container transform setup.
 * @param transform Third transform setup argument.
 * @param x Container horizontal position.
 * @param y Container vertical position.
 * @param width Panel width.
 * @param height Panel height.
 * @return One on panel setup success, otherwise zero.
 */
s32 func_002D7820(FieldClass15B670* object, u32 value, s8 mode, s32 transform,
                  float x, float y, float width, float height)
{
    lib_container_init(object, mode, x, y, 9, 0.0f, transform);
    object->type_id = 0x400E;

    if (lib_panel_init_rectangle(&object->unk100, 0, 0.0f, 0.0f, width, height, 88.0f) == 0)
    {
        return 0;
    }

    object->unk100.unk3d = 1;
    lib_container_attach_widget(object, &object->unk100);
    object->unk190 = value;
    return 1;
}

/** Resource widget with vtable D_15B740 in main data, with a hook that can add to its packet. Partial. */
class FieldClass15B740 : public ItemCreationClass175110
{
public:
    /** @brief Destroy the resource widget. */
    virtual ~FieldClass15B740();

    /** @brief Draw the resource image, then let the hook add to the packet. */
    virtual void draw();

    /**
     * @brief Add to the widget's packet after the image.
     * @param cursor Packet cursor.
     * @param depth Drawing depth.
     */
    virtual void func_002D79C0(u64** cursor, u32 depth);
};

/** @brief Draw the resource image, then let the hook add to the packet. */
void FieldClass15B740::draw()
{
    if (unk3b)
    {
        return;
    }

    unk50.set_position(unk18.unk00, unk18.unk04);
    unk50.unk50 = draw_alpha;
    u64* start = reinterpret_cast<u64*>(unk40.dma_address);
    u64* cursor = start;
    packet_tag = start;
    packet = start;
    cursor += 2;
    LibContainer* owner = container;
    LibCallbackTransform& transform = *owner;

    func_004535B0(&unk50, &cursor, &transform.translation, transform.unka4 + unk34, owner->unkE0, 0);
    func_002D79C0(&cursor, container->unka4 + unk34);
    *packet_tag = DMA_TAG((reinterpret_cast<u32>(cursor) - reinterpret_cast<u32>(packet_tag) - LIB_DRAW_QWORD_SIZE) / LIB_DRAW_QWORD_SIZE, DMA_TAG_ID_END, 0);
    unk3b = 1;
}

/**
 * @brief Add nothing to the packet.
 * @param cursor Packet cursor; unused.
 * @param depth Drawing depth; unused.
 */
void FieldClass15B740::func_002D79C0(u64** cursor, u32 depth)
{
}

/**
 * @brief Unpack one table entry once the batch has been drawn.
 * @param index Entry index to read.
 * @param output Eight-byte destination for the unpacked fields.
 * @return One when data is available, otherwise zero.
 */
s32 FieldClass15B770::func_002D79D0(s32 index, FieldPackedValues2D79D0* output)
{
    if (!drawn)
    {
        return 0;
    }

    u64 first = entries[index].unk00;
    u64 second = entries[index].unk08;
    output->unk04 = (first >> 14) & 0x3F;
    output->unk05 = (first >> 20) & 0x3F;
    output->unk06 = (first >> 26) & 0xF;
    output->unk07 = (first >> 30) & 0xF;
    output->unk00 = first & 0x3FFF;
    output->unk02 = (second >> 37) & 0x3FFF;
    return 1;
}

/**
 * @brief Store two pointers in the first empty slot.
 * @param first First pointer to store.
 * @param second Second pointer to store.
 * @return Slot index, or -1 when the table is full.
 */
s32 FieldClass15B770::func_002D7A50(void* first, void* second)
{
    for (s32 index = 0; index < 32; index++)
    {
        if (entries[index].image_buffer == 0)
        {
            entries[index].image_buffer = first;
            entries[index].unk14 = second;
            return index;
        }
    }

    return -1;
}

/**
 * @brief Mark the batch drawn and finish its packet.
 * @param argument Unused.
 */
void FieldClass15B770::func_001DDB30(void* argument)
{
    drawn = 1;
    lib_finish_packet(this);
}

/** @brief Queue the prepared packets, with the completion callback on the last one. */
void FieldClass15B770::render()
{
    dma_pending = 1;

    for (s32 index = 0; index < packet_count; index++)
    {
        FieldClass1DD400* completion = index == packet_count - 1 ? static_cast<FieldClass1DD400*>(this) : 0;
        func_4DC4F0(g_packet_queue, 3, 0, packet_addresses[index], 0, completion);
    }
}

struct LibRingPacket;

extern "C" LibRingPacket* func_004DB410(LibPacketRing* ring, const LibRingPacket* packet, u64 value);

extern LibPacketRing* D_001B6644;

/**
 * @brief Upload the loaded images' textures and palettes and build one DMA chain for each.
 * @param matrix Unused.
 * @param context Unused.
 */
void FieldClass15B770::build_packet(const void* matrix, void* context)
{
    unk63 = 0;
    dma_pending = 0;
    s32 count = 0;

    for (s32 index = 0; index < 32; index++)
    {
        if (entries[index].image_buffer)
        {
            count++;
        }
    }

    if (!count)
    {
        return;
    }

    packet_cursor = reinterpret_cast<u64*>(reinterpret_cast<u32>(packet_buffer) | UNCACHED_SEGMENT);
    packet_count = 0;

    if (unk14ac_1)
    {
        g_texture_cache->stamp = 1;
    }

    if (unk14ac_2)
    {
        g_texture_cache->stamp = 2;
    }

    for (s32 index = 0; index < 32; index++)
    {
        if (entries[index].image_buffer)
        {
            FieldImageFile15B770* file = reinterpret_cast<FieldImageFile15B770*>(
                (reinterpret_cast<u32>(entries[index].image_buffer) + 0x7F) & ~0x7F);
            s32 slot = index + 2;
            LibImageHeader* header = &file->header;
            LibImageInfo* image = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(header) + header->image_offset);
            u32 texture = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(image),
                                                        *reinterpret_cast<u32*>(header->name), header->id, slot,
                                                        header->flags, 1, 0);

            if (texture < 2)
            {
                g_texture_cache->release_unstamped();
                texture = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(image),
                                                        *reinterpret_cast<u32*>(header->name), header->id, slot,
                                                        header->flags, 1, 0);
            }

            if (texture <= 1)
            {
                return;
            }

            LibImagePalette* pixels = reinterpret_cast<LibImagePalette*>(reinterpret_cast<u8*>(header) + image->pixel_offset);
            u32 upload = reinterpret_cast<u32>(func_004DB410(
                D_001B6644, reinterpret_cast<const LibRingPacket*>(pixels),
                (pixels->bitbltbuf & ~(0x3FFFULL << 32)) | (((u64)texture >> 6) << 32)));
            s32 blocks = (s32)(image->data_size + 15) / 16;
            *packet_cursor = DMA_TAG(7, DMA_TAG_ID_REF, upload + 0x10);
            packet_cursor += 2;
            *packet_cursor = DMA_TAG(blocks, DMA_TAG_ID_REF, pixels->colors);
            packet_cursor += 2;
            *packet_cursor = DMA_TAG(0, DMA_TAG_ID_END, 0);
            packet_cursor += 2;
            packet_addresses[packet_count] = reinterpret_cast<u32>(packet_cursor - 6) & 0x0FFFFFFF;
            packet_count++;
            entries[index].unk00 = g_texture_cache->entries[g_texture_cache->slot_entries[slot]].tex0;

            if (header->unk02)
            {
                s32 clut_slot = 0x3E - index;
                LibImagePalette* palette =
                    reinterpret_cast<LibImagePalette*>(reinterpret_cast<u8*>(header) + header->palette_offset);
                u32 clut = g_texture_cache->func_004A6EA0(header, clut_slot, 1);

                if (clut)
                {
                    upload = reinterpret_cast<u32>(func_004DB410(
                        D_001B6644, reinterpret_cast<const LibRingPacket*>(palette),
                        (palette->bitbltbuf & ~(0x3FFFULL << 32)) | (((u64)clut >> 6) << 32)));
                    blocks = (header->palette_size + 15) / 16;
                    *packet_cursor = DMA_TAG(7, DMA_TAG_ID_REF, upload + 0x10);
                    packet_cursor += 2;
                    *packet_cursor = DMA_TAG(blocks, DMA_TAG_ID_REF, palette->colors);
                    packet_cursor += 2;
                    *packet_cursor = DMA_TAG(0, DMA_TAG_ID_END, 0);
                    packet_cursor += 2;
                    packet_addresses[packet_count] = reinterpret_cast<u32>(packet_cursor - 6) & 0x0FFFFFFF;
                    packet_count++;
                    entries[index].unk08 =
                        g_texture_cache->cluts[g_texture_cache->clut_slot_entries[(s16)clut_slot]].tex0;
                }
            }

            if (entries[index].unk14)
            {
                static_cast<FieldBatchHook15B770*>(entries[index].unk14)->build(this);
            }
        }
    }

    if (unk14ac_1 || unk14ac_2)
    {
        g_texture_cache->stamp = 0;
    }

    unk63 = 1;
}

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002D7FE0(void* object)
{
}

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002D7FF0(void* object)
{
}

/**
 * @brief Return the default float value.
 * @param object Receiver to query.
 * @return Always zero.
 */
float func_002D8000(void* object)
{
    return 0.0f;
}

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002D8010(void* object)
{
}

/** @brief Destroy the panel and the container. */
FieldClass15B670::~FieldClass15B670()
{
}

/**
 * @brief Store a byte in the scalar state.
 * @param value Byte to store.
 */
void FieldClass15B670::func_slot0c(u8 value)
{
    unkab = value;
}

/**
 * @brief Store a float and mark it present.
 * @param value Float to store.
 */
void FieldClass15B670::func_slot08(float value)
{
    unkE0 = value;
    geometry_dirty = 1;
}

/** @brief Destroy the resource widget. */
FieldClass15B740::~FieldClass15B740()
{
}

// TODO: The target inlines all seven base destructors, more levels than the default depth allows.
#pragma push
#pragma inline_depth(7)

/** @brief Release the textures of the loaded images. */
FieldClass15B770::~FieldClass15B770()
{
    for (s32 index = 0; index < 32; index++)
    {
        if (entries[index].image_buffer != 0)
        {
            FieldImageFile15B770* file = reinterpret_cast<FieldImageFile15B770*>(
                (reinterpret_cast<u32>(entries[index].image_buffer) + 0x7F) & ~0x7F);
            const u32* key = reinterpret_cast<const u32*>(file->header.name);
            g_texture_cache->release_texture(key[0], key[1]);
        }
    }
}

#pragma pop

/**
 * @brief Report this object's default list kind.
 * @return Always 5.
 */
s32 FieldClass15B770::get_default_list_kind()
{
    return 5;
}

/** @brief Draw in bucket 9. */
void FieldClass15B770::set_default_draw_bucket()
{
    draw_bucket = 9;
}
