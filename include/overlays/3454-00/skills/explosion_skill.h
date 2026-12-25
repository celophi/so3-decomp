#ifndef SO3_OVERLAYS_3454_00_SKILLS_EXPLOSION_SKILL_H
#define SO3_OVERLAYS_3454_00_SKILLS_EXPLOSION_SKILL_H

#include "types.h"

class BattleSophiaActor;

/**
 * @brief Run Sophia's cast of Explosion. The spell starts in the middle of the motion.
 * @param self Actor to work on.
 */
void update_sophia_explosion(BattleSophiaActor* self);

#endif
