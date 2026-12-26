#ifndef SO3_OVERLAYS_3253_00_SKILLS_HAMMER_OF_MIGHT_H
#define SO3_OVERLAYS_3253_00_SKILLS_HAMMER_OF_MIGHT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleCliffActor;

/**
 * @brief Stop Hammer of Might early and fade out its effect.
 * @param self Actor to work on.
 */
void stop_cliff_hammer_of_might(BattleCliffActor* self);

/**
 * @brief Run Cliff's Hammer of Might: an effect that follows him, then an attack on the ground in front of him.
 * @param self Actor to work on.
 */
void update_cliff_hammer_of_might(BattleCliffActor* self);

#endif
