#ifndef SO3_OVERLAYS_3253_00_ENEMIES_YUANTI_H
#define SO3_OVERLAYS_3253_00_ENEMIES_YUANTI_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleBreathObject;
class BattleEffect;

/** Battle object with vtable D_163160 in main data. */
class BattleYuantiActor : public BattleEnemyActor
{
public:
    BattleYuantiActor();

    virtual ~BattleYuantiActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_skill_1();

    s32 variant;
    BattleBreathObject* breath;
    BattleObjectRef<BattleEffect> effect;
    u8 unk2fa8[0x8];
};

#endif
