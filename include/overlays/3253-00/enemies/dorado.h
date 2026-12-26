#ifndef SO3_OVERLAYS_3253_00_ENEMIES_DORADO_H
#define SO3_OVERLAYS_3253_00_ENEMIES_DORADO_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

class Battle338840Object4;
class BattleEffect;

/** Battle object with vtable D_1602F0 in main data. */
class BattleDoradoActor : public BattleEnemyActor
{
public:
    BattleDoradoActor();

    virtual ~BattleDoradoActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_skill_1();

    virtual void update_skill_2();

    s32 variant;
    BattleObjectRef<BattleEffect> effect;
    u8 unk2fa4[0xC];
};

/**
 * @brief Rush at the nearest opponents, one after another.
 * @param self Enemy.
 * @param rush_count Number of rushes.
 */
void update_dorado_rush(Battle338840Object4* self, s32 rush_count);

#endif
