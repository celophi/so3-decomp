#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_ENEMY_PLAN_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_ENEMY_PLAN_H

#include "types.h"

class BattleEnemyActor;

struct Battle28AC40Object2;
struct Battle28AE20Object2;
struct Battle28B4F0Object3;
struct Battle28BBD0Object2;
struct Battle28BEC0Object18;
struct Battle28BEC0Object19;
class Battle28C440Object4;
struct Battle28C440Object5;
class Battle28C690Object10;
struct Battle28C690Object11;
class Battle28CC60Object10;
struct Battle28CC60Object11;
class Battle28D2C0Object10;
struct Battle28DAA0Actor;
struct Battle28EC90Object2;
struct Battle28F080Object2;
class BattleActor;

/**
 * @brief Plan a random attack spell from the active behavior of an enemy.
 *
 * Spells that do less than half damage to the target are left out.
 *
 * @param self Enemy.
 * @param target Opponent.
 * @return 1 if one was planned.
 */
s32 plan_enemy_attack_spell(Battle28AC40Object2* self, void* target);

/**
 * @brief Plan a spell that strengthens the side of an enemy or weakens a character.
 *
 * It tries once per second at most.
 *
 * @param self Enemy.
 * @return 1 if one was planned.
 */
s32 plan_enemy_support_spell(Battle28AE20Object2* self);

/**
 * @brief Plan a spell that heals or cures a member of the side of an enemy.
 * @param self Enemy.
 * @return 1 if one was planned.
 */
s32 plan_enemy_healing_spell(Battle28B4F0Object3* self);

/**
 * @brief Return whether a target stands behind an enemy and in the range of a special attack.
 * @param self Enemy.
 * @param target Target actor.
 * @return Whether it does.
 * TODO: My guess is that this is behind the enemy, because the target lies against its direction.
 */
bool is_behind_in_reach(Battle28BBD0Object2* self, BattleActor* target);

/**
 * @brief Remember what an attacker did to an enemy.
 *
 * The enemy learns how well guarding and dodging work against each attack of each opponent.
 *
 * @param self Enemy that was hit.
 * @param attacker Attacker, or null.
 * @param unused Unused.
 * @param unused2 Unused.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param unused3 Unused.
 */
void record_enemy_damage(Battle28BEC0Object18* self, Battle28BEC0Object19* attacker, s32 unused, s32 unused2, s32 hp_damage, s32 mp_damage, s32 unused3);

/**
 * @brief Start a random special attack that reaches a target.
 * @param self Enemy.
 * @param target Opponent.
 * @return 1 if an attack started.
 */
s32 start_planned_special_attack(Battle28C440Object4* self, Battle28C440Object5* target);

/**
 * @brief Start an attack that connects before the target can act, or walk up to the target first.
 * @param self Enemy.
 * @param attack_kind 0 for the light attacks, 1 for the heavy ones.
 * @param target Opponent.
 * @param target_fury Fury of the target.
 * @return 1 if something started.
 */
s32 start_fast_enemy_attack(Battle28C690Object10* self, s32 attack_kind, Battle28C690Object11* target, float target_fury);

/**
 * @brief Start a spell or attack on a target, or walk up to the target first.
 *
 * The choices of the active behavior come first, then a random attack.
 *
 * @param self Enemy.
 * @param attack_kind 0 for the light attacks, 1 for the heavy ones.
 * @param target Opponent.
 * @param must_be_fast Nonzero if it has to connect before the attack of the target.
 * @return 1 if something started.
 */
s32 start_planned_enemy_attack(Battle28CC60Object10* self, s32 attack_kind, Battle28CC60Object11* target, s32 must_be_fast);

/**
 * @brief Start what an enemy has planned.
 *
 * In a tutorial battle it only follows the behavior table.
 *
 * @param self Enemy.
 * @return 1 if there was a plan to handle.
 */
s32 start_enemy_plan(Battle28D2C0Object10* self);

/**
 * @brief Decide what an enemy does next.
 *
 * Follows the attacks of the other side and plans a guard, a dodge or a counterattack for the most important one that can still
 * hit. Without such an attack it plans an attack or an approach.
 * @param self Character.
 */
void plan_enemy_action(Battle28DAA0Actor* self);

/**
 * @brief Change the chances of an enemy for the chosen difficulty.
 * @param self Enemy.
 */
void apply_enemy_difficulty(Battle28EC90Object2* self);

/**
 * @brief Clear everything an enemy has planned and learned.
 * @param self Enemy.
 */
void reset_enemy_plan(Battle28F080Object2* self);

void reset_enemy_plan_on_state_change(BattleEnemyActor * self, u8 first_code, u8 second_code);

#endif
