#ifndef SO3_OVERLAYS_3454_00_SKILLS_SPLITTING_SKY_H
#define SO3_OVERLAYS_3454_00_SKILLS_SPLITTING_SKY_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"

class BattleNelActor;

/**
 * @brief Stop Splitting Sky: release its sounds, end the motion loop of the hit effect and fade it out.
 * @param self Nel.
 */
void stop_splitting_sky(BattleNelActor* self);

/**
 * @brief Update Splitting Sky. The hitting part of the motion repeats as long as the button is pressed again in time and the fury can be paid.
 * @param self Nel.
 */
void update_splitting_sky_skill(BattleNelActor* self);

#endif
