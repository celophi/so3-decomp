#ifndef SO3_OVERLAYS_1067_00_TEXT_00207AF0_H
#define SO3_OVERLAYS_1067_00_TEXT_00207AF0_H

#include "types.h"
#include "overlays/1067-00/curve.h"
#include "overlays/1067-00/text_00207580.h"
#ifdef __cplusplus
#include "overlays/1067-00/text_002DBC50.h"
#include "overlays/1067-00/text_001E6C50.h"
#include "overlays/1067-00/text_001ED7E0.h"
#include "overlays/1067-00/text_0020DA30.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "sdk/main/libc_guess_0013A4C0.h"

#endif

typedef struct FieldMotionRange FieldMotionRange;
typedef struct FieldMotionAngle FieldMotionAngle;
typedef struct FieldMotionRotation210 FieldMotionRotation210;
typedef struct FieldMotionF0 FieldMotionF0;
typedef struct FieldMotionC8 FieldMotionC8;
typedef struct FieldShapeListOwner20 FieldShapeListOwner20;
struct FieldClass154D20;
struct FieldClass1515D0;
struct FieldVec4B;
struct FieldVec4A;
struct FieldClass151640;
struct FieldShapeOwner18;
struct FieldShapeData10;
struct FieldClass1515B0;
struct FieldClass151570;
struct FieldClass151620;

struct LibTransformOwner;
struct LibAnimation;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Find a camera entry for a shape node passing the position query.
 * @param object Shape list and resource owner.
 * @param query Query position.
 * @return Camera entry handle, or null.
 */
void* func_0020CC50(struct FieldClass151640* object, struct FieldVec4A* query);

/**
 * @brief Test transform attachments against another shape resource.
 * @param object Attachment list and resource owner.
 * @param other Resource supplying the other shape descriptor.
 * @param point Point transformed in place when an attachment passes the test.
 * @return One when a test passes, otherwise zero.
 */
u8 func_0020CE40(struct FieldClass151640* object, struct FieldClass1515D0* other, struct FieldVec4A* point);

/**
 * @brief Create specialized nodes for descriptors and mark their associated records.
 * @param object Receiver supplying shape data and the destination list.
 * @param shape First descriptor in the terminated array.
 */
void func_0020D810(struct FieldClass151640* object, struct FieldShapeOwner18* shape);

/**
 * @brief Test the attached shape and its listed entries against two vectors.
 * @param object Shape storage and list owner.
 * @param query Two contiguous query vectors.
 * @return One when a predicate succeeds, otherwise zero.
 */
s32 func_0020D1A0(struct FieldClass154D20* object, struct FieldVec4B* query);

/**
 * @brief Test the attached shape and its listed entries against another resource.
 * @param object Shape storage and list owner.
 * @param other Resource storage supplying the other shape descriptors.
 * @return One when a predicate succeeds, otherwise zero.
 */
s32 func_0020D330(struct FieldClass154D20* object, struct FieldClass1515D0* other);

/**
 * @brief Test the shape entries with a temporary borrowed attribute resource.
 * @param object Shape list owner.
 * @param query Input passed to the shape predicate.
 * @return One when a shape passes the predicate, otherwise zero.
 */
s32 func_0020D060(FieldShapeListOwner20* object, void* query);

/**
 * @brief Allocate a transform attachment and append it to the receiver's list.
 * @param object Receiver containing the attachment list.
 * @param shape Shape descriptor supplying the transform receiver.
 */
void func_0020D4C0(struct FieldClass151640* object, struct FieldShapeOwner18* shape);

/**
 * @brief Copy the shape entry name and look up its transform.
 * @param entry Entry to update.
 * @param name Seventeen name bytes.
 * @return Located transform, or null.
 */
struct LibTransformOwner* func_0020CA10(struct FieldClass151620* entry, const char* name);

/**
 * @brief Append attachments for descriptors with animation channels.
 * @param object Attachment list owner.
 * @param manager Animation manager.
 * @param shape First descriptor in the terminated array.
 * @return Last attachment created, or null.
 */
struct FieldClass151570* func_0020D5E0(struct FieldClass151640* object, struct LibAnimation* manager, struct FieldShapeOwner18* shape);

/**
 * @brief Test a specialized node against a shape descriptor.
 * @param node Node supplying the shape resource and record index.
 * @param other Other descriptor to test.
 * @return Predicate status.
 */
