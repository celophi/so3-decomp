#ifndef SO3_OVERLAYS_3454_00_EFFECTS_GUTS_GUARD_EFFECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_GUTS_GUARD_EFFECT_H

#include "types.h"
#include "overlays/3454-00/battle_emitters.h"

struct Battle3A7540Object3;
struct Battle3A7E70Object6;
struct Battle3A8370Object6;
class FieldVec4A;
struct Battle3A8610Object8;
struct Battle3A89C0Object;
struct Battle3A8F80Object10;
class Battle3A9850Object;
class BattleCounterAuraMaker;

void* func_003A7540(Battle3A7540Object3* self);

class Battle3A94F0Object;
struct Battle3A94F0Object4;
class Battle3A96A0Object;

/** Glow around an actor who survives by guts, with vtable D_16EDC0 in main data. */
class BattleGutsGuard : public BattlePooledEffect
{
public:
    BattleGutsGuard(void* owner);

    virtual ~BattleGutsGuard();

    /** Update the guard effect of an actor: count down the attacker timers, spread the glows and start a waiting counter aura. */
    virtual void update();

    /** Create the guard sphere of the actor. */
    virtual s32 create();

    float unk28[11];
    Battle3A96A0Object* unk54;
    Battle3A94F0Object4* unk58;
    Battle3A94F0Object* unk5c;
    s32 unk60;
    u8 unk64[0x2C];
    float unk90;
    float unk94;
    float unk98;
    s8 unk9c;
    u8 unk9d[0x3];
};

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
void shoot_counter_breath(Battle3A8370Object6* self, FieldVec4A* position, FieldVec4A* direction);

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

/**
 * @brief Start the next wave of a guard mark.
 * @param self Guard mark that sends the wave.
 */
void add_guard_mark_wave(BattleCounterAuraMaker* self);

#endif
