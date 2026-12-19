#include "include_asm.h"
#include "overlays/1067-00/save_data.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/system_settings.h"
#include "main/utility.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/release_queue.h"
#include "main/resident_data.h"
#include "main/input.h"
#include "overlays/1067-00/field_duration.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_0013CA60.h"

extern const char g_save_directory_prefix[];
extern u8 g_save_signature[];
extern const char g_save_directory_wildcard[];
extern char g_save_directory_name[];
extern const char g_trophy_file_suffix[];
extern const char g_icon_sys_title[];
extern const char g_icon_sys_number_format[];
extern const char g_icon_sys_time_format[];
extern const char g_icon_sys_area_names[][36];
extern const s32 g_icon_sys_background_colors[4][4];
extern const float g_icon_sys_light_directions[3][4];
extern const float g_icon_sys_light_colors[3][4];
extern const float g_icon_sys_ambient_color[4];
extern const char g_save_icon_file_name[];

s32 func_004339F0();

/** Sizes of the blocks that make up the save data, in the order they're saved. */
enum
{
    SAVE_SETTINGS_SIZE = 0x1A8,
    SAVE_CHARACTER_COUNT = 8,
    SAVE_CHARACTER_SIZE = 0xC4,
    SAVE_ENTRY3_RECORD_SIZE = 0x114,
    SAVE_ENTRY4_SIZE = 0xDAE0,
    SAVE_ENTRY6_SIZE = 0x17F0,
    SAVE_ENTRY_9525090_SIZE = 0x5C,
    SAVE_GAME_STATE_SIZE = 0x117C4,
    SAVE_ENTRY_76505730_SIZE = 0xA0
};

enum
{
    SAVE_MAX_FILES = 50,
    SAVE_HEADER_VALID_MARK = 0x65,
    SAVE_TROPHY_FILE_SIZE = 0x4E2,
    SAVE_TROPHY_BITS_OFFSET = 0x4B4
};

/**
 * @brief Get a save header from the header list.
 * @param object Save state.
 * @param index Zero-based header index.
 * @return The header, or null when the index is negative or past the count.
 */
void* get_save_header(FieldSaveData* object, s16 index);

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
 * @param value Header to append.
 */
void append_save_header(FieldSaveData* object, void* value);

extern u8 setup_save_buffers(FieldSaveData* object, u8 mode);

/** Steps of FieldSaveLoadTask::update. */
enum
{
    SAVE_TASK_IDLE,
    SAVE_TASK_PROBE,
    SAVE_TASK_LIST,
    SAVE_TASK_READ_HEADERS,
    SAVE_TASK_WRITE,
    SAVE_TASK_READ
};

/** Results FieldSaveLoadTask records for a memory card slot. */
enum
{
    SAVE_RESULT_DONE = 1,
    SAVE_RESULT_FAILED = -1,
    SAVE_RESULT_UNFORMATTED = -2,
    SAVE_RESULT_NO_MATCH = -7,
    SAVE_RESULT_BAD_MATCH = -8,
    SAVE_RESULT_NO_CARD = -10,
    SAVE_RESULT_NO_SAVES = -12
};

/** Object that keeps its memory card at 0x14. */
struct FieldMemoryCardOwner
{
    u8 unk00[0x14];
    LibMemoryCard* card;
};

/**
 * @brief Get a header from the object's header list, without a range check.
 * @param object List owner.
 * @param index Zero-based header index.
 * @return The header.
 */
static inline FieldSaveHeader* listed_header(FieldSaveData* object, s32 index)
{
    return *(FieldSaveHeader**)counted_list_node_at(&object->headers, index);
}

/**
 * @brief Get the name of a save in the card directory listing.
 * @param object Save state holding the listing.
 * @param index Index of the save in the listing.
 * @return Save directory name.
 */
static inline const char* listed_save_name(const FieldSaveData* object, s16 index)
{
    return reinterpret_cast<const LibCardDirectoryEntry*>(object->directory)[index].name;
}

/**
 * @brief Point the memory card request at the first files of the object's file list, in its save directory.
 * @param object Save state.
 * @param file_count Number of files.
 */
static inline void set_card_request(FieldSaveData* object, s32 file_count)
{
    object->request.directory = object->save_name;
    object->request.file_count = file_count;
    object->request.unk08 = 0;
    object->request.files = object->files;
}

/**
 * @brief Decode a character's flags after validating the flags/experience checksum.
 * @param record Character record.
 * @return Flags, or five for an invalid checksum.
 */
