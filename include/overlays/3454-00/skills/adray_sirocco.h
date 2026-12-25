#ifndef SO3_OVERLAYS_3454_00_SKILLS_ADRAY_SIROCCO_H
#define SO3_OVERLAYS_3454_00_SKILLS_ADRAY_SIROCCO_H

#include "types.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleAdrayActor;

/**
 * @brief Run Adray's Sirocco: one attack with a long hit window and a last hit that pushes the target up.
 * @param self Actor to work on.
 */
void update_adray_sirocco(BattleAdrayActor* self);

#endif
