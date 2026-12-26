#ifndef SO3_OVERLAYS_3454_00_SKILLS_BLADE_REACTOR_H
#define SO3_OVERLAYS_3454_00_SKILLS_BLADE_REACTOR_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class Battle2B17D0Object3;
class Battle2B2050Object4;
class BattleFaytActor;

/**
 * @brief Update the ability in which Fayt steps to one side of his target and then strikes.
 *
 * The side with more free room is chosen, or a random one when both are free.
 *
 * @param self Fayt.
 *
 * TODO: My guess is that this is the skill Reflection.
 */
void update_sidestep_attack(Battle2B17D0Object3* self);

/**
 * @brief Create the hit effect of one of the three strikes.
 * @param self Fayt.
 * @param strike Strike number from 0 to 2. The later two are placed behind the Bip01 node.
 */
void create_blade_reactor_attack(Battle2B2050Object4* self, s32 strike);

#endif
