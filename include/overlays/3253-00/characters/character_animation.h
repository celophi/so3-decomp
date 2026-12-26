#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_ANIMATION_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_ANIMATION_H

#include "types.h"

class BattleActor;
class BattleEffectBody;
class BattleEnemyActor;
struct BattlePartSet;
struct ObjAE500;
struct ObjAE810;

/**
 * @brief Allocate the motion slots of a body.
 * @param self Body to set up.
 * @param count Number of slots, at most 48.
 * @return 1 if they were allocated, otherwise 0.
 */
u8 allocate_motions(BattleEffectBody* self, s32 count);

/**
 * @brief Let a held motion go on.
 * @param motions Motions to change.
 */
void resume_motion(BattlePartSet* motions);

/**
 * @brief Return whether the current motion waits at the end of its section.
 * @param motions Motions to read.
 * @return Nonzero if it does.
 */
s32 is_motion_held(BattlePartSet* motions);

/**
 * @brief Set whether the motion stops at the end of its section.
 * @param motions Motions to change.
 * @param hold Nonzero to stop there.
 */
void set_motion_hold(BattlePartSet* motions, u8 hold);

/**
 * @brief Leave out the movement of the current motion for the next step.
 *
 * This is used when the motion jumps to another frame, so that the actor does not jump with it.
 *
 * @param motions Motions to change.
 */
void skip_motion_movement(BattlePartSet* motions);

/**
 * @brief Read a channel of the current motion.
 * @param self Motions to read.
 * @param channel Channel, 0 to 15.
 * @return Value, or zero without the channel.
 */
float get_motion_channel(BattlePartSet* self, s32 channel);

/**
 * @brief Return the animation of the current motion.
 * @param self Motions to read.
 * @return Animation, or 0 without a motion.
 */
s32 get_motion_animation(BattlePartSet* self);

/**
 * @brief Set whether the motion repeats its section.
 * @param motions Motions to change.
 * @param repeat Nonzero to repeat it.
 */
void set_motion_repeat(BattlePartSet* motions, u8 repeat);

/**
 * @brief Read the marker of the current motion.
 * @param self Motions to read.
 * @param marker Receives the marker.
 * @return Nonzero at the end of a section.
 */
u8 get_motion_marker(BattlePartSet* self, float* marker);

/**
 * @brief Return whether the current motion moves the actor up and down itself.
 * @param motions Motions to read.
 * @return Nonzero if it does.
 */
s32 does_motion_set_height(BattlePartSet* motions);

/**
 * @brief Return whether the current motion is over.
 * @param self Motions to read.
 * @return Nonzero if it is, or without a motion.
 */
u8 battle_part_is_finished(BattlePartSet* self);

/**
 * @brief Return the frame of the current motion.
 * @param self Motions to read.
 * @return Frame, or zero without a motion.
 */
float battle_get_part_frame(BattlePartSet* self);

/**
 * @brief Find a part of an enemy's model by its two numbers.
 * @param self Enemy to search.
 * @param group First number.
 * @param index Second number.
 * @return Part, or null.
 */
void* find_model_part(BattleEnemyActor* self, s32 group, s32 index);

/**
 * @brief Stop repeating sections of the motion.
 * @param body Body to change.
 */
void stop_motion_section_loop(ObjAE500* body);

/**
 * @brief Repeat some sections of the current motion.
 * @param self Actor to change.
 * @param count Times to repeat.
 * @param first Section to start at.
 * @param last Section to end at.
 * @param hold Nonzero to stop at the end.
 */
void loop_motion_section(BattleActor* self, s32 count, s32 first, s32 last, s32 hold);

/**
 * @brief Advance the motion of a body.
 * @param body Body to update.
 * @param movement Receives the movement, or 0.
 * @param turn Receives the rotation, or 0.
 * @param speed Speed factor.
 */
void advance_body_motion(void* body, s32 movement, s32 turn, float speed);

/**
 * @brief Store one value of an effect body that its loaded data brings along.
 * @param body Body to change.
 * @param new_value Value to store.
 */
void func_002B3690(ObjAE810* body, void* new_value);

#endif
