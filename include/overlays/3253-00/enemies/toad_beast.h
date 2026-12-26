#ifndef SO3_OVERLAYS_3253_00_ENEMIES_TOAD_BEAST_H
#define SO3_OVERLAYS_3253_00_ENEMIES_TOAD_BEAST_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleBreathObject;

/** Battle object with vtable D_161500 in main data. */
class BattleToadBeastActor : public BattleEnemyActor
{
public:
    BattleToadBeastActor();

    virtual ~BattleToadBeastActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_skill_1();

    virtual void update_skill_2();

    BattleBreathObject* breath;
    s32 variant;
    u8 unk2f98[0x8];
};

#endif
