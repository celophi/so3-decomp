#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/display_manager.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/widget_aggregate.h"
#include "main/resident_data.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/movie_player.h"
#include "main/sound.h"
#include "main/sound_stream.h"
#include "main/stream_thread.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libkernl_00121940.h"
#include "clamp.h"
#include "overlays/lib/memory_card.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/widget_aggregate_inlines.h"
#include "overlays/lib/label_widgets_inlines.h"
#include "overlays/lib/indicators_inlines.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/lib/marker_inlines.h"
#include "main/system.h"
#include "main/input.h"

#define LIB_ICON_SYS_SIZE 0x3C4
#define LIB_COLLECTION_FILE_SIZE 0x11ABA2
#define LIB_COLLECTION_HEADER_BLOCK_SIZE 0x40
#define LIB_COLLECTION_FLAGS_OFFSET 0x4B4
#define LIB_COLLECTION_FLAGS_SIZE 0x2E
#define LIB_COLLECTION_RECORDS_OFFSET 0x4E2
#define LIB_COLLECTION_ICON_SIZE 0x7F16
#define LIB_COLLECTION_FREE_SPACE 1200
#define LIB_SYSTEM_ICON_SIZE 0xB3B0

/** Steps of LibSystemSaveTask::update. */
enum
{
    LIB_SYSTEM_SAVE_IDLE = 0,
    LIB_SYSTEM_SAVE_PROBE = 1,
    LIB_SYSTEM_SAVE_LIST = 2,
    LIB_SYSTEM_SAVE_CHECK_LIST = 3,
    LIB_SYSTEM_SAVE_CREATE_COLLECTION = 0x8,
    LIB_SYSTEM_SAVE_WRITE_COLLECTION = 0xA,
    LIB_SYSTEM_SAVE_FORMAT = 0xE,
    LIB_SYSTEM_SAVE_WRITE_SYSTEM_FILE = 0x10,
    LIB_SYSTEM_SAVE_READ_SYSTEM_FILE = 0x16,
    LIB_SYSTEM_SAVE_WRITING_SYSTEM_FILE = 0x18,
    LIB_SYSTEM_SAVE_READ_COLLECTION = 0x1A,
    LIB_SYSTEM_SAVE_REREAD_COLLECTION = 0x30,
    LIB_SYSTEM_SAVE_WRITING_COLLECTION = 0x40,
    LIB_SYSTEM_SAVE_READ_HEADER = 0x60,
    LIB_SYSTEM_SAVE_READ_HEADER_FOR_WRITE = 0x70,
    LIB_SYSTEM_SAVE_CHECK_COLLECTION = 0x90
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
 * @brief Compute a CRC-32 (polynomial 0x04C11DB7, most significant bit first).
 * @param data Bytes.
 * @param size Byte count.
 * @return The CRC.
 */
static inline u32 lib_crc32(const u8* data, s32 size)
{
    u32 crc = 0xFFFFFFFF;

    for (s32 i = 0; i < size; i++)
    {
        crc ^= data[i] << 24;

        for (s32 bit = 0; bit < 8; bit++)
        {
            if (crc & 0x80000000)
            {
                crc = (crc << 1) ^ 0x4C11DB7;
            }
            else
            {
                crc <<= 1;
            }
        }
    }

    return ~crc;
}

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

