#ifndef SO3_OVERLAYS_3253_00_ENEMIES_MACHINE05_H
#define SO3_OVERLAYS_3253_00_ENEMIES_MACHINE05_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleGeneralAttack;

/** Battle object with vtable D_15FAE0 in main data. */
class BattleMachine05Actor : public BattleEnemyActor
{
public:
    BattleMachine05Actor();

    virtual ~BattleMachine05Actor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_special_attack_1();

    s32 variant;
    u8 unk2f94[0xC];
    FieldVec4A move_start;
    FieldVec4A move_end;
    FieldVec4A charge_direction;
    float move_time;
    float charge_time;
    u8 faces_target;
    u8 unk2fd9[0x3];
    BattleObjectRef<BattleGeneralAttack> attack;
    u8 unk2fec[0x4];
    FieldVec4A last_muzzle_rotation;
    FieldVec4A last_muzzle_position;
    float last_shot_frame;
    u8 unk3014[0xC];
};

#endif
