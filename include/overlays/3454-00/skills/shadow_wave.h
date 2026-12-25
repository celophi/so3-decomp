#ifndef SO3_OVERLAYS_3454_00_SKILLS_SHADOW_WAVE_H
#define SO3_OVERLAYS_3454_00_SKILLS_SHADOW_WAVE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"

class BattleNelActor;

/**
 * @brief Update Shadow Wave: create an attack that can hit from frame 38 to 67. From frame 68 on it goes on without Nel.
 * @param self Nel.
 */
void update_shadow_wave_skill(BattleNelActor* self);

#endif
