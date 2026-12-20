#include "include_asm.h"
#include "overlays/1067-00/field_frame.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_camera.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/camera_commands.h"
#include "overlays/1067-00/script_object.h"

/**
 * @brief Return the field camera.
 * @return The field context's camera.
 */
static inline FieldCamera* field_camera()
{
    return g_field_context_ref->context->camera;
}

/** @brief Destroy the command and detach its inherited node. */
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
    s32 count = point_count + 2;
    FieldEasedValue* curve = camera->motion.zoom_curve;
    FieldTimingPoint* point;
    s32 i;
    FieldCameraMotion* zoom_motion = &camera->motion;
    curve->FieldComponentCurve::count = 0;
    delete[] curve->FieldComponentCurve::points;
    curve->FieldComponentCurve::points = 0;
    curve->FieldComponentCurve::points = new (0) FieldVec4B[count];
    (&curve->curve())->add_point(0.0f, 0.0f);
    point = points;

    for (i = 0; i < point_count; i++)
    {
        (&curve->curve())->add_point(point->position, point->value);
        point++;
    }

    (&curve->curve())->add_point(1.0f, 1.0f);
    (&curve->curve())->build_spline();
    curve->start(zoom_motion->zoom, zoom, duration);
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
 * get the length's cosine and sine parts. Puts the camera back in its default mode.
 * @return Always one.
 */
s32 FieldSetOffsetLengthCommand::execute()
{
    FieldCamera* camera = g_field_context_ref->context->camera;
    FieldMotion2* motion = reinterpret_cast<FieldMotion2*>(&camera->motion);
    float angle = atan2f(motion->unkf4, motion->current);
    float distance = length * lib_cosine(angle);
    float height = length * lib_sine_degree9(angle);
    motion->set_distance_target(distance, duration);
    reinterpret_cast<FieldTransformMotion*>(motion)->set_height_target(height, duration);
    camera->mode = 0;
    return 1;
}

/**
 * @brief Wait until the list's motion has finished moving.
 * @return Zero while it is busy (checking again next frame), otherwise one.
 */
