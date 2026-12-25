#ifndef SO3_OVERLAYS_3454_00_MAGIC_ITEM_EFFECT_OBJECT_H
#define SO3_OVERLAYS_3454_00_MAGIC_ITEM_EFFECT_OBJECT_H

#include "types.h"

/**
 * @brief Push an actor away from the blast and apply the item's change to it.
 * @param blast Blast that hit.
 * @param hit_actor Actor that was hit.
 */
void apply_item_blast_hit(void* blast, void* hit_actor);

#endif