    /** @brief Free the flag storage and the trophy record list, then detach. */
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

/** The icon.sys file name. */
extern char g_lib_icon_sys_name[];

extern char g_lib_system_icon_name[];

extern const char g_lib_icon_title_game[];

extern const char g_lib_collection_icon_title[];

extern const u8 g_lib_icon_sys_background_colors[];

extern const u8 g_lib_icon_sys_light_directions[];

extern const u8 g_lib_icon_sys_light_colors[];

extern const u8 g_lib_icon_sys_ambient_color[];

extern char g_lib_collection_icon_name[];

/**
 * @brief Free a byte array and clear the pointer to it.
 * @param bytes Pointer to the array, or to null.
 */
static inline void delete_array(u8*& bytes)
{
    if (bytes != 0)
    {
        delete[] bytes;
        bytes = 0;
    }
}

/**
 * @brief Report the list kind.
 * @return Four.
 */
s32 LibSystemSaveTask::get_default_list_kind()
{
    return 4;
}

extern const char g_lib_system_file_title[];

/**
 * @brief Read whether the settings' sealed record says the game was cleared, when the record passes its checksum.
 * @param settings System settings.
 * @return Whether the game was cleared; zero when the checksum fails.
 */
static inline u8 lib_settings_game_cleared(LibSystemSettings* settings)
{
    if (settings->sealed_record.checksum != lib_compute_checksum(settings->sealed_record.key * LIB_RECORD_CHECKSUM_KEY_FACTOR, &settings->sealed_record, (u8*)&settings->sealed_record.checksum - (u8*)&settings->sealed_record))
    {
        return 0;
    }

    return (settings->sealed_record.game_cleared ^ LIB_RECORD_XOR_BYTE) != 0;
}

/**
 * @brief Read the first byte of the settings' extra protected block when the block passes its checksum.
 * @param settings System settings.
 * @return The byte, or zero when the checksum fails.
 */
static inline u8 lib_settings_extra_flag(LibSystemSettings* settings)
{
    u8* data = &settings->extra_checksum_start;

    if (settings->extra_checksum != lib_compute_checksum(settings->extra_key, data, (u8*)&settings->extra_checksum - data))
    {
        return 0;
    }

    return settings->extra_checksum_start;
}

/**
 * @brief Check whether Universe difficulty is unlocked, trusting the flag only when its checksum passes.
 * @param settings System settings.
 * @return The unlock flag, or zero when the checksum fails.
 */
static inline u8 lib_settings_universe_unlocked(LibSystemSettings* settings)
{
    u8* data = &settings->extra_checksum_start;

    if (settings->extra_checksum != lib_compute_checksum(settings->extra_key, data, (u8*)&settings->extra_checksum - data))
    {
        return 0;
    }

    return settings->universe_unlocked;
}

/**
 * @brief Build the system file: clear its buffer, copy the options from the settings, and fill the header with the
 * title and the CRCs of the options, icon.sys and the system icon (or the loaded ones when there's nothing to
 * compute).
 * @return One, or zero without settings.
 */
s32 LibSystemSaveTask::build_system_file()
{
    if (!settings)
    {
        return 0;
    }

    if (!system_data)
    {
        system_data = new (0) u8[system_data_size];
    }

    memset(system_data, 0, system_data_size);
    memset(&options, 0, options_size);
    options.widescreen = settings->widescreen;
    options.game_cleared = lib_settings_game_cleared(settings);
    options.extra_flag = lib_settings_extra_flag(settings);
    options.universe_unlocked = lib_settings_universe_unlocked(settings);
    options.unk18D = settings->unk18D;
    options.sound_output = settings->sound_output;
    options.speaker_angles[0] = settings->speaker_angles[0];
    options.speaker_angles[1] = settings->speaker_angles[1];
    options.speaker_angles[2] = settings->speaker_angles[2];
    options.speaker_angles[3] = settings->speaker_angles[3];
    memcpy(system_data + (u8)header_size, &options, options_size);
    memset(&header, 0, header_size);
    strcpy(header.title, g_lib_system_file_title);
    header.extra_data_crc = lib_crc32(reinterpret_cast<u8*>(&options), options_size);

    if (icon_sys && icon_sys_ready == 1)
    {
        header.icon_sys_crc = lib_crc32(reinterpret_cast<u8*>(icon_sys), sizeof(LibIconSys));
    }
    else if (reuse_crcs)
    {
        header.icon_sys_crc = loaded_icon_sys_crc;
    }
    else
    {
        header.icon_sys_crc = 0;
    }

    if (icon_data)
    {
        header.icon_crc = lib_crc32(icon_data, LIB_SYSTEM_ICON_SIZE);
    }
    else if (reuse_crcs)
    {
        header.icon_crc = loaded_icon_crc;
    }
    else
    {
        header.icon_crc = 0;
    }

    header.data_crc = lib_crc32(reinterpret_cast<u8*>(&header), header_size);
    memcpy(system_data, &header, header_size);
    return 1;
}

/**
 * @brief Clear the icon.sys buffer, allocate and clear the loaded icon and the file data when missing, and point the
 *        file request at reading icon.sys, the system icon and the system file.
 * @param object Card task.
 * @return One, or zero when an allocation fails.
 */
s32 lib_system_save_request_system_file(LibSystemSaveTask* object)
{
    if (object->icon_sys)
    {
        memset(object->icon_sys, 0, LIB_ICON_SYS_SIZE);
    }

    u32 size = object->header_size + object->options_size;

    if (object->file_data == 0)
    {
        object->file_data = new (0) u8[size];

        if (object->file_data == 0)
        {
            return 0;
        }
    }

    if (object->file_data)
    {
        memset(object->file_data, 0, size);
    }

    if (object->loaded_icon == 0)
    {
        object->loaded_icon = new (0) u8[LIB_SYSTEM_ICON_SIZE];

        if (object->loaded_icon == 0)
        {
            return 0;
        }
    }

    if (object->loaded_icon)
    {
        memset(object->loaded_icon, 0, LIB_SYSTEM_ICON_SIZE);
    }

    object->files[0].name = g_lib_icon_sys_name;
    object->files[0].data = object->icon_sys;
    object->files[0].size = LIB_ICON_SYS_SIZE;
    object->files[0].offset = 0;
    object->files[1].name = g_lib_system_icon_name;
    object->files[1].data = object->loaded_icon;
    object->files[1].size = LIB_SYSTEM_ICON_SIZE;
    object->files[1].offset = 0;
    object->files[2].name = object->directory;
    object->files[2].data = object->file_data;
    object->files[2].size = size;
    object->files[2].offset = 0;
    object->request.directory = object->directory;
    object->request.file_count = 3;
    object->request.unk08 = 0;
    object->request.files = object->files;
    object->transfer_step = 0;
    return 1;
}

/**
 * @brief Check the loaded system file, icon.sys and system icon against the CRCs in the system file's header,
 * keeping the last two CRCs.
 * @return One when every CRC matches.
 */
s32 LibSystemSaveTask::check_system_file()
{
    LibSaveDataHeader* header = reinterpret_cast<LibSaveDataHeader*>(file_data);

    if (!header)
    {
        return 0;
    }

    if (!icon_sys)
    {
        return 0;
    }

    if (!loaded_icon)
    {
        return 0;
    }

    u32 data_crc = header->data_crc;
    u32 extra_data_crc = header->extra_data_crc;
    u32 icon_sys_crc = header->icon_sys_crc;
    u32 icon_crc = header->icon_crc;
    header->data_crc = 0;

    if (data_crc != lib_crc32(file_data, header_size))
    {
        return 0;
    }

    if (extra_data_crc != lib_crc32(file_data + header_size, options_size))
    {
        return 0;
    }

    if (icon_sys_crc == 0)
    {
        return 0;
    }

    u32 computed_icon_sys_crc = lib_crc32(reinterpret_cast<u8*>(icon_sys), sizeof(LibIconSys));

    if (icon_sys_crc != computed_icon_sys_crc)
    {
        return 0;
    }

    if (icon_crc == 0)
    {
        return 0;
    }

    u32 computed_icon_crc = lib_crc32(loaded_icon, loaded_icon_size);

    if (icon_crc != computed_icon_crc)
    {
        return 0;
    }

    loaded_icon_sys_crc = computed_icon_sys_crc;
    loaded_icon_crc = computed_icon_crc;
    return 1;
}

/**
 * @brief Record in the settings' two battle collection flags whether the loaded trophy flags were valid.
 * @param object Card task.
 * @param value Whether the checksum held.
 */
static inline void set_trophy_flags_valid(LibSystemSaveTask* object, bool value)
{
    if (object->settings)
    {
        object->settings->collection_loaded = value;
    }

    if (object->settings)
    {
        object->settings->unk18D = value;
    }
}

/**
 * @brief Copy the trophy flags, trophy key and checksum out of the loaded battle collection into the settings,
 * record in the settings whether their checksum holds, and free the file data.
 * @return Whether the checksum holds; zero when no file data is loaded.
 */
s32 LibSystemSaveTask::load_trophy_flags()
{
    u8* data = file_data;

    if (!data)
    {
        return 0;
    }

    s32 valid;

    if (*reinterpret_cast<s32*>(data) == 0)
    {
        valid = 0;
    }
    else
    {
        u8* source = data + LIB_COLLECTION_FLAGS_OFFSET;
        LibTrophyFlags* flags = &settings->trophy_flags;
        u8 bits[(LIB_TROPHY_COUNT + 7) / 8];
        memset(bits, 0, sizeof(bits));
        memcpy(bits, source, sizeof(bits));

        for (s32 i = 0; i < LIB_TROPHY_COUNT; i++)
        {
            u32 byte = (u32)i >> 3;
            u32 bit = i & 7;

            if (bits[i / 8] & (1 << (i % 8)))
            {
                flags->flags.bytes[byte] |= 1LL << bit;
            }
            else
            {
                flags->flags.bytes[byte] &= ~(1LL << bit);
            }
        }

        flags->trophy_key = *reinterpret_cast<s32*>(data);
        memcpy(&flags->checksum_seed, source + sizeof(bits), 8);
        u32 seed = flags->checksum_seed;
        u32 checksum;
        lib_trophy_flags_checksum(flags, &seed, &checksum);
        valid = flags->checksum == checksum;
    }

    if (valid)
    {
        set_trophy_flags_valid(this, true);
    }
    else
    {
        set_trophy_flags_valid(this, false);
    }

    if (file_data)
    {
        delete[] file_data;
        file_data = 0;
    }

    return valid;
}

/**
 * @brief Check the trophy flags against their stored checksum.
 * @param flags Trophy flags.
 * @return Nonzero when the checksum holds.
 */
static inline s32 lib_trophy_flags_checksum_holds(LibTrophyFlags* flags)
{
    u32 seed = flags->checksum_seed;
    u32 checksum;
    lib_trophy_flags_checksum(flags, &seed, &checksum);
    return flags->checksum == checksum;
}

/**
 * @brief Copy the settings' trophy flags with their checksum seed and checksum into the packed flags when their
 * checksum holds and their trophy key matches the one read from the card; otherwise clear the flags.
 * @return One when the packed flags were filled.
 */
s32 LibSystemSaveTask::pack_trophy_flags()
{
    LibTrophyFlags* flags = &settings->trophy_flags;

    if (!flags)
    {
        return 0;
    }

    if (!flags)
    {
        return 0;
    }

    if (!lib_trophy_flags_checksum_holds(flags))
    {
        flags->flags.clear();
        return 0;
    }

    memset(collection_header, 0, sizeof(collection_header));
    *reinterpret_cast<s32*>(collection_header) = flags->trophy_key;

    if (*reinterpret_cast<s32*>(collection_header) != *reinterpret_cast<s32*>(header_block))
    {
        return 0;
    }

    packed_flags_size = flags->flags.size;
    u32* seal = &flags->checksum_seed;
    u8* bytes = flags->flags.bytes;

    if (packed_flags == 0)
    {
        packed_flags = new (0) u8[packed_flags_size + 8];
    }

    if (!packed_flags)
    {
        return 0;
    }

    memcpy(packed_flags, bytes, packed_flags_size);
    memcpy(packed_flags + packed_flags_size, seal, 8);
    return 1;
}

/**
 * @brief Add a trophy record to write with the battle collection.
 * @param record Encoded trophy record (LIB_TROPHY_RECORD_SIZE bytes); null is refused.
 * @param id Trophy, 0 to 299.
 * @return One when the record was added, otherwise zero.
 */
s32 LibSystemSaveTask::add_trophy_record(void* record, s32 id)
{
    if (id < 0)
    {
        return 0;
    }

    if (id >= LIB_TROPHY_COUNT)
    {
        return 0;
    }

    if (record == 0)
    {
        return 0;
    }

    trophy_records.append_value(record);
    trophy_ids[trophy_record_count] = id;
    trophy_record_count++;
    return 1;
}

/**
 * @brief Report which memory card slots hold a PS2 memory card.
 * @param object Card task.
 * @return Bit 0 for slot 1 and bit 1 for slot 2, or zero while the card isn't ready.
 */
u16 lib_system_save_ready_slots(LibSystemSaveTask* object)
{
    LibMemoryCard* card = object->card;

    if (!card->ready)
    {
        return 0;
    }

    u16 mask = 0;
    LibMemoryCardSlot* slots = card->slots;

    if (slots[0].card_type == LIB_MEMORY_CARD_TYPE_PS2)
    {
        mask |= 0x1;
    }

    if (slots[1].card_type == LIB_MEMORY_CARD_TYPE_PS2)
    {
        mask |= 0x2;
    }

    return mask;
}

/**
 * @brief Start a card operation on slot 0 or 1, resetting the step and the outcome. Operation 16 on the system file
 *        right after a successful check reuses the loaded CRCs; operation 6 starts over at its check pass and 14
 *        forgets that the slot was formatted.
 * @param object Card task.
 * @param slot Memory card slot, 0 or 1.
 * @param mode Operation to run.
 * @return One when started; zero without a memory card or for another slot.
 */
s32 lib_system_save_start(LibSystemSaveTask* object, u16 slot, u16 mode)
{
    if (object->card == 0)
    {
        return 0;
    }

    bool valid;

    if (slot != 0 && slot != 1)
    {
        valid = false;
    }
    else
    {
        valid = true;
    }

    if (!valid)
    {
        return 0;
    }

    if (object->system_mode == 1 && object->outcome == 4 && mode == 16)
    {
        object->reuse_crcs = 1;
    }
    else
    {
        object->reuse_crcs = 0;
        object->loaded_icon_sys_crc = 0;
        object->loaded_icon_crc = 0;
    }

    object->operation = mode;
    object->slot = slot;
    object->card_type = -1;
    object->step = LIB_SYSTEM_SAVE_IDLE;
    object->outcome = 0;
    object->formatted = 0;
    object->free_space = 0;
    object->finished = 0;

    if (mode == 6)
    {
        object->write_pass = 0;
        object->existing_count = 0;
    }

    if (mode == 14)
    {
        object->formatted_slots[slot] = 0;
    }

    return 1;
}

/**
 * @brief Finish the running operation with an outcome; operation 6 switches to its write pass after a positive one,
 *        and a negative one also frees the file buffers.
 * @param object Card task.
 * @param value Outcome: positive on success, negative for an error.
 */
void lib_system_save_finish(LibSystemSaveTask* object, s16 value)
{
    object->outcome = value;
    object->step = LIB_SYSTEM_SAVE_IDLE;
    object->slot = -1;
    object->finished = 1;

    if (object->operation == 6)
    {
        if (object->outcome > 0)
        {
            if (object->write_pass)
            {
                object->write_pass = 0;
            }
            else
            {
                object->write_pass = 1;
            }
        }
        else
        {
            object->write_pass = 0;
        }
    }

    if (value < 0)
    {
        if (object->new_file_data != 0)
        {
            delete_array(object->new_file_data);
        }

        if (object->file_data != 0)
        {
            delete_array(object->file_data);
        }
    }
}

/**
 * @brief Clear the header block and the trophy flags block, and point the file request at reading them from the
 *        battle collection.
 * @param object Card task.
 * @return One.
 */
s32 lib_system_save_request_header(LibSystemSaveTask* object)
{
    for (s32 i = 0; i < LIB_COLLECTION_HEADER_BLOCK_SIZE; i++)
    {
        object->header_block[i] = 0;
    }

    object->files[0].name = object->directory;
    object->files[0].data = object->header_block;
    object->files[0].size = LIB_COLLECTION_HEADER_BLOCK_SIZE;
    object->files[0].offset = 0;

    for (s32 i = 0; i < sizeof(object->flags_block); i++)
    {
        object->flags_block[i] = 0;
    }

    object->files[1].name = object->directory;
    object->files[1].data = object->flags_block;
    object->files[1].size = LIB_COLLECTION_FLAGS_SIZE;
    object->files[1].offset = LIB_COLLECTION_FLAGS_OFFSET;
    object->request.directory = object->directory;
    object->request.file_count = 2;
    object->request.unk08 = 0;
    object->request.files = object->files;
    object->transfer_step = 0;
    return 1;
}

/**
 * @brief Clear the icon.sys buffer, reallocate and clear the file data and point the file request at reading
 *        icon.sys and the whole battle collection.
 * @param object Card task.
 * @return One.
 */
s32 lib_system_save_request_collection(LibSystemSaveTask* object)
{
    if (object->icon_sys)
    {
        memset(object->icon_sys, 0, LIB_ICON_SYS_SIZE);
    }

    if (object->new_file_data != 0)
    {
        delete_array(object->new_file_data);
    }

    if (object->file_data != 0)
    {
        delete_array(object->file_data);
    }

    if (object->file_data == 0)
    {
        object->file_data = new (0) u8[LIB_COLLECTION_FILE_SIZE];
    }

    memset(object->file_data, 0, LIB_COLLECTION_FILE_SIZE);
    object->files[0].name = g_lib_icon_sys_name;
    object->files[0].data = object->icon_sys;
    object->files[0].size = LIB_ICON_SYS_SIZE;
    object->files[0].offset = 0;
    object->files[1].name = object->directory;
    object->files[1].data = object->file_data;
    object->files[1].size = LIB_COLLECTION_FILE_SIZE;
    object->files[1].offset = 0;
    object->request.directory = object->directory;
    object->request.file_count = 2;
    object->request.unk08 = 0;
    object->request.files = object->files;
    object->transfer_step = 0;
    return 1;
}

/**
 * @brief Point the file request at the battle collection's files for writing: the header block, the packed trophy
 * flags, one trophy record per added trophy, the trophy key block, the collection icon and icon.sys.
 * @return One, or zero without a memory card or when the trophy flags don't check out.
 */
s32 LibSystemSaveTask::request_collection_write()
{
    if (!card)
    {
        return 0;
    }

    u8 ready = pack_trophy_flags();

    if (!ready)
    {
        return 0;
    }

    card->set_open_mode(SCE_WRONLY);
    lib_system_save_fill_icon_sys(this);
    files[0].name = directory;
    files[0].data = header_block;
    files[0].size = LIB_COLLECTION_HEADER_BLOCK_SIZE;
    files[0].offset = 0;
    files[1].name = directory;
    files[1].data = packed_flags;
    files[1].size = LIB_COLLECTION_FLAGS_SIZE;
    files[1].offset = LIB_COLLECTION_FLAGS_OFFSET;

    for (s32 i = 0; i < trophy_record_count; i++)
    {
        files[i + 2].name = directory;
        files[i + 2].data = *static_cast<void**>(lib_value_list_node_at(&trophy_records, i));
        files[i + 2].size = LIB_TROPHY_RECORD_SIZE;
        files[i + 2].offset = trophy_ids[i] * LIB_TROPHY_RECORD_SIZE + LIB_COLLECTION_RECORDS_OFFSET;
    }

    files[trophy_record_count + 2].name = directory;
    files[trophy_record_count + 2].data = collection_header;
    files[trophy_record_count + 2].size = sizeof(collection_header);
    files[trophy_record_count + 2].offset = 0;
    files[trophy_record_count + 3].name = g_lib_collection_icon_name;
    files[trophy_record_count + 3].data = icon_data;
    files[trophy_record_count + 3].size = LIB_COLLECTION_ICON_SIZE;
    files[trophy_record_count + 3].offset = 0;
    files[trophy_record_count + 4].name = g_lib_icon_sys_name;
    files[trophy_record_count + 4].data = icon_sys;
    files[trophy_record_count + 4].size = LIB_ICON_SYS_SIZE;
    files[trophy_record_count + 4].offset = 0;
    request.directory = directory;
    request.file_count = trophy_record_count + 5;
    request.unk08 = 0;
    request.files = files;
    transfer_step = 0;
    return 1;
}

/** One encoded trophy record. */
struct LibTrophyRecordBuffer
{
    u8 bytes[LIB_TROPHY_RECORD_SIZE];
};

/**
 * @brief Build a fresh battle collection: free the old buffers, fill a new file with the trophy key and 300 copies
 * of an empty trophy record, and point the file request at a blank icon.sys, the file, the collection icon and the
 * real icon.sys.
 * @return One, or zero without a memory card or when the allocation fails.
 */
s32 LibSystemSaveTask::create_collection()
{
    if (!card)
    {
        return 0;
    }

    card->set_open_mode(SCE_CREAT | SCE_WRONLY);
    lib_system_save_fill_icon_sys(this);

    if (new_file_data != 0)
    {
        delete_array(new_file_data);
    }

    if (file_data != 0)
    {
        delete_array(file_data);
    }

    if (!new_file_data)
    {
        new_file_data = new (0) u8[LIB_COLLECTION_FILE_SIZE];
    }

    if (!new_file_data)
    {
        return 0;
    }

    memset(new_file_data, 0, LIB_COLLECTION_FILE_SIZE);
    s32 key = settings->trophy_flags.trophy_key;
    memcpy(new_file_data, &key, sizeof(key));
    LibTrophyRecordBuffer* record = new (0) LibTrophyRecordBuffer;
    memset(record, 0, sizeof(*record));
    lib_trophy_record_encode(record);
    u8* copy = new_file_data + LIB_COLLECTION_RECORDS_OFFSET;

    for (s32 i = 0; i < LIB_TROPHY_COUNT; i++)
    {
        memcpy(copy, record, sizeof(*record));
        copy += sizeof(*record);
    }

    delete record;
    files[0].name = g_lib_icon_sys_name;
    files[0].data = blank_icon_sys;
    files[0].size = LIB_ICON_SYS_SIZE;
    files[0].offset = 0;
    files[1].name = directory;
    files[1].data = new_file_data;
    files[1].size = LIB_COLLECTION_FILE_SIZE;
    files[1].offset = 0;
    files[2].name = g_lib_collection_icon_name;
    files[2].data = icon_data;
    files[2].size = LIB_COLLECTION_ICON_SIZE;
    files[2].offset = 0;
    files[3].name = g_lib_icon_sys_name;
    files[3].data = icon_sys;
    files[3].size = LIB_ICON_SYS_SIZE;
    files[3].offset = 0;
    request.directory = directory;
    request.file_count = 4;
    request.unk08 = 0;
    request.files = files;
    transfer_step = 0;
    return 1;
}

/**
 * @brief Fill the icon.sys buffer: header, background, lights, the battle trophies title and the collection icon file
 *        for all three views.
 * @param object Card task.
 * @return One.
 */
s32 lib_system_save_fill_icon_sys(LibSystemSaveTask* object)
{
    if (object->icon_sys)
    {
        memset(object->icon_sys, 0, LIB_ICON_SYS_SIZE);
    }

    object->icon_sys->magic[0] = 'P';
    object->icon_sys->magic[1] = 'S';
    object->icon_sys->magic[2] = '2';
    object->icon_sys->magic[3] = 'D';
    char title[sizeof(object->icon_sys->title)];
    char unused[sizeof(object->icon_sys->title)];
    memset(title, 0, sizeof(title));
    memset(unused, 0, sizeof(unused));
    strcpy(title, g_lib_icon_title_game);
    strcat(title, g_lib_collection_icon_title);
    strcpy(object->icon_sys->title, title);
    object->icon_sys->title_line_offset = 10;
    object->icon_sys->background_alpha = 0x40;
    memcpy(object->icon_sys->background_colors, g_lib_icon_sys_background_colors, sizeof(object->icon_sys->background_colors));
    memcpy(object->icon_sys->light_directions, g_lib_icon_sys_light_directions, sizeof(object->icon_sys->light_directions));
    memcpy(object->icon_sys->light_colors, g_lib_icon_sys_light_colors, sizeof(object->icon_sys->light_colors));
    memcpy(object->icon_sys->ambient_color, g_lib_icon_sys_ambient_color, sizeof(object->icon_sys->ambient_color));
    memcpy(object->icon_sys->list_icon, g_lib_collection_icon_name, strlen(g_lib_collection_icon_name));
    memcpy(object->icon_sys->copy_icon, g_lib_collection_icon_name, strlen(g_lib_collection_icon_name));
    memcpy(object->icon_sys->delete_icon, g_lib_collection_icon_name, strlen(g_lib_collection_icon_name));
    return 1;
}

/**
 * @brief Get the card task's outcome, clearing the overwrite permission.
 * @param object Card task.
 * @return Outcome of the last operation: positive on success, negative for an error, -1 while none finished.
 */
s16 lib_system_save_take_outcome(void* object)
{
    LibSystemSaveTask* receiver = static_cast<LibSystemSaveTask*>(object);
    receiver->overwrite_allowed = 0;
    return receiver->outcome;
}

/**
 * @brief Set whether a battle collection that fails the check may be overwritten even without free space.
 * @param object Card task.
 * @param value Flag.
 */
void lib_system_save_set_overwrite_allowed(void* object, u8 value)
{
    LibSystemSaveTask* receiver = static_cast<LibSystemSaveTask*>(object);
    receiver->overwrite_allowed = value;
}

/**
 * @brief Set whether a battle collection that fails the check is refused (outcome -16) instead of overwritten.
 * @param object Card task.
 * @param value Flag.
 */
void lib_system_save_set_overwrite_refused(void* object, u8 value)
{
    LibSystemSaveTask* receiver = static_cast<LibSystemSaveTask*>(object);
    receiver->overwrite_refused = value;
}

/** Directory name the save data lives in. */
extern const char g_lib_save_directory_prefix[];

/** Suffix appended to the directory name. */
extern const char g_lib_collection_directory_suffix[];

/** Suffix appended to the directory name for the save check. */
extern const char g_lib_system_directory_suffix[];

/**
 * @brief Join two strings into a buffer when they fit, leaving the buffer alone otherwise.
 * @param buffer Destination.
 * @param size Size of the destination.
 * @param first First string, or null to do nothing.
 * @param second String appended to the first, or null.
 */
static inline void lib_join_name(char* buffer, u32 size, const char* first, const char* second)
{
    if (first != 0 && strlen(first) + strlen(second) + 1 <= size)
    {
        memset(buffer, 0, size);
        strcpy(buffer, first);

        if (second != 0)
        {
            strcat(buffer, second);
        }
    }
}

/**
 * @brief Run the next step of the file request's read: start it, then poll for its result.
 * @param object Card task.
 * @return One once the read has finished, zero while it runs, -1 without a card or between steps.
 */
static inline s16 lib_system_save_read(LibSystemSaveTask* object)
{
    s16 status = -1;

    if (object->card)
    {
        switch (object->transfer_step)
        {
        case 0:
            status = object->card->start_read(object->slot, &object->request);

            if (status == 0)
            {
                object->transfer_step++;
            }

            break;
        case 1:
            status = object->card->get_result(object->slot, &object->result);

            if (status != 0 && status == 1)
            {
                object->transfer_step = -1;
            }

            break;
        }
    }

    return status;
}

/**
 * @brief Build the system file and point the file request at writing it, when there's a card.
 * @param object Card task.
 * @return Whether the request was set up.
 */
static inline bool lib_system_save_prepare_write(LibSystemSaveTask* object)
{
    if (!object->card)
    {
        return false;
    }

    object->build_system_file();
    object->files[0].name = object->directory;
    object->files[0].data = object->system_data;
    object->files[0].size = object->system_data_size;
    object->files[0].offset = 0;
    object->request.directory = object->directory;
    object->request.file_count = 1;
    object->request.unk08 = 0;
    object->request.files = object->files;
    object->transfer_step = 0;
    return true;
}

/** @brief Run the card operation the task was started with, one step per update. */
void LibSystemSaveTask::update()
{
    if (settings && card && card->ready && slot != -1)
    {
        s32 state = card_type;

        if (finished != 1)
        {
            state = (s16)card->slots[slot].card_type;

            if (card_type != state)
            {
                card_type = state;
                step = LIB_SYSTEM_SAVE_PROBE;
                return;
            }
        }

        switch ((u16)step)
        {
        case LIB_SYSTEM_SAVE_IDLE:
            break;
        case LIB_SYSTEM_SAVE_PROBE:
            if (state != LIB_MEMORY_CARD_TYPE_PS2)
            {
                lib_system_save_finish(this, -10);
                break;
            }

            // TODO: Casting the s16 slot index is what makes the reused index sign-extend; find the original form.
            formatted = card->slots[(s16)slot].formatted;

            if (formatted == 0)
            {
                if (operation == 0xE)
                {
                    transfer_step = 0;
                    step = LIB_SYSTEM_SAVE_FORMAT;
                    break;
                }

                lib_system_save_finish(this, -2);
                break;
            }

            free_space = card->slots[slot].free_space;
            step = LIB_SYSTEM_SAVE_LIST;
            existing_count = 0;
            break;
        case LIB_SYSTEM_SAVE_LIST:
            if (system_mode == 1)
            {
                lib_join_name(directory, sizeof(directory), g_lib_save_directory_prefix, g_lib_system_directory_suffix);
            }

            if ((s16)card->start_list_directory(slot, directory, 0, 1, reinterpret_cast<u8*>(entry)) != -1)
            {
                step = LIB_SYSTEM_SAVE_CHECK_LIST;
            }

            break;
        case LIB_SYSTEM_SAVE_CHECK_LIST:
        {
            s16 status = card->get_result(slot, &result);

            if (status == 0)
            {
                break;
            }

            if (status != 1)
            {
                break;
            }

            if (system_mode == 0)
            {
                if (result >= 0)
                {
                    existing_count = result;

                    if (operation == 6)
                    {
                        if (result == 0)
                        {
                            if (!write_pass)
                            {
                                if (free_space < LIB_COLLECTION_FREE_SPACE)
                                {
                                    lib_system_save_finish(this, -3);
                                    break;
                                }

                                lib_system_save_finish(this, 1);
                                break;
                            }

                            create_collection();
                            step = LIB_SYSTEM_SAVE_CREATE_COLLECTION;
                            break;
                        }

                        if (!write_pass)
                        {
                            lib_system_save_request_header(this);
                            card->reset_read_sizes();
                            card->record_next_read_size(1);
                            step = LIB_SYSTEM_SAVE_CHECK_COLLECTION;
                            break;
                        }

                        step = LIB_SYSTEM_SAVE_WRITE_COLLECTION;
                        break;
                    }

                    if (operation == 0xA)
                    {
                        if (result == 0)
                        {
                            s32 count = 0;

                            for (s32 i = 0; i < LIB_TROPHY_COUNT; i++)
                            {
                                if ((settings->trophy_flags.flags.bytes[(u32)i >> 3] >> (i & 7)) & 1)
                                {
                                    count++;
                                }

                                if (count > 2)
                                {
                                    lib_system_save_finish(this, -11);
                                    return;
                                }
                            }

                            if (!write_pass)
                            {
                                lib_system_save_finish(this, 1);
                                break;
                            }

                            create_collection();
                            step = LIB_SYSTEM_SAVE_CREATE_COLLECTION;
                            break;
                        }

                        if (!write_pass)
                        {
                            lib_system_save_finish(this, 2);
                            break;
                        }

                        step = LIB_SYSTEM_SAVE_WRITE_COLLECTION;
                        break;
                    }

                    if (operation == 0xC)
                    {
                        if (result == 0)
                        {
                            lib_system_save_finish(this, -12);
                            break;
                        }

                        if (!write_pass)
                        {
                            lib_system_save_request_header(this);
                            step = LIB_SYSTEM_SAVE_READ_HEADER;
                            break;
                        }

                        lib_system_save_request_collection(this);
                        step = LIB_SYSTEM_SAVE_READ_COLLECTION;
                        break;
                    }

                    if (operation == 8)
                    {
                        if (!formatted_slots[slot])
                        {
                            if (!write_pass)
                            {
                                lib_system_save_finish(this, 1);
                                break;
                            }

                            create_collection();
                            step = LIB_SYSTEM_SAVE_CREATE_COLLECTION;
                            break;
                        }

                        create_collection();
                        step = LIB_SYSTEM_SAVE_CREATE_COLLECTION;
                    }

                    break;
                }

                if (free_space < LIB_COLLECTION_FREE_SPACE)
                {
                    lib_system_save_finish(this, -3);
                }
                else if (result == -2)
                {
                    lib_system_save_finish(this, -3);
                }
                else if (result == -4)
                {
                    lib_system_save_finish(this, -4);
                }
                else if (result == -5)
                {
                    lib_system_save_finish(this, -5);
                }
                else
                {
                    lib_system_save_finish(this, -10);
                }

                break;
            }

            if (system_mode != 1)
            {
                break;
            }

            if (result >= 0)
            {
                if (result == 0)
                {
                    lib_system_save_finish(this, 1);
                    break;
                }

                if (reuse_crcs)
                {
                    step = LIB_SYSTEM_SAVE_WRITE_SYSTEM_FILE;
                    break;
                }

                if ((u8)lib_system_save_request_system_file(this))
                {
                    step = LIB_SYSTEM_SAVE_READ_SYSTEM_FILE;
                    break;
                }

                lib_system_save_finish(this, -10);
                break;
            }

            if (result == -2)
            {
                lib_system_save_finish(this, -3);
            }
            else if (result == -4)
            {
                lib_system_save_finish(this, -4);
            }
            else if (result == -5)
            {
                lib_system_save_finish(this, -5);
            }
            else
            {
                lib_system_save_finish(this, -10);
            }

            break;
        }
        case LIB_SYSTEM_SAVE_CREATE_COLLECTION:
        {
            s16 status = write_protected_collection();

            if (status != 1)
            {
                break;
            }

            if (result >= 0)
            {
                set_trophy_flags_valid(this, true);
                step = LIB_SYSTEM_SAVE_WRITE_COLLECTION;
            }
            else
            {
                lib_system_save_finish(this, result);
            }

            break;
        }
        case LIB_SYSTEM_SAVE_WRITE_COLLECTION:
            lib_system_save_request_header(this);
            step = LIB_SYSTEM_SAVE_READ_HEADER_FOR_WRITE;
        case LIB_SYSTEM_SAVE_READ_HEADER_FOR_WRITE:
            if (lib_system_save_read(this) == 1)
            {
                if ((u8)request_collection_write())
                {
                    step = LIB_SYSTEM_SAVE_WRITING_COLLECTION;
                }
                else
                {
                    lib_system_save_finish(this, -13);
                }
            }

            break;
        case LIB_SYSTEM_SAVE_READ_HEADER:
            if (lib_system_save_read(this) == 1)
            {
                if (*reinterpret_cast<s32*>(header_block) == 0)
                {
                    lib_system_save_finish(this, -13);
                }
                else
                {
                    lib_system_save_finish(this, 3);
                }
            }

            break;
        case LIB_SYSTEM_SAVE_FORMAT:
        {
            s16 status = -1;

            if (card)
            {
                switch (transfer_step)
                {
                case 0:
                    status = card->start_format(slot);

                    if (status == 0)
                    {
                        transfer_step++;
                    }

                    break;
                case 1:
                    status = card->get_result(slot, &result);

                    if (status != 0 && status == 1)
                    {
                        transfer_step = -1;
                    }

                    break;
                }
            }

            if (status == 1)
            {
                if (result == 0)
                {
                    formatted_slots[slot] = 1;
                }

                lib_system_save_finish(this, result);
            }

            break;
        }
        case LIB_SYSTEM_SAVE_WRITING_COLLECTION:
            if (write_protected_collection() == 1)
            {
                lib_system_save_finish(this, result);
            }

            break;
        case LIB_SYSTEM_SAVE_REREAD_COLLECTION:
            if (lib_system_save_read(this) == 1)
            {
                if (result == -200)
                {
                    lib_system_save_request_collection(this);
                    step = LIB_SYSTEM_SAVE_REREAD_COLLECTION;
                }
                else
                {
                    lib_system_save_finish(this, result);
                }
            }

            break;
        case LIB_SYSTEM_SAVE_READ_COLLECTION:
            if (lib_system_save_read(this) != 1)
            {
                break;
            }

            // TODO: These two return where the others break; that keeps their exit branches unchained.
            if (result < -10)
            {
                lib_system_save_finish(this, -10);
                set_trophy_flags_valid(this, false);
                return;
            }

            if (result == -4)
            {
                lib_system_save_finish(this, -14);
                set_trophy_flags_valid(this, false);
                return;
            }

            if (result == -200)
            {
                lib_system_save_request_collection(this);
                step = LIB_SYSTEM_SAVE_READ_COLLECTION;
                break;
            }

            if ((u8)load_trophy_flags() == 1)
            {
                lib_system_save_finish(this, result);
                break;
            }

            lib_system_save_finish(this, -14);
            set_trophy_flags_valid(this, false);
            break;
        case LIB_SYSTEM_SAVE_WRITE_SYSTEM_FILE:
            if (lib_system_save_prepare_write(this) == false)
            {
                lib_system_save_finish(this, -1);
                break;
            }

            step = LIB_SYSTEM_SAVE_WRITING_SYSTEM_FILE;
        case LIB_SYSTEM_SAVE_WRITING_SYSTEM_FILE:
        {
            s16 status = -1;

            if (card)
            {
                switch (transfer_step)
                {
                case 0:
                    status = card->start_write(slot, &request);

                    if (status == 0)
                    {
                        transfer_step++;
                    }

                    break;
                case 1:
                    status = card->get_result(slot, &result);

                    if (status != 0 && status == 1)
                    {
                        transfer_step = -1;
                    }

                    break;
                }
            }

            if (status == 1)
            {
                lib_system_save_finish(this, result);
            }

            break;
        }
        case LIB_SYSTEM_SAVE_READ_SYSTEM_FILE:
            if (lib_system_save_read(this) == 1)
            {
                if (result == -200)
                {
                    step = LIB_SYSTEM_SAVE_REREAD_COLLECTION;
                }
                else if (result >= 0)
                {
                    if ((u8)check_system_file())
                    {
                        lib_system_save_finish(this, 4);
                    }
                    else
                    {
                        lib_system_save_finish(this, -13);
                    }
                }
                else
                {
                    lib_system_save_finish(this, result);
                }
            }

            break;
        case LIB_SYSTEM_SAVE_CHECK_COLLECTION:
        {
            if (read_collection_check() != 1)
            {
                break;
            }

            if (result < -10)
            {
                lib_system_save_finish(this, -10);
                break;
            }

            bool failed = false;

            if (result < 0 && result >= -10)
            {
                failed = true;
            }

            s32 first = card->get_read_size(1);
            s32 second = card->get_read_size(2);

            if (first != LIB_COLLECTION_HEADER_BLOCK_SIZE)
            {
                failed = true;
            }

            if (second != LIB_ICON_SYS_SIZE)
            {
                failed = true;
            }
            else
            {
                if (!(entry->attributes & LIB_CARD_ATTRIBUTE_COPY_PROTECTED))
                {
                    failed = true;
                }

                if (failed == false && reinterpret_cast<u8*>(icon_sys)[0] != 'P')
                {
                    failed = true;
                }

                if (failed == false && reinterpret_cast<u8*>(icon_sys)[1] != 'S')
                {
                    failed = true;
                }

                if (failed == false && reinterpret_cast<u8*>(icon_sys)[2] != '2')
                {
                    failed = true;
                }

                if (failed == false && reinterpret_cast<u8*>(icon_sys)[3] != 'D')
                {
                    failed = true;
                }

                if (failed == false)
                {
                    u8* data = header_block;

                    if (*reinterpret_cast<s32*>(data) == 0)
                    {
                        failed = true;
                    }
                    else
                    {
                        LibTrophyFlags check;
                        check.flags.resize(LIB_TROPHY_COUNT);
                        check.flags.clear();
                        u8 bits[(LIB_TROPHY_COUNT + 7) / 8];

                        for (s32 i = 0; i < (s32)sizeof(bits); i++)
                        {
                            bits[i] = 0;
                        }

                        for (s32 i = 0; i < (s32)sizeof(bits); i++)
                        {
                            bits[i] = flags_block[i];
                        }

                        for (s32 i = 0; i < LIB_TROPHY_COUNT; i++)
                        {
                            u32 byte = (u32)i >> 3;
                            u32 bit = i & 7;

                            if (bits[i / 8] & (1 << (i % 8)))
                            {
                                check.flags.bytes[byte] |= 1LL << bit;
                            }
                            else
                            {
                                check.flags.bytes[byte] &= ~(1LL << bit);
                            }
                        }

                        check.trophy_key = *reinterpret_cast<s32*>(data);
                        // TODO: &check.checksum_seed gets reused for the seed read; find the original form.
                        memcpy(reinterpret_cast<u8*>(&check) + 0x18, &flags_block[sizeof(bits)], 8);

                        if (!lib_trophy_flags_checksum_holds(&check))
                        {
                            failed = true;
                        }
                    }
                }
            }

            if (failed == false)
            {
                lib_system_save_finish(this, 2);
                break;
            }

            if ((s32)existing_count <= 0)
            {
                if (free_space < LIB_COLLECTION_FREE_SPACE)
                {
                    lib_system_save_finish(this, -3);
                }
                else
                {
                    lib_system_save_finish(this, 4);
                }

                break;
            }

            if (overwrite_refused == 1)
            {
                lib_system_save_finish(this, -16);
                break;
            }

            if (free_space < LIB_COLLECTION_FREE_SPACE)
            {
                if (overwrite_allowed)
                {
                    lib_system_save_finish(this, 4);
                }
                else
                {
                    lib_system_save_finish(this, -3);
                }

                break;
            }

            // TODO: Returning here instead of breaking keeps the last branch to the exit.
            lib_system_save_finish(this, 4);
            return;
        }
        }
    }
}

/**
 * @brief Advance the battle collection check's reads: read the header blocks, then icon.sys (recording both read
 *        sizes), then wait for it; a failed read ends the transfer steps.
 * @return The last card call's result, or -1 without a card.
 */
s16 LibSystemSaveTask::read_collection_check()
{
    s16 result = -1;

    if (card != 0)
    {
        switch (transfer_step)
        {
        case 0:
            result = card->start_read(slot, &request);

            if (result == 0)
            {
                transfer_step++;
            }

            break;
        case 1:
            result = card->get_result(slot, &this->result);

            if (result != 0 && result == 1)
            {
                if (this->result >= 0)
                {
                    if (icon_sys)
                    {
                        memset(icon_sys, 0, sizeof(LibIconSys));
                    }

                    card->record_next_read_size(2);
                    files[0].name = g_lib_icon_sys_name;
                    files[0].data = icon_sys;
                    files[0].size = sizeof(LibIconSys);
                    files[0].offset = 0;
                    request.directory = directory;
                    request.file_count = 1;
                    request.unk08 = 0;
                    request.files = files;
                    result = card->start_read(slot, &request);

                    if (result == 0)
                    {
                        transfer_step++;
                    }
                }
                else
                {
                    transfer_step = -1;
                }
            }

            break;
        case 2:
            result = card->get_result(slot, &this->result);

            if (result != 0 && result == 1)
            {
                transfer_step = -1;
            }

            break;
        }

    }

    return result;
}

/**
 * @brief Advance the battle collection write: write the request's files, wait, list the directory's entry, wait,
 *        mark the entry copy-protected and set it back, wait.
 * @return The last card call's result, or -1 without a card.
 */
s16 LibSystemSaveTask::write_protected_collection()
{
    s16 result = -1;

    if (card != 0)
    {
        switch (transfer_step)
        {
        case 0:
            result = card->start_write(slot, &request);

            if (result == 0)
            {
                transfer_step++;
            }

            break;
        case 1:
            result = card->get_result(slot, &this->result);

            if (result != 0 && result == 1 && result >= 0)
            {
                result = -1;
                transfer_step++;
            }

            break;
        case 2:
            result = card->start_list_directory(slot, directory, 0, 1, reinterpret_cast<u8*>(entry));

            if (result != -1)
            {
                transfer_step++;
            }

            break;
        case 3:
            result = card->get_result(slot, &this->result);

            if (result != 0 && result == 1 && result >= 0)
            {
                result = -1;
                transfer_step++;
            }

            break;
        case 4:
            entry->attributes |= LIB_CARD_ATTRIBUTE_COPY_PROTECTED;
            result = card->start_set_file_info(slot, directory, LIB_CARD_FILE_INFO_ATTRIBUTES, reinterpret_cast<u8*>(entry));

            if (result != -1)
            {
                transfer_step++;
            }

            break;
        case 5:
            result = card->get_result(slot, &this->result);

            if (result != 0 && result == 1)
            {
                transfer_step++;
            }

            break;
        }
    }

    return result;
}

/** Lib's main update list. */
extern LibUpdateList* g_update_list;

/**
 * @brief Create the memory card object with both slots open, the icon.sys buffers and the 300 save flags.
 * @param mode 1 to work on the system file, 0 on the battle collection.
 * @return One, or zero when an allocation failed.
 */
s32 LibSystemSaveTask::setup_card(u8 mode)
{
    card = new (0) LibMemoryCard;

    if (card == 0)
    {
        return 0;
    }

    card->init(g_update_list);
    card->open_slot(0, 0, 0);
    card->open_slot(1, 1, 0);
    step = LIB_SYSTEM_SAVE_IDLE;
    icon_sys = new (0) LibIconSys;

    if (icon_sys == 0)
    {
        return 0;
    }

    if (icon_sys)
    {
        memset(icon_sys, 0, sizeof(LibIconSys));
    }

    flags.resize(LIB_TROPHY_COUNT);
    flags.clear();
    system_mode = mode;
    blank_icon_sys = new (0) LibIconSys;

    if (blank_icon_sys == 0)
    {
        return 0;
    }

    memset(blank_icon_sys, 0, sizeof(LibIconSys));
    return 1;
}

/**
 * @brief Free a block and clear the pointer to it, when there is one.
 * @param block Pointer to the block.
 */
static inline void lib_delete_block(u8*& block)
{
    if (block)
    {
        delete block;
        block = 0;
    }
}

/**
 * @brief Free an icon buffer and clear the pointer to it, when there is one.
 * @param block Pointer to the buffer.
 */
static inline void lib_delete_block(LibIconSys*& block)
{
    if (block)
    {
        delete block;
        block = 0;
    }
}

/**
 * @brief Free an array and clear the pointer to it, when there is one.
 * @param block Pointer to the array.
 */
static inline void lib_delete_array(u8*& block)
{
    if (block)
    {
        delete[] block;
        block = 0;
    }
}

/** @brief Free the buffers and the memory card object, then queue this object for release. */
void LibSystemSaveTask::destroy()
{
    trophy_records.clear_values();

    if (packed_flags)
    {
        lib_delete_block(packed_flags);
    }

    if (icon_sys)
    {
        lib_delete_block(icon_sys);
    }

    if (new_file_data)
    {
        lib_delete_array(new_file_data);
    }

    if (file_data)
    {
        lib_delete_array(file_data);
    }

    if (card)
    {
        lib_object_detach_owner(card);
        card->destroy();
    }

    if (system_data)
    {
        lib_delete_array(system_data);
    }

    if (loaded_icon)
    {
        lib_delete_array(loaded_icon);
    }

    if (blank_icon_sys)
    {
        lib_delete_block(blank_icon_sys);
    }

    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Free the flag storage and the value list, then detach. */
LibSystemSaveTask::~LibSystemSaveTask()
{
}

LibSystemSaveTask::LibSystemSaveTask()
{
    card = 0;
    step = LIB_SYSTEM_SAVE_IDLE;
    slot = -1;
    card_type = -1;
    outcome = -1;
    finished = -1;
    operation = 0;
    result = -1;
    icon_sys = 0;
    new_file_data = 0;
    file_data = 0;
    transfer_step = -1;
    trophy_record_count = 0;
    icon_data = 0;
    settings = 0;
    settings = reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS));

