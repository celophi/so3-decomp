#include "include_asm.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1067-00/shape_channel.h"
#include "types.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/bounds_sphere_vu0.h"
#include "vu0.h"
#include "overlays/1067-00/field_duration.h"
#include "main/resident_data.h"
#include "overlays/1067-00/menu_windows.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_save.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/string_label.h"
#include "overlays/1067-00/grid_marker.h"
#include "main/system.h"
#include "main/object.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/text_marker.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/lib/message_window_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "main/sound.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/experience_table.h"
#include "overlays/1067-00/hp_mp_gauge.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/1067-00/selection_widgets.h"
#include "overlays/lib/character.h"
#include "overlays/lib/marker.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/menu_controller.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/1067-00/map_object.h"
#include "overlays/1067-00/release_rings.h"
#include "main/release_queue.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/lib/palette_blend_channel.h"
#include "angle.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/1067-00/shadow_object.h"
#include "ee.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/track_actor.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/field_light.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "clamp.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/transform_list.h"
#include "main/decode.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/lib/glow.h"
#include "overlays/lib/color_fade.h"
#include "main/entry_table.h"
#include "main/utility.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/tooltip_frame.h"
#include "gs.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "main/heap.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/door_state.h"

extern void* D_001B6620;

void func_121E80(void* owner, void* object);

/** Minimal observed prefix containing the eight cleared word slots. */
struct FieldWordReset30
{
    u8 unk00[0x14];
    u32 unk14;
    u32 unk18;
    u32 unk1c;
    u32 unk20;
    u32 unk24;
    u32 unk28;
    u32 unk2c;
    u32 unk30;
};

/** @brief Destroy the inherited input node. */
FieldInputState::~FieldInputState()
{
}

s32 func_001E7480(void* object)
{
    return 0;
}

void func_001E7490(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

/**
 * @brief Read the pressure of one pad button.
 * @param object Unused.
 * @param slot Pad slot.
 * @param button Single button bit.
 * @return The button's pressure, 0 for no button or an unpressurised one, or -1 when the pad is not analog.
 */
s32 read_button_pressure(void* object, s32 slot, u32 button)
{
    u8 pressures[12];

    if (!button)
    {
        return 0;
    }

    if (!resident_pad_get_pressures(g_input_system, slot, pressures, 0, 11))
    {
        return -1;
    }

    switch (button)
    {
    case 0x20:
        return pressures[0];
    case 0x80:
        return pressures[1];
    case 0x10:
        return pressures[2];
    case 0x40:
        return pressures[3];
    case 0x1000:
        return pressures[4];
    case 0x2000:
        return pressures[5];
    case 0x4000:
        return pressures[6];
    case 0x8000:
        return pressures[7];
    case 0x400:
        return pressures[8];
    case 0x800:
        return pressures[9];
    case 0x100:
        return pressures[10];
    case 0x200:
        return pressures[11];
    }

    return 0;
}

void func_001E7600(void* object, s32 value)
{
    FieldWordReset30* state = (FieldWordReset30*)object;

    state->unk14 = 0;
    state->unk18 = 0;
    state->unk1c = 0;
    state->unk20 = 0;
    state->unk24 = 0;
    state->unk28 = 0;
    state->unk2c = 0;
    state->unk30 = 0;
}

/** @brief Read both pads' button masks and the first pad's sticks, then clear the latched presses. */
void FieldInputState::update()
{
    if (0.0f == g_frame_ticks)
    {
        held[0] = 0;
        held[1] = 0;
        held_since_clear[0] = 0;
        held_since_clear[1] = 0;
        pressed[0] = 0;
        pressed[1] = 0;
        repeated[0] = 0;
        repeated[1] = 0;
    }
    else
    {
        held[0] = resident_pad_get_held(g_input_system, 0);
        held_since_clear[0] = resident_pad_get_held_since_clear(g_input_system, 0);
        pressed[0] = resident_pad_get_pressed(g_input_system, 0);
        repeated[0] = resident_pad_get_repeated(g_input_system, 0);
    }

    held[1] = resident_pad_get_held(g_input_system, 1);
    held_since_clear[1] = resident_pad_get_held_since_clear(g_input_system, 1);
    pressed[1] = resident_pad_get_pressed(g_input_system, 1);
    repeated[1] = resident_pad_get_repeated(g_input_system, 1);
    resident_pad_get_sticks(g_input_system, 0, &right_x, &right_y, &left_x, &left_y);
    g_field_runtime->read_pads();
    resident_pad_clear_latched(g_input_system, 0);
    resident_pad_clear_latched(g_input_system, 1);
}
