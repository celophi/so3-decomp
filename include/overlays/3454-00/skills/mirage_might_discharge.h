#ifndef SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_MIGHT_DISCHARGE_H
#define SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_MIGHT_DISCHARGE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleMirageActor;

/**
 * @brief Run Mirage's Might Discharge: one attack at her position with one hit window.
 * @param self Actor to work on.
 */
void update_mirage_might_discharge(BattleMirageActor* self);

#endif
