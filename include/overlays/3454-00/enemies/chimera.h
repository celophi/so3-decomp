#ifndef SO3_OVERLAYS_3454_00_ENEMIES_CHIMERA_H
#define SO3_OVERLAYS_3454_00_ENEMIES_CHIMERA_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleBreathObject;
class BattleGeneralAttack;

/** Battle object with vtable D_167290 in main data. */
class BattleChimeraActor : public BattleEnemyActor
{
public:
    BattleChimeraActor();

    virtual ~BattleChimeraActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_4();

    virtual void update_skill_5();

    virtual void update_skill_6();

    virtual void update_special_attack_2();

    virtual void begin_attack();

    virtual void begin_skill(s32 value0);

    virtual void begin_special_attack();

    virtual void start_random_attack();

    virtual void start_skill(s32 value0, s32 value1);

    virtual void start_special_in_reach();

    /**
     * @brief Begin a skill if it fits: some need the chimera in the air, others on the ground.
     * @param announces Nonzero to show the name of the skill.
     * @param unused Unused.
     */
    void begin_chimera_skill(s32 announces, s32 unused);

    /**
     * @brief Start the special attack when a character is in reach, but only on the ground.
     * @return Whether it was started.
     */
    s32 start_chimera_special_in_reach();

    s32 variant;
    BattleBreathObject* breath;
    BattleObjectRef<BattleGeneralAttack> attack;
    u8 unk2fa8[0x4];
    float unk2fac;
    u8 unk2fb0[0x28];
    u8 wants_to_switch_flight;
    u8 unk2fd9[0x3];
    float flight_switch_delay;
    float vertical_speed;
    u8 unk2fe4[0xC];
};

/**
 * @brief Shoot a fireball.
 * @param actor Enemy that shoots.
 * @param file_data Record numbers of the model and the shape.
 * @param position_data Start of the fireball.
 * @param rotation_data Rotation.
 * @param duration Life time in ticks.
 */
void shoot_chimera_fireball(void* actor, void* file_data, void* position_data, void* rotation_data, float duration);

#endif
