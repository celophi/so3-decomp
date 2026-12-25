#ifndef SO3_OVERLAYS_3454_00_SKILLS_STAR_FALL_H
#define SO3_OVERLAYS_3454_00_SKILLS_STAR_FALL_H

#include "types.h"

class Battle2CA9D0Object4;
class BattleRogerActor;

/**
 * @brief Stop what is left of Star Fall: release its two moving sounds and fade the effect out.
 * @param self Roger.
 */
void stop_roger_skill_effects(BattleRogerActor* self);

/**
 * @brief Update Star Fall: at frame 60 create the attack at the target with its ten hit windows, and let two sounds follow nodes of it.
 * @param self Roger.
 */
void update_star_fall_skill(Battle2CA9D0Object4* self);

#endif
