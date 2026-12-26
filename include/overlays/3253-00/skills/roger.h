#ifndef SO3_OVERLAYS_3253_00_SKILLS_ROGER_H
#define SO3_OVERLAYS_3253_00_SKILLS_ROGER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleTriFunnelBall;
class BattleTriFunnelBee;
class BattleTriFunnelFish;
struct Battle2C5B80Object;
class BattleGeneralAttack;

/** Battle object with vtable D_15B980 in main data. */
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
    BattleEffectHandle<BattleEffect> mines[10];
    BattleEffectHandle<BattleTriFunnelFish> tri_funnel_fish;
    BattleEffectHandle<BattleTriFunnelBall> tri_funnel_ball;
    BattleEffectHandle<BattleTriFunnelBee> tri_funnel_bee;
    BattleEffectHandle<BattleEffect> star_fall_effect;
    BattleEffectHandle<BattleEffect> attack_effect;
    u8 unk2fac[0x4];
    FieldVec4A unk2fb0;
    float rush_timer;
    float unk2fc4;
    float unk2fc8;
    float unk2fcc;
    BattleActor* mine_target;
    float mine_timer;
    float mine_interval;
    u8 mine_step;
    u8 dropped_mine_count;
    u8 mine_count;
    u8 has_shell_hit;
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
s32 update_roger_light_chain(BattleRogerActor* self);

/**
 * @brief Create Roger with no running effects.
 * @param self Actor to set up.
 * @return The actor.
 */
void* func_002CEB40(Battle2C5B80Object* self);

#endif
