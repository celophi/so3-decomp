#ifndef SO3_OVERLAYS_3454_00_ENEMIES_TRAP_PLANT_H
#define SO3_OVERLAYS_3454_00_ENEMIES_TRAP_PLANT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleBreathObject;

/** Battle object with vtable D_1685C0 in main data. */
class BattleTrapPlantActor : public BattleEnemyActor
{
public:
    BattleTrapPlantActor();

    virtual ~BattleTrapPlantActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_skill_1();

    s32 variant;
    BattleBreathObject* breath;
    u8 unk2f98[0x8];
};

#endif
