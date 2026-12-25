#ifndef SO3_OVERLAYS_3454_00_MAGIC_LIGHTNING_BIND_H
#define SO3_OVERLAYS_3454_00_MAGIC_LIGHTNING_BIND_H

#include "types.h"

class BattleMagicScript;

/**
 * @brief Shoot the lightning of Lightning Blast from the hand of the caster toward the first target.
 * @param self Spell script.
 */
void create_lightning_blast(BattleMagicScript* self);

#endif
