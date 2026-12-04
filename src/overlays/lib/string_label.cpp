#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "vu0.h"
#include "overlays/lib/shape_vu0.h"
#include "main/resident_data.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/vector_inlines.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/character_names.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/model_packet.h"
#include "overlays/lib/grid_bounds_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/lib/message_window.h"
#include "overlays/lib/item_allocation.h"
#include "sdk/main/libm_guess_0013F3E0.h"
extern "C" s32 lib_allocate_drawing_storage(LibStorageBlock0C* storage, s32 word_count);

/** @brief Destroy the panel. */
inline LibClass1722E0::~LibClass1722E0()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass1746A0::~ItemCreationClass1746A0()
{
}

/** @brief Destroy the widget. */
inline LibClass175170::~LibClass175170()
{
}

/** @brief Release the widget storage and destroy its bases. */
inline ItemCreationClass175030::~ItemCreationClass175030()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass172600::~ItemCreationClass172600()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass172870::~ItemCreationClass172870()
{
}

// TODO: The cursor's destructor inlines LibCallbackTransform's (which text_0044ABE0 keeps out of line) but not
// LibClass172000's, so the base destructor is only inline in this unit and the inline depth is one here.
inline LibCallbackTransform::~LibCallbackTransform()
{
}

/** @brief Release the widget storage and destroy its base. */
ItemCreationClass175110::~ItemCreationClass175110()
{
}

/** @brief Draw the animation's current frame into the widget's packet. */
void ItemCreationClass175110::draw()
{
    if (unkc0 < 0 && !unkb4)
    {
        unk3b = 0;
        return;
    }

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
    *packet_tag = DMA_TAG((reinterpret_cast<u32>(cursor) - reinterpret_cast<u32>(packet_tag) - LIB_DRAW_QWORD_SIZE) / LIB_DRAW_QWORD_SIZE, DMA_TAG_ID_END, 0);
    unk3b = 1;
}

/** @brief Restart the animation when its resource changed, otherwise step it and redraw on a frame change. */
void ItemCreationClass175110::func_00413D20()
{
    if (unkc0 < 0 && !unkb4)
    {
        return;
    }

    if (unkc9)
    {
        if (!unkb4)
        {
            unk50.set_display_chunk(unkc0);
        }
        else
        {
            unk50.set_resource(unkb4, &unkb8);
        }

        unk50.start(unkc4);
        unkc9 = 0;
    }
    else if (!unkc8 && unk50.step())
    {
        needs_redraw = 1;
    }
}

/**
 * @brief Set the animated image widget up: its position, drawing storage, resource and image format.
 * @param object Widget to set up.
 * @param resource Resource identifier, or negative for none.
 * @param source Image source, or null.
 * @param format Image format to copy, or null to keep the widget's.
 * @param first Value stored at unkc4.
 * @param second Value stored at unkc8.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @return One on success, or zero when the drawing storage can't be allocated.
 */
extern "C" s32 func_00467800(ItemCreationClass175110* object, s32 resource, void* source, const LibImageFormat* format, u32 first, u8 second, float x, float y)
{
    object->unk18.unk00 = x;
    object->unk18.unk04 = y;

    if (!lib_allocate_drawing_storage(&object->unk40, 16))
    {
        return 0;
    }

    object->unkc0 = resource;
    object->unkb4 = source;

    if (format)
    {
        object->unkb8 = *format;
    }

    object->unkc4 = first;
    object->unkc8 = second;
    object->unkc9 = 1;
    object->unk34 = 6;
    object->unk39 = 1;
    return 1;
}

/** @brief Destroy the label. */
LibStringLabel::~LibStringLabel()
{
}

/**
 * @brief Lay the label's string out off screen and measure it.
 * @param object Label to measure.
 * @return Extent of the laid-out string.
 */
LibTextExtent* func_00467950(LibStringLabel* object)
{
    LibDrawRecord records[0x40];
    object->begin_layout(records, 0.0f);
    object->add_text(object->text);
    object->func_004637A0(records, object->record_count);
    object->align_records_vertically(records, object->record_count);
    return &object->extent;
}