static inline u32 character_flags(const LibCharacterRecord* record)
{
    if (record->flags_experience_checksum != (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        return 5;
    }

    return record->encoded_flags ^ 0x7DE3F7E3;
}

/**
 * @brief Report the list kind this object goes in.
 * @return Always 4.
 */
s32 FieldSaveLoadTask::get_default_list_kind()
{
    return 4;
}

/**
 * @brief Report whether both slots have reported.
 * @return Nonzero once finished.
 */
u8 FieldSaveLoadTask::is_finished()
{
    return finished;
}

/**
 * @brief Get a slot's result.
 * @param slot Memory card slot; no bounds check is performed.
 * @return 1 when saves were found (or loaded), -1 before the slot reported, otherwise a negative error.
 */
s32 FieldSaveLoadTask::get_slot_result(s32 slot)
{
    return slot_results[slot];
}

/**
 * @brief Start over on one memory card slot.
 * @param slot Slot to use.
 */
void FieldSaveLoadTask::select_slot(s16 slot)
{
    this->slot = slot;
    slot_results[this->slot] = -1;
    slot_done[this->slot] = 0;
    header_index = 0;
    header_count = 0;
    finished = 0;
}

/**
 * @brief Report which memory card slots hold a ready card.
 * @param object Owner of the memory card.
 * @return LIB_CARD_SLOT_1 and LIB_CARD_SLOT_2 bits for the ready slots, or zero while the card object isn't ready.
 */
u16 get_ready_slots(const FieldMemoryCardOwner* object)
{
    LibMemoryCardSlot* slots;
    u16 mask;

    if (!object->card->ready)
    {
        return 0;
    }

    slots = object->card->slots;
    mask = 0;

    if (slots[0].card_state == LIB_MEMORY_CARD_STATE_READY)
    {
        mask |= LIB_CARD_SLOT_1;
    }

    if (slots[1].card_state == LIB_MEMORY_CARD_STATE_READY)
    {
        mask |= LIB_CARD_SLOT_2;
    }

    return mask;
}

/**
 * @brief Advance the load: run the load step, start the card transfer, then wait for its result.
 * @return -1 when the load step fails, 1 once the result arrived, otherwise 0 or the transfer's start result.
 */
s32 FieldSaveLoadTask::advance_load()
{
    s32 result = 0;

    switch (transfer_step)
    {
    case 0:
        if (!save_data->load_requested)
        {
            result = request_selected_save(save_data);
        }

        if (!result)
        {
            return -1;
        }

        result = card->start_transfer(slot, get_file_request(save_data));

        if (result == 0)
        {
            transfer_step++;
        }

        break;
    case 1:
        if (card->get_result(slot, &transfer_result))
        {
            transfer_step++;
            result = 1;
        }

        break;
    case 2:
        break;
    }

    return result;
}

/**
 * @brief Advance the save: pack the data, start the card write, then wait for its result.
 * @return -1 when packing fails, otherwise the write's start or result code.
 */
s32 FieldSaveLoadTask::advance_save()
{
    s32 result = 0;

    switch (transfer_step)
    {
    case 0:
        if (!save_data->save_packed)
        {
            card->func_00432710(2);
            save_data->create_file = 0;
            result = save_data->pack_save_data();
        }

        if (!result)
        {
            return -1;
        }

        result = card->func_004324D0(slot, get_file_request(save_data));

        if (result == 0)
        {
            transfer_step++;
        }

        break;
    case 1:
        result = card->get_result(slot, &transfer_result);

        if (result && result == 1)
        {
            transfer_step++;
            card->func_00432710(0x202);
        }

        break;
    }

    return result;
}

/** @brief Run the card state machine: probe the card, read every save header, then load the matching save. */
void FieldSaveLoadTask::update()
{
    if (card && card->ready && slot != -1)
    {
        s32 card_state = this->card_state;

        if (finished != 1)
        {
            s32 previous = card_state;
            card_state = card->slots[slot].card_state;

            if (card_state != (s16)previous)
            {
                this->card_state = card_state;
                step = SAVE_TASK_PROBE;
            }
        }

        s32 result = 0;

        switch ((u16)step)
        {
        case SAVE_TASK_IDLE:
            break;

        case SAVE_TASK_PROBE:
            if (card_state != LIB_MEMORY_CARD_STATE_READY)
            {
                record_slot_result(slot, SAVE_RESULT_NO_CARD);
                break;
            }

            if (!card->slots[slot].formatted)
            {
                record_slot_result(slot, SAVE_RESULT_UNFORMATTED);
                break;
            }

            if (card->probe_file(slot, directory_pattern, 0, SAVE_MAX_FILES, save_data->directory) != -1)
            {
                step = SAVE_TASK_LIST;
            }

            break;

        case SAVE_TASK_LIST:
        {
            s32 status = card->get_result(slot, &result);

            if (status == 0 || status != 1)
            {
                break;
            }

            if (result == 0)
            {
                record_slot_result(slot, SAVE_RESULT_NO_SAVES);
                break;
            }

            if (result > 0)
            {
                if (!load_mode)
                {
                    record_slot_result(slot, SAVE_RESULT_DONE);
                    break;
                }

                header_count = result;
                header_index = 0;
                found_save = 0;
                set_directory_count(save_data, header_count);
                clear_save_headers(save_data);

                if (request_save_header(save_data, header_index) == 0)
                {
                    record_slot_result(slot, SAVE_RESULT_FAILED);
                    break;
                }

                if (card->start_transfer(slot, get_file_request(save_data)) == 0)
                {
                    step = SAVE_TASK_READ_HEADERS;
                    break;
                }

                record_slot_result(slot, SAVE_RESULT_FAILED);
                break;
            }

            record_slot_result(slot, SAVE_RESULT_FAILED);
            break;
        }

        case SAVE_TASK_READ_HEADERS:
            if (card->get_result(slot, &result) == 0)
            {
                return;
            }

            if (result == 0)
            {
                FieldSaveHeader* header = new (0) FieldSaveHeader;
                memset_guess(header, 0, sizeof(*header));
                memcpy_guess(header, save_data->files[0].data, sizeof(*header));
                append_save_header(save_data, header);

                if (save_id == header->save_id)
                {
                    found_save = 1;
                    found_save_number = header->save_number;
                    found_index = header_index;
                }

                header_index++;

                if (header_index < header_count)
                {
                    if (request_save_header(save_data, header_index) == 0)
                    {
                        record_slot_result(slot, SAVE_RESULT_FAILED);
                        return;
                    }

                    if (card->start_transfer(slot, get_file_request(save_data)) == 0)
                    {
                        step = SAVE_TASK_READ_HEADERS;
                    }
                    else
                    {
                        record_slot_result(slot, SAVE_RESULT_FAILED);
                        return;
                    }

                    return;
                }

                if (header_index == header_count)
                {
                    if (found_save)
                    {
                        if (is_header_valid(save_data, (FieldSaveHeader*)get_save_header(save_data, found_index)) != 0)
                        {
                            select_within_limit(save_data, found_index);
                            save_data->load_requested = 0;
                            transfer_step = 0;
                            step = SAVE_TASK_READ;
                            return;
                        }

                        record_slot_result(slot, SAVE_RESULT_BAD_MATCH);
                        return;
                    }

                    record_slot_result(slot, SAVE_RESULT_NO_MATCH);
                    return;
                }

                break;
            }

            if (result == -4)
            {
                FieldSaveHeader* header = new (0) FieldSaveHeader;
                memset_guess(header, 0, sizeof(*header));
                append_save_header(save_data, header);
                header_index++;

                if (header_index < header_count)
                {
                    if (request_save_header(save_data, header_index) == 0)
                    {
                        record_slot_result(slot, SAVE_RESULT_FAILED);
                        return;
                    }

                    if (card->start_transfer(slot, get_file_request(save_data)) == 0)
                    {
                        step = SAVE_TASK_READ_HEADERS;
                    }
                    else
                    {
                        record_slot_result(slot, SAVE_RESULT_FAILED);
                        return;
                    }

                    return;
                }

                if (header_index == header_count)
                {
                    if (found_save)
                    {
                        if (is_header_valid(save_data, (FieldSaveHeader*)get_save_header(save_data, found_index)) != 0)
                        {
                            select_within_limit(save_data, found_index);
                            save_data->load_requested = 0;
                            transfer_step = 0;
                            step = SAVE_TASK_READ;
                            return;
                        }

                        record_slot_result(slot, SAVE_RESULT_BAD_MATCH);
                        return;
                    }

                    record_slot_result(slot, SAVE_RESULT_NO_MATCH);
                    return;
                }

                record_slot_result(slot, SAVE_RESULT_FAILED);
                return;
            }

            record_slot_result(slot, SAVE_RESULT_FAILED);
            return;

        case SAVE_TASK_WRITE:
            if (!advance_save())
            {
                break;
            }

            if (transfer_result >= 0)
            {
                record_slot_result(slot, SAVE_RESULT_DONE);
                break;
            }

            record_slot_result(slot, SAVE_RESULT_FAILED);
            break;

        case SAVE_TASK_READ:
            if (!advance_load())
            {
                break;
            }

            if (transfer_result >= 0)
            {
                if (save_data->validate_and_decode() != 0)
                {
                    save_data->save_packed = 0;
                    save_data->restore_loaded = 1;
                    set_save_number(save_data, found_save_number, 0);
                    transfer_step = 0;
                    step = SAVE_TASK_WRITE;
                    loaded_slot = slot;
                    break;
                }

                record_slot_result(slot, SAVE_RESULT_FAILED);
                break;
            }

            record_slot_result(slot, SAVE_RESULT_FAILED);
            return;
        }
    }
}

/**
 * @brief Pick the slot to use after a slot reported its result, or start another round of checks.
 * @param object Card task.
 * @param slot Slot that reported.
 */
static inline void check_slot_results(FieldSaveLoadTask* object, s32 slot)
{
    if (slot == 1)
    {
        if (object->slot_results[1] < 0)
        {
            object->slot = 0;
            object->card_state = -1;
        }
        else
        {
            object->finished = 1;
            object->step = SAVE_TASK_IDLE;
            return;
        }
    }

    if (slot == 0)
    {
        if (object->slot_results[0] < 0)
        {
            object->slot = 1;
            object->card_state = -1;
        }
        else
        {
            object->finished = 1;
            object->step = SAVE_TASK_IDLE;
            return;
        }
    }

    if (object->retry_count < 2)
    {
        if (object->slot_results[0] < 0 && object->slot_results[1] < 0 && object->slot_done[0] == 1 && object->slot_done[1] == 1)
        {
            object->slot_results[0] = -1;
            object->slot_done[0] = 0;
            object->slot_results[1] = -1;
            object->slot_done[1] = 0;
            object->slot = 0;
            object->card_state = -1;
            object->retry_count++;
        }
    }
    else if (object->slot_done[0] && object->slot_done[1])
    {
        object->finished = 1;
        object->step = SAVE_TASK_IDLE;
    }
}

/**
 * @brief Record a slot's result and pick the slot to use next.
 * @param slot Slot that reported.
 * @param result Slot result.
 */
void FieldSaveLoadTask::record_slot_result(s32 slot, s16 result)
{
    slot_results[slot] = result;
    slot_done[slot] = 1;

    if (!load_mode)
    {
        check_slot_results(this, slot);
    }
    else if (!unk74)
    {
        check_slot_results(this, slot);
    }
    else
    {
        step = SAVE_TASK_IDLE;
        finished = 1;
    }
}

/**
 * @brief Create the memory card object and the save data object, and set the directory pattern.
 * @param mode 1 to also load the matching save (and allocate the loaded data buffer), 0 to only look for saves.
 * @return 1 once set up, 0 when an allocation failed.
 */
u8 FieldSaveLoadTask::create_card_objects(u8 mode)
{
    card = new (0) LibMemoryCard;

    if (!card)
    {
        return 0;
    }

    card->init(g_update_list);
    card->open_slot(0, 0, 0);
    card->open_slot(1, 1, 0);
    save_data = new (0) FieldSaveData;

    if (!save_data)
    {
        return 0;
    }

    u8 load = 0;

    if (mode == 1)
    {
        load = 1;
    }

    s32 ok = setup_save_buffers(save_data, load);

    if (!ok)
    {
        return 0;
    }

    step = SAVE_TASK_IDLE;
    load_mode = mode;

    for (s32 i = 0; i < 0x40; i++)
    {
        directory_pattern[i] = 0;
    }

    strcpy_guess(directory_pattern, g_save_directory_prefix);
    strcat(directory_pattern, g_save_directory_wildcard);
    slot = 0;
    return 1;
}

/** @brief Delete the save data, destroy the memory card object and queue this object for release. */
void FieldSaveLoadTask::release()
{
    if (save_data)
    {
        if (save_data)
        {
            delete save_data;
            save_data = 0;
        }
    }

    if (card)
    {
        lib_object_detach_owner(card);
        card->destroy();
    }

    resident_enqueue_object(g_resident_release_queues, this);
}

FieldSaveLoadTask::~FieldSaveLoadTask()
{
}

/** @brief Reset the slots and state, and read the save ID from the system settings. */
FieldSaveLoadTask::FieldSaveLoadTask()
{
    card = 0;
    step = SAVE_TASK_IDLE;
    slot = 0;
    card_state = -1;
    memset_guess(directory_pattern, 0, sizeof(directory_pattern));
    load_mode = 0;
    slot = -1;
    slot_results[0] = -1;
    slot_done[0] = 0;
    slot_results[1] = -1;
    slot_done[1] = 0;
    finished = 0;
    retry_count = 0;
    header_index = 0;
    header_count = 0;
    transfer_step = -1;
    unk74 = 0;
    settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS);
    save_id = settings->save_id;
    header_index = 0;
    found_save = 0;
    transfer_result = -1;
    found_save_number = -1;
    found_index = -1;
    loaded_slot = -1;
}

/**
 * @brief Add a save header to the header list, replacing the last one with the same save number.
 * @param object Save state.
 * @param entry Header to add.
 */
void add_save_header(FieldSaveData* object, FieldSaveHeader* entry)
{
    s32 found = -1;
    u16 count = object->headers.count;

    for (s32 i = 0; i < count; i++)
    {
        FieldSaveHeader* other = listed_header(object, i);

        if (other && other->save_number == entry->save_number)
        {
            found = i;
        }
    }

    if (found != -1)
    {
        FieldSaveHeader* replaced = listed_header(object, found);

        if (replaced)
        {
            delete replaced;
        }

        object->headers.remove_save_header_node(found);
    }

    object->headers.append_save_header_node(entry);
}

/**
 * @brief Clear the card file header.
 */
void FieldSaveData::clear_file_header()
{
    memset_guess(file_header, 0, sizeof(FieldSaveHeader));
}

extern const char D_31B120[];
extern const char D_31B128[];
extern const char D_31B130[];
extern const char D_31B138[];
extern const char D_31B140[];
extern const char D_31B148[];
extern const char D_31B150[];
extern const char D_31B158[];
extern const char D_31B160[];
extern const char D_31B168[];
extern const char D_31B170[];
extern const char D_31B178[];
extern const char D_31B180[];
extern const char D_31B188[];
extern const char D_31B190[];
extern const char D_31B198[];
extern const char D_31B1A0[];
extern const char D_31B1A8[];
extern const char D_31B1B0[];
extern const char D_31B1B8[];
extern const char D_31B1C0[];
extern const char D_31B1C8[];
extern const char D_31B1D0[];
extern const char D_31B1D8[];
extern const char D_31B1E0[];
extern const char D_31B1E8[];
extern const char D_31B1F0[];
extern const char D_31B1F8[];
extern const char D_31B200[];
extern const char D_31B208[];
extern const char D_31B210[];
extern const char D_31B218[];
extern const char D_31B220[];
extern const char D_31B228[];
extern const char D_31B230[];
extern const char D_31B238[];
extern const char D_31B240[];
extern const char D_31B248[];
extern const char D_31B250[];
extern const char D_31B258[];
extern const char D_31B260[];
extern const char D_31B268[];
extern const char D_31B270[];
extern const char D_31B278[];
extern const char D_31B280[];
extern const char D_31B288[];
extern const char D_31B290[];
extern const char D_31B298[];
extern const char D_31B2A0[];
extern const char D_31B2A8[];
extern const char D_31B2B0[];
extern const char D_31B2B8[];
extern const char D_31B2C0[];
extern const char D_31B2C8[];
extern const char D_31B2D0[];
extern const char D_31B2D8[];
extern const char D_31B2E0[];
extern const char D_31B2E8[];
extern const char D_31B2F0[];
extern const char D_31B2F8[];
extern const char D_31B300[];
extern const char D_31B308[];
extern const char D_31B310[];
extern const char D_31B318[];
extern const char D_31B320[];
extern const char D_31B328[];
extern const char D_31B330[];
extern const char D_31B338[];
extern const char D_31B340[];
extern const char D_31B348[];
extern const char D_31B350[];
extern const char D_31B358[];
extern const char D_31B360[];
extern const char D_31B368[];
extern const char D_31B370[];
extern const char D_31B378[];
extern const char D_31B380[];
extern const char D_31B388[];
extern const char D_31B390[];
extern const char D_31B398[];
extern const char D_31B3A0[];
extern const char D_31B3A8[];
extern const char D_31B3B0[];
extern const char D_31B3B8[];
extern const char D_31B3C0[];
extern const char D_31B3C8[];
extern const char D_31B3D0[];
extern const char D_31B3D8[];
extern const char D_31B3E0[];
extern const char D_31B3E8[];
extern const char D_31B3F0[];
extern const char D_31B3F8[];
extern const char D_31B400[];
extern const char D_31B408[];

/**
 * @brief Convert ASCII text in place to full-width Shift-JIS.
 * @param text Text to convert.
 * @return Zero when the work buffer cannot be allocated.
 */
