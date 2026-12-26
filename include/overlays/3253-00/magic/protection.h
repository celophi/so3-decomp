#ifndef SO3_OVERLAYS_3253_00_MAGIC_PROTECTION_H
#define SO3_OVERLAYS_3253_00_MAGIC_PROTECTION_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleMagicScript;

/** Battle object with vtable D_165FE0 in main data. */
class BattleProtectionEffect : public BattleEffect
{
public:
    BattleProtectionEffect()
    {
        state = 0;
    }

    virtual ~BattleProtectionEffect();

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    /**
     * @brief Load the effect and scale it to the size of its target.
     * @param model_data Model file.
     * @param animation_data Animation file.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero if the effect frees the hit shape.
     * @return One if the effect was loaded, zero otherwise.
     */
    s32 load_protection(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);
};

#endif
