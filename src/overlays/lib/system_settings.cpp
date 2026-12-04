#include "overlays/lib/dma_callbacks_inlines.h"
#include "overlays/lib/ripple_vu0.h"
#include "overlays/lib/env_map_vu0.h"
#include "overlays/lib/link_vu0.h"
#include "overlays/lib/uv_scroll_vu0.h"
#include "overlays/lib/color_tint_vu0.h"
#include "include_asm.h"
#include "overlays/lib/system_settings.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/sound_effects.h"
#include "angle.h"
#include "vu0.h"
#include "clamp.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/render_buffer.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/image_header.h"
#include "main/resident_data.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transform_inlines.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/dma_queue.h"
#include "overlays/lib/model.h"
#include "overlays/lib/model_packet.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/screen_strip_vu0.h"

#pragma inline_depth(7)

// TODO: The resource widget's destructor inlines its base's, which other modules keep out of line, so the base
// destructor is only inline in this unit.
inline ItemCreationClass175110::~ItemCreationClass175110()
{
}

/**
 * @brief Find the first DTT chunk in a chunk list.
 * @param out Receives the chunk's data size and address.
 * @param chunk First chunk.
 * @return Whether a DTT chunk was found.
 */
bool func_00456D60(LibChunkData* out, LibResourceChunkHeader* chunk)
{
    for (;;)
    {
        if (chunk->magic == LIB_DTT_CHUNK_MAGIC)
        {
            break;
        }

        chunk = chunk->next_offset == 0 ? 0 : (LibResourceChunkHeader*)((u8*)chunk + chunk->next_offset);

        if (!chunk)
        {
            return false;
        }
    }

    u32* block = (u32*)(chunk + 1);
    out->size = *block;
    out->data = block + 1;
    return true;
}

/** Factor IDs whose counts LibFactorCounts keeps, padded with an unused ID. */
extern "C" const u16 D_004ED1B0[LIB_COUNTED_FACTOR_COUNT];

#define LIB_FACTOR_COUNTS_KEY 0x1C62
#define LIB_FACTOR_TABLE_KEY 0x83A8

// TODO: Like the other saved-data checksums here, these only match at optimization level 0.
#pragma push
#pragma optimization_level 0

/**
 * @brief Add up a byte range for a factor count list's checksums, each byte plus three times its index.
 * @param list Factor count list; unused.
 * @param data Bytes to add up.
 * @param size Byte count.
 * @return Sum.
 */
u16 lib_factor_checksum(LibFactorCounts* list, const u8* data, s32 size)
{
    u16 sum = 0;
    s32 i;

    for (i = 0; i < size; i++)
    {
        sum += *data;
        sum += (u16)(i * 3);
        data++;
    }

    return sum;
}

/**
 * @brief Check both of a factor count list's checksums.
 * @param list Factor count list.
 * @return Whether the counts and the factor table both match their checksums.
 */
bool lib_factor_counts_valid(LibFactorCounts* list)
{
    s32 checksum = list->checksum;

    if (checksum != (lib_factor_checksum(list, (const u8*)list->counts, sizeof(list->counts)) ^ LIB_FACTOR_COUNTS_KEY))
    {
        return false;
    }

    checksum = list->table_checksum;

    if (checksum != (lib_factor_checksum(list, (const u8*)D_004ED1B0, sizeof(D_004ED1B0)) ^ LIB_FACTOR_TABLE_KEY))
    {
        return false;
    }

    return true;
}

/**
 * @brief Check whether a factor has been counted, clearing the list first if its checksums are bad.
 * @param list Factor count list.
 * @param factor Factor ID.
 * @return Whether the factor's count is positive.
 */
bool lib_factor_counted(LibFactorCounts* list, s32 factor)
{
    if (!lib_factor_counts_valid(list))
    {
        lib_factor_counts_reset(list);
        return false;
    }

    if (lib_factor_count(list, factor) > 0)
    {
        return true;
    }

    return false;
}

/**
 * @brief Lower a factor's count by one.
 * @param list Factor count list.
 * @param factor Factor ID.
 */
void lib_factor_count_lower(LibFactorCounts* list, s32 factor)
{
    lib_factor_count_set(list, factor, lib_factor_count(list, factor) - 1);
}

/**
 * @brief Raise a factor's count by one.
 * @param list Factor count list.
 * @param factor Factor ID.
 */
void lib_factor_count_raise(LibFactorCounts* list, s32 factor)
{
    lib_factor_count_set(list, factor, lib_factor_count(list, factor) + 1);
}

/**
 * @brief Look up a factor's count.
 * @param list Factor count list.
 * @param factor Factor ID.
 * @return Count, or zero for a factor that isn't counted.
 */
