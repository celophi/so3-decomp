#ifndef SO3_OVERLAYS_3454_00_MAGIC_ROCK_RAIN_H
#define SO3_OVERLAYS_3454_00_MAGIC_ROCK_RAIN_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleMagicScript;

/**
 * @brief Start the attack of Rock Rain on the ground below the first target.
 * @param self Spell script.
 */
void create_rock_rain_attack(BattleMagicScript* self);

#endif
