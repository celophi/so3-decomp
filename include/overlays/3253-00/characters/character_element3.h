#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_ELEMENT3_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_ELEMENT3_H

#include "types.h"
#include "overlays/3454-00/battle_vectors.h"

class BattleActor;

/**
 * @brief Start the counterattack that the factors of an actor give when it is hit.
 *
 * The weaker one returns a quarter of the damage, the stronger one all of it.
 *
 * @param self Actor that was hit.
 * @param attacker Actor to strike back at.
 * @param hp_damage HP damage of the hit.
 * @param mp_damage MP damage of the hit.
 */
void start_counter_attack(BattleActor* self, BattleActor* attacker, s32 hp_damage, s32 mp_damage);

void start_added_attack(BattleActor* self, BattleActor* target, const FieldVec4A* position, s32 hit_kind, s32 action, s32 hp_damage, s32 mp_damage);

/**
 * @brief Return the damage rate of elements against a target.
 * @param self Attacker.
 * @param target Actor that is hit.
 * @param elements Elements of the hit.
 * @return Factor for the damage; 10 for a deadly weakness.
 */
float get_element_damage_rate(void* self, BattleActor* target, u32 elements);

#endif
