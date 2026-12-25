#ifndef SO3_OVERLAYS_3454_00_SKILLS_TRI_FUNNEL_H
#define SO3_OVERLAYS_3454_00_SKILLS_TRI_FUNNEL_H

#include "types.h"

class BattleRogerActor;

/**
 * @brief Tell the fish, the ball and the bee to leave, and forget them.
 * @param self Roger.
 */
void end_tri_funnel(BattleRogerActor* self);

/**
 * @brief Update the ability that sends out the fish, the ball and the bee. They stay for 5 to 12 seconds, depending on the level.
 * @param actor Roger.
 */
void update_tri_funnel(void* actor);

#endif
