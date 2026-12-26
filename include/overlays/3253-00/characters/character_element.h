#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_ELEMENT_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_ELEMENT_H

#include "types.h"

struct Battle272360Object3;
struct Battle2901D0Object2;
struct Battle2901D0Object3;
struct Battle290590Object3;
struct Battle290620Object2;
struct Battle290E00Object;
class Battle291410Object2;
struct Battle2916B0Object4;
class Battle291A40Object13;
class Battle2928D0Object2;
struct Battle2928D0Object3;
class BattleActor;
class BattleEnemyActor;
struct BattleObject6C4;
struct BattleObjectB84;
class BattlePlayerActor;

/**
 * @brief Take the HP, MP and fury cost of an ability and count its use.
 * @param self Actor that uses the ability.
 * @param ability Ability number.
 */
void pay_ability_costs(BattleActor* self, s32 ability);

/**
 * @brief Read the HP and MP cost of an ability and test whether an actor can pay both.
 *
 * The costs are zero while the timers for free abilities run. The actor must have more than the cost.
 *
 * @param self Actor that uses the ability.
 * @param ability Ability number.
 * @param hp_cost_out Receives the HP cost, or null.
 * @param mp_cost_out Receives the MP cost, or null.
 * @return 1 if both can be paid, otherwise 0.
 */
s32 can_pay_ability_points(BattleActor* self, s32 ability, Battle2901D0Object2* hp_cost_out, Battle2901D0Object3* mp_cost_out);

/**
 * @brief Return whether an actor has the fury for an ability.
 * @param self Actor that uses the ability.
 * @param ability Ability number.
 * @param cost_out Receives the scaled fury cost, or null.
 * @return Nonzero if it can be paid.
 */
s32 can_pay_ability_fury(BattleActor* self, s32 ability, void* cost_out);

/**
 * @brief Take fury from an actor. The rest stays between zero and the maximum.
 * @param self Actor to change.
 * @param amount Fury to take; nothing happens for zero and less.
 */
void battle_actor_use_fury(BattleActor* self, float amount);

/**
 * @brief Return whether an actor has the fury for one part of an attack.
 * @param self Attacker.
 * @param action Action number.
 * @param part Part of the action.
 * @param cost Output fury cost, or null.
 * @param rate Factor for the cost.
 * @return Nonzero if it can be paid.
 */
s32 can_pay_attack_fury(Battle290590Object3* self, s32 action, s32 part, void* cost, float rate);

/**
 * @brief Scale a fury cost by an actor's abilities and test it.
 * @param self Actor to test.
 * @param cost Output scaled cost, or null.
 * @param amount Base cost.
 * @param rate Factor for the cost.
 * @return 1 if the actor has enough fury, otherwise 0.
 */
s32 can_pay_fury(BattleActor* self, Battle290620Object2* cost, float amount, float rate);

/**
 * @brief Try to defeat an actor at once.
 * @param self Actor to defeat.
 * @param force Nonzero to skip the resistance.
 * @param rate Factor for the experience.
 * @return Nonzero if the actor lost all HP.
 */
s32 try_instant_defeat(BattleActor* self, s32 force, float rate);

/**
 * @brief Return the flags that keep an actor from acting.
 * @param self Actor to test.
 * @return Flags, or 0 if it can act.
 */
u8 get_actor_disable_flags(BattleActor* self);

/**
 * @brief Return whether an actor's aura still stops attacks.
 * @param self Actor to test.
 * @return 1 if it does, otherwise 0.
 */
u8 is_aura_active(Battle272360Object3* self);

/**
 * @brief Return whether an actor is still open after its own attack.
 * @param actor Actor to test.
 * @return True while the recovery timer runs.
 */
bool is_recovering_from_attack(const BattleObject6C4* actor);

/**
 * @brief Return whether an item keeps an actor from attacking.
 * @param self Actor to test.
 * @return True while the timer runs.
 */
bool func_00297650(BattlePlayerActor* self);

/**
 * @brief Return whether an actor cannot be hit at the moment.
 * @param self Actor to test.
 * @return Nonzero if it cannot.
 */
s32 is_actor_invincible(BattleActor* self);

/**
 * @brief Return whether an enemy is able to cast a skill now.
 * @param self Enemy to test.
 * @return Nonzero if it is.
 */
s32 can_enemy_cast(BattleEnemyActor* self);

/**
 * @brief Return whether an actor has less than 30 percent of its HP.
 * @param self Actor to test, or null.
 * @return 1 if it has, or without an actor.
 */
s32 is_hp_low(Battle290E00Object* self);

/**
 * @brief Return whether an actor takes no status effects.
 * @param object Actor to test.
 * @return Nonzero if it takes none.
 */
u8 is_status_immune(const BattleObjectB84* object);

/**
 * @brief Return whether an actor has left the battle.
 * @param actor Actor to test.
 * @return Nonzero if it has.
 */
u8 is_out_of_battle(const BattleObjectB84* actor);

/**
 * @brief Return whether an actor is out of action.
 *
 * Members of the party also count while they are petrified. Without an actor or a record the answer is 1.
 *
 * @param self Actor to test, or null.
 * @return 1 if it is, otherwise 0.
 */
u8 battle_actor_is_down(BattleActor* self);

/**
 * @brief Wait a few frames for a new actor to be set up, then fade it in.
 * @param self Actor that appears.
 */
void update_actor_appearance(BattleEnemyActor* self);

/**
 * @brief Let an actor leave the battle: turn it around, wait, and fade it out.
 * @param self Actor that leaves.
 * @return Nonzero once it is gone.
 */
u8 update_escape(Battle291410Object2* self);

/**
 * @brief Hit every target inside the active windows of an attack.
 * @param self Attacker.
 * @return True if something was hit.
 */
bool test_attack_hits(Battle2916B0Object4* self);

/**
 * @brief Forget which targets an attack has already hit.
 * @param self Attacker.
 */
void clear_actor_attack_hits(BattleActor* self);

/**
 * @brief Advance the casting of a skill.
 * @param self Actor that casts.
 * @return Nonzero once the cast is over.
 */
s32 update_skill_cast(Battle291A40Object13* self);

/**
 * @brief Fit the speed of the fall motion to the time until the actor lands.
 * @param self Actor that falls.
 */
void set_fall_motion_speed(BattleActor* self);

/**
 * @brief Throw an actor back and start the fitting motion.
 * @param self Actor that was hit.
 * @param velocity Velocity to give.
 * @param kind 1 to launch, 2 to stagger, 3 to push.
 * @param airborne Nonzero to slow the actor down in the air.
 */
void knock_back_actor(Battle2928D0Object2* self, Battle2928D0Object3* velocity, s32 kind, s32 airborne);

#endif
