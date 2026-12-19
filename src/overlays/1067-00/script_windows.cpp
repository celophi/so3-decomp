#include "include_asm.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/camera_context.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/script_windows.h"

/** Script message window flags (FieldScriptMessageWindow::flags); the low byte comes from the show-message command. */
enum
{
    MESSAGE_WINDOW_NO_MOUTH = 0x100,
    MESSAGE_WINDOW_VOICED = 0x400
};

inline LibClass174F70::~LibClass174F70()
{
}

/** @brief Destroy the list window. */
FieldScriptChoiceWindow::~FieldScriptChoiceWindow()
{
}

#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/lib/widget_aggregate_inlines.h"
#include "overlays/lib/message_window_inlines.h"

ItemCreationClass172600::~ItemCreationClass172600()
{
}

ItemCreationClass172870::~ItemCreationClass172870()
{
}

void FieldScriptChoiceWindow::mark_closed()
{
    closed = true;
}

/**
 * @brief Redraw the display when the script shows no window other than the given one.
 * @param script Script whose windows are checked.
 * @param window Window that may still be shown.
 */
static inline void field_redraw_if_only_window(FieldScript* script, void* window)
{
    for (s32 i = 0; i < 16; i++)
    {
        if (script->windows[i] != window && script->windows[i] != 0)
        {
            return;
        }
    }

    if (script->choice_window != 0 && script->choice_window != window)
    {
        return;
    }

    func_004DBB70(g_display);
}

void FieldScriptChoiceWindow::func_00412C40()
{
    if (!script->has_no_pending_field_work())
    {
        return;
    }

    LibClass174F70::func_00412C40();

    if (!redrawn && unk13f8 == 8)
    {
        redrawn = true;
        field_redraw_if_only_window(script, this);
    }
}

/**
 * @brief Report that no field work is pending; the base script never has any.
 * @return Always true.
 */
bool FieldScript::has_no_pending_field_work()
{
    return true;
}

void FieldScriptChoiceWindow::build_packet(const void* matrix, void* context)
{
    if (needs_placement)
    {
        float x;
        float y;

        needs_placement = false;
        script->resolve_field_object_display_position(unk16c.unk18.unk08, unk16c.unk18.unk0c, &x, &y, key);
        set_position(x, y);
    }

    unkab = 1;
    LibCallbackTransform::build_packet(matrix, context);
}

void FieldScriptChoiceWindow::render()
{
    LibContainer::render();
}

void FieldScriptChoiceWindow::func_004662A0(s32 result)
{
    if (closed)
    {
        return;
    }

    closed = true;
    // TODO: The game keeps result on the stack for the whole function, which only reading it through another type
    // reproduces; I don't know what the original did here.
    script->result = reinterpret_cast<u32&>(result);

    if (result == 0)
    {
        if (cancel_choice.offset != 0)
        {
            script->select_packet(cancel_choice.offset, cancel_choice.packet << 8);
        }
    }
    else
    {
        result--;

        if (result >= 0 && choices[result].offset != 0)
        {
            script->select_packet(choices[result].offset, choices[result].packet << 8);
        }
    }

    if (this == script->choice_window)
    {
        script->choice_window = 0;
        destroy();
    }

    field_redraw_if_only_window(script, this);
}

#pragma push
#pragma inline_depth(1)
FieldScriptChoiceWindow::FieldScriptChoiceWindow()
{
    type_id = 0x4101;
    choice_count = 0;
    redrawn = false;
}
#pragma pop

#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/scalar_indicator_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"

inline LibClass1722E0::LibClass1722E0()
{
    unk38 = 2;
}

/**
 * @brief Move the speaker's mouth: follow the voice line's progress while one plays, otherwise flap at random while
 *        text is printing.
 */
