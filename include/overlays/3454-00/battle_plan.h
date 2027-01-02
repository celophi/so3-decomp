#ifndef SO3_OVERLAYS_3454_00_BATTLE_PLAN_H
#define SO3_OVERLAYS_3454_00_BATTLE_PLAN_H

/** How a character has to change its distance for an attack that reaches the height of its target. */
enum BattleDistanceChange
{
    DISTANCE_KEEP,
    DISTANCE_FARTHER,
    DISTANCE_CLOSER
};

/** What an actor that the computer controls does next. */
enum BattlePlan
{
    BATTLE_PLAN_NONE,
    BATTLE_PLAN_GUARD,
    BATTLE_PLAN_DODGE_HEAVY,
    BATTLE_PLAN_DODGE_LIGHT,
    BATTLE_PLAN_PUNISH_HEAVY,
    BATTLE_PLAN_PUNISH_LIGHT,
    BATTLE_PLAN_ATTACK,
    BATTLE_PLAN_LIGHT_ATTACK,
    BATTLE_PLAN_HEAVY_ATTACK,
    /** An attack that connects before the target has the full fury its aura needs. */
    BATTLE_PLAN_FAST_ATTACK,
    BATTLE_PLAN_SPECIAL_ATTACK,
    BATTLE_PLAN_CAST_SPELL,
    BATTLE_PLAN_WAIT,
    BATTLE_PLAN_APPROACH,
    BATTLE_PLAN_RETREAT
};

/** Attack that is planned to follow a dodge. */
enum BattleFollowUp
{
    BATTLE_FOLLOW_UP_NONE,
    BATTLE_FOLLOW_UP_LIGHT,
    BATTLE_FOLLOW_UP_HEAVY,
    BATTLE_FOLLOW_UP_FAST
};

/** What the plans of a party member are for. */
enum BattlePlanMode
{
    BATTLE_PLAN_MODE_FIGHT,
    /** Keeps away from the enemies until HP and MP are back. */
    BATTLE_PLAN_MODE_RECOVER,
    /** Keeps away from the enemies before it casts the planned spell. */
    BATTLE_PLAN_MODE_PREPARE_SPELL
};

/** The two kinds of normal attacks; every character has six actions of each. */
enum BattleAttackKind
{
    BATTLE_ATTACK_LIGHT,
    BATTLE_ATTACK_HEAVY
};

/** When a party member may spend its fury on attacks. */
enum BattleFuryPolicy
{
    BATTLE_FURY_SPEND,
    BATTLE_FURY_KEEP_SOME,
    BATTLE_FURY_KEEP_HALF
};

#define MAX_FAILED_DODGES 12

/** Timers that keep a party member from rolling the same decision every frame. */
enum BattleCheckTimer
{
    BATTLE_CHECK_FAST_ATTACK,
    BATTLE_CHECK_ATTACK,
    BATTLE_CHECK_SUPPORT,
    BATTLE_CHECK_UNUSED,
    BATTLE_CHECK_REACTION,
    BATTLE_CHECK_COUNT
};

#endif
