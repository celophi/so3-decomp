#ifndef SO3_OVERLAYS_3454_00_SKILLS_KUHAZAN_H
#define SO3_OVERLAYS_3454_00_SKILLS_KUHAZAN_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/skills/makousen_object.h"

class BattleAlbelActor;
/** Battle object with vtable D_1614D0 in main data. */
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

    u8 hit_point[0x10];
    BattlePoint part_colors[3];
};

/**
 * @brief Run Albel's Kuhazan: an effect at his hand and a blade of air that flies toward the target.
 * @param self Actor to work on.
 */
void update_albel_kuhazan(BattleAlbelActor* self);

#endif
