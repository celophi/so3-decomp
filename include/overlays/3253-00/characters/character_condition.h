#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_CONDITION_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_CONDITION_H

#include "types.h"

class BattleActor;

/**
 * @brief End the sequencer, the status effects and the aura of an actor.
 * @param actor Actor to change.
 */
void release_actor_effects(void* actor);

#endif
