#include "include_asm.h"
#include "overlays/1067-00/movie_player.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/script_list_window.h"
#include "overlays/1067-00/retained_resource_loader.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/height_map_object.h"
#include "main/resident_data.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/animation_channels.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "main/main.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/actor_commands.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/light_random.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/release_rings.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/transform_vu0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_map.h"
#include "overlays/lib/lod_controller.h"
#include "overlays/1067-00/record_selection.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/lib/palette_blend_channel.h"
#include "overlays/1067-00/script_inventor_commands.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/script_flow_commands.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/field_script.h"
#include "main/input.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "ee.h"
#include "overlays/lib/renderer.h"
#include "main/sound_stream.h"
#include "overlays/lib/save_data.h"
#include "main/entry_table.h"
#include "overlays/lib/movie_player.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/actor_base.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/animated_actor.h"

/** @brief Scroll the coordinates, then pulse the colour over a 200-tick cycle and the glow if there is one. */
void FieldColorPulseEffect::update()
{
    scroll_y += 0.000625f * field_ticks();

    if (scroll_y >= 1.0f)
    {
        scroll_y = 0.0f;
    }

    model->uv_offsets[3] = scroll_y;
    scroll_w += 0.00125f * field_ticks();

    if (scroll_w >= 1.0f)
    {
        scroll_w = 0.0f;
    }

    model->uv_offsets[5] = scroll_w;
    timer += field_ticks();

    if (timer >= 200.0f)
    {
        timer = 0.0f;
    }

    FieldVec4A colour(1.0f, 1.0f, 1.0f, 1.0f);

    if (timer < 35.0f)
    {
        colour.x += 0.4f * (timer / 35.0f);
        colour.y += 0.1f * (timer / 35.0f);
    }
    else
    {
        float fade = 165.0f - (timer - 35.0f);
        colour.x += 0.4f * (fade / 165.0f);
        colour.y += 0.1f * (fade / 165.0f);
    }

    LibModel* pulsed = model;
    reinterpret_cast<FieldVec4A&>(pulsed->color_modulation) = colour;
    vu0_multiply_xyzw(&pulsed->combined_color_factor, &pulsed->base_color_factor, &pulsed->color_modulation);

    if (glow)
    {
        float strength;

        if (timer < 65.0f)
        {
            strength = 0.35f * (timer / 65.0f);
        }
        else
        {
            strength = 0.35f * ((135.0f - (timer - 65.0f)) / 135.0f);
        }

        glow->blend = strength;
    }
}

/** @brief Scroll both offsets a 64-unit cycle per second and apply them to the targets. */
void FieldScrollPairEffect::update()
{
    u += 1.0666667f * g_frame_ticks;

    if (u >= 64.0f)
    {
        u = 0.0f;
    }

    v -= 1.0666667f * g_frame_ticks;

    if (v <= -64.0f)
    {
        v = 0.0f;
    }

    targets[0]->x_offset = u;
    targets[1]->y_offset = v;
    targets[2]->x_offset = u;
    targets[3]->y_offset = v;
}

/** @brief Advance the offset, wrapping it at 128, and apply it to the target. */
void FieldScrollEffect::update()
{
    offset += speed * g_frame_ticks;

    if (offset >= 128.0f)
    {
        offset = 0.0f;
    }

    target->x_offset = offset;
}
