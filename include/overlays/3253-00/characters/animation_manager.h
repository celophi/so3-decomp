#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_ANIMATION_MANAGER_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_ANIMATION_MANAGER_H

#include "types.h"

struct Battle2AF0F0Object9;
struct Battle2AF540Object3;
struct BattlePartSet;
class FieldVec4A;

/**
 * @brief Advance the current motion with the outputs and the speed stored for it.
 * @param self Motions to update.
 */
void advance_motion_now(BattlePartSet* self);

/**
 * @brief Advance the current motion with the stack in the scratchpad.
 * @param self Motions to update.
 */
void advance_motion_on_scratchpad(void* self);

/**
 * @brief Advance the current motion and blend in the next one.
 * @param self Motions to update.
 * @param movement Receives the movement, or null.
 * @param turn Receives the rotation, or null.
 * @param speed Speed factor.
 */
void advance_motion(BattlePartSet* self, FieldVec4A* movement, FieldVec4A* turn, float speed);

/**
 * @brief Start the stored motion.
 *
 * With blend frames the pose of the old motion is mixed in. Without them the old motion is released and the new one
 * starts at once.
 *
 * @param self Motions to change.
 */
void start_blended_motion_now(Battle2AF0F0Object9* self);

/**
 * @brief Start the stored motion with the stack in the scratchpad.
 * @param self Motions to change.
 */
void start_blended_motion_on_scratchpad(void* self);

/**
 * @brief Start a motion and blend it with the current one.
 * @param self Motions to change.
 * @param motion Motion to start.
 * @param is_looping True to repeat it.
 * @param keeps_time Nonzero to go on at the frame the old motion had reached.
 * @param blend_frames Frames to blend over.
 */
void start_blended_motion(BattlePartSet* self, void* motion, bool is_looping, s32 keeps_time, float blend_frames);

/**
 * @brief Release the current motion and clear both slots.
 * @param self Motions to clear.
 */
void release_motion_set(Battle2AF540Object3* self);

#endif
