#include "overlays/1067-00/field_frame.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_camera.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/camera_commands.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1070-00/debug_build.h"

/**
 * @brief Return the field camera.
 * @return The field context's camera.
 */
static inline FieldCamera* field_camera()
{
    return g_field_context_ref->context->camera;
}

/**
 * @brief Return the motion a command's list belongs to.
 * @param command Command in the list.
 * @return The list's motion.
 */
static inline FieldTransformMotion* list_motion(const FieldCommandNode* command)
{
    return static_cast<FieldMotionCommandList*>(command->owner)->motion;
}

FieldZoomCurveCommand::~FieldZoomCurveCommand()
{
}

/**
 * @brief Rebuild the camera's zoom curve from the borrowed points, framed by (0, 0) and (1, 1), and start easing the
 * zoom along it.
 * @return Always one.
 */
s32 FieldZoomCurveCommand::execute()
{
    FieldCamera* camera = field_camera();
    FieldEasedValue* curve = camera->motion.zoom_curve;
    s32 capacity = point_count + 2;
    FieldTimingPoint* point;
    s32 i;
    FieldCameraMotion* motion = &camera->motion;
    curve->allocate_points(capacity);
    curve->add_point(0.0f, 0.0f);
    point = points;

    for (i = 0; i < point_count; i++, point++)
    {
        curve->add_point(point->position, point->value);
    }

    curve->add_point(1.0f, 1.0f);
    curve->build_spline();
    curve->start(motion->zoom, zoom, duration);
    return 1;
}

/**
 * @brief Ease the camera's near fog to the target.
 * @return Always one.
 */
s32 FieldSetNearFogCommand::execute()
{
    field_camera()->motion.set_fog_target(near_fog, duration);
    return 1;
}

/**
 * @brief Ease the camera's zoom to the target, or set it at once for a zero duration.
 * @return Always one.
 */
s32 FieldSetZoomCommand::execute()
{
    field_camera()->motion.set_zoom_target(zoom, duration);
    return 1;
}

/**
 * @brief Ease the camera offset to a new length at its current elevation angle: the ground distance and the height
 * get the length's cosine and sine parts. Puts the camera back in orbit mode.
 * @return Always one.
 */
s32 FieldSetOffsetLengthCommand::execute()
{
    FieldCamera* camera = g_field_context_ref->context->camera;
    FieldCameraMotion* motion = &camera->motion;
    float angle = atan2f(motion->offset.y, motion->offset.z);
    float distance = length * lib_cosine(angle);
    float height = length * lib_sine_degree9(angle);
    motion->set_distance_target(distance, duration);
    motion->set_height_target(height, duration);
    camera->mode = CAMERA_MODE_ORBIT;
    return 1;
}

/**
 * @brief Wait until the list's motion has finished moving.
 * @return Zero while it is busy (checking again next frame), otherwise one.
 */