s32 lib_factor_count(LibFactorCounts* list, s32 factor)
{
    s32 i;

    for (i = 0; i < LIB_COUNTED_FACTOR_COUNT; i++)
    {
        if (factor == D_004ED1B0[i])
        {
            return (s8)list->counts[i];
        }
    }

    return 0;
}

/**
 * @brief Set a factor's count and refresh the counts' checksum.
 * @param list Factor count list.
 * @param factor Factor ID.
 * @param count New count.
 * @return Whether the factor is counted.
 */
bool lib_factor_count_set(LibFactorCounts* list, s32 factor, s32 count)
{
    s32 i;

    for (i = 0; i < LIB_COUNTED_FACTOR_COUNT; i++)
    {
        if (factor == D_004ED1B0[i])
        {
            list->counts[i] = count;
            list->checksum = lib_factor_checksum(list, (const u8*)list->counts, sizeof(list->counts)) ^ LIB_FACTOR_COUNTS_KEY;
            return true;
        }
    }

    return false;
}

/**
 * @brief Clear every count and rewrite both checksums.
 * @param list Factor count list.
 */
void lib_factor_counts_reset(LibFactorCounts* list)
{
    memset_guess(list->counts, 0, sizeof(list->counts));
    list->checksum = lib_factor_checksum(list, (const u8*)list->counts, sizeof(list->counts)) ^ LIB_FACTOR_COUNTS_KEY;
    list->table_checksum = lib_factor_checksum(list, (const u8*)D_004ED1B0, sizeof(D_004ED1B0)) ^ LIB_FACTOR_TABLE_KEY;
}
#pragma pop

/** Keys of the trophy record encoding. */
enum
{
    LIB_TROPHY_RECORD_KEY_SEED = 0x437312F8,
    LIB_TROPHY_RECORD_KEY_STEP = 0x12D953F6,
    LIB_TROPHY_RECORD_CHECKSUM_SEED = 0x13129FDE,
    LIB_TROPHY_RECORD_CHECKSUM_MASK = 0xFEFCFEFD
};

// TODO: This only matches at optimization level 0, like the other saved-data checksums here.
#pragma push
#pragma optimization_level 0

/**
 * @brief Decode a trophy record in place, then check it against the checksum in its first word.
 * @param record Encoded record (LIB_TROPHY_RECORD_SIZE bytes).
 * @return Whether the decoded record's checksum matches.
 */
bool lib_trophy_record_decode(void* record)
{
    u32* word;
    u32 key;
    u32 checksum;
    s32 i;
    s32 count;
    s32 j;
    bool valid;

    word = (u32*)record;
    count = LIB_TROPHY_RECORD_SIZE / sizeof(u32);
    key = LIB_TROPHY_RECORD_KEY_SEED;

    for (i = 0; i < count; i++)
    {
        *word ^= key;
        word++;

        if (i & 1)
        {
            key <<= 2;
        }
        else
        {
            key >>= 2;
        }

        key += LIB_TROPHY_RECORD_KEY_STEP;
    }

    word = (u32*)record;
    word++;
    count = LIB_TROPHY_RECORD_SIZE / sizeof(u32) - 1;
    checksum = LIB_TROPHY_RECORD_CHECKSUM_SEED;

    for (j = 0; j < count; j++)
    {
        checksum <<= 1;
        checksum += *word++ ^ LIB_TROPHY_RECORD_CHECKSUM_MASK;
    }

    if (*(u32*)record == checksum)
    {
        valid = true;
    }
    else
    {
        valid = false;
    }

    return valid;
}

/**
 * @brief Store a trophy record's checksum in its first word, then encode the record in place.
 * @param record Decoded record (LIB_TROPHY_RECORD_SIZE bytes).
 */
void lib_trophy_record_encode(void* record)
{
    u32* word;
    u32 key;
    u32 checksum;
    s32 i;
    s32 count;
    s32 j;

    word = (u32*)record;
    word++;
    count = LIB_TROPHY_RECORD_SIZE / sizeof(u32) - 1;
    checksum = LIB_TROPHY_RECORD_CHECKSUM_SEED;

    for (j = 0; j < count; j++)
    {
        checksum <<= 1;
        checksum += *word++ ^ LIB_TROPHY_RECORD_CHECKSUM_MASK;
    }

    *(u32*)record = checksum;

    word = (u32*)record;
    count = LIB_TROPHY_RECORD_SIZE / sizeof(u32);
    key = LIB_TROPHY_RECORD_KEY_SEED;

    for (i = 0; i < count; i++)
    {
        *word ^= key;
        word++;

        if (i & 1)
        {
            key <<= 2;
        }
        else
        {
            key >>= 2;
        }

        key += LIB_TROPHY_RECORD_KEY_STEP;
    }
}

