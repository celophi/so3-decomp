#ifndef SO3_OVERLAYS_3454_00_SKILLS_BLADE_REACTOR_H
#define SO3_OVERLAYS_3454_00_SKILLS_BLADE_REACTOR_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class Battle2B17D0Object3;
class Battle2B2050Object4;
class BattleFaytActor;

/**
 * @brief Stop the side step attack: end its sounds and fade its hit effect out if it has not hit yet.
 * @param self Fayt.
 */
void stop_sidestep_attack(BattleFaytActor* self);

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
 * @brief Stop the two hit attack: end its sounds and fade its hit effect out if the last hit has not come yet.
 * @param self Fayt.
 */
void func_002B1CE0(BattleFaytActor* self);

/**
 * @brief Update the ability in which Fayt hits twice in one motion. The second hit pushes harder.
 * @param self Fayt.
 *
 * TODO: My guess is that this is the skill Side Kick.
 */
void func_002B1DD0(BattleFaytActor* self);

/**
 * @brief Create the hit effect of one of the three strikes.
 * @param self Fayt.
 * @param strike Strike number from 0 to 2. The later two are placed behind the Bip01 node.
 */
void create_blade_reactor_attack(Battle2B2050Object4* self, s32 strike);

/**
 * @brief Update the ability with three strikes that are chained by a button and paid with fury.
 *
 * The wait before a strike gets shorter with the level of the ability. Without a player the later strikes need an earlier hit and some luck.
 *
 * @param self Fayt.
 */
void update_blade_reactor(BattleFaytActor* self);

#endif
