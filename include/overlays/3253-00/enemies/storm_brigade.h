#ifndef SO3_OVERLAYS_3253_00_ENEMIES_STORM_BRIGADE_H
#define SO3_OVERLAYS_3253_00_ENEMIES_STORM_BRIGADE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

class BattleGeneralAttack;

/** Battle object with vtable D_15D4F0 in main data. */
class BattleStormBrigadeActor : public BattleEnemyActor
{
public:
    BattleStormBrigadeActor();

    virtual ~BattleStormBrigadeActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_special_attack_1();

    /**
     * @brief Run the current attack: create it with the files of the light or the heavy attack and play its sound at the
     *        start of the hit window.
     * @param unused Not used.
     */
    void update_storm_brigade_attack(s32 unused);

    s32 variant;
    BattleObjectRef<BattleGeneralAttack> attack;
    u8 unk2fa4[0xC];
};

#endif
