#ifndef SO3_OVERLAYS_LIB_SAVE_DATA_H
#define SO3_OVERLAYS_LIB_SAVE_DATA_H

#include "types.h"
#include "main/item_category.h"
#include "main/main.h"
#include "overlays/lib/character.h"

struct LibSystemSaveTask;
struct LibTrophyFlags;

#define LIB_TROPHY_COUNT 300
#define LIB_TROPHY_RECORD_SIZE 0xF10

#define LIB_SETTINGS_GRID_SIZE 10
/** Node of a linked list of values; the head node holds no value. */
typedef struct LibValueNode
{
    void* value;
    struct LibValueNode* next;

    ~LibValueNode()
    {
    }
} LibValueNode;

/** Linked value list with its head node and value count. */
typedef struct LibValueList
{
    /**
     * @brief Append a value at the tail of a list.
     * @param value Value to append.
     */
    void append_value(void* value);

    /**
     * @brief Delete every node after the head node and reset the count.
     */
    void clear_values();

    LibValueNode* head;
    s32 count;
} LibValueList;

/** Masks and sizes used when sealing the saved record. */
enum LibSealedRecordConstants
{
#ifdef SO3_FIELD_1070
    LIB_RECORD_XOR_BYTE = 0xF3,
    LIB_RECORD_XOR_WORD = 0x7DE3F7E3,
#else
    LIB_RECORD_XOR_BYTE = 0xD7,
    LIB_RECORD_XOR_HALFWORD = 0xF393,
    LIB_RECORD_XOR_WORD = 0x7CE3C7F7,
    LIB_RECORD_ENCODED_TAIL_SIZE = 76,
#endif
    LIB_RECORD_CHECKSUM_KEY_FACTOR = 37
};

/**
 * @brief 0xB4-byte saved record that is kept XOR-encoded, with a checksum over the encoded bytes: whether the game was
 *        cleared, ten script variables and an encounter count among others. A record-only load takes just this record
 *        from a save.
 */
typedef struct LibSealedRecord
{
    /**
     * @brief Encode a saved record and seal it with a fresh checksum; a damaged record is wiped instead.
     */
    void lib_seal_record();

    u8 game_cleared;
    u16 variable_bits;
    u32 encoded_encounters;
    u32 encoded_enemies_defeated;
    u32 unk0C;
    u32 encoded_incapacitations;
    u32 encoded_button_presses;
    u32 encoded_killing_blows;
    u32 unk1C;
    u32 encoded_angers;
    u32 encoded_no_damage_win_streak;
    u32 encoded_solo_win_streak;
    u32 unk2C;
    u32 encoded_killing_blow_streak;
    u32 encoded_rear_attack_streak;
    u32 encoded_surrounded_streak;
    u32 unk3C;
    u32 encoded_item_streak;
    u32 encoded_single_blow_streak;
    u32 encoded_escape_streak;
    // The older Field build (1070-00) seals a 0x50-byte record that ends here.
#ifndef SO3_FIELD_1070
    u32 unk4C;
    u32 encoded_cancel_bonuses;
    u32 encoded_ethereal_queen_defeats;
    u32 encoded_freya_defeats;
    u8 unk5C[8];
    u8 encoded_tail[LIB_RECORD_ENCODED_TAIL_SIZE];
#endif
    u16 checksum;
    u8 key;
    u8 sealed;
} LibSealedRecord;

/** Resident entry table keys of the saved system data. */
enum
{
    LIB_ENTRY_SYSTEM_SETTINGS = 1,
    LIB_ENTRY_RECORD_OUTPUTS = 2,
    LIB_ENTRY_RECORD_INPUTS = 3,
    LIB_ENTRY_08 = 8,
    LIB_ENTRY_PADDING = 9
};

/**
 * @brief Get the node a number of links past a value list's first node.
 * @param object Value list.
 * @param count Number of links to follow.
 * @return The node reached, or null when the list ends first.
 */
void* lib_value_list_node_at(void* object, s32 count);

