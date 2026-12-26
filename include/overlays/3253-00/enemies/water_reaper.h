#ifndef SO3_OVERLAYS_3253_00_ENEMIES_WATER_REAPER_H
#define SO3_OVERLAYS_3253_00_ENEMIES_WATER_REAPER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_160570 in main data. */
class BattleWaterReaperActor : public BattleEnemyActor
{
public:
    BattleWaterReaperActor();

    virtual ~BattleWaterReaperActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_special_attack_1();

    s32 variant;
    BattleObjectRef<BattleEffect> mouth_effect;
    BattleObjectRef<BattleGeneralAttack> attack;
    u8 unk2fb4[0xC];
};

#endif
