#ifndef SO3_OVERLAYS_1067_00_CAMERA_COMMANDS_H
#define SO3_OVERLAYS_1067_00_CAMERA_COMMANDS_H

#include "types.h"
#include "overlays/1067-00/rigid_body.h"

class FieldCameraMotion;
class FieldTransformMotion;
struct FieldMotion2;
struct FieldMotionC8;
struct FieldVec4A;
struct FieldVec4B;

/**
 * @brief FieldTransformMotion's height target handler, which ignores the request; the derived motions replace it.
 * @param object Motion.
 */
void ignore_height_target(void* object);

/**
 * @brief Turn the camera motion's yaw by an angle, wrapped to [0, 2pi): over a duration, or at once by rebuilding the
 * matrix and placing the camera at the field origin plus its rotated offset.
 * @param object Camera motion.
 * @param angle Angle to add to the yaw.
 * @param duration Time the turn takes; zero or less applies it at once.
 */
void turn_yaw(FieldCameraMotion* object, float angle, float duration);

/**
 * View of FieldCameraMotion's zoom values for set_zoom_target: current is zoom, previous zoom_goal, then zoom_time,
 * zoom_rate and zoom_end.
 */
struct FieldMotionC8
{
    /**
     * @brief Ease the camera's zoom to a target, or set it at once for a zero duration.
     * @param target Zoom to reach.
     * @param duration Frames the change takes.
     */
    void set_zoom_target(float target, float duration);

    u8 pad00[0x70];
    u32 flags;
    u8 pad74[0x3C];
    float current;
    float previous;
    u8 padB8[4];
    float duration;
    float change;
    float target;
};

/** Camera command: turn the camera's yaw by an angle over a duration. */
class FieldTurnYawCommand : public FieldCommandNode
{
public:
    /**
     * @brief Set the command code and operands.
     * @param duration Frames the turn takes.
     * @param target Angle to turn by, in radians.
     */
    FieldTurnYawCommand(float duration, float target)
    {
        code = 0x3004D;
        this->duration = duration;
        angle = target;
    }

    virtual ~FieldTurnYawCommand();

    /**
     * @brief Turn the camera's yaw by the angle and put the camera back in its default mode.
     * @return Always one.
     */
    virtual s32 execute();

    float duration;
    float angle;
};

/** Camera command: ease the camera's roll to an angle. */
class FieldSetRollCommand : public FieldCommandNode
{
public:
    /**
     * @brief Set the command code and operands.
     * @param duration Frames the change takes.
     * @param target Roll angle, in radians.
     */
    FieldSetRollCommand(float duration, float target)
    {
        code = 0x3004E;
        this->duration = duration;
        roll = target;
    }

    virtual ~FieldSetRollCommand();

    /**
     * @brief Ease the camera's roll to the target angle.
     * @return Always one.
     */
    virtual s32 execute();

    float duration;
    float roll;
};

/** Camera command: ease the list motion's height to a target. */
class FieldSetHeightCommand : public FieldCommandNode
{
public:
    /**
     * @brief Set the command code and operands.
     * @param duration Frames the change takes.
     * @param target Height to reach.
     */
    FieldSetHeightCommand(float duration, float target)
    {
        code = 0x3004F;
        this->duration = duration;
        height = target;
    }

    virtual ~FieldSetHeightCommand();

    /**
     * @brief Ease the list motion's height to the target and put the camera back in its default mode.
     * @return Always one.
     */
    virtual s32 execute();

    float duration;
    float height;
};

/** Camera command: ease the camera's ground distance to a target. */
class FieldSetDistanceCommand : public FieldCommandNode
{
public:
    /**
     * @brief Set the command code and operands.
     * @param duration Frames the change takes.
     * @param target Ground distance to reach.
     */
    FieldSetDistanceCommand(float duration, float target)
    {
        code = 0x30050;
        this->duration = duration;
        distance = target;
    }

    virtual ~FieldSetDistanceCommand();

