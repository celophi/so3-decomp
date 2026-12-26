#ifndef SO3_OVERLAYS_3253_00_ENEMIES_KILLER_WASP_H
#define SO3_OVERLAYS_3253_00_ENEMIES_KILLER_WASP_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

/** Battle object with vtable D_161780 in main data. */
class BattleKillerWaspActor : public BattleEnemyActor
{
public:
    BattleKillerWaspActor();

    virtual ~BattleKillerWaspActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    s32 variant;
    BattleActor* grabbed_actor;
    s32 grab_step;
    u8 unk2f9c[0x4];
};

#endif