s32 FieldWaitMotionCommand::execute()
{
    if (static_cast<FieldMotionCommandList*>(owner)->motion->is_busy())
    {
        static_cast<FieldMotionCommandList*>(owner)->delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Ease the camera's ground distance to the target and put the camera back in its default mode.
 * @return Always one.
 */
s32 FieldSetDistanceCommand::execute()
{
    FieldCamera* camera = field_camera();
    reinterpret_cast<FieldMotion2*>(&camera->motion)->set_distance_target(distance, duration);
    camera->mode = 0;
    return 1;
}

/**
 * @brief Ease the list motion's height to the target and put the camera back in its default mode.
 * @return Always one.
 */
s32 FieldSetHeightCommand::execute()
{
    static_cast<FieldMotionCommandList*>(owner)->motion->set_height_target(height, duration);
    field_camera()->mode = 0;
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
 * @brief Turn the camera's yaw by the angle and put the camera back in its default mode.
 * @return Always one.
 */
s32 FieldTurnYawCommand::execute()
{
    FieldCamera* camera = field_camera();
    turn_yaw(&camera->motion, angle, duration);
    camera->mode = 0;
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

    static_cast<FieldMotionCommandList*>(owner)->delay = (float)delay_frames;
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

    static_cast<FieldMotionCommandList*>(owner)->motion->start_interpolation();
    return 1;
}

/**
 * Script record of one camera track key: its whole-number key and the three points FieldSetMotionTrackCommand appends
 * under it.
 */
struct FieldCameraTrackKeyRecord
{
    u32 key;
    float first[3];
    float second[3];
    float third[3];
};

/**
 * @brief Append a keyed node holding three vectors to the track, taking the vectors by reference.
 * @param track Track to append to.
 * @param first First vector.
 * @param second Second vector.
 * @param third Third vector.
 * @param key Node key.
 */
static inline void append_track_key(FieldMotionTrack* track, const FieldVec4A& first, const FieldVec4A& second,
                                    const FieldVec4A& third, float key)
{
    track->append(&first, &second, &third, key);
}

/**
 * @brief Rebuild the owner's track from the retained records, then apply the second buffer.
 * @return One when complete, zero while the field holds its messages back or the owner has no track.
 */
s32 FieldSetMotionTrackCommand::execute()
{
    FieldCameraTrackKeyRecord* record;
    s32 i;

    if (!g_field_context_ref->context->script->event_active)
    {
        return 0;
    }

    field_camera()->mode = 1;
    FieldCameraMotionTrack* track = static_cast<FieldMotionCommandList*>(owner)->motion->track;
    track->clear();

    if (track)
    {
        record = static_cast<FieldCameraTrackKeyRecord*>(records);

        for (i = 0; i < record_count; i++)
        {
            float key = record->key;
            FieldVec4A first;
            first = FieldVec4A(record->first[0], record->first[1], record->first[2], 1.0f);
            FieldVec4A second;
            second = FieldVec4A(record->second[0], record->second[1], record->second[2], 1.0f);
            FieldVec4A third;
            third = FieldVec4A(record->third[0], record->third[1], record->third[2], 1.0f);
            append_track_key(track, first, second, third, key);
            record++;
        }

        if (timing_pairs)
        {
            field_camera_track_set_timing(reinterpret_cast<FieldCameraTrackTiming*>(track), timing_pairs, timing_pair_count, timing_first, timing_second);
        }

        return 1;
    }

    static_cast<FieldMotionCommandList*>(owner)->delay = 1.0f;
    return 0;
}

/**
 * @brief Apply the retained motion vector when resident state is ready.
 * @return Always one.
 */
s32 FieldSetTargetPositionCommand::execute()
{
    if (!g_field_context_ref->context->script->event_active)
    {
        return 1;
    }

    FieldCamera* camera = field_camera();
    camera->mode = 1;
    FieldTransformMotion* motion = static_cast<FieldMotionCommandList*>(owner)->motion;
    motion->target_position = position;

    if (motion->kind == 1)
    {
        motion->motion_flags &= ~CAMERA_FOLLOWING_TARGET;
    }

    if (!(options & 1))
    {
        motion->current_position = position;
        resident_sound_set_listener(g_sound, camera->active_camera, 75.0f, 1000.0f);
        camera->view_dirty = 1;
    }

    return 1;
}

/** @brief Destroy the command node. */
FieldSetNearFogCommand::~FieldSetNearFogCommand()
{
}

/** @brief Destroy the command node. */
FieldSetZoomCommand::~FieldSetZoomCommand()
{
}

/** @brief Destroy the command node. */
FieldSetOffsetLengthCommand::~FieldSetOffsetLengthCommand()
{
}

/** @brief Destroy the command node. */
FieldWaitMotionCommand::~FieldWaitMotionCommand()
{
}

/** @brief Destroy the command node. */
FieldSetDistanceCommand::~FieldSetDistanceCommand()
{
}

/** @brief Destroy the command node. */
FieldSetHeightCommand::~FieldSetHeightCommand()
{
}

/** @brief Destroy the command node. */
FieldSetRollCommand::~FieldSetRollCommand()
{
}

/** @brief Destroy the command and detach its inherited node. */
FieldTurnYawCommand::~FieldTurnYawCommand()
{
}

/** @brief Destroy the timer command and its inherited node. */
FieldEventDelayCommand::~FieldEventDelayCommand()
{
}

/** @brief Destroy the command and its inherited node. */
FieldStartMotionTrackCommand::~FieldStartMotionTrackCommand()
{
}

/** @brief Destroy the command node and its inherited record buffer. */
FieldSetMotionTrackCommand::~FieldSetMotionTrackCommand()
{
}

/** @brief Destroy the vector command and its inherited node. */
FieldSetTargetPositionCommand::~FieldSetTargetPositionCommand()
{
}

/** @brief Start the interpolation from the current position and mark it running. */
void FieldTransformMotion::start_interpolation()
{
    track->rebuild(&current_position.x, 0);
    interpolating = 1;
}

/**
 * @brief Report whether the interpolation is running.
 * @return True while it runs.
 */
bool FieldTransformMotion::is_busy() const
{
    return interpolating != 0;
}

/**
 * @brief Move a value a frame-scaled fraction of the way toward a target.
 * @param target Value to reach.
 * @param value Value to move.
 * @param threshold Smallest step, before scaling, that is still taken; smaller steps snap to the target.
 * @param speed Step scale.
 * @return True when the value moved and has not reached the target yet.
 */
bool FieldTransformMotion::approach_value(float target, float* value, float threshold, float speed)
{
    float divisor;

    if (g_field_context_ref->context->script->event_active)
    {
        divisor = 10.0f;
    }
    else
    {
        divisor = 5.0f;
    }

    float delta = target - *value;

    if (delta == 0.0f)
    {
        return false;
    }

    float step = speed * (delta / divisor) * field_frame_ticks();
    float size = ee_abs(step);

    if (size < speed * (threshold / divisor) * field_frame_ticks())
    {
        *value = target;
        return false;
    }

    *value = *value + step;
    return true;
}

// TODO: This is inlined in this file but called from the others; a scoped auto_inline is the only way I've found to get
// both.
#pragma push
#pragma auto_inline on

/** @brief Create the interpolation and command lists once, on the field's allocation heap. */
void FieldTransformMotion::create_lists()
{
    if (!lists_created)
    {
        void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->field_heap);
        track = new (0) FieldCameraMotionTrack;
        commands = new (0) FieldMotionCommandList;
        resident_exchange_allocation_heap(heap);
        commands->motion = this;
        lists_created = 1;
    }
}
#pragma pop

/** @brief Create the lists if needed, update the command list, then step the position toward its interpolated target. */
void FieldTransformMotion::update_motion()
{
    create_lists();
    commands->update_nodes();

    if (paused)
    {
        return;
    }

    if (interpolating && track)
    {
        if (!g_field_context_ref->context->script->event_active)
        {
            track->clear();
            interpolating = 0;
        }
        else
        {
            FieldVec4B position = current_position;
            bool finished = track->advance(&position, 0);
            reinterpret_cast<FieldVec4B*>(&target_position)->set(position);

            if (finished)
            {
                track->clear();
                interpolating = 0;
            }
        }
    }

    FieldVec4B target = reinterpret_cast<const FieldVec4B&>(target_position) + reinterpret_cast<const FieldVec4B&>(sway_offset)
        + reinterpret_cast<const FieldVec4B&>(shake_offset);
    approach_value(target.x, &current_position.x, 0.1f, 1.0f);
    approach_value(target.y, &current_position.y, 0.1f, 1.0f);
    approach_value(target.z, &current_position.z, 0.1f, 1.0f);
    current_position.w = 1.0f;
}

/**
 * @brief Follow a new transform: hand the old one the current position, then take the new one's translation.
 * @param source Transform to follow, or null.
 * @param flags Unused.
 */
void FieldTransformMotion::follow_transform(void* source, u32 flags)
{
    if (paused)
    {
        return;
    }

    if (attached_transform)
    {
        attached_transform->set_translation_vector(reinterpret_cast<const LibVector4*>(&saved_translation));
    }

    attached_transform = static_cast<LibPositionTransform*>(source);

    if (attached_transform)
    {
        saved_translation = reinterpret_cast<const FieldVec4B&>(attached_transform->translation);
    }
}

FieldTransformMotion::~FieldTransformMotion()
{
    delete track;
    track = 0;
    delete commands;
    commands = 0;
}

FieldMotionCommandList::~FieldMotionCommandList()
{
}

/** @brief Release interpolation storage, then destroy the inherited list. */
FieldCameraMotionTrack::~FieldCameraMotionTrack()
{
    release_timing();
}

/** @brief Clear the source, the lists, the motion vectors and the state bits. */
FieldTransformMotion::FieldTransformMotion()
{
    attached_transform = 0;
    current_position = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    sway_offset = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    target_position = current_position;
    shake_offset = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    interpolating = 0;
    lists_created = 0;
    paused = 0;
    motion_flags = 0;
    kind = 0;
    track = 0;
    commands = 0;
}
