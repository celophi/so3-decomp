#ifndef SO3_OVERLAYS_3454_00_SKILLS_MIGHT_DISCHARGE_H
#define SO3_OVERLAYS_3454_00_SKILLS_MIGHT_DISCHARGE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class Battle2DE3D0Object3;
class BattleCliffActor;

/**
 * @brief Stop Might Discharge early. The effect only fades if the charge is not complete.
 * @param self Actor to work on.
 */
void stop_cliff_might_discharge(BattleCliffActor* self);

void update_cliff_might_discharge(Battle2DE3D0Object3* self);

#endif
