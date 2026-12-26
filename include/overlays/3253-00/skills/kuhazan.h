#ifndef SO3_OVERLAYS_3253_00_SKILLS_KUHAZAN_H
#define SO3_OVERLAYS_3253_00_SKILLS_KUHAZAN_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/skills/makousen_object.h"

class BattleAlbelActor;

/** Battle object with vtable D_15CAB0 in main data. */
class BattleKuhazanEffect : public BattleModelEffect
{
public:
    BattleKuhazanEffect();

    virtual ~BattleKuhazanEffect();

    virtual void update();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2);

    /** @brief Let the blade of air fade and stop it from hitting, the first time it is asked to fade. */
    void fade_out_kuhazan();

    /**
     * @brief Load the blade of air, work out how far it can fly, and keep the colors of its parts for the fade.
     * @param model_data Model file.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero to free the shape file with the effect.
     * @return Whether loading worked.
     */
    s32 load_kuhazan_effect(void* model_data, s32 shape_data, s32 owns_shape_data);

    FieldVec4A hit_point;
    BattlePoint part_colors[3];
};

#endif