/**
 * @brief Compute the checksum the game stores with its saved records.
 * @param seed Starting value, usually the record's key.
 * @param data Bytes to check.
 * @param size Number of bytes.
 * @return Checksum.
 */
u16 lib_compute_checksum(u16 seed, const void* data, s32 size)
{
    u32 checksum = seed;
    u32 total = 0;
    const u8* bytes = (const u8*)data;

    for (s32 i = 0; i < size; i++)
    {
        u8 value = *bytes++;
        checksum = (value << 8) + (checksum * LIB_CHECKSUM_MULTIPLIER + LIB_CHECKSUM_INCREMENT);
    }

    return checksum;
}

// TODO: The settings functions below inline the checksum, but func_004588E0 still calls lib_compute_checksum for
// the encoded words and the extra block, so the inlined sites use this copy instead of auto inlining.
/**
 * @brief Inline copy of lib_compute_checksum.
 * @param seed Starting value, usually the record's key.
 * @param data Bytes to check.
 * @param size Number of bytes.
 * @return Checksum.
 */
static inline u16 lib_inline_checksum(u16 seed, const void* data, s32 size)
{
    u32 checksum = seed;
    u32 total = 0;
    const u8* bytes = (const u8*)data;

    for (s32 i = 0; i < size; i++)
    {
        u8 value = *bytes++;
        checksum = (value << 8) + (checksum * LIB_CHECKSUM_MULTIPLIER + LIB_CHECKSUM_INCREMENT);
    }

    return checksum;
}

/**
 * @brief Read one trophy flag.
 * @param flags Trophy flags.
 * @param index Trophy number.
 * @return Whether the flag is set.
 */
static inline bool lib_trophy_flag(LibTrophyFlags* flags, u32 index)
{
    u32 byte = index / 8;
    u32 bit = index & 7;
    return !!((flags->flags.bytes[byte] >> bit) & 1);
}

/**
 * @brief Pick a new random checksum seed for the trophy flags and recompute their checksum.
 * @param flags Trophy flags.
 */
void lib_trophy_flags_update_checksum(LibTrophyFlags* flags)
{
    flags->checksum_seed = resident_next_random_word();
    u32 value = flags->checksum_seed;
    u32 sum = 0;

    for (s32 i = 0; i < LIB_TROPHY_COUNT; i++)
    {
        u32 index = i;
        s32 bit = lib_trophy_flag(flags, index);

        if (value & 1)
        {
            bit ^= 1;
        }

        value = value * LIB_CHECKSUM_MULTIPLIER + LIB_CHECKSUM_INCREMENT;
        sum += bit * value;
        value = (u64)(value * value) + 0xD45666F2;
    }

    sum += flags->trophy_key ^ value;
    flags->checksum = sum;
}

/**
 * @brief Compute the trophy flags' checksum from a seed: each flag, flipped by the seed's low bit, weighted by the next
 *        value of the seed sequence, plus the trophy key mixed with the final seed.
 * @param flags Trophy flags.
 * @param seed Seed.
 * @param checksum Receives the checksum.
 */
void lib_trophy_flags_checksum(LibTrophyFlags* flags, const u32* seed, u32* checksum)
{
    u32 value = *seed;
    u32 sum = 0;
    s32 i;

    for (i = 0; i < LIB_TROPHY_COUNT; i++)
    {
        s32 bit = lib_trophy_flag(flags, i);

        if (value & 1)
        {
            bit ^= 1;
        }

        value = value * LIB_CHECKSUM_MULTIPLIER + LIB_CHECKSUM_INCREMENT;
        sum += bit * value;
        value = (u64)(value * value) + 0xD45666F2;
    }

    sum += flags->trophy_key ^ value;
    *checksum = sum;
}
#pragma pop

// TODO: This only matches at optimization level 1 with the peephole and tree transformations off, which keeps the
// inlined checksum's O0 shape; I haven't found what the original build did instead.
#pragma push
#pragma optimization_level 1
#pragma peephole off
#pragma opt_treetransformation off

/**
 * @brief Store an entry of the settings' 10 by 10 byte grid, limited to 0 through 70, when the settings checksum is
 *        valid, and reseal the checksum.
 * @param settings System settings.
 * @param row Row, 1 through 10.
 * @param column Column, 1 through 10.
 * @param value Value to store.
 */
void func_004577A0(LibSystemSettings* settings, s32 row, s32 column, s32 value)
{
    if (settings->checksum != lib_inline_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return;
    }

    if (column <= 0 || column > LIB_SETTINGS_GRID_SIZE)
    {
        return;
    }

    if (row <= 0 || row > LIB_SETTINGS_GRID_SIZE)
    {
        return;
    }

    value += 40597;
    value = clamp(value, 40597, 40667);
    value -= 40597;
    settings->unk40[row - 1][column - 1] = value ^ LIB_RECORD_XOR_BYTE;
    settings->key = resident_next_random_word();
    settings->checksum = lib_inline_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start);
}
#pragma pop

