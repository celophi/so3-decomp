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
#include "overlays/1070-00/text_00244310.h"
#include "overlays/1070-00/text_002E55F0.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/1067-00/field_archive.h"
#include "main/decode.h"
#include "main/main.h"
#include "main/heap.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/image_model.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/1067-00/script_command_tables.h"
#include "overlays/1067-00/credits.h"
#include "overlays/1067-00/glow_effects.h"
#include "overlays/1067-00/fountain_effect.h"
#include "overlays/1067-00/menu_windows.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "overlays/1067-00/status_camera.h"
#include "overlays/1067-00/retained_field.h"

extern const char D_334D80[];

/**
 * @brief Set one of the numbers the screen text can print.
 * @param index Number to set.
 * @param value New value.
 */
static inline void set_message_argument(u32 index, u32 value)
{
    g_field_runtime->message_arguments[index] = value;
}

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

/**
 * @brief Switch the event camera with the next script word when its low nibble is 0 or 1, otherwise store whether
 * the event mode is on as the script result.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::event_camera_command(u32 count)
{
    s32 word = *current;

    if ((word & 0xF) < 2)
    {
        set_event_camera(word);
    }
    else
    {
        result = event_active;
    }

    return 1;
}

void func_00244220(FieldFlagState4C0* object, u32 value)
{
    object->unk4c0_0 = (value & 1) != 0;
}

s32 func_00244240(void* object)
{
    return 1;
}

s32 func_00244250(void* object)
{
    return 1;
}

s32 func_00244260(void* object)
{
    return 1;
}

s32 func_00244270(void* object)
{
    return 1;
}

s32 func_00244280(void* object)
{
    return 1;
}

s32 func_00244290(void* object)
{
    return 1;
}

s32 func_002442A0(void* object)
{
    return 1;
}

s32 func_002442B0(void* object)
{
    return 1;
}

s32 func_002442C0(void* object)
{
    return 1;
}

s32 func_002442D0(void* object)
{
    return 1;
}

s32 func_002442E0(void* object)
{
    return 1;
}

s32 func_002442F0(void* object)
{
    return 1;
}

s32 func_00244300(void* object)
{
    return 1;
}

/**
 * @brief Destroy the script's attachments and its special attachment.
 * @param script Script context.
 */
static inline void release_attachments(FieldScript* script)
{
    for (s32 i = 0; i < 16; i++)
    {
        if (script->windows[i])
        {
            static_cast<LibContainer*>(script->windows[i])->destroy();
            script->windows[i] = 0;
        }
    }

    if (script->choice_window)
    {
        static_cast<LibContainer*>(script->choice_window)->destroy();
        script->choice_window = 0;
    }
}

extern u32 D_001B65CC;

s32 func_00244310(void* object)
{
    return 1;
}

s32 func_00244320(void* object)
{
    return 1;
}

s32 func_00244330(void* object)
{
    return 1;
}

s32 func_00244340(void* object)
{
    return 1;
}

s32 func_00244350(void* object)
{
    return 1;
}

s32 func_00244360(void* object)
{
    return 1;
}

s32 func_00244370(void* object)
{
    return 1;
}

s32 func_00244380(void* object)
{
    return 1;
}

s32 func_00244390(void* object)
{
    return 1;
}

s32 func_002443A0(void* object)
{
    return 1;
}

s32 func_002443B0(void* object)
{
    return 1;
}

s32 func_002443C0(void* object)
{
    return 1;
}

s32 func_002443D0(void* object)
{
    return 1;
}

s32 func_002443E0(void* object)
{
    return 1;
}

s32 func_002443F0(void* object)
{
    return 1;
}

s32 func_00244400(void* object)
{
    return 1;
}

s32 func_00244410(void* object)
{
    return 1;
}

s32 func_00244420(void* object)
{
    return 1;
}

s32 func_00244430(void* object)
{
    return 1;
}

s32 func_00244440(void* object)
{
    return 1;
}

s32 func_00244450(void* object)
{
    return 1;
}

s32 func_00244460(void* object)
{
    return 1;
}

s32 func_00244470(void* object)
{
    return 1;
}

s32 func_00244480(void* object)
{
    return 1;
}

s32 func_00244490(void* object)
{
    return 1;
}

s32 func_002444A0(void* object)
{
    return 1;
}

s32 func_002444B0(void* object)
{
    return 1;
}

s32 func_002444C0(void* object)
{
    return 1;
}

s32 func_002444D0(void* object)
{
    return 1;
}

s32 func_002444E0(void* object)
{
    return 1;
}

s32 func_002444F0(void* object)
{
    return 1;
}

s32 func_00244500(void* object)
{
    return 1;
}

s32 func_00244510(void* object)
{
    return 1;
}

s32 func_00244520(void* object)
{
    return 1;
}

s32 func_00244530(void* object)
{
    return 1;
}

s32 func_00244540(void* object)
{
    return 1;
}

s32 func_00244550(void* object)
{
    return 1;
}

s32 func_00244560(void* object)
{
    return 1;
}

s32 func_00244570(void* object)
{
    return 1;
}

s32 func_00244580(void* object)
{
    return 1;
}

s32 func_00244590(void* object)
{
    return 1;
}

s32 func_002445A0(void* object)
{
    return 1;
}

s32 func_002445B0(void* object)
{
    return 1;
}

s32 func_002445C0(void* object)
{
    return 1;
}

