#ifndef SO3_OVERLAYS_3454_00_INTERFACE_DAMAGE_DRAW_H
#define SO3_OVERLAYS_3454_00_INTERFACE_DAMAGE_DRAW_H

#include "types.h"

struct Battle250170Object;

/**
 * @brief Clear the three spheres of an actor's collision shape.
 * @param self Collision shape.
 * @return The shape.
 */
void* clear_body_spheres(Battle250170Object* self);

#endif
