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
};

/**
 * @brief Start the effect of Protection on every target and apply the spell to it.
 * @param self Spell script.
 */
void create_protection_effects(BattleMagicScript* self);

#endif