void FieldScriptMessageWindow::move_mouth()
{
    if (FieldScriptWindow::key < 0 || (flags & MESSAGE_WINDOW_NO_MOUTH))
    {
        return;
    }

    s8 progress = script->get_voice_state(voice_slot);
    float amount = mouth_amount;
    LibSystemSettings* settings = field_system_settings();

    if (((progress <= 0 || progress == 6) && !(flags & MESSAGE_WINDOW_VOICED)) || field_voice_mode(settings) == 2)
    {
        if (FieldScriptWindow::text_printing > 0)
        {
            mouth_timer -= g_frame_ticks;

            if (mouth_timer <= 0.0f)
            {
                mouth_shape = resident_random_range(1, 5);
                mouth_timer = resident_random_range(3, 10);
            }
        }
        else
        {
            mouth_shape = 0;
        }
    }
    else
    {
        if (voice_slot < 0)
        {
            return;
        }

        if (progress < 0)
        {
            return;
        }

        switch (progress)
        {
        case 1 ... 3:
            mouth_shape = progress;
            break;
        case 4:
            mouth_shape = 2;
            break;
        case 5:
            mouth_shape = 4;
            break;
        case 6:
            mouth_shape = 0;
            break;
        case 7:
            amount = 0.5f * mouth_amount;
            break;
        default:
            mouth_shape = 0;
            break;
        }
    }

    script->send_object_face_event(mouth_shape, FieldScriptWindow::key, amount);
}

extern u16 g_field_request_serial;

/**
 * @brief Start the voice line a text code asks for.
 * @param music Music number whose bank holds the voice; negative waits that many frames instead.
 * @param voice Voice number, or -1 for the one after the last; negative waits instead.
 * @param text_length Length of the text the voice speaks.
 */
void FieldScriptMessageWindow::func_00461980(s16 music, s16 voice, u32 text_length)
{
    if (voice_slot >= 0)
    {
        if ((flags & 0x4000) && script->is_voice_playing(voice_slot))
        {
            pending_music = music;
            pending_voice = voice;
            pending_text_length = text_length;
            events.code_pending = true;
            return;
        }

        script->stop_voices(voice_slot, 0);
        voice_slot = -1;
    }

    if (voice == -1)
    {
        g_field_request_serial++;
    }
    else
    {
        g_field_request_serial = voice;
    }

    wait_timer = 0.0f;

    if (music < 0 || voice < 0)
    {
        if (music < 0)
        {
            wait_timer = -music;
        }
        else
        {
            wait_timer = -voice;
        }

        voice_slot = -2;
    }
    else
    {
        voice_slot = script->queue_voice_line(music, g_field_request_serial, text_length, slot, FieldScriptWindow::key,
                                              (flags & 0x200) != 0);
    }
}

// TODO: The page-turn update inlines this although nothing marks it inline, which only auto-inlining reproduces;
// I don't know what the original did here.
#pragma push
#pragma auto_inline on
/** @brief Cut the text short once it has started, the first time the window is asked to. */
void FieldScriptMessageWindow::cut_text_short()
{
    if (!cut_requested)
    {
        cut_requested = true;

        if (unkab && state >= 3)
        {
            text.unk3d = 0;
            state = 7;
            mode &= ~0x80000;
            mode |= 0x80000000;
        }
    }
}
#pragma pop

/** @brief Render the container. */
void FieldScriptMessageWindow::render()
{
    LibContainer::render();
}

/**
 * @brief Run the window's states; while it waits at a page end, turn the page on a button press, or after the voice
 *        line and its delay, then pass on a deferred script request.
 */
