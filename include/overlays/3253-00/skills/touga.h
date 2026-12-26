#ifndef SO3_OVERLAYS_3253_00_SKILLS_TOUGA_H
#define SO3_OVERLAYS_3253_00_SKILLS_TOUGA_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"

class BattleNelActor;

/**
 * @brief Update Touga: at frame 36 throw three ice daggers in a fan. They share one particle object.
 * @param self Nel.
 */
void update_touga_skill(BattleNelActor* self);

#endif
