#ifndef SO3_OVERLAYS_3253_00_MAGIC_ANGEL_FEATHER_OBJECT_H
#define SO3_OVERLAYS_3253_00_MAGIC_ANGEL_FEATHER_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleAngelFeatherEffect;

/** Battle object with vtable D_166700 in main data. */
class BattleAngelFeatherEffect : public BattleEffect
{
public:
    BattleAngelFeatherEffect()
    {
        state = 0;
        waves = 0;
    }

    virtual ~BattleAngelFeatherEffect();

    virtual void update();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    void* waves;
    u8 unk464[0xC];
};

/**
 * @brief Start one more wave of light around the target, as wide as the target.
 * @param self Effect to work on.
 * TODO: My guess is that the two vectors of a ring are its speed and its acceleration.
 */
void start_angel_feather_wave(BattleAngelFeatherEffect* self);

#endif
