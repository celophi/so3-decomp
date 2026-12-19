#ifndef SO3_OVERLAYS_1067_00_FOLLOW_CAMERA_H
#define SO3_OVERLAYS_1067_00_FOLLOW_CAMERA_H

#include "types.h"
#include "overlays/1067-00/camera_commands.h"
#include "overlays/1067-00/camera_motion.h"

struct FieldVec4A;

/**
 * @brief FieldFollowMotion's height target handler: stop following the object and ease the target height to a value.
 * @param object Follow motion.
 * @param target Height to reach.
 * @param duration Frames the change takes.
 */
void set_focus_height_target(u8* object, float target, float duration);

class FieldActor;
class FieldVec4B;

/** The field camera's focus: the point it looks at, following an object or moved by script commands. */
class FieldFollowMotion : public FieldTransformMotion
{
public:
    /** @brief Start with no target, no selection and nothing pending. */
    FieldFollowMotion()
    {
        kind = 1;
        followed_actor = 0;
        motion_flags = CAMERA_FOLLOWING_TARGET;
        followed_key = -1;
        saved_key = -1;
        moving = false;
    }

    virtual ~FieldFollowMotion();

    /** @brief Reset the base motion, then reselect entry zero. */
    virtual void reset_motion();

    /** @brief Start moving along the track and stop following the object. */
    virtual void start_interpolation();

    /**
     * @brief Report whether the motion is busy.
     * @return True while moving along the track, while the height eases, or while the position is short of its target.
     */
    virtual bool is_busy() const;

    /** @brief Ease the height, follow the object, update the base motion, then move the attached transform there. */
    virtual void update_motion();

    /**
     * @brief Follow a new transform; unless flag 8 is set, also save the position and the followed object's key.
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
     * @brief Target the followed object's position (lowered for characters), or its offset point in camera mode 3.
     * @param snap Nonzero to also jump there at once.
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

    FieldVec4A saved_position;
    FieldActor* followed_actor;
    s32 followed_key;
    s32 saved_key;
    bool moving;
};

#endif
