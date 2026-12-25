#ifndef SO3_OVERLAYS_3454_00_SKILLS_AURA_WALL_H
#define SO3_OVERLAYS_3454_00_SKILLS_AURA_WALL_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleAlbelActor;

/**
 * @brief Run Albel's Aura Wall. The wall stays after the motion is over, and a new battle skill ends it.
 * @param self Actor to work on.
 */
void update_albel_aura_wall(BattleAlbelActor* self);

#endif