s32 FieldSaveData::ascii_to_full_width(char* text)
{
    char* write;
    char* read;
    char* converted = new (0) char[strlen(text) * 2 + 1];

    if (!converted)
    {
        return 0;
    }

    memset_guess(converted, 0, strlen(text) * 2 + 1);
    read = text;
    write = converted;

    while (*read)
    {
        switch (*read)
        {
        case ' ':
            strcpy_guess(write, D_31B120);
            write += 2;
            break;
        case '!':
            strcpy_guess(write, D_31B128);
            write += 2;
            break;
        case '"':
            strcpy_guess(write, D_31B130);
            write += 2;
            break;
        case '#':
            strcpy_guess(write, D_31B138);
            write += 2;
            break;
        case '$':
            strcpy_guess(write, D_31B140);
            write += 2;
            break;
        case '%':
            strcpy_guess(write, D_31B148);
            write += 2;
            break;
        case '&':
            strcpy_guess(write, D_31B150);
            write += 2;
            break;
        case '\'':
            strcpy_guess(write, D_31B158);
            write += 2;
            break;
        case '(':
            strcpy_guess(write, D_31B160);
            write += 2;
            break;
        case ')':
            strcpy_guess(write, D_31B168);
            write += 2;
            break;
        case '*':
            strcpy_guess(write, D_31B170);
            write += 2;
            break;
        case '+':
            strcpy_guess(write, D_31B178);
            write += 2;
            break;
        case ',':
            strcpy_guess(write, D_31B180);
            write += 2;
            break;
        case '-':
            strcpy_guess(write, D_31B188);
            write += 2;
            break;
        case '.':
            strcpy_guess(write, D_31B190);
            write += 2;
            break;
        case '/':
            strcpy_guess(write, D_31B198);
            write += 2;
            break;
        case '0':
            strcpy_guess(write, D_31B1A0);
            write += 2;
            break;
        case '1':
            strcpy_guess(write, D_31B1A8);
            write += 2;
            break;
        case '2':
            strcpy_guess(write, D_31B1B0);
            write += 2;
            break;
        case '3':
            strcpy_guess(write, D_31B1B8);
            write += 2;
            break;
        case '4':
            strcpy_guess(write, D_31B1C0);
            write += 2;
            break;
        case '5':
            strcpy_guess(write, D_31B1C8);
            write += 2;
            break;
        case '6':
            strcpy_guess(write, D_31B1D0);
            write += 2;
            break;
        case '7':
            strcpy_guess(write, D_31B1D8);
            write += 2;
            break;
        case '8':
            strcpy_guess(write, D_31B1E0);
            write += 2;
            break;
        case '9':
            strcpy_guess(write, D_31B1E8);
            write += 2;
            break;
        case ':':
            strcpy_guess(write, D_31B1F0);
            write += 2;
            break;
        case ';':
            strcpy_guess(write, D_31B1F8);
            write += 2;
            break;
        case '<':
            strcpy_guess(write, D_31B200);
            write += 2;
            break;
        case '=':
            strcpy_guess(write, D_31B208);
            write += 2;
            break;
        case '>':
            strcpy_guess(write, D_31B210);
            write += 2;
            break;
        case '?':
            strcpy_guess(write, D_31B218);
            write += 2;
            break;
        case '@':
            strcpy_guess(write, D_31B220);
            write += 2;
            break;
        case 'A':
            strcpy_guess(write, D_31B228);
            write += 2;
            break;
        case 'B':
            strcpy_guess(write, D_31B230);
            write += 2;
            break;
        case 'C':
            strcpy_guess(write, D_31B238);
            write += 2;
            break;
        case 'D':
            strcpy_guess(write, D_31B240);
            write += 2;
            break;
        case 'E':
            strcpy_guess(write, D_31B248);
            write += 2;
            break;
        case 'F':
            strcpy_guess(write, D_31B250);
            write += 2;
            break;
        case 'G':
            strcpy_guess(write, D_31B258);
            write += 2;
            break;
        case 'H':
            strcpy_guess(write, D_31B260);
            write += 2;
            break;
        case 'I':
            strcpy_guess(write, D_31B268);
            write += 2;
            break;
        case 'J':
            strcpy_guess(write, D_31B270);
            write += 2;
            break;
        case 'K':
            strcpy_guess(write, D_31B278);
            write += 2;
            break;
        case 'L':
            strcpy_guess(write, D_31B280);
            write += 2;
            break;
        case 'M':
            strcpy_guess(write, D_31B288);
            write += 2;
            break;
        case 'N':
            strcpy_guess(write, D_31B290);
            write += 2;
            break;
        case 'O':
            strcpy_guess(write, D_31B298);
            write += 2;
            break;
        case 'P':
            strcpy_guess(write, D_31B2A0);
            write += 2;
            break;
        case 'Q':
            strcpy_guess(write, D_31B2A8);
            write += 2;
            break;
        case 'R':
            strcpy_guess(write, D_31B2B0);
            write += 2;
            break;
        case 'S':
            strcpy_guess(write, D_31B2B8);
            write += 2;
            break;
        case 'T':
            strcpy_guess(write, D_31B2C0);
            write += 2;
            break;
        case 'U':
            strcpy_guess(write, D_31B2C8);
            write += 2;
            break;
        case 'V':
            strcpy_guess(write, D_31B2D0);
            write += 2;
            break;
        case 'W':
            strcpy_guess(write, D_31B2D8);
            write += 2;
            break;
        case 'X':
            strcpy_guess(write, D_31B2E0);
            write += 2;
            break;
        case 'Y':
            strcpy_guess(write, D_31B2E8);
            write += 2;
            break;
        case 'Z':
            strcpy_guess(write, D_31B2F0);
            write += 2;
            break;
        case '[':
            strcpy_guess(write, D_31B2F8);
            write += 2;
            break;
        case '\\':
            strcpy_guess(write, D_31B300);
            write += 2;
            break;
        case ']':
            strcpy_guess(write, D_31B308);
            write += 2;
            break;
        case '^':
            strcpy_guess(write, D_31B310);
            write += 2;
            break;
        case '_':
            strcpy_guess(write, D_31B318);
            write += 2;
            break;
        case '`':
            strcpy_guess(write, D_31B320);
            write += 2;
            break;
        case 'a':
            strcpy_guess(write, D_31B328);
            write += 2;
            break;
        case 'b':
            strcpy_guess(write, D_31B330);
            write += 2;
            break;
        case 'c':
            strcpy_guess(write, D_31B338);
            write += 2;
            break;
        case 'd':
            strcpy_guess(write, D_31B340);
            write += 2;
            break;
        case 'e':
            strcpy_guess(write, D_31B348);
            write += 2;
            break;
        case 'f':
            strcpy_guess(write, D_31B350);
            write += 2;
            break;
        case 'g':
            strcpy_guess(write, D_31B358);
            write += 2;
            break;
        case 'h':
            strcpy_guess(write, D_31B360);
            write += 2;
            break;
        case 'i':
            strcpy_guess(write, D_31B368);
            write += 2;
            break;
        case 'j':
            strcpy_guess(write, D_31B370);
            write += 2;
            break;
        case 'k':
            strcpy_guess(write, D_31B378);
            write += 2;
            break;
        case 'l':
            strcpy_guess(write, D_31B380);
            write += 2;
            break;
        case 'm':
            strcpy_guess(write, D_31B388);
            write += 2;
            break;
        case 'n':
            strcpy_guess(write, D_31B390);
            write += 2;
            break;
        case 'o':
            strcpy_guess(write, D_31B398);
            write += 2;
            break;
        case 'p':
            strcpy_guess(write, D_31B3A0);
            write += 2;
            break;
        case 'q':
            strcpy_guess(write, D_31B3A8);
            write += 2;
            break;
        case 'r':
            strcpy_guess(write, D_31B3B0);
            write += 2;
            break;
        case 's':
            strcpy_guess(write, D_31B3B8);
            write += 2;
            break;
        case 't':
            strcpy_guess(write, D_31B3C0);
            write += 2;
            break;
        case 'u':
            strcpy_guess(write, D_31B3C8);
            write += 2;
            break;
        case 'v':
            strcpy_guess(write, D_31B3D0);
            write += 2;
            break;
        case 'w':
            strcpy_guess(write, D_31B3D8);
            write += 2;
            break;
        case 'x':
            strcpy_guess(write, D_31B3E0);
            write += 2;
            break;
        case 'y':
            strcpy_guess(write, D_31B3E8);
            write += 2;
            break;
        case 'z':
            strcpy_guess(write, D_31B3F0);
            write += 2;
            break;
        case '{':
            strcpy_guess(write, D_31B3F8);
            write += 2;
            break;
        case '|':
            strcpy_guess(write, D_31B400);
            write += 2;
            break;
        case '}':
            strcpy_guess(write, D_31B408);
            write += 2;
            break;
        default:
            *write++ = *read;
            *write = 0;
            break;
        }

        read++;
    }

    strcpy_guess(text, converted);

    if (converted)
    {
        delete[] converted;
    }

    return 1;
}

/**
 * @brief Count the save headers read from the card.
 * @param object Save state.
 * @return Number of headers in the header list.
 */
u16 get_header_count(const FieldSaveData* object)
{
    return object->headers.count;
}

/**
 * @brief Set the object that owns the save state (the card menu); loading checks its byte at 0x50.
 * @param object Save state.
 * @param owner Owner, ignored when null.
 * @return One if stored, or zero when owner is null.
 */
s32 set_owner(FieldSaveData* object, void* owner)
{
    if (owner == 0)
    {
        return 0;
    }

    object->owner = owner;
    return 1;
}

/**
 * @brief Set or clear one trophy flag.
 * @param flags Trophy flags.
 * @param index Flag index.
 * @param enabled Nonzero to set the flag, zero to clear it.
 */
static inline void set_trophy_flag(LibTrophyFlags* flags, u32 index, s32 enabled)
{
    u32 byte_index = index / 8;
    u32 bit_index = index % 8;
    u8 mask;

    if (enabled)
    {
        mask = 1ULL << bit_index;
        flags->flags.bytes[byte_index] |= mask;
    }
    else
    {
        mask = ~(1ULL << bit_index);
        flags->flags.bytes[byte_index] &= mask;
    }
}

/**
 * @brief Copy the trophy flags read from the card into the system settings.
 * @param object Save state holding the loaded trophy file.
 */
void restore_trophy_flags(FieldSaveData* object)
{
    if (object->trophy_data)
    {
        u8* source = object->trophy_data + SAVE_TROPHY_BITS_OFFSET;
        LibTrophyFlags* flags = &object->settings->trophy_flags;
        u8 bits[0x26];

        memset_guess(bits, 0, sizeof(bits));
        memcpy_guess(bits, source, sizeof(bits));

        for (s32 i = 0; i < LIB_TROPHY_COUNT; i++)
        {
            set_trophy_flag(flags, i, bits[i / 8] & (1 << (i % 8)));
        }

        flags->trophy_key = *(s32*)object->trophy_data;
        memcpy_guess(&flags->checksum_seed, source + sizeof(bits), 8);
        object->settings->unk25_bit6 = 1;
        object->settings->unk18D = 1;
    }
}

// TODO: with conditional rebuilding on, the checksum test folds to xor/sltiu; the game branches to both returns.
#pragma push
#pragma opt_rebuildconditionals off
/**
 * @brief Copy the trophy flags read from the card into the save state's own trophy flags and check their checksum.
 * @param object Save state holding the loaded trophy file.
 * @return One when the loaded flags pass their checksum, otherwise zero.
 */
