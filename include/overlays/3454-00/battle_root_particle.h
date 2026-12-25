#ifndef SO3_OVERLAYS_3454_00_BATTLE_ROOT_PARTICLE_H
#define SO3_OVERLAYS_3454_00_BATTLE_ROOT_PARTICLE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

struct Battle39D660Object3;

/** Battle object with vtable D_16E720 in main data. */
class BattleRootParticle : public BattleModelEffect
{
public:
    BattleRootParticle();

    virtual ~BattleRootParticle();

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2);

    virtual void queue_particle_request();

    void* requests;
    void* emitter;
    void* repeating_requests;
    s32 user_count;
    float idle_time;
    u8 unk234[0xC];
};

/** Battle object with vtable D_16E6C0 in main data. */
class BattleRootParticleObject : public BattleRootParticle
{
public:
    BattleRootParticleObject()
    {
        light_capacity = 40;
        unk270 = 1;
        unk240 = (Battle39D660Object3*)operator new[](160, 0);

        if (unk240 != 0)
        {
            for (s32 i = 0; i < 40; i++)
            {
                ((s32*)unk240)[i] = 0;
            }
        }
    }

    virtual ~BattleRootParticleObject();

    virtual void update();

    virtual void queue_particle_request();

    Battle39D660Object3* unk240;
    u8 unk244[0xC];
    FieldVec4A light_color;
    s32 light_capacity;
    float light_brightness;
    float light_fade_rate;
    float light_radius;
    s32 unk270;
    u8 unk274[0xC];
};

#endif
