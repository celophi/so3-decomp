#ifndef SO3_OVERLAYS_3454_00_MAGIC_ACID_RAIN_OBJECT_H
#define SO3_OVERLAYS_3454_00_MAGIC_ACID_RAIN_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleActor;

/** Battle object with vtable D_16C980 in main data. */
class BattleAcidRainEffect : public BattleModelEffect
{
public:
    BattleAcidRainEffect()
    {
        state = 0;
        smoke = 0;
        hit_count = 0;
    }

    virtual ~BattleAcidRainEffect();

    virtual void update();

    virtual void fade_out();

    virtual u8 load(void* value0, s32 value1, s32 value2);

    BattleActor* hit_actors[0xB];
    s32 hit_count;
    void* smoke;
    s32 smoke_data;
    void* light;
    float light_strength;
};

#endif
