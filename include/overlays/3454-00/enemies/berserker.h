#ifndef SO3_OVERLAYS_3454_00_ENEMIES_BERSERKER_H
#define SO3_OVERLAYS_3454_00_ENEMIES_BERSERKER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleGeneralAttack;

/** Battle object with vtable D_16A770 in main data. */
class BattleBerserkerActor : public BattleEnemyActor
{
public:
    BattleBerserkerActor();

    virtual ~BattleBerserkerActor()
    {
    }

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    BattleObjectRef<BattleGeneralAttack> attack;
};

#endif