// TODO: Like the checksums above, this only matches at optimization level 0.
#pragma push
#pragma optimization_level 0

/**
 * @brief Read an entry of the settings' 10 by 10 byte grid.
 * @param settings System settings.
 * @param row Row, 1 through 10.
 * @param column Column, 1 through 10.
 * @return Entry, or zero when the checksum is invalid or the position is out of range.
 */
s32 func_00457980(LibSystemSettings* settings, s32 row, s32 column)
{
    if (settings->checksum != lib_inline_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    if (column <= 0 || column > LIB_SETTINGS_GRID_SIZE)
    {
        return 0;
    }

    if (row <= 0 || row > LIB_SETTINGS_GRID_SIZE)
    {
        return 0;
    }

    return settings->unk40[row - 1][column - 1] ^ LIB_RECORD_XOR_BYTE;
}
#pragma pop

/** "Sophia". */
extern const char D_00505B18[];

/** "Fate". */
extern const char D_00505B20[];

// TODO: Like the saved-data functions around them, these only match at optimization level 0.
#pragma push
#pragma optimization_level 0

/**
 * @brief Give Sophia's records their starting values: level 1, three equipment slots with the first three
 *        emptied, base stamina 15, base luck 135 and Sophia's name.
 * @param record Character record.
 * @param equipment Character equipment record.
 */
extern "C" void func_00457B20(LibCharacterRecord* record, LibCharacterEquipment* equipment)
{
    set_character_base_level(record, 1);
    set_character_level(record, 1);
    set_character_experience(record, 0);
    set_equipment_slot_limit(equipment, 3);
    set_equipment_item_id(equipment, 0, 0);
    set_equipment_item_id(equipment, 1, 0);
    set_equipment_item_id(equipment, 2, 0);
    set_equipment_base_stamina(equipment, 15);
    set_equipment_base_luck(equipment, 135);

    const char* source = D_00505B18;
    char* destination = equipment->character_name;

    while ((*destination++ = *source++))
    {
    }
}

/**
 * @brief Give Fate's records their starting values: level 1, three equipment slots with the first three
 *        emptied, base stamina 15, base luck 120 and Fate's name.
 * @param record Character record.
 * @param equipment Character equipment record.
 */
extern "C" void func_00458110(LibCharacterRecord* record, LibCharacterEquipment* equipment)
{
    set_character_base_level(record, 1);
    set_character_level(record, 1);
    set_character_experience(record, 0);
    set_equipment_slot_limit(equipment, 3);
    set_equipment_item_id(equipment, 0, 0);
    set_equipment_item_id(equipment, 1, 0);
    set_equipment_item_id(equipment, 2, 0);
    set_equipment_base_stamina(equipment, 15);
    set_equipment_base_luck(equipment, 120);

    const char* source = D_00505B20;
    char* destination = equipment->character_name;

    while ((*destination++ = *source++))
    {
    }
}

/**
 * @brief Clear a character's record pair, run the kind's setup and store the kind.
 * @param output Output record.
 * @param input Input record.
 * @param kind Record kind; 1 and 2 have setups.
 */
extern "C" void func_00458700(LibResourceRecordC4* output, LibResourceRecord114* input, s32 kind)
{
    memset_guess(output, 0, sizeof(LibResourceRecordC4));
    memset_guess(input, 0, sizeof(LibResourceRecord114));

    switch (kind)
    {
    case 1:
        func_00458110(reinterpret_cast<LibCharacterRecord*>(output), reinterpret_cast<LibCharacterEquipment*>(input));
        break;
    case 2:
        func_00457B20(reinterpret_cast<LibCharacterRecord*>(output), reinterpret_cast<LibCharacterEquipment*>(input));
        break;
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        break;
    }

    output->kind = kind;
    output->unk02 = 0;
}

/**
 * @brief Apply the saved sound output mode, speaker angles and vibration setting.
 * @param settings System settings.
 */
void func_004587C0(LibSystemSettings* settings)
{
    u8 output = settings->sound_output;

    switch (output)
    {
    case 0:
        resident_sound_set_output_mode(g_sound, 1);
        break;
    case 1:
        resident_sound_set_output_mode(g_sound, 0);
        break;
    case 2:
        resident_sound_set_output_mode(g_sound, 2);
        break;
    case 3:
        resident_sound_set_output_mode(g_sound, 3);
        break;
    }

    float* angles = settings->speaker_angles;
    resident_sound_set_speaker_angles(g_sound, angles);
    s32 vibration = (u8)settings->vibration;
    resident_pad_set_vibration_enabled(g_input_system, 0, vibration);
}
#pragma pop

/** Settings grid defaults, XOR-encoded, indexed [column][row]. */
extern "C" const u8 D_004ED140[LIB_SETTINGS_GRID_SIZE][LIB_SETTINGS_GRID_SIZE];

#define LIB_SETTINGS_GRID_TABLE_KEY 0xF7

// TODO: Like the saved-data functions around it, this only matches at optimization level 0.
#pragma push
#pragma optimization_level 0

/**
 * @brief Pick a new key for the settings and recompute their checksum.
 * @param settings System settings.
 */
static inline void settings_reseal(LibSystemSettings* settings)
{
    settings->key = resident_next_random_word();
    settings->checksum = lib_inline_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start);
}

