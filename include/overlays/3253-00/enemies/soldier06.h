#ifndef SO3_OVERLAYS_3253_00_ENEMIES_SOLDIER06_H
#define SO3_OVERLAYS_3253_00_ENEMIES_SOLDIER06_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleBreathObject;

/** Battle object with vtable D_15E7C0 in main data. */
class BattleSoldier06Actor : public BattleEnemyActor
{
public:
    BattleSoldier06Actor();

    virtual ~BattleSoldier06Actor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_special_attack_1();

    s32 variant;
    BattleBreathObject* breath;
    u8 unk2f98[0x8];
};

#endif
