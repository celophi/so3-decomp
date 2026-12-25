#ifndef SO3_OVERLAYS_3454_00_EFFECTS_RING_OBJECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_RING_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

struct Battle3AE210Object;

/**
 * @brief Set the size and the colors of a ring.
 * @param self Ring to change.
 * @param outer_color Color of the outer edge.
 * @param inner_color Color of the inner edge.
 * @param outer_radius Radius of the outer edge.
 * @param inner_radius Radius of the inner edge.
 * @param height Height between the edges.
 */
void set_ring_shape(Battle3AE210Object* self, u32 outer_color, u32 inner_color, float outer_radius, float inner_radius, float height);

#endif
