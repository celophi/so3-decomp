#ifndef SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_ADRAY_H
#define SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_ADRAY_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleEffect;
class BattleEnemyAdrayActor;
class BattleGeneralAttack;
class FieldVec4A;
struct Battle2FABD0Object6;
struct Battle2FB0C0Object5;
struct Battle2FB560Object;

/** Battle object with vtable D_1623D0 in main data. */
class BattleEnemyAdrayActor : public BattleEnemyActor
{
public:
    BattleEnemyAdrayActor();

    virtual ~BattleEnemyAdrayActor();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    BattleEffectHandle<BattleGeneralAttack> skill_effect;
    BattleEffectHandle<BattleEffect> charge_effect;
    BattleEffectHandle<BattleEffect> unk2fa8;
    BattleEffectHandle<BattleEffect> unk2fb4;
    BattleEffectHandle<BattleEffect> attack_charge_effect;
    BattleEffectHandle<BattleEffect> attack_flight;
    BattleEffectHandle<BattleEffect> titan_fist_attack;
    BattleEffectHandle<BattleEffect> sea_gate_effect;
    FieldVec4A impact_position;
    FieldVec4A charge_direction;
    float charge_time;
    u8 unk3014[0xC];
};

/**
 * @brief End the charge of Chaos Tide: slide on in the charge direction, let the motion run on and take the charge
 *        effect off his body.
 * @param self Enemy that acts.
 * @param distance Distance he still moves per tick.
 */
void end_enemy_adray_charge(BattleEnemyAdrayActor* self, float distance);

/**
 * @brief Hit every opponent within 120 of a point and remember the place of the impact.
 * @param self Enemy that acts.
 * @param point Center of the area.
 * @return Whether anybody was hit. It is also set once the battle is over.
 */
u8 hit_enemies_near_enemy_adray(BattleEnemyAdrayActor* self, FieldVec4A* point);

/**
 * @brief Stop Titan Fist or Sea Gate: release the sequence and let the attack and the gate fade.
 * @param self Enemy that acts.
 */
void stop_enemy_adray_placed_skill(BattleEnemyAdrayActor* self);

/**
 * @brief Run the heavy attack for the far distance: charge up, hold a homing flight and let it go at frame 77.
 * @param self Enemy that acts.
 */
void update_enemy_adray_far_heavy_attack(Battle2FABD0Object6* self);

/**
 * @brief Run the light attack for the middle distance: turn to the target and shoot a flight from the hand.
 * @param self Enemy that acts.
 */
void update_enemy_adray_middle_light_attack(Battle2FB0C0Object5* self);

/**
 * @brief Stop a skill: release the sequence and let the first effects fade.
 * @param self Enemy that acts.
 * @param count Number of effects to fade.
 */
void stop_enemy_adray_skill(Battle2FB560Object* self, s32 count);

#endif
