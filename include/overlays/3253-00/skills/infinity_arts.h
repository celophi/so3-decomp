#ifndef SO3_OVERLAYS_3253_00_SKILLS_INFINITY_ARTS_H
#define SO3_OVERLAYS_3253_00_SKILLS_INFINITY_ARTS_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"

class BattleCliffActor;

/**
 * @brief Stop Infinity Arts early and fade out its attack.
 * @param self Actor to work on.
 */
void stop_cliff_infinity_arts(BattleCliffActor* self);

/**
 * @brief Run Cliff's Infinity Arts: ten hits, turning to the target and moving the attack along between them.
 * @param self Actor to work on.
 */
void update_cliff_infinity_arts(BattleCliffActor* self);

#endif
