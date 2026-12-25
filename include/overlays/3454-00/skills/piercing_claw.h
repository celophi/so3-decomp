#ifndef SO3_OVERLAYS_3454_00_SKILLS_PIERCING_CLAW_H
#define SO3_OVERLAYS_3454_00_SKILLS_PIERCING_CLAW_H

#include "types.h"

class Battle2C86F0Object3;
class BattleRogerActor;

/**
 * @brief Stop Piercing Claw: release its sounds and fade the hit effect out.
 * @param self Roger.
 */
void stop_piercing_claw(BattleRogerActor* self);

/**
 * @brief Update Piercing Claw: create an attack that follows Roger and can hit from frame 57 to 115.
 * @param self Roger.
 */
void update_piercing_claw_skill(Battle2C86F0Object3* self);

#endif
