#ifndef SO3_OVERLAYS_3253_00_MAGIC_CURE_CONDITION_H
#define SO3_OVERLAYS_3253_00_MAGIC_CURE_CONDITION_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleMagicScript;
struct Battle391CC0Object2;
class BattleGeneralFlightModel;
/** One of the objects a BattleDarkCircleEffect keeps, with its place in the pool. */
struct BattleDarkCircleSoul
{
    BattleGeneralFlightModel* soul;
    s16 slot;
    s16 pool;
    s32 serial;
};

/** Battle object with vtable D_1665E0 in main data. */
class BattleCureConditionEffect : public BattleEffect
{
public:
    BattleCureConditionEffect()
    {
        state = 0;
    }

    virtual ~BattleCureConditionEffect();

    virtual void update();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);
};

void* func_0038A910(Battle391CC0Object2* self, s16 flags);

/**
 * @brief Start the effect of Cure Condition on every target and apply the spell to it.
 * @param self Spell script.
 */
void create_cure_condition_effects(BattleMagicScript* self);

#endif