s32 check_loaded_trophies(FieldSaveData* object)
{
    if (*(s32*)object->trophy_data == 0)
    {
        return 0;
    }

    u8* source = object->trophy_data + SAVE_TROPHY_BITS_OFFSET;
    u8 bits[0x26];

    memset_guess(bits, 0, sizeof(bits));
    memcpy_guess(bits, source, sizeof(bits));

    LibTrophyFlags* flags = &object->trophy_flags;

    for (s32 i = 0; i < LIB_TROPHY_COUNT; i++)
    {
        set_trophy_flag(flags, i, bits[i / 8] & (1 << (i % 8)));
    }

    object->trophy_flags.trophy_key = *(s32*)object->trophy_data;
    memcpy_guess(&object->trophy_flags.checksum_seed, source + sizeof(bits), 8);

    u32 seed = object->trophy_flags.checksum_seed;
    u32 checksum;
    lib_trophy_flags_checksum(&object->trophy_flags, &seed, &checksum);

    if (object->trophy_flags.checksum == checksum)
    {
        return 1;
    }

    return 0;
}
#pragma pop

/**
 * @brief Name the save after the trophy file and set up a one-file request that reads it.
 * @param object Save state.
 * @return 1 once set up, 0 when the buffer can't be allocated.
 */
u8 request_trophy_file(FieldSaveData* object)
{
    field_save_set_name(object, g_save_directory_name, g_trophy_file_suffix);

    if (object->trophy_data == 0)
    {
        object->trophy_data = new (0) u8[SAVE_TROPHY_FILE_SIZE];

        if (object->trophy_data == 0)
        {
            return 0;
        }
    }

    memset_guess(object->trophy_data, 0, SAVE_TROPHY_FILE_SIZE);
    object->files[0].name = object->save_name;
    object->files[0].data = object->trophy_data;
    object->files[0].size = SAVE_TROPHY_FILE_SIZE;
    object->files[0].offset = 0;
    set_card_request(object, 1);
    object->trophy_requested = 1;
    return 1;
}

/**
 * @brief Report whether the trophy file request has been set up.
 * @param object Save state.
 * @return Nonzero once request_trophy_file set up the request.
 */
u8 is_trophy_requested(const FieldSaveData* object)
{
    return object->trophy_requested;
}

/**
 * @brief Get a save header from the header list.
 * @param object Save state.
 * @param index Zero-based header index.
 * @return The header, or null when the index is negative or past the count.
 */
void* get_save_header(FieldSaveData* object, s16 index)
{
    s32 count = object->headers.count;

    if (index < 0 || index > count)
    {
        return 0;
    }

    return *(void**)counted_list_node_at(&object->headers, index);
}

/**
 * @brief Append a save header to the header list.
 * @param object Save state.
 * @param header Header to append.
 */
void append_save_header(FieldSaveData* object, void* header)
{
    object->headers.append_save_header_node(header);
}

/**
 * @brief Set the number of the save to write, shown in the icon title and the save directory name.
 * @param object Save state.
 * @param save_number Save number.
 * @param kind Kind of save the card menu writes.
 */
void set_save_number(FieldSaveData* object, s16 save_number, u8 kind)
{
    object->save_number = save_number;
    object->save_kind = kind;
}

/**
 * @brief Get a character's name from the field runtime's name table.
 * @param index One-based character slot.
 * @return Stored name, one 24-byte record in resource section four.
 */
char* FieldSaveData::get_character_name(s32 index)
{
    ResidentSystem* system;
    FieldRuntimeSections* sections;
    u8* base;
    system = resident_get_system();
    sections = (FieldRuntimeSections*)resident_get_entry_table(system);
    base = (u8*)resident_find_entry(sections, 4);
    return (char*)(base + 0xC6B0 + (index - 1) * 24);
}

/**
 * @brief Set up a one-file request that reads a listed save's header into the file header.
 * @param object Save state.
 * @param index Index of the save in the card directory listing.
 * @return 1 once set up, 0 when the index is out of range.
 */
u8 request_save_header(FieldSaveData* object, s16 index)
{
    if (index < 0 || index > object->directory_count)
    {
        return 0;
    }

    memset_guess(object->save_name, 0, sizeof(object->save_name));
    field_save_set_name(object, listed_save_name(object, index), 0);
    field_save_clear_files(object);
    memset_guess(object->file_header, 0, sizeof(FieldSaveHeader));
    object->files[0].name = object->save_name;
    object->files[0].data = object->file_header;
    object->files[0].size = sizeof(FieldSaveHeader);
    object->files[0].offset = 0;
    set_card_request(object, 1);
    object->header_requested = 1;
    return 1;
}

/**
 * @brief Get the memory card request the save state has set up.
 * @param object Save state.
 * @return The request.
 */
LibCardFileRequest* get_file_request(FieldSaveData* object)
{
    return &object->request;
}

/**
 * @brief Set how many saves the card directory listing holds; the SAVE_MAX_FILES clamp is overwritten right away.
 * @param object Save state.
 * @param count Number of listed saves.
 */
void set_directory_count(FieldSaveData* object, s16 count)
{
    if (count > SAVE_MAX_FILES)
    {
        object->directory_count = SAVE_MAX_FILES;
    }

    object->directory_count = count;
}

/**
 * @brief Select a save of the card directory listing to load.
 * @param object Save state.
 * @param index Index of the save in the listing; the listed count itself is accepted too.
 * @return One if selected, or zero if outside the range.
 */
s32 select_within_limit(FieldSaveData* object, s16 index)
{
    if (index < 0 || index > object->directory_count)
    {
        return 0;
    }

    object->selected_index = index;
    return 1;
}

/**
 * @brief Compare the first bytes of two strings.
 * @param a First string, or null.
 * @param b Second string, or null.
 * @param size Byte count.
 * @return Zero when the bytes match; size when either string is null, size + 1 on a mismatch.
 */
static inline s32 header_compare(const char* a, const char* b, s32 size)
{
    if (a == 0 || b == 0)
    {
        return size;
    }

    for (s32 i = 0; i < size; i++)
    {
        if (a[i] != b[i])
        {
            return size + 1;
        }
    }

    return 0;
}

/**
 * @brief Check a header's signature and CRC; the CRC is cleared while it is computed and stays cleared when it fails.
 * @param header Save header.
 * @return Whether both hold.
 */
static inline bool header_valid(FieldSaveHeader* header)
{
    bool ok = false;

    if (header_compare((const char*)g_save_signature, (const char*)header, strlen((const char*)g_save_signature)) == 0)
    {
        u32 crc = header->header_crc;

        if (header->valid_mark == SAVE_HEADER_VALID_MARK)
        {
            header->valid_mark = 0;
        }

        header->header_crc = 0;

        if (crc == save_crc32((u8*)header, sizeof(*header)))
        {
            header->header_crc = crc;
            ok = true;
            header->valid_mark = SAVE_HEADER_VALID_MARK;
        }
        else
        {
            header->header_crc = 0;
        }
    }

    return ok;
}

/**
 * @brief Validate the loaded header and its data's CRC, then decode the data.
 * @return Whether the decoder consumed the whole buffer.
 */
u8 FieldSaveData::validate_and_decode()
{
    if (header_valid(&loaded_header) == 0)
    {
        return 0;
    }

    u32 crc = loaded_header.data_crc;
    u32 actual = save_crc32(loaded_data, loaded_header.data_size);

    if (actual != crc)
    {
        return 0;
    }

    scramble_seed = loaded_header.scramble_seed;
    s32 size = scramble_save_data(loaded_data, data_size, 0);
    return size == data_size;
}

/**
 * @brief Validate the loaded header and the second buffer's CRC, then decode it; the buffer is freed on failure.
 * @param mode Unused.
 * @return One when the data decoded completely, zero otherwise.
 */
u8 FieldSaveData::validate_and_decode_second(s32 mode)
{
    if (header_valid(&loaded_header) == 0)
    {
        return 0;
    }

    u32 crc = loaded_header.data_crc;
    u32 actual = save_crc32(read_data, loaded_header.data_size);

    if (actual != crc)
    {
        if (read_data)
        {
            delete[] read_data;
            read_data = 0;
        }

        return 0;
    }

    scramble_seed = loaded_header.scramble_seed;

    s32 size = scramble_save_data(read_data, data_size, 0);

    if (size != data_size)
    {
        if (read_data)
        {
            delete[] read_data;
            read_data = 0;
        }

        return 0;
    }

    return 1;
}

/**
 * @brief Validate the file header and mark it valid when it passes.
 * @param object Save state.
 * @return One when the header is valid, zero otherwise.
 */
u8 validate_file_header(FieldSaveData* object)
{
    if (header_valid(object->file_header) == 0)
    {
        return 0;
    }

    object->file_header->valid_mark = SAVE_HEADER_VALID_MARK;
    return 1;
}

/** Resident entry 6 as the save code sees it: the loader buffer, its commands and the saved positions. */
struct FieldSaveEntry6
{
    /** @brief Clear the commands and positions, and reset the loader buffer. */
    void reset()
    {
        memset_guess(commands, 0, sizeof(commands));
        memset_guess(positions, 0, sizeof(positions));
        position_count = 0;
        command_count = 0;
        unk17e4 = 0;
        buffer.func_003F5AC0();
    }

    /**
     * @brief Append a position while there is room.
     * @param position Position to append.
     */
    void add_position(const FieldVec4A& position)
    {
        if (position_count < 0x100)
        {
            positions[position_count] = position;
            position_count++;
        }
    }

    u32 unk00;
    LibClass3F5B80 buffer;
    u32 unk798;
    u8 commands[0x40];
    u8 unk7dc[4];
    FieldVec4A positions[0x100];
    s16 position_count;
    u8 command_count;
    u8 state;
    u8 unk17e4;
    u8 unk17e5[0xB];
};

/** The saved field block as the loader reads it back: where the player stood and how the camera looked. */
struct FieldSaveWorld
{
    u8 unk0000[0xC7A4];
    s32 map_flags;
    float camera_angle;
    u8 unkC7AC[4];
    float position[3];
    float heading;
    u8 unkC7C0[0x1320];
};

/** Partial menu runtime shared through D_001B643C. */
struct FieldSaveMenuRuntime
{
    u8 unk00[0xC];
    struct FieldSaveMenu* menu;
    u8 unk10[0x10];
    FieldBufferSlots* buffer_slots;
};

/** Partial menu the loader checks before restoring the colour unlock level. */
struct FieldSaveMenu
{
    /**
     * @brief Report whether the menu is busy.
     * @return Whether offset 0x2D is set.
     */
    bool busy() const
    {
        return unk2d;
    }

    u8 unk00[0x2D];
    u8 unk2d;
};

extern FieldSaveMenuRuntime* D_001B643C;

/**
 * @brief Seal a record: encode its fields, then give it a new key and checksum. A record already sealed is kept, and
 * one with any other mark is cleared.
 * @param record Record to seal.
 */
