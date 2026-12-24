#include "include_asm.h"
#include "overlays/1070-00/text_002D55D0.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/lib/vector.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/glow_effects.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/heap_probe.h"
#include "main/utility.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/curve_tracks.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/tracks.h"
#include "clamp.h"
#include "overlays/1067-00/fountain_effect.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/hit_effects.h"
#include "overlays/1067-00/target_shapes.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/script_message_window.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/1067-00/list_window.h"
#include "overlays/1067-00/vector_curve.h"
#include "overlays/1070-00/text_002E55F0.h"
#include "overlays/1070-00/text_002649B0.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/1067-00/text_transform.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/lib/animation.h"
#include "main/sound.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/lib/panel.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_windows.h"
#include "overlays/lib/color_fade.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/cequip/cequip.h"
#include "overlays/cstatus/text.h"
#include "overlays/cskill/text.h"
#include "overlays/citem/citem.h"
#include "overlays/cconfig/config_controller.h"
#include "overlays/cmc/cmc.h"
#include "overlays/ctactics/ctactics.h"
#include "overlays/cshop/cshop.h"
#include "overlays/citemcreation/item_creation_state.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/text_marker.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/lib/model_entries.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/tooltip_frame.h"
#include "gs.h"
#include "overlays/1067-00/status_damage.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "overlays/lib/depth_of_field.h"
#include "main/sound_set.h"
#include "overlays/1067-00/row_containers.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/1067-00/music_loader.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/field_sounds.h"
#include "sdk/main/libkernl_00121940.h"

s32 func_002E5260(FieldConditionalFloat14* object)
{
    if ((object->unk5f4 & 1) != 0)
    {
        object->unk14 = 1.0f;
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_message_window", func_002E5310);

extern FieldContextRef* D_001B64B0;

void func_001E30E0(void* object, float value, s32 first, s32 second);

/**
 * @brief Refresh the shared context's object at offset 0x44.
 * @return One after the update call.
 */
s32 func_002E55F0(void)
{
    func_001E30E0(*(void**)((u8*)D_001B64B0->context + 0x44), 0.0f, 8, 2);
    return 1;
}
