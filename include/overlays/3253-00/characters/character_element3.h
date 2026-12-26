#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_ELEMENT3_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_ELEMENT3_H

#include "types.h"

struct Battle28FD00Object;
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
void start_counter_attack(BattleActor* self, s32 attacker, s32 hp_damage, s32 mp_damage);

void start_added_attack(BattleActor* self, void* target, s32 position, s32 hit_kind, s32 action, s32 hp_damage, s32 mp_damage);

/**
 * @brief Return the damage rate of elements against a target.
 * @param self Attacker.
 * @param target Actor that is hit.
 * @param elements Elements of the hit.
 * @return Factor for the damage; 10 for a deadly weakness.
 */
float get_element_damage_rate(void* self, Battle28FD00Object* target, u32 elements);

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
