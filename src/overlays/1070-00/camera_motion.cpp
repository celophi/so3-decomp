#include "include_asm.h"
#include "overlays/1067-00/input_state.h"
#include "main/input.h"
#include "overlays/lib/render_channels.h"
#include "main/resident_data.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/lib/heap_probe.h"
#include "vu0.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/script_object.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/look_at_transform.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/save_data.h"
#include "angle.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/menu_windows.h"
#include "types.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_save.h"
#include "overlays/1067-00/field_duration.h"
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
#include "overlays/1067-00/field_object.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/light_list.h"
#include "main/decode.h"
#include "main/heap.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/camera_commands.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/resource_channel.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/quaternion_inlines.h"
#include "main/entry_table.h"
#include "main/utility.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/1067-00/field_delta.h"
#include "clamp.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/lib/counted_list.h"

extern const char g_camera_character_cpp_name[];

/**
 * @brief Build the unit quaternion for a rotation about an axis.
 * @param quaternion Receives the quaternion.
 * @param axis Axis in x, y and z, angle in radians in w.
 */
static inline void quaternion_from_axis_angle(FieldVec4B* quaternion, const FieldVec4B& axis)
{
    const LibVector4* axis_angle = reinterpret_cast<const LibVector4*>(&axis);
    lib_quaternion_from_axis_angle(quaternion, axis_angle);
}

/**
 * @brief Copy a FieldVec4B into a FieldVec4A.
 * @param destination Vector receiving the copy.
 * @param source Vector to copy.
 */
static inline void field_store_vector(FieldVec4A& destination, const FieldVec4B& source)
{
    destination = reinterpret_cast<const FieldVec4A&>(source);
}

/**
 * @brief Create the motion's zoom curve unless it already has one.
 * @param motion Camera motion.
 * @return True when the motion has the curve, false when it could not be allocated.
 */
static inline bool create_eased_value(FieldCameraMotion* motion)
{
    if (!motion->zoom_curve)
    {
        motion->zoom_curve = new (763, g_camera_character_cpp_name) FieldEasedValue;

        if (!motion->zoom_curve)
        {
            return false;
        }
    }

    return true;
}

/**
 * @brief Add a point's first three components to an offset.
 * @param offset Offset, whose fourth component the sum keeps.
 * @param point Point to add.
 * @return The sum.
 */
static inline FieldVec4B field_offset_point(const FieldVec4A& offset, const FieldVec4B& point)
{
    FieldVec4B result(offset);
    result.x += point.x;
    result.y += point.y;
    result.z += point.z;
    return result;
}

#define FIELD_USE_SAVED_FLOAT_TARGET 3.402823466e38f

/** @brief Reset the base motion, then the scale and the motion flags. */
void FieldCameraMotion::reset_motion()
{
    FieldTransformMotion::reset_motion();
    motion_flags = 0;
    swaying = 0;
    zoom = 1.0f;
    zoom_goal = 1.0f;
    saved_zoom = 1.0f;
}

/**
 * @brief Create the motion's zoom curve unless it already has one.
 * @return One when the motion has the curve, zero when it could not be allocated.
 */
s32 FieldCameraMotion::create_zoom_curve()
{
    if (!zoom_curve)
    {
        zoom_curve = new (763, g_camera_character_cpp_name) FieldEasedValue;

        if (!zoom_curve)
        {
            return 0;
        }
    }

    return 1;
}

/**
 * @brief Delete the motion's zoom curve and clear its ready flag.
 */
void FieldCameraMotion::delete_zoom_curve()
{
    delete zoom_curve;
    zoom_curve = 0;
    zoom_curve_ready = 0;
}

/**
 * @brief Ease the camera's near fog from its current value to a target.
 * @param target Near fog fraction to reach.
 * @param duration Time the change takes; zero or less jumps there on the next update.
 */
void FieldCameraMotion::set_fog_target(float target, float duration)
{
    near_fog = static_cast<LibCamera*>(attached_transform)->near_fog_fraction;
    near_fog_end = target;
    near_fog_time = duration;

    if (duration > 0.0f)
    {
        near_fog_rate = (near_fog_end - near_fog) / near_fog_time;
    }
    else
    {
        near_fog_rate = near_fog_end - near_fog;
    }

    motion_flags |= CAMERA_FOG_EASING;
}

/**
 * @brief Start the camera motion's screen offset, or with a zero x stop it and clear the offsets and velocities.
 * @param motion Camera motion to update.
 * @param x Horizontal offset; zero stops the offset.
 * @param y Vertical offset.
 */
void start_screen_offset(FieldCameraMotion* motion, float x, float y)
{
    if (x == 0.0f)
    {
        motion->swaying = 0;
        motion->sway_offset = FieldVec4A(0.0f);
        FieldCamera* camera = g_field_context_ref->context->camera;
        camera->focus.sway_offset = FieldVec4A(0.0f);
        motion->sway_target = FieldVec4A(0.0f);
        motion->sway_velocity = FieldVec4A(0.0f);
    }
    else
    {
        motion->swaying = 1;
        motion->sway_amplitude = x;
        motion->sway_speed = y;
        motion->sway_timer = 0.0f;
    }
}

