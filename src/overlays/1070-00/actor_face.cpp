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
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/animated_actor.h"

/**
 * @brief Pick the mouth's cell from its row and shape and show it: one kind flaps between two cells
 * while a shape is set, another steps toward the shape a few frames at a time and back.
 */
void FieldMouthCells::apply_mouth_cell()
{
    if (channel == 0)
    {
        return;
    }

    u8 cell;

    if (mode == FACE_CHANNEL_MOUTH_FLAP)
    {
        if (shape > 0)
        {
            cell = (g_field_context_ref->context->update_count & 0x1F) / 16;
        }
        else
        {
            cell = 0;
        }
    }
    else
    {
        s8 columns;
        u8 column;

        switch (mode)
        {
        case FACE_CHANNEL_MOUTH_4_SHAPES:
            column = shape;

            if (column >= 4)
            {
                column = 3;
            }

            columns = 4;
            break;

        case FACE_CHANNEL_MOUTH_5_SHAPES:
            column = shape;
            columns = 5;
            break;

        case FACE_CHANNEL_MOUTH_STEPPED:
            if ((shape == 0 && stage == 0) || shown_shape != shape)
            {
                holding = 0;
                timer = 0.0f;
            }

            if (timer > 0.0f)
            {
                timer -= g_frame_ticks;
                column = stage;
            }
            else
            {
                timer = 0.0f;

                if (shape == 0)
                {
                    holding = 0;

                    if (stage > 0)
                    {
                        stage--;
                    }

                    timer = 4.0f;
                    shown_shape = 0;
                }
                else if (holding && shown_shape == shape)
                {
                    stage--;
                    s8 last = 1;

                    if (close_fully)
                    {
                        last = 0;
                    }

                    if (stage <= last)
                    {
                        holding = 0;
                        close_fully = (field_random() & 1) != 0;
                    }

                    timer = 4.0f;
                }
                else
                {
                    shown_shape = shape;
                    stage++;
                    s8 limit = 3;

                    if (shape == 1 || shape == 2)
                    {
                        limit = 2;
                    }

                    if (stage >= limit)
                    {
                        stage = limit;
                        timer = 6.0f;
                        holding = 1;
                    }
                }

                column = stage;
            }

            columns = 4;
            break;
        }

        cell = column + columns * row;
    }

    channel->frame = cell;
}

/** @brief Step the fade, then release the latch once the target's weight is zero or less. */
void FieldLatchedMorphFade::update()
{
    step_fade();

    if (latched && target->weight <= 0.0f)
    {
        latched = 0;
    }
}

/**
 * @brief Start fading toward a weight unless a fade is latched and the target's weight is still positive.
 * @param goal_weight Weight to reach.
 * @param frames Frames to take, or zero to set the weight at once.
 */
void FieldLatchedMorphFade::start(float goal_weight, float frames)
{
    if (latched || g_frame_ticks == 0.0f || target->weight <= 0.0f)
    {
        latched = 1;
        begin_fade(goal_weight, frames);
    }
}

/** @brief Step the fade by a frame and apply the weight while it is positive. */
void FieldMorphFade::update()
{
    step_fade();
}

/**
 * @brief Start fading toward a weight; does nothing while the game is paused.
 * @param goal_weight Weight to reach.
 * @param frames Frames to take, or zero to set the weight at once.
 */
void FieldMorphFade::start(float goal_weight, float frames)
{
    begin_fade(goal_weight, frames);
}
