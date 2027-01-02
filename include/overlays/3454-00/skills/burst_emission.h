#ifndef SO3_OVERLAYS_3454_00_SKILLS_BURST_EMISSION_H
#define SO3_OVERLAYS_3454_00_SKILLS_BURST_EMISSION_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleMariaActor;
struct Battle2D5500Object;

/** Battle object with vtable D_160BF0 in main data. */
class BattleBurstEmissionEffect : public BattleEffect
{
public:
    BattleBurstEmissionEffect()
    {
        state = 0;
        hit_particles = 0;
        is_looping = 0;
        is_canceled = 0;
    }

    virtual ~BattleBurstEmissionEffect();

    virtual void update();

    virtual void fade_out();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    u8 unk460[0x10];
    BattleRootParticle* hit_particles;
    s32 hit_particle_data;
    u8 is_looping;
    u8 is_canceled;
    u8 unk47a[0x6];
};

#endif
