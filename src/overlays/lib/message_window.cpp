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
#include "overlays/lib/widget_aggregate_inlines.h"
#include "overlays/lib/label_widgets_inlines.h"
#include "overlays/lib/string_label_inlines.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/lib/indicators_inlines.h"
#include "overlays/lib/marker_inlines.h"
#include "sdk/main/libm_guess_0013F3E0.h"

void notify_restart(void* object);

void notify_end(void* object);

void notify_voice_code(void* object);

void notify_event_code(void* object);

void notify_event_wait_code(void* object);

void notify_page_wait(void* object);

void lib_multiline_text_set_resource(LibMultilineText* object, u32 source, s32 key, u32 mode, u32 flag);

s32 lib_multiline_text_init_resource_rectangle(LibMultilineText* object, float x, float y, float width, float height, s32 slot, s32 key, u32 mode, bool flag);

/** @brief Hook run when the text restarts; the base window does nothing. */
void LibMessageWindow::on_text_restart()
{
}

/** @brief Hook run at the end of the text; the base window does nothing. */
void LibMessageWindow::on_text_end()
{
}

/**
 * @brief Hook for the voice code (0x401E) in the text; the base window does nothing.
 * @param first First value.
 * @param second Second value.
 * @param third Third value.
 */
void LibMessageWindow::on_voice_code(s16 first, s16 second, u32 third)
{
}

/** @brief Hook run when the text has finished and mode bit 0x80000 holds the window open; does nothing here. */
void LibMessageWindow::on_text_held()
{
}

/** @brief Hook run when mode bit 0x100000 holds the window before it closes; the base window does nothing. */
void LibMessageWindow::on_close_held()
{
}

/** @brief Hook run once the window has finished closing; the base window does nothing. */
void LibMessageWindow::on_closed()
{
}

/**
 * @brief Hook for the event code (0x4014) in the text; the base window does nothing.
 * @param value Control value.
 */
void LibMessageWindow::on_event_code(u32 value)
{
}

/**
 * @brief Hook for the event code that also waits for the page (0x4015); the base window does nothing.
 * @param value Control value.
 */
void LibMessageWindow::on_event_wait_code(u32 value)
{
}

/** @brief Hook run when the text stops to wait for the page to be turned; the base window does nothing. */
void LibMessageWindow::on_page_wait()
{
}

/** @brief Destroy the window and its widgets. */
LibMessageWindow::~LibMessageWindow()
{
}

#define LIB_MESSAGE_WINDOW_STATE_WAIT 4
#define LIB_MESSAGE_WINDOW_STATE_WAIT_END 6

/**
 * @brief Advance from state 4 or 6 to the next state.
 * @return One when the state advanced, otherwise zero.
 */
s32 LibMessageWindow::func_00461B60()
{
    if (state != LIB_MESSAGE_WINDOW_STATE_WAIT && state != LIB_MESSAGE_WINDOW_STATE_WAIT_END)
    {
        return 0;
    }

    state++;
    return 1;
}
#define LIB_MESSAGE_WINDOW_STATE_LOAD 2
#define LIB_MESSAGE_WINDOW_KEPT_MODE 0x50000

/**
 * @brief In state 4 or 6, load new text into the window and go back to state 2.
 * @param source Resource source word.
 * @param key Text resource key.
 * @param mode Drawing mode; its bits 16 and 18 are kept from the current mode.
 * @param flag Resource state flag.
 * @return One when the text was loaded, otherwise zero.
 */
s32 LibMessageWindow::reload_text(u32 source, s32 key, u32 mode, u32 flag)
{
    if (state != LIB_MESSAGE_WINDOW_STATE_WAIT && state != LIB_MESSAGE_WINDOW_STATE_WAIT_END)
    {
        return 0;
    }

    this->source = source;
    this->key = key;
    this->mode = (this->mode & LIB_MESSAGE_WINDOW_KEPT_MODE) | (mode & ~LIB_MESSAGE_WINDOW_KEPT_MODE);
    lib_multiline_text_set_resource(&text, this->source, this->key, this->mode, flag);
    state = LIB_MESSAGE_WINDOW_STATE_LOAD;
    return 1;
}

/**
 * @brief Step the window's open/close sequence: open the frame, show the panel and text, wait for the text to finish,
 *        hide the text, close the frame and finish.
 */
void LibMessageWindow::update_state()
{
    switch (state)
    {
    case 0:
        if (!(mode & 0x10000))
        {
            frame.enabled = 1;
            frame.transition_state = 1;
            state++;
        }
        else
        {
            state = 2;
        }

        break;
    case 1:
        if (frame.in_transition_state(0))
        {
            state++;
        }

        break;
    case 2:
        wait_icon.enabled = 1;
        text.enabled = 1;
        state++;
        break;
    case 3:
        if (!text.text_finished())
        {
            break;
        }

        if (mode & 0x80000)
        {
            unk105f = 1;
        }

        state++;
    case 4:
        if (mode & 0x80000)
        {
            break;
        }

        state++;
    case 5:
        text.enabled = 0;

        if (mode & 0x100000)
        {
            unk1060 = 1;
        }

        state++;
    case 6:
        if (mode & 0x100000)
        {
            break;
        }

        state++;
    case 7:
        if (!(mode & 0x10000))
        {
            frame.transition_state = 5;
            state++;
        }
        else
        {
            state = 9;
        }

        break;
    case 8:
        if (frame.in_transition_state(0))
        {
            frame.enabled = 0;
            wait_icon.enabled = 0;
            state++;
        }

        break;
    case 9:
        state = -1;
        visible = 0;
        on_closed();

        if (mode & 0x80000000)
        {
            destroy();
        }

        break;
    }
}

