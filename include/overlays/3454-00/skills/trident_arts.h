#ifndef SO3_OVERLAYS_3454_00_SKILLS_TRIDENT_ARTS_H
#define SO3_OVERLAYS_3454_00_SKILLS_TRIDENT_ARTS_H

#include "types.h"

class Battle2D4860Object5;
class BattleMariaActor;

/**
 * @brief Stop Trident Arts: release its sounds and fade the hit effect out.
 * @param self Maria.
 */
void stop_trident_arts(BattleMariaActor* self);

/**
 * @brief Update Trident Arts: create an attack with three hit windows. Maria turns to the target before the second and the third kick.
 * @param self Maria.
 */
void update_trident_arts_skill(Battle2D4860Object5* self);

#endif