s32 func_0020C230(struct FieldClass1515B0* node, struct FieldShapeOwner18* other);

/**
 * @brief Find a specialized node passing the shape test and its vertical offset.
 * @param object Shape list and resource owner.
 * @param other Other descriptor to test.
 * @param data Resource supplying the other descriptor's records.
 * @param height Receives the transformed record's vertical offset.
 * @return Matching specialized node, or null.
 */
struct FieldClass1515B0* func_0020CB70(struct FieldClass151640* object,
    struct FieldShapeOwner18* other, struct FieldShapeData10* data, float* height);

/** Shape record currently selected by the attribute predicate. */
extern struct FieldShapeRecord20* D_001B656C;
extern struct FieldShapeRecord20* D_001B6570;

/**
 * @brief Copy the receiver's float and aligned vector fields.
 * @param object Receiver to update.
 */
void func_00209B30(FieldCopyState* object);




/**
 * @brief Forward the callback when the receiver is active.
 * @param object Callback receiver.
 * @param context Context passed to the callback.
 * @param enabled Value converted to a boolean for the callback.
 */
void func_0020BDD0(FieldCallbackState* object, void* context, u32 enabled);




/**
 * @brief Find a list entry with the requested kind.
 * @param object List owner.
 * @param kind Kind to search for.
 * @return One if found, otherwise zero.
 */
s32 func_0020CB20(FieldCbOwner* object, u16 kind);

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
 * @brief Set a range target and its change rate.
 *
 * A zero target is replaced by the xyz distance from the receiver's position
 * to the vector at offset 0x260 of the field context's object at offset 0x14.
 * A zero duration copies the target to the start; otherwise the step is the
 * start-to-target change per unit of duration and flag 0x100 is set.
 * @param object Range receiver.
 * @param target New target value, or zero to measure it.
 * @param duration Duration used for the rate, or zero for an immediate change.
 */
void func_002098C0(FieldMotionRange* object, float target, float duration);

/**
 * @brief Set the first motion target and rate, substituting the fallback sentinel.
 * @param object Motion receiver.
 * @param target New value or sentinel.
 * @param duration Duration used for the rate.
 */
void func_00209BB0(FieldMotion2* object, float target, float duration);

/**
 * @brief Set the second motion target and rate, substituting the fallback sentinel.
 * @param object Motion receiver.
 * @param target New value or sentinel.
 * @param duration Duration used for the rate.
 */
void func_00209C20(FieldMotion3* object, float target, float duration);

/**
 * @brief Set an angular target and its change rate.
 * @param object Motion receiver.
 * @param target Target angle.
 * @param duration Transition duration.
 */
void func_00209CF0(FieldMotionAngle* object, float target, float duration);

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
struct FieldState544;

/** Partial motion state supplying the target and rate fields. */
struct FieldMotionF0
{
    FieldState544* source;
    u8 pad04[0x6C];
    u32 flags;
    u8 pad74[0x1C];
    class FieldObject1573D0* unk90;
    u8 pad94[0x1C];
    float unkb0;
    u8 padb4[0x2C];
    float start;
    float target;
    float duration;
    float step;
    u8 padf0[0x120];
    u8 unk210_0_3 : 4;
    u8 curve_active : 1;
};

/** Partial range motion state with an aligned position and target fields. */
struct FieldMotionRange
{
    u8 pad00[0x10];
    FieldVec4A position;
    u8 pad20[0x50];
    u32 flags;
    u8 pad74[0x114];
    float start;
    float target;
    float duration;
    float step;
};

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

/** Partial receiver containing the first angular transition. */
struct FieldMotionAngle
{
    u8 unk00[0x70];
    u32 flags;
    u8 unk74[0x20];
    float current;
    float previous;
    u8 unk9c[4];
    float duration;
    u8 unka4[4];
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

class FieldClass15B900;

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

/** Motion with scale, orientation and a matrix, vtable D_1514D0 in main data. */
class FieldClass1514D0 : public FieldClass151460
{
public:
    /** @brief Set the default scale, view offset, axes and matrix. */
    FieldClass1514D0();

