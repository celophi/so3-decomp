#ifndef SO3_OVERLAYS_3253_00_EFFECTS_INLINE_METHODS_H
#define SO3_OVERLAYS_3253_00_EFFECTS_INLINE_METHODS_H

#include "types.h"
#include "overlays/3454-00/battle_particle_grid.h"

struct Battle3CA1E0Object4;

/**
 * @brief Emit the particles of a burst from its two emitters at their intervals, and note when both are done.
 * @param self Burst.
 */
void update_particle_burst(Battle3CA1E0Object4* self);

#endif
