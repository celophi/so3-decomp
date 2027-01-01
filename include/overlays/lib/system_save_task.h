#ifndef SO3_OVERLAYS_LIB_SYSTEM_SAVE_TASK_H
#define SO3_OVERLAYS_LIB_SYSTEM_SAVE_TASK_H

#include "types.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/memory_card.h"
#include "overlays/lib/save_data.h"

#define LIB_COLLECTION_HEADER_BLOCK_SIZE 0x40
#define LIB_COLLECTION_FLAGS_OFFSET 0x4B4
#define LIB_COLLECTION_FLAGS_SIZE 0x2E

/** Operations of lib_system_save_start on the battle collection. */
enum LibSystemSaveOperation
{
    LIB_SYSTEM_SAVE_OPERATION_CHECK_COLLECTION = 6,
    LIB_SYSTEM_SAVE_OPERATION_WRITE_COLLECTION = 10
};

/** Outcomes of those operations. */
enum LibSystemSaveOutcome
{
    LIB_SYSTEM_SAVE_OUTCOME_WRITTEN = 0,
    LIB_SYSTEM_SAVE_OUTCOME_NO_COLLECTION = 1,
    LIB_SYSTEM_SAVE_OUTCOME_COLLECTION_FOUND = 2,
    LIB_SYSTEM_SAVE_OUTCOME_UNFORMATTED = -2,
    LIB_SYSTEM_SAVE_OUTCOME_NO_SPACE = -3,
    LIB_SYSTEM_SAVE_OUTCOME_NO_PS2_CARD = -10,
    LIB_SYSTEM_SAVE_OUTCOME_COLLECTION_LOST = -11,
    LIB_SYSTEM_SAVE_OUTCOME_NOTHING_TO_READ = -12,
    LIB_SYSTEM_SAVE_OUTCOME_BAD_TROPHY_DATA = -13
};

/** Settings the system file keeps outside the system settings' checksums. */
struct LibSaveOptions
{
    u8 widescreen;
    u8 game_cleared;
    u8 extra_flag;
    u8 universe_unlocked;
    u8 unk18D;
    u8 sound_output;
    u8 unk06[2];
    float speaker_angles[4];
};

/** Start of the system file: the CRCs that check it and the other files of its directory. */
struct LibSaveDataHeader
{
    char title[0x10];
    u32 data_crc;
    u32 extra_data_crc;
    u32 icon_sys_crc;
    u32 icon_crc;
};

/**
 * Partial memory card task with vtable D_1721B0 in main data for the two saves that aren't a game: the battle
 * collection (directory BTLCOL: a header block with the trophy key, the trophy flags and one record per trophy) and,
 * in system mode, the system file (directory SYSTEM: a header with CRCs and the options). Each directory also holds
 * icon.sys and its own icon file.
 */
struct LibSystemSaveTask : public LibListObject
{
    /** @brief Start idle with no card, empty trophy record lists, and the battle collection directory name. */
    LibSystemSaveTask();

    virtual ~LibSystemSaveTask();

    /**
     * @brief Report the list kind.
     * @return Four.
     */
    virtual s32 get_default_list_kind();

    /** @brief Free the buffers and the memory card object, then queue this object for release. */
    virtual void destroy();

    /** @brief Run the card operation the task was started with, one step per update. */
    virtual void update();

    /**
     * @brief Build the system file: clear its buffer, copy the options from the settings, and fill the header with the
     * title and the CRCs of the options, icon.sys and the system icon (or the loaded ones when there's nothing to
     * compute).
     * @return One, or zero without settings.
     */
    s32 build_system_file();

    /**
     * @brief Check the loaded system file, icon.sys and system icon against the CRCs in the system file's header,
     * keeping the last two CRCs.
     * @return One when every CRC matches.
     */
    s32 check_system_file();

    /**
     * @brief Copy the trophy flags, trophy key and checksum out of the loaded battle collection into the settings,
     * record in the settings whether their checksum holds, and free the file data.
     * @return Whether the checksum holds; zero when no file data is loaded.
     */
    s32 load_trophy_flags();

