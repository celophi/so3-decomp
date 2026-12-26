#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_ENEMY_CHARACTER_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_ENEMY_CHARACTER_H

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

#endif