/**
 * @brief Update and draw the container, then run the hooks for the text events flagged since the last call.
 * @param first Nonzero to chain the widget packets.
 * @param second Nonzero to update the widgets.
 * @param third Nonzero to draw the widgets.
 */
void LibMessageWindow::update_and_draw(bool first, bool second, bool third)
{
    LibContainer::update_and_draw(first, second, third);

    if (unk105c)
    {
        on_text_restart();
        unk105c = 0;
    }

    if (unk105d)
    {
        on_text_end();
        unk105d = 0;
    }

    if (voice_pending)
    {
        on_voice_code(unk1054, unk1056, unk1058);
        voice_pending = 0;
    }

    if (event_pending)
    {
        on_event_code(event_value);
        event_pending = 0;
    }

    if (event_wait_pending)
    {
        on_event_wait_code(event_value);
        event_wait_pending = 0;
    }

    if (page_wait_pending)
    {
        on_page_wait();
        page_wait_pending = 0;
    }

    if (unk105f)
    {
        on_text_held();
        unk105f = 0;
    }

    if (unk1060)
    {
        on_close_held();
        unk1060 = 0;
    }
}

/**
 * @brief Set the message window up at a position and size: its frame, cursor, two clipping widgets and its text,
 *        loaded from a keyed text.
 * @param source Resource source word.
 * @param key Text resource key.
 * @param mode Drawing mode; bit 17 hides the text, bit 18 keeps the cursor detached from it.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Window width.
 * @param height Window height.
 * @param flag Resource state flag.
 * @return One on success, or zero when a widget can't be set up.
 */
s32 LibMessageWindow::setup(u32 source, s32 key, u32 mode, float x, float y, float width, float height, bool flag)
{
    this->source = source;
    this->key = key;
    this->mode = mode;
    lib_container_init(this, 4, x, y, 0, 0.0f, 0);

    if (!frame.init_frame(width, height))
    {
        return 0;
    }

    if (!wait_icon.init(width - 28.0f, height - 8.0f))
    {
        return 0;
    }

    if (!lib_scissor_init_rectangle(&unka18, 0.0f, 16.0f, width, height - 32.0f))
    {
        return 0;
    }

    if (!lib_scissor_init_reset(&unka6c, 1))
    {
        return 0;
    }

    if (!lib_multiline_text_init_resource_rectangle(&text, 16.0f, 16.0f, width - 32.0f, height - 32.0f,
                                                     this->source, this->key, this->mode, flag))
    {
        return 0;
    }

    text.owner = this;
    frame.enabled = 0;
    wait_icon.enabled = 0;
    text.enabled = 0;

    if (this->mode & 0x20000)
    {
        text.visible = 0;
    }

    if (!(this->mode & 0x40000))
    {
        text.wait_icon = &wait_icon;
    }

    lib_container_attach_widget(this, &frame);
    lib_container_attach_widget(this, &unka18);
    lib_container_attach_widget(this, &text);
    lib_container_attach_widget(this, &unka6c);
    lib_container_attach_widget(this, &wait_icon);
    state = 0;
    waiting = 0;
    page_wait_pending = 0;
    event_wait_pending = 0;
    event_pending = 0;
    unk1060 = 0;
    unk105f = 0;
    voice_pending = 0;
    unk105d = 0;
    unk105c = 0;
    return 1;
}

/** @brief Flag a page wait for the window's on_page_wait hook and set its flag byte at 0x1064. */
void LibMessageWindowText::notify_page_wait()
{
    owner->page_wait_pending = 1;
    owner->waiting = 1;
}

/**
 * @brief Pass the waiting event code's value to the window's on_event_wait_code hook and set its flag byte at 0x1064.
 * @param value Control value.
 */
void LibMessageWindowText::notify_event_wait_code(u32 value)
{
    owner->event_wait_pending = 1;
    owner->event_value = value;
    owner->waiting = 1;
}

/**
 * @brief Pass the event code's value to the window's on_event_code hook.
 * @param value Control value.
 */
void LibMessageWindowText::notify_event_code(u32 value)
{
    owner->event_pending = 1;
    owner->event_value = value;
}

/**
 * @brief Pass the voice code's values to the window's on_voice_code hook.
 * @param first First value.
 * @param second Second value.
 * @param third Third value.
 */
void LibMessageWindowText::notify_voice_code(s16 first, s16 second, u32 third)
{
    owner->unk1054 = first;
    owner->unk1056 = second;
    owner->unk1058 = third;
    owner->voice_pending = 1;
}

/** @brief Flag the end of the text for the window's on_text_end hook. */
void LibMessageWindowText::notify_end()
{
    owner->unk105d = 1;
}

/** @brief Flag the text restart for the window's on_text_restart hook. */
void LibMessageWindowText::notify_restart()
{
    owner->unk105c = 1;
}
