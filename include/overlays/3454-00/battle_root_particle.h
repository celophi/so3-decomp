#ifndef SO3_OVERLAYS_3454_00_BATTLE_ROOT_PARTICLE_H
#define SO3_OVERLAYS_3454_00_BATTLE_ROOT_PARTICLE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

struct Battle39D660Object3;

struct Battle39D8F0Object3;

/** Battle object with vtable D_16E720 in main data. */
class BattleRootParticle : public BattleModelEffect
{
public:
    BattleRootParticle();

    virtual ~BattleRootParticle();

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2);

    virtual void queue_particle_request();

    void func_0039D8F0(Battle39D8F0Object3* position, s8 count);

    /**
     * @brief Load the model of a particle object and find its root emitter. The object itself stays at the origin.
     * @param model_data Model file.
     * @param shape_data Shape file, or null.
     * @param binds_shape Passed on to the loader.
     * @return One, or zero when the model could not be loaded.
     */
    s32 load_root_particle(void* model_data, s32 shape_data, s32 binds_shape);

    void* requests;
    void* emitter;
    void* repeating_requests;
    s32 user_count;
#ifndef SO3_BATTLE_3253
    float idle_time;
#endif
#ifndef SO3_BATTLE_3253
    u8 unk234[0xC];
#endif
};

/** Battle object with vtable D_16E6C0 in main data. */
class BattleRootParticleObject : public BattleRootParticle
{
public:
    BattleRootParticleObject()
    {
        light_capacity = 40;
        unk270 = 1;
        lights = (Battle39D660Object3*)operator new[](160, 0);

        if (lights != 0)
        {
            for (s32 i = 0; i < 40; i++)
            {
                ((s32*)lights)[i] = 0;
            }
        }
    }

#ifdef SO3_BATTLE_3253
    /**
     * @brief Create the effect with room for a number of lights.
     * @param count Number of lights.
     */
    BattleRootParticleObject(s32 count);
#endif

    virtual ~BattleRootParticleObject();

    virtual void update();

    virtual void queue_particle_request();

    Battle39D660Object3* lights;
    u8 unk244[0xC];
    FieldVec4A light_color;
    s32 light_capacity;
    float light_brightness;
    float light_fade_rate;
    float light_radius;
#ifdef SO3_BATTLE_3253
    s8 unk270;
#else
    s32 unk270;
#endif
    u8 unk274[0xC];
};

#endif
