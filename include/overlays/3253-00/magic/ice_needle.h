#ifndef SO3_OVERLAYS_3253_00_MAGIC_ICE_NEEDLE_H
#define SO3_OVERLAYS_3253_00_MAGIC_ICE_NEEDLE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

struct Battle387B00Object9;

/**
 * @brief Shoot the next needle. The first one flies straight at the target and brings the particles for all; the others stray a little.
 * @param self Spell script.
 */
void create_ice_needle(Battle387B00Object9* self);

#endif
