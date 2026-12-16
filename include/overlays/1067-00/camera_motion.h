#ifndef SO3_OVERLAYS_1067_00_CAMERA_MOTION_H
#define SO3_OVERLAYS_1067_00_CAMERA_MOTION_H

#include "types.h"
#include "overlays/1067-00/camera_commands.h"

#ifdef __cplusplus
class FieldClass1514D0;
struct FieldMotion3;
struct FieldMotion4;
struct FieldVec4A;
struct FieldVec4B;
class LibCamera;
class LibLookAtTransform;
#else
typedef struct FieldClass1514D0 FieldClass1514D0;
typedef struct FieldMotion3 FieldMotion3;
typedef struct FieldMotion4 FieldMotion4;
typedef struct FieldVec4A FieldVec4A;
typedef struct FieldVec4B FieldVec4B;
typedef struct LibCamera LibCamera;
typedef struct LibLookAtTransform LibLookAtTransform;
#endif

/** Partial receiver containing float and aligned 16-byte copy fields. */
typedef struct FieldCopyState
{
    u8 pad00[0x94]; float src94;
    u8 pad98[4]; float dst9C;
    u8 padA0[0x10]; float srcB0;
    u8 padB4[4]; float dstB8;
    u8 padBC[0xC]; float srcC8;
    u8 padCC[4]; float dstD0;
    u8 padD4[0x1C]; unsigned __int128 srcF0;
    u8 pad100[0x10]; unsigned __int128 dst110;
    u8 pad120[0x20]; unsigned __int128 src140;
    unsigned __int128 dst150;
} FieldCopyState;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Copy the receiver's float and aligned vector fields.
 * @param object Receiver to update.
 */
void func_00209B30(FieldCopyState* object);

/**
 * @brief Set the second motion target and rate, substituting the fallback sentinel.
 * @param object Motion receiver.
 * @param target New value or sentinel.
 * @param duration Duration used for the rate.
 */
void func_00209C20(FieldMotion3* object, float target, float duration);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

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
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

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
#endif

#endif