    /**
     * @brief Ease the camera's ground distance to the target and put the camera back in its default mode.
     * @return Always one.
     */
    virtual s32 execute();

    float duration;
    float distance;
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

/** Camera command: once an event runs, hold the list for a number of frames. */
class FieldEventDelayCommand : public FieldCommandNode
{
public:
    /**
     * @brief Set the command code and delay.
     * @param duration Frames to hold the list.
     */
    FieldEventDelayCommand(u32 duration)
    {
        code = 0x30076;
        delay_frames = duration;
    }

    virtual ~FieldEventDelayCommand();

    /**
     * @brief Wait for an event, then hold the list for the stored number of frames.
     * @return One once an event runs, otherwise zero.
     */
    virtual s32 execute();

    u32 delay_frames;
};

/** Camera command: once an event runs, start the list motion along its track. */
class FieldStartMotionTrackCommand : public FieldCommandNode
{
public:
    /** @brief Set the command code. */
    FieldStartMotionTrackCommand()
    {
        code = 0x30078;
    }

    virtual ~FieldStartMotionTrackCommand();

    /**
     * @brief Wait for an event, then start the list motion along its track.
     * @return One once an event runs, otherwise zero.
     */
    virtual s32 execute();
};

/** Camera command: move the list motion's target position, at once or easing toward it. */
class FieldSetTargetPositionCommand : public FieldCommandNode
{
public:
    /**
     * @brief Set the command code, flags and position.
     * @param flags Bit 0 eases toward the position; otherwise the motion jumps there.
     * @param value Target position.
     */
    FieldSetTargetPositionCommand(u8 flags, const FieldVec4A& value)
    {
        code = 0x30049;
        options = flags;
        position = value;
    }

    virtual ~FieldSetTargetPositionCommand();

    /**
     * @brief During an event, set the motion's target position (and stop it following an object); without flag bit 0
     * also move it there at once and refresh the sound listener and the view.
     * @return Always one.
     */
    virtual s32 execute();

    FieldVec4A position;
    u8 options;
};

/** Camera command: wait until the list motion has finished moving. */
class FieldWaitMotionCommand : public FieldCommandNode
{
public:
    /** @brief Set the command code. */
    FieldWaitMotionCommand()
    {
        code = 0x30052;
    }

    virtual ~FieldWaitMotionCommand();

    /**
     * @brief Wait until the list's motion has finished moving.
     * @return Zero while it is busy (checking again next frame), otherwise one.
     */
    virtual s32 execute();
};

/** Camera command: ease the camera offset to a new length, keeping its elevation angle. */
class FieldSetOffsetLengthCommand : public FieldCommandNode
{
public:
    /**
     * @brief Set the command code and operands.
     * @param duration Frames the change takes.
     * @param magnitude Offset length to reach.
     */
    FieldSetOffsetLengthCommand(float duration, float magnitude)
    {
        code = 0x3007E;
        this->duration = duration;
        length = magnitude;
    }

    virtual ~FieldSetOffsetLengthCommand();

    /**
     * @brief Ease the camera's ground distance and height to the length's cosine and sine parts at the current
     * elevation angle, and put the camera back in its default mode.
     * @return Always one.
     */
    virtual s32 execute();

    float duration;
    float length;
};

/**
 * Base of the field camera's two motions (FieldCameraMotion, and FieldFollowMotion for the point it looks at): a
 * position easing toward a target, optionally along a track, that it copies to an attached transform. Its virtual
 * pointer follows the data.
 */
class FieldTransformMotion
{
public:
    /** @brief Clear the source, the lists, the motion vectors and the state bits. */
    FieldTransformMotion();

    // TODO: The vectors go through FieldVec4B here, so most of these members are probably FieldVec4B.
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

    /** @brief Create the interpolation and command lists once, on the field's allocation heap. */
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
    u8 unk0c[4];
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
    u8 interpolating : 1;
    u8 lists_created : 1;
    u8 unk81_2 : 1;
    u8 unk81_3_7 : 5;
    u8 unk82[2];

