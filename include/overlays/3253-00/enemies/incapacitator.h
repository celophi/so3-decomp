#ifndef SO3_OVERLAYS_3253_00_ENEMIES_INCAPACITATOR_H
#define SO3_OVERLAYS_3253_00_ENEMIES_INCAPACITATOR_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleGeneralAttack;

/** Battle object with vtable D_160BB0 in main data. */
class BattleIncapacitatorActor : public BattleEnemyActor
{
public:
    BattleIncapacitatorActor();

    virtual ~BattleIncapacitatorActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    s32 variant;
    BattleObjectRef<BattleGeneralAttack> attack;
    u8 unk2fa4[0xC];
};

#endif
