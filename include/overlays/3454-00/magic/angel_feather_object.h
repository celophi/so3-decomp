#ifndef SO3_OVERLAYS_3454_00_MAGIC_ANGEL_FEATHER_OBJECT_H
#define SO3_OVERLAYS_3454_00_MAGIC_ANGEL_FEATHER_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleAngelFeatherEffect;

/** Battle object with vtable D_16C920 in main data. */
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

    /**
     * @brief Load the effect, scale it to the size of its target and make the object that draws its waves of light.
     * @param model_data Model file.
     * @param animation_data Animation file.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Whether the effect frees the hit shape.
     * @return One if the effect was loaded, zero otherwise.
     */
    s32 load_angel_feather(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

    /**
     * @brief Start one more wave of light around the target, as wide as the target.
     * TODO: My guess is that the two vectors of a ring are its speed and its acceleration.
     */
    void start_angel_feather_wave();

    void* waves;
    u8 unk464[0xC];
};

#endif
