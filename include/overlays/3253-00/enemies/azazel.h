#ifndef SO3_OVERLAYS_3253_00_ENEMIES_AZAZEL_H
#define SO3_OVERLAYS_3253_00_ENEMIES_AZAZEL_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_160930 in main data. */
class BattleAzazelActor : public BattleEnemyActor
{
public:
    BattleAzazelActor();

    virtual ~BattleAzazelActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    virtual void start_skill(s32 value0, s32 value1);

    s32 variant;
    BattleObjectRef<BattleGeneralAttack> attack;
    BattleObjectRef<BattleEffect> bind_effect;
    s32 bound_actor;
    u8 unk2fb8[0x8];
    FieldVec4A thrust_offset;
};

#endif
