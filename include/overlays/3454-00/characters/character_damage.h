#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_CHARACTER_DAMAGE_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_CHARACTER_DAMAGE_H

#include "types.h"

class BattleActor;
struct Battle29D5B0Object6;
struct Battle29D5B0Object7;
class BattleActor;
class FieldVec4A;
class BattleActor;
class FieldVec4A;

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
 * @brief Take MP from an actor, or give MP back for a negative amount.
 * @param self Actor to change.
 * @param amount MP to take.
 * @param shows_number Nonzero to show the number.
 * @param skips_record Nonzero to leave out the battle records.
 * @param is_indirect Nonzero if no hit caused it.
 */
void lose_mp(BattleActor* self, s32 amount, s32 shows_number, s32 skips_record, s32 is_indirect);

/**
 * @brief Take HP from an actor, or give HP back for a negative amount.
 * @param self Actor to change.
 * @param amount HP to take.
 * @param shows_number Nonzero to show the number.
 * @param skips_record Nonzero to leave out the battle records.
 * @param is_indirect Nonzero if no hit caused it.
 */
void lose_hp(BattleActor* self, s32 amount, s32 shows_number, s32 skips_record, s32 is_indirect);

#endif
