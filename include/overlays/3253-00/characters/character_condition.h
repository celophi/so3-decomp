#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_CONDITION_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_CONDITION_H

#include "types.h"

class BattleActor;

/**
 * @brief Give an actor without HP or MP the chance to stay in the battle.
 *
 * An accessory that revives is used up for it. Otherwise luck, fury and the equipment decide, and 1 HP and MP are
 * left.
 *
 * @param self Actor to test.
 * @return 1 if it survived, otherwise 0.
 */
s32 try_survive_defeat(BattleActor* self);

void recover_fury(BattleActor* self);

/**
 * @brief End the sequencer, the status effects and the aura of an actor.
 * @param actor Actor to change.
 */
void release_actor_effects(void* actor);

#endif