/**
 * @brief Pick a new key for the extra protected block and recompute its checksum.
 * @param settings System settings.
 */
static inline void settings_reseal_extra(LibSystemSettings* settings)
{
    settings->extra_key = resident_next_random_word();
    settings->extra_checksum = lib_compute_checksum(settings->extra_key, &settings->extra_checksum_start, (u8*)&settings->extra_checksum - &settings->extra_checksum_start);
}

/**
 * @brief Store unk27 when the settings checksum is valid, and reseal the checksum.
 * @param settings System settings.
 * @param value Value to store.
 */
static inline void settings_set_unk27(LibSystemSettings* settings, u8 value)
{
    if (settings->checksum == lib_inline_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        settings->unk27 = value;
        settings_reseal(settings);
    }
}

/**
 * @brief Store the first checksummed byte when the settings checksum is valid, and reseal the checksum.
 * @param settings System settings.
 * @param value Value to store.
 */
static inline void settings_set_checksum_start(LibSystemSettings* settings, u8 value)
{
    if (settings->checksum == lib_inline_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        settings->checksum_start = value;
        settings_reseal(settings);
    }
}

/**
 * @brief Save a difficulty when the settings checksum is valid, and reseal the checksum.
 * @param settings System settings.
 * @param value Difficulty to save.
 */
static inline void settings_set_difficulty(LibSystemSettings* settings, u8 value)
{
    if (settings->checksum == lib_inline_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        settings->difficulty = value;
        settings_reseal(settings);
    }
}

/**
 * @brief Store unk2C, XOR-encoded, when the settings checksum is valid, and reseal the checksum.
 * @param settings System settings.
 * @param value Value to store.
 */
static inline void settings_set_unk2C(LibSystemSettings* settings, u32 value)
{
    if (settings->checksum == lib_inline_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        settings->unk2C = value ^ LIB_RECORD_XOR_WORD;
        settings_reseal(settings);
    }
}

/**
 * @brief Store an encoded word, limited to 0 through a maximum, when the settings checksum is valid, and reseal the
 *        checksum.
 * @param settings System settings.
 * @param field Encoded word to store.
 * @param value Value to store.
 * @param maximum Largest value kept.
 */
static inline void settings_set_encoded(LibSystemSettings* settings, u32* field, s32 value, s32 maximum)
{
    if (settings->checksum == lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        value += 40597;
        value = clamp(value, 40597, maximum + 40597);
        value -= 40597;
        *field = value ^ LIB_RECORD_XOR_WORD;
        settings->key = resident_next_random_word();
        settings->checksum = lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start);
    }
}

// TODO: An inline copy of lib_trophy_flags_update_checksum, which isn't inlined here on its own.
/**
 * @brief Pick a new random checksum seed for the trophy flags and recompute their checksum.
 * @param flags Trophy flags.
 */
static inline void trophy_flags_update_checksum(LibTrophyFlags* flags)
{
    flags->checksum_seed = resident_next_random_word();
    u32 value = flags->checksum_seed;
    u32 sum = 0;

    for (s32 i = 0; i < LIB_TROPHY_COUNT; i++)
    {
        u32 index = i;
        s32 bit = lib_trophy_flag(flags, index);

        if (value & 1)
        {
            bit ^= 1;
        }

        value = value * LIB_CHECKSUM_MULTIPLIER + LIB_CHECKSUM_INCREMENT;
        sum += bit * value;
        value = (u64)(value * value) + 0xD45666F2;
    }

    sum += flags->trophy_key ^ value;
    flags->checksum = sum;
}

/**
 * @brief Give the system settings their defaults: buttons, options, sealed record, trophy flags, protected values,
 *        speaker angles from the sound system, colours, the settings grid and the factor counts.
 * @param settings System settings.
 */