static inline void reseal_record(LibSealedRecord* record)
{
    s32 i;

    if (record->sealed == 0)
    {
        record->sealed = LIB_RECORD_SEALED;
        record->unk00 ^= LIB_RECORD_XOR_BYTE;
        record->unk02 ^= LIB_RECORD_XOR_HALFWORD;
        record->encoded_encounters ^= LIB_RECORD_XOR_WORD;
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
        record->checksum = lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u8*)&record->checksum - (u8*)record);
    }
    else if (record->sealed != LIB_RECORD_SEALED)
    {
        memset_guess(record, 0, sizeof(LibSealedRecord));
    }
}

/**
 * @brief Read the colour unlock level when the settings' extra block passes its checksum.
 * @param settings System settings.
 * @return The level, or zero when the checksum fails.
 */
static inline u8 checked_color_unlock_level(LibSystemSettings* settings)
{
    u8* start = &settings->extra_checksum_start;

    if (settings->extra_checksum != lib_compute_checksum(settings->extra_key, start, (u8*)&settings->extra_checksum - start))
    {
        return 0;
    }

    return settings->color_unlock_level;
}

/**
 * @brief Read the play time when the settings block passes its checksum.
 * @param settings System settings.
 * @return Play time in seconds, or zero when the checksum fails.
 */
static inline u32 checked_seconds(LibSystemSettings* settings)
{
    u16 checksum = settings->checksum;

    if (checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->encoded_play_time ^ LIB_RECORD_XOR_WORD;
}

/**
 * @brief Reset resident entry 6 and add back the positions saved with it.
 * @param object Save state.
 */
static inline void restore_positions(FieldSaveData* object)
{
    ((FieldSaveEntry6*)object->resident_entry6)->reset();
    FieldSaveEntry6* saved = (FieldSaveEntry6*)object->read_data;
    u8 count = saved->position_count;

    for (s32 i = 0; i < count; i++)
    {
        ((FieldSaveEntry6*)object->resident_entry6)->add_position(saved->positions[i]);
    }
}

/**
 * @brief Load the decoded save data: the sealed record alone when only that was saved, otherwise the system settings,
 * character records, party data, resident entries and loader positions, keeping the higher colour unlock level.
 * @param object Save state.
 * @return One when the data was loaded, zero when it failed to decode.
 */
u8 load_save_data(FieldSaveData* object)
{
    s32 i;
    LibSealedRecord* record;
    LibSystemSettings* settings;
    s32 size;
    u8* start;
    u8 level;
    s32 record_offset;
    s32 j;
    s32 party_offset;

    if (object->validate_and_decode_second(0) == 0)
    {
        return 0;
    }

    u8* data = object->read_data;

    if (object->record_only)
    {
        object->read_data += 0xD4;
        record = &object->settings->sealed_record;
        memcpy_guess(record, object->read_data, sizeof(LibSealedRecord));
        reseal_record(record);
        u16 checksum = record->checksum;
        s32 length = (u8*)&record->checksum - (u8*)record;

        if (checksum == lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, length))
        {
            record->unk00 = 0 ^ LIB_RECORD_XOR_BYTE;
            record->key = resident_next_random_word();
            record->checksum = lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, length);
        }
    }
    else
    {
        level = checked_color_unlock_level(object->settings);
        memcpy_guess(object->settings, data, SAVE_SETTINGS_SIZE);
        record = &object->settings->sealed_record;
        reseal_record(record);
        resident_input_set_seconds(g_input_system, checked_seconds((LibSystemSettings*)data));
        object->read_data += SAVE_SETTINGS_SIZE;

        for (i = 0, record_offset = 0; i < SAVE_CHARACTER_COUNT; i++, record_offset += SAVE_CHARACTER_SIZE)
        {
            memcpy_guess((u8*)object->characters + record_offset, object->read_data, SAVE_CHARACTER_SIZE);
            object->read_data += SAVE_CHARACTER_SIZE;
        }

        for (j = 0, party_offset = 0; j < SAVE_CHARACTER_COUNT; j++, party_offset += SAVE_ENTRY3_RECORD_SIZE)
        {
            memcpy_guess((u8*)object->resident_entry3 + party_offset, object->read_data, SAVE_ENTRY3_RECORD_SIZE);
            object->read_data += SAVE_ENTRY3_RECORD_SIZE;
        }

        FieldSaveWorld* world = (FieldSaveWorld*)object->read_data;
        memcpy_guess((void*)object->resident_entry4, world, sizeof(FieldSaveWorld));
        object->read_data += sizeof(FieldSaveWorld);
        object->loaded_map_index = object->loaded_header.map_index;
        float* position = world->position;
        object->loaded_position.x = position[0];
        object->loaded_position.y = position[1];
        object->loaded_position.z = position[2];
        object->loaded_position.w = 1.0f;
        object->loaded_camera_angle = world->camera_angle;
        object->loaded_heading = world->heading;
        object->loaded_map_flags = world->map_flags;
        restore_positions(object);

        object->read_data += SAVE_ENTRY6_SIZE;
        memcpy_guess((void*)object->resident_entry_9525090, object->read_data, SAVE_ENTRY_9525090_SIZE);
        object->read_data += SAVE_ENTRY_9525090_SIZE;
        memcpy_guess(object->game_state, object->read_data, SAVE_GAME_STATE_SIZE);
        object->read_data += SAVE_GAME_STATE_SIZE;
        memcpy_guess((void*)object->resident_entry_76505730, object->read_data, SAVE_ENTRY_76505730_SIZE);
        object->read_data += SAVE_ENTRY_76505730_SIZE;

        if (D_001B643C->menu && D_001B643C->menu->busy() == false && !((u8*)object->owner)[0x50])
        {
            if (checked_color_unlock_level(object->settings) < level && !(0 > level || level >= 4))
            {
                settings = object->settings;
                start = &settings->extra_checksum_start;
                size = (u8*)&settings->extra_checksum - start;

                if (settings->extra_checksum == lib_compute_checksum(settings->extra_key, start, size))
                {
                    settings->color_unlock_level = level;
                    settings->extra_key = resident_next_random_word();
                    settings->extra_checksum = lib_compute_checksum(settings->extra_key, start, size);
                }
            }
        }
    }

    object->settings->save_id = object->loaded_header.save_id;
    func_004587C0(object->settings);
    return 1;
}

/**
 * @brief Set up the request that reads the selected save's header and data.
 * @param object Save state.
 * @return Nonzero when the transfer can start.
 */
u8 request_selected_save(FieldSaveData* object)
{
    if (object->selected_index < 0 || object->selected_index > 48)
    {
        return 0;
    }

    FieldSaveHeader* entry = listed_header(object, object->selected_index);

    if (entry == 0)
    {
        return 0;
    }

    object->load_size = entry->data_size;
    memset_guess(object->save_name, 0, sizeof(object->save_name));
    field_save_set_name(object, listed_save_name(object, object->selected_index), 0);
    memset_guess(&object->loaded_header, 0, sizeof(object->loaded_header));
    memset_guess(object->icon_sys_copy, 0, sizeof(LibIconSys));
    memset_guess(object->read_data, 0, object->data_size);

    if (object->restore_loaded)
    {
        memset_guess(object->loaded_buffer, 0, object->data_size);
        object->loaded_data = object->loaded_buffer;
    }

    object->files[0].name = object->save_name;
    object->files[0].data = &object->loaded_header;
    object->files[0].size = sizeof(object->loaded_header);
    object->files[0].offset = 0;
    object->files[1].name = object->save_name;

    if (object->restore_loaded)
    {
        object->files[1].data = object->loaded_data;
    }
    else
    {
        object->files[1].data = object->read_data;
    }

    object->files[1].size = object->load_size;
    object->files[1].offset = sizeof(object->loaded_header);
    set_card_request(object, 2);
    object->load_requested = 1;
    return 1;
}

/** Words in a subtractive random table, numbered from 1. */
enum
{
    RANDOM_WORDS = 55
};

/**
 * @brief Regenerate the 55 words of a subtractive random table.
 * @param random Random state.
 */
static inline void refresh_random_table(FieldRandomTable* random)
{
    for (s32 i = 1; i <= 24; i++)
    {
        random->table[i] -= random->table[i + 31];
    }

    for (s32 i = 25; i <= RANDOM_WORDS; i++)
    {
        random->table[i] -= random->table[i - 24];
    }
}

/**
 * @brief Seed the object's subtractive random sequence used to scramble the save data.
 * @param seed Seed.
 */
void FieldSaveData::seed_random(u32 seed)
{
    random.table[RANDOM_WORDS] = seed;
    u32 value = 1;

    for (s32 i = 1; i <= RANDOM_WORDS - 1; i++)
    {
        s32 index = (21 * i) % RANDOM_WORDS;
        random.table[index] = value;
        value = seed - value;
        seed = random.table[index];
    }

    refresh_random_table(&random);
    refresh_random_table(&random);
    refresh_random_table(&random);
    random.index = RANDOM_WORDS;
}

/**
 * @brief Advance the object's subtractive random sequence and return its next word.
 * @param random Random state.
 * @return Next word.
 */
static inline u32 next_random_word(FieldRandomTable* random)
{
    if (++random->index > RANDOM_WORDS)
    {
        refresh_random_table(random);
        random->index = 1;
    }

    return random->table[random->index];
}

/**
 * @brief Fold a random word into the byte the save data is scrambled with.
 * @param random Random state.
 * @return Scramble byte.
 */
static inline u8 next_scramble_byte(FieldRandomTable* random)
{
    u32 word = next_random_word(random);
    return word ^ (word >> 8) ^ (word >> 16) ^ (word << 24) ^ 0xAA;
}

/**
 * @brief Encode or decode the save data: zero runs are packed as (0, 0, length - 2) and every byte is scrambled
 * with the seeded random sequence. Data that would not shrink is kept unpacked.
 * @param data Save data buffer, rewritten in place.
 * @param length Buffer size.
 * @param encode One to encode with a new seed, zero to decode with the stored one.
 * @return Resulting byte count, or -1 when the work buffer cannot be allocated.
 */
s32 FieldSaveData::scramble_save_data(u8* data, u32 length, u8 encode)
{
    func_004339F0();

    if (encode == 1)
    {
        scramble_seed = resident_next_random_word();
        seed_random(scramble_seed);
    }
    else
    {
        seed_random(scramble_seed);
    }

    u8* buffer = new (0) u8[data_size];

    if (buffer == 0)
    {
        return -1;
    }

    memset_guess(buffer, 0, data_size);
    s32 count = 0;
    s32 size = length;

    if (encode)
    {
        bool packed = true;
        s32 zeros = 0;

        for (s32 i = 0; i < size; i++)
        {
            if (data[i] == 0)
            {
                zeros++;

                if (zeros >= 0x101)
                {
                    buffer[count] = 0;
                    buffer[count + 1] = 0;
                    buffer[count + 2] = zeros - 2;
                    count += 3;
                    zeros = 0;
                }
            }
            else
            {
                if (zeros >= 2)
                {
                    buffer[count] = 0;
                    buffer[count + 1] = 0;
                    buffer[count + 2] = zeros - 2;
                    count += 3;
                    zeros = 0;
                }
                else if (zeros == 1)
                {
                    zeros = 0;
                    buffer[count] = 0;
                    count++;
                }

                buffer[count] = data[i];
                count++;
            }

            if (count >= size - 8)
            {
                memcpy_guess(buffer, data, size);
                packed = false;
                count = size;
                break;
            }
        }

        if (packed == true)
        {
            if (zeros >= 2)
            {
                buffer[count++] = 0;
                buffer[count++] = 0;
                buffer[count++] = zeros - 2;
            }
            else if (zeros == 1)
            {
                buffer[count] = 0;
                count++;
            }
        }

        for (s32 i = 0; i < size; i++)
        {
            u8 mask = next_scramble_byte(&random);
            data[i] = mask ^ buffer[i];
        }

        save_header.packed = packed;
    }
    else
    {
        bool packed = loaded_header.packed != 0;

        for (s32 i = 0; i < size; i++)
        {
            u8 mask = next_scramble_byte(&random);
            buffer[i] = mask ^ data[i];
        }

        if (packed)
        {
            s32 i = 0;

            do
            {
                if (buffer[i] == 0 && buffer[i + 1] == 0)
                {
                    s32 length = buffer[i + 2] + 2;
                    i += 3;

                    for (s32 j = 0; j < length; j++)
                    {
                        data[count++] = 0;

                        if (count >= size)
                        {
                            break;
                        }
                    }
                }
                else
                {
                    data[count] = buffer[i];
                    i++;
                    count++;
                }
            } while (count < size);
        }
        else
        {
            memcpy_guess(data, buffer, size);
        }

        count = size;
    }

    if (buffer)
    {
        delete[] buffer;
    }

    return count;
}

