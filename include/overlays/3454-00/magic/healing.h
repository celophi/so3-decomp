#ifndef SO3_OVERLAYS_3454_00_MAGIC_HEALING_H
#define SO3_OVERLAYS_3454_00_MAGIC_HEALING_H

#include "types.h"

class BattleMagicScript;

/**
 * @brief Apply Healing to the first target and show the particles around it, scaled to its size.
 * @param self Spell script.
 */
void create_healing_effect(BattleMagicScript* self);

#endif
