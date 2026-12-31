#ifndef SO3_OVERLAYS_1067_00_CAMERA_COMMANDS_H
#define SO3_OVERLAYS_1067_00_CAMERA_COMMANDS_H

#include "types.h"
#include "overlays/1067-00/CharacterCommand.h"
#include "overlays/1067-00/transform_motion.h"

/** Codes of queued camera commands: 0x30000 plus the opcode of the script command that queues them. */
enum FieldCameraCommandCodes
{
    CAMERA_COMMAND_SET_TARGET_POSITION = 0x30049,
    CAMERA_COMMAND_SET_TRACK = 0x3004C,
    CAMERA_COMMAND_TURN_YAW = 0x3004D,
    CAMERA_COMMAND_SET_ROLL = 0x3004E,
    CAMERA_COMMAND_SET_HEIGHT = 0x3004F,
    CAMERA_COMMAND_SET_DISTANCE = 0x30050,
    CAMERA_COMMAND_WAIT_MOTION = 0x30052,
    CAMERA_COMMAND_DELAY = 0x30076,
    CAMERA_COMMAND_START_TRACK = 0x30078,
    CAMERA_COMMAND_SET_OFFSET_LENGTH = 0x3007E,
    CAMERA_COMMAND_SET_ZOOM = 0x3007F,
    CAMERA_COMMAND_ZOOM_CURVE = 0x3009C,
    CAMERA_COMMAND_SET_NEAR_FOG = 0x300C1
};

struct FieldVec4A;

#define CAMERA_POSITION_EASE 1

/** Camera command: turn the camera's yaw by an angle over a duration. */
class FieldTurnYawCommand : public FieldCommandNode
{
public:
    /**
     * @brief Set the command code and operands.
     * @param duration Frames the turn takes.
     * @param angle Angle to turn by, in radians.
     */
    FieldTurnYawCommand(float duration, float angle)
    {
        code = CAMERA_COMMAND_TURN_YAW;
        this->duration = duration;
        this->angle = angle;
    }

    virtual ~FieldTurnYawCommand();

    /**
     * @brief Turn the camera's yaw by the angle and put the camera back in orbit mode.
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
     * @param roll Roll angle, in radians.
     */
    FieldSetRollCommand(float duration, float roll)
    {
        code = CAMERA_COMMAND_SET_ROLL;
        this->duration = duration;
        this->roll = roll;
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
     * @param height Height to reach; CAMERA_USE_ATTACHED_OFFSET stands for the scene camera's own.
     */
    FieldSetHeightCommand(float duration, float height)
    {
        code = CAMERA_COMMAND_SET_HEIGHT;
        this->duration = duration;
        this->height = height;
    }

    virtual ~FieldSetHeightCommand();

    /**
     * @brief Ease the list motion's height to the target and put the camera back in orbit mode.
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
     * @param distance Ground distance to reach, or CAMERA_USE_ATTACHED_OFFSET for the scene camera's own.
     */
    FieldSetDistanceCommand(float duration, float distance)
    {
        code = CAMERA_COMMAND_SET_DISTANCE;
        this->duration = duration;
        this->distance = distance;
    }

    virtual ~FieldSetDistanceCommand();

    /**
     * @brief Ease the camera's ground distance to the target and put the camera back in orbit mode.
     * @return Always one.
     */
    virtual s32 execute();

    float duration;
    float distance;
};

/** Camera command: once an event runs, hold the list for a number of frames. */
class FieldEventDelayCommand : public FieldCommandNode
{
public:
    /**
     * @brief Set the command code and delay.
     * @param frames Frames to hold the list.
     */
    FieldEventDelayCommand(u32 frames)
    {
        code = CAMERA_COMMAND_DELAY;
        delay_frames = frames;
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
        code = CAMERA_COMMAND_START_TRACK;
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
     * @brief Set the command code, options and position.
     * @param options CAMERA_POSITION_EASE or zero.
     * @param position Target position.
     */
    FieldSetTargetPositionCommand(u8 options, const FieldVec4A& position)
    {
        code = CAMERA_COMMAND_SET_TARGET_POSITION;
        this->options = options;
        this->position = position;
    }

    virtual ~FieldSetTargetPositionCommand();

    /**
     * @brief During an event, put the camera in free mode and set the motion's target position; without
     * CAMERA_POSITION_EASE the motion jumps there.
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
        code = CAMERA_COMMAND_WAIT_MOTION;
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
     * @param length Offset length to reach.
     */
    FieldSetOffsetLengthCommand(float duration, float length)
    {
        code = CAMERA_COMMAND_SET_OFFSET_LENGTH;
        this->duration = duration;
        this->length = length;
    }

    virtual ~FieldSetOffsetLengthCommand();

    /**
     * @brief Ease the camera's ground distance and height to the length's cosine and sine parts at the current
     * elevation angle, and put the camera back in orbit mode.
     * @return Always one.
     */
    virtual s32 execute();

    float duration;
    float length;
};

/** One key of a camera track as the script stores it; ticks counts from the previous key. */
struct FieldCameraTrackKey
{
    u32 ticks;
    float position[3];
    float in_tangent[3];
    float out_tangent[3];
};

/** Camera command: during an event, rebuild the list motion's track from the keys, optionally with a timing curve. */
class FieldSetMotionTrackCommand : public FieldAppendTrackKeysCommand
{
public:
    /** @brief Set the command code and clear the timing points. */
    FieldSetMotionTrackCommand()
    {
        code = CAMERA_COMMAND_SET_TRACK;
        timing_points = 0;
    }

    virtual ~FieldSetMotionTrackCommand();

    /**
     * @brief Wait for an event, then put the camera in free mode and rebuild the track from the keys and its timing.
     * @return One when done, zero while waiting for an event or while the motion has no track.
     */
    virtual s32 execute();

    FieldTimingPoint* timing_points;
    float timing_duration;
    float timing_length;
    s32 timing_point_count;
};

/** Camera command: ease the camera's zoom to a target. */
class FieldSetZoomCommand : public FieldCommandNode
{
public:
    /**
     * @brief Set the command code and operands.
     * @param duration Frames the change takes; zero sets the zoom at once.
     * @param zoom Zoom to reach.
     */
    FieldSetZoomCommand(float duration, float zoom)
    {
        code = CAMERA_COMMAND_SET_ZOOM;
        this->duration = duration;
        this->zoom = zoom;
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
        code = CAMERA_COMMAND_ZOOM_CURVE;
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
     * @param near_fog Near fog fraction to reach.
     * @param duration Frames the change takes.
     */
    FieldSetNearFogCommand(float near_fog, float duration)
    {
        code = CAMERA_COMMAND_SET_NEAR_FOG;
        this->near_fog = near_fog;
        this->duration = duration;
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

#endif
