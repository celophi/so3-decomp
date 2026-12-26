#ifndef SO3_OVERLAYS_3253_00_SKILLS_RAGING_HELMET_H
#define SO3_OVERLAYS_3253_00_SKILLS_RAGING_HELMET_H

#include "types.h"

class BattleRogerActor;

/**
 * @brief Stop Raging Helmet: release its sounds and fade the hit effect out.
 * @param self Roger.
 */
void stop_raging_helmet(BattleRogerActor* self);

/**
 * @brief Update Raging Helmet: create an attack that can hit from frame 120 to 180 and wait for the end of the motion.
 * @param self Roger.
 */
void update_raging_helmet_skill(BattleRogerActor* self);

#endif
