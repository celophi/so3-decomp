#ifndef SO3_OVERLAYS_3454_00_SKILLS_TOUGA_H
#define SO3_OVERLAYS_3454_00_SKILLS_TOUGA_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"

class Battle2D1E70Object6;

/**
 * @brief Update Touga: at frame 36 throw three ice daggers in a fan. They share one particle object.
 * @param self Nel.
 */
void update_touga_skill(Battle2D1E70Object6* self);

#endif