/**
 * @brief Check a save header's signature and CRC.
 * @param object Save state (unused).
 * @param record Header to check.
 * @return Whether both hold.
 */
bool is_header_valid(FieldSaveData* object, FieldSaveHeader* record)
{
    return header_valid(record);
}

/**
 * @brief Fill the icon.sys buffer: header, title with the slot number, play time and area name, lights and icons.
 * @return One.
 */
s32 FieldSaveData::fill_icon_sys()
{
    memset_guess(icon_sys, 0, sizeof(LibIconSys));
    icon_sys->magic[0] = 'P';
    icon_sys->magic[1] = 'S';
    icon_sys->magic[2] = '2';
    icon_sys->magic[3] = 'D';
    char title[sizeof(icon_sys->title)];
    char text[sizeof(icon_sys->title)];
    memset_guess(title, 0, sizeof(title));
    memset_guess(text, 0, sizeof(text));
    strcpy_guess(title, g_icon_sys_title);
    memset_guess(text, 0, sizeof(text));
    sprintf_guess(text, g_icon_sys_number_format, save_number);
    ascii_to_full_width(text);
    strcat(title, text);
    memset_guess(text, 0, sizeof(text));
    FieldDuration duration;
    u32 seconds = resident_input_get_seconds(g_input_system);
    duration.set_seconds(seconds);
    LibSystemSettings* settings = this->settings;
    u16 checksum = settings->checksum;
    s32 size = (u8*)&settings->checksum - &settings->checksum_start;

    if (checksum == lib_compute_checksum(settings->key, &settings->checksum_start, size))
    {
        settings->encoded_play_time = seconds ^ LIB_RECORD_XOR_WORD;
        settings->key = resident_next_random_word();
        settings->checksum = lib_compute_checksum(settings->key, &settings->checksum_start, size);
    }

    s16 hours = duration.hour_digit(0);
    s16 minutes = duration.minute_digit(0);
    sprintf_guess(text, g_icon_sys_time_format, hours, minutes);
    ascii_to_full_width(text);
    strcat(title, text);
    strcat(title, g_icon_sys_area_names[(s16)g_field_context_ref->context->loader->map_index]);
    strcpy_guess(icon_sys->title, title);
    icon_sys->title_line_offset = 0x1E;
    icon_sys->background_alpha = 0x40;
    memcpy_guess(icon_sys->background_colors, g_icon_sys_background_colors, sizeof(icon_sys->background_colors));
    memcpy_guess(icon_sys->light_directions, g_icon_sys_light_directions, sizeof(icon_sys->light_directions));
    memcpy_guess(icon_sys->light_colors, g_icon_sys_light_colors, sizeof(icon_sys->light_colors));
    memcpy_guess(icon_sys->ambient_color, g_icon_sys_ambient_color, sizeof(icon_sys->ambient_color));
    memcpy_guess(icon_sys->list_icon, g_save_icon_file_name, strlen(g_save_icon_file_name));
    memcpy_guess(icon_sys->copy_icon, g_save_icon_file_name, strlen(g_save_icon_file_name));
    memcpy_guess(icon_sys->delete_icon, g_save_icon_file_name, strlen(g_save_icon_file_name));
    return 1;
}

/** Resident entry 4 as the save code sees it: only the flag it sets for the 0x321 area. */
struct FieldSaveEntry4
{
    u8 unk00[0x8E];

    /**
     * @brief Test flag bits.
     * @param mask Bits to test.
     * @return Whether any is set.
     */
    bool test_flags(u8 mask) const
    {
        if (flags & mask)
        {
            return true;
        }

        return false;
    }

    u8 flags;
};

/**
 * @brief Get resident entry 4.
 * @return Entry 4.
 */
static inline FieldSaveEntry4* save_entry4()
{
    return (FieldSaveEntry4*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
}

/**
 * @brief Read the sealed record's halfword when the record passes its checksum.
 * @param record Sealed record.
 * @return Decoded halfword, or zero when the checksum fails.
 */
static inline u16 save_sealed_halfword(LibSealedRecord* record)
{
    if (record->checksum != lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u8*)&record->checksum - (u8*)record))
    {
        return 0;
    }

    return record->unk02 ^ LIB_RECORD_XOR_HALFWORD;
}

/**
 * @brief Read the settings' play time when its block passes its checksum.
 * @param settings System settings.
 * @return Play time in seconds, or zero when the checksum fails.
 */
static inline u32 save_settings_seconds(LibSystemSettings* settings)
{
    if (settings->checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->encoded_play_time ^ LIB_RECORD_XOR_WORD;
}

/**
 * @brief Reset resident entry 6 and add back the positions saved with it.
 * @param object Save state.
 */
static inline void restore_saved_positions(FieldSaveData* object)
{
    ((FieldSaveEntry6*)object->resident_entry6)->reset();
    FieldSaveEntry6* saved = (FieldSaveEntry6*)object->loaded_data;
    u8 count = saved->position_count;

    for (s32 i = 0; i < count; i++)
    {
        ((FieldSaveEntry6*)object->resident_entry6)->add_position(saved->positions[i]);
    }
}

/**
 * @brief Write the save data that follows the header: the system settings, character records, party data, the
 * resident entries and the loader positions. When saving over a loaded game, the loaded settings and entries come
 * back first.
 * @param data Save data buffer.
 * @return Byte count written, or -1 when the work buffer cannot be allocated.
 */
s32 FieldSaveData::write_save_body(u8* data)
{
    u16 sealed;
    u8* cursor;
    LibSealedRecord* record;
    u8* buffer;
    LibSystemSettings* settings;
    LibSystemSettings* current;
    u32 seconds;
    s32 size;

    if ((u16)g_field_context_ref->context->loader->map_index == 0x321 && !save_entry4()->test_flags(8))
    {
        // TODO: Only matches with the cursor reused here; find the real local.
        cursor = (u8*)save_entry4();
        ((FieldSaveEntry4*)cursor)->flags = (((FieldSaveEntry4*)cursor)->flags & ~8) | 8;
    }

    void* block = new (0) u8[this->data_size];
    buffer = static_cast<u8*>(block);

    if (!buffer)
    {
        return -1;
    }

    memset_guess(block, 0, this->data_size);
    cursor = data;

    if (this->restore_loaded && this->loaded_data)
    {
        sealed = save_sealed_halfword(&this->settings->sealed_record);
        LibSystemSettings* loaded = (LibSystemSettings*)this->loaded_data;
        memcpy_guess(this->settings, loaded, SAVE_SETTINGS_SIZE);
        resident_input_set_seconds(g_input_system, save_settings_seconds(loaded));
        this->loaded_data += SAVE_SETTINGS_SIZE;

        for (s32 i = 0; i < SAVE_CHARACTER_COUNT; i++)
        {
            memcpy_guess(&this->characters[i], this->loaded_data, SAVE_CHARACTER_SIZE);
            this->loaded_data += SAVE_CHARACTER_SIZE;
        }

        for (s32 i = 0; i < SAVE_CHARACTER_COUNT; i++)
        {
            memcpy_guess((u8*)this->resident_entry3 + i * SAVE_ENTRY3_RECORD_SIZE, this->loaded_data, SAVE_ENTRY3_RECORD_SIZE);
            this->loaded_data += SAVE_ENTRY3_RECORD_SIZE;
        }

        memcpy_guess((void*)this->resident_entry4, this->loaded_data, SAVE_ENTRY4_SIZE);
        this->loaded_data += SAVE_ENTRY4_SIZE;
        restore_saved_positions(this);
        this->loaded_data += SAVE_ENTRY6_SIZE;
        memcpy_guess((void*)this->resident_entry_9525090, this->loaded_data, SAVE_ENTRY_9525090_SIZE);
        this->loaded_data += SAVE_ENTRY_9525090_SIZE;
        memcpy_guess(this->game_state, this->loaded_data, SAVE_GAME_STATE_SIZE);
        this->loaded_data += SAVE_GAME_STATE_SIZE;
        memcpy_guess((void*)this->resident_entry_76505730, this->loaded_data, SAVE_ENTRY_76505730_SIZE);
        this->loaded_data += SAVE_ENTRY_76505730_SIZE;
    }

    if (!this->settings_size)
    {
        this->settings_size = SAVE_SETTINGS_SIZE;
    }

    if (this->restore_loaded)
    {
        settings = this->settings;

        if (settings->sealed_record.checksum == lib_compute_checksum(settings->sealed_record.key * LIB_RECORD_CHECKSUM_KEY_FACTOR, &settings->sealed_record,
                                                                     (u8*)&settings->sealed_record.checksum - (u8*)&settings->sealed_record))
        {
            settings->sealed_record.unk00 = 1 ^ LIB_RECORD_XOR_BYTE;
            settings->sealed_record.key = resident_next_random_word();
            settings->sealed_record.checksum = lib_compute_checksum(settings->sealed_record.key * LIB_RECORD_CHECKSUM_KEY_FACTOR, &settings->sealed_record,
                                                                    (u8*)&settings->sealed_record.checksum - (u8*)&settings->sealed_record);
        }

        record = &this->settings->sealed_record;

        if (record->checksum == lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u8*)&record->checksum - (u8*)record))
        {
            record->unk02 = sealed ^ LIB_RECORD_XOR_HALFWORD;
            record->key = resident_next_random_word();
            record->checksum = lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u8*)&record->checksum - (u8*)record);
        }
    }

    seconds = resident_input_get_seconds(g_input_system);
    current = this->settings;
    u16 checksum = current->checksum;
    size = (u8*)&current->checksum - &current->checksum_start;

    if (checksum == lib_compute_checksum(current->key, &current->checksum_start, size))
    {
        current->encoded_play_time = seconds ^ LIB_RECORD_XOR_WORD;
        current->key = resident_next_random_word();
        current->checksum = lib_compute_checksum(current->key, &current->checksum_start, size);
    }

    memcpy_guess(cursor, this->settings, this->settings_size);
    cursor += this->settings_size;

    for (s32 i = 0; i < SAVE_CHARACTER_COUNT; i++)
    {
        memcpy_guess(cursor, &this->characters[i], SAVE_CHARACTER_SIZE);
        cursor += SAVE_CHARACTER_SIZE;
    }

    for (s32 i = 0; i < SAVE_CHARACTER_COUNT; i++)
    {
        memcpy_guess(cursor, (u8*)this->resident_entry3 + i * SAVE_ENTRY3_RECORD_SIZE, SAVE_ENTRY3_RECORD_SIZE);
        cursor += SAVE_ENTRY3_RECORD_SIZE;
    }

    memcpy_guess(cursor, (void*)this->resident_entry4, SAVE_ENTRY4_SIZE);
    cursor += SAVE_ENTRY4_SIZE;
    memcpy_guess(cursor, (void*)this->resident_entry6, SAVE_ENTRY6_SIZE);
    cursor += SAVE_ENTRY6_SIZE;
    memcpy_guess(cursor, (void*)this->resident_entry_9525090, SAVE_ENTRY_9525090_SIZE);
    cursor += SAVE_ENTRY_9525090_SIZE;
    memcpy_guess(cursor, this->game_state, SAVE_GAME_STATE_SIZE);
    cursor += SAVE_GAME_STATE_SIZE;
    memcpy_guess(cursor, (void*)this->resident_entry_76505730, SAVE_ENTRY_76505730_SIZE);
    cursor += SAVE_ENTRY_76505730_SIZE;
    s32 written = cursor - data;

    if (buffer)
    {
        delete[] buffer;
    }

    return written;
}