    /**
     * @brief Copy the motion state.
     * @param other Motion to copy.
     * @return This motion.
     */
    FieldClass1514D0& operator=(const FieldClass1514D0& other)
    {
        FieldClass151460::operator=(other);
        unk90 = other.unk90;
        unk94 = other.unk94;
        unk98 = other.unk98;
        unk9C = other.unk9C;
        unkA0 = other.unkA0;
        unkA4 = other.unkA4;
        unkA8 = other.unkA8;
        unkAC = other.unkAC;
        unkB0 = other.unkB0;
        unkB4 = other.unkB4;
        unkB8 = other.unkB8;
        unkBC = other.unkBC;
        unkC0 = other.unkC0;
        unkC4 = other.unkC4;
        unkC8 = other.unkC8;
        unkCC = other.unkCC;
        unkD0 = other.unkD0;
        unkD4 = other.unkD4;
        unkD8 = other.unkD8;
        unkDC = other.unkDC;
        unkE0 = other.unkE0;
        unkE4 = other.unkE4;
        unkE8 = other.unkE8;
        unkEC = other.unkEC;
        unkF0 = other.unkF0;
        reinterpret_cast<FieldVec4B&>(unk100) = reinterpret_cast<const FieldVec4B&>(other.unk100);
        unk110 = other.unk110;
        unk120 = other.unk120;
        unk124 = other.unk124;
        unk128 = other.unk128;
        unk12C = other.unk12C;
        unk130 = other.unk130;
        reinterpret_cast<FieldVec4B&>(unk140) = reinterpret_cast<const FieldVec4B&>(other.unk140);
        reinterpret_cast<FieldVec4B&>(unk150) = reinterpret_cast<const FieldVec4B&>(other.unk150);
        reinterpret_cast<FieldVec4C&>(unk160) = reinterpret_cast<const FieldVec4C&>(other.unk160);
        reinterpret_cast<FieldVec4C&>(unk170) = reinterpret_cast<const FieldVec4C&>(other.unk170);
        unk180 = other.unk180;
        unk184 = other.unk184;
        unk188 = other.unk188;
        unk18C = other.unk18C;
        unk190 = other.unk190;
        unk194 = other.unk194;
        reinterpret_cast<FieldVec4B&>(unk1A0) = reinterpret_cast<const FieldVec4B&>(other.unk1A0);
        reinterpret_cast<FieldVec4B&>(unk1B0) = reinterpret_cast<const FieldVec4B&>(other.unk1B0);
        unk1C0 = other.unk1C0;
        unk1C4 = other.unk1C4;
        unk1C8 = other.unk1C8;
        unk1D0 = other.unk1D0;
        reinterpret_cast<u8*>(this)[0x210] = reinterpret_cast<const u8*>(&other)[0x210];
        return *this;
    }

    /** @brief Delete the eased-value object, then destroy the base motion. */
    virtual ~FieldClass1514D0();

    /**
     * @brief Follow a new transform, then refresh the distance to the camera and the sound listener.
     * @param source Transform to follow, or null.
     * @param flags Bit 0 and bit 1 select extra updates.
     */
    virtual void func_00209160(void* source, u32 flags);

    /** @brief Update the camera motion. */
    virtual void func_00208E60();

    /** @brief Reset the base motion, then the scale, the turn state and the motion flags. */
    virtual void func_00208AB0();

    /**
     * @brief Report whether the motion is busy.
     * @return True while interpolating or while one of the low four motion flags is set.
     */
    virtual bool func_00208C80() const;

    class FieldObject1573D0* unk90;
    float unk94;
    float unk98;
    float unk9C;
    float unkA0;
    float unkA4;
    float unkA8;
    float unkAC;
    float unkB0;
    float unkB4;
    float unkB8;
    float unkBC;
    float unkC0;
    float unkC4;
    float unkC8;
    float unkCC;
    float unkD0;
    float unkD4;
    float unkD8;
    float unkDC;
    float unkE0;
    float unkE4;
    float unkE8;
    float unkEC;
    FieldVec4B unkF0;
    FieldVec4A unk100;
    FieldVec4B unk110;
    float unk120;
    float unk124;
    float unk128;
    float unk12C;
    float unk130;
    u8 unk134[0xC];
    FieldVec4A unk140;
    FieldVec4A unk150;
    FieldVec4A unk160;
    FieldVec4A unk170;
    float unk180;
    float unk184;
    float unk188;
    float unk18C;
    float unk190;
    float unk194;
    u8 unk198[8];
    FieldVec4A unk1A0;
    FieldVec4A unk1B0;
    float unk1C0;
    float unk1C4;
    float unk1C8;
    u8 unk1CC[4];
    LibMatrix44Value unk1D0;
    u8 unk210_0_1 : 2;
    u8 unk210_2 : 1;
    u8 unk210_3 : 1;
    u8 unk210_4 : 1;
    u8 unk210_5_7 : 3;
};

class FieldClass152430;

/** Partial FieldClass151460 with vtable D_150D00 in main data. */
class FieldClass150D00 : public FieldClass151460
{
public:
    /** @brief Start with no target, no selection and nothing pending. */
    FieldClass150D00()
    {
        unk80 = 1;
        unka0 = 0;
        unk70 = 0x10;
        unka4 = -1;
        unka8 = -1;
        unkAC = false;
    }

