#ifndef SO3_OVERLAYS_3454_00_SKILLS_ROGER_H
#define SO3_OVERLAYS_3454_00_SKILLS_ROGER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

struct Battle2BF720Object2;
struct Battle2C03B0Object;
struct Battle2C03B0Object2;
struct Battle2C03B0Object3;
struct Battle2C5350Object2;
struct Battle2C5B80Object;
class BattleGeneralAttack;

/** Battle object with vtable D_160350 in main data. */
class BattleRogerActor : public BattlePlayerActor
{
public:
    virtual ~BattleRogerActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void update_attack();

    virtual void update_ability();

    BattleEffectHandle<BattleGeneralAttack> ability_effect;
    u8 unk2ecc[0x24];
    s32 first_sound_sequencer;
    s32 second_sound_sequencer;
    void* mines;
    s16 mine_slot;
    s16 mine_pool;
    s32 mine_serial;
    u8 unk2f04[0x6C];
    Battle2C03B0Object* tri_funnel_fish;
    s16 tri_funnel_fish_slot;
    s16 tri_funnel_fish_pool;
    s32 tri_funnel_fish_serial;
    Battle2C03B0Object2* tri_funnel_ball;
    s16 tri_funnel_ball_slot;
    s16 tri_funnel_ball_pool;
    s32 tri_funnel_ball_serial;
    Battle2C03B0Object3* tri_funnel_bee;
    s16 tri_funnel_bee_slot;
    s16 tri_funnel_bee_pool;
    s32 tri_funnel_bee_serial;
    Battle2BF720Object2* star_fall_effect;
    s16 star_fall_effect_slot;
    s16 star_fall_effect_pool;
    s32 star_fall_effect_serial;
    Battle2BF720Object2* attack_effect;
    s16 attack_effect_slot;
    s16 attack_effect_pool;
    s32 attack_effect_serial;
    u8 unk2fac[0x4];
    FieldVec4A unk2fb0;
    float rush_timer;
    float unk2fc4;
    float unk2fc8;
    float unk2fcc;
    s32 mine_target;
    float mine_timer;
    float mine_interval;
    u8 mine_step;
    u8 dropped_mine_count;
    u8 mine_chain_bonus;
    u8 unk2fdf[0x1];
    u8 mine_count;
    u8 has_shell_hit;
    u8 unk2fe2[0x2];
    float tri_funnel_duration;
    void* axe_shapes[2];
};

/**
 * @brief Update the heavy attack from a distance: turn to the target and rush at it.
 * @param self Roger.
 */
void update_roger_long_heavy_attack(BattleRogerActor* self);

/**
 * @brief Update the close light attack and its heavy variant, which can follow each other as long as the buttons are pressed.
 * @param self Roger.
 * @return Nonzero if another action was started.
 */
s32 update_roger_light_chain(Battle2C5350Object2* self);

void* func_002C5B80(Battle2C5B80Object* self);

#endif
