#ifndef SO3_OVERLAYS_1067_00_FIELD_RUNTIME_H
#define SO3_OVERLAYS_1067_00_FIELD_RUNTIME_H

#include "types.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/character.h"
struct FieldRuntimeSections;

struct FieldRuntimeValues;

#ifdef SO3_FIELD_1070
/** Aligned four-float vector the older build keeps its saved place in; its constructor is called, not inlined. */
class FieldSavedVector
{
public:
    FieldSavedVector();

    /**
     * @brief Copy all four components.
     * @param other Vector to copy.
     */
    FieldSavedVector(const FieldSavedVector& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
    }

    /**
     * @brief Copy all four components.
     * @param other Vector to copy.
     * @return A copy of this vector.
     */
    FieldSavedVector operator=(const FieldVec4A& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
        return *this;
    }

    /**
     * @brief Copy all four components without returning a copy.
     * @param other Vector to copy.
     */
    void set(const FieldVec4A& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
    }

    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

#endif
/** Script variables the game code keeps its own values in. */
struct FieldFixedVariables
{
    s32 unk00[10];
    s32 item_drops_left;
    s32 unk2c[2];
    s32 enemies_halted;
    s32 shops_free;
    s32 drop_count;
    float chain_timer;
    u8 unk44[8];
    s16 recent_maps[6];
    u8 unk58[0x3A8];
};

/**
 * Resident entry 4: the script flags and variables, the character names and the records of the characters out of
 * the party, the sound volumes and the place a save puts the player back.
 */
typedef struct FieldRuntimeValues
{
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Clear runtime values and restore the default character names. */
    FieldRuntimeValues();

    /**
     * @brief Clear the 32 temporary flags (script keys 0x5000 and up); every map load clears them too.
     */
    void clear_temporary_flags();

    u32 unk00;
    u8 flags[0x180];
    u8 temporary_flags[4];

    union
    {
        s32 variables[256];
        FieldFixedVariables fixed;
    };

    // The older Field build (1070-00) keeps 0x2000 fewer flag bytes.
#ifdef SO3_FIELD_1070
    u8 bit_flags[0xA000];
#else
    u8 bit_flags[0xC000];
#endif
    u8 event_flags[0x100];
    s16 new_terms[20];
    char names[10][24];
    u32 unkC7A0;
    s32 map_flags;
    float camera_angle;
    float text_delay;
#ifdef SO3_FIELD_1070
    FieldSavedVector saved_position;
    FieldSavedVector unkC7C0;
    FieldSavedVector unkC7D0;
#else
    FieldVec4B saved_position;
    FieldVec4B unkC7C0;
    FieldVec4B unkC7D0;
#endif
    s16 music_volume;
    s16 sound_volume;
    s16 voice_volume;
    u8 map_layout;
    u8 unkC7E7;
    LibCharacterRecord reserve_records[10];
    LibCharacterEquipment reserve_equipment[10];
    u8 unkDA58[0x88];
} FieldRuntimeValues;

#define FIELD_RESERVE_EQUIPMENT_OFFSET ((u32)&((FieldRuntimeValues*)0)->reserve_equipment)

#endif