    virtual ~FieldClass150D00();

    /** @brief Reset the base motion, then reselect entry zero. */
    virtual void func_00208AB0();

    /** @brief Start the interpolation and clear the pending-index flag. */
    virtual void func_00208C30();

    /**
     * @brief Report whether the motion is busy.
     * @return True while interpolating, while flag 4 is set, or while the byte at 0xAC is set.
     */
    virtual bool func_00208C80() const;

    /** @brief Advance the timed height change and the selection, update the base motion, then move the transform. */
    virtual void func_00208E60();

    /**
     * @brief Follow a new transform; unless flag 8 is set, also save the position and the pending index.
     * @param source Transform to follow, or null.
     * @param flags Update options.
     */
    virtual void func_00209160(void* source, u32 flags);

    FieldVec4A unk90;
    FieldClass152430* unka0;
    s32 unka4;
    s32 unka8;
    bool unkAC;
};

/**
 * @brief Start the camera motion's screen offset, or with a zero x stop it and clear the offsets and velocities.
 * @param motion Camera motion to update.
 * @param x Horizontal offset; zero stops the offset.
 * @param y Vertical offset.
 */
extern "C" void func_002097F0(FieldClass1514D0* motion, float x, float y);

/**
 * @brief Turn the camera motion's yaw by an angle, wrapped to [0, 2pi): over a duration, or at once by rebuilding the
 * matrix and placing the camera at the field origin plus its rotated offset.
 * @param object Camera motion.
 * @param angle Angle to add to the yaw.
 * @param duration Time the turn takes; zero or less applies it at once.
 */
/**
 * @brief Set the camera motion's yaw, wrapped to [0, 2pi): over a duration, or at once by rebuilding the matrix and
 * placing the camera at the field origin plus its rotated offset.
 * @param object Camera motion.
 * @param angle New yaw.
 * @param duration Time the turn takes; zero or less applies it at once.
 */
extern "C" void func_0020A470(FieldClass1514D0* object, float angle, float duration);

/**
 * @brief Restore the saved scale, view offsets, field of view and offset, clear the motion flags, turn back to the
 * saved yaw and place the camera at the field camera's position plus its rotated offset.
 * @param object Camera motion.
 */
extern "C" void func_002099B0(FieldClass1514D0* object);

extern "C" void func_0020A600(FieldClass1514D0* object, float angle, float duration);

class LibLookAtTransform;

/** Partial object with a plane at offset 0x60: normal in x, y and z, distance in w. */
struct FieldPlaneOwner60
{
    u8 unk00[0x60];
    FieldVec4A plane;
};

/**
 * @brief Mirror a point in the owner's plane.
 * @param owner Object holding the plane: normal in x, y and z, distance in w.
 * @param point Point to mirror.
 * @return The mirrored point, with w = 1.
 */
extern "C" FieldVec4B func_0020C360(const FieldPlaneOwner60* owner, const FieldVec4A& point);

/**
 * @brief Measure the camera's look-at target: store the height and ground distance from the camera, and return the
 * heading of the target around the camera.
 * @param object Camera controller; receives the height in unkF0.y and the distance in unkF0.z.
 * @param camera Camera transform.
 * @return Heading in radians, or zero when the camera has no target.
 */
extern "C" float func_0020A340(FieldClass1514D0* object, LibLookAtTransform* camera);

/**
 * @brief Move the camera behind a followed object: read its position, add the camera offset rotated by its
 *        orientation, then turn toward the camera source and rebuild the yaw quaternion and matrix.
 * @param object Camera controller.
 * @param target Followed object.
 * @param position Receives the camera position.
 */
extern "C" void func_0020A790(FieldClass1514D0* object, FieldClass152430* target, FieldVec4B* position);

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

struct FieldFloatPair8;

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

class FieldClass151570;

/** Partial transform receiver with a parent transform link. */
struct FieldTransformParentLink20C
{
    u8 unk00[0x208];
    LibTransformOwner* unk208;
};

class FieldClass151620;

/** Transform attachment with two matrices and an optional owner. */
class FieldClass151570 : public FieldListObject
{
public:
    /** @brief Initialize an unattached object and its identity matrix. */
    FieldClass151570()
    {
        unk14 = 0;
        unk70.set_identity();
        unk20 = 0;
    }

