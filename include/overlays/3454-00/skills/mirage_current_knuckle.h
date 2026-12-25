#ifndef SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_CURRENT_KNUCKLE_H
#define SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_CURRENT_KNUCKLE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"

class Battle2ECF30Object3;

/**
 * @brief Run Mirage's Current Knuckle: three punches, turning to the target before the second and the third.
 * @param self Actor to work on.
 */
void update_mirage_current_knuckle(Battle2ECF30Object3* self);

#endif
