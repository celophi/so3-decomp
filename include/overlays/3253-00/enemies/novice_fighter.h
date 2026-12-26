#ifndef SO3_OVERLAYS_3253_00_ENEMIES_NOVICE_FIGHTER_H
#define SO3_OVERLAYS_3253_00_ENEMIES_NOVICE_FIGHTER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleGeneralAttack;

/** Battle object with vtable D_15FFE0 in main data. */
class BattleNoviceFighterActor : public BattleEnemyActor
{
public:
    BattleNoviceFighterActor();

    virtual ~BattleNoviceFighterActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_skill_1();

    virtual void update_special_attack_1();

    s32 variant;
    BattleObjectRef<BattleGeneralAttack> attack;
    u8 unk2fa4[0xC];
};

#endif
