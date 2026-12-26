#ifndef SO3_OVERLAYS_3253_00_SKILLS_MAKOUSEN_H
#define SO3_OVERLAYS_3253_00_SKILLS_MAKOUSEN_H

#include "types.h"

class BattleAlbelActor;

/**
 * @brief Run Albel's Makousen. Each time the player chains it, he goes on draining.
 * @param self Actor to work on.
 */
void update_albel_makousen(BattleAlbelActor* self);

#endif
