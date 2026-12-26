#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_ENEMY_BEHAVIOR_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_ENEMY_BEHAVIOR_H

#include "types.h"

class Battle27E420Object7;
class Battle27E740Object2;
struct Battle27EF40Object2;
class Battle27F800Object4;
class BattleActor;

/**
 * @brief Start a random special attack on the first character within its range and angle.
 * @param self Enemy.
 * @return 1 if an attack started.
 * TODO: My guess is that this is for attackers behind the enemy, because the direction is turned around before the test.
 */
s32 start_enemy_special_in_reach(Battle27E420Object7* self);

/**
 * @brief Start a skill of an enemy, or walk up to the target first when it is out of reach.
 * @param self Enemy that attacks.
 * @param action Skill from 0x12 to 0x23.
 * @param opponent Target, or null to pick one.
 */
void start_enemy_skill(Battle27E740Object2* self, s32 action, BattleActor* opponent);

/**
 * @brief Find the first behavior of an enemy whose condition holds.
 *
 * A behavior waits for low HP, low MP, either of them, or for its timer, which then starts again.
 *
 * @param self Enemy.
 * @return Index of the behavior, or -1.
 */
s32 find_active_behavior(Battle27EF40Object2* self);

/**
 * @brief Update an enemy for one frame: its height, its plan, its timers, and the handler of its state.
 * @param self Enemy to update.
 */
void update_enemy_actor(Battle27F800Object4* self);

#endif
