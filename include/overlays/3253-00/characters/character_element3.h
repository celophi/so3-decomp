#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_ELEMENT3_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_ELEMENT3_H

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

#endif
