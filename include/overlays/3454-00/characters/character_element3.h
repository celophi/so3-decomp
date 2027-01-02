#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_CHARACTER_ELEMENT3_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_CHARACTER_ELEMENT3_H

#include "types.h"
#include "overlays/3454-00/battle_vectors.h"

class BattleActor;

#define DEADLY_ELEMENT_RATE 10.0f

/**
 * @brief Return the damage rate of elements against a target.
 * @param self Attacker.
 * @param target Actor that is hit.
 * @param elements Elements of the hit.
 * @return Factor for the damage; DEADLY_ELEMENT_RATE for a deadly weakness.
 */
float get_element_damage_rate(void* self, BattleActor* target, u32 elements);

/**
 * @brief Return the side of an actor.
 *
 * Outside a versus battle, or without a viewer, it only tells whether the actor is an enemy.
 *
 * @param self Actor to test.
 * @param viewer Actor whose view counts in a versus battle, or null.
 * @return 0 for the own side, 1 for the opponents.
 */
u8 battle_get_side(BattleActor* self, void* viewer);

#endif