/**
 * @brief Ease the camera's range to a target, or set it at once.
 * @param target Range to reach, or zero for the camera's distance to the field camera's centre.
 * @param duration Time the change takes; zero sets the range at once.
 */
void FieldCameraMotion::set_range_target(float target, float duration)
{
    if (target == 0.0f)
    {
        FieldVec4A measured;
        FieldVec4A delta;
        FieldVec4A length;
        const FieldVec4A& center = g_field_context_ref->context->camera->focus.current_position;
        delta = current_position;
        delta.x -= center.x;
        delta.y -= center.y;
        delta.z -= center.z;
        measured = delta;
        vu0_length_xyz(&length, &measured);
        range_target = length.x;
    }
    else
    {
        range_target = target;
    }

    if (duration == 0.0f)
    {
        range = range_target;
    }
    else
    {
        range_time = duration;
        range_rate = (range_target - range) / range_time;
        motion_flags |= CAMERA_RANGE_EASING;
    }
}

/**
 * @brief Restore the saved scale, view offsets and field of view, return to the followed offset, clear the motion flags, turn back to the
 * saved yaw and place the camera at the field camera's position plus its rotated offset.
 */
void FieldCameraMotion::restore_saved_view()
{
    zoom_goal = zoom = saved_zoom;
    roll_goal = roll = saved_roll;
    fov_goal = fov = saved_fov;
    offset.set(follow_offset);
    motion_flags &= ~(CAMERA_TURN_EASING | CAMERA_ROLL_EASING | CAMERA_HEIGHT_EASING | CAMERA_DISTANCE_EASING |
               CAMERA_ZOOM_EASING | CAMERA_FOV_EASING);
    turn_yaw(this, saved_rotation.y - rotation.y, 0.0f);

    FieldVec4B quaternion;
    FieldVec4B point;
    FieldVec4B axis(0.0f, 1.0f, 0.0f, rotation.y);
    lib_quaternion_from_axis_angle(&quaternion, reinterpret_cast<LibVector4*>(&axis));
    orientation = reinterpret_cast<FieldVec4A&>(quaternion);
    yaw_matrix = lib_quaternion_to_matrix(quaternion);
    const FieldFollowMotion& camera = g_field_context_ref->context->camera->focus;
    offset.w = 1.0f;
    lib_transform_vector(&yaw_matrix, &offset, &point);
    const FieldVec4A& origin = camera.current_position;
    point += origin;
    attached_transform->set_translation_vector(reinterpret_cast<LibVector4*>(&point));
    current_position = reinterpret_cast<FieldVec4A&>(point);
    target_position = reinterpret_cast<FieldVec4A&>(point);
}

