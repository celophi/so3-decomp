#ifndef SO3_OVERLAYS_3253_00_EFFECTS_GUTS_GUARD_EFFECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_GUTS_GUARD_EFFECT_H

#include "types.h"

struct Battle3A7540Object3;
struct Battle3A7E70Object6;
struct Battle3A8370Object6;
struct Battle3A8370Object7;
struct Battle3A8370Object8;
struct Battle3A8610Object8;
struct Battle3A89C0Object;
struct Battle3A8F80Object10;
class Battle3A9850Object;
class BattleCounterAuraMaker;

void* func_003A1830(Battle3A7540Object3* self);

/**
 * @brief Spread the glow over the guard sphere. Every few frames the cells at the edge light their neighbors, and in the later steps some are left out at random.
 * @param self Glow to spread.
 * @return One when the glow has ended.
 */
s32 spread_guard_glow(Battle3A7E70Object6* self);

/**
 * @brief Answer a guarded attack with a short breath.
 * @param self Guard effect that keeps the request.
 * @param position Where the breath starts.
 * @param direction Direction of the breath.
 */
void shoot_counter_breath(Battle3A8370Object6* self, Battle3A8370Object7* position, Battle3A8370Object8* direction);

/**
 * @brief Answer a guarded attack with an aura around the owner and a breath that rises from it.
 * @param self Guard effect that keeps the request.
 */
void start_counter_aura_around(Battle3A8610Object8* self);

/**
 * @brief Start the counter aura that the owner has set. The kind decides how many shots fly, whom they aim at and how they look.
 * @param self Guard effect that keeps the request.
 */
void start_counter_aura(Battle3A89C0Object* self);

/**
 * @brief Light the guard sphere where a guarded hit landed. A guts guard also asks for a counter aura against the attacker, at most once in 90 ticks per attacker.
 * @param self Guard effect of the actor.
 * @param hit_point Where the hit landed.
 * @param attacker Actor that attacked.
 * @param guard_kind 1 for a guts guard, 2 for a broken guard.
 * @param hp_damage HP damage that the counter aura deals.
 * @param mp_damage MP damage that the counter aura deals.
 */
void show_guts_guard(Battle3A8F80Object10* self, void* hit_point, void* attacker, u8 guard_kind, s32 hp_damage, s32 mp_damage);

s32 func_003A4470(Battle3A9850Object* self, void* owner);

/**
 * @brief Start the next wave of a guard mark.
 * @param self Guard mark that sends the wave.
 */
void add_guard_mark_wave(BattleCounterAuraMaker* self);

#endif
