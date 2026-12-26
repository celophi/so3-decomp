#ifndef SO3_OVERLAYS_3253_00_ENEMIES_COMMON_SOLDIER_H
#define SO3_OVERLAYS_3253_00_ENEMIES_COMMON_SOLDIER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

/** Battle object with vtable D_162C60 in main data. */
class BattleCommonSoldierActor : public BattleEnemyActor
{
public:
    BattleCommonSoldierActor();

    virtual ~BattleCommonSoldierActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 new_state, u8 previous_state);

    virtual void update_attack();

    virtual void update_special_attack_1();

    s32 variant;
    u8 unk2f94[0xC];
};

#endif
