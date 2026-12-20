#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "vu0.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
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
#include "overlays/lib/widget_aggregate_inlines.h"
#include "overlays/lib/label_widgets_inlines.h"
#include "overlays/lib/string_label_inlines.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/lib/indicators_inlines.h"
#include "overlays/lib/marker_inlines.h"
#include "sdk/main/libm_guess_0013F3E0.h"
s32 lib_allocate_drawing_storage(LibStorageBlock0C* storage, s32 word_count);

/** @brief Release the widget storage and destroy its base. */
LibImageWidget::~LibImageWidget()
{
}

/** @brief Draw the animation's current frame into the widget's packet. */
void LibImageWidget::draw()
{
    if (display_chunk < 0 && !source)
    {
        packet_ready = 0;
        return;
    }

    if (packet_ready)
    {
        return;
    }

    animation.set_position(rect.x, rect.y);
    animation.alpha = draw_alpha;
    u64* start = reinterpret_cast<u64*>(unk40.dma_address);
    u64* cursor = start;
    packet_tag = start;
    packet = start;
    cursor += 2;
    LibContainer* owner = container;
    LibCallbackTransform& transform = *owner;

    lib_write_animation_quad(&animation, &cursor, &transform.translation, transform.depth + depth_offset, owner->alpha, 0);
    *packet_tag = DMA_TAG((reinterpret_cast<u32>(cursor) - reinterpret_cast<u32>(packet_tag) - LIB_DRAW_QWORD_SIZE) / LIB_DRAW_QWORD_SIZE, DMA_TAG_ID_END, 0);
    packet_ready = 1;
}

