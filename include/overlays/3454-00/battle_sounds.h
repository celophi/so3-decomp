#ifndef SO3_OVERLAYS_3454_00_BATTLE_SOUNDS_H
#define SO3_OVERLAYS_3454_00_BATTLE_SOUNDS_H

#include "main/resident_data.h"
#include "main/sound.h"

/**
 * @brief Play a sound effect from an object.
 * @param emitter Object the sound comes from.
 * @param number Sound number.
 * @param volume Volume, 0x7F for full.
 * @param pitch Pitch offset.
 * @return Slot identifier of the sound.
 */
inline s32 play_emitter_sound(ResidentSoundEmitter* emitter, s32 number, s32 volume, s32 pitch)
{
    return resident_sound_play_at(g_sound, number, emitter, 0, 0, volume, pitch);
}

#endif
