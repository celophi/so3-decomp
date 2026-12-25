#ifndef SO3_OVERLAYS_3454_00_SKILLS_NEL_H
#define SO3_OVERLAYS_3454_00_SKILLS_NEL_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

struct Battle2CBCA0Object;
struct Battle2CD5C0Object;
struct Battle2CD5C0Object2;
struct Battle2CD730Object8;
class Battle2CDCA0Object6;
struct Battle2CE840Object5;
struct Battle2CF9D0Object;
class BattleEffect;

/** Battle object with vtable D_1607B0 in main data. */
class BattleNelActor : public BattlePlayerActor
{
public:
    virtual ~BattleNelActor();

    virtual void update();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void update_attack();

    virtual void update_ability();

    BattleEffectHandle<BattleEffect> ability_effect;
    s32 strike_target;
    u8 unk2ed0[0x20];
    Battle2CD5C0Object* raikouha_effect;
    s16 raikouha_effect_slot;
    s16 raikouha_effect_pool;
    s32 raikouha_effect_serial;
    Battle2CD5C0Object2* fujin_effect;
    s16 fujin_effect_slot;
    s16 fujin_effect_pool;
    s32 fujin_effect_serial;
    void* kokuyousen_effect;
    s16 kokuyousen_effect_slot;
    s16 kokuyousen_effect_pool;
    s32 kokuyousen_effect_serial;
    Battle2CBCA0Object* attack_effect;
    s16 attack_effect_slot;
    s16 attack_effect_pool;
    s32 attack_effect_serial;
    u8 unk2f20[0x10];
    FieldVec4A previous_run_position;
    float unk2f40;
    float unk2f44;
    float unk2f48;
    u8 unk2f4c[0x4];
    float raikouha_duration;
    u8 has_hit_target;
    u8 has_hit;
    u8 unk2f56[0xA];
};

void* func_002CF9D0(Battle2CF9D0Object* self);

/**
 * @brief Stop what is left of Nel's earlier skills: the sounds, the lightning, the whirlwind and the flying blade.
 * @param self Nel.
 */
void stop_nel_skill_effects(BattleNelActor* self);

/**
 * @brief Update the attack in which Nel hits the ground around her and throws three objects in a fan.
 * @param self Nel.
 */
void update_nel_dagger_throw(Battle2CD730Object8* self);

/**
 * @brief Update the heavy attack: rush at the target in a straight line and jump back from the hit.
 *
 * If the button was pressed and the target was hit, Nel goes on with the nearest other opponent within 600 units.
 *
 * @param self Nel.
 */
void update_nel_rush_attack(Battle2CDCA0Object6* self);

/**
 * @brief Update the attack against a crowd: at frame 36 create an attack on the ground below Nel's hand.
 * @param self Nel.
 */
void update_nel_crowd_attack(BattleNelActor* self);

/**
 * @brief Update the attack in which Nel rises into the air and dives at the target. The dive ends with a hit, an obstacle or its time.
 * @param self Nel.
 */
void update_nel_dive_attack(Battle2CE840Object5* self);

/**
 * @brief Update the light attack from a distance: slide forward in a cloud of dust.
 * @param self Nel.
 */
void update_nel_long_light_attack(BattleNelActor* self);

/**
 * @brief Change to the attack against a crowd when three or more opponents are within 350 units.
 * @param self Nel.
 * @return 1 if the attack was started.
 */
s32 start_nel_crowd_attack(BattleNelActor* self);

/**
 * @brief Update the light attack at close range. The second blow pushes more, and after a hit the button starts a rush at the nearest other opponent.
 * @param self Nel.
 *
 * TODO: My guess is that the byte set before the second blow is the chance to knock the target down.
 */
void update_nel_short_light_attack(BattleNelActor* self);

#endif
