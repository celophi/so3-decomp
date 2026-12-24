#ifndef SO3_OVERLAYS_1067_00_SAVE_DATA_H
#define SO3_OVERLAYS_1067_00_SAVE_DATA_H

#include "types.h"
#include "overlays/lib/memory_card.h"
#include "overlays/lib/save_data.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "overlays/1067-00/menu_controller.h"

class FieldSaveData;
class FieldSaveLoadTask;
struct FieldSaveHeader;
struct FieldRuntimeValues;
struct FieldVec4A;

/**
 * @brief Count the save headers read from the card.
 * @param object Save state.
 * @return Number of headers in the header list.
 */
u16 get_header_count(const FieldSaveData* object);

/**
 * @brief Set the object that owns the save state (the card menu); loading reads the menu's record-only flag (its byte
 *        at 0x50) to decide whether a higher colour unlock level is kept.
 * @param object Save state.
 * @param owner Owner, ignored when null.
 * @return One if stored, or zero when owner is null.
 */
s32 set_owner(FieldSaveData* object, void* owner);

/**
 * @brief Report whether the trophy file request has been set up.
 * @param object Save state.
 * @return Nonzero once request_trophy_file set up the request.
 */
u8 is_trophy_requested(const FieldSaveData* object);

/**
 * @brief Set the number of the save to write, shown in the icon title and the save directory name.
 * @param object Save state.
 * @param save_number Save number.
 * @param kind Kind of save the card menu writes.
 */
void set_save_number(FieldSaveData* object, s16 save_number, u8 kind);

/**
 * @brief Set how many saves the card directory listing holds; the SAVE_MAX_FILES clamp is overwritten right away.
 * @param object Save state.
 * @param count Number of listed saves.
 */
void set_directory_count(FieldSaveData* object, s16 count);

/**
 * @brief Select a save of the card directory listing to load.
 * @param object Save state.
 * @param index Index of the save in the listing; the listed count itself is accepted too.
 * @return One if selected, or zero if outside the range.
 */
s32 select_within_limit(FieldSaveData* object, s16 index);

/**
 * @brief Follow count list links from the object's first node.
 * @return The node reached, or null if traversal ends early.
 */
void* counted_list_node_at(void* object, s32 count);

/**
 * @brief Report whether the menu's buffer slots, which hold the save icon, have their buffers attached.
 * @param object Unused.
 * @return Nonzero once the buffers are attached.
 */
u8 save_buffers_attached(void* object);

/**
 * @brief Delete every save header read from the card and empty the header list.
 * @param object Save state.
 */
void clear_save_headers(FieldSaveData* object);

/**
 * @brief Get the memory card request the save state has set up.
 * @param object Save state.
 * @return The request.
 */
LibCardFileRequest* get_file_request(FieldSaveData* object);

/**
 * @brief Set up the request that reads the selected save's header and data.
 * @param object Save state.
 * @return Nonzero when the transfer can start.
 */
u8 request_selected_save(FieldSaveData* object);

/**
 * @brief Get a save header from the header list.
 * @param object Save state.
 * @param index Zero-based header index.
 * @return The header, or null when the index is negative or past the count.
 */
FieldSaveHeader* get_save_header(FieldSaveData* object, s16 index);

/**
 * @brief Set up a one-file request that reads a listed save's header into the file header.
 * @param object Save state.
 * @param index Index of the save in the card directory listing.
 * @return 1 once set up, 0 when the index is out of range.
 */
u8 request_save_header(FieldSaveData* object, s16 index);

/**
 * @brief Check a save header's signature and CRC.
 * @param object Save state (unused).
 * @param record Header to check.
 * @return Whether both hold.
 */
bool is_header_valid(FieldSaveData* object, FieldSaveHeader* record);

/**
 * @brief Append a save header to the header list.
 * @param object Save state.
 * @param header Header to append.
 */
void append_save_header(FieldSaveData* object, FieldSaveHeader* header);

/**
 * @brief Add a save header to the header list, replacing the last one with the same save number.
 * @param object Save state.
 * @param entry Header to add.
 */
void add_save_header(FieldSaveData* object, FieldSaveHeader* entry);

/**
 * @brief Load the decoded save data: the sealed record alone when only that was saved, otherwise the system settings,
 * character records, party data, resident entries and loader positions, keeping the higher colour unlock level.
 * @param object Save state.
 * @return One when the data was loaded, zero when it failed to decode.
 */
u8 load_save_data(FieldSaveData* object);

