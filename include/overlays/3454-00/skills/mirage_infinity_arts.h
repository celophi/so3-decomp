#ifndef SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_INFINITY_ARTS_H
#define SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_INFINITY_ARTS_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"

class Battle2EAB50Object5;

/**
 * @brief Run Mirage's Infinity Arts: ten hits, turning to the target and moving the attack along between them.
 * @param self Actor to work on.
 */
void update_mirage_infinity_arts(Battle2EAB50Object5* self);

#endif
