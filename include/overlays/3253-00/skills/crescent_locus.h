#ifndef SO3_OVERLAYS_3253_00_SKILLS_CRESCENT_LOCUS_H
#define SO3_OVERLAYS_3253_00_SKILLS_CRESCENT_LOCUS_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleMariaActor;

/**
 * @brief Stop Crescent Locus: release its sounds and fade the hit effect out if it can still hit.
 * @param self Maria.
 */
void stop_crescent_locus(BattleMariaActor* self);

/**
 * @brief Update Crescent Locus: create an attack that can hit from frame 20 to 50 and wait for the end of the motion.
 * @param self Maria.
 */
void update_crescent_locus_skill(BattleMariaActor* self);

#endif
