#ifndef SO3_OVERLAYS_3454_00_SKILLS_ADRAY_H
#define SO3_OVERLAYS_3454_00_SKILLS_ADRAY_H

#include "types.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"

struct Battle2F13A0Object;
struct Battle2F1CE0Object6;
struct Battle2F21C0Object6;
struct Battle2F28D0Object;
struct Battle2F2C80Object;
class FieldVec4A;

/** Battle object with vtable D_161B30 in main data. */
class BattleAdrayActor : public BattlePlayerActor
{
public:
    virtual ~BattleAdrayActor();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_ability();

    BattleGeneralAttack* skill_effect;
    s16 skill_effect_slot;
    s16 skill_effect_pool;
    s32 skill_effect_serial;
    BattleEffectHandle<BattleEffect> chaos_tide_effect;
    s32 unk2ed8;
    u8 unk2edc[0x8];
    s32 unk2ee4;
    u8 unk2ee8[0x8];
    BattleEffectHandle<BattleEffect> charge_effect;
    Battle2F13A0Object* shot;
    s16 shot_slot;
    s16 shot_pool;
    s32 shot_serial;
    BattleEffectHandle<BattleEffect> titan_fist_effect;
    BattleEffectHandle<BattleEffect> sea_gate_effect;
    BattleEffectHandle<BattleEffect> emotion_torrent_effect;
    BattleEffectHandle<BattleEffect> element_effect;
    u8 unk2f38[0x8];
    FieldVec4A unk2f40;
    FieldVec4A rush_direction;
    float rush_time;
    u8 unk2f64[0xC];
};

/**
 * @brief Run Adray's cast of a spell. His motion loops until the spell is finished.
 * @param self Actor to work on.
 */
void update_adray_spell(BattleAdrayActor* self);

/**
 * @brief Run Adray's attack 13, which hits the ground in front of him.
 * @param self Actor to work on.
 */
void update_adray_dash_attack(BattleAdrayActor* self);

/**
 * @brief Run Adray's charged shot: create the charge and the shot that starts from it.
 * @param self Actor to work on.
 */
void update_adray_charged_shot_attack(Battle2F1CE0Object6* self);

/**
 * @brief Run Adray's shot: an effect while he prepares, then a shot that flies straight at the target.
 * @param self Actor to work on.
 */
void update_adray_shot_attack(Battle2F21C0Object6* self);

/**
 * @brief End the sequence and the effects that an earlier battle skill left behind.
 * @param self Actor to work on.
 */
void reset_adray_skill_effects(BattleAdrayActor* self);

/**
 * @brief Stop the battle skill early and fade out its effects.
 * @param self Actor to work on.
 * @param count Number of effects the skill uses.
 */
void stop_adray_skill(Battle2F28D0Object* self, s32 count);

void* construct_adray_actor(Battle2F2C80Object* self);

#endif