/** @brief Restart the animation when its resource changed, otherwise step it and redraw on a frame change. */
void LibImageWidget::update_widget()
{
    if (display_chunk < 0 && !source)
    {
        return;
    }

    if (reload_pending)
    {
        if (!source)
        {
            animation.set_display_chunk(display_chunk);
        }
        else
        {
            animation.set_resource(source, &format);
        }

        animation.start(start_frame);
        reload_pending = 0;
    }
    else if (!paused && animation.step())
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
 * @param start_frame Frame the animation starts from.
 * @param paused Nonzero to hold the animation on its first frame.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @return One on success, or zero when the drawing storage can't be allocated.
 */
s32 lib_image_widget_init(LibImageWidget* object, s32 resource, void* source, const LibImageFormat* format, u32 start_frame, u8 paused,
                          float x, float y)
{
    object->rect.x = x;
    object->rect.y = y;

    if (!lib_allocate_drawing_storage(&object->unk40, 16))
    {
        return 0;
    }

    object->display_chunk = resource;
    object->source = source;

    if (format)
    {
        object->format = *format;
    }

    object->start_frame = start_frame;
    object->paused = paused;
    object->reload_pending = 1;
    object->depth_offset = 6;
    object->active = 1;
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
    return object->func_00464040(codes, object->text);
}

/** @brief Lay the text out in the scratchpad and draw it, once. */
void LibStringLabel::draw()
{
    if (text == 0)
    {
        packet_ready = 0;
        return;
    }

    if (!packet_ready)
    {
        lib_restore_texture_cache(static_cast<LibRenderer*>(g_renderer));
        LibDrawRecord* records = reinterpret_cast<LibDrawRecord*>(0x70000000);
        begin_layout(records, 0.0f);
        add_text(text);
        func_004637A0(records, record_count);
        align_records_vertically(records, record_count);
        draw_records(records, record_count);
        packet_ready = 1;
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
    active = 1;
    return 1;
}

/** @brief Lay the twenty cells out on two arcs around the centre cell and draw them, the back arc first. */
void LibPageWaitIcon::draw()
{
    if (!shown)
    {
        packet_ready = 0;
        return;
    }

    if (packet_ready)
    {
        return;
    }

    LibImageAnimation* cell = &cells[0][0];
    float tilt_cos = lib_cosine_degree9(-0.7853982f);
    float tilt_sin = lib_sine_degree9(-0.7853982f);
    float angle = -orbit_angle;
    float limit = -180.0f;
    float step = 12.5f;

    for (s32 side = 0; side < 2; side++)
    {
        for (s32 i = 0; i < 10; i++)
        {
            float radians = (3.1415927f * angle) / 180.0f;
            float x = 18.0f * lib_cosine_degree9(radians);
            float y = 8.0f * lib_sine_degree9(radians);
            cell->position_x = x * tilt_cos - y * tilt_sin;
            cell->position_y = x * tilt_sin + y * tilt_cos;
            float scale = trail_scale - 0.06f * (float)i;

            if (scale < 0.0f)
            {
                scale = 0.0f;
            }

            cell->scale_y = scale;
            cell->scale_x = scale;
            cell->in_front = (float)((s32)angle % 360) >= limit;
            cell->alpha = draw_alpha;
            angle += step;
            cell++;
        }

        tilt_sin = -tilt_sin;
        limit = -limit;
        step = -step;
        angle = 180.0f + orbit_angle;
    }

    centre.alpha = draw_alpha;
    u64* start = reinterpret_cast<u64*>(unk40.dma_address);
    u64* cursor = start;
    packet_tag = start;
    packet = start;
    cursor += 2;
    LibContainer* owner = container;
    LibVector4 origin;
    origin.x = owner->translation.x + rect.x;
    origin.y = owner->translation.y + rect.y;
    owner = container;
    u32 depth = owner->depth + depth_offset;
    float scale = owner->alpha;
    *cursor++ = GIF_TAG_NREG(1) | GIF_TAG_EOP | 1;
    *cursor++ = GIF_REGISTER_AD;
    *cursor++ = 0x48;
    *cursor++ = GS_REGISTER_ALPHA_2;
    LibImageAnimation* front_cell = &cells[0][0];

    for (s32 i = 0; i < 20; i++, front_cell++)
    {
        if (front_cell->in_front)
        {
            lib_write_animation_quad(front_cell, &cursor, &origin, depth, scale, 0);
        }
    }

    *cursor++ = GIF_TAG_NREG(1) | GIF_TAG_EOP | 1;
    *cursor++ = GIF_REGISTER_AD;
    *cursor++ = GS_ALPHA_NORMAL;
    *cursor++ = GS_REGISTER_ALPHA_2;
    lib_write_animation_quad(&centre, &cursor, &origin, depth, scale, 0);
    *cursor++ = GIF_TAG_NREG(1) | GIF_TAG_EOP | 1;
    *cursor++ = GIF_REGISTER_AD;
    *cursor++ = 0x48;
    *cursor++ = GS_REGISTER_ALPHA_2;
    LibImageAnimation* back_cell = &cells[0][0];

    for (s32 i = 0; i < 20; i++, back_cell++)
    {
        if (!back_cell->in_front)
        {
            lib_write_animation_quad(back_cell, &cursor, &origin, depth, scale, 0);
        }
    }

    *cursor++ = GIF_TAG_NREG(1) | GIF_TAG_EOP | 1;
    *cursor++ = GIF_REGISTER_AD;
    *cursor++ = GS_ALPHA_NORMAL;
    *cursor++ = GS_REGISTER_ALPHA_2;
    *packet_tag = DMA_TAG((reinterpret_cast<u32>(cursor) - reinterpret_cast<u32>(packet_tag) - LIB_DRAW_QWORD_SIZE) / LIB_DRAW_QWORD_SIZE, DMA_TAG_ID_END, 0);
    packet_ready = 1;
}

/** @brief Fade the widget in or out while it opens or closes, and turn the rings while it shows. */
void LibPageWaitIcon::update_widget()
{
    if (fade_state)
    {
        if (fading_out == 0)
        {
            if (fade_state == 1)
            {
                trail_scale = 0.0f;
                draw_alpha = 0.0f;
                shown = 1;
                fade_state++;
            }

            trail_scale += 0.12f * field_rate(g_field_runtime);
            draw_alpha += 17.066668f * field_rate(g_field_runtime);

            if (!(draw_alpha < 128.0f))
            {
                draw_alpha = 128.0f;
                fade_state = 0;
            }
        }
        else
        {
            trail_scale -= 0.12f * field_rate(g_field_runtime);
            draw_alpha -= 17.066668f * field_rate(g_field_runtime);

            if (draw_alpha <= 0.0f)
            {
                shown = 0;
                fade_state = 0;
            }
        }
    }

    if (shown)
    {
        orbit_angle += 5.0f * field_rate(g_field_runtime);

        if (!(orbit_angle <= 360.0f))
        {
            orbit_angle -= 360.0f;
        }

        centre.step();
        needs_redraw = 1;
    }
}

/**
 * @brief Place the widget and set up its animations: the main one from display chunk 0x43, then two rows of ten
 *        cells from chunk 0x44 in the two row colors.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @return 1 on success, 0 when the drawing storage can't be allocated.
 */
s32 LibPageWaitIcon::init(float x, float y)
{
    rect.x = x;
    rect.y = y;

    if (!lib_allocate_drawing_storage(&unk40, 0x138))
    {
        return 0;
    }

    centre.set_display_chunk(0x43);
    centre.start(0);
    centre.pivot_x = 12.0f;
    centre.pivot_y = 12.0f;

    LibImageAnimation* cell = cells[0];

    for (s32 row = 0; row < 2; row++)
    {
        for (s32 column = 0; column < 10; column++, cell++)
        {
            cell->set_display_chunk(0x44);
            cell->start(0);
            cell->pivot_x = 4.0f;
            cell->pivot_y = 4.0f;

            if (row == 0)
            {
                cell->red = 128.0f;
                cell->green = 28.0f;
                cell->blue = 28.0f;
            }
            else
            {
                cell->red = 40.0f;
                cell->green = 40.0f;
                cell->blue = 128.0f;
            }
        }
    }

    orbit_angle = 0;
    fade_state = 0;
    shown = 0;
    depth_offset = 7;
    active = 1;
    return 1;
}
