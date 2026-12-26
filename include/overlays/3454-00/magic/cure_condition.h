#ifndef SO3_OVERLAYS_3454_00_MAGIC_CURE_CONDITION_H
#define SO3_OVERLAYS_3454_00_MAGIC_CURE_CONDITION_H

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

/** Battle object with vtable D_16C800 in main data. */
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

    /**
     * @brief Load the effect and scale it to the size of its target.
     * @param model_data Model file.
     * @param animation_data Animation file.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Whether the effect frees the hit shape.
     * @return One if the effect was loaded, zero otherwise.
     */
    s32 load_cure_condition(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);
};

void* func_00391CC0(Battle391CC0Object2* self, s16 flags);

#endif