/**
 * @brief Fill the save header (signature, leader name, seed, slot, play time, party codes and file CRCs) and write
 * the save data after it.
 * @param data Save data buffer.
 * @return Byte count written.
 */
s32 FieldSaveData::write_save(u8* data)
{
    FieldDuration duration;
    duration.load_play_time();
    strcpy_guess(save_header.signature, (const char*)g_save_signature);
    strcpy_guess(save_header.name, get_character_name(1));
    save_header.header_crc = 0;
    save_header.data_crc = 0;
    save_header.body_size = 0;
    u32 seed;
    u8 code;

    do
    {
        seed = resident_next_random_word();
    } while (seed == 0);

    settings->save_id = seed;
    save_header.save_id = seed;
    save_header.save_number = save_number;
    written_save_number = save_header.save_number;
    save_header.play_seconds = duration.get_seconds();
    save_header.save_count = save_count;

    if (!restore_loaded)
    {
        save_header.map_index = g_field_context_ref->context->loader->map_index;

        for (s32 i = 0; i < SAVE_CHARACTER_COUNT; i++)
        {
            LibCharacterRecord* record = &characters[i];
            s32 id = record->character_id;

            if (record->stat_limit_type == 0 && id != 0)
            {
                code = id;
            }
            else
            {
                code = 0;
            }

            if (code > 0 && (character_flags(record) & 5))
            {
                code += 0x10;
            }

            save_header.party_codes[i] = code;
        }
    }
    else
    {
        save_header.map_index = loaded_header.map_index;
        save_header.play_seconds = loaded_header.play_seconds;
        memcpy_guess(save_header.name, loaded_header.name, sizeof(save_header.name));

        for (s32 i = 0; i < SAVE_CHARACTER_COUNT; i++)
        {
            save_header.party_codes[i] = loaded_header.party_codes[i];
        }
    }

    save_header.header_size = sizeof(save_header);
    u8* cursor = data;
    s32 size = write_save_body(cursor);
    save_header.body_size = size;
    cursor += size;
    s32 written = cursor - data;

    if (!restore_loaded)
    {
        save_header.icon_sys_crc = save_crc32((u8*)icon_sys_copy, sizeof(LibIconSys));
        save_header.icon_crc = save_crc32((u8*)icon_data, icon_size);
    }

    return written;
}

/**
 * @brief Delete every save header read from the card and empty the header list.
 * @param object Save state.
 */
static inline void delete_entries(FieldSaveData* object)
{
    void* entry = 0;

    while (object->headers.pop_save_header_node(&entry))
    {
        if (entry)
        {
            delete (FieldSaveHeader*)entry;
            entry = 0;
        }
    }

    object->headers.clear_save_header_nodes();
}

/**
 * @brief Read whether the settings' sealed record has its first byte set, when the record passes its checksum.
 * @param settings System settings.
 * @return Whether the decoded byte is set; zero when the checksum fails.
 */
static inline u8 settings_sealed_flag(LibSystemSettings* settings)
{
    if (settings->sealed_record.checksum != lib_compute_checksum(settings->sealed_record.key * LIB_RECORD_CHECKSUM_KEY_FACTOR,
                                                                 &settings->sealed_record,
                                                                 (u8*)&settings->sealed_record.checksum -
                                                                     (u8*)&settings->sealed_record))
    {
        return 0;
    }

    return (settings->sealed_record.unk00 ^ LIB_RECORD_XOR_BYTE) != 0;
}

extern void* g_game_state;
extern const char g_save_name_wildcard[];
extern const char g_save_number_format[];
extern char g_icon_sys_file_name[];

/**
 * @brief Set up a one-file write of the save header under the save name.
 * @param object Save state.
 * @return Always 1.
 */
u8 request_header_write(FieldSaveData* object)
{
    object->files[0].name = object->save_name;
    object->files[0].data = &object->save_header;
    object->files[0].size = sizeof(object->save_header);
    object->files[0].offset = 0;
    set_card_request(object, 1);
    return 1;
}

/**
 * @brief Pack the save data and set up its write: the pending header, the data, and the save header last.
 * @return Always 1.
 */
u8 FieldSaveData::pack_save_data()
{
    find_largest_save_count();
    written_save_number++;
    save_count++;
    memset_guess(&save_header, 0, sizeof(save_header));
    write_save(write_data);
    s32 size = scramble_save_data(write_data, data_size, 1);
    save_header.data_size = size;
    save_header.scramble_seed = scramble_seed;
    save_header.sealed_flag = 1;
    save_header.data_crc = save_crc32(write_data, size);
    save_header.header_crc = save_crc32((u8*)&save_header, sizeof(save_header));
    memcpy_guess(&pending_header, &save_header, sizeof(save_header));
    pending_header.save_id = 0;
    pending_header.header_crc = 0;
    pending_header.sealed_flag = 0;

    u8 suffix[0x40];
    memset_guess(suffix, 0, sizeof(suffix));
    suffix[0] = '-';
    sprintf_guess((char*)suffix + 1, g_save_number_format, save_number);
    field_save_set_name(this, g_save_directory_name, (const char*)suffix);

    files[0].name = save_name;
    files[0].data = &pending_header;
    files[0].size = sizeof(pending_header);
    files[0].offset = 0;

    if (size < data_size)
    {
        files[1].name = save_name;
        files[1].data = write_data;
        files[1].size = size;
        files[1].offset = sizeof(pending_header);
        files[2].name = save_name;
        files[2].data = 0;
        files[2].size = data_size - size;
        files[2].offset = size + sizeof(pending_header);
        files[3].name = save_name;
        files[3].data = &save_header;
        files[3].size = sizeof(save_header);
        files[3].offset = 0;
        set_card_request(this, 4);
    }
    else
    {
        files[1].name = save_name;
        files[1].data = write_data;
        files[1].size = data_size;
        files[1].offset = sizeof(pending_header);
        files[2].name = save_name;
        files[2].data = &save_header;
        files[2].size = sizeof(save_header);
        files[2].offset = 0;
        set_card_request(this, 3);
    }

    return 1;
}

/**
 * @brief Pack the save data and set up its write together with the icon file and the icon.sys copy: the pending
 * header, the data (all of it, and no save header, when a new file is created), the icon files, and the save header
 * last.
 * @param object Save state.
 * @return Always 1.
 */
u8 pack_save_with_icons(FieldSaveData* object)
{
    object->written_size = 0;
    object->fill_icon_sys();
    memcpy_guess(object->icon_sys_copy, object->icon_sys, sizeof(LibIconSys));
    object->icon_data = D_001B643C->buffer_slots->field_get_aligned_buffer_slot(0);
    object->icon_size = D_001B643C->buffer_slots->field_get_buffer_slot_size(0);
    object->find_largest_save_count();
    object->written_save_number++;
    object->save_count++;
    memset_guess(object->file_header, 0, sizeof(FieldSaveHeader));
    memset_guess(&object->save_header, 0, sizeof(object->save_header));
    object->write_save(object->write_data);
    s32 size = object->scramble_save_data(object->write_data, object->data_size, 1);
    object->save_header.data_size = size;
    object->save_header.scramble_seed = object->scramble_seed;
    object->save_header.sealed_flag = settings_sealed_flag(object->settings);
    object->save_header.data_crc = save_crc32(object->write_data, size);
    object->save_header.header_crc = save_crc32((u8*)&object->save_header, sizeof(object->save_header));
    memcpy_guess(object->file_header, &object->save_header, sizeof(object->save_header));

    u8 suffix[0x40];
    memset_guess(suffix, 0, sizeof(suffix));
    suffix[0] = '-';
    sprintf_guess((char*)suffix + 1, g_save_number_format, object->save_number);
    field_save_set_name(object, g_save_directory_name, (const char*)suffix);

    memcpy_guess(&object->pending_header, &object->save_header, sizeof(object->save_header));
    object->pending_header.save_id = 0;
    object->pending_header.header_crc = 0;
    object->pending_header.sealed_flag = 0;
    object->files[0].name = object->save_name;
    object->files[0].data = &object->pending_header;
    object->files[0].size = sizeof(object->pending_header);
    object->files[0].offset = 0;

    if (object->create_file)
    {
        object->files[1].name = object->save_name;
        object->files[1].data = object->write_data;
        object->files[1].size = object->data_size;
        object->files[1].offset = sizeof(object->pending_header);
        object->files[2].name = const_cast<char*>(g_save_icon_file_name);
        object->files[2].data = object->icon_data;
        object->files[2].size = object->icon_size;
        object->files[2].offset = 0;
        object->files[3].name = g_icon_sys_file_name;
        object->files[3].data = object->icon_sys_copy;
        object->files[3].size = sizeof(LibIconSys);
        object->files[3].offset = 0;
        set_card_request(object, 4);
        object->written_size = object->data_size;
    }
    else if (size < object->data_size)
    {
        object->files[1].name = object->save_name;
        object->files[1].data = object->write_data;
        object->files[1].size = size;
        object->files[1].offset = sizeof(object->pending_header);
        object->files[2].name = object->save_name;
        object->files[2].data = 0;
        object->files[2].size = object->data_size - size;
        object->files[2].offset = size + sizeof(object->pending_header);
        object->files[3].name = const_cast<char*>(g_save_icon_file_name);
        object->files[3].data = object->icon_data;
        object->files[3].size = object->icon_size;
        object->files[3].offset = 0;
        object->files[4].name = g_icon_sys_file_name;
        object->files[4].data = object->icon_sys_copy;
        object->files[4].size = sizeof(LibIconSys);
        object->files[4].offset = 0;
        object->files[5].name = object->save_name;
        object->files[5].data = &object->save_header;
        object->files[5].size = sizeof(object->save_header);
        object->files[5].offset = 0;
        set_card_request(object, 6);
        object->written_size = size;
    }
    else
    {
        object->files[1].name = object->save_name;
        object->files[1].data = object->write_data;
        object->files[1].size = object->data_size;
        object->files[1].offset = sizeof(object->pending_header);
        object->files[2].name = const_cast<char*>(g_save_icon_file_name);
        object->files[2].data = object->icon_data;
        object->files[2].size = object->icon_size;
        object->files[2].offset = 0;
        object->files[3].name = g_icon_sys_file_name;
        object->files[3].data = object->icon_sys_copy;
        object->files[3].size = sizeof(LibIconSys);
        object->files[3].offset = 0;
        object->files[4].name = object->save_name;
        object->files[4].data = &object->save_header;
        object->files[4].size = sizeof(object->save_header);
        object->files[4].offset = 0;
        set_card_request(object, 5);
        object->written_size = object->data_size;
    }

    object->save_packed = 1;
    return 1;
}

