#ifndef SO3_OVERLAYS_3253_00_EFFECTS_SHOCK_WAVE_OBJECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_SHOCK_WAVE_OBJECT_H

#include "types.h"

struct Battle396210Object;
struct Battle3968D0Bounds;
struct Battle3968D0Object;
class FieldVec4A;

void* func_0038FA50(Battle396210Object* self, void* owner);

/**
 * @brief Advance both circles of a shock wave, flicker its tint, and hit every standing actor of the other side that touches it. The hit test runs at a fixed interval while the battle is going on.
 * @param self Shock wave to advance.
 */
void advance_shock_wave(Battle3968D0Object* self);

/**
 * @brief Get half the size of a box.
 * @param self Box with its two corners.
 * @param out Receives the half extent.
 */
void get_box_half_extent(Battle3968D0Bounds* self, FieldVec4A* out);

/**
 * @brief Get the center of a box and the radius of the sphere around it.
 * @param self Box with its two corners.
 * @param out Receives the center, with the radius as its last component.
 */
void get_box_center_and_radius(Battle3968D0Bounds* self, FieldVec4A* out);

/**
 * @brief Store one vector in two places.
 * @param first First place that receives the vector.
 * @param second Second place that receives the vector.
 * @param source Vector to copy.
 */
void copy_quadword_to_both(unsigned __int128* first, unsigned __int128* second, const unsigned __int128* source);

#endif
