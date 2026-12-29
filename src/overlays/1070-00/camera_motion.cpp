#include "include_asm.h"
#include "overlays/lib/heap_probe.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/script_object.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/look_at_transform.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/save_data.h"
#include "angle.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/input_state.h"
#include "main/input.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/1070-00/debug_build.h"

#define DEBUG_CAMERA_STEP 10.0f
#define DEBUG_ZOOM_STEP 0.01f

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
 * @brief Create the motion's zoom curve unless it already has one.
 * @param motion Camera motion.
 * @return True when the motion has the curve, false when it could not be allocated.
 */
static inline bool ensure_zoom_curve(FieldCameraMotion* motion)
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
static inline FieldVec4B add_point(const FieldVec4A& offset, const FieldVec4B& point)
{
    FieldVec4B result(offset);
    result.x += point.x;
    result.y += point.y;
    result.z += point.z;
    return result;
}

/** @brief Leave the components unset. */
inline FieldVec4C::FieldVec4C()
{
}

/**
 * @brief Step an easing value; at the end it takes its final value and its flag is cleared.
 * @param motion Camera motion.
 * @param flag FieldCameraMotionFlags bit of the value.
 * @param value Value to step.
 * @param time Frames left.
 * @param rate Change per frame.
 * @param end Final value.
 */
static inline void ease_value(FieldCameraMotion* motion, u32 flag, float& value, float& time, const float& rate, const float& end)
{
    time -= field_ticks();

    if (time <= 0.0f)
    {
        value = end;
        motion->motion_flags &= ~flag;
    }
    else
    {
        value += rate * field_ticks();
    }
}

/**
 * @brief Compare two numbers.
 * @param left First number.
 * @param right Second number.
 * @return True when they differ.
 */
static inline bool differs(float left, float right)
{
    return left != right;
}

/** @brief Reset the base motion, zoom, sway and motion flags. */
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
 * @param duration Frames the change takes; zero or less jumps there on the next update.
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
 * @brief Start or stop the random sway of the point the camera looks at.
 * @param amplitude Farthest sway to each side; zero stops the sway.
 * @param speed Units the sway covers in a frame.
 */
void FieldCameraMotion::set_sway(float amplitude, float speed)
{
    if (amplitude == 0.0f)
    {
        swaying = 0;
        sway_offset = FieldVec4A(0.0f);
        FieldCamera* camera = g_field_context_ref->context->camera;
        camera->focus.sway_offset = FieldVec4A(0.0f);
        sway_target.set(FieldVec4A(0.0f));
        sway_velocity.set(FieldVec4A(0.0f));
    }
    else
    {
        swaying = 1;
        sway_amplitude = amplitude;
        sway_speed = speed;
        sway_timer = 0.0f;
    }
}

/**
 * @brief Ease the distance the camera focuses at to a target, or set it at once.
 * @param target Distance to reach, or zero for the distance to the point the camera looks at.
 * @param duration Frames the change takes; zero sets the distance at once.
 */
void FieldCameraMotion::set_focus_distance(float target, float duration)
{
    if (target == 0.0f)
    {
        const FieldVec4A& focus = g_field_context_ref->context->camera->focus.current_position;
        focus_distance_end = field_length(field_delta(current_position, focus));
    }
    else
    {
        focus_distance_end = target;
    }

    if (duration == 0.0f)
    {
        focus_distance = focus_distance_end;
    }
    else
    {
        focus_distance_time = duration;
        focus_distance_rate = (focus_distance_end - focus_distance) / focus_distance_time;
        motion_flags |= CAMERA_FOCUS_DISTANCE_EASING;
    }
}

/** @brief Return the zoom, roll, field of view, offset and yaw to the saved view at once. */
void FieldCameraMotion::restore_saved_view()
{
    zoom_goal = zoom = saved_zoom;
    roll_goal = roll = saved_roll;
    fov_goal = fov = saved_fov;
    offset.set(attached_offset);
    motion_flags &= ~(CAMERA_TURN_EASING | CAMERA_ROLL_EASING | CAMERA_HEIGHT_EASING | CAMERA_DISTANCE_EASING |
               CAMERA_ZOOM_EASING | CAMERA_FOV_EASING);
    turn_yaw(saved_rotation.y - rotation.y, 0.0f);

    FieldVec4B quaternion;
    FieldVec4B point;
    quaternion_from_axis_angle(&quaternion, FieldVec4B(0.0f, 1.0f, 0.0f, rotation.y));
    orientation.set(quaternion);
    yaw_matrix = lib_quaternion_to_matrix(quaternion);
    const FieldFollowMotion& camera = g_field_context_ref->context->camera->focus;
    offset.w = 1.0f;
    lib_transform_vector(&yaw_matrix, &offset, &point);
    const FieldVec4A& origin = camera.current_position;
    point += origin;
    attached_transform->set_translation_vector(reinterpret_cast<LibVector4*>(&point));
    current_position = point;
    target_position = point;
}

