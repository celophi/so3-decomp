#ifndef SO3_OVERLAYS_3253_00_MAGIC_ICE_NEEDLE_OBJECT_H
#define SO3_OVERLAYS_3253_00_MAGIC_ICE_NEEDLE_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class Battle387660Object3;

/** Battle object with vtable D_1661C0 in main data. */
class BattleIceNeedleEffect : public BattleModelEffect
{
public:
    BattleIceNeedleEffect()
    {
        state = 0;
        tail_line = 0;
        has_broken = 0;
    }

    virtual ~BattleIceNeedleEffect();

    virtual void update();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2);

    /**
     * @brief Load the needle and work out how long it flies until it meets the stage.
     * @param model_data Model file.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero if the needle frees the hit shape.
     * @return One if the needle was loaded, zero otherwise.
     */
    s32 load_ice_needle(void* model_data, s32 shape_data, s32 owns_shape_data);

    FieldVec4A hit_position;
    Battle387660Object3* tail_line;
    u8 has_broken;
    u8 unk235[0xB];
};

#endif
