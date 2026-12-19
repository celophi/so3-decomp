#include "include_asm.h"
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

FieldFollowMotion::~FieldFollowMotion()
{
}

/** @brief Start moving along the track and stop following the object. */
void FieldFollowMotion::start_interpolation()
{
    FieldTransformMotion::start_interpolation();
    motion_flags &= ~CAMERA_FOLLOWING_TARGET;
}

/**
 * @brief Follow a new transform; unless flag 8 is set, also save the position and the followed object's key.
 * @param source Transform to follow, or null.
 * @param flags Update options.
 */
void FieldFollowMotion::follow_transform(void* source, u32 flags)
{
    FieldTransformMotion::follow_transform(source, flags);

    if (!(flags & 8))
    {
        *reinterpret_cast<FieldLocalQword*>(&saved_position) = *reinterpret_cast<const FieldLocalQword*>(&current_position);

        if (motion_flags & CAMERA_FOLLOWING_TARGET)
        {
            saved_key = followed_key;
        }
        else
        {
            saved_key = -1;
        }
    }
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
    interpolating = 0;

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

    FieldObject* found = static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_object_by_id(key, 2);

    if (found != 0)
    {
        followed_key = key;
        set_target(found, option);
    }
}

/**
 * @brief FieldFollowMotion's height target handler: stop following the object and ease the target height to a value.
 * @param object Follow motion.
 * @param target Height to reach.
 * @param duration Frames the change takes.
 */
void set_focus_height_target(u8* object, float target, float duration)
{
    FieldFollowMotion* motion = reinterpret_cast<FieldFollowMotion*>(object);
    motion->height_rate = target - motion->target_position.y;
    float zero = 0.0f;
    if (duration != zero) motion->height_rate = motion->height_rate / duration;
    motion->height_end = target;
    motion->height_time = duration;
    motion->motion_flags = (motion->motion_flags & ~CAMERA_FOLLOWING_TARGET) | CAMERA_HEIGHT_EASING;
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
    func_00433730(&matrix, offset, &rotated);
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

    if ((u8)static_cast<FieldCamera*>(g_field_context_ref->context->camera)->mode == 3)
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

/** @brief Ease the height, follow the object, update the base motion, then move the attached transform there. */
void FieldFollowMotion::update_motion()
{
    if (!field_list_window_open(g_field_context_ref) && attached_transform && !unk81_2)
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