    /** @brief Detach the optional owner, then destroy the inherited node. */
    virtual ~FieldClass151570();

    /** @brief Detach this node and enqueue it for deferred removal. */
    virtual void func_001DD7B0();

    /** @brief Update both matrices from the attached transform. */
    virtual void update();

    LibTransformOwner* unk14;
    LibTransformOwner* unk18;
    FieldShapeOwner18* unk1c;
    FieldClass151620* unk20;
    u8 unk24[0xC];
    LibMatrix44Value unk30;
    LibMatrix44Value unk70;
};

/** Scale and name of a FieldClass151620 shape entry. */
struct FieldShapeLabel
{
    float unk00;
    char name[0x11];
};

/** A0-byte shape entry identified by MAIN vtable151620 and caller1FCD60. */
class FieldClass151620 : public FieldListObject
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Required storage.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Start with a cleared shape, label and attachment. */
    FieldClass151620()
    {
        shape.unk08[0] = 3;
        shape.unk0b = 0;
        shape.unk0c = 0;
        shape.unk0e = -1;
        // TODO: Only FieldVec4B's by-value assignment gives the extra stack copy, so unk10 may really be one.
        reinterpret_cast<FieldVec4B&>(shape.unk10) = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        memset_guess(&label, 0, 0x14);
        unk80 = 0;
    }

    /** @brief Detach the optional attachment and destroy the inherited list node. */
    virtual ~FieldClass151620();

    u8 unk14[0xC];
    FieldShapeOwner18 shape;
    FieldShapeLabel label;
    u8 unk58[8];
    FieldShapeRecord20 record;
    FieldClass151570* unk80;
    char unk84[17];
};


/** Partial receiver containing a list sentinel and its count word. */
struct FieldShapeListOwner20
{
    u8 unk00[0x10];
    u8 unk10[8];
    FieldClass151620* next;
    u32 count;
};

/** Attribute resource header followed by the shape data bound by the Lib loader. */
struct FieldShapeAttributeResource
{
    u32 tag;
    u8 unk04[0xC];
    FieldShapeData30 data;
};

/** Pair of components in the optional allocation owned by FieldClass15B900. */
struct FieldFloatPair8
{
    float unk00;
    float unk04;
};

/** List owner with table D_15B900 and optional interpolation storage. */
class FieldClass15B900 : public FieldClass15B950
{
public:
    FieldClass15B900()
    {
        unk8c = 0;
        unkA0 = 0;
    }

    FieldClass1514F8* unk8c;
    float unk90;
    float unk94;
    float unk98;
    float unk9c;
    FieldFloatPair8* unkA0;
    s32 unkA4;
    float unkA8;
    float unkAC;

    /** @brief Release interpolation storage, then destroy the inherited list. */
    virtual ~FieldClass15B900();

    /**
     * @brief Build interpolation storage and append the listed vectors.
     * @param key Running sort value updated for each node.
     */
    virtual void func_002DD7B0(float* key);

    /**
     * @brief Replace the track, then split the distance from the first key to the start into steps.
     * @param first Start position.
     * @param reuse Unused.
     */
    virtual void func_002DD870(const float* first, s32 reuse);

    /**
     * @brief Advance by one step or one frame and sample the track.
     * @param output Sampled vector.
     * @param unused Unused; callers pass 0.
     * @return True when the motion finished.
     */
    virtual bool func_002DD5F0(FieldVec4B* output, s32 unused);

    /** @brief Clear the inherited list and release interpolation storage. */
    virtual void func_002DDA70();

    /** @brief Release the owned vector array and component allocation. */
    void func_002DCD20();