extern "C" void func_004588E0(LibSystemSettings* settings)
{
    memset_guess(settings, 0, 4);
    settings_reseal(settings);
    memset_guess(&settings->unk188, 0, 0x20);
    settings_reseal_extra(settings);
    lib_options_set_unk18(&settings->unk188, 0);
    lib_options_set_universe_unlocked(&settings->unk188, 0);
    lib_options_set_fourth_dimension_unlocked(&settings->unk188, 0);
    lib_options_set_color_unlock_level(&settings->unk188, 0);
    memset_guess(&settings->sealed_record, 0, sizeof(LibSealedRecord));
    lib_seal_record(&settings->sealed_record);
    settings->confirm_buttons = 0x4000;
    settings->cancel_buttons = 0x2000;
    settings->alternate_buttons = 0x1000;
    settings->extra_buttons = 0x8000;
    settings->unk08[0] = 0x400;
    settings->unk08[1] = 0x800;
    settings->unk08[2] = 0x100;
    settings->unk08[3] = 0x200;
    settings->unk20 = 0;
    settings->unk21 = 1;
    settings->unk24_low = 0;
    settings->unk24_mid = 0;
    settings->sound_output = LIB_SOUND_STEREO;
    settings->vibration = 0;
    settings->trophy_flags.flags.resize(LIB_TROPHY_COUNT);
    settings->trophy_flags.flags.clear();
    trophy_flags_update_checksum(&settings->trophy_flags);
    settings->unk188 = resident_next_random_word();
    settings->unk24_bit4 = 1;
    settings_set_unk27(settings, 0);
    settings_set_checksum_start(settings, 1);
    settings_set_difficulty(settings, LIB_DIFFICULTY_GALAXY);
    settings_set_encoded(settings, &settings->unk30, 0, 99999);
    settings_set_encoded(settings, &settings->encoded_fol, 0, 99999999);
    settings_set_encoded(settings, &settings->unk38, 0, 99999);
    settings_set_encoded(settings, &settings->unk3C, 0, 9999);
    settings_set_unk2C(settings, 0);
    settings->unk22 = 1;
    settings->unk23 = 0;
    settings->widescreen = 0;
    settings->unk24_bit6 = 0;
    settings->event_skip = 0;
    settings->unk18D = 0;

    for (s32 i = 0; i < 4; i++)
    {
        // TODO: Written as a byte offset; indexing the array adds the operands the other way round.
        *(float*)((u8*)settings->speaker_angles + i * 4) = resident_system_get_sound(resident_get_system())->speaker_angles[i];
    }

    settings->unk10[0] = 0x80A0A000;
    settings->unk10[1] = 0x80505000;
    settings->unk10[2] = 0x80505000;
    settings->unk10[3] = 0x80101000;
    u8 invalid = 0;

    for (s32 row = 0; row < LIB_SETTINGS_GRID_SIZE; row++)
    {
        for (s32 column = 0; column < LIB_SETTINGS_GRID_SIZE; column++)
        {
            s32 value = D_004ED140[column][row] ^ LIB_SETTINGS_GRID_TABLE_KEY;

            // TODO: A test for values above 26, but only the negated form matches.
            if (-(value + 10) < -36)
            {
                invalid = 1;
            }

            func_004577A0(settings, row + 1, column + 1, value);
        }
    }

    if (invalid)
    {
        for (s32 row = 0; row < LIB_SETTINGS_GRID_SIZE; row++)
        {
            for (s32 column = 0; column < LIB_SETTINGS_GRID_SIZE; column++)
            {
                func_004577A0(settings, row + 1, column + 1, 1);
            }
        }
    }

    lib_factor_counts_reset(&settings->factor_counts);
}
#pragma pop

// TODO: These only match with tree transformation, constant folding, lifetime splitting, loop rotation and
// control flow optimization off: the inlined checksum keeps unfolded loop bounds and one accumulator register.
// I haven't found the build setting behind it.
#pragma push
#pragma opt_treetransformation off
#pragma opt_foldconstants off
#pragma opt_lifetimes off
#pragma opt_rotateloops off
#pragma opt_optimizecontrolflow off

/**
 * @brief Encode a saved record and seal it with a fresh checksum; a damaged record is wiped instead.
 * @param record Record to seal; an already sealed record is left alone.
 */
