#ifndef SO3_OVERLAYS_3454_00_MAGIC_DEEP_FREEZE_H
#define SO3_OVERLAYS_3454_00_MAGIC_DEEP_FREEZE_H

#include "types.h"

class BattleMagicScript;

/**
 * @brief Start the attack of Deep Freeze on the ground below the first target, with its sequence.
 * @param self Spell script.
 */
void create_deep_freeze_attack(BattleMagicScript* self);

#endif