/**
 * @brief Find the largest save count among the listed save headers.
 */
void FieldSaveData::find_largest_save_count()
{
    unk105c = -1;
    written_save_number = 0;
    this->save_count = 0;
    s32 count = headers.count;

    if (count)
    {
        for (s32 index = 0; index < count; index++)
        {
            FieldSaveHeader* entry = listed_header(this, index);

            if (entry && entry->save_count > save_count)
            {
                save_count = entry->save_count;
            }
        }
    }
}

/**
 * @brief Store a name, with an optional suffix, in the object's 64-byte name buffer.
 * @param object Object owning the buffer.
 * @param name Name to copy; ignored when null or too long.
 * @param suffix Text appended after the name, or null.
 */
void set_save_name(FieldSaveData* object, const char* name, const char* suffix)
{
    field_save_set_name(object, name, suffix);
}

/**
 * @brief Perform no work.
 * @param arg Unused.
 */
void FieldSaveData::on_notify(void* arg)
{
}

/**
 * @brief Size and allocate the save data buffers, empty the header list and set the save name pattern.
 * @param object Save state.
 * @param mode Nonzero to also allocate the loaded data buffer, for saving over a loaded game.
 * @return One when the resident entries were found, otherwise zero.
 */
u8 setup_save_buffers(FieldSaveData* object, u8 mode)
{
    u8 found = object->look_up_resident_entries();

    object->data_size = 0;
    object->settings_size = 0;
    object->settings_size = SAVE_SETTINGS_SIZE;
    object->data_size += object->settings_size;
    object->data_size += SAVE_CHARACTER_COUNT * SAVE_CHARACTER_SIZE;
    object->data_size += SAVE_CHARACTER_COUNT * SAVE_ENTRY3_RECORD_SIZE;
    object->data_size += SAVE_ENTRY4_SIZE;
    object->data_size += SAVE_ENTRY6_SIZE;
    object->data_size += SAVE_ENTRY_9525090_SIZE;
    object->data_size += SAVE_GAME_STATE_SIZE;
    object->data_size += SAVE_ENTRY_76505730_SIZE;

    if (!found)
    {
        return 0;
    }

    object->icon_sys = new (0) LibIconSys;
    object->icon_sys_copy = new (0) u8[sizeof(LibIconSys)];
    object->data_buffer = new (0) u8[object->data_size];
    object->file_header = new (0) FieldSaveHeader;

    if (mode)
    {
        object->restore_loaded = 1;
        object->loaded_buffer = new (0) u8[object->data_size];
        memset_guess(object->loaded_buffer, 0, object->data_size);
        object->loaded_data = object->loaded_buffer;
    }

    memset_guess(object->icon_sys, 0, sizeof(LibIconSys));
    memset_guess(object->icon_sys_copy, 0, sizeof(LibIconSys));
    memset_guess(object->data_buffer, 0, object->data_size);
    object->write_data = object->read_data = object->data_buffer;
    field_save_clear_files(object);
    delete_entries(object);
    field_save_set_name(object, g_save_directory_name, g_save_name_wildcard);
    memset_guess(object->file_header, 0, sizeof(FieldSaveHeader));
    return 1;
}

/**
 * @brief Look up the resident entries and game state that make up the save data.
 * @return One when every entry was found, otherwise zero.
 */
s32 FieldSaveData::look_up_resident_entries()
{
    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());

    settings = (LibSystemSettings*)resident_find_entry(table, LIB_ENTRY_SYSTEM_SETTINGS);
    characters = (LibCharacterRecord*)resident_find_entry(table, 2);
    resident_entry3 = resident_find_entry(table, 3);
    resident_entry4 = resident_find_entry(table, 4);
    resident_entry6 = resident_find_entry(table, 6);
    resident_entry_9525090 = resident_find_entry(table, 0x9525090);
    game_state = g_game_state;
    resident_entry_76505730 = resident_find_entry(resident_get_entry_table(resident_get_system()), 0x76505730);

    if (settings == 0 || characters == 0 || resident_entry3 == 0 || resident_entry4 == 0 ||
        resident_entry6 == 0 || resident_entry_9525090 == 0 || game_state == 0 || resident_entry_76505730 == 0)
    {
        return 0;
    }

    return 1;
}

/**
 * @brief Report whether the menu's buffer slots, which hold the save icon, have their buffers attached.
 * @param object Unused.
 * @return Nonzero once the buffers are attached.
 */
u8 save_buffers_attached(void* object)
{
    return D_001B643C->buffer_slots->buffers_attached;
}

/**
 * @brief Delete every save header read from the card and empty the header list.
 * @param object Save state.
 */
void clear_save_headers(FieldSaveData* object)
{
    delete_entries(object);
}

/** @brief Free the buffers and the list entries. */
FieldSaveData::~FieldSaveData()
{
    if (icon_sys)
    {
        if (icon_sys)
        {
            delete icon_sys;
            icon_sys = 0;
        }
    }

    if (icon_sys_copy)
    {
        if (icon_sys_copy)
        {
            delete[] icon_sys_copy;
            icon_sys_copy = 0;
        }
    }

    if (data_buffer)
    {
        if (data_buffer)
        {
            delete[] data_buffer;
            data_buffer = 0;
        }
    }

    if (loaded_buffer)
    {
        if (loaded_buffer)
        {
            delete[] loaded_buffer;
            loaded_buffer = 0;
        }
    }

    delete_entries(this);

    if (unk10a4)
    {
        if (unk10a4)
        {
            delete[] unk10a4;
            unk10a4 = 0;
        }
    }

    if (unk1118)
    {
        if (unk1118)
        {
            delete[] unk1118;
            unk1118 = 0;
        }
    }

    if (unk111c)
    {
        if (unk111c)
        {
            delete[] unk111c;
            unk111c = 0;
        }
    }

    if (file_header)
    {
        if (file_header)
        {
            delete file_header;
            file_header = 0;
        }
    }

    if (trophy_data)
    {
        if (trophy_data)
        {
            delete trophy_data;
            trophy_data = 0;
        }
    }
}

/** @brief Clear the buffers and state, and allocate the trophy flags. */
FieldSaveData::FieldSaveData()
{
    memset_guess(&save_header, 0, sizeof(save_header));
    settings = 0;
    characters = 0;
    resident_entry3 = 0;
    resident_entry4 = 0;
    resident_entry6 = 0;
    resident_entry_9525090 = 0;
    game_state = 0;
    settings_size = 0;
    data_size = 0;
    data_buffer = 0;
    write_data = 0;
    read_data = 0;
    memset_guess(directory_storage, 0, sizeof(directory_storage));
    directory = (u8*)(((u32)directory_storage + 0x3F) & ~0x3F);
    icon_sys = 0;
    icon_sys_copy = 0;
    field_save_clear_files(this);

    save_packed = 0;
    load_requested = 0;
    unk100a = 0;
    memset_guess(save_name, 0, sizeof(save_name));
    selected_index = -1;
    directory_count = 0;
    unk105c = -1;
    save_number = -1;
    written_save_number = 0;
    save_count = 0;
    loaded_map_index = 0;
    *(unsigned __int128*)&loaded_position = 0;
    loaded_camera_angle = 0.0f;
    loaded_heading = 0.0f;
    loaded_map_flags = 0;
    bit_masks[0] = 1;
    bit_masks[1] = 2;
    bit_masks[2] = 4;
    bit_masks[3] = 8;
    bit_masks[4] = 0x10;
    bit_masks[5] = 0x20;
    bit_masks[6] = 0x40;
    bit_masks[7] = 0x80;
    unk10a0 = 0;
    unk10a4 = 0;
    memset_guess(unk10a8, 0, sizeof(unk10a8));
    unk1100 = 0;
    unk1104 = 0x40;
    unk1108 = 0x18;
    unk1100 = unk1104 + unk1108;
    unk110c = 0;
    unk1110 = 0;
    unk1114 = 0;
    unk1118 = 0;
    unk111c = 0;
    icon_data = 0;
    icon_size = 0;
    file_header = 0;
    header_requested = 0;
    unk1214 = 0;
    unk1218 = 0;
    memset_guess(&loaded_header, 0, sizeof(loaded_header));
    trophy_requested = 0;
    trophy_data = 0;
    trophy_flags.flags.resize(LIB_TROPHY_COUNT);
    trophy_flags.flags.clear();
    lib_trophy_flags_update_checksum(&trophy_flags);
    create_file = 0;
    load_size = 0;
    record_only = 1;
    memset_guess(&pending_header, 0, sizeof(pending_header));
    loaded_buffer = 0;
    loaded_data = 0;
    restore_loaded = 0;
    written_size = 0;
    owner = 0;
}

/** @brief Allocate the head node and initialize the empty list. */
FieldSaveHeaderList::FieldSaveHeaderList()
{
    head = new (0) FieldListNode;

    if (head == 0)
    {
        throw;
    }

    head->next = 0;
    count = 0;
}

/** @brief Release the list nodes and head node storage. */
FieldSaveHeaderList::~FieldSaveHeaderList()
{
    clear_save_header_nodes();

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Append a value at the tail of the list.
 * @param value Value to append.
 */
void FieldCountedList::append_save_header_node(void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        FieldListNode* tail;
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
 * @brief Unlink and delete the node at an index.
 * @param index Zero-based node index.
 * @return One when the node existed, otherwise zero.
 */
s32 FieldCountedList::remove_save_header_node(s32 index)
{
    FieldListNode* previous = head;
    FieldListNode* node = previous->next;

    if (node == 0)
    {
        return 0;
    }

    for (s32 i = 0; i < index; i++)
    {
        if (node->next == 0)
        {
            return 0;
        }

        previous = node;
        node = node->next;
    }

    previous->next = node->next;
    delete node;
    count--;
    return 1;
}

/**
 * @brief Delete every node after the head node and reset the count.
 */
void FieldCountedList::clear_save_header_nodes()
{
    FieldListNode* node = head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        FieldListNode* next = node->next;
        delete node;
        node = next;
    }

    head->next = 0;
    count = 0;
}

void* counted_list_node_at(void* object, s32 count)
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

/**
 * @brief Remove the first value from the list.
 * @param value Receives the removed value.
 * @return One when a value was removed, otherwise zero.
 */
s32 FieldCountedList::pop_save_header_node(void** value)
{
    FieldListNode* node = head->next;

    if (node != 0)
    {
        *value = node->value;
    }
    else
    {
        return 0;
    }

    head->next = node->next;
    delete node;
    count--;
    return 1;
}
