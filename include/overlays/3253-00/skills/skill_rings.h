#ifndef SO3_OVERLAYS_3253_00_SKILLS_SKILL_RINGS_H
#define SO3_OVERLAYS_3253_00_SKILLS_SKILL_RINGS_H

#include "types.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_vu0.h"
#include "overlays/lib/vector.h"

/**
 * @brief Set the size and the colors of a ring.
 * @param ring Ring to change.
 * @param outer_color Color of the outer edge.
 * @param inner_color Color of the inner edge.
 * @param outer_radius Radius of the outer edge.
 * @param inner_radius Radius of the inner edge.
 * @param height Height between the edges.
 */
static inline void set_skill_ring_shape(BattleRingModel* ring, u32 outer_color, u32 inner_color, float outer_radius, float inner_radius, float height)
{
    // TODO: My guess is that the sizes are floats; BattleRingModel declares them as words.
    ring->outer_radius = outer_radius;
    ring->outer_color = outer_color;
    *(float*)&ring->outer_alpha = (float)((outer_color >> 24) & 0xFF);
    *(float*)&ring->inner_radius = inner_radius;
    ring->inner_color = inner_color;
    *(float*)&ring->inner_alpha = (float)((inner_color >> 24) & 0xFF);
    *(float*)&ring->height = height;
}

#endif
