#ifndef SO3_OVERLAYS_3454_00_ENEMIES_SOLDIER04_H
#define SO3_OVERLAYS_3454_00_ENEMIES_SOLDIER04_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleGeneralAttack;

/** Battle object with vtable D_165100 in main data. */
class BattleSoldier04Effect : public BattleEffect
{
public:
    BattleSoldier04Effect()
    {
        state = 0;
    }

    virtual ~BattleSoldier04Effect();

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    u8 unk460[0x10];
};

/** Battle object with vtable D_165160 in main data. */
class BattleSoldier04Actor : public BattleEnemyActor
{
public:
    BattleSoldier04Actor();

    virtual ~BattleSoldier04Actor();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    BattleObjectRef<BattleGeneralAttack> attack;
};

#endif