void FieldScriptMessageWindow::func_00412C40()
{
    LibMessageWindow::func_00412C40();
    LibSystemSettings* settings = field_system_settings();

    if (events.page_wait && script->has_no_pending_field_work() && !(flags & 0x8000))
    {
        resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
        s32 pressed = resident_pad_get_pressed(g_input_system, 0);

        switch (field_voice_mode(settings))
        {
        case 0:
        case 2:
            if (flags & 0x20)
            {
                if (flags & MESSAGE_WINDOW_VOICED)
                {
                    wait_timer -= g_frame_ticks;

                    if (!(wait_timer <= 0.0f))
                    {
                        break;
                    }

                    wait_timer = 0.0f;
                }
            }
            else if (!(pressed & settings->confirm_buttons) && !(pressed & settings->cancel_buttons))
            {
                break;
            }

            text.unk579 = 0;
            unk1064 = 0;
            events.page_wait = false;
            break;
        case 1:
        case 3:
            if (flags & MESSAGE_WINDOW_VOICED)
            {
                if (voice_slot >= 0 && script->is_voice_playing(voice_slot))
                {
                    break;
                }

                wait_timer -= g_frame_ticks;

                if (!(wait_timer <= 0.0f))
                {
                    break;
                }

                wait_timer = 0.0f;
            }
            else if (!(pressed & settings->confirm_buttons) && !(pressed & settings->cancel_buttons))
            {
                break;
            }

            text.unk579 = 0;
            unk1064 = 0;
            events.page_wait = false;
            break;
        }
    }

    if ((field_voice_mode(settings) == 1 || field_voice_mode(settings) == 3) && (flags & MESSAGE_WINDOW_VOICED) && events.custom_delay)
    {
        text.unk524 = text.unk52c = text_delay;
    }

    FieldScriptWindow::text_printing = text.func_0045F660();
    move_mouth();

    if (cut_requested && unkab && state < 7 && state >= 3)
    {
        cut_requested = false;
        cut_text_short();
    }

    if (events.code_pending)
    {
        func_00461980(pending_music, pending_voice, pending_text_length);
        events.code_pending = false;
    }
}

/**
 * @brief Place the window next to its script's object once, then build the container packet; once the text has
 *        finished, redraw the display when the script shows nothing else.
 * @param matrix Packet matrix.
 * @param context Packet context.
 */
void FieldScriptMessageWindow::build_packet(const void* matrix, void* context)
{
    if (field_voice_mode(field_system_settings()) != 1 || !(flags & MESSAGE_WINDOW_VOICED))
    {
        if (needs_placement)
        {
            float x;
            float y;

            needs_placement = false;
            script->resolve_field_object_display_position(frame.unk18.unk08, frame.unk18.unk0c, &x, &y,
                                                          FieldScriptWindow::key);
            set_position(x, y);
        }

        if (needs_placement)
        {
            unkab = 0;
        }
        else
        {
            unkab = 1;
        }
    }
    else
    {
        unkab = 1;
    }

    LibCallbackTransform::build_packet(matrix, context);

    if (!events.finished && state == 8)
    {
        events.finished = true;
        field_redraw_if_only_window(script, this);
    }
}

/** @brief Mark the window as closed, then destroy it. */
void FieldScriptMessageWindow::func_004619B0()
{
    closed = true;
    destroy();
}

/** @brief Set the third text-code flag. */
void FieldScriptMessageWindow::func_004619E0()
{
    events.page_wait = true;
}

/** Resident entry 4 as the message windows read it. */
struct FieldMessageResident
{
    u8 unk00[0xC7AC];
    float text_delay;
};

inline LibMessageWindow::~LibMessageWindow()
{
}

#include "overlays/lib/string_label_inlines.h"

inline ItemCreationClass1746A0::~ItemCreationClass1746A0()
{
}

// TODO: The game calls the member destructors here instead of inlining them, which only an inline depth of one
// reproduces; I don't know what the original did here.
#pragma push
#pragma inline_depth(1)
FieldScriptMessageWindow::~FieldScriptMessageWindow()
{
    FieldScript* parent = script;

    if (this == parent->windows[slot])
    {
        parent->windows[slot] = 0;
    }

    resident_find_entry(resident_get_entry_table(resident_get_system()), 1);

    if (!(flags & 0xC000) && (flags & MESSAGE_WINDOW_VOICED))
    {
        script->stop_voices(voice_slot, 0);
    }

    if (FieldScriptWindow::key >= 0 && !(flags & MESSAGE_WINDOW_NO_MOUTH))
    {
        script->send_object_face_event(0, FieldScriptWindow::key, 1.0f);
    }

    text.unk524 = text.unk52c = ((FieldMessageResident*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4))->text_delay;
    field_redraw_if_only_window(script, this);
}