s32 func_002445D0(void* object)
{
    return 1;
}

s32 func_002445E0(void* object)
{
    return 1;
}

s32 func_002445F0(void* object)
{
    return 1;
}

s32 func_00244600(void* object)
{
    return 1;
}

s32 func_00244610(void* object)
{
    return 1;
}

s32 func_00244620(void* object)
{
    return 1;
}

s32 func_00244630(void* object)
{
    return 1;
}

s32 func_00244640(void* object)
{
    return 1;
}

s32 func_00244650(void* object)
{
    return 1;
}

s32 func_00244660(void* object)
{
    return 1;
}

s32 func_00244670(void* object)
{
    return 1;
}

s32 func_00244680(void* object)
{
    return 1;
}

s32 func_00244690(void* object)
{
    return 1;
}

s32 func_002446A0(void* object)
{
    return 1;
}

s32 func_002446B0(void* object)
{
    return 1;
}

s32 func_002446C0(void* object)
{
    return 1;
}

s32 func_002446D0(void* object)
{
    return 1;
}

s32 func_002446E0(void* object)
{
    return 1;
}

s32 func_002446F0(void* object)
{
    return 1;
}

s32 func_00244700(void* object)
{
    return 1;
}

s32 func_00244710(void* object)
{
    return 1;
}

s32 func_00244720(void* object)
{
    return 1;
}

s32 func_00244730(void* object)
{
    return 1;
}

s32 func_00244740(void* object)
{
    return 1;
}

s32 func_00244750(void* object)
{
    return 1;
}

s32 func_00244760(void* object)
{
    return 1;
}

s32 func_00244770(void* object)
{
    return 1;
}

s32 func_00244780(void* object)
{
    return 1;
}

s32 func_00244790(void* object)
{
    return 1;
}

s32 func_002447A0(void* object)
{
    return 1;
}

s32 func_002447B0(void* object)
{
    return 1;
}

s32 func_002447C0(void* object)
{
    return 1;
}

s32 func_002447D0(void* object)
{
    return 1;
}

s32 func_002447E0(void* object)
{
    return 1;
}

s32 func_002447F0(void* object)
{
    return 1;
}

s32 func_00244800(void* object)
{
    return 1;
}

s32 func_00244810(void* object)
{
    return 1;
}

s32 func_00244820(void* object)
{
    return 1;
}

s32 func_00244830(void* object)
{
    return 1;
}

s32 func_00244840(void* object)
{
    return 1;
}

s32 func_00244850(void* object)
{
    return 1;
}

s32 func_00244860(void* object)
{
    return 1;
}

s32 func_00244870(void* object)
{
    return 1;
}

s32 func_00244880(void* object)
{
    return 1;
}

s32 func_00244890(void* object)
{
    return 1;
}

s32 func_002448A0(void* object)
{
    return 1;
}

s32 func_002448B0(void* object)
{
    return 1;
}

s32 func_002448C0(const FieldPointerAt540* object)
{
    D_001B65CC = *object->unk540;
    return 1;
}

s32 func_002448E0(void* object)
{
    return 1;
}

s32 func_002448F0(void* object)
{
    return 1;
}

s32 func_00244900(void* object)
{
    return 1;
}

s32 func_00244910(void* object)
{
    return 1;
}

s32 func_00244920(void* object)
{
    return 1;
}

s32 func_00244930(void* object)
{
    return 1;
}

s32 func_00244940(void* object)
{
    return 1;
}

s32 func_00244950(void* object)
{
    return 1;
}

s32 func_00244960(void* object)
{
    return 1;
}

s32 func_00244970(void* object)
{
    return 1;
}

s32 func_00244980(void* object)
{
    return 1;
}

s32 func_00244990(void* object)
{
    return 1;
}

s32 func_002449A0(void* object)
{
    return 1;
}

s32 func_002449B0(void* object)
{
    return 1;
}

s32 func_002449C0(void* object)
{
    return 1;
}

s32 func_002449D0(void* object)
{
    return 1;
}

s32 func_002449E0(void* object)
{
    return 1;
}

s32 func_002449F0(void* object)
{
    return 1;
}

s32 func_00244A00(void* object)
{
    return 1;
}

s32 func_00244A10(void* object)
{
    return 1;
}

s32 func_00244A20(void* object)
{
    return 1;
}

s32 func_00244A30(void* object)
{
    return 1;
}

s32 func_00244A40(void* object)
{
    return 1;
}

s32 func_00244A50(void* object)
{
    return 1;
}

s32 func_00244A60(void* object)
{
    return 1;
}

s32 func_00244A70(void* object)
{
    return 1;
}

s32 func_00244A80(void* object)
{
    return 1;
}

s32 func_00244A90(void* object)
{
    return 1;
}

s32 func_00244AA0(void* object)
{
    return 1;
}

s32 func_00244AB0(void* object)
{
    return 1;
}

s32 func_00244AC0(void* object)
{
    return 1;
}

s32 func_00244AD0(void* object)
{
    return 1;
}

s32 func_00244AE0(void* object)
{
    return 1;
}

s32 func_00244AF0(void* object)
{
    return 1;
}

s32 func_00244B00(void* object)
{
    return 1;
}

s32 func_00244B10(void* object)
{
    return 1;
}

s32 func_00244B20(void* object)
{
    return 1;
}