/**
 * @brief Report which memory card slots hold a PS2 memory card.
 * @param object Card task.
 * @return Bit 0 for slot 1 and bit 1 for slot 2, or zero while the card isn't ready.
 */
u16 lib_system_save_ready_slots(LibSystemSaveTask* object);

/**
 * @brief Start a card operation on slot 0 or 1, resetting the step and the outcome. Operation 16 on the system file
 *        right after a successful check reuses the loaded CRCs; operation 6 starts over at its check pass and 14
 *        forgets that the slot was formatted.
 * @param object Card task.
 * @param slot Memory card slot, 0 or 1.
 * @param mode Operation to run.
 * @return One when started; zero without a memory card or for another slot.
 */
s32 lib_system_save_start(LibSystemSaveTask* object, u16 slot, u16 mode);

/**
 * @brief Finish the running operation with an outcome; operation 6 switches to its write pass after a positive one,
 *        and a negative one also frees the file buffers.
 * @param object Card task.
 * @param value Outcome: positive on success, negative for an error.
 */
void lib_system_save_finish(LibSystemSaveTask* object, s16 value);

/**
 * @brief Clear the header block and the trophy flags block, and point the file request at reading them from the
 *        battle collection.
 * @param object Card task.
 * @return One.
 */
s32 lib_system_save_request_header(LibSystemSaveTask* object);

/**
 * @brief Clear the icon.sys buffer, reallocate and clear the file data and point the file request at reading
 *        icon.sys and the whole battle collection.
 * @param object Card task.
 * @return One.
 */
s32 lib_system_save_request_collection(LibSystemSaveTask* object);

/**
 * @brief Fill the icon.sys buffer: header, background, lights, the battle trophies title and the collection icon file
 *        for all three views.
 * @param object Card task.
 * @return One.
 */
s32 lib_system_save_fill_icon_sys(LibSystemSaveTask* object);

/**
 * @brief Clear the icon.sys buffer, allocate and clear the loaded icon and the file data when missing, and point the
 *        file request at reading icon.sys, the system icon and the system file.
 * @param object Card task.
 * @return One, or zero when an allocation fails.
 */
s32 lib_system_save_request_system_file(LibSystemSaveTask* object);

/**
 * @brief Set whether a battle collection that fails the check may be overwritten even without free space.
 * @param object Card task.
 * @param value Flag.
 */
void lib_system_save_set_overwrite_allowed(void* object, u8 value);

/**
 * @brief Set whether a battle collection that fails the check is refused (outcome -16) instead of overwritten.
 * @param object Card task.
 * @param value Flag.
 */
void lib_system_save_set_overwrite_refused(void* object, u8 value);

/**
 * @brief Get the card task's outcome, clearing the overwrite permission.
 * @param object Card task.
 * @return Outcome of the last operation: positive on success, negative for an error, -1 while none finished.
 */
s16 lib_system_save_take_outcome(void* object);

/**
 * @brief Compute the trophy flags' checksum from a seed: each flag, flipped by the seed's low bit, weighted by the
 *        next value of the seed sequence, plus the trophy key mixed with the final seed.
 * @param flags Trophy flags.
 * @param seed Seed.
 * @param checksum Receives the checksum.
 */
void lib_trophy_flags_checksum(LibTrophyFlags* flags, const u32* seed, u32* checksum);

/**
 * @brief Store a trophy record's checksum in its first word, then encode the record in place.
 * @param record Decoded record (LIB_TROPHY_RECORD_SIZE bytes).
 */
void lib_trophy_record_encode(void* record);

/**
 * @brief Compute the seeded checksum over a byte range.
 * @param seed Initial checksum seed.
 * @param data Bytes to checksum.
 * @param size Signed byte count.
 * @return Low sixteen bits of the resulting checksum.
 */
u16 lib_compute_checksum(u16 seed, const void* data, s32 size);

/** Value list with vtable D_001721E0 in main data. */
class LibTrophyRecordList : public LibValueList
{
public:
    /** @brief Allocate the head node and start empty. */
    LibTrophyRecordList();

