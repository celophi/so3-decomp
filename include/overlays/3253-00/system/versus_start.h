#ifndef SO3_OVERLAYS_3253_00_SYSTEM_VERSUS_START_H
#define SO3_OVERLAYS_3253_00_SYSTEM_VERSUS_START_H

#include "types.h"

struct Battle1F7840Owner;

/**
 * @brief Draw the start banner of a versus battle twice, plain and shifted in a second color. The second image
 *        shakes.
 * @param self Versus start banner.
 */
void build_versus_start_packet(Battle1F7840Owner* self);

#endif