s32 func_00244B30(void* object)
{
    return 1;
}

s32 func_00244B40(void* object)
{
    return 1;
}

s32 func_00244B50(void* object)
{
    return 1;
}

s32 func_00244B60(void* object)
{
    return 1;
}

s32 func_00244B70(void* object)
{
    return 1;
}

s32 func_00244B80(void* object)
{
    return 1;
}

s32 func_00244B90(void* object)
{
    return 1;
}

s32 func_00244BA0(void* object)
{
    return 1;
}

s32 func_00244BB0(void* object)
{
    return 1;
}

s32 func_00244BC0(void* object)
{
    return 1;
}

s32 func_00244BD0(void* object)
{
    return 1;
}

s32 func_00244BE0(void* object)
{
    return 1;
}

s32 func_00244BF0(void* object)
{
    return 1;
}

s32 func_00244C00(void* object)
{
    return 1;
}

s32 func_00244C10(void* object)
{
    return 1;
}

s32 func_00244C20(void* object)
{
    return 1;
}

s32 func_00244C30(void* object)
{
    return 1;
}

s32 func_00244C40(void* object)
{
    return 1;
}

s32 func_00244C50(void* object)
{
    return 1;
}

s32 func_00244C60(void* object)
{
    return 1;
}

s32 func_00244C70(void* object)
{
    return 1;
}

s32 func_00244C80(void* object)
{
    return 1;
}

s32 func_00244C90(void* object)
{
    return 1;
}

s32 func_00244CA0(void* object)
{
    return 1;
}

s32 func_00244CB0(void* object)
{
    return 1;
}

s32 func_00244CC0(void* object)
{
    return 1;
}

s32 func_00244CD0(void* object)
{
    return 1;
}

s32 func_00244CE0(void* object)
{
    return 1;
}

s32 func_00244CF0(void* object)
{
    return 1;
}

s32 func_00244D00(void* object)
{
    return 1;
}

s32 func_00244D10(void* object)
{
    return 1;
}

s32 func_00244D20(void* object)
{
    return 1;
}

s32 func_00244D30(void* object)
{
    return 1;
}

s32 func_00244D40(void* object)
{
    return 1;
}

s32 func_00244D50(void* object)
{
    return 1;
}

s32 func_00244D60(void* object)
{
    return 1;
}

s32 func_00244D70(void* object)
{
    return 1;
}

s32 func_00244D80(void* object)
{
    return 1;
}

s32 func_00244D90(void* object)
{
    return 1;
}

s32 func_00244DA0(void* object)
{
    return 1;
}

s32 func_00244DB0(void* object)
{
    return 1;
}

s32 func_00244DC0(void* object)
{
    return 1;
}

s32 func_00244DD0(void* object)
{
    return 1;
}

s32 func_00244DE0(void* object)
{
    return 1;
}

s32 func_00244DF0(void* object)
{
    return 1;
}

s32 func_00244E00(void* object)
{
    return 1;
}

s32 func_00244E10(void* object)
{
    return 1;
}

s32 func_00244E20(void* object)
{
    return 1;
}

s32 func_00244E30(void* object)
{
    return 1;
}

s32 func_00244E40(void* object)
{
    return 1;
}

s32 func_00244E50(void* object)
{
    return 1;
}

s32 func_00244E60(void* object)
{
    return 1;
}

s32 func_00244E70(void* object)
{
    return 1;
}

s32 func_00244E80(void* object)
{
    return 1;
}

s32 func_00244E90(void* object)
{
    return 1;
}

s32 func_00244EA0(void* object)
{
    return 1;
}

s32 func_00244EB0(void* object)
{
    return 1;
}

s32 func_00244EC0(void* object)
{
    return 1;
}

/** Script command handler, called with the number of operand words; returns zero to wait. */
typedef s32 (FieldScript::*FieldScriptHandler)(u32 count);

// TODO: The game assigns member-function constants here; ours are read back from the data they compiled to.
struct FieldScriptHandlerConstant
{
    FieldScriptHandler handler;
} __attribute__((aligned(16)));

extern FieldScriptHandler g_script_handlers[253];
extern const FieldScriptHandlerConstant g_script_handler_constants[248];

/**
 * @brief Fill the script command handler table.
 */
