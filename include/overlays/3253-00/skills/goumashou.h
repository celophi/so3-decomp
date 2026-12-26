#ifndef SO3_OVERLAYS_3253_00_SKILLS_GOUMASHOU_H
#define SO3_OVERLAYS_3253_00_SKILLS_GOUMASHOU_H

#include "types.h"

class BattleAlbelActor;

/**
 * @brief Run Albel's Goumashou: one attack with four hit windows, turning to the target twice.
 * @param self Actor to work on.
 */
void update_albel_goumashou(BattleAlbelActor* self);

#endif
