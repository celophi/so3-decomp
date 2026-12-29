#include "overlays/1067-00/field_frame.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1070-00/debug_build.h"

extern const char g_camera_object_cpp_name[];

/** @brief Start moving along the track from the current position. */
void FieldTransformMotion::start_track()
{
    track->rebuild(&current_position.x, 0);
    on_track = 1;
}

/**
 * @brief Report whether the motion is on its track.
 * @return True until the track ends.
 */
bool FieldTransformMotion::is_busy() const
{
    return on_track != 0;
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
    float divisor = g_field_context_ref->context->script->event_active ? 10.0f : 5.0f;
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

    *value += step;
    return true;
}

// TODO: This is inlined in this file but called from the others; a scoped auto_inline is the only way I've found to get
// both.
#pragma push
#pragma auto_inline on

/** @brief Create the track and the command list once, on the field's heap. */
void FieldTransformMotion::create_lists()
{
    if (!lists_created)
    {
        void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->field_heap);
        track = new (99, g_camera_object_cpp_name) FieldCameraMotionTrack;
        commands = new (100, g_camera_object_cpp_name) FieldMotionCommandList;
        resident_exchange_allocation_heap(heap);
        commands->motion = this;
        lists_created = 1;
    }
}
#pragma pop

/** @brief Run the queued commands, move the target along the track, then ease the position toward it. */
void FieldTransformMotion::update_motion()
{
    create_lists();
    commands->update_nodes();

    if (on_track && track)
    {
        if (!g_field_context_ref->context->script->event_active)
        {
            track->clear();
            on_track = 0;
        }
        else
        {
            FieldVec4B position = current_position;
            bool finished = track->advance(&position, 0);
            target_position = position;

            if (finished)
            {
                track->clear();
                on_track = 0;
            }
        }
    }

    FieldVec4B target = reinterpret_cast<const FieldVec4B&>(target_position) + reinterpret_cast<const FieldVec4B&>(sway_offset)
        + reinterpret_cast<const FieldVec4B&>(shake_offset);
    FieldVec4A next = current_position;
    approach_value(target.x, &next.x, 0.1f, 1.0f);
    approach_value(target.y, &next.y, 0.1f, 1.0f);
    approach_value(target.z, &next.z, 0.1f, 1.0f);

    if (current_position.x != next.x)
    {
        current_position.x = next.x;
    }

    if (current_position.y != next.y)
    {
        current_position.y = next.y;
    }

    if (current_position.z != next.z)
    {
        current_position.z = next.z;
    }

    current_position.w = 1.0f;
}

/**
 * @brief Attach a new transform and save its position, giving the old one its own position back.
 * @param source Transform to move, or null.
 * @param flags Unused.
 */
void FieldTransformMotion::attach_transform(LibPositionTransform* source, u32 flags)
{
    if (attached_transform)
    {
        attached_transform->set_translation_vector(reinterpret_cast<const LibVector4*>(&saved_translation));
    }

    attached_transform = source;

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

/** @brief Release the timing, then destroy the inherited list. */
FieldCameraMotionTrack::~FieldCameraMotionTrack()
{
    release_timing();
}

/** @brief Start with no transform, lists, movement or state bits. */
FieldTransformMotion::FieldTransformMotion()
{
    attached_transform = 0;
    current_position = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    sway_offset = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    target_position = current_position;
    shake_offset = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    on_track = 0;
    lists_created = 0;
    motion_flags = 0;
    kind = MOTION_KIND_CAMERA;
    track = 0;
    commands = 0;
}
