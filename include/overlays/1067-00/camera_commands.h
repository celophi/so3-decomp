#ifndef SO3_OVERLAYS_1067_00_CAMERA_COMMANDS_H
#define SO3_OVERLAYS_1067_00_CAMERA_COMMANDS_H

#include "types.h"
#include "overlays/1067-00/rigid_body.h"

class FieldCameraMotion;
struct FieldMotion2;
struct FieldMotionC8;
struct FieldMotionRotation210;
struct FieldVec4A;
struct FieldVec4B;

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_00207EE0(void* object);

void func_0020A600(FieldCameraMotion* object, float angle, float duration);

/** Partial motion state containing a target and change rate. */
struct FieldMotionC8
{
    /**
     * @brief Set or immediately apply the motion target.
     * @param target New target value.
     * @param duration Duration used for the rate.
     */
    void set_motion_target(float target, float duration);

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

/** Partial motion state used by the rotation command. */
struct FieldMotionRotation210
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    u8 unk20[0x10];
    FieldVec4A unk30;
    u8 unk40[0x30];
    u32 flags;
    u8 unk74[0x7C];
    FieldMatrix44 unkf0;
    u8 unk130[0x14];
    float unk144;
    u8 unk148[0x18];
    FieldVec4A unk160;
    FieldVec4A unk170;
    u32 unk180;
    float unk184;
    u8 unk188[0x48];
    FieldMatrix44 unk1d0;
};

/** Command node storing a motion target and duration. */
class FieldClass1513C0 : public FieldCommandNode
{
public:
    /**
     * @brief Set the command kind and operands.
     * @param duration Duration.
     * @param target Motion target.
     */
    FieldClass1513C0(float duration, float target)
    {
        unk18 = 0x3004D;
        unk1c = duration;
        unk20 = target;
    }

    virtual ~FieldClass1513C0();

    /**
     * @brief Begin the queued motion.
     * @return Always one.
     */
    virtual s32 execute();

    float unk1c;
    float unk20;
};

/** Command node storing a motion target and duration. */
class FieldClass1513A0 : public FieldCommandNode
{
public:
    /**
     * @brief Set the command kind and operands.
     * @param duration Duration.
     * @param target Motion target.
     */
    FieldClass1513A0(float duration, float target)
    {
        unk18 = 0x3004E;
        unk1c = duration;
        unk20 = target;
    }

    virtual ~FieldClass1513A0();

    /**
     * @brief Begin the queued motion.
     * @return Always one.
     */
    virtual s32 execute();

    float unk1c;
    float unk20;
};

/** Command node storing a motion target and duration. */
class FieldClass151380 : public FieldCommandNode
{
public:
    /**
     * @brief Set the command kind and operands.
     * @param duration Duration.
     * @param target Motion target.
     */
    FieldClass151380(float duration, float target)
    {
        unk18 = 0x3004F;
        unk1c = duration;
        unk20 = target;
    }

    virtual ~FieldClass151380();

    /**
     * @brief Begin the queued motion.
     * @return Always one.
     */
    virtual s32 execute();

    float unk1c;
    float unk20;
};

/** Command node storing a motion target and duration. */
class FieldClass151360 : public FieldCommandNode
{
public:
    /**
     * @brief Set the command kind and operands.
     * @param duration Duration.
     * @param target Motion target.
     */
    FieldClass151360(float duration, float target)
    {
        unk18 = 0x30050;
        unk1c = duration;
        unk20 = target;
    }

    virtual ~FieldClass151360();

    /**
     * @brief Begin the queued motion.
     * @return Always one.
     */
    virtual s32 execute();

    float unk1c;
    float unk20;
};

/** Command list retaining a pointer to its owning receiver. */
class FieldMotionCommandList : public FieldCommandList
{
public:
    FieldMotionCommandList()
    {
    }

    virtual ~FieldMotionCommandList();

    void* unk7c;
};

/** Command node that sets the owner timer after the resident state becomes ready. */
class FieldReadyTimerCommand : public FieldCommandNode
{
public:
    /**
     * @brief Set the command kind and duration.
     * @param duration Timer value.
     */
    FieldReadyTimerCommand(u32 duration)
    {
        unk18 = 0x30076;
        unk1c = duration;
    }

    virtual ~FieldReadyTimerCommand();

    /**
     * @brief Wait for readiness, then set the list timer.
     * @return One when ready, otherwise zero.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Command node that invokes its motion receiver after resident readiness. */
class FieldReadyInvokeCommand : public FieldCommandNode
{
public:
    /** @brief Set the command kind. */
    FieldReadyInvokeCommand()
    {
        unk18 = 0x30078;
    }

    virtual ~FieldReadyInvokeCommand();

    /**
     * @brief Wait for readiness and invoke the owner motion callback.
     * @return One when ready, otherwise zero.
     */
    virtual s32 execute();
};

/** Command node retaining a motion vector and flags. */
class FieldMotionVectorCommand : public FieldCommandNode
{
public:
    /**
     * @brief Set the command kind, flags, and vector.
     * @param flags Command flags.
     * @param value Vector to copy.
     */
    FieldMotionVectorCommand(u8 flags, const FieldVec4A& value)
    {
        unk18 = 0x30049;
        unk30 = flags;
        unk20 = value;
    }

    virtual ~FieldMotionVectorCommand();

    /**
     * @brief Apply the retained vector when resident state is ready.
     * @return One.
     */
    virtual s32 execute();

    FieldVec4A unk20;
    u8 unk30;
};

/** Command node that waits for its owning motion receiver. */
class FieldWaitMotionCommand : public FieldCommandNode
{
public:
    /** @brief Set the command kind. */
    FieldWaitMotionCommand()
    {
        unk18 = 0x30052;
    }

