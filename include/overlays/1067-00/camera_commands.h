#ifndef SO3_OVERLAYS_1067_00_CAMERA_COMMANDS_H
#define SO3_OVERLAYS_1067_00_CAMERA_COMMANDS_H

#include "types.h"
#include "overlays/1067-00/rigid_body.h"

#ifdef __cplusplus
class FieldClass1514D0;
struct FieldMotion2;
struct FieldMotionC8;
struct FieldMotionRotation210;
struct FieldVec4A;
struct FieldVec4B;
#else
typedef struct FieldClass1514D0 FieldClass1514D0;
typedef struct FieldMotion2 FieldMotion2;
typedef struct FieldMotionC8 FieldMotionC8;
typedef struct FieldMotionRotation210 FieldMotionRotation210;
typedef struct FieldVec4A FieldVec4A;
typedef struct FieldVec4B FieldVec4B;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_00207EE0(void* object);

/**
 * @brief Set a target float and its change rate.
 * @param object Motion receiver.
 * @param target New target value.
 * @param duration Duration used for the rate.
 */
void func_00209780(FieldMotionF0* object, float target, float duration);

/**
 * @brief Set the first motion target and rate, substituting the fallback sentinel.
 * @param object Motion receiver.
 * @param target New value or sentinel.
 * @param duration Duration used for the rate.
 */
void func_00209BB0(FieldMotion2* object, float target, float duration);

/**
 * @brief Set or immediately apply the motion target.
 * @param object Motion receiver.
 * @param target New target value.
 * @param duration Duration used for the rate.
 */
void func_00209C90(FieldMotionC8* object, float target, float duration);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

extern "C" void func_0020A600(FieldClass1514D0* object, float angle, float duration);

/** Partial motion state containing a target and change rate. */
struct FieldMotionC8
{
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
class FieldClass1513C0 : public FieldClass150440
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
class FieldClass1513A0 : public FieldClass150440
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
class FieldClass151380 : public FieldClass150440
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
class FieldClass151360 : public FieldClass150440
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
class FieldClass151490 : public FieldClass152FA0
{
public:
    FieldClass151490()
    {
    }

    virtual ~FieldClass151490();

    void* unk7c;
};

/** Command node that sets the owner timer after the resident state becomes ready. */
class FieldClass1513E0 : public FieldClass150440
{
public:
    /**
     * @brief Set the command kind and duration.
     * @param duration Timer value.
     */
    FieldClass1513E0(u32 duration)
    {
        unk18 = 0x30076;
        unk1c = duration;
    }

    virtual ~FieldClass1513E0();

    /**
     * @brief Wait for readiness, then set the list timer.
     * @return One when ready, otherwise zero.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Command node that invokes its motion receiver after resident readiness. */
class FieldClass151400 : public FieldClass150440
{
public:
    /** @brief Set the command kind. */
    FieldClass151400()
    {
        unk18 = 0x30078;
    }

    virtual ~FieldClass151400();

    /**
     * @brief Wait for readiness and invoke the owner motion callback.
     * @return One when ready, otherwise zero.
     */
    virtual s32 execute();
};

/** Command node retaining a motion vector and flags. */
class FieldClass151440 : public FieldClass150440
{
public:
    /**
     * @brief Set the command kind, flags, and vector.
     * @param flags Command flags.
     * @param value Vector to copy.
     */
    FieldClass151440(u8 flags, const FieldVec4A& value)
    {
        unk18 = 0x30049;
        unk30 = flags;
        unk20 = value;
    }

    virtual ~FieldClass151440();

    /**
     * @brief Apply the retained vector when resident state is ready.
     * @return One.
     */
    virtual s32 execute();

    FieldVec4A unk20;
    u8 unk30;
};

/** Command node that waits for its owning motion receiver. */
class FieldClass151340 : public FieldClass150440
{
public:
    /** @brief Set the command kind. */
    FieldClass151340()
    {
        unk18 = 0x30052;
    }

    virtual ~FieldClass151340();

