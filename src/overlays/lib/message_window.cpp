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

void func_0045F600(void* object);
void func_0045F610(void* object);
void func_0045F620(void* object);
void func_0045F630(void* object);
void func_0045F640(void* object);
void func_0045F650(void* object);
extern "C" void lib_multiline_text_set_resource(LibObject174D90* object, u32 source, s32 key, u32 mode, u32 flag);
extern "C" s32 lib_multiline_text_init_resource_rectangle(LibObject174D90* object, float x, float y, float width, float height, s32 slot, s32 key, u32 mode, u32 flag);

/** @brief Hook run when the text restarts; the base window does nothing. */
void LibMessageWindow::func_00461960()
{
}

/** @brief Hook run at the end of the text; the base window does nothing. */
void LibMessageWindow::func_00461970()
{
}

/**
 * @brief Hook for a text control code with three values; the base window does nothing.
 * @param first First value.
 * @param second Second value.
 * @param third Third value.
 */
void LibMessageWindow::func_00461980(s16 first, s16 second, u32 third)
{
}

/** @brief Hook for the event flagged at 0x105F; the base window does nothing. */
void LibMessageWindow::func_00461990()
{
}

/** @brief Hook for the event flagged at 0x1060; the base window does nothing. */
void LibMessageWindow::func_004619A0()
{
}

/** @brief Window hook at slot 0xC8; the base window does nothing. */
void LibMessageWindow::func_004619B0()
{
}

/**
 * @brief Hook for a text control code with one value; the base window does nothing.
 * @param value Control value.
 */
void LibMessageWindow::func_004619C0(u32 value)
{
}

/**
 * @brief Hook for a second text control code with one value; the base window does nothing.
 * @param value Control value.
 */
void LibMessageWindow::func_004619D0(u32 value)
{
}

/** @brief Hook for a text control code; the base window does nothing. */
void LibMessageWindow::func_004619E0()
{
}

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
s32 LibMessageWindow::func_00461BA0(u32 source, s32 key, u32 mode, u32 flag)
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
 * @param first Unused.
 * @param second Unused.
 * @param third Unused.
 */
void LibMessageWindow::func_00412C40(bool first, bool second, bool third)
{
    switch (state)
    {
    case 0:
        if (!(mode & 0x10000))
        {
            frame.unk3d = 1;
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
        unk180.unk3d = 1;
        text.unk3d = 1;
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
        text.unk3d = 0;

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
            frame.unk3d = 0;
            unk180.unk3d = 0;
            state++;
        }

        break;
    case 9:
        state = -1;
        unkab = 0;
        func_004619B0();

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
void LibMessageWindow::func_0044B100(bool first, bool second, bool third)
{
    LibContainer::func_0044B100(first, second, third);

    if (unk105c)
    {
        func_00461960();
        unk105c = 0;
    }

    if (unk105d)
    {
        func_00461970();
        unk105d = 0;
    }

    if (unk105e)
    {
        func_00461980(unk1054, unk1056, unk1058);
        unk105e = 0;
    }

    if (unk1061)
    {
        func_004619C0(unk1050);
        unk1061 = 0;
    }

    if (unk1062)
    {
        func_004619D0(unk1050);
        unk1062 = 0;
    }

    if (unk1063)
    {
        func_004619E0();
        unk1063 = 0;
    }

    if (unk105f)
    {
        func_00461990();
        unk105f = 0;
    }

    if (unk1060)
    {
        func_004619A0();
        unk1060 = 0;
    }
}

/**
 * @brief Set the message window up at a position and size: its frame, cursor, two clipping widgets and its text,
 *        loaded from a keyed text.
 * @param window Window to set up.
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
extern "C" s32 func_00461FA0(LibMessageWindow* window, u32 source, s32 key, u32 mode, float x, float y, float width,
                             float height, u32 flag)
{
    window->source = source;
    window->key = key;
    window->mode = mode;
    lib_container_init(window, 4, x, y, 0, 0.0f, 0);

    if (!window->frame.init_frame(width, height))
    {
        return 0;
    }

    if (!func_00468230(&window->unk180, width - 28.0f, height - 8.0f))
    {
        return 0;
    }

    if (!lib_scissor_init_rectangle(&window->unka18, 0.0f, 16.0f, width, height - 32.0f))
    {
        return 0;
    }

    if (!lib_scissor_init_reset(&window->unka6c, 1))
    {
        return 0;
    }

    if (!lib_multiline_text_init_resource_rectangle(&window->text, 16.0f, 16.0f, width - 32.0f, height - 32.0f,
                                                     window->source, window->key, window->mode, flag))
    {
        return 0;
    }

    window->text.owner = window;
    window->frame.unk3d = 0;
    window->unk180.unk3d = 0;
    window->text.unk3d = 0;

    if (window->mode & 0x20000)
    {
        window->text.visible = 0;
    }

    if (!(window->mode & 0x40000))
    {
        window->text.unk114 = &window->unk180;
    }

    lib_container_attach_widget(window, &window->frame);
    lib_container_attach_widget(window, &window->unka18);
    lib_container_attach_widget(window, &window->text);
    lib_container_attach_widget(window, &window->unka6c);
    lib_container_attach_widget(window, &window->unk180);
    window->state = 0;
    window->unk1064 = 0;
    window->unk1063 = 0;
    window->unk1062 = 0;
    window->unk1061 = 0;
    window->unk1060 = 0;
    window->unk105f = 0;
    window->unk105e = 0;
    window->unk105d = 0;
    window->unk105c = 0;
    return 1;
}

/** @brief Flag a control code for the window and set its flag byte at 0x1064. */
void LibMessageWindowText::func_0045F650()
{
    owner->unk1063 = 1;
    owner->unk1064 = 1;
}

/**
 * @brief Pass a one-value control code to the window and set its flag byte at 0x1064.
 * @param value Control value.
 */
void LibMessageWindowText::func_0045F640(u32 value)
{
    owner->unk1062 = 1;
    owner->unk1050 = value;
    owner->unk1064 = 1;
}

/**
 * @brief Pass a one-value control code to the window.
 * @param value Control value.
 */
void LibMessageWindowText::func_0045F630(u32 value)
{
    owner->unk1061 = 1;
    owner->unk1050 = value;
}

/**
 * @brief Pass a three-value control code to the window.
 * @param first First value.
 * @param second Second value.
 * @param third Third value.
 */
void LibMessageWindowText::func_0045F620(s16 first, s16 second, u32 third)
{
    owner->unk1054 = first;
    owner->unk1056 = second;
    owner->unk1058 = third;
    owner->unk105e = 1;
}

/** @brief Flag the end of the text for the window. */
void LibMessageWindowText::func_0045F610()
{
    owner->unk105d = 1;
}

/** @brief Flag the restart for the window. */
void LibMessageWindowText::func_0045F600()
{
    owner->unk105c = 1;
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
