#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_ENEMY_CHARACTER_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_ENEMY_CHARACTER_H

#include "types.h"

class Battle27CAD0Object5;
class BattleEnemyActor;

/**
 * @brief Update the defeat of a boss: start its dying process, then let the hidden model shake.
 *
 * With three bosses dying at once it falls back to the usual defeat.
 *
 * @param self Boss.
 */
void update_boss_defeat(Battle27CAD0Object5* self);

/**
 * @brief Update the defeat of an enemy: play its motion, then fade and flatten the model until it is gone.
 * @param self Enemy.
 */
void update_plain_defeat(BattleEnemyActor* self);

/**
 * @brief Test the hits of the current action until its motion ends, then start the next state.
 * @param self Enemy.
 * @return 1 while the motion runs, 0 once it has ended.
 */
s32 battle_enemy_update_action(BattleEnemyActor* self);

#endif