/**
 * @brief Count the character codes in the label's string.
 * @param object Label to read.
 * @return Number of codes.
 */
s32 func_004679B0(LibStringLabel* object)
{
    u16 codes[0x80];
    return func_00464040(object, codes, object->text);
}

/** @brief Lay the text out in the scratchpad and draw it, once. */
void LibStringLabel::draw()
{
    if (text == 0)
    {
        unk3b = 0;
        return;
    }

    if (!unk3b)
    {
        lib_restore_texture_cache(static_cast<LibRenderer*>(g_renderer));
        LibDrawRecord* records = reinterpret_cast<LibDrawRecord*>(0x70000000);
        begin_layout(records, 0.0f);
        add_text(text);
        func_004637A0(records, record_count);
        align_records_vertically(records, record_count);
        draw_records(records, record_count);
        unk3b = 1;
    }
}

/**
 * @brief Configure the drawing rectangle and string.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Drawing width.
 * @param height Drawing height.
 * @param value String to draw.
 * @param flag Drawing flag.
 * @return One on success, or zero when the drawing storage couldn't be set up.
 */
s32 LibStringLabel::init_text_rectangle(float x, float y, float width, float height, const char* value, u8 flag)
{
    unkf8 = flag;
    set_rectangle(x, y, width, height);
    resource_slot = g_field_runtime->resource_slots;

    if (!allocate_storage(32, 0, 0, 0))
    {
        return 0;
    }

    text = value;
    unk39 = 1;
    return 1;
}

/** @brief Lay the twenty cells out on two arcs around the centre cell and draw them, the back arc first. */
void LibClass175170::draw()
{
    if (!unk894)
    {
        unk3b = 0;
        return;
    }

    if (unk3b)
    {
        return;
    }

    LibImageAnimation* cell = &cells[0][0];
    float tilt_cos = lib_cosine_degree9(-0.7853982f);
    float tilt_sin = lib_sine_degree9(-0.7853982f);
    float angle = -unk884;
    float limit = -180.0f;
    float step = 12.5f;

    for (s32 side = 0; side < 2; side++)
    {
        for (s32 i = 0; i < 10; i++)
        {
            float radians = (3.1415927f * angle) / 180.0f;
            float x = 18.0f * lib_cosine_degree9(radians);
            float y = 8.0f * lib_sine_degree9(radians);
            cell->unk18 = x * tilt_cos - y * tilt_sin;
            cell->unk1c = x * tilt_sin + y * tilt_cos;
            float scale = unk888 - 0.06f * (float)i;

            if (scale < 0.0f)
            {
                scale = 0.0f;
            }

            cell->unk34 = scale;
            cell->unk30 = scale;
            cell->unk60 = (float)((s32)angle % 360) >= limit;
            cell->unk50 = draw_alpha;
            angle += step;
            cell++;
        }

        tilt_sin = -tilt_sin;
        limit = -limit;
        step = -step;
        angle = 180.0f + unk884;
    }

    unk50.unk50 = draw_alpha;
    u64* start = reinterpret_cast<u64*>(unk40.dma_address);
    u64* cursor = start;
    packet_tag = start;
    packet = start;
    cursor += 2;
    LibContainer* owner = container;
    LibVector4 origin;
    origin.x = owner->translation.x + unk18.unk00;
    origin.y = owner->translation.y + unk18.unk04;
    owner = container;
    u32 depth = owner->unka4 + unk34;
    float scale = owner->unkE0;
    *cursor++ = GIF_TAG_NREG(1) | GIF_TAG_EOP | 1;
    *cursor++ = GIF_REGISTER_AD;
    *cursor++ = 0x48;
    *cursor++ = GS_REGISTER_ALPHA_2;
    LibImageAnimation* front_cell = &cells[0][0];

    for (s32 i = 0; i < 20; i++, front_cell++)
    {
        if (front_cell->unk60)
        {
            func_004535B0(front_cell, &cursor, &origin, depth, scale, 0);
        }
    }

    *cursor++ = GIF_TAG_NREG(1) | GIF_TAG_EOP | 1;
    *cursor++ = GIF_REGISTER_AD;
    *cursor++ = GS_ALPHA_NORMAL;
    *cursor++ = GS_REGISTER_ALPHA_2;
    func_004535B0(&unk50, &cursor, &origin, depth, scale, 0);
    *cursor++ = GIF_TAG_NREG(1) | GIF_TAG_EOP | 1;
    *cursor++ = GIF_REGISTER_AD;
    *cursor++ = 0x48;
    *cursor++ = GS_REGISTER_ALPHA_2;
    LibImageAnimation* back_cell = &cells[0][0];

    for (s32 i = 0; i < 20; i++, back_cell++)
    {
        if (!back_cell->unk60)
        {
            func_004535B0(back_cell, &cursor, &origin, depth, scale, 0);
        }
    }

    *cursor++ = GIF_TAG_NREG(1) | GIF_TAG_EOP | 1;
    *cursor++ = GIF_REGISTER_AD;
    *cursor++ = GS_ALPHA_NORMAL;
    *cursor++ = GS_REGISTER_ALPHA_2;
    *packet_tag = DMA_TAG((reinterpret_cast<u32>(cursor) - reinterpret_cast<u32>(packet_tag) - LIB_DRAW_QWORD_SIZE) / LIB_DRAW_QWORD_SIZE, DMA_TAG_ID_END, 0);
    unk3b = 1;
}

