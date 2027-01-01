#ifndef SO3_OVERLAYS_3454_00_BATTLE_SOUNDS_H
#define SO3_OVERLAYS_3454_00_BATTLE_SOUNDS_H

#include "main/resident_data.h"
#include "main/sound.h"

/** Sounds of the anti-attack auras. */
enum
{
#ifdef SO3_BATTLE_3253
    SOUND_STRAIGHT_AURA = 0x1E9,
    SOUND_RING_WAVE = 0x1EA,
    SOUND_HOMING_AURA = 0x1EB
#else
    SOUND_STAR_GUARD = 0x1C8,
    SOUND_STRAIGHT_AURA = 0x223,
    SOUND_RING_WAVE = 0x224,
    SOUND_HOMING_AURA = 0x225
#endif
};

/**
 * @brief Play a sound effect from an object.
 * @param emitter Object the sound comes from.
 * @param number Sound number.
 * @param volume Volume, 0x7F for full.
 * @param pitch Pitch offset.
 * @return Slot identifier of the sound.
 */
inline s32 play_emitter_sound(LibTransform* emitter, s32 number, s32 volume, s32 pitch)
{
    return resident_sound_play_at(g_sound, number, emitter, 0, 0, volume, pitch);
}

#endif
