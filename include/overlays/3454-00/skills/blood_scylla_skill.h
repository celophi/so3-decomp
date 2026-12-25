#ifndef SO3_OVERLAYS_3454_00_SKILLS_BLOOD_SCYLLA_SKILL_H
#define SO3_OVERLAYS_3454_00_SKILLS_BLOOD_SCYLLA_SKILL_H

#include "types.h"

class BattleSophiaActor;

/**
 * @brief Run Sophia's cast of Blood Scylla. The spell starts together with the motion.
 * @param self Actor to work on.
 */
void update_sophia_blood_scylla(BattleSophiaActor* self);

#endif
