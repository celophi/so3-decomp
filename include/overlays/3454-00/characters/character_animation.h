#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_CHARACTER_ANIMATION_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_CHARACTER_ANIMATION_H

#include "types.h"

class BattleActor;
class BattleEffectBody;
class BattleEnemyActor;
struct BattleMotionPlayer;
struct ObjAE500;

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

#endif