extern "C" void lib_seal_record(LibSealedRecord* record)
{
    s32 i;

    if (record->sealed == 0)
    {
        record->sealed = LIB_RECORD_SEALED;
        record->unk00 ^= LIB_RECORD_XOR_BYTE;
        record->unk02 ^= LIB_RECORD_XOR_HALFWORD;
        record->unk04 ^= LIB_RECORD_XOR_WORD;
        record->unk08 ^= LIB_RECORD_XOR_WORD;
        record->unk0C ^= LIB_RECORD_XOR_WORD;
        record->unk10 ^= LIB_RECORD_XOR_WORD;
        record->unk14 ^= LIB_RECORD_XOR_WORD;
        record->unk18 ^= LIB_RECORD_XOR_WORD;
        record->unk1C ^= LIB_RECORD_XOR_WORD;
        record->unk20 ^= LIB_RECORD_XOR_WORD;
        record->unk24 ^= LIB_RECORD_XOR_WORD;
        record->unk28 ^= LIB_RECORD_XOR_WORD;
        record->unk2C ^= LIB_RECORD_XOR_WORD;
        record->unk30 ^= LIB_RECORD_XOR_WORD;
        record->unk34 ^= LIB_RECORD_XOR_WORD;
        record->unk38 ^= LIB_RECORD_XOR_WORD;
        record->unk3C ^= LIB_RECORD_XOR_WORD;
        record->unk40 ^= LIB_RECORD_XOR_WORD;
        record->unk44 ^= LIB_RECORD_XOR_WORD;
        record->unk48 ^= LIB_RECORD_XOR_WORD;
        record->unk4C ^= LIB_RECORD_XOR_WORD;
        record->unk50 ^= LIB_RECORD_XOR_WORD;
        record->unk54 ^= LIB_RECORD_XOR_WORD;
        record->unk58 ^= LIB_RECORD_XOR_WORD;

        for (i = 0; i < LIB_RECORD_ENCODED_TAIL_SIZE; i++)
        {
            record->encoded_tail[i] ^= LIB_RECORD_XOR_BYTE;
        }

        record->key = resident_next_random_word();
        record->checksum = lib_inline_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u8*)&record->checksum - (u8*)record);
    }
    else if (record->sealed != LIB_RECORD_SEALED)
    {
        memset_guess(record, 0, sizeof(LibSealedRecord));
    }
}

// TODO: The setters below get the settings from unk188 on, so this repeats that part of LibSystemSettings.
/** System settings from unk188 on, as the extra block's setters receive them. */
struct LibSettingsExtraView
{
    u8 unk00[0x18];
    u8 extra_checksum_start;
    u8 universe_unlocked;
    u8 fourth_dimension_unlocked;
    u8 color_unlock_level;
    u16 extra_checksum;
    u16 extra_key;
};

/**
 * @brief Store a byte of the extra protected block when its checksum is valid, and reseal the block.
 * @param extra System settings from unk188 on.
 * @param field Byte to store.
 * @param value Value to store.
 */
static inline void settings_extra_set_byte(LibSettingsExtraView* extra, u8* field, u8 value)
{
    // TODO: The size only matches as a difference of integer addresses. As a pointer difference, like the other
    // checksum calls, the compiler doesn't keep the two addresses in registers.
    if (extra->extra_checksum == lib_inline_checksum(extra->extra_key, &extra->extra_checksum_start, (s32)&extra->extra_checksum - (s32)&extra->extra_checksum_start))
    {
        *field = value;
        extra->extra_key = resident_next_random_word();
        extra->extra_checksum = lib_inline_checksum(extra->extra_key, &extra->extra_checksum_start, (s32)&extra->extra_checksum - (s32)&extra->extra_checksum_start);
    }
}

/**
 * @brief Set the colour unlock level when the extra block's checksum is valid, and reseal it.
 * @param options Settings block from unk188 on.
 * @param value New value.
 */
extern "C" void lib_options_set_color_unlock_level(void* options, u8 value)
{
    LibSettingsExtraView* extra = static_cast<LibSettingsExtraView*>(options);
    settings_extra_set_byte(extra, &extra->color_unlock_level, value);
}

/**
 * @brief Set whether the 4D difficulty is unlocked when the extra block's checksum is valid, and reseal it.
 * @param options Settings block from unk188 on.
 * @param value New value.
 */
extern "C" void lib_options_set_fourth_dimension_unlocked(void* options, u8 value)
{
    LibSettingsExtraView* extra = static_cast<LibSettingsExtraView*>(options);
    settings_extra_set_byte(extra, &extra->fourth_dimension_unlocked, value);
}

/**
 * @brief Set whether the Universe difficulty is unlocked when the extra block's checksum is valid, and reseal it.
 * @param options Settings block from unk188 on.
 * @param value New value.
 */
extern "C" void lib_options_set_universe_unlocked(void* options, u8 value)
{
    LibSettingsExtraView* extra = static_cast<LibSettingsExtraView*>(options);
    settings_extra_set_byte(extra, &extra->universe_unlocked, value);
}

/**
 * @brief Set the extra block's first byte when its checksum is valid, and reseal it.
 * @param options Settings block from unk188 on.
 * @param value New value.
 */
extern "C" void lib_options_set_unk18(void* options, u8 value)
{
    LibSettingsExtraView* extra = static_cast<LibSettingsExtraView*>(options);
    settings_extra_set_byte(extra, &extra->extra_checksum_start, value);
}
#pragma pop

