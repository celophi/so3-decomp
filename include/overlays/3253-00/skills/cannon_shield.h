#ifndef SO3_OVERLAYS_3253_00_SKILLS_CANNON_SHIELD_H
#define SO3_OVERLAYS_3253_00_SKILLS_CANNON_SHIELD_H

#include "types.h"

class BattleRogerActor;

/**
 * @brief Update Cannon Shield: create the cannon with the files for its missiles and explosions, and wait for the end of the motion.
 * @param self Roger.
 */
void update_cannon_shield_skill(BattleRogerActor* self);

#endif
