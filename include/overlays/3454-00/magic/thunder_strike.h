#ifndef SO3_OVERLAYS_3454_00_MAGIC_THUNDER_STRIKE_H
#define SO3_OVERLAYS_3454_00_MAGIC_THUNDER_STRIKE_H

#include "types.h"

class BattleMagicScript;

/**
 * @brief Start the attack of Thunder Strike on the ground below the first target, with four windows in which it hits.
 * @param self Spell script.
 */
void create_thunder_strike_attack(BattleMagicScript* self);

#endif