    /**
     * @brief Copy the settings' trophy flags with their checksum seed and checksum into the packed flags when their
     * checksum holds and their trophy key matches the one read from the card; otherwise clear the flags.
     * @return One when the packed flags were filled.
     */
    s32 pack_trophy_flags();

    /**
     * @brief Add a trophy record to write with the battle collection.
     * @param record Encoded trophy record (LIB_TROPHY_RECORD_SIZE bytes); null is refused.
     * @param id Trophy, 0 to 299.
     * @return One when the record was added, otherwise zero.
     */
    s32 add_trophy_record(void* record, s32 id);

    /**
     * @brief Point the file request at the battle collection's files for writing: the header block, the packed trophy
     * flags, one trophy record per added trophy, the trophy key block, the collection icon and icon.sys.
     * @return One, or zero without a memory card or when the trophy flags don't check out.
     */
    s32 request_collection_write();

    /**
     * @brief Build a fresh battle collection: free the old buffers, fill a new file with the trophy key and 300 copies
     * of an empty trophy record, and point the file request at a blank icon.sys, the file, the collection icon and the
     * real icon.sys.
     * @return One, or zero without a memory card or when the allocation fails.
     */
    s32 create_collection();

    /**
     * @brief Advance the battle collection check's reads: read the header blocks, then icon.sys (recording both read
     *        sizes), then wait for it; a failed read ends the transfer steps.
     * @return The last card call's result, or -1 without a card.
     */
    s16 read_collection_check();

    /**
     * @brief Advance the battle collection write: write the request's files, wait, list the directory's entry, wait,
     *        mark the entry copy-protected and set it back, wait.
     * @return The last card call's result, or -1 without a card.
     */
    s16 write_protected_collection();

    /**
     * @brief Create the memory card object with both slots open, the icon.sys buffers and the 300 save flags.
     * @param mode 1 to work on the system file, 0 on the battle collection.
     * @return One, or zero when an allocation failed.
     */
    s32 setup_card(u8 mode);

    LibMemoryCard* card;
    s16 step;
    s16 transfer_step;
    s16 slot;
    s16 card_type;
    s16 outcome;
    s16 formatted;
    s16 free_space;
    u8 unk26[2];
    LibSystemSettings* settings;
    LibTrophyRecordList trophy_records;
    u16 trophy_record_count;
    s16 trophy_ids[0x21];
    u8* icon_data;
    LibIconSys* icon_sys;
    LibCardFileBuffer files[37];
    LibCardFileRequest request;
    u8 collection_header[LIB_COLLECTION_FLAGS_OFFSET];
    u8* new_file_data;
    u8* file_data;
    char directory[0x40];
    u8 entry_buffer[0x80];
    LibCardDirectoryEntry* entry;
    LibBitArray flags;
    u16 operation;
    s16 finished;
    s32 result;
    u8 write_pass;
    u8 unk881[3];
    u8* packed_flags;
    s32 packed_flags_size;
    u8 header_block[LIB_COLLECTION_HEADER_BLOCK_SIZE];
    u8 unk8cc;
    u8 formatted_slots[3];
    u32 existing_count;
    u8 overwrite_allowed;
    u8 unk8d5[3];
    LibIconSys* blank_icon_sys;
    u8 flags_block[LIB_COLLECTION_FLAGS_SIZE];
    u8 overwrite_refused;
    u8 system_mode;
    u8 unk90c[4];
    u8* system_data;
    LibSaveOptions options;
    LibSaveDataHeader header;
    u8 unk94c[0x20];
    s32 system_data_size;
    u8 reuse_crcs;
    u8 unk971[3];
    s32 header_size;
    u32 options_size;
    s32 loaded_icon_size;
    u8* loaded_icon;
    u32 loaded_icon_sys_crc;
    u32 loaded_icon_crc;
    u8 icon_sys_ready;
};

#endif
