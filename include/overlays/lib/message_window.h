#ifndef SO3_OVERLAYS_LIB_MESSAGE_WINDOW_H
#define SO3_OVERLAYS_LIB_MESSAGE_WINDOW_H

#include "types.h"
#include "overlays/lib/multiline_text.h"
#include "overlays/lib/widget_aggregate.h"

class LibMessageWindow;

#define LIB_MESSAGE_WINDOW_STATE_WAIT 4
#define LIB_MESSAGE_WINDOW_STATE_WAIT_END 6

/** LibMessageWindow::setup mode bits. */
enum LibMessageWindowMode
{
    LIB_MESSAGE_WINDOW_NO_WAIT_ICON = 0x40000,
    LIB_MESSAGE_WINDOW_HOLD = 0x80000
};

/** Multiline text of a message window, passing its control codes on to the window. MAIN vtable at 0x174EB0. */
class LibMessageWindowText : public LibMultilineText
{
public:
    inline LibMessageWindowText();

    virtual ~LibMessageWindowText()
    {
    }

    /** @brief Flag the text restart for the window's on_text_restart hook. */
    virtual void notify_restart();

    /** @brief Flag the end of the text for the window's on_text_end hook. */
    virtual void notify_end();

    /**
     * @brief Pass the voice code's values to the window's on_voice_code hook.
     * @param first First value.
     * @param second Second value.
     * @param third Third value.
     */
    virtual void notify_voice_code(s16 first, s16 second, u32 third);

    /**
     * @brief Pass the event code's value to the window's on_event_code hook.
     * @param value Control value.
     */
    virtual void notify_event_code(u32 value);

    /**
     * @brief Pass the waiting event code's value to the window's on_event_wait_code hook and set its flag byte at 0x1064.
     * @param value Control value.
     */
    virtual void notify_event_wait_code(u32 value);

    /** @brief Flag a page wait for the window's on_page_wait hook and set its flag byte at 0x1064. */
    virtual void notify_page_wait();

    LibMessageWindow* owner;
};

/** Partial message window: a container holding a panel, two clipping widgets and its multiline text. MAIN vtable at 0x174DD0. */
class LibMessageWindow : public LibContainer
{
public:
    /** @brief Construct the window's widgets and give it type 0x6FF2. */
    LibMessageWindow();

    /**
     * @brief Update and draw the container, then run the hooks for the text events flagged since the last call.
     * @param first Nonzero to chain the widget packets.
     * @param second Nonzero to update the widgets.
     * @param third Nonzero to draw the widgets.
     */
    virtual void update_and_draw(bool first, bool second, bool third);

    virtual ~LibMessageWindow();

    virtual void update_state();

    /** @brief Hook run when the text restarts; the base window does nothing. */
    virtual void on_text_restart();

    /** @brief Hook run at the end of the text; the base window does nothing. */
    virtual void on_text_end();

    /**
     * @brief Hook for the voice code (0x401E) in the text; the base window does nothing.
     * @param first First value.
     * @param second Second value.
     * @param third Third value.
     */
    virtual void on_voice_code(s16 first, s16 second, u32 third);

    /** @brief Hook run when the text has finished and mode bit 0x80000 holds the window open; does nothing here. */
    virtual void on_text_held();

    /** @brief Hook run when mode bit 0x100000 holds the window before it closes; the base window does nothing. */
    virtual void on_close_held();

    /** @brief Hook run once the window has finished closing; the base window does nothing. */
    virtual void on_closed();

    /**
     * @brief Hook for the event code (0x4014) in the text; the base window does nothing.
     * @param value Control value.
     */
    virtual void on_event_code(u32 value);

    /**
     * @brief Hook for the event code that also waits for the page (0x4015); the base window does nothing.
     * @param value Control value.
     */
    virtual void on_event_wait_code(u32 value);

    /** @brief Hook run when the text stops to wait for the page to be turned; the base window does nothing. */
    virtual void on_page_wait();

    /**
     * @brief Let a window that holds after its text go on and close.
     * @return One when the state advanced, otherwise zero.
     */
    s32 release_hold();

    /**
     * @brief In state 4 or 6, load new text into the window and go back to state 2.
     * @param source Resource source word.
     * @param key Text resource key.
     * @param mode Drawing mode; its bits 16 and 18 are kept from the current mode.
     * @param flag Resource state flag.
     * @return One when the text was loaded, otherwise zero.
     */
#ifdef SO3_FIELD_1070
    s32 reload_text(u32 source, s32 key, u32 mode);
#else
    s32 reload_text(u32 source, s32 key, u32 mode, u32 flag);
#endif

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
    s32 setup(u32 source, s32 key, u32 mode, float x, float y, float width, float height, bool flag);

#ifdef SO3_FIELD_1070
    /**
     * @brief Set the message window up at a position and size: its frame, cursor, two clipping widgets and its text,
     *        loaded from a keyed text.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param width Window width.
     * @param height Window height.
     * @param slot Resource slot index.
     * @param key Text resource key.
     * @param mode Drawing mode; bit 17 hides the text, bit 18 keeps the cursor detached from it.
     * @param flag Resource state flag.
     * @return One on success, or zero when a widget can't be set up.
     */
    s32 setup(float x, float y, float width, float height, s32 slot, s32 key, u32 mode, bool flag);
#endif

    /**
     * @brief Test whether the window holds once its text has finished, waiting for new text.
     * @return True when it holds.
     */
    bool holds_for_text() const
    {
        if (mode & LIB_MESSAGE_WINDOW_HOLD)
        {
            return true;
        }

        return false;
    }

    LibAggregateFrame frame;
    LibPageWaitIcon wait_icon;
    LibScissorWidget unka18;
    LibScissorWidget unka6c;
    LibMessageWindowText text;
    u32 source;
    s32 key;
    u32 mode;
    s32 state;
    u32 event_value;
    s16 unk1054;
    s16 unk1056;
    u32 unk1058;
    u8 unk105c;
    u8 unk105d;
    u8 voice_pending;
    u8 unk105f;
    u8 unk1060;
    u8 event_pending;
    u8 event_wait_pending;
    u8 page_wait_pending;
    u8 waiting;
};

#endif
