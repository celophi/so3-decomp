#ifndef SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_ROGER_H
#define SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_ROGER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleEffect;
class BattleEnemyRogerActor;

/** Battle object with vtable D_162670 in main data. */
class BattleEnemyRogerActor : public BattleEnemyActor
{
public:
    BattleEnemyRogerActor();

    virtual ~BattleEnemyRogerActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    BattleEffectHandle<BattleEffect> skill_effect;
    BattleEffectHandle<BattleEffect> unk2f9c;
    BattleEffectHandle<BattleEffect> unk2fa8;
    BattleEffectHandle<BattleEffect> unk2fb4;
    BattleEffectHandle<BattleEffect> attack_effect;
    BattleEffectHandle<BattleEffect> star_fall_attack;
    void* axe_nodes[2];
    s32 moai_sequencer;
    s32 ufo_sequencer;
    u8 unk2fe8[0x8];
    FieldVec4A last_rush_position;
    float rush_speed;
    float turn_limit;
    float axe_fade_time;
    float rush_time;
    u8 has_hit_target;
    u8 has_hit;
    u8 unk3012;
    u8 unk3013[0xD];
};

/**
 * @brief Stop Star Fall: release the sequences of the falling things and let the attack fade.
 * @param self Enemy that acts.
 */
void stop_enemy_roger_star_fall(BattleEnemyRogerActor* self);

/**
 * @brief Stop Shield Cannon: release the sequence and end the cannon effect.
 * @param self Enemy that acts.
 */
void stop_enemy_roger_shield_cannon(BattleEnemyRogerActor* self);

/**
 * @brief Stop Raging Helmet: release the sequence and let the effect fade.
 * @param self Enemy that acts.
 */
void stop_enemy_roger_raging_helmet(BattleEnemyRogerActor* self);

/**
 * @brief Stop Fiery Fury: show the axes again, release the sequence and let the effect fade.
 * @param self Enemy that acts.
 */
void stop_enemy_roger_fiery_fury(BattleEnemyRogerActor* self);

/**
 * @brief Run the heavy attack for the far distance: turn to the target and leap at it.
 * @param receiver Enemy that acts.
 */
void update_enemy_roger_far_heavy_attack(void* receiver);

/**
 * @brief Run the light attack for the close distance. After a hit he starts over in 40 percent of the cases.
 * @param self Enemy that acts.
 * @return 1 when the attack was started again, 0 otherwise.
 */
s32 update_enemy_roger_close_light_attack(BattleEnemyRogerActor* self);

#endif
