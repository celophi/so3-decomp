#ifndef SO3_OVERLAYS_3454_00_SKILLS_KUHAZAN_H
#define SO3_OVERLAYS_3454_00_SKILLS_KUHAZAN_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/skills/makousen_object.h"

class Battle2E6C20Object5;

/** Battle object with vtable D_1614D0 in main data. */
class BattleKuhazanEffect : public BattleModelEffect
{
public:
    BattleKuhazanEffect();

    virtual ~BattleKuhazanEffect();

    virtual void update();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2);

    u8 hit_point[0x10];
    BattlePoint part_colors[3];
};

/**
 * @brief Run Albel's Kuhazan: an effect at his hand and a blade of air that flies toward the target.
 * @param self Actor to work on.
 */
void update_albel_kuhazan(Battle2E6C20Object5* self);

#endif
