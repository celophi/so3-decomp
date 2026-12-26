#ifndef SO3_OVERLAYS_3253_00_SKILLS_PLUTO_HORN_H
#define SO3_OVERLAYS_3253_00_SKILLS_PLUTO_HORN_H

#include "types.h"

class BattleMariaActor;

/**
 * @brief Update Pluto Horn: aim, then fire 5, 7 or 10 lasers by the level of the ability. All but the first are scattered.
 * @param self Maria.
 */
void update_pluto_horn_skill(BattleMariaActor* self);

#endif
