#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_DAMAGE_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_DAMAGE_H

#include "types.h"

struct Battle294F80Object3;
class Battle294F80Object4;
class Battle295C00Object2;
struct Battle29D5B0Object6;
struct Battle29D5B0Object7;
class Battle29DC00Object6;
struct Battle29DC00Object7;
struct Battle29E210Object2;
class BattleActor;
class FieldVec4A;

/**
 * @brief Try to defeat an actor at once with the dark circle spell.
 *
 * The chance depends on the mastery of the spell, on the levels and on the intelligence of both actors.
 *
 * @param target Actor to defeat.
 * @param attacker Actor that cast the spell.
 * @return 1 if the target was defeated, otherwise 0.
 */
u8 try_dark_circle_defeat(Battle294F80Object3* target, Battle294F80Object4* attacker);

/**
 * @brief Apply fixed damage of an effect to an actor.
 * @param self Actor that owns the effect.
 * @param target Actor that is hit.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param origin Place to push away from, or null.
 * @param hit Place of the hit.
 * @param element Element of the hit.
 * @param index Attack index.
 */
void apply_effect_hit(BattleActor* self, BattleActor* target, s32 hp_damage, s32 mp_damage, FieldVec4A* origin, void* hit, s32 element, s32 index);

/**
 * @brief Apply the effect of a thrown item to an actor.
 * @param self Actor that used the item.
 * @param target Actor that is hit.
 * @param kind Kind of the item.
 * @param damage HP damage.
 * @param mp_damage MP damage.
 * @param origin Place to push away from, or null.
 * @param center Center of the effect.
 */
void apply_item_hit(Battle295C00Object2* self, BattleActor* target, s32 kind, s32 damage, s32 mp_damage, FieldVec4A* origin, const FieldVec4A* center);

/**
 * @brief Calculate the HP and MP damage of a hit.
 *
 * Attack minus defense is scaled by the factors. A random part is added, and luck can raise it for the party.
 *
 * @param self Attacker.
 * @param target Actor that is hit.
 * @param hp_damage Receives the HP damage, or null.
 * @param mp_damage Receives the MP damage, or null.
 * @param hp_factor HP factor in 1/256, or fixed damage.
 * @param mp_factor MP factor in 1/256, or fixed damage.
 * @param uses_stats Nonzero to use attack and defense, zero to take the factors as damage.
 * @param unused Not used.
 */
void calculate_damage(BattleActor* self, BattleActor* target, Battle29D5B0Object6* hp_damage, Battle29D5B0Object7* mp_damage, s32 hp_factor, s32 mp_factor, s32 uses_stats, s32 unused);

/**
 * @brief Let the aura of an actor with full fury answer a hit.
 *
 * A light hit is stopped and the attacker is struck back by the aura. A heavy hit breaks through and costs the actor
 * fury.
 *
 * @param self Actor that was hit.
 * @param hit Place of the hit, or null.
 * @param attacker Actor that hit it.
 * @param damage HP damage of the hit.
 * @param mp_damage MP damage of the hit.
 * @param heavy True if the hit breaks the aura.
 * @return 1 if the aura stopped the hit, otherwise 0.
 */
s32 answer_hit_with_aura(Battle29DC00Object6* self, Battle29DC00Object7* hit, BattleActor* attacker, s32 damage, s32 mp_damage, bool heavy);

/**
 * @brief Take HP and MP from an actor and make it react.
 * @param self Actor that was hit.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param flags 1 for HP damage, 2 for MP damage.
 * @param velocity Knockback velocity, or null.
 * @param reaction Kind of the reaction, 0 for none.
 * @param hit Place of the hit, or null.
 * @param shows_effect Nonzero to show the hit effect.
 * @param shows_number Nonzero to apply the amounts and show them.
 */
void apply_damage(BattleActor* self, s32 hp_damage, s32 mp_damage, s32 flags, FieldVec4A* velocity, s32 reaction, Battle29E210Object2* hit, s32 shows_effect, u8 shows_number);

/**
 * @brief Take MP from an actor, or give MP back for a negative amount.
 * @param self Actor to change.
 * @param amount MP to take.
 * @param shows_number Nonzero to show the number.
 */
void lose_mp(BattleActor* self, s32 amount, s32 shows_number);

/**
 * @brief Take HP from an actor, or give HP back for a negative amount.
 * @param self Actor to change.
 * @param amount HP to take.
 * @param shows_number Nonzero to show the number.
 */
void lose_hp(BattleActor* self, s32 amount, s32 shows_number);

/**
 * @brief Take MP from an actor, or give MP back for a negative amount.
 * @param self Actor to change.
 * @param amount MP to take.
 * @param shows_number Nonzero to show the number.
 */
void lose_mp(BattleActor* self, s32 amount, s32 shows_number);

/**
 * @brief Take HP from an actor, or give HP back for a negative amount.
 * @param self Actor to change.
 * @param amount HP to take.
 * @param shows_number Nonzero to show the number.
 */
void lose_hp(BattleActor* self, s32 amount, s32 shows_number);

/**
 * @brief Take MP from an actor, or give MP back for a negative amount.
 * @param self Actor to change.
 * @param amount MP to take.
 * @param shows_number Nonzero to show the number.
 */
void lose_mp(BattleActor* self, s32 amount, s32 shows_number);

/**
 * @brief Take HP from an actor, or give HP back for a negative amount.
 * @param self Actor to change.
 * @param amount HP to take.
 * @param shows_number Nonzero to show the number.
 */
void lose_hp(BattleActor* self, s32 amount, s32 shows_number);

#endif