void FieldScript::fill_command_tables()
{
    g_script_handlers[0] = g_script_handler_constants[0].handler;
    g_script_handlers[1] = g_script_handler_constants[1].handler;
    g_script_handlers[2] = g_script_handler_constants[2].handler;
    g_script_handlers[3] = g_script_handler_constants[3].handler;
    g_script_handlers[4] = g_script_handler_constants[4].handler;
    g_script_handlers[5] = g_script_handler_constants[5].handler;
    g_script_handlers[6] = g_script_handler_constants[6].handler;
    g_script_handlers[7] = g_script_handler_constants[7].handler;
    g_script_handlers[9] = g_script_handler_constants[8].handler;
    g_script_handlers[10] = g_script_handler_constants[9].handler;
    g_script_handlers[11] = g_script_handler_constants[10].handler;
    g_script_handlers[12] = g_script_handler_constants[11].handler;
    g_script_handlers[13] = g_script_handler_constants[12].handler;
    g_script_handlers[14] = g_script_handler_constants[13].handler;
    g_script_handlers[16] = g_script_handler_constants[14].handler;
    g_script_handlers[17] = g_script_handler_constants[15].handler;
    g_script_handlers[18] = g_script_handler_constants[16].handler;
    g_script_handlers[19] = g_script_handler_constants[17].handler;
    g_script_handlers[20] = g_script_handler_constants[18].handler;
    g_script_handlers[21] = g_script_handler_constants[19].handler;
    g_script_handlers[22] = g_script_handler_constants[20].handler;
    g_script_handlers[23] = g_script_handler_constants[21].handler;
    g_script_handlers[24] = g_script_handler_constants[22].handler;
    g_script_handlers[25] = g_script_handler_constants[23].handler;
    g_script_handlers[26] = g_script_handler_constants[24].handler;
    g_script_handlers[27] = g_script_handler_constants[25].handler;
    g_script_handlers[28] = g_script_handler_constants[26].handler;
    g_script_handlers[29] = g_script_handler_constants[27].handler;
    g_script_handlers[30] = g_script_handler_constants[28].handler;
    g_script_handlers[31] = g_script_handler_constants[29].handler;
    g_script_handlers[32] = g_script_handler_constants[30].handler;
    g_script_handlers[33] = g_script_handler_constants[31].handler;
    g_script_handlers[34] = g_script_handler_constants[32].handler;
    g_script_handlers[35] = g_script_handler_constants[33].handler;
    g_script_handlers[36] = g_script_handler_constants[34].handler;
    g_script_handlers[37] = g_script_handler_constants[35].handler;
    g_script_handlers[38] = g_script_handler_constants[36].handler;
    g_script_handlers[39] = g_script_handler_constants[37].handler;
    g_script_handlers[40] = g_script_handler_constants[38].handler;
    g_script_handlers[41] = g_script_handler_constants[39].handler;
    g_script_handlers[42] = g_script_handler_constants[40].handler;
    g_script_handlers[43] = g_script_handler_constants[41].handler;
    g_script_handlers[44] = g_script_handler_constants[42].handler;
    g_script_handlers[45] = g_script_handler_constants[43].handler;
    g_script_handlers[46] = g_script_handler_constants[44].handler;
    g_script_handlers[47] = g_script_handler_constants[45].handler;
    g_script_handlers[48] = g_script_handler_constants[46].handler;
    g_script_handlers[49] = g_script_handler_constants[47].handler;
    g_script_handlers[50] = g_script_handler_constants[48].handler;
    g_script_handlers[51] = g_script_handler_constants[49].handler;
    g_script_handlers[52] = g_script_handler_constants[50].handler;
    g_script_handlers[53] = g_script_handler_constants[51].handler;
    g_script_handlers[54] = g_script_handler_constants[52].handler;
    g_script_handlers[55] = g_script_handler_constants[53].handler;
    g_script_handlers[56] = g_script_handler_constants[54].handler;
    g_script_handlers[57] = g_script_handler_constants[55].handler;
    g_script_handlers[58] = g_script_handler_constants[56].handler;
    g_script_handlers[59] = g_script_handler_constants[57].handler;
    g_script_handlers[60] = g_script_handler_constants[58].handler;
    g_script_handlers[61] = g_script_handler_constants[59].handler;
    g_script_handlers[62] = g_script_handler_constants[60].handler;
    g_script_handlers[63] = g_script_handler_constants[61].handler;
    g_script_handlers[64] = g_script_handler_constants[62].handler;
    g_script_handlers[65] = g_script_handler_constants[63].handler;
    g_script_handlers[66] = g_script_handler_constants[64].handler;
    g_script_handlers[67] = g_script_handler_constants[65].handler;
    g_script_handlers[68] = g_script_handler_constants[66].handler;
    g_script_handlers[69] = g_script_handler_constants[67].handler;
    g_script_handlers[70] = g_script_handler_constants[68].handler;
    g_script_handlers[71] = g_script_handler_constants[69].handler;
    g_script_handlers[72] = g_script_handler_constants[70].handler;
    g_script_handlers[73] = g_script_handler_constants[71].handler;
    g_script_handlers[74] = g_script_handler_constants[72].handler;
    g_script_handlers[75] = g_script_handler_constants[73].handler;
    g_script_handlers[76] = g_script_handler_constants[74].handler;
    g_script_handlers[77] = g_script_handler_constants[75].handler;
    g_script_handlers[78] = g_script_handler_constants[76].handler;
    g_script_handlers[79] = g_script_handler_constants[77].handler;
    g_script_handlers[80] = g_script_handler_constants[78].handler;
    g_script_handlers[81] = g_script_handler_constants[79].handler;
    g_script_handlers[82] = g_script_handler_constants[80].handler;
    g_script_handlers[83] = g_script_handler_constants[81].handler;
    g_script_handlers[84] = g_script_handler_constants[82].handler;
    g_script_handlers[85] = g_script_handler_constants[83].handler;
    g_script_handlers[86] = g_script_handler_constants[84].handler;
    g_script_handlers[87] = g_script_handler_constants[85].handler;
    g_script_handlers[88] = g_script_handler_constants[86].handler;
    g_script_handlers[89] = g_script_handler_constants[87].handler;
    g_script_handlers[90] = g_script_handler_constants[88].handler;
    g_script_handlers[91] = g_script_handler_constants[89].handler;
    g_script_handlers[92] = g_script_handler_constants[90].handler;
    g_script_handlers[94] = g_script_handler_constants[91].handler;
    g_script_handlers[95] = g_script_handler_constants[92].handler;
    g_script_handlers[96] = g_script_handler_constants[93].handler;
    g_script_handlers[97] = g_script_handler_constants[94].handler;
    g_script_handlers[98] = g_script_handler_constants[95].handler;
    g_script_handlers[99] = g_script_handler_constants[96].handler;
    g_script_handlers[100] = g_script_handler_constants[97].handler;
    g_script_handlers[101] = g_script_handler_constants[98].handler;
    g_script_handlers[102] = g_script_handler_constants[99].handler;
    g_script_handlers[103] = g_script_handler_constants[100].handler;
    g_script_handlers[104] = g_script_handler_constants[101].handler;
    g_script_handlers[105] = g_script_handler_constants[102].handler;
    g_script_handlers[106] = g_script_handler_constants[103].handler;
    g_script_handlers[107] = g_script_handler_constants[104].handler;
    g_script_handlers[108] = g_script_handler_constants[105].handler;
    g_script_handlers[109] = g_script_handler_constants[106].handler;
    g_script_handlers[110] = g_script_handler_constants[107].handler;
    g_script_handlers[111] = g_script_handler_constants[108].handler;
    g_script_handlers[112] = g_script_handler_constants[109].handler;
    g_script_handlers[113] = g_script_handler_constants[110].handler;
    g_script_handlers[114] = g_script_handler_constants[111].handler;
    g_script_handlers[115] = g_script_handler_constants[112].handler;
    g_script_handlers[116] = g_script_handler_constants[113].handler;
    g_script_handlers[117] = g_script_handler_constants[114].handler;
    g_script_handlers[118] = g_script_handler_constants[115].handler;
    g_script_handlers[119] = g_script_handler_constants[116].handler;
    g_script_handlers[120] = g_script_handler_constants[117].handler;
    g_script_handlers[121] = g_script_handler_constants[118].handler;
    g_script_handlers[122] = g_script_handler_constants[119].handler;
    g_script_handlers[123] = g_script_handler_constants[120].handler;
    g_script_handlers[124] = g_script_handler_constants[121].handler;
    g_script_handlers[125] = g_script_handler_constants[122].handler;
    g_script_handlers[126] = g_script_handler_constants[123].handler;
    g_script_handlers[127] = g_script_handler_constants[124].handler;
    g_script_handlers[128] = g_script_handler_constants[125].handler;
    g_script_handlers[129] = g_script_handler_constants[126].handler;
    g_script_handlers[131] = g_script_handler_constants[127].handler;
    g_script_handlers[132] = g_script_handler_constants[128].handler;
    g_script_handlers[133] = g_script_handler_constants[129].handler;
    g_script_handlers[134] = g_script_handler_constants[130].handler;
    g_script_handlers[135] = g_script_handler_constants[131].handler;
    g_script_handlers[136] = g_script_handler_constants[132].handler;
    g_script_handlers[137] = g_script_handler_constants[133].handler;
    g_script_handlers[138] = g_script_handler_constants[134].handler;
    g_script_handlers[139] = g_script_handler_constants[135].handler;
    g_script_handlers[140] = g_script_handler_constants[136].handler;
    g_script_handlers[141] = g_script_handler_constants[137].handler;
    g_script_handlers[142] = g_script_handler_constants[138].handler;
    g_script_handlers[143] = g_script_handler_constants[139].handler;
    g_script_handlers[144] = g_script_handler_constants[140].handler;
    g_script_handlers[145] = g_script_handler_constants[141].handler;
    g_script_handlers[146] = g_script_handler_constants[142].handler;
    g_script_handlers[147] = g_script_handler_constants[143].handler;
    g_script_handlers[148] = g_script_handler_constants[144].handler;
    g_script_handlers[149] = g_script_handler_constants[145].handler;
    g_script_handlers[150] = g_script_handler_constants[146].handler;
    g_script_handlers[151] = g_script_handler_constants[147].handler;
    g_script_handlers[152] = g_script_handler_constants[148].handler;
    g_script_handlers[153] = g_script_handler_constants[149].handler;
    g_script_handlers[154] = g_script_handler_constants[150].handler;
    g_script_handlers[155] = g_script_handler_constants[151].handler;
    g_script_handlers[156] = g_script_handler_constants[152].handler;
    g_script_handlers[157] = g_script_handler_constants[153].handler;
    g_script_handlers[158] = g_script_handler_constants[154].handler;
    g_script_handlers[159] = g_script_handler_constants[155].handler;
    g_script_handlers[160] = g_script_handler_constants[156].handler;
    g_script_handlers[161] = g_script_handler_constants[157].handler;
    g_script_handlers[162] = g_script_handler_constants[158].handler;
    g_script_handlers[163] = g_script_handler_constants[159].handler;
    g_script_handlers[164] = g_script_handler_constants[160].handler;
    g_script_handlers[165] = g_script_handler_constants[161].handler;
    g_script_handlers[166] = g_script_handler_constants[162].handler;
    g_script_handlers[167] = g_script_handler_constants[163].handler;
    g_script_handlers[168] = g_script_handler_constants[164].handler;
    g_script_handlers[169] = g_script_handler_constants[165].handler;
    g_script_handlers[170] = g_script_handler_constants[166].handler;
    g_script_handlers[171] = g_script_handler_constants[167].handler;
    g_script_handlers[172] = g_script_handler_constants[168].handler;
    g_script_handlers[173] = g_script_handler_constants[169].handler;
    g_script_handlers[174] = g_script_handler_constants[170].handler;
    g_script_handlers[175] = g_script_handler_constants[171].handler;
    g_script_handlers[177] = g_script_handler_constants[172].handler;
    g_script_handlers[178] = g_script_handler_constants[173].handler;
    g_script_handlers[179] = g_script_handler_constants[174].handler;
    g_script_handlers[180] = g_script_handler_constants[175].handler;
    g_script_handlers[181] = g_script_handler_constants[176].handler;
    g_script_handlers[182] = g_script_handler_constants[177].handler;
    g_script_handlers[183] = g_script_handler_constants[178].handler;
    g_script_handlers[184] = g_script_handler_constants[179].handler;
    g_script_handlers[185] = g_script_handler_constants[180].handler;
    g_script_handlers[186] = g_script_handler_constants[181].handler;
    g_script_handlers[187] = g_script_handler_constants[182].handler;
    g_script_handlers[188] = g_script_handler_constants[183].handler;
    g_script_handlers[189] = g_script_handler_constants[184].handler;
    g_script_handlers[190] = g_script_handler_constants[185].handler;
    g_script_handlers[191] = g_script_handler_constants[186].handler;
    g_script_handlers[192] = g_script_handler_constants[187].handler;
    g_script_handlers[193] = g_script_handler_constants[188].handler;
    g_script_handlers[194] = g_script_handler_constants[189].handler;
    g_script_handlers[195] = g_script_handler_constants[190].handler;
    g_script_handlers[196] = g_script_handler_constants[191].handler;
    g_script_handlers[197] = g_script_handler_constants[192].handler;
    g_script_handlers[198] = g_script_handler_constants[193].handler;
    g_script_handlers[199] = g_script_handler_constants[194].handler;
    g_script_handlers[200] = g_script_handler_constants[195].handler;
    g_script_handlers[201] = g_script_handler_constants[196].handler;
    g_script_handlers[202] = g_script_handler_constants[197].handler;
    g_script_handlers[203] = g_script_handler_constants[198].handler;
    g_script_handlers[204] = g_script_handler_constants[199].handler;
    g_script_handlers[205] = g_script_handler_constants[200].handler;
    g_script_handlers[206] = g_script_handler_constants[201].handler;
    g_script_handlers[207] = g_script_handler_constants[202].handler;
    g_script_handlers[208] = g_script_handler_constants[203].handler;
    g_script_handlers[209] = g_script_handler_constants[204].handler;
    g_script_handlers[210] = g_script_handler_constants[205].handler;
    g_script_handlers[211] = g_script_handler_constants[206].handler;
    g_script_handlers[212] = g_script_handler_constants[207].handler;
    g_script_handlers[213] = g_script_handler_constants[208].handler;
    g_script_handlers[214] = g_script_handler_constants[209].handler;
    g_script_handlers[215] = g_script_handler_constants[210].handler;
    g_script_handlers[216] = g_script_handler_constants[211].handler;
    g_script_handlers[217] = g_script_handler_constants[212].handler;
    g_script_handlers[218] = g_script_handler_constants[213].handler;
    g_script_handlers[219] = g_script_handler_constants[214].handler;
    g_script_handlers[220] = g_script_handler_constants[215].handler;
    g_script_handlers[221] = g_script_handler_constants[216].handler;
    g_script_handlers[222] = g_script_handler_constants[217].handler;
    g_script_handlers[223] = g_script_handler_constants[218].handler;
    g_script_handlers[224] = g_script_handler_constants[219].handler;
    g_script_handlers[225] = g_script_handler_constants[220].handler;
    g_script_handlers[226] = g_script_handler_constants[221].handler;
    g_script_handlers[227] = g_script_handler_constants[222].handler;
    g_script_handlers[228] = g_script_handler_constants[223].handler;
    g_script_handlers[229] = g_script_handler_constants[224].handler;
    g_script_handlers[230] = g_script_handler_constants[225].handler;
    g_script_handlers[231] = g_script_handler_constants[226].handler;
    g_script_handlers[232] = g_script_handler_constants[227].handler;
    g_script_handlers[233] = g_script_handler_constants[228].handler;
    g_script_handlers[234] = g_script_handler_constants[229].handler;
    g_script_handlers[235] = g_script_handler_constants[230].handler;
    g_script_handlers[236] = g_script_handler_constants[231].handler;
    g_script_handlers[237] = g_script_handler_constants[232].handler;
    g_script_handlers[238] = g_script_handler_constants[233].handler;
    g_script_handlers[239] = g_script_handler_constants[234].handler;
    g_script_handlers[240] = g_script_handler_constants[235].handler;
    g_script_handlers[241] = g_script_handler_constants[236].handler;
    g_script_handlers[242] = g_script_handler_constants[237].handler;
    g_script_handlers[243] = g_script_handler_constants[238].handler;
    g_script_handlers[244] = g_script_handler_constants[239].handler;
    g_script_handlers[245] = g_script_handler_constants[240].handler;
    g_script_handlers[246] = g_script_handler_constants[241].handler;
    g_script_handlers[247] = g_script_handler_constants[242].handler;
    g_script_handlers[248] = g_script_handler_constants[243].handler;
    g_script_handlers[249] = g_script_handler_constants[244].handler;
    g_script_handlers[250] = g_script_handler_constants[245].handler;
    g_script_handlers[251] = g_script_handler_constants[246].handler;
    g_script_handlers[252] = g_script_handler_constants[247].handler;
}

