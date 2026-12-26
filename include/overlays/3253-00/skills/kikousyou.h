#ifndef SO3_OVERLAYS_3253_00_SKILLS_KIKOUSYOU_H
#define SO3_OVERLAYS_3253_00_SKILLS_KIKOUSYOU_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleAlbelActor;

/**
 * @brief Run Albel's Kikousyou: an effect while he prepares, then the shot that flies from his hand.
 * @param self Actor to work on.
 */
void update_albel_kikousyou(BattleAlbelActor* self);

#endif
