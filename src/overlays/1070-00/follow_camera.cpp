#include "include_asm.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/grid_emitter.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/menu_resources.h"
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
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/track_actor.h"
#include "types.h"

/** @brief Start moving along the track and stop following the object. */
void FieldFollowMotion::start_track()
{
    FieldTransformMotion::start_track();
    motion_flags &= ~CAMERA_FOLLOWING_TARGET;
}

/** @brief Reset the base motion, then reselect entry zero. */
void FieldFollowMotion::reset_motion()
{
    FieldTransformMotion::reset_motion();
    select_target(0, 1);
}

/** @brief Return to the saved position and reselect the saved object, if any. */
void FieldFollowMotion::restore_saved_position()
{
    reinterpret_cast<FieldLocalQword&>(current_position) = reinterpret_cast<FieldLocalQword&>(saved_position);
    reinterpret_cast<FieldLocalQword&>(target_position) = reinterpret_cast<FieldLocalQword&>(saved_position);
    s32 next = saved_key;

    if (next >= 0)
    {
        followed_key = next;
        select_target(followed_key, 1);
        motion_flags |= CAMERA_FOLLOWING_TARGET;
    }
}

/** @brief Save the position and, while following, the followed object's key. */
void FieldFollowMotion::save_position()
{
    reinterpret_cast<FieldLocalQword&>(saved_position) = reinterpret_cast<FieldLocalQword&>(current_position);

    if (motion_flags & CAMERA_FOLLOWING_TARGET)
    {
        saved_key = followed_key;
    }
    else
    {
        saved_key = -1;
    }
}

/**
 * @brief Stop following an object that is going away.
 * @param target Object being released; nothing changes unless it is the followed one.
 */
void FieldFollowMotion::release_target(void* target)
{
    if ((motion_flags & CAMERA_FOLLOWING_TARGET) && followed_actor == target)
    {
        followed_actor = 0;
    }
}

/**
 * @brief Report whether the motion is busy.
 * @return True while moving along the track, while the height eases, or while the position is short of its target.
 */
bool FieldFollowMotion::is_busy() const
{
    if (FieldTransformMotion::is_busy()) return true;
    if (motion_flags & CAMERA_HEIGHT_EASING) return true;
    return moving;
}

/**
 * @brief Store the followed object and update the following flag; a new object is moved to at once.
 * @param target Object to follow, or null.
 * @param option Passed to move_to_target.
 */
void FieldFollowMotion::set_target(void* target, u32 option)
{
    followed_actor = static_cast<FieldActor*>(target);
    on_track = 0;

    if (target == 0)
    {
        motion_flags &= ~CAMERA_FOLLOWING_TARGET;
        followed_key = -1;
    }
    else
    {
        motion_flags |= CAMERA_FOLLOWING_TARGET;
        move_to_target(option);
    }
}

/**
 * @brief Select a listed object by key, or clear the selection for key -1.
 * @param key Object key, or -1.
 * @param option Option passed to set_target.
 */
void FieldFollowMotion::select_target(s32 key, u32 option)
{
    if (key == -1)
    {
        set_target(0, 0);
        return;
    }

    FieldObject* found = g_field_context_ref->context->object_manager->find_object_by_id(key, FIELD_TYPE_ACTOR);

    if (found == 0)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_CAMERA_TARGET_NOT_FOUND, key, 0);
        return;
    }

    followed_key = key;
    set_target(found, option);
}

/**
 * @brief Stop following the object and ease the target height to a value.
 * @param target Height to reach.
 * @param duration Frames the change takes.
 */
void FieldFollowMotion::set_height_target(float target, float duration)
{
    height_rate = target - target_position.y;
    float zero = 0.0f;
    if (duration != zero) height_rate = height_rate / duration;
    height_end = target;
    height_time = duration;
    motion_flags = (motion_flags & ~CAMERA_FOLLOWING_TARGET) | CAMERA_HEIGHT_EASING;
}

/**
 * @brief Add the follower's offset, rotated by the target's orientation, to a position.
 * @param offset Offset to rotate.
 * @param target Followed object.
 * @param position Position to move.
 */