FieldScriptMessageWindow::FieldScriptMessageWindow()
{
    type_id = 0x4100;
    events.event1 = false;
    events.event2 = false;
    events.page_wait = false;
    events.finished = false;
    events.code_pending = false;
    mouth_timer = 0.0f;
    mouth_shape = 1;
    mouth_amount = 1.0f;
    voice_slot = -1;
    text_delay = 0.05f;
}
#pragma pop

inline LibMessageWindowText::LibMessageWindowText()
{
}

#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/message_window.h"

inline LibClass175170::LibClass175170()
{
    unk38 = 8;
}

/**
 * @brief Give an attached message window a new character delay, unless it keeps its own.
 * @param slot Attachment slot of the window.
 * @param delay Seconds per character.
 */
void FieldScript::set_window_text_delay(s16 slot, float delay)
{
    FieldScriptMessageWindow* window = (FieldScriptMessageWindow*)windows[slot];

    if (window && !(window->flags & 0x8000))
    {
        window->text_delay = window->text.unk524 = window->text.unk52c = delay;
        window->events.custom_delay = true;
    }
}

/**
 * @brief Script command: replace the special window with a choice list built from the arguments, and with interlaced
 *        output clear the area behind it.
 * @param count Number of argument words.
 * @return Always 1.
 */
s32 FieldScript::show_choices(u32 count)
{
    if (resource_slot == 0)
    {
        return 1;
    }

    s32 placement = *current & 0xF;
    s32 key = (*current++ >> 16) & 0xFFFF;
    u32 position = *current;
    current++;
    float x = (s16)(position & 0xFFFF);
    float y = (s16)((position >> 16) & 0xFFFF);
    u32 size = *current;
    current++;
    float width = (s16)(size & 0xFFFF);
    float height = (s16)((size >> 16) & 0xFFFF);
    u32 options = *current++;
    current++;
    s32 choice_count = (count - 7) / 3;

    if (choice_count < 2)
    {
        return 1;
    }

    if (choice_window)
    {
        lib_callback_transform_detach(&static_cast<LibCallbackTransform&>(*(FieldScriptChoiceWindow*)choice_window));
        ((FieldScriptChoiceWindow*)choice_window)->destroy();
    }

    u32 mode = 0;

    if ((options & 0xF) == 1)
    {
        mode |= 0x10000;
    }

    if (options & 0x10)
    {
        mode |= 0x1;
    }

    if (!(options & 0x20))
    {
        mode |= 0x2;
    }

    choice_window = new (0) FieldScriptChoiceWindow;
    ((FieldScriptChoiceWindow*)choice_window)->init(x, y, width, height, choice_count, mode, 0);
    ((FieldScriptChoiceWindow*)choice_window)->script = this;
    ((FieldScriptChoiceWindow*)choice_window)->unk13fc = 0;
    ((FieldScriptChoiceWindow*)choice_window)->unkab = 0;
    reinterpret_cast<ItemCreationClass172870*>(&((FieldScriptChoiceWindow*)choice_window)->unk250)->set_bright_color(0x288080);

    if (key != 0xFFFF)
    {
        FieldScriptWindow& link = *(FieldScriptChoiceWindow*)choice_window;

        if (placement == 1)
        {
            link.needs_placement = true;
        }

        link.key = key;
    }

    lib_queue_display_object(g_field_runtime, (FieldScriptChoiceWindow*)choice_window);

    if (!resident_get_system()->progressive && has_display_blend_node())
    {
        FieldDisplayClearer* clear = new (0) FieldDisplayClearer;
        float scale_x;
        float scale_y;
        g_display->get_area_scale(&scale_x, &scale_y);
        x = 1.0f + x * scale_x;
        y = 3.0f + 0.46666667f * y * scale_y;
        width = width * scale_x - 2.0f;
        height = 0.46666667f * height * scale_y - 4.0f;
        clear->x = x;
        clear->y = y;
        clear->width = width;
        clear->height = height;
        g_update_list->append_node(clear, -1);
    }

    ((FieldScriptChoiceWindow*)choice_window)->set_choice(-1, resource_slot, current[0], current[1], 0);
    current += 2;

    for (s32 i = 0; i < choice_count; i++)
    {
        ((FieldScriptChoiceWindow*)choice_window)->set_choice(i, resource_slot, current[1], current[2], current[0]);
        current += 3;
    }

    return 1;
}

