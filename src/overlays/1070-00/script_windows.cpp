#include "include_asm.h"
#include "overlays/1070-00/text_00234310.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/grid_emitter.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/script_windows.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/camera_context.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/lib/widget_aggregate_inlines.h"
#include "overlays/lib/message_window_inlines.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/lib/string_label_inlines.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/event_shapes.h"
#include "overlays/lib/save_data.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "angle.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/screen_transitions.h"
#include "ee.h"
#include "overlays/lib/image_capture.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transitions.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/status_damage.h"
#include "main/utility.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/character.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model.h"
#include "main/sound.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/script_inventor_commands.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/field_script.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/movie_player.h"
#include "overlays/1070-00/debug_build.h"

extern const char D_334D38[];

void func_494D80(void* object);

extern u8 D_178C60[];

extern u8 D_1799E0[];

/** Partial callback interface with a method at vtable offset 0x10. */
class FieldCallbackDispatch10Local
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void callback();
};

void func_4967C0(void);

/** Minimal observed prefix containing three independent flags at offset 0x1059. */
struct FieldByteFlags1059
{
    u8 unk00[0x1059];
    u8 unk1059_0 : 1;
    u8 unk1059_1 : 1;
    u8 unk1059_2 : 1;
    u8 unk1059_3_7 : 5;
};

/** Minimal observed prefix containing flag bit one at offset 0x146C. */
struct FieldSetBit146C
{
    u8 unk00[0x146C];
    u8 unk146c_0 : 1;
    u8 unk146c_1 : 1;
    u8 unk146c_2_7 : 6;
};

/** Minimal observed prefix containing flag bit one at offset 0x103C. */
struct FieldSetBit103C
{
    u8 unk00[0x103C];
    u8 unk103c_0 : 1;
    u8 unk103c_1 : 1;
    u8 unk103c_2_7 : 6;
};

/**
 * @brief Test the flag selected by a shape evaluation kind.
 * @param object Rectangular shape supplying the flags.
 * @param kind Actor kind (0 player, 1 character, 2 enemy); other kinds are always accepted.
 * @return Whether the selected flag allows the evaluation.
 */
static inline bool field_shape_accepts_kind(FieldScriptRectShape* object, u8 kind)
{
    switch (kind)
    {
    case 0:
        if (!(object->triggers & EVENT_TRIGGER_PLAYER))
        {
            return false;
        }

        break;
    case 1:
        if (!(object->triggers & EVENT_TRIGGER_CHARACTER))
        {
            return false;
        }

        break;
    case 2:
        if (!(object->triggers & EVENT_TRIGGER_ENEMY))
        {
            return false;
        }

        break;
    }

    return true;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_windows", __dt__23FieldScriptChoiceWindowFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_windows", func_00239970);

void func_002399E0(void* object)
{
    FieldSetBit146C* state = (FieldSetBit146C*)object;

    state->unk146c_1 = 1;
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

    lib_display_reset_rect_copies(g_display);
}

void FieldScriptChoiceWindow::update_state()
{
    if (!script->has_no_pending_field_work())
    {
        return;
    }

    LibTextLinesContainer::update_state();

    if (!redrawn && list_state == 8)
    {
        redrawn = true;
        field_redraw_if_only_window(script, this);
    }
}

s32 func_00239AD0(void* object)
{
    return 1;
}

void FieldScriptChoiceWindow::build_packet(const void* matrix, void* context)
{
    if (needs_placement)
    {
        float x;
        float y;

        needs_placement = false;
        script->resolve_field_object_display_position(frame.rect.width, frame.rect.height, &x, &y, key);
        set_position(x, y);
    }

    visible = 1;
    LibCallbackTransform::build_packet(matrix, context);
}

void func_00239B90(void)
{
    func_4967C0();
}

void FieldScriptChoiceWindow::on_list_closed(s32 result)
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_windows", func_00239D10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_windows", func_00239E30);