/**
 * @brief Find an item type's record.
 * @param state Game state holding the item types.
 * @param item_type Item type, 1 to 750.
 * @return The record, or null for an out-of-range type.
 */
static inline ItemCreationCategoryRecord* item_type_record(LibGameState* state, u16 item_type)
{
    u8 valid = item_type > 0 && item_type <= ITEM_TYPE_COUNT;

    if (valid)
    {
        return &state->item_types[item_type - 1];
    }

    return 0;
}

enum
{
    RUNTIME_FLAG_COUNT = 3072,
    GAME_COMMAND_FLAG_BASE = 1900
};

/**
 * @brief Read one packed runtime flag.
 * @param values Runtime values holding the flags.
 * @param bit Flag index; RUNTIME_FLAG_COUNT and above read as clear.
 * @return One when the flag is set, otherwise zero.
 */
static inline u8 read_flag(FieldRuntimeValues* values, s32 bit)
{
    if (bit >= RUNTIME_FLAG_COUNT)
    {
        return 0;
    }

    return (values->flags[bit / 8] & (1 << (bit % 8))) != 0;
}

/**
 * @brief Set or clear one packed runtime flag.
 * @param values Runtime values holding the flags.
 * @param bit Flag index; RUNTIME_FLAG_COUNT and above are ignored.
 * @param value New flag state.
 */
