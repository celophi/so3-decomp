#ifndef SO3_OVERLAYS_3253_00_ENEMIES_DIRE_WOLF_H
#define SO3_OVERLAYS_3253_00_ENEMIES_DIRE_WOLF_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleBreathObject;
class BattleEffect;

/** Battle object with vtable D_15EF40 in main data. */
class BattleDireWolfActor : public BattleEnemyActor
{
public:
    BattleDireWolfActor();

    virtual ~BattleDireWolfActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    s32 variant;
    BattleBreathObject* breath;
    BattleObjectRef<BattleEffect> mouth_effect;
    u8 unk2fa8[0x8];
    FieldVec4A attack_position;
};

#endif