void* func_00239E90(void* object)
{
    func_494D80(object);
    *(void**)object = D_178C60;
    *(u32*)((u8*)object + 0x44) = 0;
    *((u8*)object + 0x3C) = 6;
    return object;
}

void* func_00239ED0(void* object)
{
    func_494D80(object);
    *(void**)object = D_1799E0;
    *(u32*)((u8*)object + 0x44) = 0;
    *((u8*)object + 0x3C) = 5;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_windows", func_00239F10);

/** Script message window flags (FieldScriptMessageWindow::flags); the low byte comes from the show-message command. */
enum
{
    MESSAGE_WINDOW_NO_MOUTH = 0x100,
    MESSAGE_WINDOW_VOICED = 0x400
};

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_windows", func_0023A190);

void func_0023A2D0(FieldConditionalState103C* object)
{
    if (!object->unk103c_2)
    {
        object->unk103c_2 = 1;

        if (object->unkcb != 0 && object->unk100c >= 3)
        {
            object->unkabd = 0;
            object->unk100c = 7;
            object->unk1008 &= ~0x80000;
            object->unk1008 |= 0x80000000;
        }
    }
}

void func_0023A350(void)
{
    func_4967C0();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_windows", func_0023A370);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_windows", func_0023A6E0);

void func_0023A830(FieldConditionalState103C* object)
{
    object->unk103c_1 = 1;
    ((FieldCallbackDispatch10Local*)((u8*)object + 0x20))->callback();
}

void func_0023A870(void* object)
{
    FieldByteFlags1059* state = (FieldByteFlags1059*)object;

    state->unk1059_2 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_windows", func_0023A890);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_windows", func_0023AA90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_windows", func_0023AC00);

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
        lib_callback_transform_detach(&static_cast<LibCallbackTransform&>(*choice_window));
        choice_window->destroy();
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

    choice_window = new (184, D_334D38) FieldScriptChoiceWindow;
    choice_window->init(x, y, width, height, choice_count, mode, 0);
    choice_window->script = this;
    choice_window->pad_port = 0;
    choice_window->visible = 0;
    choice_window->underline.set_bright_color(0x288080);

    if (key != 0xFFFF)
    {
        FieldScriptWindow& link = *choice_window;

        if (placement == 1)
        {
            link.needs_placement = true;
        }

        link.key = key;
    }

    lib_queue_display_object(g_field_runtime, choice_window);

    if (!resident_get_system()->progressive && has_display_blend_node())
    {
        FieldDisplayClearer* clear = new (194, D_334D38) FieldDisplayClearer;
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

    choice_window->set_choice(-1, resource_slot, current[0], current[1], 0);
    current += 2;

    for (s32 i = 0; i < choice_count; i++)
    {
        choice_window->set_choice(i, resource_slot, current[1], current[2], current[0]);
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
        FieldScriptMessageWindow* window = windows[slot];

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
            window->text.waiting = 0;
            window->waiting = 0;
            return 1;
        }
    }

    delay = 1.0f;
    return 0;
}

s32 func_0023B250(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_windows", cut_message_short__11FieldScriptFUi);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_windows", func_0023B300);

FieldDisplayClearer::~FieldDisplayClearer()
{
}

/** @brief Clear the area on the display, then detach and delete this object. */
void FieldDisplayClearer::update()
{
    g_display->queue_rect_copy(x, y, width, height);
    lib_object_detach_owner(this);
    release();
}

s32 func_0023BA60(void* object)
{
    return 13;
}

void func_0023BA70(void* object)
{
    FieldSetBit103C* state = (FieldSetBit103C*)object;

    state->unk103c_1 = 1;
}

void func_0023BA90(void* object)
{
    FieldByteFlags1059* state = (FieldByteFlags1059*)object;

    state->unk1059_0 = 1;
}

void func_0023BAB0(void* object)
{
    FieldByteFlags1059* state = (FieldByteFlags1059*)object;

    state->unk1059_1 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_windows", func_0023BAD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_windows", func_0023BAE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_windows", func_0023BAF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_windows", func_0023BB00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_windows", func_0023BB10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_windows", func_0023BB20);
