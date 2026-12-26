#ifndef SO3_OVERLAYS_3253_00_SKILLS_CURRENT_KNUCKLE_H
#define SO3_OVERLAYS_3253_00_SKILLS_CURRENT_KNUCKLE_H

#include "types.h"

class BattleCliffActor;

/**
 * @brief Stop Current Knuckle early. The attack only fades if its last punch has not come yet.
 * @param self Actor to work on.
 */
void stop_cliff_current_knuckle(BattleCliffActor* self);

/**
 * @brief Run Cliff's Current Knuckle: three punches, turning to the target before the second and the third.
 * @param self Actor to work on.
 */
void update_cliff_current_knuckle(BattleCliffActor* self);

#endif
