#ifndef SO3_OVERLAYS_3253_00_ENEMIES_GHOSTLY_HAG_H
#define SO3_OVERLAYS_3253_00_ENEMIES_GHOSTLY_HAG_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_160CF0 in main data. */
class BattleGhostlyHagActor : public BattleEnemyActor
{
public:
    BattleGhostlyHagActor();

    virtual ~BattleGhostlyHagActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    s32 variant;
    BattleObjectRef<BattleGeneralAttack> attack;
    BattleObjectRef<BattleEffect> flights[4];
    s32 unk2fe4[4];
    u8 unk2ff4[0xC];
};

#endif
