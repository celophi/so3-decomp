#ifndef SO3_OVERLAYS_LIB_SYSTEM_SETTINGS_H
#define SO3_OVERLAYS_LIB_SYSTEM_SETTINGS_H

#include "types.h"
#include "main/main.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/save_data.h"

#ifdef __cplusplus
struct LibChunkData;
#else
typedef struct LibChunkData LibChunkData;
#endif

#define LIB_CHECKSUM_MULTIPLIER 0x19660D
#define LIB_CHECKSUM_INCREMENT 0x3C6EF35F
#ifdef __cplusplus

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
#endif

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Free the system settings, the two record arrays and the padding block, and remove their entries. */
void lib_free_system_data(void);

/**
 * @brief Allocate the system settings, the two record arrays and func_0040B760's data in a random order, after a
 *        random-sized padding block, register them in the resident entry table and initialize them.
 */
void lib_allocate_system_data(void);

/**
 * @brief Pick a new random checksum seed for the trophy flags and recompute their checksum.
 * @param flags Trophy flags.
 */
void lib_trophy_flags_update_checksum(LibTrophyFlags* flags);

/**
 * @brief Encode a saved record and seal it with a fresh checksum; a damaged record is wiped instead.
 * @param record Record to seal; an already sealed record is left alone.
 */
void lib_seal_record(LibSealedRecord* record);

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
#ifdef __cplusplus
/**
 * @brief Decode a trophy record in place, then check it against the checksum in its first word.
 * @param record Encoded record (LIB_TROPHY_RECORD_SIZE bytes).
 * @return Whether the decoded record's checksum matches.
 */
bool lib_trophy_record_decode(void* record);
#endif

/**
 * @brief Apply the saved sound output mode, speaker angles and vibration setting.
 * @param settings System settings.
 */
void func_004587C0(LibSystemSettings* settings);

/**
 * @brief Find the first DTT chunk in a chunk list.
 * @param out Receives the chunk's data size and address.
 * @param chunk First chunk.
 * @return Whether a DTT chunk was found.
 */
bool func_00456D60(LibChunkData* out, LibResourceChunkHeader* chunk);

/**
 * @brief Store an entry of the settings' 10 by 10 byte grid, limited to 0 through 70, when the settings checksum is
 *        valid, and reseal the checksum.
 * @param settings System settings.
 * @param row Row, 1 through 10.
 * @param column Column, 1 through 10.
 * @param value Value to store.
 */
void func_004577A0(LibSystemSettings* settings, s32 row, s32 column, s32 value);

/**
 * @brief Add up a byte range for a factor count list's checksums, each byte plus three times its index.
 * @param list Factor count list; unused.
 * @param data Bytes to add up.
 * @param size Byte count.
 * @return Sum.
 */
u16 lib_factor_checksum(LibFactorCounts* list, const u8* data, s32 size);

/**
 * @brief Check both of a factor count list's checksums.
 * @param list Factor count list.
 * @return Whether the counts and the factor table both match their checksums.
 */
bool lib_factor_counts_valid(LibFactorCounts* list);

/**
 * @brief Look up a factor's count.
 * @param list Factor count list.
 * @param factor Factor ID.
 * @return Count, or zero for a factor that isn't counted.
 */
s32 lib_factor_count(LibFactorCounts* list, s32 factor);

/**
 * @brief Set a factor's count and refresh the counts' checksum.
 * @param list Factor count list.
 * @param factor Factor ID.
 * @param count New count.
 * @return Whether the factor is counted.
 */
bool lib_factor_count_set(LibFactorCounts* list, s32 factor, s32 count);

/**
 * @brief Clear every count and rewrite both checksums.
 * @param list Factor count list.
 */
void lib_factor_counts_reset(LibFactorCounts* list);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

struct LibResourceRecord114
{
    u8 data[0x114];

#ifdef __cplusplus
    /**
     * @brief Copy a record.
     * @param other Record to copy.
     * @return This record.
     */
    LibResourceRecord114& operator=(const LibResourceRecord114& other);
#endif
};

/** Size and address of a DTT chunk's data. */
struct LibChunkData
{
    u32 size;
    void* data;
};
#endif

#endif
