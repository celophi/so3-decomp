#ifndef SO3_OVERLAYS_3253_00_ENEMIES_NOBLEMAN_H
#define SO3_OVERLAYS_3253_00_ENEMIES_NOBLEMAN_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleEffect;
class BattleModelEffect;

/** Battle object with vtable D_15E2C0 in main data. */
class BattleNoblemanActor : public BattleEnemyActor
{
public:
    BattleNoblemanActor();

    virtual ~BattleNoblemanActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    s32 variant;
    BattleObjectRef<BattleModelEffect> money_effect;
    BattleObjectRef<BattleEffect> skill_effect;
    s32 money_raise_count;
    float money_effect_time;
    float last_frame;
};

#endif
