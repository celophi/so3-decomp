#ifndef SO3_OVERLAYS_1067_00_FOLLOW_CAMERA_H
#define SO3_OVERLAYS_1067_00_FOLLOW_CAMERA_H

#include "types.h"
#include "overlays/1067-00/camera_commands.h"

struct FieldVec4A;

/**
 * @brief Set a float target and its change rate.
 * @param object Receiver to update.
 * @param first Target value.
 * @param second Duration used for the rate.
 */
void set_float_target(u8* object, float first, float second);

class FieldActor;
class FieldVec4B;

/** Partial FieldTransformMotion with vtable D_150D00 in main data. */
class FieldFollowMotion : public FieldTransformMotion
{
public:
    /** @brief Start with no target, no selection and nothing pending. */
    FieldFollowMotion()
    {
        unk80 = 1;
        unka0 = 0;
        unk70 = 0x10;
        unka4 = -1;
        unka8 = -1;
        unkAC = false;
    }

    virtual ~FieldFollowMotion();

    /** @brief Reset the base motion, then reselect entry zero. */
    virtual void reset_motion();

    /** @brief Start the interpolation and clear the pending-index flag. */
    virtual void start_interpolation();

    /**
     * @brief Report whether the motion is busy.
     * @return True while interpolating, while flag 4 is set, or while the byte at 0xAC is set.
     */
    virtual bool is_busy() const;

    /** @brief Advance the timed height change and the selection, update the base motion, then move the transform. */
    virtual void update_motion();

    /**
     * @brief Follow a new transform; unless flag 8 is set, also save the position and the pending index.
     * @param source Transform to follow, or null.
     * @param flags Update options.
     */
    virtual void follow_transform(void* source, u32 flags);

    /**
     * @brief Add the follower's offset, rotated by the followed object's orientation, to a position.
     * @param target Followed object.
     * @param position Position to move.
     */
    void add_rotated_offset(FieldActor* target, FieldVec4B* position);

    /**
     * @brief Read the followed object's position.
     * @param target Followed object.
     * @param position Receives the position.
     */
    void get_followed_position(FieldActor* target, FieldVec4B* position);

    /**
     * @brief Move to the followed object's position, or its offset point in camera mode 3.
     * @param snap Nonzero to also move the base position.
     */
    void move_to_target(u32 snap);

    /**
     * @brief Select a listed object by key, or clear the selection for key -1.
     * @param key Object key, or -1.
     * @param option Option passed to set_target.
     */
    void select_target(s32 key, u32 option);

    /**
     * @brief Store the followed object and update the following flag; a new object is moved to at once.
     * @param target Object to follow, or null.
     * @param option Passed to move_to_target.
     */
    void set_target(void* target, u32 option);

    /**
     * @brief Stop following an object that is going away.
     * @param target Object being released; nothing changes unless it is the followed one.
     */
    void release_target(void* target);

    /** @brief Return to the saved position and reselect the saved object, if any. */
    void restore_saved_position();

    /** @brief Save the position and, while following, the followed object's key. */
    void save_position();

    FieldVec4A unk90;
    FieldActor* unka0;
    s32 unka4;
    s32 unka8;
    bool unkAC;
};

#endif
