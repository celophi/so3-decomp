#ifndef SO3_OVERLAYS_3253_00_MAGIC_GROWTH_H
#define SO3_OVERLAYS_3253_00_MAGIC_GROWTH_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleMagicScript;

/** Battle object with vtable D_166220 in main data. */
class BattleGrowthEffect : public BattleEffect
{
public:
    BattleGrowthEffect()
    {
        state = 0;
    }

    virtual ~BattleGrowthEffect();

    virtual void update();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);
};

/**
 * @brief Start the effect of Growth on every target and apply the spell to it.
 * @param self Spell script.
 */
void create_growth_effects(BattleMagicScript* self);

#endif
