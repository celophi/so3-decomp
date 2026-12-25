#ifndef SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_AVENGER_CHARGE_H
#define SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_AVENGER_CHARGE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"

class Battle2EC680Object5;

/**
 * @brief Run Mirage's Avenger Charge: ten hit windows, turning to the target between them. She ends it early if the attack misses.
 * @param self Actor to work on.
 */
void update_mirage_avenger_charge(Battle2EC680Object5* self);

#endif
