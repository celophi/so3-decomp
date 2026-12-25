#ifndef SO3_OVERLAYS_3454_00_SKILLS_METEOR_SWARM_SKILL_H
#define SO3_OVERLAYS_3454_00_SKILLS_METEOR_SWARM_SKILL_H

#include "types.h"

class BattleSophiaActor;

/**
 * @brief Run Sophia's cast of Meteor Swarm. Her motion loops until the spell is finished.
 * @param self Actor to work on.
 */
void update_sophia_meteor_swarm(BattleSophiaActor* self);

#endif
