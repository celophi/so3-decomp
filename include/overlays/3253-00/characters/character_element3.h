#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_ELEMENT3_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_ELEMENT3_H

#include "types.h"
#include "overlays/3454-00/battle_vectors.h"

class BattleActor;

/**
 * @brief Return the damage rate of elements against a target.
 * @param self Attacker.
 * @param target Actor that is hit.
 * @param elements Elements of the hit.
 * @return Factor for the damage; 10 for a deadly weakness.
 */
float get_element_damage_rate(void* self, BattleActor* target, u32 elements);

#endif