/** @brief Save the zoom, roll, field of view, offset and yaw for restore_saved_view. */
void FieldCameraMotion::save_view()
{
    saved_zoom = zoom;
    saved_roll = roll;
    saved_fov = fov;
    reinterpret_cast<FieldLocalQword&>(follow_offset) = reinterpret_cast<FieldLocalQword&>(offset);
    reinterpret_cast<FieldLocalQword&>(saved_rotation) = reinterpret_cast<FieldLocalQword&>(rotation);
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma inline_depth(5)
#pragma opt_rebuildconditionals off
/**
 * @brief Report whether the motion is busy.
 * @return True while interpolating or while the yaw, roll, height or distance is easing.
 */
bool FieldCameraMotion::is_busy() const
{
    if (FieldTransformMotion::is_busy()) return true;
    return (motion_flags & (CAMERA_TURN_EASING | CAMERA_ROLL_EASING | CAMERA_HEIGHT_EASING | CAMERA_DISTANCE_EASING))
           != 0;
}
#pragma pop

/**
 * @brief Ease the camera offset's distance to a target over a duration.
 * @param target Distance to reach, or FLT_MAX for the followed camera's distance.
 * @param duration Time the change takes.
 */
void FieldCameraMotion::set_distance_target(float target, float duration)
{
    if (target == 3.402823466e+38f)
    {
        target = follow_offset.z;
    }

    distance_rate = target - offset.z;
    float zero = 0.0f;

    if (duration != zero)
    {
        distance_rate /= duration;
    }

    distance_end = target;
    distance_time = duration;
    motion_flags |= CAMERA_DISTANCE_EASING;
}

/**
 * @brief Ease the camera offset's height to a target over a duration.
 * @param target Height to reach, or FLT_MAX for the followed height.
 * @param duration Time the change takes.
 */
void FieldCameraMotion::set_height_target(float target, float duration)
{
    if (target == 3.402823466e+38f)
    {
        target = follow_offset.y;
    }

    height_rate = target - offset.y;
    float zero = 0.0f;

    if (duration != zero)
    {
        height_rate /= duration;
    }

    height_end = target;
    height_time = duration;
    motion_flags |= CAMERA_HEIGHT_EASING;
}

/**
 * @brief Ease the camera's zoom to a target over a duration, or set it at once.
 * @param target Zoom to reach.
 * @param duration Time the change takes; zero sets the zoom at once.
 */
void FieldCameraMotion::set_zoom_target(float target, float duration)
{
    float zero = 0.0f;

    if (duration != zero)
    {
        zoom_time = duration;
        zoom_end = target;
        zoom_rate = (target - zoom) / duration;
        motion_flags |= CAMERA_ZOOM_EASING;
    }
    else
    {
        zoom = target;
        zoom_goal = target;
        motion_flags &= ~static_cast<u32>(CAMERA_ZOOM_EASING);
    }
}

/**
 * @brief Wrap an angle into [-pi, pi] by at most one turn.
 * @param angle Angle to wrap in place.
 */
static inline void wrap_half_turn(float& angle)
{
    if (angle > PI)
    {
        angle -= TWO_PI;
    }

    if (angle < -PI)
    {
        angle += TWO_PI;
    }
}

/**
 * @brief Turn the camera's roll towards a target by the shorter way: at once with no duration, otherwise over it.
 * @param target Angle to reach.
 * @param duration Time the turn takes; zero applies it at once.
 */
void FieldCameraMotion::set_roll_target(float target, float duration)
{
    roll_time = duration;
    wrap_half_turn(roll);
    wrap_half_turn(roll_goal);
    float delta = target - roll;
    wrap_half_turn(delta);

    if (delta == 0.0f)
    {
        return;
    }

    if (duration == 0.0f)
    {
        roll = roll_goal = delta + roll;
        return;
    }

    float zero = 0.0f;

    if (duration != zero)
    {
        roll_rate = delta / duration;
    }

    roll_end = delta + roll;
    motion_flags |= CAMERA_ROLL_EASING;
}

/**
 * @brief Store a rotation, turn its yaw by the turn rate wrapped to one revolution, and rebuild the yaw quaternion.
 * @param rotation Rotation to store; its y component is the yaw.
 */
void FieldCameraMotion::set_rotation(FieldVec4A rotation)
{
    this->rotation = rotation;
    this->rotation.y += heading;

    if (this->rotation.y < 0.0f)
    {
        this->rotation.y += TWO_PI;
    }

    if (this->rotation.y >= TWO_PI)
    {
        this->rotation.y -= TWO_PI;
    }

    float angle = this->rotation.y;
    LibVector4 axis;
    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.w = angle;
    axis.z = 0.0f;
    lib_quaternion_from_axis_angle(reinterpret_cast<FieldVec4B*>(&turn_start), &axis);
}

/**
 * @brief Rebuild the yaw quaternion and matrix from the stored yaw, then place the object at the camera origin plus its rotated offset.
 */
void FieldCameraMotion::update_placement()
{
    FieldVec4B quaternion;
    FieldVec4B origin;
    LibVector4 axis;
    float angle = rotation.y;
    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.w = angle;
    axis.z = 0.0f;
    lib_quaternion_from_axis_angle(&quaternion, &axis);
    turn_start = reinterpret_cast<FieldVec4A&>(quaternion);
    yaw_matrix = lib_quaternion_to_matrix(quaternion);
    turn_progress = 1.0f;
    motion_flags &= ~CAMERA_TURN_EASING;
    orientation = reinterpret_cast<FieldVec4A&>(quaternion);
    FieldCamera* camera = g_field_context_ref->context->camera;
    reinterpret_cast<FieldVec4A&>(origin) = camera->focus.target_position;
    camera->focus.current_position = reinterpret_cast<FieldVec4A&>(origin);
    this->offset.w = 1.0f;
    const FieldVec4A& offset = reinterpret_cast<const FieldVec4A&>(this->offset);
    field_store_vector(current_position, origin = field_offset_point(lib_multiply_matrix_vector(yaw_matrix, offset), origin));
    target_position = reinterpret_cast<FieldVec4A&>(origin);
}

/**
 * @brief Re-aim the camera from a source, then ease the offset height and distance, the field of view and the turn
 * from their old values to the new ones.
 * @param source Source passed to the controller's aim handler.
 * @param duration Time the changes take.
 */
void FieldCameraMotion::aim_controller(void* source, float duration)
{
    LibCamera* camera = static_cast<LibCamera*>(attached_transform);
    float fov = camera->horizontal_fov;
    float turn = heading;
    FieldVec4B offset = this->offset;
    follow_transform(source, 0);
    this->offset.set(offset);
    offset = reinterpret_cast<const FieldVec4B&>(follow_offset) - offset;
    height_rate = offset.y / duration;
    height_end = follow_offset.y;
    height_time = duration;
    motion_flags |= CAMERA_HEIGHT_EASING;
    distance_rate = offset.z / duration;
    distance_end = follow_offset.z;
    distance_time = duration;
    motion_flags |= CAMERA_DISTANCE_EASING;
    this->fov = fov;
    fov_end = static_cast<LibCamera*>(attached_transform)->horizontal_fov;
    fov_rate = (fov_end - fov) / duration;
    fov_time = duration;
    motion_flags |= CAMERA_FOV_EASING;
    static_cast<LibCamera*>(attached_transform)->horizontal_fov = fov;
    turn_yaw(this, heading - turn, duration);
    motion_flags |= CAMERA_AIM_TURN;
}

/**
 * @brief Follow a new camera, then refresh the turn, the saved offset, the field of view, the distance to the field
 * centre and the sound listener.
 * @param source Camera to follow, or null.
 * @param flags Bit 1 eases the turn to the new heading; bit 0 rebuilds the yaw and places the camera.
 */
void FieldCameraMotion::follow_transform(void* source, u32 flags)
{
    FieldTransformMotion::follow_transform(source, flags);
    LibCamera* camera = static_cast<LibCamera*>(source);
    float turn = measure_look_at_target(camera);

    if (flags & 2)
    {
        turn_yaw(this, turn - heading, 10.0f);
    }

    if (flags & 1)
    {
        update_placement();
    }

    heading = turn;
    follow_offset = reinterpret_cast<const FieldVec4A&>(offset);
    fov = camera->horizontal_fov;

    FieldVec4A measured;
    FieldVec4A delta;
    FieldVec4A length;
    const FieldVec4A& center = g_field_context_ref->context->camera->focus.current_position;
    delta = current_position;
    delta.x -= center.x;
    delta.y -= center.y;
    delta.z -= center.z;
    measured = delta;
    vu0_length_xyz(&length, &measured);
    range_target = length.x;
    range = range_target;
    resident_sound_set_listener(g_sound, attached_transform, 300.0f, 1000.0f);
}

/**
 * @brief Measure the camera's look-at target: store the height and ground distance from the camera, and return the
 * heading of the target around the camera.
 * @param camera Camera transform.
 * @return Heading in radians, or zero when the camera has no target.
 */
float FieldCameraMotion::measure_look_at_target(LibLookAtTransform* camera)
{
    LibTransform* target = camera->look_at_target;

    if (!target)
    {
        return 0.0f;
    }

    offset.y = camera->translation.y - target->translation.y;
    float dx = target->translation.x - camera->translation.x;
    float dz = target->translation.z - camera->translation.z;
    offset.z = ee_sqrt_in_place(dx * dx + dz * dz);

    float angle;

    if (dx > 0.01f || dx < -0.01f)
    {
        angle = HALF_PI + atanf(dz / dx);

        if (dx < 0.0f)
        {
            angle = angle + PI;
        }
    }
    else if (dz < 0.0f)
    {
        angle = 0.0f;
    }
    else
    {
        angle = PI;
    }

    return angle;
}

/**
 * @brief Set the camera motion's yaw, wrapped to [0, 2pi): over a duration, or at once by rebuilding the matrix and
 * placing the camera at the field origin plus its rotated offset.
 * @param angle New yaw.
 * @param duration Time the turn takes; zero or less applies it at once.
 */
void FieldCameraMotion::set_yaw(float angle, float duration)
{
    turn_progress = 0.0f;
    turn_start = orientation;
    rotation.y = angle;

    if (rotation.y >= TWO_PI)
    {
        rotation.y -= TWO_PI;
    }

    if (rotation.y < 0.0f)
    {
        rotation.y += TWO_PI;
    }

    if (duration > 0.0f)
    {
        turn_duration = duration;
        motion_flags |= CAMERA_TURN_EASING;
        return;
    }

    FieldVec4B quaternion;
    FieldVec4B point;
    FieldVec4B axis(0.0f, 1.0f, 0.0f, rotation.y);
    lib_quaternion_from_axis_angle(&quaternion, reinterpret_cast<LibVector4*>(&axis));
    yaw_matrix = lib_quaternion_to_matrix(quaternion);
    offset.w = 1.0f;
    lib_transform_vector(&yaw_matrix, &offset, &point);
    const FieldVec4A& origin = g_field_context_ref->context->camera->focus.target_position;
    field_store_vector(target_position, point += origin);
    current_position = reinterpret_cast<FieldVec4A&>(point);
}

/**
 * @brief Turn the camera motion's yaw by an angle, wrapped to [0, 2pi): over a duration, or at once by rebuilding the
 * matrix and placing the camera at the field origin plus its rotated offset.
 * @param object Camera motion.
 * @param angle Angle to add to the yaw.
 * @param duration Time the turn takes; zero or less applies it at once.
 */
void turn_yaw(FieldCameraMotion* object, float angle, float duration)
{
    object->turn_progress = 0.0f;
    object->turn_start = object->orientation;
    object->rotation.y += angle;

    if (object->rotation.y >= TWO_PI)
    {
        object->rotation.y -= TWO_PI;
    }

    if (object->rotation.y < 0.0f)
    {
        object->rotation.y += TWO_PI;
    }

    if (duration > 0.0f)
    {
        object->turn_duration = duration;
        object->motion_flags |= CAMERA_TURN_EASING;
        return;
    }

    FieldVec4B quaternion;
    FieldVec4B point;
    FieldVec4B axis(0.0f, 1.0f, 0.0f, object->rotation.y);
    lib_quaternion_from_axis_angle(&quaternion, reinterpret_cast<LibVector4*>(&axis));
    object->yaw_matrix = lib_quaternion_to_matrix(quaternion);
    object->offset.w = 1.0f;
    lib_transform_vector(&object->yaw_matrix, &object->offset, &point);
    const FieldVec4A& origin = g_field_context_ref->context->camera->focus.target_position;
    field_store_vector(object->target_position, point += origin);
    object->current_position = reinterpret_cast<FieldVec4A&>(point);
}

/**
 * @brief Move the camera behind a followed object: read its position, add the camera offset rotated by its
 *        orientation, then turn toward the camera source and rebuild the yaw quaternion and matrix.
 * @param target Followed object.
 * @param position Receives the camera position.
 */
void FieldCameraMotion::move_behind_target(FieldActor* target, FieldVec4B* position)
{
    if (!target->is_active())
    {
        return;
    }

    LibMatrix44Value matrix;
    FieldVec4B offset;
    FieldVec4B quaternion;

    if (target->has_parent())
    {
        LibTransform* transform = static_cast<LibTransform*>(target->transform);

        if (!transform->matrix_ready)
        {
            transform->update_transform_matrix();
        }

        position->x = transform->base_transform.m[0][3];
        position->y = transform->base_transform.m[1][3];
        position->z = transform->base_transform.m[2][3];
        position->w = 1.0f;
        matrix.set(*transform->get_transform_matrix());
        matrix.m[0][3] = 0.0f;
        matrix.m[1][3] = 0.0f;
        matrix.m[2][3] = 0.0f;
    }
    else
    {
        position->set(target->position);
        vu0_start_microprogram_720_vf5(&target->rotation);
        matrix_row_vector(matrix, 3).x = 0.0f;
        matrix_row_vector(matrix, 3).y = 0.0f;
        matrix_row_vector(matrix, 3).z = 0.0f;
        matrix_row_vector(matrix, 3).w = 1.0f;
        vu0_wait_microprogram();
        vu0_store_rows_vf8_vf10(&matrix);
    }

    lib_transform_vector(&matrix, &target_offset, &offset);
    *position += offset;

    float turn = measure_look_at_target(static_cast<LibLookAtTransform*>(attached_transform));
    rotation.y = turn;

    quaternion_from_axis_angle(&quaternion, FieldVec4B(0.0f, 1.0f, 0.0f, turn));
    orientation = reinterpret_cast<FieldVec4A&>(quaternion);
    turn_start = reinterpret_cast<FieldVec4A&>(quaternion);
    yaw_matrix = lib_quaternion_to_matrix(quaternion);
    turn_progress = 1.0f;
}

/**
 * @brief Test whether the actor is loaded, past its activation delay and not hidden.
 * @return True when it is.
 */
bool FieldActor::is_active()
{
    if (!FieldObject::is_active())
    {
        return false;
    }

    return is_hidden ? false : true;
}

/**
 * @brief Add a point's first three components to a vector.
 * @param vector Vector, whose fourth component the sum keeps.
 * @param point Point to add.
 * @return The sum.
 */
static inline FieldVec4B add_point(const FieldVec4B& vector, const FieldVec4A& point)
{
    FieldVec4B result(vector);
    result.x += point.x;
    result.y += point.y;
    result.z += point.z;
    return result;
}

/**
 * @brief Test whether the camera has a depth-of-field effect.
 * @param camera Camera to test.
 * @return True when the effect exists.
 */
static inline bool has_depth_of_field(const FieldCamera* camera)
{
    if (camera->depth_of_field)
    {
        return true;
    }

    return false;
}

/**
 * @brief Divide all four components of a vector.
 * @param left Vector to divide.
 * @param right Divisor.
 * @return The divided vector.
 */
static inline FieldVec4B operator/(const FieldVec4B& left, float right)
{
    float scale = 1.0f / right;
    FieldVec4B result(left);
    result.x *= scale;
    result.y *= scale;
    result.z *= scale;
    result.w *= scale;
    return result;
}

/**
 * @brief Step the camera: ease its yaw, offset, roll, zoom, field of view and fog, keep it out of the scenery, lean it
 * after a turn, shake it, then move the followed transform.
 */
void FieldCameraMotion::update_motion()
{
    if (!zoom_curve_ready)
    {
        if (create_eased_value(this))
        {
            zoom_curve_ready = true;
        }
    }

    if (field_event_skip_prompt_open(g_field_context_ref))
    {
        return;
    }

    if (!g_field_context_ref->context->camera->focus.attached_transform)
    {
        return;
    }

    FieldVec4B previous = reinterpret_cast<const FieldVec4B&>(orientation);

    FieldVec4B rotation;
    FieldVec4B target;

    if (motion_flags & CAMERA_TURN_EASING)
    {
        if (turn_duration > 0.0f)
        {
            turn_progress += field_ticks() / turn_duration;
        }
        else
        {
            turn_progress = 1.0f;
        }

        if (turn_progress < 0.0f)
        {
            turn_progress = 0.0f;
        }

        if (turn_progress >= 1.0f)
        {
            turn_progress = 1.0f;
            motion_flags &= ~(CAMERA_TURN_EASING | CAMERA_AIM_TURN);
        }

        quaternion_from_axis_angle(&target, FieldVec4B(0.0f, 1.0f, 0.0f, this->rotation.y));
        lib_quaternion_slerp_async(&rotation, reinterpret_cast<const FieldVec4B*>(&turn_start), &target, turn_progress);

        if (!(motion_flags & CAMERA_TURN_EASING))
        {
            turn_start = reinterpret_cast<const FieldVec4A&>(target);
        }
    }
    else
    {
        quaternion_from_axis_angle(&rotation, FieldVec4B(0.0f, 1.0f, 0.0f, this->rotation.y));
    }

    orientation = reinterpret_cast<const FieldVec4A&>(rotation);
    quaternion_matrix(&yaw_matrix, &rotation);

    if (motion_flags & CAMERA_ROLL_EASING)
    {
        roll_time -= field_ticks();

        if (roll_time <= 0.0f)
        {
            roll_goal = roll_end;
            motion_flags &= ~CAMERA_ROLL_EASING;
        }
        else
        {
            roll_goal += roll_rate * field_ticks();
        }
    }

    if (motion_flags & CAMERA_HEIGHT_EASING)
    {
        height_time -= field_ticks();

        if (height_time <= 0.0f)
        {
            this->offset.y = height_end;
            motion_flags &= ~CAMERA_HEIGHT_EASING;
        }
        else
        {
            this->offset.y += height_rate * field_ticks();
        }
    }

    if (motion_flags & CAMERA_DISTANCE_EASING)
    {
        distance_time -= field_ticks();

        if (distance_time <= 0.0f)
        {
            this->offset.z = distance_end;
            motion_flags &= ~CAMERA_DISTANCE_EASING;
        }
        else
        {
            this->offset.z += distance_rate * field_ticks();
        }
    }

    if (motion_flags & CAMERA_FOV_EASING)
    {
        fov_time -= field_ticks();

        if (fov_time <= 0.0f)
        {
            fov = fov_end;
            motion_flags &= ~CAMERA_FOV_EASING;
        }
        else
        {
            fov += fov_rate * field_ticks();
        }

        static_cast<LibCamera*>(attached_transform)->horizontal_fov = fov;
    }

    if (motion_flags & CAMERA_ZOOM_EASING)
    {
        zoom_time -= field_ticks();

        if (zoom_time <= 0.0f)
        {
            zoom_goal = zoom_end;
            motion_flags &= ~CAMERA_ZOOM_EASING;
        }
        else
        {
            zoom_goal += zoom_rate * field_ticks();
        }
    }
    else if (zoom_curve)
    {
        zoom_curve->update();

        FieldEasedValue* eased = zoom_curve;

        if (eased->running)
        {
            zoom_goal = eased->value;

            if (eased->finished)
            {
                eased->running = 0;
            }
        }
    }

    if (motion_flags & CAMERA_FOG_EASING)
    {
        near_fog_time -= field_ticks();
        near_fog += near_fog_rate * field_ticks();

        if (near_fog_time <= 0.0f)
        {
            near_fog = near_fog_end;
            motion_flags &= ~CAMERA_FOG_EASING;
        }

        static_cast<LibCamera*>(attached_transform)->set_near_fog_fraction(near_fog);
    }

    if (motion_flags & CAMERA_RANGE_EASING)
    {
        range_time -= field_ticks();
        this->range += range_rate * field_ticks();

        if (range_time <= 0.0f)
        {
            this->range = range_target;
            motion_flags &= ~CAMERA_RANGE_EASING;
        }
    }

    FieldCamera* camera = g_field_context_ref->context->camera;
    FieldFollowMotion* focus = &camera->focus;

    switch (camera->mode)
    {
    case 1:
    {
        float turn = measure_look_at_target(static_cast<LibLookAtTransform*>(attached_transform));
        this->rotation.y = turn;
        quaternion_from_axis_angle(&rotation, FieldVec4B(0.0f, 1.0f, 0.0f, turn));
        orientation = reinterpret_cast<const FieldVec4A&>(rotation);
        turn_start = reinterpret_cast<const FieldVec4A&>(rotation);
        yaw_matrix = lib_quaternion_to_matrix(rotation);
        turn_progress = 1.0f;
        break;
    }

    case 0:
    {
        this->offset.w = 1.0f;
        FieldVec4B point = this->offset;
        lib_transform_vector(&yaw_matrix, &point, &point);
        g_shape_test_mask = 0x80;
        g_second_shape_test_mask = SHAPE_MASK_ALL;
        FieldShapedObject* scene = static_cast<FieldShapedObject*>(g_field_context_ref->context->loader->current_object);

        if (scene && focus)
        {
            FieldShapeChannel* channel = scene->shape_channel;

            if (scene->is_active() && channel)
            {
                FieldVec4B origin = reinterpret_cast<const FieldVec4B&>(focus->target_position);
                origin.w = 1.0f;
                FieldVec4B end = point + origin;
                end.w = 1.0f;
                u8 hit = collision_hits_segment(channel, &origin, &end);

                if (hit)
                {
                    float back = 0.0f;
                    float limit = this->offset.z;
                    limit = ee_abs(limit);

                    for (;;)
                    {
                        if (limit - back < 200.0f || !hit)
                        {
                            break;
                        }

                        end.set(this->offset);
                        back += 10.0f;
                        end.w = 1.0f;
                        end.y -= back;
                        end.z -= back;
                        lib_transform_vector(&yaw_matrix, &end, &end);
                        const FieldVec4A& centre = focus->target_position;
                        FieldVec4B probe = add_point(end, centre);
                        probe.w = 1.0f;
                        hit = collision_hits_segment(channel, &origin, &probe);
                    }

                    if (back != 0.0f)
                    {
                        point.set(end);
                        point.y -= 100.0f;
                    }
                }
            }
        }

        const FieldVec4A& centre = camera->focus.target_position;
        point += centre;
        point.w = 1.0f;
        target_position = reinterpret_cast<const FieldVec4A&>(point);
        break;
    }

    case 3:
    {
        FieldActor* actor = focus->followed_actor;
        FieldVec4B place(0.0f, 0.0f, 0.0f, 0.0f);
        move_behind_target(actor, &place);
        target_position = reinterpret_cast<const FieldVec4A&>(place);
        break;
    }
    }

    if (lean_mode)
    {
        LibMatrix44Value before;
        LibMatrix44Value after;
        quaternion_matrix(&before, &previous);
        quaternion_matrix(&after, &orientation);
        vu0_start_microprogram_2d0_vf1_vf4(&before);
        vu0_wait_microprogram();
        vu0_store_vf1_vf4(&before);
        after = lib_multiply_matrices(before, after);
        FieldVec4B axis(1.0f, 0.0f, 0.0f, 1.0f);
        lib_transform_vector(&after, &axis, &axis);
        float angle = axis.x != 0.0f ? atanf(axis.z / axis.x) : 0.0f;

        if (angle > 0.07f)
        {
            angle = 0.07f;
        }

        if (angle < -0.07f)
        {
            angle = -0.07f;
        }

        if (lean_mode == 1)
        {
            angle = -angle;
        }

        set_roll_target(10.0f * angle, 30.0f);
    }

    if (swaying)
    {
        if (sway_timer <= 0.0f)
        {
            s32 range = 100.0f * sway_amplitude;
            sway_timer = sway_amplitude / sway_speed + 0.01f * resident_random_range(0, range);

            if (!focus->is_busy())
            {
                FieldVec4B angles = reinterpret_cast<const FieldVec4B&>(current_position);
                lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&angles), reinterpret_cast<const LibVector4*>(&focus->current_position), 0.0f);
                FieldVec4B quaternion;
                lib_quaternion_from_euler(&quaternion, &angles.x);
                LibMatrix44Value matrix;
                quaternion_matrix(&matrix, &quaternion);
                sway_target.x = 0.01f * resident_random_range(-range, range);
                sway_target.y = 0.01f * resident_random_range(-range, range);
                sway_target.z = 0.0f;
                lib_transform_vector(&matrix, &sway_target, &sway_target);
            }
            else
            {
                const FieldVec4A* zero = &FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
                sway_target = *zero;
            }

            reinterpret_cast<FieldVec4B&>(sway_velocity) = (reinterpret_cast<const FieldVec4B&>(sway_target) - reinterpret_cast<const FieldVec4B&>(sway_offset)) / sway_timer;
        }
        else
        {
            sway_timer -= field_ticks();
            FieldVec4B offset = reinterpret_cast<const FieldVec4B&>(focus->sway_offset);
            offset += reinterpret_cast<const FieldVec4B&>(sway_velocity) * field_ticks();
            focus->sway_offset = reinterpret_cast<const FieldVec4A&>(offset);
        }
    }

    FieldTransformMotion::update_motion();
    approach_value(roll_goal, &roll, 0.1f, 1.0f);
    approach_value(zoom_goal, &this->zoom, 0.1f, 1.0f);

    if (g_field_context_ref->context->loader->current_object)
    {
        LibCamera* view = static_cast<LibCamera*>(attached_transform);

        if (view)
        {
            FieldVec4B place = reinterpret_cast<const FieldVec4B&>(current_position) + reinterpret_cast<const FieldVec4B&>(sway_offset);
            place.w = 1.0f;
            view->set_translation_vector(reinterpret_cast<const LibVector4*>(&place));
            view->roll_angle = roll;

            if (field_system_settings()->widescreen)
            {
                view->width_scale = 0.8148148f * zoom;
            }
            else
            {
                view->width_scale = zoom;
            }

            if (!has_depth_of_field(g_field_context_ref->context->camera))
            {
                view->focus_distance = this->range;
            }
        }
    }

    u32 held = g_field_context_ref->context->input->held[1];

    switch (camera->mode)
    {
    case 1:
        if (!(held & PAD_L1))
        {
            if (held & PAD_UP)
            {
                target_position.z += 10.0f;
            }

            if (held & PAD_DOWN)
            {
                target_position.z -= 10.0f;
            }

            if (held & PAD_LEFT)
            {
                target_position.x += 10.0f;
            }

            if (held & PAD_RIGHT)
            {
                target_position.x -= 10.0f;
            }

            if (held & PAD_R2)
            {
                target_position.y -= 10.0f;
            }

            if (held & PAD_R1)
            {
                target_position.y += 10.0f;
            }
        }
        else
        {
            FieldVec4B place = reinterpret_cast<const FieldVec4B&>(g_field_context_ref->context->camera->focus.target_position);

            if (held & PAD_UP)
            {
                place.z += 10.0f;
            }

            if (held & PAD_DOWN)
            {
                place.z -= 10.0f;
            }

            if (held & PAD_LEFT)
            {
                place.x += 10.0f;
            }

            if (held & PAD_RIGHT)
            {
                place.x -= 10.0f;
            }

            if (held & PAD_R2)
            {
                place.y -= 10.0f;
            }

            if (held & PAD_R1)
            {
                place.y += 10.0f;
            }

            g_field_context_ref->context->camera->focus.target_position = reinterpret_cast<const FieldVec4A&>(place);
        }

        break;

    case 0:
        if (!(held & PAD_L1))
        {
            if (held & PAD_UP)
            {
                this->offset.y += 10.0f;
            }

            if (held & PAD_DOWN)
            {
                this->offset.y -= 10.0f;
            }

            if (held & PAD_LEFT)
            {
                this->offset.z += 10.0f;
            }

            if (held & PAD_RIGHT)
            {
                this->offset.z -= 10.0f;
            }

            if (!g_field_context_ref->context->debug_state->paused)
            {
                if (held & PAD_TRIANGLE)
                {
                    zoom_goal += 0.01f;
                }

                if (held & PAD_CROSS)
                {
                    zoom_goal -= 0.01f;
                }
            }
        }
        else
        {
            if (held & PAD_UP)
            {
                this->offset.y -= 10.0f;
            }

            if (held & PAD_DOWN)
            {
                this->offset.y += 10.0f;
            }

            if (held & PAD_LEFT)
            {
                this->offset.z -= 10.0f;
            }

            if (held & PAD_RIGHT)
            {
                this->offset.z += 10.0f;
            }

            this->offset.w = 1.0f;
            FieldVec4B place;
            lib_transform_vector(&yaw_matrix, &this->offset, &place);
            place = reinterpret_cast<const FieldVec4B&>(current_position) - place;
            ResidentContextRef* ref = g_field_context_ref;
            ref->context->camera->focus.target_position = reinterpret_cast<const FieldVec4A&>(place);
        }

        break;
    }
}

