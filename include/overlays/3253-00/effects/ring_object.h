#ifndef SO3_OVERLAYS_3253_00_EFFECTS_RING_OBJECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_RING_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

/**
 * @brief Get the alpha of a packed color.
 * @param color The color.
 * @return Its alpha.
 */
static inline u32 color_alpha(u32 color)
{
    return (color >> 24) & 0xFF;
}

/**
 * @brief Set the size and the colors of a ring.
 * @param self Ring to change.
 * @param outer_color Color of the outer edge.
 * @param inner_color Color of the inner edge.
 * @param outer_radius Radius of the outer edge.
 * @param inner_radius Radius of the inner edge.
 * @param height Height between the edges.
 */
static inline void set_ring_shape(BattleRingModel* self, u32 outer_color, u32 inner_color, float outer_radius, float inner_radius, float height)
{
    self->outer_radius = outer_radius;
    self->outer_color = outer_color;
    self->outer_alpha = color_alpha(outer_color);
    self->inner_radius = inner_radius;
    self->inner_color = inner_color;
    self->inner_alpha = color_alpha(inner_color);
    self->height = height;
}

#endif