    /** @brief Delete every node, then the head node. */
    virtual ~LibTrophyRecordList();
};
#ifdef SO3_FIELD_1070
extern const char D_336C60[];

void* operator new[](u32 size, s32 line, const char* file);
#endif

/** Bit array whose bytes come before the vptr (vtable D_1721D0 in main data). */
class LibBitArray
{
public:
    s32 count;
    s32 size;
    u8* bytes;
    u8 borrowed;

    /** @brief Start with no bytes. */
    LibBitArray()
    {
        bytes = 0;
        borrowed = 0;
    }

    /** @brief Free the bytes unless they're borrowed. */
    virtual ~LibBitArray()
    {
        if (!borrowed)
        {
            delete[] bytes;
        }
    }

    /**
     * @brief Replace the bytes with new ones for a bit count.
     * @param bits Number of bits.
     */
    void resize(s32 bits)
    {
        if (!borrowed)
        {
            delete[] bytes;
        }

        count = bits;
        size = (bits + 7) >> 3;
#ifdef SO3_FIELD_1070
        bytes = new (52, D_336C60) u8[size];
#else
        bytes = new (0) u8[size];
#endif
        borrowed = 0;
    }

    /** @brief Clear every byte. */
    void clear()
    {
        s32 total = size;

        for (s32 i = 0; i < total; i++)
        {
            bytes[i] = 0;
        }
    }
};

/** The battle trophy flags kept with the system settings, one bit per trophy, under their own checksum. */
struct LibTrophyFlags
{
    ~LibTrophyFlags()
    {
    }

    LibBitArray flags;
    s32 trophy_key;
    u32 checksum_seed;
    u32 checksum;
};

/** Partial 0x1C8-byte system settings (resident entry 1), with option bits and two checksummed blocks. */
struct LibSystemSettings
{
    /**
     * @brief Give the system settings their defaults: buttons, options, sealed record, trophy flags, protected values,
     *        speaker angles from the sound system, colours, the settings grid and the factor counts.
     */
    void func_004588E0();

    LibSystemSettings()
    {
    }

    u16 confirm_buttons;
    u16 cancel_buttons;
    u16 alternate_buttons;
    u16 extra_buttons;
    u16 unk08[4];
    u32 window_colors[4];
    u8 unk20;
    u8 unk21;
    u8 unk22;
    // TODO: the older Field build (1070-00) starts the option bits at 0x23 with vibration as bit 1; that it drops the
    // map mode and the two low fields is a guess.
#ifndef SO3_FIELD_1070
    u8 map_mode;
    u8 battle_camera_mode : 2;
    u8 battle_camera_distance : 2;
#endif
    u8 battle_voices : 1;
    u8 vibration : 1;
    u8 unk24_bit6 : 1;
    u8 event_skip : 1;
    u8 unk25_low : 1;
    u8 unk25_bit1 : 1;
    u8 voice_mode : 2;
    u8 continue_selected : 2;
    u8 collection_loaded : 1;
    u8 unk25_bit7 : 1;
    u8 checksum_start;
    u8 unk27;
    u8 difficulty;
#ifndef SO3_FIELD_1070
    u8 unk29[3];
#endif
    u32 encoded_play_time;
    u32 encoded_encounters;
    u32 encoded_fol;
    u32 unk38;
    u32 unk3C;
    u8 relationships[LIB_SETTINGS_GRID_SIZE][LIB_SETTINGS_GRID_SIZE];
    u16 checksum;
    u16 key;
    LibFactorCounts factor_counts;
    LibSealedRecord sealed_record;
    u32 save_id;
    u8 widescreen;
    u8 unk18D;
    u8 sound_output;
    u8 unk18F;
    float speaker_angles[4];
    u8 extra_checksum_start;
    u8 universe_unlocked;
    u8 fourth_dimension_unlocked;
    u8 color_unlock_level;
    u16 extra_checksum;
    u16 extra_key;
    LibTrophyFlags trophy_flags;
};

#endif
