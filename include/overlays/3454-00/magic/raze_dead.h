#ifndef SO3_OVERLAYS_3454_00_MAGIC_RAZE_DEAD_H
#define SO3_OVERLAYS_3454_00_MAGIC_RAZE_DEAD_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleMagicScript;

/** Battle object with vtable D_16C0D0 in main data. */
class BattleRazeDeadEffect : public BattleEffect
{
public:
    BattleRazeDeadEffect()
    {
        state = 0;
    }

    virtual ~BattleRazeDeadEffect();

    virtual void update();
};

void create_raze_dead_effect(BattleMagicScript* self);

#endif