/**
 * @brief Pack the save data and set up its write together with the icon file and the icon.sys copy: the pending
 * header, the data (all of it, and no save header, when a new file is created), the icon files, and the save header
 * last.
 * @param object Save state.
 * @return Always 1.
 */
u8 pack_save_with_icons(FieldSaveData* object);

/**
 * @brief Set up a one-file write of the save header under the save name.
 * @param object Save state.
 * @return Always 1.
 */
u8 request_header_write(FieldSaveData* object);

/**
 * @brief Store a name, with an optional suffix, in the object's 64-byte name buffer.
 * @param object Object owning the buffer.
 * @param name Name to copy; ignored when null or too long.
 * @param suffix Text appended after the name, or null.
 */
void set_save_name(FieldSaveData* object, const char* name, const char* suffix);

/**
 * @brief Validate the file header and mark it valid when it passes.
 * @param object Save state.
 * @return One when the header is valid, zero otherwise.
 */
u8 validate_file_header(FieldSaveData* object);

/**
 * @brief Name the save after the trophy file and set up a one-file request that reads it.
 * @param object Save state.
 * @return 1 once set up, 0 when the buffer can't be allocated.
 */
u8 request_trophy_file(FieldSaveData* object);

/**
 * @brief Copy the trophy flags read from the card into the save state's own trophy flags and check their checksum.
 * @param object Save state holding the loaded trophy file.
 * @return One when the loaded flags pass their checksum, otherwise zero.
 */
s32 check_loaded_trophies(FieldSaveData* object);

/**
 * @brief Copy the trophy flags read from the card into the system settings.
 * @param object Save state holding the loaded trophy file.
 */
void restore_trophy_flags(FieldSaveData* object);

/** List of save headers, with vtable D_15B9F8 in main data. */
class FieldSaveHeaderList : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldSaveHeaderList();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldSaveHeaderList();
};

/**
 * Listed field object that checks both memory cards for saves and can load the one matching the current game, with
 * vtable D_15B9A0 in main data.
 */
class FieldSaveLoadTask : public FieldListObject
{
public:
    /** @brief Reset the slots and state, and read the save ID from the system settings. */
    FieldSaveLoadTask();

    virtual ~FieldSaveLoadTask();

    /**
     * @brief Report the list kind this object goes in.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Delete the save data, destroy the memory card object and queue this object for release. */
    virtual void release();

    /** @brief Run the card state machine: probe the card, read every save header, then load the matching save. */
    virtual void update();

    /**
     * @brief Report whether both slots have reported.
     * @return Nonzero once finished.
     */
    u8 is_finished();

    /**
     * @brief Get a slot's result.
     * @param slot Memory card slot; no bounds check is performed.
     * @return 1 when saves were found (or loaded), -1 before the slot reported, otherwise a negative error.
     */
    s32 get_slot_result(s32 slot);

    /**
     * @brief Start over on one memory card slot.
     * @param slot Slot to use.
     */
    void select_slot(s16 slot);

    /**
     * @brief Advance the load: run the load step, start the card transfer, then wait for its result.
     * @return -1 when the load step fails, 1 once the result arrived, otherwise 0 or the transfer's start result.
     */
    s32 advance_load();

    /**
     * @brief Advance the save: pack the data, start the card write, then wait for its result.
     * @return -1 when packing fails, otherwise the write's start or result code.
     */
    s32 advance_save();

    /**
     * @brief Record a slot's result and pick the slot to use next.
     * @param slot Slot that reported.
     * @param result Slot result.
     */
    void record_slot_result(s32 slot, s16 result);

    /**
     * @brief Create the memory card object and the save data object, and set the directory pattern.
     * @param mode 1 to also load the matching save (and allocate the loaded data buffer), 0 to only look for saves.
     * @return 1 once set up, 0 when an allocation failed.
     */
    u8 create_card_objects(u8 mode);

    /**
     * @brief Report which memory card slots hold a ready card.
     * @return LIB_CARD_SLOT_1 and LIB_CARD_SLOT_2 bits for the ready slots, or zero while the card object isn't ready.
     */
    u16 get_ready_slots() const;

    LibMemoryCard* card;
    s16 step;
    s16 card_type;
    char directory_pattern[0x40];
    u8 slot_done[2];
    s16 slot_results[2];
    u8 load_mode;
    u8 unk63;
    s16 slot;
    // The older Field build (1070-00) has no loaded slot.
#ifndef SO3_FIELD_1070
    s16 loaded_slot;
#endif
    u8 finished;
#ifdef SO3_FIELD_1070
    u8 unk67;
#else
    u8 unk69[3];
#endif
    s32 retry_count;
    s32 transfer_step;
    u8 single_slot;
    u8 unk75[3];
    LibSystemSettings* settings;
    u32 save_id;
    s32 header_index;
    s32 header_count;
    FieldSaveData* save_data;
    u8 found_save;
    u8 unk8d[3];
    s32 found_save_number;
    s32 found_index;
    s32 transfer_result;
};

