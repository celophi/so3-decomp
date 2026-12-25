#ifndef SO3_OVERLAYS_3454_00_MAGIC_IFRIT_SWORD_H
#define SO3_OVERLAYS_3454_00_MAGIC_IFRIT_SWORD_H

#include "types.h"

class BattleMagicScript;

/**
 * @brief Start the attack of Ifrit Sword at the caster, with four windows in which it hits.
 * @param self Spell script.
 */
void create_ifrit_sword_attack(BattleMagicScript* self);

#endif
