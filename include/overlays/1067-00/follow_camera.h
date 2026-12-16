#ifndef SO3_OVERLAYS_1067_00_FOLLOW_CAMERA_H
#define SO3_OVERLAYS_1067_00_FOLLOW_CAMERA_H

#include "types.h"
#include "overlays/1067-00/camera_commands.h"

#ifdef __cplusplus
struct FieldVec4A;
#else
typedef struct FieldVec4A FieldVec4A;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Restore saved vectors and select the pending index.
 * @param object Receiver to update.
 */
void func_001FF400(u8* object);

/**
 * @brief Save the vector and active index.
 * @param object Receiver to update.
 */
void func_001FF460(u8* object);

/**
 * @brief Store a selected object and update its active flag.
 * @param object Receiver to update.
 * @param value Selected object.
 * @param option Option passed to the selection helper.
 */
void func_001FF530(FieldFlaggedPointerA0* object, void* value, u32 option);

/**
 * @brief Set a float target and its change rate.
 * @param object Receiver to update.
 * @param first Target value.
 * @param second Duration used for the rate.
 */
void func_001FF630(u8* object, float first, float second);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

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
#endif

#endif
