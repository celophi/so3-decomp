#ifndef SO3_OVERLAYS_3454_00_ENEMIES_STORM_BRIGADE_H
#define SO3_OVERLAYS_3454_00_ENEMIES_STORM_BRIGADE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

class BattleGeneralAttack;

/** Battle object with vtable D_1630F0 in main data. */
class BattleStormBrigadeActor : public BattleEnemyActor
{
public:
    BattleStormBrigadeActor();

    virtual ~BattleStormBrigadeActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_special_attack_1();

    s32 variant;
    BattleObjectRef<BattleGeneralAttack> attack;
    u8 unk2fa4[0xC];
};

#endif
