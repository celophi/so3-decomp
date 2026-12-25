#ifndef SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_CRESCENT_LOCUS_H
#define SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_CRESCENT_LOCUS_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleMirageActor;

/**
 * @brief Run Mirage's Crescent Locus: one attack with one hit window.
 * @param self Actor to work on.
 */
void update_mirage_crescent_locus(BattleMirageActor* self);

#endif