static inline void field_add_target_offset(const void* offset, FieldActor* target, FieldVec4B* position)
{
    LibMatrix44Value matrix;
    FieldVec4B rotated;

    vu0_start_microprogram_720_vf5(&target->rotation);
    matrix_row_vector(matrix, 3).x = 0.0f;
    matrix_row_vector(matrix, 3).y = 0.0f;
    matrix_row_vector(matrix, 3).z = 0.0f;
    matrix_row_vector(matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&matrix);
    lib_transform_vector(&matrix, offset, &rotated);
    *position += rotated;
}

/**
 * @brief Add the follower's offset, rotated by the followed object's orientation, to a position.
 * @param target Followed object.
 * @param position Position to move.
 */
void FieldFollowMotion::add_rotated_offset(FieldActor* target, FieldVec4B* position)
{
    field_add_target_offset(&target_offset, target, position);
}

/**
 * @brief Read the target's position: its transform's translation when it has a model, otherwise its stored position.
 * @param target Followed object.
 * @param position Receives the position.
 */
static inline void field_target_position(FieldActor* target, FieldVec4B* position)
{
    if (target->has_parent())
    {
        LibTransform* transform = static_cast<LibTransform*>(target->transform);

        if (transform)
        {
            if (!transform->matrix_ready)
            {
                transform->update_transform_matrix();
            }

            position->x = transform->base_transform.m[0][3];
            position->y = transform->base_transform.m[1][3];
            position->z = transform->base_transform.m[2][3];
            position->w = 1.0f;
        }
        else
        {
            position->set(target->position);
        }
    }
    else
    {
        position->set(target->position);
    }
}

/**
 * @brief Read the followed object's position.
 * @param target Followed object.
 * @param position Receives the position.
 */
void FieldFollowMotion::get_followed_position(FieldActor* target, FieldVec4B* position)
{
    if (target)
    {
        field_target_position(target, position);
    }
}

/**
 * @brief Target the followed object's position (lowered for characters), or its offset point in camera mode 3.
 * @param snap Nonzero to also jump there at once.
 */
void FieldFollowMotion::move_to_target(u32 snap)
{
    FieldVec4B position;
    FieldActor* target = followed_actor;

    if (target)
    {
        field_target_position(target, &position);
    }

    if ((u8)g_field_context_ref->context->camera->mode == CAMERA_MODE_BEHIND_TARGET)
    {
        field_add_target_offset(&target_offset, followed_actor, &position);
    }
    else if (followed_actor->type_flags & FIELD_TYPE_CHARACTER)
    {
        float height = followed_actor->height;
        position.y -= 0.8f * height;
    }

    // TODO: The game builds this difference and never reads it; it may be left over from a removed distance check.
    FieldVec4B difference;
    difference = reinterpret_cast<const FieldVec4B&>(target_position) - position;
    reinterpret_cast<FieldVec4B&>(target_position) = position;

    if (snap)
    {
        current_position = target_position;
    }
}

/**
 * @brief Measure the vector's xyz length.
 * @param v Vector to measure.
 * @return Length of the xyz components.
 */
static inline float field_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/** @brief Ease the height, follow the object, update the base motion, then move the attached transform there. */
void FieldFollowMotion::update_motion()
{
    if (!field_event_skip_prompt_open(g_field_context_ref) && attached_transform)
    {
        if (motion_flags & CAMERA_HEIGHT_EASING)
        {
            height_time -= field_frame_ticks();

            if (height_time <= 0.0f)
            {
                target_position.y = height_end;
                motion_flags &= ~CAMERA_HEIGHT_EASING;
            }
            else
            {
                target_position.y += height_rate * field_frame_ticks();
            }
        }

        if ((motion_flags & CAMERA_FOLLOWING_TARGET) && followed_actor)
        {
            move_to_target(0);
        }

        FieldTransformMotion::update_motion();
        FieldVec4B difference;
        difference = reinterpret_cast<const FieldVec4B&>(target_position) - reinterpret_cast<const FieldVec4B&>(current_position);

        if (field_length(difference) > 0.0f)
        {
            moving = true;
        }
        else
        {
            moving = false;
        }

        if (g_field_context_ref->context->loader->current_object && attached_transform)
        {
            FieldVec4B position = reinterpret_cast<const FieldVec4B&>(current_position) + reinterpret_cast<const FieldVec4B&>(sway_offset);
            attached_transform->set_translation_vector(reinterpret_cast<const LibVector4*>(&position));
        }
    }
}
