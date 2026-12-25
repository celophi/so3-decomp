#ifndef SO3_OVERLAYS_3454_00_EFFECTS_DASH_EFFECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_DASH_EFFECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

/** Battle object with vtable D_16FD60 in main data. */
class BattleDashEffect : public BattleEffect
{
public:
    BattleDashEffect()
    {
        has_offset = 0;
        is_stopped = 0;
    }

    virtual ~BattleDashEffect();

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    float offset_x;
    float offset_y;
    float offset_z;
    u8 unk46c[0x4];
    float hit_radius;
    u8 target_side;
    u8 has_offset;
    u8 is_stopped;
    u8 unk477[0x9];
};

#endif
