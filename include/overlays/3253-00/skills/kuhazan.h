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

    FieldVec4A hit_point;
    BattlePoint part_colors[3];
};

/**
 * @brief Run Albel's Kuhazan: an effect at his hand and a blade of air that flies toward the target.
 * @param self Actor to work on.
 */
void update_albel_kuhazan(BattleAlbelActor* self);

#endif
