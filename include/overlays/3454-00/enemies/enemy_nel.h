#ifndef SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_NEL_H
#define SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_NEL_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class Battle300D80Object6;
class Battle301A20Object5;
class Battle3024F0Object8;
class BattleActor;
class BattleEffect;
class BattleEnemyNelActor;
class BattleGeneralAttack;
class BattleRaikouhaEffect;
struct Battle2FF370Object;
struct Battle300AE0Object3;
struct Battle300D80Object2;
struct Battle302AE0Object3;

/** Battle object with vtable D_1627C0 in main data. */
class BattleEnemyNelActor : public BattleEnemyActor
{
public:
    BattleEnemyNelActor();

    virtual ~BattleEnemyNelActor();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    BattleEffectHandle<BattleGeneralAttack> skill_effect;
    BattleEffectHandle<BattleActor> struck_actor;
    BattleEffectHandle<BattleEffect> unk2fa8;
    BattleEffectHandle<BattleEffect> unk2fb4;
    Battle300D80Object2* dash_effect;
    s16 dash_effect_slot;
    s16 dash_effect_pool;
    s32 dash_effect_serial;
    Battle302AE0Object3* dive_effect;
    s16 dive_effect_slot;
    s16 dive_effect_pool;
    s32 dive_effect_serial;
    BattleRaikouhaEffect* lightning_flight;
    s16 lightning_flight_slot;
    s16 lightning_flight_pool;
    s32 lightning_flight_serial;
    Battle2FF370Object* guillotine_flight;
    s16 guillotine_flight_slot;
    s16 guillotine_flight_pool;
    s32 guillotine_flight_serial;
    FieldVec4A last_rush_position;
    u8 unk3000[0x10];
    float unk3010;
    float unk3014;
    float unk3018;
    u8 unk301c[0x4];
    u8 has_hit_target;
    u8 has_hit;
    u8 is_chained_dive;
    u8 unk3023[0xD];
};

/**
 * @brief Stop a skill: release the sequence and let the flying blades and the lightning fade.
 * @param self Enemy that acts.
 */
void stop_enemy_nel_skill(BattleEnemyNelActor* self);

/**
 * @brief Stop Divine Wrath: release the sequence and let the effect fade.
 * @param self Enemy that acts.
 */
void stop_enemy_nel_divine_wrath(BattleEnemyNelActor* self);

void create_enemy_nel_dash_glow(Battle300AE0Object3* self);

/**
 * @brief Run a heavy attack: vanish, dash past the target as a glow and appear again. After a hit she may dive at
 *        another opponent within 600.
 * @param self Enemy that acts.
 */
void update_enemy_nel_dash_attack(Battle300D80Object6* self);

/**
 * @brief Decide whether to use the attack against a group. It takes two opponents within 350 and then an even chance.
 * @param self Enemy that acts.
 * @return Nonzero to use the group attack.
 */
s32 should_enemy_nel_attack_group(BattleEnemyNelActor* self);

/**
 * @brief Run the dive attack: jump up and come down on the target. When it does not follow another attack she walks up
 *        first.
 * @param self Enemy that acts.
 */
void update_enemy_nel_dive_attack(Battle301A20Object5* self);

/**
 * @brief Run the attack against a group: create a hit area on the ground below her hand. When there is no group she
 *        walks up for another attack instead.
 * @param self Enemy that acts.
 */
void update_enemy_nel_group_attack(BattleEnemyNelActor* self);

/**
 * @brief Run the light attack for the far distance: slide forward and raise dust.
 * @param self Enemy that acts.
 */
void update_enemy_nel_slide_attack(BattleEnemyNelActor* self);

/**
 * @brief Run the light attack for the close distance. She switches to the group attack when it pays, and after a hit
 *        she may dash at the next opponent.
 * @param self Enemy that acts.
 */
void update_enemy_nel_close_light_attack(Battle3024F0Object8* self);

#endif
