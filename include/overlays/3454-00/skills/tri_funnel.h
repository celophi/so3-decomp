#ifndef SO3_OVERLAYS_3454_00_SKILLS_TRI_FUNNEL_H
#define SO3_OVERLAYS_3454_00_SKILLS_TRI_FUNNEL_H

#include "types.h"

class BattleRogerActor;

/**
 * @brief Update the ability that sends out the fish, the ball and the bee. They stay for 5 to 12 seconds, depending on the level.
 * @param actor Roger.
 */
void update_tri_funnel(void* actor);

#endif
