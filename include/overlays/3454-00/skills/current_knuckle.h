#ifndef SO3_OVERLAYS_3454_00_SKILLS_CURRENT_KNUCKLE_H
#define SO3_OVERLAYS_3454_00_SKILLS_CURRENT_KNUCKLE_H

#include "types.h"

class Battle2DCCA0Object3;
class BattleCliffActor;

/**
 * @brief Run Cliff's Current Knuckle: three punches, turning to the target before the second and the third.
 * @param self Actor to work on.
 */
void update_cliff_current_knuckle(Battle2DCCA0Object3* self);

#endif
