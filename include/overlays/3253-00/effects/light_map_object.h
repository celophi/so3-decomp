#ifndef SO3_OVERLAYS_3253_00_EFFECTS_LIGHT_MAP_OBJECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_LIGHT_MAP_OBJECT_H

#include "types.h"

struct Battle3A36F0Object;
struct Battle3A36F0Object2;
struct Battle3A3890Object8;

/**
 * @brief Place the points of the light spot in a square and lay them on the ground.
 * @param self Light spot to work on.
 * @param points Points to fill.
 */
void place_light_map_points(Battle3A36F0Object2* self, Battle3A36F0Object* points);

/**
 * @brief Draw the light spot into its draw buffer. It gets larger and darker the higher its light is.
 * @param self Light spot to draw.
 */
void draw_light_map(Battle3A3890Object8* self);

#endif
