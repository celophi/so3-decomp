#ifndef SO3_OVERLAYS_3454_00_SKILLS_KOURYUHA_H
#define SO3_OVERLAYS_3454_00_SKILLS_KOURYUHA_H

#include "types.h"

class BattleAlbelActor;

/**
 * @brief Run Albel's Kouryuha: one attack with nine hit windows that overlap.
 * @param self Actor to work on.
 */
void update_albel_kouryuha(BattleAlbelActor* self);

#endif
