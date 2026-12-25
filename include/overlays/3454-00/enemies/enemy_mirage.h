#ifndef SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_MIRAGE_H
#define SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_MIRAGE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class Battle2F8B70Object;
class BattleActor;
class BattleEffect;
class BattleEnemyMirageActor;

/** Battle object with vtable D_162280 in main data. */
class BattleEnemyMirageActor : public BattleEnemyActor
{
public:
    BattleEnemyMirageActor();

    virtual ~BattleEnemyMirageActor();

    virtual void func_slot30(void* value0);

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    BattleEffectHandle<BattleEffect> skill_effect;
    BattleEffectHandle<BattleActor> struck_actor;
    BattleEffectHandle<BattleEffect> cannon_attack;
    BattleEffectHandle<BattleEffect> unk2fb4;
    FieldVec4A last_rush_position;
    float rush_speed;
    float turn_limit;
    float rush_time;
    float shot_delay;
    u8 has_hit_target;
    u8 has_hit;
    u8 unk2fe2[0xE];
};

/**
 * @brief Go on with a follow-up attack when the target is at least 150 above the ground she stands on.
 * @param self Enemy that acts.
 * @return Whether a follow-up attack was started.
 */
u8 try_enemy_mirage_follow_up_attack(Battle2F8B70Object* self);

/**
 * @brief Run the light follow-up attack. When the target is low she mostly falls back to the attack for the middle
 *        distance.
 * @param self Enemy that acts.
 */
void update_enemy_mirage_light_follow_up(BattleEnemyMirageActor* self);

/**
 * @brief Run a light attack. When the target is high above her she switches to the follow-up attack.
 * @param self Enemy that acts.
 */
void update_enemy_mirage_light_attack(BattleEnemyMirageActor* self);

/**
 * @brief Stop Blazing Cannon: release the sequence and let its effect and attack fade.
 * @param self Enemy that acts.
 */
void stop_enemy_mirage_blazing_cannon(BattleEnemyMirageActor* self);

/**
 * @brief Stop a skill: release the sequence and let the effect fade.
 * @param self Enemy that acts.
 */
void stop_enemy_mirage_skill(BattleEnemyMirageActor* self);

#endif