static inline void write_flag(FieldRuntimeValues* values, s32 bit, bool value)
{
    if (bit < RUNTIME_FLAG_COUNT)
    {
        values->flags[bit / 8] = (values->flags[bit / 8] & ~(1 << (bit % 8))) | ((value != 0) << (bit % 8));
    }
}

/**
 * @brief Set, clear and read a game flag, or add or remove items of a type.
 *
 * With bit 31 of first set, the rest of first numbers a flag after the first 1900: a positive second sets it, a
 * negative one clears it. Otherwise second items of type first are added (positive) or removed (negative).
 * @param first Flag number with bit 31 set, or item type.
 * @param second Signed change.
 * @return The flag's state, or the type's inventory count (-1 when an item can't be added).
 */
s32 FieldScript::game_flag_command(u32 first, u32 second)
{
    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    if (first & 0x80000000)
    {
        s32 count = second;
        u32 index = first & 0x7FFFFFFF;

        if (count > 0)
        {
            write_flag(values, index + GAME_COMMAND_FLAG_BASE, true);
        }
        else if (count < 0)
        {
            write_flag(values, index + GAME_COMMAND_FLAG_BASE, false);
        }

        return read_flag(values, index + GAME_COMMAND_FLAG_BASE);
    }

    s32 count = second;

    if (count > 0)
    {
        s16 result;

        for (s32 i = 0; i < count; i++)
        {
            if (!(result = reinterpret_cast<LibGameState*>(g_game_state)->create_item(first, 0, 0, 0, true)))
            {
                break;
            }
        }

        if (result == 0)
        {
            return -1;
        }
    }
    else if (count < 0)
    {
        for (s32 i = 0; i > count; i--)
        {
            reinterpret_cast<LibGameState*>(g_game_state)->remove_unequipped_item(first);
        }
    }

    return item_type_record(g_game_state, first)->inventory_count;
}

