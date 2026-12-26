#ifndef SO3_OVERLAYS_3253_00_ENEMIES_LENNETH_H
#define SO3_OVERLAYS_3253_00_ENEMIES_LENNETH_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

class BattleGeneralAttack;

/** Battle object with vtable D_15D3A0 in main data. */
class BattleLennethActor : public BattleEnemyActor
{
public:
    BattleLennethActor();

    virtual ~BattleLennethActor();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_special_attack_1();

    /**
     * @brief Run the current attack: create it with the files of the light or the heavy attack.
     * @param unused Not used.
     */
    void update_lenneth_attack(s32 unused);

    BattleObjectRef<BattleGeneralAttack> attack;
};

#endif
