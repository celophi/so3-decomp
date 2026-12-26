#ifndef SO3_OVERLAYS_3454_00_MAGIC_ACID_RAIN_OBJECT_H
#define SO3_OVERLAYS_3454_00_MAGIC_ACID_RAIN_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_root_particle.h"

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

    virtual u8 load(void* model_data, s32 shape_data, s32 owns_shape_data);

    BattleActor* hit_actors[0xB];
    s32 hit_count;
    BattleRootParticle* smoke;
    s32 smoke_data;
    LibLight* light;
    float light_strength;
};

#endif
