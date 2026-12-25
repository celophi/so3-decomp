#ifndef SO3_OVERLAYS_3454_00_SKILLS_ADRAY_TITAN_FIST_H
#define SO3_OVERLAYS_3454_00_SKILLS_ADRAY_TITAN_FIST_H

#include "types.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"

class Battle2F3850Object4;

/**
 * @brief Run Adray's Titan Fist: an attack placed near the target that shakes the camera. Its model and its added effects depend on the skill level.
 * @param self Actor to work on.
 */
void update_adray_titan_fist(Battle2F3850Object4* self);

#endif
