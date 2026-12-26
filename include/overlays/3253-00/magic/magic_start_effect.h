#ifndef SO3_OVERLAYS_3253_00_MAGIC_MAGIC_START_EFFECT_H
#define SO3_OVERLAYS_3253_00_MAGIC_MAGIC_START_EFFECT_H

#include "types.h"

class BattleMagicScript;

/**
 * @brief Show the spinning rings of a spell that starts. They face the way the caster does and their color depends on its side.
 * @param self Script of the spell.
 * @param delay Time before the rings appear.
 */
void create_magic_start_rings(BattleMagicScript* self, float delay);

#endif