/** @brief Save the zoom, roll, field of view, offset and yaw for restore_saved_view. */
void FieldCameraMotion::save_view()
{
    saved_zoom = zoom;
    saved_roll = roll;
    saved_fov = fov;
    attached_offset.set(offset);
    saved_rotation.set(rotation);
}

/**
 * @brief Report whether the motion is busy.
 * @return True while on its track or while the yaw, roll, height or distance is easing.
 */
bool FieldCameraMotion::is_busy() const
{
    if (FieldTransformMotion::is_busy())
    {
        return true;
    }

    if (motion_flags & (CAMERA_TURN_EASING | CAMERA_ROLL_EASING | CAMERA_HEIGHT_EASING | CAMERA_DISTANCE_EASING))
    {
        return true;
    }

    return false;
}

/**
 * @brief Ease the ground distance from the camera to its focus to a target.
 * @param target Distance to reach, or CAMERA_USE_ATTACHED_OFFSET for the attached camera's own.
 * @param duration Frames the change takes.
 */
void FieldCameraMotion::set_distance_target(float target, float duration)
{
    if (target == CAMERA_USE_ATTACHED_OFFSET)
    {
        target = attached_offset.z;
    }

    distance_rate = target - offset.z;

    if (differs(duration, 0.0f))
    {
        distance_rate /= duration;
    }

    distance_end = target;
    distance_time = duration;
    motion_flags |= CAMERA_DISTANCE_EASING;
}

/**
 * @brief Ease the height of the camera over its focus to a target.
 * @param target Height to reach (up is negative), or CAMERA_USE_ATTACHED_OFFSET for the attached camera's own.
 * @param duration Frames the change takes.
 */
void FieldCameraMotion::set_height_target(float target, float duration)
{
    if (target == CAMERA_USE_ATTACHED_OFFSET)
    {
        target = attached_offset.y;
    }

    height_rate = target - offset.y;

    if (differs(duration, 0.0f))
    {
        height_rate /= duration;
    }

    height_end = target;
    height_time = duration;
    motion_flags |= CAMERA_HEIGHT_EASING;
}

/**
 * @brief Ease the camera's zoom to a target, or set it at once.
 * @param target Zoom to reach.
 * @param duration Frames the change takes; zero sets the zoom at once.
 */
void FieldCameraMotion::set_zoom_target(float target, float duration)
{
    if (differs(duration, 0.0f))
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
 * @brief Turn the camera's roll to a target by the shorter way.
 * @param target Angle to reach.
 * @param duration Frames the turn takes; zero applies it at once.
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

    if (differs(duration, 0.0f))
    {
        roll_rate = delta / duration;
    }

    roll_end = delta + roll;
    motion_flags |= CAMERA_ROLL_EASING;
}

/**
 * @brief Set the rotation relative to the attached camera's heading.
 * @param rotation Rotation to store; its y component is the yaw.
 */
void FieldCameraMotion::set_rotation(FieldVec4A rotation)
{
    this->rotation.set(rotation);
    this->rotation.y += attached_heading;

    if (this->rotation.y < 0.0f)
    {
        this->rotation.y += TWO_PI;
    }

    if (this->rotation.y >= TWO_PI)
    {
        this->rotation.y -= TWO_PI;
    }

    quaternion_from_axis_angle(reinterpret_cast<FieldVec4B*>(&turn_start), FieldVec4B(0.0f, 1.0f, 0.0f, this->rotation.y));
}

/** @brief End any turn and put the focus and the camera in their places at once. */
void FieldCameraMotion::update_placement()
{
    FieldVec4B quaternion;
    FieldVec4B origin;
    quaternion_from_axis_angle(&quaternion, FieldVec4B(0.0f, 1.0f, 0.0f, rotation.y));
    turn_start.set(quaternion);
    yaw_matrix = lib_quaternion_to_matrix(quaternion);
    turn_progress = 1.0f;
    motion_flags &= ~CAMERA_TURN_EASING;
    orientation.set(quaternion);
    FieldCamera* camera = g_field_context_ref->context->camera;
    origin.set(camera->focus.target_position);
    camera->focus.current_position = origin;
    this->offset.w = 1.0f;
    const FieldVec4A& offset = reinterpret_cast<const FieldVec4A&>(this->offset);
    current_position = origin = add_point(lib_multiply_matrix_vector(yaw_matrix, offset), origin);
    target_position = origin;
}

