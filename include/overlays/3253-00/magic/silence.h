#ifndef SO3_OVERLAYS_3253_00_MAGIC_SILENCE_H
#define SO3_OVERLAYS_3253_00_MAGIC_SILENCE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleMagicScript;

/** Battle object with vtable D_165DF0 in main data. */
class BattleSilenceEffect : public BattleEffect
{
public:
    BattleSilenceEffect()
    {
        state = 0;
    }

    virtual ~BattleSilenceEffect();

    virtual void update();

    virtual void on_model_created();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    s32 wave_filter;
    u8 unk464[0xC];
};

/**
 * @brief Start the effect of Silence on every target and apply the spell to it.
 * @param self Spell script.
 */
void create_silence_effects(BattleMagicScript* self);

#endif