    virtual ~FieldWaitMotionCommand();

    /**
     * @brief Wait for the owner's motion state.
     * @return Zero while active, otherwise one.
     */
    virtual s32 execute();
};

/** Command node storing a planar magnitude and duration. */
class FieldPlanarMagnitudeCommand : public FieldCommandNode
{
public:
    /**
     * @brief Initialize the command kind and operands.
     * @param duration Duration.
     * @param magnitude Movement magnitude.
     */
    FieldPlanarMagnitudeCommand(float duration, float magnitude)
    {
        unk18 = 0x3007E;
        unk1c = duration;
        unk20 = magnitude;
    }

    virtual ~FieldPlanarMagnitudeCommand();

    /**
     * @brief Apply a queued planar movement at the current angle.
     * @return One.
     */
    virtual s32 execute();

    float unk1c;
    float unk20;
};

/** Partial motion interface whose virtual pointer follows the receiver's data. */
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
        unk00 = other.unk00;
        unk04 = other.unk04;
        unk08 = other.unk08;
        reinterpret_cast<FieldVec4B&>(unk10) = other.unk10;
        reinterpret_cast<FieldVec4B&>(unk20) = other.unk20;
        reinterpret_cast<FieldVec4B&>(unk30) = other.unk30;
        reinterpret_cast<FieldVec4B&>(unk40) = other.unk40;
        reinterpret_cast<FieldVec4B&>(unk50) = other.unk50;
        unk60 = other.unk60;
        unk70 = other.unk70;
        unk74 = other.unk74;
        unk78 = other.unk78;
        unk7c = other.unk7c;
        unk80 = other.unk80;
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

    LibPositionTransform* unk00;
    FieldMotionCommandList* unk04;
    FieldCameraMotionTrack* unk08;
    u8 unk0c[4];
    FieldVec4A unk10;
    FieldVec4A unk20;
    FieldVec4A unk30;
    FieldVec4A unk40;
    FieldVec4A unk50;
    FieldVec4B unk60;
    u32 unk70;
    float unk74;
    float unk78;
    float unk7c;
    u8 unk80;
    u8 unk81_0 : 1;
    u8 unk81_1 : 1;
    u8 unk81_2 : 1;
    u8 unk81_3_7 : 5;
    u8 unk82[2];

    virtual ~FieldTransformMotion();

    virtual void update_motion();

    virtual void follow_transform(void* source, u32 flags);

    virtual void reset_motion();

    virtual void start_interpolation();

    virtual bool is_busy() const;

    virtual void func_00207EE0(float target, float duration);
};

/** @brief Drop the source, create the lists if needed and reset the command list and the motion offsets. */
inline void FieldTransformMotion::reset_motion()
{
    unk00 = 0;
    create_lists();
    unk04->release_nodes();
    unk04->unk78 = 0.0f;
    unk20 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk40 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/** Command node retaining a second buffer and two float operands. */
class FieldSecondBufferCommand : public FieldRecordBufferCommand
{
public:
    /** @brief Set the command kind and clear the second buffer. */
    FieldSecondBufferCommand()
    {
        unk18 = 0x3004C;
        unk24 = 0;
    }

    virtual ~FieldSecondBufferCommand();

    /**
     * @brief Apply the retained records and second buffer.
     * @return One when complete.
     */
    virtual s32 execute();

    void* unk24;
    float unk28;
    float unk2c;
    s32 unk30;
};

/** Command node storing a target and duration. */
class FieldTargetDurationCommand : public FieldCommandNode
{
public:
    /**
     * @brief Initialize the command kind and operands.
     * @param duration Duration.
     * @param target Target value.
     */
    FieldTargetDurationCommand(float duration, float target)
    {
        unk18 = 0x3007F;
        unk1c = duration;
        unk20 = target;
    }

    virtual ~FieldTargetDurationCommand();

    /**
     * @brief Set or apply the target and complete the command.
     * @return One.
     */
    virtual s32 execute();

    float unk1c;
    float unk20;
};

/** Command node with a count and a borrowed array of float pairs. */
class FieldFloatPairsCommand : public FieldCommandNode
{
public:
    /** @brief Set the command kind and clear the borrowed array. */
    FieldFloatPairsCommand()
    {
        unk18 = 0x3009C;
        unk28 = 0;
    }

    virtual ~FieldFloatPairsCommand();

    /**
     * @brief Apply the queued curve command.
     * @return One when complete.
     */
    virtual s32 execute();

    s32 unk1c;
    float unk20;
    float unk24;
    FieldFloatPair8* unk28;
};

/** Command node storing a float value and duration. */
class FieldFloatDurationCommand : public FieldCommandNode
{
public:
    /**
     * @brief Set the command kind and float operands.
     * @param first First operand.
     * @param second Second operand.
     */
    FieldFloatDurationCommand(float first, float second)
    {
        unk18 = 0x300C1;
        unk1c = first;
        unk20 = second;
    }

    virtual ~FieldFloatDurationCommand();

    /**
     * @brief Apply the queued float command.
     * @return One when complete.
     */
    virtual s32 execute();

    float unk1c;
    float unk20;
};

struct FieldMotion2 {
    /**
     * @brief Set the first motion target and rate, substituting the fallback sentinel.
     * @param target New value or sentinel.
     * @param duration Duration used for the rate.
     */
    void func_00209BB0(float target, float duration);

    u8 pad00[0x70]; u32 flags;
    u8 pad74[0x80]; float unkf4; float current;
    u8 padFC[0xC]; float fallback;
    u8 pad10C[0x14]; float duration;
    float change;
    float target;
};

#endif
