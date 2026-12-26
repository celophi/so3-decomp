#ifndef SO3_OVERLAYS_3253_00_MAGIC_PRESS_OBJECT_H
#define SO3_OVERLAYS_3253_00_MAGIC_PRESS_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

/** Battle object with vtable D_166040 in main data. */
class BattlePressEffect : public BattleEffect
{
public:
    BattlePressEffect()
    {
        state = 0;
    }

    virtual ~BattlePressEffect();

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    /**
     * @brief Load the weight 500 above its target.
     * @param model_data Model file.
     * @param animation_data Animation file.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero if the effect frees the hit shape.
     * @return One if the effect was loaded, zero otherwise.
     */
    s32 load_press(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

    s32 smoke_model_data;
    s32 smoke_animation_data;
    u8 unk468[0x8];
};

/** Battle object with vtable D_1660A0 in main data. */
class BattlePressBunny : public BattleEffect
{
public:
    BattlePressBunny()
    {
        is_falling = 0;
        has_moved = 0;
        is_fading = 0;
    }

    virtual ~BattlePressBunny();

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    FieldVec4A next_position;
    float ground_y;
    float fall_speed;
    u8 is_falling;
    u8 has_moved;
    u8 is_fading;
    u8 unk47b[0x5];
};

#endif