/**
 * @brief Attach a new camera and ease the view from the old one to its own.
 * @param source Camera to attach.
 * @param duration Frames the change takes.
 */
void FieldCameraMotion::ease_to_camera(LibCamera* source, float duration)
{
    LibCamera* camera = static_cast<LibCamera*>(attached_transform);
    float fov = camera->horizontal_fov;
    float turn = attached_heading;
    FieldVec4B offset = this->offset;
    attach_transform(source, 0);
    this->offset.set(offset);
    offset = reinterpret_cast<const FieldVec4B&>(attached_offset) - offset;
    height_rate = offset.y / duration;
    height_end = attached_offset.y;
    height_time = duration;
    motion_flags |= CAMERA_HEIGHT_EASING;
    distance_rate = offset.z / duration;
    distance_end = attached_offset.z;
    distance_time = duration;
    motion_flags |= CAMERA_DISTANCE_EASING;
    this->fov = fov;
    fov_end = static_cast<LibCamera*>(attached_transform)->horizontal_fov;
    fov_rate = (fov_end - fov) / duration;
    fov_time = duration;
    motion_flags |= CAMERA_FOV_EASING;
    static_cast<LibCamera*>(attached_transform)->horizontal_fov = fov;
    turn_yaw(attached_heading - turn, duration);
    motion_flags |= CAMERA_SWITCH_TURN;
}

/**
 * @brief Attach a new camera and take over its heading, offset, field of view and focus distance.
 * @param source Camera to attach.
 * @param flags FieldAttachFlags; the camera uses ATTACH_PLACE_CAMERA and ATTACH_EASE_TURN.
 */
void FieldCameraMotion::attach_transform(LibPositionTransform* source, u32 flags)
{
    FieldTransformMotion::attach_transform(source, flags);
    LibCamera* camera = static_cast<LibCamera*>(source);
    float turn = measure_look_at_target(camera);

    if (flags & ATTACH_EASE_TURN)
    {
        turn_yaw(turn - attached_heading, CAMERA_TURN_TIME);
    }

    if (flags & ATTACH_PLACE_CAMERA)
    {
        update_placement();
    }

    attached_heading = turn;
    attached_offset.set(offset);
    fov = camera->horizontal_fov;

    const FieldVec4A& focus = g_field_context_ref->context->camera->focus.current_position;
    focus_distance_end = field_length(field_delta(current_position, focus));
    focus_distance = focus_distance_end;
    resident_sound_set_listener(g_sound, attached_transform, LISTENER_OFFSET, LISTENER_RANGE);
}

/**
 * @brief Take the camera's height and ground distance from its look-at target, and work out its heading.
 * @param camera Camera to measure.
 * @return Heading the camera looks along in radians, or zero when it has no target.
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
 * @brief Wrap the camera's new yaw to [0, 2pi), then turn there over a duration or put the camera there at once.
 * @param motion Camera motion.
 * @param duration Frames the turn takes; zero or less applies it at once.
 */
static inline void turn_to_yaw(FieldCameraMotion* motion, float duration)
{
    if (motion->rotation.y >= TWO_PI)
    {
        motion->rotation.y -= TWO_PI;
    }

    if (motion->rotation.y < 0.0f)
    {
        motion->rotation.y += TWO_PI;
    }

    if (duration > 0.0f)
    {
        motion->turn_duration = duration;
        motion->motion_flags |= CAMERA_TURN_EASING;
        return;
    }

    FieldVec4B quaternion;
    FieldVec4B point;
    quaternion_from_axis_angle(&quaternion, FieldVec4B(0.0f, 1.0f, 0.0f, motion->rotation.y));
    motion->yaw_matrix = lib_quaternion_to_matrix(quaternion);
    motion->offset.w = 1.0f;
    lib_transform_vector(&motion->yaw_matrix, &motion->offset, &point);
    const FieldVec4A& origin = g_field_context_ref->context->camera->focus.target_position;
    motion->target_position = point += origin;
    motion->current_position = point;
}

