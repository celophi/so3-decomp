#include "include_asm.h"
#include "overlays/1067-00/script_message_window.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/script_party_commands.h"
#include "main/resident_data.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/1067-00/list_window.h"

/**
 * @brief Wait a frame while a rising message window is open.
 * @param count Argument count (unused).
 * @return Zero while the window is open, otherwise one.
 */
s32 FieldDisplayScript::wait_for_rising_message(u32 count)
{
    if (rising_message_open)
    {
        delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * One-shot callback of a rising message window: holds the script's event mode (when it was off) and marks the rising
 * message open until the window closes, then deletes itself.
 */
class FieldRisingMessageHold : public FieldCallback
{
public:
    /** @brief Mark the rising message open and turn event mode on, remembering whether it was off. */
    FieldRisingMessageHold()
    {
        restore_event_mode = !g_field_context_ref->context->script->event_active;

        if (restore_event_mode)
        {
            g_field_context_ref->context->script->event_active = 1;
        }

        g_field_context_ref->context->script->rising_message_open = 1;
    }

    virtual void on_notify(void* arg);

    u8 restore_event_mode : 1;
};

/**
 * @brief Clear the rising-message mark and the event mode it turned on, then delete this object.
 * @param arg Unused.
 */
void FieldRisingMessageHold::on_notify(void* arg)
{
    if (restore_event_mode)
    {
        g_field_context_ref->context->script->event_active = 0;
    }

    g_field_context_ref->context->script->rising_message_open = 0;
    delete this;
}

/**
 * @brief Load the script's text resource slot unless it is already loaded.
 * @param script Script that owns the slot.
 */
static inline void load_text_slot(FieldDisplayScript* script)
{
    if ((s32)script->resource_slot > 0)
    {
        return;
    }

    if (static_cast<u32*>(script->script_data)[1])
    {
        u8* data = static_cast<u8*>(script->script_data);
        script->resource_slot = lib_load_resource_slot(g_field_runtime, data + static_cast<u32*>(script->script_data)[1]);
    }
    else if (script->use_fallback_resources && script->fallback_resources)
    {
        script->resource_slot = lib_load_resource_slot(g_field_runtime, script->fallback_resources);
    }
}

// TODO: The game colours the window's register as if it came out of an inline helper; this one is my guess.
/**
 * @brief Allocate a message window.
 * @return The window, or null.
 */
static inline FieldRisingMessageWindow* create_window()
{
    return new (0) FieldRisingMessageWindow;
}

/**
 * @brief Return the field script's text resource slot, loading it first when it isn't loaded yet.
 * @return Resource slot.
 */
static inline u32 field_script_text_source()
{
    FieldDisplayScript* script = g_field_context_ref->context->script;

    if ((s32)script->resource_slot <= 0 && script->script_data)
    {
        load_text_slot(script);
    }

    return script->resource_slot;
}

/**
 * @brief Check the flag like the base command, then open a rising message window for a text key, taking the field's
 *        message hold flag.
 * @param count Number of argument words.
 * @return Zero when the command can't run yet, otherwise one.
 */
s32 FieldDisplayScript::check_resident_flag(u32 count)
{
    if (FieldScript::check_resident_flag(count))
    {
        u32 flags = current[2];
        s32 line_count = current[1];

        if (!(flags & 2) && line_count > 0)
        {
            s32 key = 0;

            if (count > 3)
            {
                key = current[3];
            }

            FieldRisingMessageWindow* window = create_window();
            FieldRisingMessageHold* callback = new (0) FieldRisingMessageHold;

            if (!window || !callback)
            {
                return 1;
            }

            s8 sound_type = (current[0] & 0x80000000) ? 0x7F : (s8)(flags >> 24);
            window->init(callback, field_script_text_source(), key, 1, sound_type, 1);
            static_cast<LibRenderer*>(g_renderer)->append_node(static_cast<LibCallbackTransform*>(window), -1);
            delay = 1.0f;
        }

        return 1;
    }

    return 0;
}

/**
 * @brief Move the camera to mode 8 with option 2 and no speed.
 * @param object Script command receiver; unused.
 * @return Always 1.
 */
s32 FieldDisplayScript::open_tactics_menu(u32 count)
{
    open_field_menu(g_field_context_ref->context->menu_camera, FIELD_MENU_TACTICS, 2, 0.0f);
    return 1;
}

/**
 * @brief Do nothing; lists that show record rows refresh them here.
 * @param start First record index.
 */
void FieldMenuListNavigator::refresh_rows(s32 start)
{
}

/**
 * @brief Do nothing; lists that show record rows place them here.
 * @param start Base vertical coordinate.
 */
void FieldMenuListNavigator::set_scroll_position(float start)
{
}

/**
 * @brief Do nothing; list windows with their own displays show and hide them here.
 * @param value Nonzero to show them.
 * @param alternate Nonzero for a full-brightness cursor, zero for a dimmed one.
 */
void FieldMenuListWindow::set_list_visible(u32 value, u32 alternate)
{
}

/**
 * @brief Do nothing; list windows with categories show one here.
 * @param category Category to show.
 */
void FieldMenuListWindow::show_category(u8 category)
{
}