    for (s32 i = 0; i < 37; i++)
    {
        files[i].name = 0;
        files[i].data = 0;
        files[i].size = 0;
        files[i].offset = 0;
    }

    request.directory = 0;
    request.file_count = 0;
    request.unk08 = 0;
    request.files = 0;
    trophy_record_count = 0;

    for (s32 i = 0; i < 0x20; i++)
    {
        trophy_ids[i] = -1;
    }

    memset(entry_buffer, 0, sizeof(entry_buffer));
    entry = reinterpret_cast<LibCardDirectoryEntry*>((reinterpret_cast<u32>(entry_buffer) + 0x3F) & ~0x3F);
    lib_join_name(directory, sizeof(directory), g_lib_save_directory_prefix, g_lib_collection_directory_suffix);
    write_pass = 0;
    packed_flags = 0;
    packed_flags_size = 0;
    system_mode = 0;
    unk90c[0] = 0;
    unk90c[1] = 0;
    system_data = 0;
    system_data_size = 0;
    reuse_crcs = 0;
    header_size = 0x40;
    options_size = 0x18;
    loaded_icon_size = LIB_SYSTEM_ICON_SIZE;
    system_data_size = header_size + options_size;
    loaded_icon = 0;
    loaded_icon_sys_crc = 0;
    loaded_icon_crc = 0;
    icon_sys_ready = 0;
    unk8cc = 0;

