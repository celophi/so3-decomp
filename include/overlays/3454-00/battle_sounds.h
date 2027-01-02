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

/** Sound of every wave of BattleWaveRings. */
enum
{
#ifdef SO3_BATTLE_3253
    SOUND_WAVE_RING = 0x1E7
#else
    SOUND_WAVE_RING = 0x221
#endif
};

/** Sounds of the attacks that item factors add. */
enum
{
#ifdef SO3_BATTLE_3253
    SOUND_ITEM_STAR = 0x18F,
    SOUND_ITEM_FIRE = 0x19F,
    SOUND_ITEM_FIRE_HIT = 0x181,
    SOUND_ITEM_SHOCK_WAVE = 0x1D3,
    SOUND_ITEM_LIGHT_BALL = 0x1D3,
    SOUND_ITEM_THUNDER = 0x1CD,
    SOUND_ITEM_THUNDER_LANDING = 0x1B4,
    SOUND_ITEM_ICE_BULLET = 0x1A9,
    SOUND_ITEM_ICE_BULLET_BLAST = 0x1A8,
    SOUND_ITEM_SHOT_HIT = 0x153
#else
    SOUND_ITEM_STAR = 0x1C9,
    SOUND_ITEM_FIRE = 0x1D9,
    SOUND_ITEM_FIRE_HIT = 0x1BB,
    SOUND_ITEM_SHOCK_WAVE = 0x20D,
    SOUND_ITEM_LIGHT_BALL = 0x20D,
    SOUND_ITEM_THUNDER = 0x207,
    SOUND_ITEM_THUNDER_LANDING = 0x1EE,
    SOUND_ITEM_ICE_BULLET = 0x1E3,
    SOUND_ITEM_ICE_BULLET_BLAST = 0x1E2,
    SOUND_ITEM_SHOT_HIT = 0x18D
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
