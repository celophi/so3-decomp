#ifndef SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_CLIFF_H
#define SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_CLIFF_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class Battle304EF0Object;
class BattleEffect;
class BattleEnemyCliffActor;
class FieldVec4A;
struct Battle302DA0Object4;
struct Battle3037D0Object5;

/** Battle object with vtable D_162910 in main data. */
class BattleEnemyCliffActor : public BattleEnemyActor
{
public:
    BattleEnemyCliffActor();

    virtual ~BattleEnemyCliffActor();

    virtual void func_slot30(void* value0);

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    virtual void update_skill_5();

    BattleEffectHandle<BattleEffect> skill_effect;
    BattleEffectHandle<BattleEffect> unk2f9c;
    BattleEffectHandle<BattleEffect> unk2fa8;
    BattleEffectHandle<BattleEffect> unk2fb4;
    FieldVec4A tackle_position;
    float turn_limit;
    float tackle_time;
    u8 unk2fd8[0x8];
    u8 has_hit_target;
    u8 has_hit;
    u8 unk2fe2[0xE];
};

/**
 * @brief Throw a burst of particles at a place.
 * @param self Enemy that acts.
 * @param place Position of the burst.
 */
void create_enemy_cliff_spark_burst(void* self, Battle302DA0Object4* place);

/**
 * @brief End Fiery Tackle: go on to the last part of the motion and show a ring wave at the place of the impact.
 * @param self Enemy that acts.
 */
void end_enemy_cliff_tackle(Battle3037D0Object5* self);

/**
 * @brief Hit every opponent within 120 of a point.
 * @param self Enemy that acts.
 * @param point Center of the area.
 * @return Whether anybody was hit. It is also set once the battle is over.
 */
u8 hit_enemies_near_enemy_cliff(BattleEnemyCliffActor* self, FieldVec4A* point);

/**
 * @brief Run the light follow-up attack. When the target is low he mostly falls back to the attack for the middle
 *        distance.
 * @param self Enemy that acts.
 */
void update_enemy_cliff_light_follow_up(BattleEnemyCliffActor* self);

/**
 * @brief Go on with another attack. After the close light attack that is one of the next two light attacks, after a
 *        heavy attack it takes a target high above him.
 * @param self Enemy that acts.
 * @return Whether another attack was started.
 */
u8 try_enemy_cliff_follow_up_attack(Battle304EF0Object* self);

/**
 * @brief Run a light attack. When the target is high above him he switches to the follow-up attack.
 * @param self Enemy that acts.
 */
void update_enemy_cliff_light_attack(BattleEnemyCliffActor* self);

/**
 * @brief Stop a skill: release the sequence and let the effect fade.
 * @param self Enemy that acts.
 */
void stop_enemy_cliff_skill(BattleEnemyCliffActor* self);

/**
 * @brief Stop Fists of Fury: release the sequence and let the effect fade.
 * @param self Enemy that acts.
 */
void stop_enemy_cliff_fists_of_fury(BattleEnemyCliffActor* self);

/**
 * @brief Stop Electric Fists: release the sequence. The effect only fades when it has not reached frame 77.
 * @param self Enemy that acts.
 */
void stop_enemy_cliff_electric_fists(BattleEnemyCliffActor* self);

/**
 * @brief Stop Infinity Kick: release the sequence and let the effect fade.
 * @param self Enemy that acts.
 */
void stop_enemy_cliff_infinity_kick(BattleEnemyCliffActor* self);

#endif