/**
 * @brief Script command: wait for an attached message window to reach a text event, or with slot -1 for the special
 *        window to go away.
 * @param count Number of argument words.
 * @return One to continue, or zero to wait a frame.
 */
s32 FieldScript::wait_message_event(u32 count)
{
    s32 event = 0;
    s32 slot = *current;

    if (count > 1)
    {
        current++;
        event = *current;
    }

    if (slot == -1)
    {
        if (event != 0)
        {
            return 1;
        }

        if (choice_window == 0)
        {
            return 1;
        }
    }
    else
    {
        FieldScriptMessageWindow* window = (FieldScriptMessageWindow*)windows[slot];

        if (!window)
        {
            return 1;
        }

        if (window->closed)
        {
            return 1;
        }

        // TODO: The game takes the events' address again in each case; I don't know why the original did that.
        switch (event)
        {
        case 1:
        {
            FieldMessageEvents* events = &window->events;

            if (events->event1)
            {
                events->event1 = false;
                return 1;
            }

            break;
        }
        case 2:
        {
            FieldMessageEvents* events = &window->events;

            if (events->event2)
            {
                events->event2 = false;
                return 1;
            }

            break;
        }
        case 3:
            window->text.unk579 = 0;
            window->unk1064 = 0;
            return 1;
        }
    }

    delay = 1.0f;
    return 0;
}

/**
 * @brief Script command with nothing to do here.
 * @param count Number of argument words.
 * @return Always one.
 */
s32 FieldScript::func_slot39C(u32 count)
{
    return 1;
}

/**
 * @brief Script command: cut an attached message window's text short.
 * @param count Number of argument words.
 * @return Always one.
 */
s32 FieldScript::cut_message_short(u32 count)
{
    FieldScriptMessageWindow* window = (FieldScriptMessageWindow*)windows[(s16)*current];

    if (window)
    {
        window->cut_text_short();
    }

    return 1;
}

/**
 * @brief Script command: show a message text in the attached window of a slot, reusing the window when it waits for
 *        new text and otherwise opening a new one, and with interlaced output clear the area behind it.
 * @param count Number of argument words.
 * @return Always 1.
 */
