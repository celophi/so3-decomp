#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_ALLY_PLAN_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_ALLY_PLAN_H

#include "types.h"

class BattlePlayerActor;
class BattleActor;
class Battle2822A0Object4;
class Battle282A00Object8;
class Battle2837D0Object2;
class Battle284220Actor;
class BattleActor;
class Battle285480Actor;
class BattleActor;
class Battle287720Object11;
struct Battle2884C0Actor;
class BattlePlayerActor;
struct Battle28AA20Object2;
class BattleActor;
class BattlePlayerActor;

/**
 * @brief Plan the attack spell whose damage comes closest to the HP a target has left.
 * @param self Character.
 * @param target Opponent, or null.
 * @return 1 if one was planned.
 */
s32 plan_attack_spell(Battle2822A0Object4* self, BattleActor* target);

/**
 * @brief Plan a spell that strengthens the own side or weakens an opponent.
 *
 * The spells against opponents are used only when their average level is higher.
 *
 * @param self Character.
 * @return 1 if one was planned.
 */
s32 plan_support_spell(Battle282A00Object8* self);

/**
 * @brief Plan a spell that heals, cures or revives a member of the own side.
 * @param self Character.
 * @return 1 if one was planned.
 */
s32 plan_healing_spell(Battle2837D0Object2* self);

/**
 * @brief Start an ability or attack that connects before the target can act.
 * @param self Character.
 * @param attack_kind 0 for the light attacks, 1 for the heavy ones.
 * @param target Opponent.
 * @param target_fury Fury of the target.
 * @return 1 if something started.
 */
s32 start_fast_attack(Battle284220Actor* self, s32 attack_kind, BattleActor* target, float target_fury);

/**
 * @brief Start an ability or attack on a target.
 *
 * It chooses an ability at random when the HP or MP allow it, and the first attack in reach otherwise.
 *
 * @param self Character.
 * @param attack_kind 0 for the light attacks, 1 for the heavy ones.
 * @param target Opponent.
 * @param must_be_fast Whether it has to connect before the attack of the target.
 * @return 1 if something started.
 */
s32 start_planned_attack(Battle285480Actor* self, s32 attack_kind, BattleActor* target, bool must_be_fast);

/**
 * @brief Start what a character that the computer controls has planned.
 * @param self Character.
 * @return 1 if there was a plan to handle.
 */
s32 start_ally_plan(Battle287720Object11* self);

/**
 * @brief Decide what a party member the player doesn't control does next.
 *
 * Follows the attacks of the other side and plans a guard, a dodge or a counterattack for the most important one that can still
 * hit. Without such an attack it plans an attack, an approach or a skill, or a retreat to recover.
 * @param self Character.
 */
void plan_ally_action(Battle2884C0Actor* self);

/**
 * @brief Clear everything a character has planned and learned.
 * @param self Character.
 */
void reset_ally_plan(Battle28AA20Object2* self);

#endif
