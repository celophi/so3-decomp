#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_ANIMATION_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_ANIMATION_H

#include "types.h"

class BattleActor;
class BattleEffectBody;
class BattleEnemyActor;
struct BattleMotionPlayer;
struct ObjAE500;
struct ObjAE810;

/**
 * @brief Stop repeating sections of the motion.
 * @param body Body to change.
 */
void stop_motion_section_loop(ObjAE500* body);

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
