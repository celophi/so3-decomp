#ifndef SO3_OVERLAYS_LIB_BATTLE_SETUP_H
#define SO3_OVERLAYS_LIB_BATTLE_SETUP_H

#include "types.h"
#include "main/object.h"
#include "main/packet.h"
#include "overlays/lib/character.h"

#ifdef SO3_BATTLE_3253
#define LIB_PROTECTED_OFFSET_KEY 0x67E3
#else
#define LIB_PROTECTED_OFFSET_KEY 0x4E92
#endif
#define LIB_PROTECTED_WORD_KEY 0x72EF77
#define LIB_PROTECTED_CHECK_KEY 0x6319F6
#define LIB_PROTECTED_SMALL_KEY 0x1233E3
#define LIB_PROTECTED_SMALL_BIAS 9176
#define LIB_PROTECTED_SMALL_MAX 999
#define LIB_PROTECTED_LARGE_KEY_BASE 0x12652C
#define LIB_PROTECTED_LARGE_BIAS 689
#define LIB_PROTECTED_LARGE_MAX 6400

#define BATTLE_DEFAULT_MUSIC 0x37

/** Partial owner whose nonvirtual destructor releases its two buffers. */
class LibBufferOwner
{
public:
    void* first;
    u8 unk04[4];
    void* second;

    LibBufferOwner();

    /** @brief Release both owned buffers. */
    ~LibBufferOwner();
};

/** Partially known 8-byte buffer entry; the signed value is at offset 6. */
struct LibBattleFile
{
    u32 buffer;
    u8 owns_buffer;
    u8 unk05;
    s16 file_key;
};

/** Encoded copies of three values, at a random place in the owner's storage. */
struct LibProtectedRecord
{
    u32 check;
    u32 large_key;
    u32 small_value;
    u32 large_value;
    u8 unk10[4];
    u32 word;
};

/** Three values kept encoded so that memory editing is caught or useless. */
class LibProtectedValues
{
public:
    /** @brief Allocate the storage at a random size and offset and store zero in every value. */
    LibProtectedValues();

    /**
     * @brief Return the encoded record.
     * @return The record at the key's offset in the storage.
     */
    LibProtectedRecord* record()
    {
        return reinterpret_cast<LibProtectedRecord*>(storage + (key ^ LIB_PROTECTED_OFFSET_KEY));
    }

    /**
     * @brief Read the checked word.
     * @return The word, or zero when its two copies disagree.
     */
    u32 get_checked_word();

    /**
     * @brief Store the checked word and its check copy.
     * @param value Word to store.
     */
    void set_checked_word(u32 value);

    /**
     * @brief Read the small value.
     * @return The value, 0 to LIB_PROTECTED_SMALL_MAX.
     */
    s32 get_small_value();

    /**
     * @brief Store the small value, clamped to 0 to LIB_PROTECTED_SMALL_MAX.
     * @param value Value to store.
     */
    void set_small_value(s32 value);

    /**
     * @brief Read the large value.
     * @return The value, 0 to LIB_PROTECTED_LARGE_MAX.
     */
    s32 get_large_value();

    /**
     * @brief Store the large value, clamped to 0 to LIB_PROTECTED_LARGE_MAX, under a fresh random key.
     * @param value Value to store.
     */
    void set_large_value(s32 value);

    /** @brief Move the record to a new random place in the storage and store zero in all three values. */
    void reset();

    u8* storage;
    u32 key;
    u8* decoy;
};

/** Bits of LibBattleSetupData::setup_flags. */
enum BattleSetupFlags
{
    BATTLE_SETUP_LOSS_CONTINUES = 0x1,
    BATTLE_SETUP_KEEP_FIELD_MUSIC = 0x2,
    BATTLE_SETUP_KEEP_BATTLE_MUSIC = 0x4,
    BATTLE_SETUP_NO_RESULT_MUSIC = 0x8,
    BATTLE_SETUP_NO_REWARDS = 0x10,
    BATTLE_SETUP_NO_RESULT_VOICES = 0x20,
    BATTLE_SETUP_NO_ESCAPE = 0x40,
    BATTLE_SETUP_VERSUS = 0x80,
    BATTLE_SETUP_GUARD_ENEMIES_0 = 0x100,
    BATTLE_SETUP_GUARD_ENEMIES_1 = 0x200,
    BATTLE_SETUP_GUARD_ENEMIES_2 = 0x400,
    BATTLE_SETUP_GUARD_ENEMIES_3 = 0x800,
    BATTLE_SETUP_DUMMY_MEMORY = 0x80000000
};

/** How a battle ended; versus draws, time-outs and quits, and finished tutorials have no winner. */
enum BattleOutcome
{
    BATTLE_OUTCOME_WON = 0,
    BATTLE_OUTCOME_LOST = 1,
    BATTLE_OUTCOME_ESCAPED = 2,
    BATTLE_OUTCOME_NO_WINNER = 3
};

/** How the two sides meet when a battle starts. */
enum BattleEncounterKind
{
    BATTLE_ENCOUNTER_NORMAL = 0,
    BATTLE_ENCOUNTER_REAR_ATTACK = 1,
    BATTLE_ENCOUNTER_AMBUSH = 2,
    BATTLE_ENCOUNTER_SURROUNDED = 3,
    BATTLE_ENCOUNTER_KIND_MASK = 3
};

