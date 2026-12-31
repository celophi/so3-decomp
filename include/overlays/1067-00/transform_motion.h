#ifndef SO3_OVERLAYS_1067_00_TRANSFORM_MOTION_H
#define SO3_OVERLAYS_1067_00_TRANSFORM_MOTION_H

#include "types.h"
#include "overlays/1067-00/PhysicSimulationCharacter.h"

class FieldTransformMotion;
class LibPositionTransform;
struct FieldVec4A;
struct FieldVec4B;

/** Which of the field camera's two motions a FieldTransformMotion is. */
enum FieldTransformMotionKind
{
    MOTION_KIND_CAMERA,
    MOTION_KIND_FOCUS
};

/** How a motion takes up a new transform; the queued camera switches take these too. */
enum FieldAttachFlags
{
    ATTACH_PLACE_CAMERA = 1,
    ATTACH_EASE_TURN = 2,
    ATTACH_EASE_ALL = 4,
    ATTACH_KEEP_SAVED_POSITION = 8
};

/** Command list of a FieldTransformMotion; its commands act on that motion or on the field camera. */
class FieldMotionCommandList : public FieldCommandList
{
public:
    FieldMotionCommandList()
    {
    }

    virtual ~FieldMotionCommandList();

    FieldTransformMotion* motion;
};

/**
 * Base of the field camera's two motions (FieldCameraMotion, and FieldFollowMotion for the point it looks at): a
 * position easing toward a target, optionally along a track. The derived motions copy it to the attached transform. Its
 * virtual pointer follows the data.
 */
class FieldTransformMotion
{
public:
    /** @brief Start with no transform, lists, movement or state bits. */
    FieldTransformMotion();

    // TODO: I think the compiler wrote this copy originally. Its own copy matches when every vector is a FieldVec4B, but the
    // constructor only matches with FieldVec4A.
    /**
     * @brief Copy the motion state.
     * @param other Motion to copy.
     * @return This motion.
     */
    FieldTransformMotion& operator=(const FieldTransformMotion& other)
    {
        attached_transform = other.attached_transform;
        commands = other.commands;
        track = other.track;
        reinterpret_cast<FieldVec4B&>(current_position) = other.current_position;
        reinterpret_cast<FieldVec4B&>(sway_offset) = other.sway_offset;
        reinterpret_cast<FieldVec4B&>(target_position) = other.target_position;
        reinterpret_cast<FieldVec4B&>(shake_offset) = other.shake_offset;
        reinterpret_cast<FieldVec4B&>(target_offset) = other.target_offset;
        saved_translation = other.saved_translation;
        motion_flags = other.motion_flags;
        height_time = other.height_time;
        height_rate = other.height_rate;
        height_end = other.height_end;
        kind = other.kind;
        reinterpret_cast<u8*>(this)[0x81] = reinterpret_cast<const u8*>(&other)[0x81];
        return *this;
    }

    /** @brief Create the track and the command list once, on the field's heap. */
    void create_lists();

    /**
     * @brief Move a value a frame-scaled fraction of the way toward a target.
     * @param target Value to reach.
     * @param value Value to move.
     * @param threshold Smallest step, before scaling, that is still taken; smaller steps snap to the target.
     * @param speed Step scale.
     * @return True when the value moved and has not reached the target yet.
     */
    bool approach_value(float target, float* value, float threshold, float speed);

    LibPositionTransform* attached_transform;
    FieldMotionCommandList* commands;
    FieldCameraMotionTrack* track;
    FieldVec4A current_position;
    FieldVec4A sway_offset;
    FieldVec4A target_position;
    FieldVec4A shake_offset;
    FieldVec4A target_offset;
    FieldVec4B saved_translation;
    u32 motion_flags;
    float height_time;
    float height_rate;
    float height_end;
    u8 kind;
    u8 on_track : 1;
    u8 lists_created : 1;
    u8 paused : 1;

    virtual ~FieldTransformMotion();

    virtual void update_motion();

    virtual void attach_transform(LibPositionTransform* source, u32 flags);

    virtual void reset_motion();

    virtual void start_track();

    virtual bool is_busy() const;

    /**
     * @brief Ease the motion's height to a target; the base motion ignores it.
     * @param target Height to reach.
     * @param duration Frames the change takes.
     */
    virtual void set_height_target(float target, float duration);
};

/** @brief Detach the transform, empty the command list and clear the sway and shake. */
inline void FieldTransformMotion::reset_motion()
{
    attached_transform = 0;
    create_lists();
    commands->release_nodes();
    commands->delay = 0.0f;
    sway_offset = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    shake_offset = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

#endif
