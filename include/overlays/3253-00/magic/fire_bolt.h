#ifndef SO3_OVERLAYS_3253_00_MAGIC_FIRE_BOLT_H
#define SO3_OVERLAYS_3253_00_MAGIC_FIRE_BOLT_H

#include "types.h"

class BattleMagicScript;
/**
 * @brief Shoot one to four bolts by the level of the spell. They leave the hand of the caster in different directions.
 * @param self Spell script.
 */
void create_fire_bolts(BattleMagicScript* self);

#endif
