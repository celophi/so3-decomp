#ifndef SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_TRIPLE_KICK_H
#define SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_TRIPLE_KICK_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleMirageActor;

/**
 * @brief Run Mirage's Triple Kick: three kicks, turning to the target between them.
 * @param self Actor to work on.
 */
void update_mirage_triple_kick(BattleMirageActor* self);

#endif
