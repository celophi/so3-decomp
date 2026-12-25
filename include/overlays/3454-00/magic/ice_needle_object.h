#ifndef SO3_OVERLAYS_3454_00_MAGIC_ICE_NEEDLE_OBJECT_H
#define SO3_OVERLAYS_3454_00_MAGIC_ICE_NEEDLE_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

/** Battle object with vtable D_16C3E0 in main data. */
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

    FieldVec4A hit_position;
    void* tail_line;
    u8 has_broken;
    u8 unk235[0xB];
};

#endif
