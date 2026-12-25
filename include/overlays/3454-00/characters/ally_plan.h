#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_ALLY_PLAN_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_ALLY_PLAN_H

#include "types.h"

struct Battle281870Object3;
struct Battle281870Object4;
struct Battle281D40Object4;
struct Battle282100Object5;
struct Battle282100Object6;
class Battle2822A0Object4;
class Battle282A00Object8;
class Battle2837D0Object2;
class Battle284220Actor;
struct Battle284220Target;
class Battle285480Actor;
struct Battle285480Target;
struct Battle286650Object;
class Battle287720Object11;
struct Battle2884C0Actor;
struct Battle28A6E0Object;
struct Battle28AA20Object2;
class BattleActor;
class BattlePlayerActor;

/**
 * @brief Find an opponent for a character that the computer controls.
 *
 * It takes the nearest one, or the target of the controlled character when the strategy asks for it.
 *
 * @param self Character.
 * @param keeps_target Nonzero to keep the last target while it is near, and to store the new one.
 * @return Opponent, or null.
 */
Battle281870Object3* find_ally_target(Battle281870Object4* self, s32 keeps_target);

/**
 * @brief Find out whether a character should change its distance to reach the height of its target.
 * @param self Character.
 * @param target Target actor, or null.
 * @return 0 if the distance is right, 1 if the fitting attack has a longer reach, 2 if it has a shorter one.
 */
s32 compare_attack_range(Battle281D40Object4* self, BattleActor* target);

/**
 * @brief List the members of the own side, sorted by their relationship with a character.
 * @param self Character.
 * @param members Receives the actors, up to 11.
 * @return Number of actors.
 */
s32 list_party_by_relationship(Battle282100Object6* self, Battle282100Object5** members);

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
s32 start_fast_attack(Battle284220Actor* self, s32 attack_kind, Battle284220Target* target, float target_fury);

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
s32 start_planned_attack(Battle285480Actor* self, s32 attack_kind, Battle285480Target* target, bool must_be_fast);

/**
 * @brief Remember which support ability would help after a hit that did little damage.
 * @param self Character that attacked.
 * @param target Actor that was hit.
 * @param unused Unused.
 * @param unused2 Unused.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param is_ignored Nonzero to ignore the hit.
 */
void record_failed_player_hit(BattlePlayerActor* self, Battle286650Object* target, s32 unused, s32 unused2, s32 hp_damage, s32 mp_damage, s32 is_ignored);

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
 * @brief Set how a character plans from its tactic and its skill in attacking and defending.
 * @param self Character to set up.
 */
void apply_ally_tactics(Battle28A6E0Object* self);

/**
 * @brief Clear everything a character has planned and learned.
 * @param self Character.
 */
void reset_ally_plan(Battle28AA20Object2* self);

#endif