#define SAVE_HEADER_VALID_MARK 0x65

/** 0x80-byte save header, with CRC-32s of itself and of the data that follows it. */
struct FieldSaveHeader
{
    char signature[0x10];
    char name[0x18];
    u32 header_crc;
    u32 header_size;
    s32 body_size;
    s32 save_number;
    u32 play_seconds;
    u32 save_count;
    s32 map_index;
    u32 icon_sys_crc;
    u32 icon_crc;
    s32 valid_mark;
    s32 scramble_seed;
    u32 data_crc;
    s32 save_id;
    s32 data_size;
    u8 party_codes[LIB_CHARACTER_RECORD_COUNT];
    u8 unk68[0x14];
    u8 packed;
    u8 game_cleared;
    u8 unk7e[2];
};

/** Subtractive random generator state (same scheme as the resident one): last index used and 55 words, word 0 unused. */
struct FieldRandomTable
{
    s32 index;
    u32 table[56];
};

/**
 * Partial 0x1280-byte save state, with vtable D_15B9C0 in main data: it builds, scrambles and checks the save data
 * and its headers, keeps the headers read from the card and sets up the memory card requests. It names characters for
 * the message code through its FieldCharacterNames base.
 */
class FieldSaveData : public FieldCharacterNames, public FieldCallback
{
public:
    /** @brief Clear the buffers and state, and allocate the 300-bit trophy flags. */
    FieldSaveData();

    /** @brief Free the buffers and the list entries. */
    virtual ~FieldSaveData();

    /**
     * @brief Get a character's name from the field runtime's name table.
     * @param index One-based character slot.
     * @return Stored name.
     */
    virtual char* get_character_name(s32 index);

    /**
     * @brief Perform no work.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

    /**
     * @brief Convert ASCII text in place to full-width Shift-JIS.
     * @param text Text to convert.
     * @return Zero when the work buffer cannot be allocated.
     */
    s32 ascii_to_full_width(char* text);

    /**
     * @brief Validate the loaded header and its data's CRC, then decode the data.
     * @return Whether the decoder consumed the whole buffer.
     */
    u8 validate_and_decode();

    /**
     * @brief Validate the loaded header and the second buffer's CRC, then decode it; the buffer is freed on failure.
     * @param mode Unused.
     * @return One when the data decoded completely, zero otherwise.
     */
    u8 validate_and_decode_second(s32 mode);

    /**
     * @brief Seed the object's subtractive random sequence used to scramble the save data.
     * @param seed Seed.
     */
    void seed_random(u32 seed);

    /**
     * @brief Encode or decode the save data in place (zero-run packing plus a seeded scramble).
     * @param data Save data buffer.
     * @param length Buffer size.
     * @param encode One to encode with a new seed, zero to decode with the stored one.
     * @return Resulting byte count, or -1 when the work buffer cannot be allocated.
     */
    s32 scramble_save_data(u8* data, u32 length, u8 encode);

    /**
     * @brief Fill the icon.sys buffer before saving with the extra files.
     * @return One.
     */
    s32 fill_icon_sys();

    /**
     * @brief Write the save data that follows the header: the system settings, character records, party data, the
     * resident entries and the loader positions. When saving over a loaded game, the loaded settings and entries come
     * back first.
     * @param data Save data buffer.
     * @return Byte count written, or -1 when the work buffer cannot be allocated.
     */
    s32 write_save_body(u8* data);

    /**
     * @brief Fill the save header and write the save data after it.
     * @param data Save data buffer.
     * @return Byte count written.
     */
    s32 write_save(u8* data);

    /**
     * @brief Pack the save data and set up its write: the pending header, the data, and the save header last.
     * @return Always 1.
     */
    u8 pack_save_data();

    /**
     * @brief Find the largest save count among the listed save headers.
     */
    void find_largest_save_count();

    /**
     * @brief Look up the resident entries and game state that make up the save data.
     * @return One when every entry was found, otherwise zero.
     */
    s32 look_up_resident_entries();

    /**
     * @brief Clear the card file header.
     */
    void clear_file_header();

