#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_root_particle.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"

void BattleRootParticleObject::queue_particle_request(const FieldVec4A* position, s32 count)
{
    if (emitter != 0)
    {
        BattleParticleRequest* request = new (0) BattleParticleRequest;

        if (request != 0)
        {
            request->position = *position;
            request->count = count;
            request->has_light = requests_light;
            request->next = requests;
            requests = request;
        }
    }
}

/**
 * @brief Find an empty place in the light list of a particle object.
 * @param particles The particle object.
 * @return The place, or -1 when the list is full or missing.
 */
static inline s32 find_free_light_slot(BattleRootParticleObject* particles)
{
    if (particles->lights != 0)
    {
        s32 count = particles->light_capacity;

        for (s32 i = 0; i < count; i++)
        {
            if (particles->lights[i] == 0)
            {
                return i;
            }
        }
    }

    return -1;
}

/**
 * @brief Emit the requested particles, put a light at each request that wants one, and fade the lights out. The object removes itself after a short idle time
 * once it was told to end.
 */
void BattleRootParticleObject::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        s32 live_light_count = 0;

        if (lights != 0)
        {
            s32 capacity = light_capacity;
            float fade_rate = light_fade_rate;
            LibLight** slot = lights;

            for (s32 i = 0; i < capacity; i++)
            {
                LibLight* light = *slot;

                if (light != 0)
                {
                    float brightness = light->color.w;
                    brightness = ee_max(brightness - fade_rate, 0.0f);
                    light->color.w = brightness;

                    if (brightness > 0.0f)
                    {
                        live_light_count++;
                    }
                    else if (*slot != 0)
                    {
                        (*slot)->destroy();
                        *slot = 0;
                    }
                }

                slot++;
            }
        }

        if (emitter != 0)
        {
            BattleParticleRequest* request = requests;
            s32 request_count = 0;

            while (request != 0)
            {
                emitter->emit_entries(request->count, (const LibVector4*)&request->position, 0, 0, 0, 0, 0, 0, 0, 0, 0);

                if (request->has_light != 0 && lights != 0)
                {
                    s32 slot = find_free_light_slot(this);

                    if (slot >= 0)
                    {
                        LibLight* light = new (0) LibLight;

                        if (light != 0)
                        {
                            float radius = light_radius;
                            lights[slot] = light;
                            light->set_translation_vector((const LibVector4*)&request->position);
                            light->kind = 5;
                            light->set_falloff(2);
                            set_light_color(light, light_color);
                            light->color.w = light_brightness;
                            light->set_range(radius);
                            light->mask = 3;
                            light->unk289 = 1;
                            light->unk288 = 1;
                            light->unk28e = 1;
                            light->has_cutoff = 1;
                            light->set_cutoff_distance(2.5f * radius);
                            g_light_list->append_node(light, -1);
                        }
                    }
                }

                BattleParticleRequest* next = (BattleParticleRequest*)request->next;
                delete request;
                request = next;
                request_count++;
            }

            if (request_count > 0)
            {
                FlushCache(0);
                requests = 0;
            }
        }

        BattleModelObject::update();

        if (is_finished != 0 && live_light_count <= 0 && user_count <= 0 && !has_emitter_particles(emitter) && !has_live_particles())
        {
            idle_time += g_frame_ticks;

            if (!(idle_time < 12.0f))
            {
                release();
            }
        }
    }
}

/** @brief Destroy the request. */
BattleParticleRequest::~BattleParticleRequest()
{
}

/** @brief Destroy the object and the lights that still shine. */
BattleRootParticleObject::~BattleRootParticleObject()
{
    if (lights != 0)
    {
        s32 capacity = light_capacity;

        for (s32 i = 0; i < capacity; i++)
        {
            LibLight* light = lights[i];

            if (light != 0)
            {
                light->destroy();
                lights[i] = 0;
            }
        }

        delete[] lights;
        lights = 0;
        FlushCache(0);
    }
}

BattleRootParticleObject::BattleRootParticleObject(s32 count) : BattleRootParticle(0)
{
    light_capacity = count;
    requests_light = 1;
    lights = new (0) LibLight*[count];

    if (lights != 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            lights[i] = 0;
        }
    }
}

void BattleRootParticle::queue_particle_request(const FieldVec4A* position, s32 count)
{
    if (emitter != 0)
    {
        BattleParticleRequest* request = new (0) BattleParticleRequest;

        if (request != 0)
        {
            request->position = *position;
            request->count = count;
            request->next = requests;
            requests = request;
        }
    }
}