s32 FieldWaitMotionCommand::execute()
{
    if (list_motion(this)->is_busy())
    {
        static_cast<FieldMotionCommandList*>(owner)->delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Ease the camera's ground distance to the target and put the camera back in orbit mode.
 * @return Always one.
 */
s32 FieldSetDistanceCommand::execute()
{
    FieldCamera* camera = field_camera();
    camera->motion.set_distance_target(distance, duration);
    camera->mode = CAMERA_MODE_ORBIT;
    return 1;
}

/**
 * @brief Ease the list motion's height to the target and put the camera back in orbit mode.
 * @return Always one.
 */
s32 FieldSetHeightCommand::execute()
{
    list_motion(this)->set_height_target(height, duration);
    field_camera()->mode = CAMERA_MODE_ORBIT;
    return 1;
}

/**
 * @brief Ignore a height target; only the camera and follow motions ease their height.
 * @param target Height to reach.
 * @param duration Frames the change takes.
 */
void FieldTransformMotion::set_height_target(float target, float duration)
{
}

/**
 * @brief Ease the camera's roll to the target angle.
 * @return Always one.
 */
s32 FieldSetRollCommand::execute()
{
    field_camera()->motion.set_roll_target(roll, duration);
    return 1;
}

/**
 * @brief Turn the camera's yaw by the angle and put the camera back in orbit mode.
 * @return Always one.
 */
s32 FieldTurnYawCommand::execute()
{
    FieldCamera* camera = field_camera();
    camera->motion.turn_yaw(angle, duration);
    camera->mode = CAMERA_MODE_ORBIT;
    return 1;
}

/**
 * @brief Wait for an event, then hold the list for the stored number of frames.
 * @return One once an event runs, otherwise zero.
 */
s32 FieldEventDelayCommand::execute()
{
    if (!g_field_context_ref->context->script->event_active)
    {
        return 0;
    }

    static_cast<FieldMotionCommandList*>(owner)->delay = delay_frames;
    return 1;
}

/**
 * @brief Wait for an event, then start the list motion along its track.
 * @return One once an event runs, otherwise zero.
 */
s32 FieldStartMotionTrackCommand::execute()
{
    if (!g_field_context_ref->context->script->event_active)
    {
        return 0;
    }

    list_motion(this)->start_track();
    return 1;
}

/**
 * @brief Append a key to a track, taking the vectors by reference.
 * @param track Track to append to.
 * @param position Point the track passes through.
 * @param in_tangent Direction the track arrives with.
 * @param out_tangent Direction the track leaves with.
 * @param key Frames from the previous key.
 */
static inline void append_track_key(FieldMotionTrack* track, const FieldVec4A& position, const FieldVec4A& in_tangent,
                                    const FieldVec4A& out_tangent, float key)
{
    track->append(&position, &in_tangent, &out_tangent, key);
}

/**
 * @brief Wait for an event, then put the camera in free mode and rebuild the track from the keys and its timing.
 * @return One when done, zero while waiting for an event or while the motion has no track.
 */
s32 FieldSetMotionTrackCommand::execute()
{
    FieldCameraTrackKey* record;
    s32 i;

    if (!g_field_context_ref->context->script->event_active)
    {
        return 0;
    }

    field_camera()->mode = CAMERA_MODE_FREE;
    FieldCameraMotionTrack* track = list_motion(this)->track;
    track->clear();

    if (track)
    {
        record = static_cast<FieldCameraTrackKey*>(records);

        for (i = 0; i < record_count; i++, record++)
        {
            float ticks = record->ticks;
            FieldVec4A position;
            position = FieldVec4A(record->position[0], record->position[1], record->position[2], 1.0f);
            FieldVec4A in_tangent;
            in_tangent = FieldVec4A(record->in_tangent[0], record->in_tangent[1], record->in_tangent[2], 1.0f);
            FieldVec4A out_tangent;
            out_tangent = FieldVec4A(record->out_tangent[0], record->out_tangent[1], record->out_tangent[2], 1.0f);
            append_track_key(track, position, in_tangent, out_tangent, ticks);
        }

        if (timing_points)
        {
            track->set_timing(timing_points, timing_point_count, timing_duration, timing_length);
        }

        return 1;
    }

    static_cast<FieldMotionCommandList*>(owner)->delay = 1.0f;
    return 0;
}

/**
 * @brief During an event, put the camera in free mode and set the motion's target position; without
 * CAMERA_POSITION_EASE the motion jumps there.
 * @return Always one.
 */
s32 FieldSetTargetPositionCommand::execute()
{
    if (!g_field_context_ref->context->script->event_active)
    {
        return 1;
    }

    FieldCamera* camera = field_camera();
    camera->mode = CAMERA_MODE_FREE;
    FieldTransformMotion* motion = list_motion(this);
    motion->target_position = position;

    if (motion->kind == MOTION_KIND_FOCUS)
    {
        motion->motion_flags &= ~CAMERA_FOLLOWING_TARGET;
    }

    if (!(options & CAMERA_POSITION_EASE))
    {
        motion->current_position = position;
        resident_sound_set_listener(g_sound, camera->active_camera, PLACED_LISTENER_OFFSET, LISTENER_RANGE);
        camera->view_dirty = 1;
    }

    return 1;
}

FieldSetNearFogCommand::~FieldSetNearFogCommand()
{
}

FieldSetZoomCommand::~FieldSetZoomCommand()
{
}

FieldSetOffsetLengthCommand::~FieldSetOffsetLengthCommand()
{
}

FieldWaitMotionCommand::~FieldWaitMotionCommand()
{
}

FieldSetDistanceCommand::~FieldSetDistanceCommand()
{
}

FieldSetHeightCommand::~FieldSetHeightCommand()
{
}

FieldSetRollCommand::~FieldSetRollCommand()
{
}

FieldTurnYawCommand::~FieldTurnYawCommand()
{
}

FieldEventDelayCommand::~FieldEventDelayCommand()
{
}

FieldStartMotionTrackCommand::~FieldStartMotionTrackCommand()
{
}

FieldSetMotionTrackCommand::~FieldSetMotionTrackCommand()
{
}

FieldSetTargetPositionCommand::~FieldSetTargetPositionCommand()
{
}