/**
 * @brief Turn the camera around its focus to a yaw.
 * @param angle New yaw.
 * @param duration Frames the turn takes; zero or less applies it at once.
 */
void FieldCameraMotion::set_yaw(float angle, float duration)
{
    turn_progress = 0.0f;
    turn_start.set(orientation);
    rotation.y = angle;

    turn_to_yaw(this, duration);
}

/**
 * @brief Turn the camera around its focus by an angle.
 * @param angle Angle to add to the yaw.
 * @param duration Frames the turn takes; zero or less applies it at once.
 */
void FieldCameraMotion::turn_yaw(float angle, float duration)
{
    turn_progress = 0.0f;
    turn_start.set(orientation);
    rotation.y += angle;

    turn_to_yaw(this, duration);
}

/**
 * @brief Work out the camera's place behind a followed object and take the yaw from its look-at target.
 * @param target Followed object.
 * @param position Receives the camera's place; unchanged while the object is inactive.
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
    orientation.set(quaternion);
    turn_start.set(quaternion);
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
 * @brief Advance the camera's turn; at the end its turn flags are cleared.
 * @param motion Camera motion.
 */
static inline void advance_turn(FieldCameraMotion* motion)
{
    if (motion->turn_duration > 0.0f)
    {
        motion->turn_progress += field_ticks() / motion->turn_duration;
    }
    else
    {
        motion->turn_progress = 1.0f;
    }

    if (motion->turn_progress < 0.0f)
    {
        motion->turn_progress = 0.0f;
    }

    if (motion->turn_progress >= 1.0f)
    {
        motion->turn_progress = 1.0f;
        motion->motion_flags &= ~(CAMERA_TURN_EASING | CAMERA_SWITCH_TURN);
    }
}

/**
 * @brief Step the zoom along its curve while one runs.
 * @param motion Camera motion.
 */
static inline void follow_zoom_curve(FieldCameraMotion* motion)
{
    motion->zoom_curve->update();

    FieldEasedValue* eased = motion->zoom_curve;

    if (eased->running)
    {
        motion->zoom_goal = eased->value;

        if (eased->finished)
        {
            eased->running = 0;
        }
    }
}

/**
 * @brief Roll the camera with a turn, into it or out of it as the lean mode says.
 * @param motion Camera motion.
 * @param angle Angle turned this frame, positive to the left.
 */
static inline void lean_with_turn(FieldCameraMotion* motion, float angle)
{
    if (angle > CAMERA_LEAN_LIMIT)
    {
        angle = CAMERA_LEAN_LIMIT;
    }

    if (angle < -CAMERA_LEAN_LIMIT)
    {
        angle = -CAMERA_LEAN_LIMIT;
    }

    if (motion->lean_mode == CAMERA_LEAN_OUT_OF_TURN)
    {
        angle = -angle;
    }

    motion->set_roll_target(CAMERA_LEAN_SCALE * angle, CAMERA_LEAN_TIME);
}

/**
 * @brief Move a point with the debug camera's buttons.
 * @param point Point to move.
 * @param held Buttons held on the second pad.
 */
static inline void move_with_pad(FieldVec4A& point, u32 held)
{
    if (held & PAD_UP)
    {
        point.z += DEBUG_CAMERA_STEP;
    }

    if (held & PAD_DOWN)
    {
        point.z -= DEBUG_CAMERA_STEP;
    }

    if (held & PAD_LEFT)
    {
        point.x += DEBUG_CAMERA_STEP;
    }

    if (held & PAD_RIGHT)
    {
        point.x -= DEBUG_CAMERA_STEP;
    }

    if (held & PAD_R2)
    {
        point.y -= DEBUG_CAMERA_STEP;
    }

    if (held & PAD_R1)
    {
        point.y += DEBUG_CAMERA_STEP;
    }
}