/**
 * @brief Find a record in the script resource's sentinel-terminated table.
 * @param key Record key to find, or -1 to return the first record.
 * @return Matching record, or null when the table is absent or the key is missing.
 */
FieldScriptRecord* FieldScript::find_resource_record(s32 key)
{
    FieldScriptRecord* record;
    u32 offset;
    FieldScriptData* data;

    data = static_cast<FieldScriptData*>(script_data);
    offset = data->record_offset;

    if (offset == 0)
    {
        func_115C20(195, D_334D80, 0xA071, 0, 0, 0, 0);
        return 0;
    }

    record = (FieldScriptRecord*)((u8*)data + offset);

    if (key == -1)
    {
        return record;
    }

    if (record->key != -1)
    {
        do
        {
            if (record->key == key)
            {
                return record;
            }

            record++;
        } while (record->key != -1);
    }

    func_115C20(204, D_334D80, 0xA083, key, 0, 0, 0);
    return 0;
}

/**
 * @brief Read a script variable word or a packed runtime flag.
 * @param object Script holding the local variables.
 * @param key Storage kind in the top nibble and index in the low 12 bits, or 0xFFFF for the result.
 * @return Stored word or normalized flag value; zero for an unknown selector.
 */
static inline u32 read_script_value(FieldScript* object, s32 key)
{
    FieldRuntimeValues* values;
    s32 index;

    if (key == SCRIPT_KEY_RESULT)
    {
        return object->result;
    }

    values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    switch (key & SCRIPT_KEY_KIND_MASK)
    {
    case SCRIPT_KEY_LOCAL:
        return object->variables[key & SCRIPT_KEY_INDEX_MASK];
    case SCRIPT_KEY_GLOBAL:
        return values->variables[key & SCRIPT_KEY_INDEX_MASK];
    case SCRIPT_KEY_FLAG:
    case SCRIPT_KEY_FLAG_PAGE_2:
    case SCRIPT_KEY_FLAG_PAGE_3:
        index = (key & 0xFFFF) - SCRIPT_KEY_FLAG;
        return (values->flags[index / 8] & (1 << (index % 8))) != 0;
    case SCRIPT_KEY_TEMPORARY_FLAGS:
        index = key & SCRIPT_KEY_INDEX_MASK;
        return (values->temporary_flags[index / 8] & (1 << (index % 8))) != 0;
    default:
        return 0;
    }
}