    /**
     * @brief Wait for the owner's motion state.
     * @return Zero while active, otherwise one.
     */
    virtual s32 execute();
};

/** Command node storing a planar magnitude and duration. */
class FieldClass151320 : public FieldClass150440
{
public:
    /**
     * @brief Initialize the command kind and operands.
     * @param duration Duration.
     * @param magnitude Movement magnitude.
     */
    FieldClass151320(float duration, float magnitude)
    {
        unk18 = 0x3007E;
        unk1c = duration;
        unk20 = magnitude;
    }

    virtual ~FieldClass151320();

    /**
     * @brief Apply a queued planar movement at the current angle.
     * @return One.
     */
    virtual s32 execute();

    float unk1c;
    float unk20;
};

/** Partial motion interface whose virtual pointer follows the receiver's data. */
class FieldClass151460
{
public:
    /** @brief Clear the source, the lists, the motion vectors and the state bits. */
    FieldClass151460();

    // TODO: The vectors go through FieldVec4B here, so most of these members are probably FieldVec4B.
    /**
     * @brief Copy the motion state.
     * @param other Motion to copy.
     * @return This motion.
     */
    FieldClass151460& operator=(const FieldClass151460& other)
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
    void func_00208D40();

    /**
     * @brief Move a value a frame-scaled fraction of the way toward a target.
     * @param target Value to reach.
     * @param value Value to move.
     * @param threshold Smallest step, before scaling, that is still taken; smaller steps snap to the target.
     * @param speed Step scale.
     * @return True when the value moved and has not reached the target yet.
     */
    bool func_00208C90(float target, float* value, float threshold, float speed);

    LibPositionTransform* unk00;
    FieldClass151490* unk04;
    FieldClass15B900* unk08;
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

    virtual ~FieldClass151460();

    virtual void func_00208E60();

    virtual void func_00209160(void* source, u32 flags);

    virtual void func_00208AB0();

    virtual void func_00208C30();

    virtual bool func_00208C80() const;

    virtual void func_00207EE0(float target, float duration);
};

/** @brief Drop the source, create the lists if needed and reset the command list and the motion offsets. */
inline void FieldClass151460::func_00208AB0()
{
    unk00 = 0;
    func_00208D40();
    unk04->func_001DD730();
    unk04->unk78 = 0.0f;
    unk20 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk40 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/** Command node retaining a second buffer and two float operands. */
class FieldClass151420 : public FieldClass152C70
{
public:
    /** @brief Set the command kind and clear the second buffer. */
    FieldClass151420()
    {
        unk18 = 0x3004C;
        unk24 = 0;
    }

    virtual ~FieldClass151420();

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
class FieldClass151300 : public FieldClass150440
{
public:
    /**
     * @brief Initialize the command kind and operands.
     * @param duration Duration.
     * @param target Target value.
     */
    FieldClass151300(float duration, float target)
    {
        unk18 = 0x3007F;
        unk1c = duration;
        unk20 = target;
    }

    virtual ~FieldClass151300();

    /**
     * @brief Set or apply the target and complete the command.
     * @return One.
     */
    virtual s32 execute();

    float unk1c;
    float unk20;
};

/** Command node with a count and a borrowed array of float pairs. */
class FieldClass1512C0 : public FieldClass150440
{
public:
    /** @brief Set the command kind and clear the borrowed array. */
    FieldClass1512C0()
    {
        unk18 = 0x3009C;
        unk28 = 0;
    }

    virtual ~FieldClass1512C0();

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
class FieldClass1512E0 : public FieldClass150440
{
public:
    /**
     * @brief Set the command kind and float operands.
     * @param first First operand.
     * @param second Second operand.
     */
    FieldClass1512E0(float first, float second)
    {
        unk18 = 0x300C1;
        unk1c = first;
        unk20 = second;
    }

    virtual ~FieldClass1512E0();

    /**
     * @brief Apply the queued float command.
     * @return One when complete.
     */
    virtual s32 execute();

    float unk1c;
    float unk20;
};
#endif

struct FieldMotion2 {
    u8 pad00[0x70]; u32 flags;
    u8 pad74[0x80]; float unkf4; float current;
    u8 padFC[0xC]; float fallback;
    u8 pad10C[0x14]; float duration;
    float change;
    float target;
};

#endif