/** @brief Step the camera's easing, placement, lean and sway, then pass the result to the attached camera. */
void FieldCameraMotion::update_motion()
{
    if (!zoom_curve_ready && ensure_zoom_curve(this))
    {
        zoom_curve_ready = true;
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
        advance_turn(this);
        quaternion_from_axis_angle(&target, FieldVec4B(0.0f, 1.0f, 0.0f, this->rotation.y));
        lib_quaternion_slerp_async(&rotation, reinterpret_cast<const FieldVec4B*>(&turn_start), &target, turn_progress);

        if (!(motion_flags & CAMERA_TURN_EASING))
        {
            turn_start.set(target);
        }
    }
    else
    {
        quaternion_from_axis_angle(&rotation, FieldVec4B(0.0f, 1.0f, 0.0f, this->rotation.y));
    }

    orientation.set(rotation);
    quaternion_matrix(&yaw_matrix, &rotation);

    if (motion_flags & CAMERA_ROLL_EASING)
    {
        ease_value(this, CAMERA_ROLL_EASING, roll_goal, roll_time, roll_rate, roll_end);
    }

    if (motion_flags & CAMERA_HEIGHT_EASING)
    {
        ease_value(this, CAMERA_HEIGHT_EASING, this->offset.y, height_time, height_rate, height_end);
    }

    if (motion_flags & CAMERA_DISTANCE_EASING)
    {
        ease_value(this, CAMERA_DISTANCE_EASING, this->offset.z, distance_time, distance_rate, distance_end);
    }

    if (motion_flags & CAMERA_FOV_EASING)
    {
        ease_value(this, CAMERA_FOV_EASING, fov, fov_time, fov_rate, fov_end);

        static_cast<LibCamera*>(attached_transform)->horizontal_fov = fov;
    }

    if (motion_flags & CAMERA_ZOOM_EASING)
    {
        ease_value(this, CAMERA_ZOOM_EASING, zoom_goal, zoom_time, zoom_rate, zoom_end);
    }
    else if (zoom_curve)
    {
        follow_zoom_curve(this);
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

    if (motion_flags & CAMERA_FOCUS_DISTANCE_EASING)
    {
        focus_distance_time -= field_ticks();
        this->focus_distance += focus_distance_rate * field_ticks();

        if (focus_distance_time <= 0.0f)
        {
            this->focus_distance = focus_distance_end;
            motion_flags &= ~CAMERA_FOCUS_DISTANCE_EASING;
        }
    }

    FieldCamera* camera = g_field_context_ref->context->camera;
    FieldFollowMotion* focus = &camera->focus;

    switch (camera->mode)
    {
    case CAMERA_MODE_FREE:
    {
        float turn = measure_look_at_target(static_cast<LibLookAtTransform*>(attached_transform));
        this->rotation.y = turn;
        quaternion_from_axis_angle(&rotation, FieldVec4B(0.0f, 1.0f, 0.0f, turn));
        orientation.set(rotation);
        turn_start.set(rotation);
        yaw_matrix = lib_quaternion_to_matrix(rotation);
        turn_progress = 1.0f;
        break;
    }

    case CAMERA_MODE_ORBIT:
    {
        this->offset.w = 1.0f;
        FieldVec4B point = this->offset;
        lib_transform_vector(&yaw_matrix, &point, &point);
        g_shape_test_mask = SHAPE_MASK_CAMERA;
        g_second_shape_test_mask = SHAPE_MASK_ALL;
        FieldShapedObject* scene = static_cast<FieldShapedObject*>(g_field_context_ref->context->loader->current_object);

        if (scene && focus)
        {
            FieldShapeChannel* channel = scene->shape_channel;

            if (scene->is_active() && channel)
            {
                FieldVec4B origin = focus->target_position;
                origin.w = 1.0f;
                FieldVec4B end = point + origin;
                end.w = 1.0f;
                bool hit = collision_hits_segment(channel, &origin, &end);

                if (hit)
                {
                    float back = 0.0f;
                    float limit = this->offset.z;
                    limit = ee_abs(limit);

                    for (;;)
                    {
                        if (limit - back < CAMERA_NEAREST_DISTANCE || !hit)
                        {
                            break;
                        }

                        end.set(this->offset);
                        back += CAMERA_WALL_STEP;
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
                        point.y -= CAMERA_WALL_RAISE;
                    }
                }
            }
        }

        const FieldVec4A& centre = camera->focus.target_position;
        point += centre;
        point.w = 1.0f;
        target_position = point;
        break;
    }

    case CAMERA_MODE_BEHIND_TARGET:
    {
        FieldActor* actor = focus->followed_actor;
        FieldVec4B place(0.0f, 0.0f, 0.0f, 0.0f);
        move_behind_target(actor, &place);
        target_position = place;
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

        lean_with_turn(this, angle);
    }

    if (swaying)
    {
        if (sway_timer <= 0.0f)
        {
            s32 range = 100.0f * sway_amplitude;
            sway_timer = sway_amplitude / sway_speed + random_hundredths(0, range);

            if (!focus->is_busy())
            {
                FieldVec4B angles = current_position;
                lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&angles), reinterpret_cast<const LibVector4*>(&focus->current_position), 0.0f);
                FieldVec4B quaternion;
                lib_quaternion_from_euler(&quaternion, &angles.x);
                LibMatrix44Value matrix;
                quaternion_matrix(&matrix, &quaternion);
                sway_target.x = random_hundredths(-range, range);
                sway_target.y = random_hundredths(-range, range);
                sway_target.z = 0.0f;
                lib_transform_vector(&matrix, &sway_target, &sway_target);
            }
            else
            {
                sway_target.set(&FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
            }

            // TODO: I think this meant the focus's sway offset. The camera's own stays zero, so the sway goes out once and sticks.
            sway_velocity = (sway_target - reinterpret_cast<const FieldVec4B&>(sway_offset)) / sway_timer;
        }
        else
        {
            sway_timer -= field_ticks();
            FieldVec4B offset = focus->sway_offset;
            offset += sway_velocity * field_ticks();
            focus->sway_offset = offset;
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
                view->width_scale = WIDESCREEN_WIDTH_SCALE * zoom;
            }
            else
            {
                view->width_scale = zoom;
            }

            if (!has_depth_of_field(g_field_context_ref->context->camera))
            {
                view->focus_distance = focus_distance;
            }
        }
    }

    u32 held = g_field_context_ref->context->input->held[1];

    switch (camera->mode)
    {
    case CAMERA_MODE_FREE:
        if (!(held & PAD_L1))
        {
            move_with_pad(target_position, held);
        }
        else
        {
            FieldVec4A place = g_field_context_ref->context->camera->focus.target_position;
            move_with_pad(place, held);

            g_field_context_ref->context->camera->focus.target_position = place;
        }

        break;

    case CAMERA_MODE_ORBIT:
        if (!(held & PAD_L1))
        {
            if (held & PAD_UP)
            {
                this->offset.y += DEBUG_CAMERA_STEP;
            }

            if (held & PAD_DOWN)
            {
                this->offset.y -= DEBUG_CAMERA_STEP;
            }

            if (held & PAD_LEFT)
            {
                this->offset.z += DEBUG_CAMERA_STEP;
            }

            if (held & PAD_RIGHT)
            {
                this->offset.z -= DEBUG_CAMERA_STEP;
            }

            if (!g_field_context_ref->context->debug_state->paused)
            {
                if (held & PAD_TRIANGLE)
                {
                    zoom_goal += DEBUG_ZOOM_STEP;
                }

                if (held & PAD_CROSS)
                {
                    zoom_goal -= DEBUG_ZOOM_STEP;
                }
            }
        }
        else
        {
            if (held & PAD_UP)
            {
                this->offset.y -= DEBUG_CAMERA_STEP;
            }

            if (held & PAD_DOWN)
            {
                this->offset.y += DEBUG_CAMERA_STEP;
            }

            if (held & PAD_LEFT)
            {
                this->offset.z -= DEBUG_CAMERA_STEP;
            }

            if (held & PAD_RIGHT)
            {
                this->offset.z += DEBUG_CAMERA_STEP;
            }

            this->offset.w = 1.0f;
            FieldVec4B place;
            lib_transform_vector(&yaw_matrix, &this->offset, &place);
            place = reinterpret_cast<const FieldVec4B&>(current_position) - place;
            ResidentContextRef* ref = g_field_context_ref;
            ref->context->camera->focus.target_position = place;
        }

        break;
    }
}

/**
 * @brief Test whether the map is loaded and running, with no menu open.
 * @return True when it is.
 */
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
    kind = MOTION_KIND_CAMERA;
    roll = 0.0f;
    zoom = 1.0f;
    saved_roll = roll_goal = roll;
    saved_zoom = zoom_goal = zoom;
    turn_duration = CAMERA_TURN_TIME;
    zoom_curve = 0;
    offset = FieldVec4A(0.0f, CAMERA_DEFAULT_HEIGHT, CAMERA_DEFAULT_DISTANCE, 1.0f);
    attached_heading = 0;
    rotation.set(FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f));
    turn_start.set(FieldVec4B(0.0f, 1.0f, 0.0f, 0.0f));
    orientation.set(FieldVec4B(0.0f, 1.0f, 0.0f, 0.0f));
    sway_target.set(FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f));
    sway_velocity.set(FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f));
    turn_progress = 1.0f;
    script_flag = 1;
    swaying = 0;
    unk12C = 0;
    lean_mode = CAMERA_LEAN_NONE;
    zoom_curve = 0;
    yaw_matrix.set_identity();
}
