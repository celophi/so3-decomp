#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_CHARACTER_ELEMENT_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_CHARACTER_ELEMENT_H

#include "types.h"

struct Battle272360Object3;
struct Battle2901D0Object2;
struct Battle2901D0Object3;
struct Battle290590Object3;
struct Battle290620Object2;
class BattleActor;
class BattleActor;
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
 * @brief Hit every target inside the active windows of an attack.
 * @param self Attacker.
 * @return True if something was hit.
 */
bool test_attack_hits(Battle2916B0Object4* self);

/**
 * @brief Advance the casting of a skill.
 * @param self Actor that casts.
 * @return Nonzero once the cast is over.
 */
s32 update_skill_cast(Battle291A40Object13* self);

/**
 * @brief Throw an actor back and start the fitting motion.
 * @param self Actor that was hit.
 * @param velocity Velocity to give.
 * @param kind 1 to launch, 2 to stagger, 3 to push.
 * @param airborne Nonzero to slow the actor down in the air.
 */
void knock_back_actor(Battle2928D0Object2* self, Battle2928D0Object3* velocity, s32 kind, s32 airborne);

#endif
