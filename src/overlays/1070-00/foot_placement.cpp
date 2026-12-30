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
#include "overlays/1067-00/light_actor.h"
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
#include "overlays/1067-00/menu_resources.h"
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
 * @brief Test a flag of the actor's current motion step.
 * @param actor Actor to test.
 * @param mask STEP_ flags.
 * @return Whether the actor has a step with any of the flags.
 */
static inline bool motion_step_flag(const FieldCharacterActor* actor, u16 mask)
{
    const FieldMotionStep* step = actor->motion_step;
    return step ? (step->flags & mask) != 0 : 0;
}

/**
 * @brief Track whether the foot has lifted off or landed, then either probe the ground under it and keep the planted
 * point, or hold the foot and toe where they were while the step marker's channel says the foot is down.
 * @param probe_ground Nonzero to probe the ground under the foot; zero to follow the step marker.
 * @return One when the foot was pulled up onto a slope, otherwise zero.
 */
s32 FieldFootPlacement::update(s32 probe_ground)
{
    if (actor->scene == 0 || foot == 0)
    {
        return 0;
    }

    float scene_offset_y = 0.0f;
    FieldCameraShake* shake = static_cast<FieldCameraShake*>(
        find_attached_object(g_field_context_ref->context->script, CAMERA_SHAKE_KEY));

    if (shake)
    {
        scene_offset_y = shake->scene_offset_y;
    }

    if (!foot->matrix_ready)
    {
        foot->update_transform_matrix();
    }

    field_transform_position(foot, &foot_position);
    foot_position.y += step_distance - scene_offset_y;

    if (!(actor->position.y - 10.0f + height_offset <= foot_position.y))
    {
        if (just_lifted && lifted)
        {
            just_lifted = 0;
        }

        if (landed)
        {
            if (lift_hold <= 0.0f)
            {
                just_landed = landed = 0;
                land_hold = 0.0f;

                if (!just_lifted && !lifted)
                {
                    just_lifted = lifted = 1;
                    lift_hold = 4.0f;
                }
            }
            else
            {
                lift_hold -= 1.0f;
            }
        }
    }
    else
    {
        if (just_landed && landed)
        {
            just_landed = 0;
        }

        if (lifted)
        {
            if (land_hold <= 0.0f)
            {
                just_lifted = lifted = 0;
                lift_hold = 0.0f;

                if (!just_landed && !landed)
                {
                    just_landed = landed = 1;
                    land_hold = 4.0f;
                }
            }
            else
            {
                land_hold -= 1.0f;
            }
        }
    }

    if (probe_ground)
    {
        holding_step = 0;
        FieldVec4B probe = FieldVec4A(foot_position.x, ground_height, foot_position.z, 1.0f);
        FieldLoader* scene = g_field_context_ref->context->loader;
        g_shape_test_mask = actor->actor_kind == ACTOR_KIND_PLAYER ? SHAPE_MASK_PLAYER : SHAPE_MASK_NON_PLAYER;
        g_second_shape_test_mask = SHAPE_MASK_ALL;
        ground_height = scene->nearest_ground_height(reinterpret_cast<const FieldVec4A*>(&probe));

        if (motion_step_flag(actor, STEP_MOVES) && actor->slope < -0.3f && ground_height < foot_position.y - 8.0f)
        {
            probe.y -= step_distance - 2.0f;
            lib_solve_ik_chain(foot, reinterpret_cast<const LibVector4*>(&probe), 2, 5, 0, 0.4f);
            return 1;
        }

        probe.set(foot_position);
        probe.y -= step_distance;
        planted_point_valid = 1;
        planted_point = probe;
        unk20 = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
    }
    else
    {
        just_lifted = just_landed = 0;
        lifted = landed = 1;
        ground_height = 0.0f;
        bool release = 1;
        FieldMotionList* motion = actor->motion_list;
        FieldMotionNode* node;
        LibAnimation* animation;

        if (motion && step && (node = motion->current) && (animation = node->animation))
        {
            if (channel_key != node->key || !holding_step)
            {
                channel_key = node->key;
                channel = lib_animation_find_channel(animation, step, LIB_ANIMATION_KIND_SWITCH, 0);
            }

            if (channel)
            {
                float length = node->animation->length;
                float time = node->frame;
                float weight;
                float cycles = (s32)(time / length);
                channel->evaluate(time - cycles * length, &weight);

                if (weight != 0.0f)
                {
                    if (!holding_step)
                    {
                        holding_step = 1;
                        field_transform_position(foot, &foot_target);
                        field_transform_position(toe, &toe_target);
                    }

                    lib_solve_ik_chain(foot, reinterpret_cast<const LibVector4*>(&foot_target), 2, 2, 0, 0.5f);
                    lib_solve_ik_chain(toe, reinterpret_cast<const LibVector4*>(&toe_target), 2, 2, 0, 0.5f);
                    release = 0;
                }
            }
        }

        if (release)
        {
            holding_step = 0;
        }
    }

    return 0;
}

/**
 * @brief Measure the vector's xyz length.
 * @param v Displacement vector.
 * @return Length of the xyz components.
 */
static inline float field_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Find the actor's foot, toe and step-marker transforms and measure the foot's distance to the marker.
 * @param owner Actor whose transforms to find.
 * @param foot_name Foot transform's name.
 * @param toe_name Toe transform's name.
 * @param step_name Step marker's name.
 */
FieldFootPlacement::FieldFootPlacement(FieldCharacterActor* owner, const char* foot_name, const char* toe_name,
                                       const char* step_name)
{
    reset_targets();
    actor = owner;
    LibEntryManager* entries = actor->scene;
    foot = static_cast<LibTransform*>(lib_find_named_entry(entries, foot_name));
    toe = static_cast<LibTransform*>(lib_find_named_entry(entries, toe_name));
    step = static_cast<LibTransform*>(lib_find_named_entry(entries, step_name));

    if (!step || !foot || !toe)
    {
        step_distance = 0.0f;
    }
    else
    {
        lib_invalidate_transform_chain(foot);

        if (!foot->matrix_ready)
        {
            foot->update_transform_matrix();
        }

        FieldVec4B from;
        field_transform_position(foot, &from);
        lib_invalidate_transform_chain(step);

        if (!step->matrix_ready)
        {
            step->update_transform_matrix();
        }

        FieldVec4B offset;
        field_transform_position(step, &offset);
        offset -= from;
        step_distance = field_length(offset);
    }

    unk90 = ground_height = actor->ground_height;
    unka8 = 0;
    just_lifted = 0;
    lifted = 1;
    just_landed = 0;
    landed = 1;
    holding_step = 0;
    channel_key = -1;
    channel = 0;
    lift_hold = 0.0f;
    land_hold = 0.0f;
    height_offset = 0.0f;
}
