#ifndef SO3_OVERLAYS_3454_00_BATTLE_ROOT_PARTICLE_H
#define SO3_OVERLAYS_3454_00_BATTLE_ROOT_PARTICLE_H

#include "types.h"
#include "overlays/3454-00/battle_allocation.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class LibLight;
class LibParticleEmitter;

/** Request for one burst of particles, with vtable D_16D678 in main data. */
class BattleParticleRequest : public LibListSentinel
{
public:
    virtual ~BattleParticleRequest();

    u8 unk0c[0x4];
    FieldVec4A position;
    u8 count;
    u8 has_light;
    u8 unk22[0xE];
};

/** Request for bursts of particles at an interval, with vtable D_16D668 in main data. */
class BattleRepeatingParticleRequest : public LibListSentinel
{
public:
    BattleRepeatingParticleRequest() : age(0), interval_time(0)
    {
    }

    virtual ~BattleRepeatingParticleRequest();

    u8 unk0c[0x4];
    FieldVec4A position;
    FieldVec4A direction;
    float duration;
    float interval;
    float speed;
    float restored_speed;
    float age;
    float interval_time;
    u8 count;
    u8 unk49[0x7];
};

/** Model effect that emits particles from the root emitter of its model where it is asked to, with vtable D_16E720 in main data. */
class BattleRootParticle : public BattleModelEffect
{
public:
    /** @brief Create a particle object without an emitter. */
    BattleRootParticle();

    /**
     * @brief Create a particle object without an emitter.
     * @param users Number of objects that will ask for particles.
     */
    // TODO: My guess is that there was only one constructor; the effects have it inline, the other parts call the one above.
    BattleRootParticle(s32 users)
    {
        emitter = 0;
        requests = 0;
        repeating_requests = 0;
        user_count = users;
#ifndef SO3_BATTLE_3253
        idle_time = 0;
#endif
    }

    virtual ~BattleRootParticle();

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2);

    /**
     * @brief Ask the root emitter for particles at a position. The next update emits them.
     * @param position Where the particles start.
     * @param count Number of particles.
     */
    virtual void queue_particle_request(const FieldVec4A* position, s32 count);

    /**
     * @brief Load the model of a particle object and find its root emitter. The object itself stays at the origin.
     * @param model_data Model file.
     * @param shape_data Shape file, or null.
     * @param binds_shape Passed on to the loader.
     * @return One, or zero when the model could not be loaded.
     */
    s32 load_root_particle(void* model_data, s32 shape_data, s32 binds_shape);

    BattleParticleRequest* requests;
    LibParticleEmitter* emitter;
    BattleRepeatingParticleRequest* repeating_requests;
    s32 user_count;
#ifndef SO3_BATTLE_3253
    float idle_time;
#endif
#ifndef SO3_BATTLE_3253
    u8 unk234[0xC];
#endif
};

/** Particle object that can also put a short light at each burst, with vtable D_16E6C0 in main data. */
class BattleRootParticleObject : public BattleRootParticle
{
public:
    /** @brief Create the effect with room for 40 lights. */
    BattleRootParticleObject() : BattleRootParticle(0)
    {
        light_capacity = 40;
        requests_light = 1;
        lights = BATTLE_NEW(284, g_root_particle_object_cpp_name) LibLight*[40];

        if (lights != 0)
        {
            for (s32 i = 0; i < 40; i++)
            {
                lights[i] = 0;
            }
        }
    }

    /**
     * @brief Create the effect with room for a number of lights.
     * @param count Number of lights.
     */
    BattleRootParticleObject(s32 count);

    virtual ~BattleRootParticleObject();

    virtual void update();

    /**
     * @brief Ask the root emitter for particles at a position. The next update emits them and can add a short light there.
     * @param position Where the particles start.
     * @param count Number of particles.
     */
    virtual void queue_particle_request(const FieldVec4A* position, s32 count);

    LibLight** lights;
    u8 unk244[0xC];
    FieldVec4A light_color;
    s32 light_capacity;
    float light_brightness;
    float light_fade_rate;
    float light_radius;
    u8 requests_light;
    u8 unk271[0xF];
};

/**
 * @brief Call the constructor of a root particle object on memory that is already reserved.
 * @param memory Memory of the object.
 * @return The object.
 */
void* construct_root_particle(void* memory);

#endif
