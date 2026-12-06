#include "include_asm.h"
#include "overlays/1067-00/text_0020F9F0.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/camera_context.h"


inline LibClass174F70::~LibClass174F70()
{
}

/** @brief Destroy the list window. */
FieldClass151B40::~FieldClass151B40()
{
}

#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/lib/widget_aggregate_inlines.h"

ItemCreationClass172600::~ItemCreationClass172600()
{
}

ItemCreationClass172870::~ItemCreationClass172870()
{
}

void FieldClass151B40::mark_closed()
{
    closed = true;
}

/**
 * @brief Redraw the display when the script shows no window other than the given one.
 * @param script Script whose windows are checked.
 * @param window Window that may still be shown.
 */
static inline void field_redraw_if_only_window(FieldClass151D40* script, void* window)
{
    for (s32 i = 0; i < 16; i++)
    {
        if (script->attachments[i] != window && script->attachments[i] != 0)
        {
            return;
        }
    }

    if (script->special != 0 && script->special != window)
    {
        return;
    }

    func_004DBB70(g_display);
}

void FieldClass151B40::func_00412C40()
{
    if (!script->has_no_pending_field_work())
    {
        return;
    }

    LibClass174F70::func_00412C40();

    if (!unk14f0_0 && unk13f8 == 8)
    {
        unk14f0_0 = true;
        field_redraw_if_only_window(script, this);
    }
}

/**
 * @brief Report that no field work is pending; the base script never has any.
 * @return Always true.
 */
bool FieldClass151D40::has_no_pending_field_work()
{
    return true;
}

void FieldClass151B40::build_packet(const void* matrix, void* context)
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

void FieldClass151B40::render()
{
    LibContainer::render();
}

void FieldClass151B40::func_004662A0(s32 result)
{
    if (closed)
    {
        return;
    }

    closed = true;
    // TODO: The game keeps result on the stack for the whole function, which only reading it through another type
    // reproduces; I don't know what the original did here.
    script->unk424 = reinterpret_cast<u32&>(result);

    if (result == 0)
    {
        if (cancel_choice.unk04 != 0)
        {
            script->func_0021DC60(cancel_choice.unk04, cancel_choice.unk00 << 8);
        }
    }
    else
    {
        result--;

        if (result >= 0 && choices[result].unk04 != 0)
        {
            script->func_0021DC60(choices[result].unk04, choices[result].unk00 << 8);
        }
    }

    if (this == script->special)
    {
        script->special = 0;
        destroy();
    }

    field_redraw_if_only_window(script, this);
}

