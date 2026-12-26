#ifndef SO3_OVERLAYS_LIB_SYSTEM_SETTINGS_H
#define SO3_OVERLAYS_LIB_SYSTEM_SETTINGS_H

#include "types.h"
#include "main/main.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/save_data.h"

struct LibChunkData;

#define LIB_CHECKSUM_MULTIPLIER 0x19660D
#define LIB_CHECKSUM_INCREMENT 0x3C6EF35F

#define LIB_RECORD_SEALED 0x69

#define LIB_DTT_CHUNK_MAGIC 0x00545444

/** Saved sound output choice; the audio system uses a different code for mono and stereo. */
enum LibSoundOutput
{
    LIB_SOUND_MONO,
    LIB_SOUND_STEREO,
    LIB_SOUND_DOLBY_PRO_LOGIC_II,
    LIB_SOUND_HEADPHONES
};

/** Saved voice and subtitle choice. */
enum LibVoiceMode
{
    LIB_VOICE_SUBTITLES_AND_SOUND,
    LIB_VOICE_SOUND_ONLY,
    LIB_VOICE_SUBTITLES_ONLY,
    LIB_VOICE_AUTO
};

/** Saved difficulty choice. */
enum LibDifficulty
{
    LIB_DIFFICULTY_EARTH,
    LIB_DIFFICULTY_GALAXY,
    LIB_DIFFICULTY_UNIVERSE,
    LIB_DIFFICULTY_FOURTH_DIMENSION
};

/** @brief Free the system settings, the two record arrays and the padding block, and remove their entries. */
void lib_free_system_data(void);

/**
 * @brief Allocate the system settings, the two record arrays and lib_allocate_game_state's data in a random order, after a
 *        random-sized padding block, register them in the resident entry table and initialize them.
 */
void lib_allocate_system_data(void);

/**
 * @brief Pick a new random checksum seed for the trophy flags and recompute their checksum.
 * @param flags Trophy flags.
 */
void lib_trophy_flags_update_checksum(LibTrophyFlags* flags);

/**
 * @brief Set the extra block's first byte when its checksum is valid, and reseal it.
 * @param options Settings block from unk188 on.
 * @param value New value.
 */
void lib_options_set_unk18(void* options, u8 value);

/**
 * @brief Set whether the Universe difficulty is unlocked when the extra block's checksum is valid, and reseal it.
 * @param options Settings block from unk188 on.
 * @param value New value.
 */
void lib_options_set_universe_unlocked(void* options, u8 value);

/**
 * @brief Set whether the 4D difficulty is unlocked when the extra block's checksum is valid, and reseal it.
 * @param options Settings block from unk188 on.
 * @param value New value.
 */
void lib_options_set_fourth_dimension_unlocked(void* options, u8 value);

/**
 * @brief Set the colour unlock level when the extra block's checksum is valid, and reseal it.
 * @param options Settings block from unk188 on.
 * @param value New value.
 */
void lib_options_set_color_unlock_level(void* options, u8 value);

/**
 * @brief Decode a trophy record in place, then check it against the checksum in its first word.
 * @param record Encoded record (LIB_TROPHY_RECORD_SIZE bytes).
 * @return Whether the decoded record's checksum matches.
 */
bool lib_trophy_record_decode(void* record);

/**
 * @brief Apply the saved sound output mode, speaker angles and vibration setting.
 * @param settings System settings.
 */
void lib_apply_system_settings(LibSystemSettings* settings);

/**
 * @brief Store one character's relationship value toward another in the settings' 10 by 10 grid, limited to 0
 *        through 70, when the settings checksum is valid, and reseal the checksum.
 * @param settings System settings.
 * @param row Character ID, 1 through 10.
 * @param column The other character's ID, 1 through 10.
 * @param value Value to store.
 */
void lib_set_relationship(LibSystemSettings* settings, s32 row, s32 column, s32 value);

struct LibResourceRecord114
{
    u8 data[0x114];

    /**
     * @brief Copy a record.
     * @param other Record to copy.
     * @return This record.
     */
    LibResourceRecord114& operator=(const LibResourceRecord114& other);
};

struct LibResourceChunkHeader;

/** Size and address of a DTT chunk's data. */
struct LibChunkData
{
#ifdef SO3_FIELD_1070
    /**
     * @brief Find the first DTT chunk in a chunk list.
     * @param chunk First chunk.
     */
    LibChunkData(LibResourceChunkHeader* chunk)
    {
        func_00456D60(chunk);
    }

    LibChunkData()
    {
    }

#endif
    /**
     * @brief Find the first DTT chunk in a chunk list.
     * @param chunk First chunk.
     * @return Whether a DTT chunk was found.
     */
    bool func_00456D60(LibResourceChunkHeader* chunk);

    u32 size;
    void* data;
};

#endif