/** Partially known 0x680-byte backing buffer for LibBattleSetup. */
struct LibBattleSetupData
{
    LibBattleFile entries[0x1A];
    s32 battle_id;
    s32 formation;
    s32 area;
    u32 setup_flags;
    u8 unk0E0[3][0xC4];
    u8 unk32C[3][0x114];
    s16 music;
    s16 tutorial_id;
    // The older Field build (1070-00) doesn't have this value.
#ifndef SO3_FIELD_1070
    s16 time_limit;
#endif
    u8 encounter_kind;
    u8 sound_bank_voice_id;
    u8 unk670;
    // The older battle build (3253-00) doesn't have these two values.
#ifndef SO3_BATTLE_3253
    u8 player_count;
    u8 other_player_count;
#endif
    u8 has_fayt_simulator_outfit : 1;
    u8 keeps_music : 1;
    u8 has_fayt_story_outfit : 1;
    u8 has_sophia_story_outfit : 1;
    u8 has_fayt_holiday_outfit : 1;
    u8 versus_stage;
    u8 unk675[3];
    u8 unk678[3];
    u8 unk67B[5];
};

/**
 * Partial 0x794-byte Lib object. Its constructor picks a 16-byte aligned
 * buffer inside the object (pointer at offset 0x790), clears 0x680 bytes of it
 * and fills its entry table. No destructor is known.
 */
class LibBattleSetup
{
public:
    /** Places in the list of files that a battle needs; each member has a model file and six skill files. */
    enum File
    {
        FILE_COMMON,
        FILE_STAGE,
        FILE_ENEMIES,
        FILE_FIRST_MEMBER,
        FILE_SOUND_BANK = 24,
        FILE_MUSIC,
        FILE_COUNT
    };

    /** Places where prepare() puts the files; sort_files() then moves them to their File places. */
    enum PreparedFile
    {
        PREPARED_COMMON,
        PREPARED_STAGE,
        PREPARED_MUSIC,
        PREPARED_FIRST_MEMBER,
        PREPARED_ENEMIES = 24,
        PREPARED_SOUND_BANK
    };

    /** Outfits that the story puts on Fayt and Sophia for a battle. */
    enum OutfitFlag
    {
        OUTFIT_FAYT_HOLIDAY = 0x1,
        OUTFIT_FAYT_SIMULATOR = 0x2,
        OUTFIT_SOPHIA_SIMULATOR = 0x4,
        OUTFIT_SOPHIA_HOLIDAY = 0x8,
        OUTFIT_FAYT_HOLIDAY_UNUSED = 0x10
    };

    /** @brief Initialize the buffer and its entry table. */
    LibBattleSetup();

    /**
     * @brief Store the battle's settings, set up a preset party and list the files that the battle needs.
     * @param id Battle ID.
     * @param formation Enemy formation.
     * @param area Battle area; 0x32 sometimes becomes 0x34.
     * @param outfits OutfitFlag bits.
     */
    void prepare(s32 id, s32 formation, s32 area, u8 outfits);

    /**
     * @brief Build a party slot's record at its level and learn the codes of its row.
     * @param slot Party slot, from zero through two, or -1.
     * @param output Record lib_init_character fills.
     * @param equipment Character equipment record.
     */
    void func_003F45F0(s32 slot, struct LibResourceRecordC4* output, struct LibCharacterEquipment* equipment);

    /** @brief Pick a new aligned buffer and reset it as the constructor does. */
    void reset();

    /**
     * @brief Set how long a versus battle may take.
     * @param seconds Seconds from 0 to 999; anything else becomes 1000.
     */
    void set_time_limit(s32 seconds);

    /** @brief Move the files from their PreparedFile places to their File places. */
    void sort_files();

    /** @brief Copy the buffer's three records into resident entries 2 and 3. */
    void func_003F4DE0();

    /**
     * @brief Store a byte in one of three backing-buffer slots.
     * @param index Slot index.
     * @param value Byte value.
     */
    void func_003F4A10(s32 index, u8 value);

    /**
     * @brief Store a byte in one of three backing-buffer slots.
     * @param index Slot index.
     * @param value Byte value.
     */
    void func_003F4A50(s32 index, u8 value);

    /**
     * @brief Store a byte in one of three backing-buffer slots.
     * @param index Slot index.
     * @param value Byte value.
     */
    void func_003F4A90(s32 index, u8 value);

    /**
     * @brief Return whether the setup owns a file's buffer and has to free it.
     * @param index File.
     * @return Nonzero when it does, or zero for an invalid file.
     */
    s32 file_buffer_owned(s32 index);

    /**
     * @brief Get the memory that holds one of the battle's files.
     * @param index File.
     * @return Address of the file's data, or zero when it isn't loaded or the file is invalid.
     */
    u32 get_file_buffer(s32 index);

    /**
     * @brief Get the file key of one of the battle's files.
     * @param index File.
     * @return The key, or -1 when the battle has no such file or the file is invalid.
     */
    s32 get_file_key(s32 index);

    /**
     * @brief Set the battle's music.
     * @param track Music track, or -1 for BATTLE_DEFAULT_MUSIC.
     */
    void set_music(s32 track);

    /**
     * @brief Set the memory that holds one of the battle's files.
     * @param index File or PreparedFile place; others are ignored.
     * @param file_buffer Address of the file's data, or zero when it isn't loaded.
     * @param owns_buffer Nonzero when the buffer goes with the file and has to be freed.
     */
    void set_file_buffer(s32 index, u32 file_buffer, s32 owns_buffer);

#ifdef SO3_FIELD_1070
    // TODO: the buffer is 16 bytes shorter in the older main the Field build (1070-00) links against; which of its
    // fields are missing isn't known.
    u8 unk00[0x780];
#else
    u8 unk00[0x790];
#endif
    LibBattleSetupData* buffer;
};

#endif
