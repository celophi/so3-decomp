#ifndef SO3_OVERLAYS_3454_00_BATTLE_PARTS_H
#define SO3_OVERLAYS_3454_00_BATTLE_PARTS_H

#include "main/resident_data.h"
#include "main/sound.h"
#include "overlays/lib/emission.h"

/**
 * @brief Find a slot of an object's sound list for a new sound; a slot whose sound has ended is emptied first.
 * @param sounds The list, or null.
 * @param count Number of slots.
 * @return The slot, or -1 when every sound is still playing.
 */
template <class List> static inline s32 find_free_sound(List* const& sounds, const s32& count)
{
    if (sounds != 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            s32 sound = ((s32*)sounds)[i];

            if (sound < 0)
            {
                return i;
            }

            if (resident_sound_is_active(g_sound, sound) == 0)
            {
                ((s32*)sounds)[i] = -1;
                return i;
            }
        }
    }

    return -1;
}

/**
 * @brief Check whether one of an object's sounds is still playing, and empty the slots of those that ended.
 * @param sounds The list, or null.
 * @param count Number of slots.
 * @return Whether a sound is playing.
 */
template <class List> static inline bool has_playing_sound(List* const& sounds, const s32& count)
{
    if (sounds != 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            s32 sound = ((s32*)sounds)[i];

            if (sound >= 0)
            {
                if (resident_sound_is_active(g_sound, sound) != 0)
                {
                    return true;
                }

                ((s32*)sounds)[i] = -1;
            }
        }
    }

    return false;
}

/**
 * @brief Stop every emitter of an effect from emitting. Particles that are alive stay.
 * @param list The emitters, or null.
 * @param emitter_count Number of emitters.
 */
static inline void stop_emitters(LibParticleEmitter** const& list, const u8& emitter_count)
{
    s32 count;
    LibParticleEmitter** emitters;
    s32 i;
    emitters = list;

    if (emitters != 0)
    {
        count = emitter_count;

        for (i = 0; i < count; i++)
        {
            if (emitters[i] != 0)
            {
                emitters[i]->emission_rate = 0.0f;
            }
        }
    }
}

/**
 * @brief Stop every emitter of an effect from emitting, walking the list with a pointer.
 * @param list The emitters, or null.
 * @param emitter_count Number of emitters.
 */
static inline void stop_each_emitter(LibParticleEmitter** const& list, const u8& emitter_count)
{
    s32 count;
    LibParticleEmitter** emitter;
    s32 i;
    emitter = list;

    if (emitter != 0)
    {
        count = emitter_count;

        for (i = 0; i < count; i++)
        {
            if (*emitter != 0)
            {
                (*emitter)->emission_rate = 0.0f;
            }

            emitter++;
        }
    }
}

/**
 * @brief Let the particles that every emitter of an effect still sends out fade away quickly.
 * @param list The emitters, or null.
 * @param emitter_count Number of emitters.
 * @param fade_timer Time the fade has lasted. Nothing happens once it has begun.
 */
static inline void start_emitter_fade(LibParticleEmitter** const& list, const u8& emitter_count, float fade_timer)
{
    if (fade_timer == 0.0f)
    {
        s32 count;
        LibParticleEmitter** emitter = list;
        count = emitter_count;

        if (emitter != 0)
        {
            for (s32 i = 0; i < count; i++)
            {
                if (*emitter != 0)
                {
                    (*emitter)->unk290.w = -256.0f;
                    (*emitter)->unk2b0.w = -128.0f;
                }

                emitter++;
            }
        }
    }
}

#endif