s32 FieldScript::show_message(u32 count)
{
    if (resource_slot == 0)
    {
        return 1;
    }

    s32 placement = *current & 0xF;
    s32 key = (*current++ >> 16) & 0xFFFF;
    u32 position = *current;
    current++;
    float x = (s16)(position & 0xFFFF);
    float y = (s16)((position >> 16) & 0xFFFF);
    u32 size = *current;
    current++;
    float width = (s16)(size & 0xFFFF);
    float height = (s16)((size >> 16) & 0xFFFF);
    u32 options = *current;
    u16 flags = options & 0xFFFF;

    if (unk59d_1)
    {
        flags |= 0x8000;
    }

    if (unk59d_2)
    {
        flags |= 0x4000;
    }

    s16 slot = (options >> 16) & 0xFFFF;
    current++;
    u32 text = *current++;
    float delay = 1.0f;

    if (count > 5)
    {
        delay = *(const float*)current++;
    }

    u32 mode = 2;

    if (flags & 0x10)
    {
        mode |= 0x80000;
    }

    if (flags & 0x8020)
    {
        mode |= 0x1;
    }

    bool wait = false;
    u8 fast_text = 0;

    if (flags & 0x80)
    {
        wait = true;
    }

    s32 voice_cues = func_465100(g_field_runtime, resource_slot, text, 0);

    if (voice_cues < 9 && voice_cues != 0)
    {
        LibSystemSettings* settings = field_system_settings();

        if (field_voice_mode(settings) != 2 && !unk59d_2)
        {
            pass_voice(resource_slot, text);
        }

        u8 voice = field_voice_mode(settings);

        if (voice == 1)
        {
            mode |= 0x24;

            if (!(flags & 0x8000))
            {
                fast_text = 1;
            }

            y = x = 2640.0f;
        }

        if (voice == 3)
        {
            mode |= 0x40024;
        }

        if (unk59d_1)
        {
            mode &= ~4;
        }
    }

    FieldScriptMessageWindow* window = (FieldScriptMessageWindow*)windows[slot];

    if (window && window->holds_for_text())
    {
        window->events.custom_delay = false;
        window->func_00461BA0(resource_slot, text, mode, 0);
        window->closed = false;
    }
    else
    {
        if (window)
        {
            window->cut_text_short();
        }

        if (flags & 0x40)
        {
            mode |= 0x40000;
        }

        if ((flags & 0xF) == 1)
        {
            mode |= 0x10000;
        }

        window = new (0) FieldScriptMessageWindow;
        windows[slot] = window;
        window->setup(resource_slot, text, mode, x, y, width, height, wait);
        window->slot = slot;
        window->script = this;
        window->text.pad_index = 0;
        window->unkab = 0;
        window->mouth_amount = delay;

        if (key != 0xFFFF)
        {
            if (placement == 1)
            {
                window->needs_placement = true;
            }

            window->FieldScriptWindow::key = key;
        }

        lib_queue_display_object(g_field_runtime, window);

        if (!resident_get_system()->progressive && !(mode & 0x10000) && has_display_blend_node())
        {
            float scale_x;
            float scale_y;
            g_display->get_area_scale(&scale_x, &scale_y);
            x = 1.0f + x * scale_x;
            y = 3.0f + 0.46666667f * y * scale_y;
            width = width * scale_x - 2.0f;
            height = 0.46666667f * height * scale_y - 4.0f;
            FieldDisplayClearer* clear = new (0) FieldDisplayClearer;
            clear->x = x;
            clear->y = y;
            clear->width = width;
            clear->height = height;
            g_update_list->append_node(clear, -1);
        }
    }

    window->flags = flags;

    if (func_465100(g_field_runtime, window->source, window->LibMessageWindow::key, 0))
    {
        window->flags |= MESSAGE_WINDOW_VOICED;
    }
    else
    {
        window->flags &= ~MESSAGE_WINDOW_VOICED;
    }

    if (fast_text)
    {
        window->text.unk524 = window->text.unk52c = 0.01f;
    }

    return 1;
}

FieldDisplayClearer::~FieldDisplayClearer()
{
}

/** @brief Clear the area on the display, then detach and delete this object. */
void FieldDisplayClearer::update()
{
    g_display->func_004DB9E0(x, y, width, height);
    lib_object_detach_owner(this);
    release();
}

/**
 * @brief Return the list kind this object goes in.
 * @return Always 13.
 */
s32 FieldDisplayClearer::get_default_list_kind()
{
    return 13;
}

/** @brief Called once the position reaches the target; the base version does nothing. */
void LibMovementState::on_arrived()
{
}

/** @brief Mark the window as closed. */
void FieldScriptMessageWindow::func_00461990()
{
    closed = true;
}

/**
 * @brief Set the first text-code flag.
 * @param value Unused code value.
 */
void FieldScriptMessageWindow::func_004619C0(u32 value)
{
    events.event1 = true;
}

/**
 * @brief Set the second text-code flag.
 * @param value Unused code value.
 */
void FieldScriptMessageWindow::func_004619D0(u32 value)
{
    events.event2 = true;
}

inline void LibMessageWindow::func_00461960()
{
}

inline void LibMessageWindow::func_00461970()
{
}

inline void LibMessageWindow::func_004619A0()
{
}