// TODO: Like the saved-data functions before it, this only matches at optimization level 0.
#pragma push
#pragma optimization_level 0

/** @brief Free the system settings, the two record arrays and the padding block, and remove their entries. */
void lib_free_system_data(void)
{
    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());

    LibSystemSettings* settings = reinterpret_cast<LibSystemSettings*>(resident_find_entry(table, LIB_ENTRY_SYSTEM_SETTINGS));
    delete settings;
    LibResourceRecordC4* outputs = reinterpret_cast<LibResourceRecordC4*>(resident_find_entry(table, LIB_ENTRY_RECORD_OUTPUTS));
    delete[] outputs;
    LibResourceRecord114* inputs = reinterpret_cast<LibResourceRecord114*>(resident_find_entry(table, LIB_ENTRY_RECORD_INPUTS));
    delete[] inputs;
    u8* padding = reinterpret_cast<u8*>(resident_find_entry(table, LIB_ENTRY_PADDING));
    delete[] padding;
    resident_remove_entry(table, LIB_ENTRY_SYSTEM_SETTINGS);
    resident_remove_entry(table, LIB_ENTRY_RECORD_OUTPUTS);
    resident_remove_entry(table, LIB_ENTRY_RECORD_INPUTS);
    resident_remove_entry(table, LIB_ENTRY_PADDING);
    func_003EF860();
}
#pragma pop

#define LIB_SYSTEM_DATA_SHUFFLES 100
#define LIB_RESOURCE_RECORD_COUNT 8


extern "C" void func_004588E0(LibSystemSettings* settings);

// TODO: Like the saved-data functions before it, this only matches at optimization level 0.
#pragma push
#pragma optimization_level 0

/**
 * @brief Allocate the system settings, the two record arrays and func_0040B760's data in a random order, after a
 *        random-sized padding block, register them in the resident entry table and initialize them.
 *
 * Entry 8 is allocated and cleared only when it is missing.
 */
void lib_allocate_system_data(void)
{
    s32 order[4];
    s32 i;
    u8* entry8;
    ResidentEntryTable* table;
    s32 j;
    LibSystemSettings* settings;
    LibResourceRecordC4* outputs;
    LibResourceRecord114* inputs;

    for (i = 0; i < 4; i++)
    {
        order[i] = i;
    }

    for (s32 k = 0; k < LIB_SYSTEM_DATA_SHUFFLES; k++)
    {
        s32 first = resident_random_below(4);
        s32 second = resident_random_below(4);
        s32 swap = order[first];
        order[first] = order[second];
        order[second] = swap;
    }

    entry8 = 0;
    table = resident_get_entry_table(resident_get_system());
    entry8 = reinterpret_cast<u8*>(resident_find_entry(table, LIB_ENTRY_08));

    if (entry8 == 0)
    {
        entry8 = reinterpret_cast<u8*>(new (0) u64);
        memset_guess(entry8, 0, sizeof(u64));
        resident_store_entry(table, entry8, LIB_ENTRY_08);
    }

    u8* padding = new (0) u8[resident_random_below(16) * sizeof(u32) + 16];
    resident_store_entry(table, padding, LIB_ENTRY_PADDING);

    for (j = 0; j < 4; j++)
    {
        switch (order[j])
        {
        case 0:
            settings = new (0) LibSystemSettings;
            memset_guess(settings, 0, sizeof(LibSystemSettings));
            break;
        case 1:
            outputs = new (0) LibResourceRecordC4[LIB_RESOURCE_RECORD_COUNT];
            memset_guess(outputs, 0, sizeof(LibResourceRecordC4));
            break;
        case 2:
            inputs = new (0) LibResourceRecord114[LIB_RESOURCE_RECORD_COUNT];
            memset_guess(inputs, 0, sizeof(LibResourceRecord114));
            break;
        case 3:
            func_0040B760();
            break;
        }
    }

    resident_store_entry(table, settings, LIB_ENTRY_SYSTEM_SETTINGS);
    resident_store_entry(table, outputs, LIB_ENTRY_RECORD_OUTPUTS);
    resident_store_entry(table, inputs, LIB_ENTRY_RECORD_INPUTS);
    func_00458700(&outputs[0], &inputs[0], 1);
    func_00458700(&outputs[1], &inputs[1], 0);
    func_00458700(&outputs[2], &inputs[2], 0);
    func_00458700(&outputs[3], &inputs[3], 0);
    func_00458700(&outputs[4], &inputs[4], 0);
    func_00458700(&outputs[5], &inputs[5], 0);
    func_00458700(&outputs[6], &inputs[6], 0);
    func_00458700(&outputs[7], &inputs[7], 0);
    func_004588E0(settings);
}
#pragma pop