bool FieldMapObject::is_active()
{
    ResidentContext* context = g_field_context_ref->context;

    if (!context->loader->map_ready || context->state_flags.menu_active || context->is_suspended)
    {
        return false;
    }

    return FieldObject::is_active();
}

/** @brief Delete the zoom curve, then destroy the base motion. */
FieldCameraMotion::~FieldCameraMotion()
{
    delete zoom_curve;
    zoom_curve = 0;
}

/** @brief Start with no roll, unit zoom, the default offset behind and above the focus, and no turn or sway. */
FieldCameraMotion::FieldCameraMotion()
{
    kind = 0;
    roll = 0.0f;
    zoom = 1.0f;
    saved_roll = roll_goal = roll;
    saved_zoom = zoom_goal = zoom;
    turn_duration = 10.0f;
    zoom_curve = 0;
    offset = FieldVec4A(0.0f, -320.0f, 160.0f, 1.0f);
    heading = 0;
    rotation = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    turn_start = FieldVec4A(0.0f, 1.0f, 0.0f, 0.0f);
    orientation = FieldVec4A(0.0f, 1.0f, 0.0f, 0.0f);
    sway_target = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    sway_velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    turn_progress = 1.0f;
    script_flag = 1;
    swaying = 0;
    unk12C = 0;
    lean_mode = 0;
    zoom_curve = 0;
    yaw_matrix.set_identity();
}
