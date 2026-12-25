#ifndef SO3_OVERLAYS_3454_00_INTERFACE_DIRECTION_ARROWS_H
#define SO3_OVERLAYS_3454_00_INTERFACE_DIRECTION_ARROWS_H

#include "types.h"

struct Battle25A830;
struct Battle25B420Object;

/**
 * @brief Draw one arrow that points away from the controlled actor, with its label.
 * @param self Direction arrows.
 * @param index 0 for the enemy arrow, 1 and 2 for the ally arrows.
 */
void draw_direction_arrow(Battle25A830* self, s32 index);

/**
 * @brief Step the color wave of the arrows and the blinking of their labels.
 * @param self Direction arrows.
 */
void update_arrow_colors(Battle25B420Object* self);

#endif
