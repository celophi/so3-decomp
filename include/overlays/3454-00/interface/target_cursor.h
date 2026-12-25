#ifndef SO3_OVERLAYS_3454_00_INTERFACE_TARGET_CURSOR_H
#define SO3_OVERLAYS_3454_00_INTERFACE_TARGET_CURSOR_H

#include "types.h"

struct Battle25C070Object;

/**
 * @brief Draw the arrow next to the player's target and the fury gauge of the target.
 * @param self Target cursor.
 */
void draw_target_cursor(Battle25C070Object* self);

#endif