    /**
     * @brief Sample the track at a position along it.
     * @param position Position along the track.
     * @return Sampled vector, or zero without a track.
     */
    FieldVec4A func_002DCEF0(float position);
};

/** Partial FieldClass1515D0 with four more virtual slots, with vtable D_154D20 in main data. */
class FieldClass154D20 : public FieldClass1515D0
{
public:
    virtual ~FieldClass154D20();

    /** @brief Virtual handler slot 1. */
    virtual void func_0020BDA0();

    /**
     * @brief Copy the source channel.
     * @param other Source channel.
     */
    virtual void func_0020BD00(FieldClass154D20* other);

    /**
     * @brief Return the FieldClass1515D0 part to use.
     * @return This object.
     */
    virtual FieldClass1515D0* func_001DDCD0();

    /**
     * @brief Bind the channel context.
     * @param context Context pointer.
     */
    virtual void func_0020BCF0(void* context);
};

/** FieldClass154D20 with vtable D_155560 in main data that owns an aligned copy of its resource blob. */
class FieldClass155560 : public FieldClass154D20
{
public:
    FieldClass155560()
    {
        unk14 = 0;
    }

    /** @brief Free the resource copy, then destroy the inherited storage. */
    virtual ~FieldClass155560();

    /** @brief Do nothing. */
    virtual void func_0020BDA0();

    /**
     * @brief Copy another channel's resource blob into new aligned storage and bind it.
     * @param other Source channel.
     */
    virtual void func_0020BD00(FieldClass154D20* other);

    u8* unk10;
    u8* unk14;
};

/** Shape-resource and list owner identified by MAIN vtable D_151640. */
class FieldClass151640 : public FieldClass154D20, public FieldClass1502A0
{
public:
    /** @brief Destroy all shape lists and the inherited resource storage. */
    virtual ~FieldClass151640();

    /** @brief Update the list at offset 0x88. */
    virtual void func_0020BDA0();

    /**
     * @brief Return this shape resource.
     * @return The inherited resource receiver.
     */
    virtual FieldClass1515D0* func_001DDCD0();

    /** @brief Delete all nodes in the inherited list. */
    virtual void func_001DD730();

    FieldClass1502A0 unk88;
    FieldClass1502A0 unk100;
    FieldClass1502A0 unk178;
    FieldClass1502A0 unk1f0;
};

class FieldClass15B950;
class LibTransform;

/**
 * Partial FieldClass150F90 with three more virtual slots, with vtable D_151510
 * in main data. Its constructor (func_0020BF70) sets type bit 0x1 in unk78.
 * Overrides of earlier slots are not declared yet.
 */
class FieldClass151510 : public FieldClass150F90
{
public:
    /** @brief Clear the optional channel and set the default scalar values. */
    FieldClass151510();

    /** @brief Delete the optional channel and destroy the inherited actor. */
    virtual ~FieldClass151510();

    /** @brief Update the actor. */
    virtual void update();

    /** @brief Update the actor state. */
    virtual void func_00204210();

    /**
     * @brief Load the actor resource selected by its key.
     * @param key Resource key, or -1.
     * @return One on success, zero otherwise.
     */
    virtual s32 func_00204A10(s32 key);

    /**
     * @brief Reset the attached channel.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void func_00204E40(s32 value);

    /**
     * @brief Test or update the actor using another object.
     * @param other Other object.
     * @return Status result.
     */
    virtual s32 func_00204480(void* other);

    /** @brief Run the actor handler. */
    virtual void func_0020BE50();

    /**
     * @brief Allocate the optional channel.
     * @return Always one.
     */
    virtual s32 func_0020BF00();

    /**
     * @brief Store the resource and its 128-byte aligned payload pointer.
     * @param resource Resource address.
     */
    virtual void func_0020BF50(void* resource);

    float unkA0;
    float unkA4;
    FieldClass154D20* unkA8;
    void* unkAC;
    void* unkB0;
    u8 unkB4[0xC];
};
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Create the motion's eased-value object unless it already has one.
 * @param motion Motion state.
 * @return One when the motion has the object, zero when it could not be allocated.
 */
s32 func_002094E0(FieldMotionF0* motion);

/**
 * @brief Delete the motion's eased-value object and clear its curve flag.
 * @param motion Motion state.
 */
void func_00209640(FieldMotionF0* motion);

#ifdef __cplusplus
}
#endif

#endif
