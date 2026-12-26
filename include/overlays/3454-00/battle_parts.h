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
 * @brief Move every part of a list out of sight, walking the list with a pointer.
 * @param list The parts, or null.
 * @param part_count Number of parts.
 */
template <class List> static inline void hide_each_part(List* const& list, const u8& part_count)
{
    s32 count;
    List* parts;
    s32 i;
    parts = list;
    count = part_count;

    if (parts != 0)
    {
        for (i = 0; i < count; i++)
        {
            if (parts->unk00[0] != 0)
            {
                parts->unk00[0]->unk29c = -256.0f;
                parts->unk00[0]->unk2bc = -128.0f;
            }

            parts = (List*)((u8*)parts + 4);
        }
    }
}

#endif