    u8 unk08[0x78];
    FieldSaveHeader save_header;
    FieldSaveHeader loaded_header;
    FieldSaveHeader* file_header;
    u8 unk184[0x7C];
    FieldSaveHeader pending_header;
    LibSystemSettings* settings;
    LibCharacterRecord* characters;
    LibCharacterEquipment* equipment;
    FieldRuntimeValues* runtime_values;
    struct FieldLoaderStorage* loader_storage;
    u32 resident_entry_9525090;
    void* game_state;
    u32 resident_entry_76505730;
    s32 settings_size;
    s32 data_size;
    u8* data_buffer;
    u8* write_data;
    u8* read_data;
    u8* loaded_buffer;
    u8* loaded_data;
    u8 directory_storage[0xCC0];
    u8* directory;
    LibIconSys* icon_sys;
    u8* icon_sys_copy;
    LibCardFileBuffer files[7];
    LibCardFileRequest request;
    u8 save_packed;
    u8 load_requested;
    u8 unk100a;
    char save_name[0x40];
    u8 unk104b;
    FieldSaveHeaderList headers;
    s16 selected_index;
    s16 directory_count;
    s16 unk105c;
    s16 save_number;
    u8 save_kind;
    u8 unk1061[3];
    u32 written_save_number;
    u32 save_count;
    u8 unk106c[4];
    s32 loaded_map_index;
    u8 unk1074[0xC];
    FieldVec4A loaded_position;
    float loaded_camera_angle;
    float loaded_heading;
    s32 loaded_map_flags;
    u8 unk109c[4];
    u8 unk10a0;
    u8* unk10a4;
    u8 unk10a8[0x18];
    u8 unk10c0[0x40];
    u32 unk1100;
    u32 unk1104;
    u32 unk1108;
    u32 unk110c;
    u32 unk1110;
    u8 unk1114;
    u8* unk1118;
    u8* unk111c;
    void* icon_data;
    s32 icon_size;
    FieldRandomTable random;
    s32 scramble_seed;
    u8 header_requested;
    u32 unk1214;
    u8 unk1218;
    u8 unk1219[5];
    u8 trophy_requested;
    u8* trophy_data;
    LibTrophyFlags trophy_flags;
    u8 create_file;
    u32 load_size;
    u8 restore_loaded;
    u8 record_only;
    s32 written_size;
#ifndef SO3_FIELD_1070
    void* owner;
#endif
    u8 bit_masks[8];
    u8 unk1260[0x20];
};

/**
 * @brief Clear the file list and the memory card request.
 * @param object Object to clear.
 */
static inline void field_save_clear_files(FieldSaveData* object)
{
    object->files[0].name = 0;
    object->files[0].data = 0;
    object->files[0].size = 0;
    object->files[0].offset = 0;
    object->files[1].name = 0;
    object->files[1].data = 0;
    object->files[1].size = 0;
    object->files[1].offset = 0;
    object->files[2].name = 0;
    object->files[2].data = 0;
    object->files[2].size = 0;
    object->files[2].offset = 0;
    object->files[3].name = 0;
    object->files[3].data = 0;
    object->files[3].size = 0;
    object->files[3].offset = 0;
    object->files[4].name = 0;
    object->files[4].data = 0;
    object->files[4].size = 0;
    object->files[4].offset = 0;
    object->files[5].name = 0;
    object->files[5].data = 0;
    object->files[5].size = 0;
    object->files[5].offset = 0;
    object->files[6].name = 0;
    object->files[6].data = 0;
    object->files[6].size = 0;
    object->files[6].offset = 0;
    object->request.directory = 0;
    object->request.file_count = 0;
    object->request.unk08 = 0;
    object->request.files = 0;
}

/**
 * @brief Store a name, with an optional suffix, in the object's 64-byte name buffer.
 * @param object Object owning the buffer.
 * @param name Name to copy; ignored when null or too long.
 * @param suffix Text appended after the name, or null.
 */
static inline void field_save_set_name(FieldSaveData* object, const char* name, const char* suffix)
{
    if (strlen(name) + 1 <= sizeof(object->save_name) && name)
    {
        memset(object->save_name, 0, sizeof(object->save_name));
        strcpy(object->save_name, name);

        if (suffix)
        {
            strcat(object->save_name, suffix);
        }
    }
}

/**
 * @brief Compute a CRC-32 (polynomial 0x04C11DB7, most significant bit first).
 * @param data Bytes.
 * @param size Byte count.
 * @return The CRC.
 */
static inline u32 save_crc32(const u8* data, s32 size)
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

#endif