/** @brief Fade the widget in or out while it opens or closes, and turn the rings while it shows. */
void LibClass175170::func_00413D20()
{
    if (unk890)
    {
        if (unk88c == 0)
        {
            if (unk890 == 1)
            {
                unk888 = 0.0f;
                draw_alpha = 0.0f;
                unk894 = 1;
                unk890++;
            }

            unk888 += 0.12f * field_rate(g_field_runtime);
            draw_alpha += 17.066668f * field_rate(g_field_runtime);

            if (!(draw_alpha < 128.0f))
            {
                draw_alpha = 128.0f;
                unk890 = 0;
            }
        }
        else
        {
            unk888 -= 0.12f * field_rate(g_field_runtime);
            draw_alpha -= 17.066668f * field_rate(g_field_runtime);

            if (draw_alpha <= 0.0f)
            {
                unk894 = 0;
                unk890 = 0;
            }
        }
    }

    if (unk894)
    {
        unk884 += 5.0f * field_rate(g_field_runtime);

        if (!(unk884 <= 360.0f))
        {
            unk884 -= 360.0f;
        }

        unk50.step();
        needs_redraw = 1;
    }
}

/**
 * @brief Place the widget and set up its animations: the main one from display chunk 0x43, then two rows of ten
 *        cells from chunk 0x44 in the two row colors.
 * @param object Widget to set up.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @return 1 on success, 0 when the drawing storage can't be allocated.
 */
extern "C" s32 func_00468230(LibClass175170* object, float x, float y)
{
    object->unk18.unk00 = x;
    object->unk18.unk04 = y;

    if (!lib_allocate_drawing_storage(&object->unk40, 0x138))
    {
        return 0;
    }

    object->unk50.set_display_chunk(0x43);
    object->unk50.start(0);
    object->unk50.unk20 = 12.0f;
    object->unk50.unk24 = 12.0f;

    LibImageAnimation* cell = object->cells[0];

    for (s32 row = 0; row < 2; row++)
    {
        for (s32 column = 0; column < 10; column++, cell++)
        {
            cell->set_display_chunk(0x44);
            cell->start(0);
            cell->unk20 = 4.0f;
            cell->unk24 = 4.0f;

            if (row == 0)
            {
                cell->unk44 = 128.0f;
                cell->unk48 = 28.0f;
                cell->unk4c = 28.0f;
            }
            else
            {
                cell->unk44 = 40.0f;
                cell->unk48 = 40.0f;
                cell->unk4c = 128.0f;
            }
        }
    }

    object->unk884 = 0;
    object->unk890 = 0;
    object->unk894 = 0;
    object->unk34 = 7;
    object->unk39 = 1;
    return 1;
}