    virtual ~FieldTransformMotion();

    virtual void update_motion();

    virtual void follow_transform(void* source, u32 flags);

    virtual void reset_motion();

    virtual void start_interpolation();

    virtual bool is_busy() const;

    /**
     * @brief Ease the motion's height to a target; the base motion ignores it.
     * @param target Height to reach.
     * @param duration Frames the change takes.
     */
    virtual void set_height_target(float target, float duration);
};

/** @brief Drop the source, create the lists if needed and reset the command list and the motion offsets. */
inline void FieldTransformMotion::reset_motion()
{
    attached_transform = 0;
    create_lists();
    commands->release_nodes();
    commands->delay = 0.0f;
    sway_offset = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    shake_offset = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/** Camera command: during an event, rebuild the list motion's track from the keys, optionally with timing pairs. */
class FieldSetMotionTrackCommand : public FieldAppendTrackKeysCommand
{
public:
    /** @brief Set the command code and clear the timing pairs. */
    FieldSetMotionTrackCommand()
    {
        code = 0x3004C;
        timing_pairs = 0;
    }

    virtual ~FieldSetMotionTrackCommand();

    /**
     * @brief Wait for an event, then rebuild the track from the keys and set its timing.
     * @return One when done, zero while waiting for an event or while the motion has no track.
     */
    virtual s32 execute();

    void* timing_pairs;
    float timing_first;
    float timing_second;
    s32 timing_pair_count;
};

/** Camera command: ease the camera's zoom to a target. */
class FieldSetZoomCommand : public FieldCommandNode
{
public:
    /**
     * @brief Set the command code and operands.
     * @param duration Frames the change takes; zero sets the zoom at once.
     * @param target Zoom to reach.
     */
    FieldSetZoomCommand(float duration, float target)
    {
        code = 0x3007F;
        this->duration = duration;
        zoom = target;
    }

    virtual ~FieldSetZoomCommand();

    /**
     * @brief Ease the camera's zoom to the target, or set it at once for a zero duration.
     * @return Always one.
     */
    virtual s32 execute();

    float duration;
    float zoom;
};

/** Camera command: rebuild the camera's zoom curve from points borrowed from the script and ease the zoom along it. */
class FieldZoomCurveCommand : public FieldCommandNode
{
public:
    /** @brief Set the command code and clear the borrowed points. */
    FieldZoomCurveCommand()
    {
        code = 0x3009C;
        points = 0;
    }

    virtual ~FieldZoomCurveCommand();

    /**
     * @brief Rebuild the zoom curve from the points, framed by (0, 0) and (1, 1), and start easing the zoom along it.
     * @return Always one.
     */
    virtual s32 execute();

    s32 point_count;
    float zoom;
    float duration;
    FieldTimingPoint* points;
};

/** Camera command: ease the camera's near fog to a target. */
class FieldSetNearFogCommand : public FieldCommandNode
{
public:
    /**
     * @brief Set the command code and operands.
     * @param first Near fog fraction to reach.
     * @param second Frames the change takes.
     */
    FieldSetNearFogCommand(float first, float second)
    {
        code = 0x300C1;
        near_fog = first;
        duration = second;
    }

    virtual ~FieldSetNearFogCommand();

    /**
     * @brief Ease the camera's near fog to the target.
     * @return Always one.
     */
    virtual s32 execute();

    float near_fog;
    float duration;
};

/** View of FieldCameraMotion's offset and distance values for set_distance_target: unkf4/current are offset.y/z. */
struct FieldMotion2 {
    /**
     * @brief Ease the camera offset's ground distance to a target over a duration.
     * @param target Distance to reach, or FLT_MAX for the followed camera's distance.
     * @param duration Frames the change takes.
     */
    void set_distance_target(float target, float duration);

    u8 pad00[0x70]; u32 flags;
    u8 pad74[0x80]; float unkf4; float current;
    u8 padFC[0xC]; float fallback;
    u8 pad10C[0x14]; float duration;
    float change;
    float target;
};

#endif
