#ifndef SO3_OVERLAYS_3454_00_MAGIC_EXPLOSION_H
#define SO3_OVERLAYS_3454_00_MAGIC_EXPLOSION_H

#include "types.h"

struct Battle3907D0Object;
class BattleMagicScript;

void* construct_explosion(Battle3907D0Object* self);

/**
 * @brief Start the explosion on the ground below the first target, with its own copy of the hit shape and with its sequence.
 * @param self Spell script.
 */
void create_explosion(BattleMagicScript* self);

#endif
