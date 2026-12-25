#ifndef SO3_OVERLAYS_3454_00_MAGIC_MAGIC_START_EFFECT_H
#define SO3_OVERLAYS_3454_00_MAGIC_MAGIC_START_EFFECT_H

#include "types.h"

struct Battle386250Object7;
class BattleMagicScript;

/**
 * @brief Show the spinning rings of a spell that starts. Their color depends on the side of the caster.
 * @param self Script of the spell.
 * @param direction Direction the rings face, or null for the direction of the caster.
 * @param delay Time before the rings appear.
 */
void create_magic_start_rings(BattleMagicScript* self, Battle386250Object7* direction, float delay);

#endif
