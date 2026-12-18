#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/1067-00/row_containers.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/clip_region.h"

/** Registry prefix containing the two 32-entry container lists. */
struct FieldRegistry1B66A0
{
    u8 unk00[0x20];
    LibContainer* unk20[32];
    LibContainer* unka0[32];
};

extern FieldRegistry1B66A0* D_001B66A0;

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

    /**
     * @brief Advance the flagged scalar transition and dispatch its updated value.
     * @return One when a transition flag is set, otherwise zero.
     */
    s32 func_002D6AF0();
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

struct LibTextWidget;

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

    /**
     * @brief Configure the container transform and panel, then attach the panel and store the supplied value.
     * @param value Word to store after panel setup succeeds.
     * @param mode Signed byte passed to the container transform setup.
     * @param transform Third transform setup argument.
     * @param x Container horizontal position.
     * @param y Container vertical position.
     * @param width Panel width.
     * @param height Panel height.
     * @return One on panel setup success, otherwise zero.
     */
    s32 func_002D7820(u32 value, s8 mode, s32 transform, float x, float y, float width, float height);

    /**
     * @brief Fit the panel around a text line, centred on the screen, shrinking the text when it is too wide.
     * @param text Text line to measure and place.
     */
    void func_002D7540(LibTextWidget* text);

    LibPanel unk100;
    u32 unk190;
};

/**
 * @brief Set the movement target.
 * @param object Movement state.
 * @param x Horizontal coordinate.
 * @param y Vertical coordinate.
 * @param duration Movement duration.
 */
void func_466E40(LibMovementState* object, float x, float y, float duration);

// TODO: The base widget's destructor is out of line in other units but inlined here, so it is only inline in this unit.
/** @brief Destroy the widget. */
inline ItemCreationClass175110::~ItemCreationClass175110()
{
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
 * @return One when a transition flag is set, otherwise zero.
 */
s32 FieldScalarTransition2D6AF0::func_002D6AF0()
{
    if (unk08_0)
    {
        unk00 -= 16.0f * g_frame_ticks;

        if (unk00 <= unk04)
        {
            unk00 = unk04;
            unk08_0 = 0;

            if (unk04 == 0.0f)
            {
                func_slot0c(0);
            }
        }

        func_slot08(unk00);
        return 1;
    }

    if (unk08_1)
    {
        unk00 += 16.0f * g_frame_ticks;

        if (!(unk00 < 128.0f))
        {
            unk00 = 128.0f;
            unk08_1 = 0;
        }

        func_slot08(unk00);
        return 1;
    }

    if (unk08_2)
    {
        unk00 -= 16.0f * g_frame_ticks;

        if (unk00 <= 0.0f)
        {
            unk00 = 0.0f;
            unk08_3 = 1;
        }

        func_slot08(unk00);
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
            (&static_cast<LibClass1723F0&>(*this))->func_00413BB0();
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
        (&static_cast<LibClass1723F0&>(*this))->func_00413BB0();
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
 * @param text Text line to measure and place.
 */
void FieldClass15B670::func_002D7540(LibTextWidget* text)
{
    LibTextExtent* bounds = lib_text_measure_bounds(text);

    if (64.0f + bounds->width > 576.0f)
    {
        unk100.set_width(576.0f);
        set_widget_x(&unk100, 32.0f);
        float scale = 512.0f / bounds->width;

        set_widget_x(text, 64.0f);
        text->set_scale(scale);
    }
    else
    {
        float width = bounds->width;

        width += 64.0f;
        unk100.set_width(width);
        float x = 0.5f * (640.0f - width);

        set_widget_x(&unk100, x);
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
 * @param value Word to store after panel setup succeeds.
 * @param mode Signed byte passed to the container transform setup.
 * @param transform Third transform setup argument.
 * @param x Container horizontal position.
 * @param y Container vertical position.
 * @param width Panel width.
 * @param height Panel height.
 * @return One on panel setup success, otherwise zero.
 */
s32 FieldClass15B670::func_002D7820(u32 value, s8 mode, s32 transform, float x, float y, float width, float height)
{
    lib_container_init(this, mode, x, y, 9, 0.0f, transform);
    type_id = 0x400E;

    if (lib_panel_init_rectangle(&unk100, 0, 0.0f, 0.0f, width, height, 88.0f) == 0)
    {
        return 0;
    }

    unk100.unk3d = 1;
    lib_container_attach_widget(this, &unk100);
    unk190 = value;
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
s32 FieldClass15B770::unpack_entry(s32 index, FieldPackedValues2D79D0* output)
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
s32 FieldClass15B770::store_in_empty_slot(void* first, void* second)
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
void FieldClass15B770::on_notify(void* argument)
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
        FieldCallback* completion = index == packet_count - 1 ? static_cast<FieldCallback*>(this) : 0;
        func_4DC4F0(g_packet_queue, 3, 0, packet_addresses[index], 0, completion);
    }
}

struct LibRingPacket;

LibRingPacket* func_004DB410(LibPacketRing* ring, const LibRingPacket* packet, u64 value);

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