/**
 * @brief Set the least and greatest speed of an emitter to the same value.
 * @param emitter The emitter.
 * @param speed The speed.
 */
static inline void set_emission_speed(LibParticleEmitter* emitter, float speed)
{
    emitter->unk3a0.x = speed;
    emitter->unk3a0.y = speed;
}

/**
 * @brief Emit the particles of all requests. Repeating requests emit at an interval until their time is over. The object removes itself after a short idle time
 * once it was told to end.
 */
void BattleRootParticle::update()
{
    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        return;
    }

    bool has_freed = false;
    BattleRepeatingParticleRequest* repeating = repeating_requests;

    while (repeating != 0)
    {
        BattleRepeatingParticleRequest* next = (BattleRepeatingParticleRequest*)repeating->next;
        repeating->interval_time += g_frame_ticks;

        if (!(repeating->interval_time < repeating->interval))
        {
            repeating->interval_time = 0.0f;

            if (emitter != 0)
            {
                FieldVec4A old_direction = emitter->unk270;
                emitter->unk270 = repeating->direction;
                set_emission_speed(emitter, repeating->speed);
                emitter->emit_entries(repeating->count, (const LibVector4*)&repeating->position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                set_emission_speed(emitter, repeating->restored_speed);
                emitter->unk270 = old_direction;
            }
        }

        repeating->age += g_frame_ticks;

        if (!(repeating->age < repeating->duration))
        {
            LibListSentinel* previous = repeating->previous;

            if (previous != 0)
            {
                previous->next = next;
            }
            else
            {
                repeating_requests = next;
            }

            if (next != 0)
            {
                next->previous = previous;
            }

            delete repeating;
            has_freed = true;
        }

        repeating = next;
    }

    if (emitter != 0)
    {
        BattleParticleRequest* request = requests;

        while (request != 0)
        {
            emitter->emit_entries(request->count, (const LibVector4*)&request->position, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            BattleParticleRequest* next = (BattleParticleRequest*)request->next;
            delete request;
            has_freed = true;
            request = next;
        }

        requests = 0;
    }

    if (has_freed)
    {
        FlushCache(0);
    }

    BattleModelObject::update();

    if (is_finished != 0 && user_count <= 0 && !has_emitter_particles(emitter) && !has_live_particles())
    {
        idle_time += g_frame_ticks;

        if (!(idle_time < 12.0f))
        {
            release();
        }
    }
}

/** @brief Destroy the request. */
BattleRepeatingParticleRequest::~BattleRepeatingParticleRequest()
{
}

/**
 * @brief Load the model of a particle object and find its root emitter. The object itself stays at the origin.
 * @param model_data Model file.
 * @param shape_data Shape file, or null.
 * @param binds_shape Passed on to the loader.
 * @return One, or zero when the model could not be loaded.
 */
s32 BattleRootParticle::load_root_particle(void* model_data, s32 shape_data, s32 binds_shape)
{
    if (!(load_model_effect((Battle3B3C00Object2*)this, model_data, shape_data, binds_shape) & 0xFF))
    {
        return 0;
    }

    FieldVec4A origin;
    clear_vector((LibVector4*)&origin);
    origin.w = 1.0f;
    position = origin;
    emitter = (LibParticleEmitter*)((s32)((LibScene*)model)->func_00473040((char*)D_3E4B60));
    return 1;
}

/** @brief Destroy the particle object with all its requests. */
BattleRootParticle::~BattleRootParticle()
{
    bool has_freed = false;

    for (BattleParticleRequest* request = requests; request != 0;)
    {
        has_freed = true;
        BattleParticleRequest* next = (BattleParticleRequest*)request->next;
        delete request;
        request = next;
    }

    requests = 0;

    for (BattleRepeatingParticleRequest* request = repeating_requests; request != 0;)
    {
        has_freed = true;
        BattleRepeatingParticleRequest* next = (BattleRepeatingParticleRequest*)request->next;
        delete request;
        request = next;
    }

    repeating_requests = 0;

    if (has_freed)
    {
        FlushCache(0);
    }
}

BattleRootParticle::BattleRootParticle()
{
    emitter = 0;
    requests = 0;
    repeating_requests = 0;
    user_count = 0;
    idle_time = 0;
}