#pragma push
#pragma inline_depth(1)
FieldClass151B40::FieldClass151B40()
{
    type_id = 0x4101;
    unk14ec = 0;
    unk14f0_0 = false;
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
 * @brief Return the system settings in the resident save data.
 * @return System settings.
 */
static inline LibSystemSettings* field_system_settings()
{
    return (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
}

/**
 * @brief Return the voice setting.
 * @param settings System settings.
 * @return Voice mode.
 */
static inline u8 field_voice_mode(LibSystemSettings* settings)
{
    u8 mode = settings->voice_mode;
    return mode;
}

/**
 * @brief Move the speaker's mouth: follow the voice line's progress while one plays, otherwise flap at random while
 *        text is printing.
 */
void FieldClass151C60::func_002103D0()
{
    if (FieldScriptWindow::key < 0 || (flags & 0x100))
    {
        return;
    }

    s8 progress = script->get_field_request_progress(request);
    float amount = unk1084;
    LibSystemSettings* settings = field_system_settings();

    if (((progress <= 0 || progress == 6) && !(flags & 0x400)) || field_voice_mode(settings) == 2)
    {
        if (FieldScriptWindow::unk08 > 0)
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
        if (request < 0)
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
            amount = 0.5f * unk1084;
            break;
        default:
            mouth_shape = 0;
            break;
        }
    }

    script->set_field_object_value(mouth_shape, FieldScriptWindow::key, amount);
}


extern u16 g_field_request_serial;

/**
 * @brief Start the script request a text code asks for.
 * @param first First code value; negative waits that many frames instead.
 * @param second Request serial, or -1 for the next one; negative waits instead.
 * @param third Code word.
 */
void FieldClass151C60::func_00461980(s16 first, s16 second, u32 third)
{
    if (request >= 0)
    {
        if ((flags & 0x4000) && script->get_field_request_state(request))
        {
            unk1098 = first;
            unk109a = second;
            unk1094 = third;
            events.code_pending = true;
            return;
        }

        script->clear_field_requests(request, 0);
        request = -1;
    }

    if (second == -1)
    {
        g_field_request_serial++;
    }
    else
    {
        g_field_request_serial = second;
    }

    unk108c = 0.0f;

    if (first < 0 || second < 0)
    {
        if (first < 0)
        {
            unk108c = -first;
        }
        else
        {
            unk108c = -second;
        }

        request = -2;
    }
    else
    {
        request = script->queue_field_request(first, g_field_request_serial, third, slot, FieldScriptWindow::key,
                                              (flags & 0x200) != 0);
    }
}

// TODO: The page-turn update inlines this although nothing marks it inline, which only auto-inlining reproduces;
// I don't know what the original did here.
#pragma push
#pragma auto_inline on
/** @brief Cut the text short once it has started, the first time the window is asked to. */
void FieldClass151C60::func_00210770()
{
    if (!unk0c_2)
    {
        unk0c_2 = true;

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
void FieldClass151C60::render()
{
    LibContainer::render();
}

/**
 * @brief Run the window's states; while it waits at a page end, turn the page on a button press, or after the voice
 *        line and its delay, then pass on a deferred script request.
 */
void FieldClass151C60::func_00412C40()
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
                if (flags & 0x400)
                {
                    unk108c -= g_frame_ticks;

                    if (!(unk108c <= 0.0f))
                    {
                        break;
                    }

                    unk108c = 0.0f;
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
            if (flags & 0x400)
            {
                if (request >= 0 && script->get_field_request_state(request))
                {
                    break;
                }

                unk108c -= g_frame_ticks;

                if (!(unk108c <= 0.0f))
                {
                    break;
                }

                unk108c = 0.0f;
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

    if ((field_voice_mode(settings) == 1 || field_voice_mode(settings) == 3) && (flags & 0x400) && events.custom_delay)
    {
        text.unk524 = text.unk52c = text_delay;
    }

    FieldScriptWindow::unk08 = text.func_0045F660();
    func_002103D0();

    if (unk0c_2 && unkab && state < 7 && state >= 3)
    {
        unk0c_2 = false;
        func_00210770();
    }

    if (events.code_pending)
    {
        func_00461980(unk1098, unk109a, unk1094);
        events.code_pending = false;
    }
}

/**
 * @brief Place the window next to its script's object once, then build the container packet; once the text has
 *        finished, redraw the display when the script shows nothing else.
 * @param matrix Packet matrix.
 * @param context Packet context.
 */
void FieldClass151C60::build_packet(const void* matrix, void* context)
{
    if (field_voice_mode(field_system_settings()) != 1 || !(flags & 0x400))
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
void FieldClass151C60::func_004619B0()
{
    closed = true;
    destroy();
}

/** @brief Set the third text-code flag. */
void FieldClass151C60::func_004619E0()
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
FieldClass151C60::~FieldClass151C60()
{
    FieldClass151D40* parent = script;

    if (this == parent->attachments[slot])
    {
        parent->attachments[slot] = 0;
    }

    resident_find_entry(resident_get_entry_table(resident_get_system()), 1);

    if (!(flags & 0xC000) && (flags & 0x400))
    {
        script->clear_field_requests(request, 0);
    }

    if (FieldScriptWindow::key >= 0 && !(flags & 0x100))
    {
        script->set_field_object_value(0, FieldScriptWindow::key, 1.0f);
    }

    text.unk524 = text.unk52c = ((FieldMessageResident*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4))->text_delay;
    field_redraw_if_only_window(script, this);
}

FieldClass151C60::FieldClass151C60()
{
    type_id = 0x4100;
    events.event1 = false;
    events.event2 = false;
    events.page_wait = false;
    events.finished = false;
    events.code_pending = false;
    mouth_timer = 0.0f;
    mouth_shape = 1;
    unk1084 = 1.0f;
    request = -1;
    text_delay = 0.05f;
}
#pragma pop

inline LibMessageWindowText::LibMessageWindowText()
{
}

#include "overlays/lib/resource_widget_inlines.h"

inline LibClass175170::LibClass175170()
{
    unk38 = 8;
}

/**
 * @brief Give an attached message window a new character delay, unless it keeps its own.
 * @param slot Attachment slot of the window.
 * @param delay Seconds per character.
 */
void FieldClass151D40::set_window_text_delay(s16 slot, float delay)
{
    FieldClass151C60* window = (FieldClass151C60*)attachments[slot];

    if (window && !(window->flags & 0x8000))
    {
        window->text_delay = window->text.unk524 = window->text.unk52c = delay;
        window->events.custom_delay = true;
    }
}

extern "C" void func_44B210(LibCallbackTransform* object);

extern "C" void func_420D20(ItemCreationClass172870* object, u32 color);

/**
 * @brief Script command: replace the special window with a choice list built from the arguments, and with interlaced
 *        output clear the area behind it.
 * @param count Number of argument words.
 * @return Always 1.
 */
s32 FieldClass151D40::func_slot3A4(u32 count)
{
    if (unk550 == 0)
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

    if (special)
    {
        func_44B210(&static_cast<LibCallbackTransform&>(*(FieldClass151B40*)special));
        ((FieldClass151B40*)special)->destroy();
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

    special = new (0) FieldClass151B40;
    ((FieldClass151B40*)special)->init(x, y, width, height, choice_count, mode, 0);
    ((FieldClass151B40*)special)->script = this;
    ((FieldClass151B40*)special)->unk13fc = 0;
    ((FieldClass151B40*)special)->unkab = 0;
    func_420D20(&((FieldClass151B40*)special)->unk250, 0x288080);

    if (key != 0xFFFF)
    {
        FieldScriptWindow& link = *(FieldClass151B40*)special;

        if (placement == 1)
        {
            link.needs_placement = true;
        }

        link.key = key;
    }

    lib_queue_display_object(g_field_runtime, (FieldClass151B40*)special);

    if (!resident_get_system()->progressive && func_0020E4C0())
    {
        FieldClass151C00* clear = new (0) FieldClass151C00;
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

    ((FieldClass151B40*)special)->set_choice(-1, unk550, current[0], current[1], 0);
    current += 2;

    for (s32 i = 0; i < choice_count; i++)
    {
        ((FieldClass151B40*)special)->set_choice(i, unk550, current[1], current[2], current[0]);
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
s32 FieldClass151D40::func_slot3A0(u32 count)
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

        if (special == 0)
        {
            return 1;
        }
    }
    else
    {
        FieldClass151C60* window = (FieldClass151C60*)attachments[slot];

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

    number = 1.0f;
    return 0;
}

/**
 * @brief Script command with nothing to do here.
 * @param count Number of argument words.
 * @return Always one.
 */
s32 FieldClass151D40::func_slot39C(u32 count)
{
    return 1;
}

/**
 * @brief Script command: cut an attached message window's text short.
 * @param count Number of argument words.
 * @return Always one.
 */
s32 FieldClass151D40::func_slot398(u32 count)
{
    FieldClass151C60* window = (FieldClass151C60*)attachments[(s16)*current];

    if (window)
    {
        window->func_00210770();
    }

    return 1;
}

extern "C" s32 func_465100(FieldRuntime* runtime, u32 slot, s32 key, u8* arguments);

extern "C" s32 func_461FA0(LibMessageWindow* window, u32 source, s32 key, u32 mode, float x, float y, float width,
                           float height, bool flag);

/**
 * @brief Script command: show a message text in the attached window of a slot, reusing the window when it waits for
 *        new text and otherwise opening a new one, and with interlaced output clear the area behind it.
 * @param count Number of argument words.
 * @return Always 1.
 */
s32 FieldClass151D40::func_slot394(u32 count)
{
    if (unk550 == 0)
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

    s32 lines = func_465100(g_field_runtime, unk550, text, 0);

    if (lines < 9 && lines != 0)
    {
        LibSystemSettings* settings = field_system_settings();

        if (field_voice_mode(settings) != 2 && !unk59d_2)
        {
            func_0020E560(unk550, text);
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

    FieldClass151C60* window = (FieldClass151C60*)attachments[slot];

    if (window && window->holds_for_text())
    {
        window->events.custom_delay = false;
        window->func_00461BA0(unk550, text, mode, 0);
        window->closed = false;
    }
    else
    {
        if (window)
        {
            window->func_00210770();
        }

        if (flags & 0x40)
        {
            mode |= 0x40000;
        }

        if ((flags & 0xF) == 1)
        {
            mode |= 0x10000;
        }

        window = new (0) FieldClass151C60;
        attachments[slot] = window;
        func_461FA0(window, unk550, text, mode, x, y, width, height, wait);
        window->slot = slot;
        window->script = this;
        window->text.pad_index = 0;
        window->unkab = 0;
        window->unk1084 = delay;

        if (key != 0xFFFF)
        {
            if (placement == 1)
            {
                window->needs_placement = true;
            }

            window->FieldScriptWindow::key = key;
        }

        lib_queue_display_object(g_field_runtime, window);

        if (!resident_get_system()->progressive && !(mode & 0x10000) && func_0020E4C0())
        {
            float scale_x;
            float scale_y;
            g_display->get_area_scale(&scale_x, &scale_y);
            x = 1.0f + x * scale_x;
            y = 3.0f + 0.46666667f * y * scale_y;
            width = width * scale_x - 2.0f;
            height = 0.46666667f * height * scale_y - 4.0f;
            FieldClass151C00* clear = new (0) FieldClass151C00;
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
        window->flags |= 0x400;
    }
    else
    {
        window->flags &= ~0x400;
    }

    if (fast_text)
    {
        window->text.unk524 = window->text.unk52c = 0.01f;
    }

    return 1;
}

FieldClass151C00::~FieldClass151C00()
{
}

extern "C" s32 func_4DB9E0(LibCameraContext* display, s32 x, s32 y, s32 width, s32 height);

/** @brief Clear the area on the display, then detach and delete this object. */
void FieldClass151C00::update()
{
    func_4DB9E0(g_display, x, y, width, height);
    lib_object_detach_owner(this);
    func_001DD7B0();
}

/**
 * @brief Return the list kind this object goes in.
 * @return Always 13.
 */
s32 FieldClass151C00::get_default_list_kind()
{
    return 13;
}

/** @brief Called once the position reaches the target; the base version does nothing. */
void LibMovementState::on_arrived()
{
}

/** @brief Mark the window as closed. */
void FieldClass151C60::func_00461990()
{
    closed = true;
}

/**
 * @brief Set the first text-code flag.
 * @param value Unused code value.
 */
void FieldClass151C60::func_004619C0(u32 value)
{
    events.event1 = true;
}

/**
 * @brief Set the second text-code flag.
 * @param value Unused code value.
 */
void FieldClass151C60::func_004619D0(u32 value)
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
