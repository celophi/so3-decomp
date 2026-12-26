#ifndef SO3_OVERLAYS_3253_00_EFFECTS_RING_OBJECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_RING_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

struct Battle3AE210Object
{
    u8 unk00[0x950];
    float unk950;
    float unk954;
    u32 unk958;
    float unk95c;
    float unk960;
    u32 unk964;
    float unk968;
};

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
static inline void set_ring_shape(Battle3AE210Object* self, u32 outer_color, u32 inner_color, float outer_radius, float inner_radius, float height)
{
    self->unk950 = outer_radius;
    self->unk958 = outer_color;
    self->unk954 = color_alpha(outer_color);
    self->unk95c = inner_radius;
    self->unk964 = inner_color;
    self->unk960 = color_alpha(inner_color);
    self->unk968 = height;
}

#endif
