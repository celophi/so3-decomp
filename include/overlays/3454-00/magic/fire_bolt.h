#ifndef SO3_OVERLAYS_3454_00_MAGIC_FIRE_BOLT_H
#define SO3_OVERLAYS_3454_00_MAGIC_FIRE_BOLT_H

#include "types.h"

struct Battle38D680Object2;

/**
 * @brief Shoot one to four bolts by the level of the spell. They leave the hand of the caster in different directions.
 * @param self Spell script.
 */
void create_fire_bolts(Battle38D680Object2* self);

#endif
