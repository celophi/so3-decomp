#ifndef SO3_OVERLAYS_3454_00_EFFECTS_RING_OBJECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_RING_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_models.h"

/**
 * @brief Set the size and the colors of a ring.
 * @param ring Ring to change.
 * @param outer_color Color of the outer edge. Its top byte is the alpha.
 * @param inner_color Color of the inner edge. Its top byte is the alpha.
 * @param outer_radius Radius of the outer edge.
 * @param inner_radius Radius of the inner edge.
 * @param height Height between the edges.
 */
#ifdef SO3_BATTLE_3253
static inline void set_ring_shape(BattleRingModel* ring, u32 outer_color, u32 inner_color, float outer_radius, float inner_radius, float height)
{
    ring->outer_radius = outer_radius;
    ring->outer_color = outer_color;
    ring->outer_alpha = (float)((outer_color >> 24) & 0xFF);
    ring->inner_radius = inner_radius;
    ring->inner_color = inner_color;
    ring->inner_alpha = (float)((inner_color >> 24) & 0xFF);
    ring->height = height;
}
#else
void set_ring_shape(BattleRingModel* ring, u32 outer_color, u32 inner_color, float outer_radius, float inner_radius, float height);
#endif

#endif