/**
 * @brief Test one of the script's packed runtime flags.
 * @param script Field script.
 * @param key Flag number; only its low halfword is used.
 * @return Nonzero when the flag is set.
 */
s32 test_script_flag(FieldScript* script, s32 key)
{
    return read_script_value(script, (u16)key + SCRIPT_KEY_FLAG) != 0;
}

/**
 * @brief Write a script variable word or packed runtime flag.
 * @param key Encoded storage selector and index, or 0xFFFF for the current word.
 * @param value Value to write; packed flags use its truth value.
 */
void FieldScript::write_script_variable(s32 key, u32 value)
{
    FieldRuntimeValues* values;
    s32 index;
    s32 flag;

    if (key == 0xFFFF)
    {
        result = value;
        return;
    }

    values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    switch (key & 0xF000)
    {
    case 0:
        variables[key & 0xFFF] = value;
        break;
    case 0x1000:
        values->variables[key & 0xFFF] = value;
        break;
    case 0x2000:
    case 0x3000:
    case 0x4000:
        index = (key & 0xFFFF) - 0x2000;
        values->flags[index / 8] = (values->flags[index / 8] & ~(1 << (index % 8))) | ((value != 0) << (index % 8));
        break;
    case 0x5000:
        flag = key & 0xFFF;
        values->temporary_flags[flag / 8] = (values->temporary_flags[flag / 8] & ~(1 << (flag % 8))) | ((value != 0) << (flag % 8));
        break;
    }
}

/**
 * @brief Read a script variable word or a packed runtime flag.
 * @param object Script holding the local variables.
 * @param key Storage kind in the top nibble and index in the low 12 bits, or 0xFFFF for the result.
 * @return Stored word or normalized flag value; zero for an unknown selector.
 */
u32 read_script_variable(FieldScript* object, s32 key)
{
    return read_script_value(object, key);
}

FieldKeyedListElement18* func_002492E0(FieldContext38* object, u32 key)
{
    FieldResourceListNode* node = &object->unk4c4;
    FieldResourceListNode* sentinel = node;

    for (;;)
    {
        node = node->next;

        if (sentinel == node)
        {
            break;
        }

        if (key == ((FieldKeyedListElement18*)node)->unk18)
        {
            return (FieldKeyedListElement18*)node;
        }
    }

    return 0;
}

/**
 * @brief Reset the script to new data: release its resource slot and windows, take the data and load its
 *        resource slot, and unless kept, clear the script state.
 * @param data Script data; its second word is the offset of its resource data, zero for none.
 * @param keep_state Nonzero keeps the instruction index, the delay and the stack.
 */
void FieldScript::load_script(void* data, s32 keep_state)
{
    if (static_cast<s32>(resource_slot) > 0)
    {
        lib_release_resource_slot(g_field_runtime, resource_slot);
        resource_slot = 0;
    }

    release_attachments(this);
    release_nodes();
    script_data = 0;
    halted = false;
    locked_messages = false;

    if (data)
    {
        script_data = data;

        if (script_data && static_cast<s32>(resource_slot) <= 0)
        {
            u32 offset = static_cast<FieldScriptData*>(script_data)->resource_offset;

            if (offset)
            {
                resource_slot = func_00460B50(g_field_runtime, static_cast<u8*>(script_data) + offset);
            }
        }
    }

    if (!keep_state)
    {
        delay = 0;
        stack_depth = 0;
        instruction_index = 0;
        event_active = false;
        active_packet = 0;
    }
}

void func_00249490(FieldByteTargets548* object, u8 value)
{
    for (s32 i = 0; i < 16; i++)
    {
        FieldByteTargetCD* target = object->targets[i];

        if (target != 0)
        {
            target->unkcd = value;
        }
    }

    FieldByteTargetCD* target = object->targets[16];

    if (target != 0)
    {
        target->unkcd = value;
    }
}

/**
 * @brief Destroy the script's attachments and its special attachment.
 */
void FieldScript::destroy_attachments()
{
    release_attachments(this);
}

/** @brief Destroy the attachments and the listed objects. */
FieldScript::~FieldScript()
{
    release_attachments(this);
    release_nodes();
}

/**
 * @brief Run the script's commands until one waits or a delay is running, then copy its variables to the message
 * arguments and update the node list.
 */
void FieldScript::update()
{
    if (script_data && can_run_scripts())
    {
        for (;;)
        {
            if (delay > 0.0f)
            {
                delay -= current_scale();
                break;
            }

            halted = false;
            current = reinterpret_cast<const u32*>(static_cast<u8*>(script_data) + instruction_index * 4 + 0x20);
            u32 word = *current++;

            if ((this->*g_script_handlers[word >> 8])(word & 0xFF))
            {
                instruction_index++;
                instruction_index += (u8)word;
            }
        }

        for (s32 i = 0; i < 32; i++)
        {
            set_message_argument(i, variables[i]);
        }
    }

    update_nodes();
}