    for (s32 i = 0; i < LIB_COLLECTION_HEADER_BLOCK_SIZE; i++)
    {
        header_block[i] = 0;
    }

    formatted_slots[0] = 0;
    formatted_slots[1] = 0;
    existing_count = 0;
    overwrite_allowed = 0;
    blank_icon_sys = 0;
    overwrite_refused = 0;

    for (s32 i = 0; i < sizeof(flags_block); i++)
    {
        flags_block[i] = 0;
    }
}

/** @brief Allocate the head node and start empty. */
LibTrophyRecordList::LibTrophyRecordList()
{
    head = new (0) LibValueNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

/** @brief Delete every node, then the head node. */
LibTrophyRecordList::~LibTrophyRecordList()
{
    clear_values();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Append a value at the tail of a list.
 * @param value Value to append.
 */
void LibValueList::append_value(void* value)
{
    LibValueNode* node = new (0) LibValueNode;

    if (node != 0)
    {
        LibValueNode* tail;
        node->value = value;
        node->next = 0;
        tail = head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        count++;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void LibValueList::clear_values()
{
    LibValueNode* node = head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        LibValueNode* next = node->next;
        delete node;
        node = next;
    }

    head->next = 0;
    count = 0;
}

/**
 * @brief Get the node a number of links past a value list's first node.
 * @param object Value list.
 * @param count Number of links to follow.
 * @return The node reached, or null when the list ends first.
 */
void* lib_value_list_node_at(void* object, s32 count)
{
    void* node;
    s32 traversed;
    node = *(void**)(*(u8**)object + 4);
    traversed = 0;

    while (traversed < count)
    {
        if (node == 0)
        {
            return 0;
        }

        node = *(void**)((u8*)node + 4);
        traversed += 1;
    }

    return node;
}

// TODO: the compiler emits its out-of-line copies of inline destructors with whatever inline depth is set here at
// the end of the file. The list aggregate's copies (LibAggregateContainer, LibWidgetAggregate) only match at depth one.
#pragma inline_depth(1)
