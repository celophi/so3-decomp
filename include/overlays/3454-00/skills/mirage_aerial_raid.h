#ifndef SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_AERIAL_RAID_H
#define SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_AERIAL_RAID_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"

class Battle2EE2E0Object5;
class BattleMirageActor;

/**
 * @brief Stop Aerial Raid early and fade out its attack.
 * @param self Actor to work on.
 */
void stop_mirage_aerial_raid(BattleMirageActor* self);

/**
 * @brief Run Mirage's Aerial Raid. Chaining the skill chooses the other ending. An actor that no player controls takes one by chance.
 * @param self Actor to work on.
 */
void update_mirage_aerial_raid(Battle2EE2E0Object5* self);

#endif
