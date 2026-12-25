#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_CHARACTER_ELEMENT2_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_CHARACTER_ELEMENT2_H

#include "types.h"

struct Battle2AAA10Object;
class Battle2AAB30Object4;
struct Battle2AB240Object2;
class Battle2AB440Object;
class Battle2AB490Object3;
struct Battle2AB980Object2;
struct Battle2ABD90Object2;
class BattleActor;
class BattleEnemyActor;
struct ObjAAAA0;

/**
 * @brief Choose the opponent an actor attacks.
 *
 * An actor that lures attacks is picked most of the time. Else it is the nearest, sometimes the one with the least HP,
 * or one that nobody else attacks.
 *
 * @param self Attacker.
 * @param spread_chance Chance out of 255 to leave out the targets of others.
 * @return Chosen actor, or 0.
 */
s32 choose_attack_target(BattleActor* self, u32 spread_chance);

/**
 * @brief Disable an actor and spin it around.
 * @param self Actor to change.
 * @param turns Turns to make.
 * @param speed Speed of the spin.
 */
void spin_actor(BattleActor* self, float turns, float speed);

/**
 * @brief Disable an actor with the third disable flag.
 * @param self Actor to change.
 */
void func_002AA980(BattleActor* self);

/**
 * @brief Disable an actor with the second disable flag.
 * @param self Actor to change.
 */
void func_002AAA10(Battle2AAA10Object* self);

/**
 * @brief Slow an actor down for at least the given time.
 * @param actor Actor to slow down.
 * @param duration Shortest time.
 */
void extend_slow_time(ObjAAAA0* actor, float duration);

/**
 * @brief Raise the time left of a defense boost.
 * @param actor Actor to change.
 * @param duration Lowest time left.
 */
void extend_defense_boost(ObjAAAA0* actor, float duration);

/**
 * @brief Give an actor an attack boost, unless a longer and stronger one runs.
 * @param actor Actor to change.
 * @param strength Boost in 1/256.
 * @param duration Time it lasts.
 */
void extend_attack_boost(ObjAAAA0* actor, u32 strength, float duration);

/**
 * @brief Raise the time until an actor recovers fury again.
 * @param actor Actor to change.
 * @param delay Lowest time left.
 */
void delay_fury_recovery(ObjAAAA0* actor, float delay);

/**
 * @brief Bring a defeated actor back.
 * @param self Actor to revive.
 * @param hp_rate Share of the HP to restore.
 * @param mp_rate Share of the MP to restore.
 */
void revive_actor(Battle2AAB30Object4* self, float hp_rate, float mp_rate);

/**
 * @brief Let a flying enemy that stands still come down.
 * @param self Enemy to change.
 */
void start_landing(BattleEnemyActor* self);

/**
 * @brief Let an enemy that stands still fly again.
 * @param self Enemy to change.
 */
void start_flying(BattleEnemyActor* self);

/**
 * @brief Empty the bonus gauge if it is full.
 * @param unused Not used.
 */
void clear_full_bonus_gauge(s32 unused);

/**
 * @brief Fill the bonus battle gauge, and choose the bonus when it is full.
 * @param self Actor that made the hit.
 * @param amount Amount to add.
 * @param bonus Bonus number, or negative for a random one.
 */
void fill_bonus_gauge(BattleActor* self, s32 amount, s32 bonus);

/**
 * @brief Apply the effect of a dance to an actor it reaches.
 *
 * The four dances boost attack, restore HP, restore MP and confuse. The rank of the ability and the chain raise the
 * effect.
 *
 * @param self Actor to change.
 * @param dancer Actor that dances.
 * @param ability Ability number.
 */
void apply_dance_ability(Battle2AB240Object2* self, BattleActor* dancer, s32 ability);

/**
 * @brief Count one use of ability 0x94 if the actor has it set.
 * @param self Actor that enters the battle.
 */
void func_002AB440(Battle2AB440Object* self);

/**
 * @brief Advance an actor that is disabled.
 * @param self Actor to update.
 * @return 1 once it can act again, otherwise 0.
 */
s32 update_disabled_actor(Battle2AB490Object3* self);

/**
 * @brief Turn an actor by the turn its motion made, so that the next motion starts in the same direction.
 * @param self Actor to change.
 */
void align_actor_to_model(Battle2AB980Object2* self);

/**
 * @brief Store the direction the actor's model faces.
 * @param self Actor to update.
 */
void store_model_direction(BattleActor* self);

/**
 * @brief Return the free distance between two actors.
 * @param self First actor.
 * @param target Second actor, or null.
 * @return Distance without the radii, or the largest float.
 */
float get_gap_between_actors(BattleActor* self, Battle2ABD90Object2* target);

#endif
