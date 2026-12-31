#include "include_asm.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/memory_card.h"
#include "overlays/1067-00/save_data.h"
#include "overlays/1067-00/menu_resources.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/system_settings.h"
#include "main/utility.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/release_queue.h"
#include "main/resident_data.h"
#include "main/input.h"
#include "overlays/1067-00/field_duration.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/MapManager.h"
#include "overlays/1067-00/credits.h"
#include "overlays/1067-00/BattleSwitcher.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/ChessManager.h"
#include "overlays/1067-00/FldScenario.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/dma_queue.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transitions.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/render_buffer.h"
#include "main/archive.h"
#include "main/resource_queue.h"
#include "overlays/lib/field_runtime.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/CharacterManager.h"

extern const char g_cmcinheritmanager_cpp_name[];
extern const char g_save_directory_prefix[];
extern const char g_save_directory_wildcard[];

extern u8 setup_save_buffers(FieldSaveData* object, u8 mode);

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
 * @return LIB_CARD_SLOT_1 and LIB_CARD_SLOT_2 bits for the ready slots, or zero while the card object isn't ready.
 */
u16 FieldSaveLoadTask::get_ready_slots() const
{
    LibMemoryCardSlot* slots;
    u16 mask;

    if (!card->ready)
    {
        return 0;
    }

    slots = card->slots;
    mask = 0;

    if (slots[0].card_type == LIB_MEMORY_CARD_TYPE_PS2)
    {
        mask |= LIB_CARD_SLOT_1;
    }

    if (slots[1].card_type == LIB_MEMORY_CARD_TYPE_PS2)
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

        result = card->start_read(slot, get_file_request(save_data));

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
            card->set_open_mode(SCE_WRONLY);
            save_data->create_file = 0;
            result = save_data->pack_save_data();
        }

        if (!result)
        {
            return -1;
        }

        result = card->start_write(slot, get_file_request(save_data));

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
            card->set_open_mode(SCE_CREAT | SCE_WRONLY);
        }

        break;
    }

    return result;
}

enum
{
    SAVE_MAX_FILES = 50
};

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
    SAVE_RESULT_NO_MATCH = -2,
    SAVE_RESULT_BAD_MATCH = -3,
    SAVE_RESULT_NO_CARD = -10,
    SAVE_RESULT_NO_SAVES = -12
};

/** @brief Run the card state machine: probe the card, read every save header, then load the matching save. */
void FieldSaveLoadTask::update()
{
    if (card && card->ready && slot != -1)
    {
        s32 card_type = this->card_type;

        if (finished != 1)
        {
            s32 previous = card_type;
            card_type = card->slots[slot].card_type;

            if (card_type != (s16)previous)
            {
                this->card_type = card_type;
                step = SAVE_TASK_PROBE;
            }
        }

        s32 result = 0;

        switch ((u16)step)
        {
        case SAVE_TASK_IDLE:
            break;

        case SAVE_TASK_PROBE:
            if (card_type != LIB_MEMORY_CARD_TYPE_PS2)
            {
                record_slot_result(slot, SAVE_RESULT_NO_CARD);
                break;
            }

            if (!card->slots[slot].formatted)
            {
                record_slot_result(slot, SAVE_RESULT_UNFORMATTED);
                break;
            }

            if (card->start_list_directory(slot, directory_pattern, 0, SAVE_MAX_FILES, save_data->directory) != -1)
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

                if (card->start_read(slot, get_file_request(save_data)) == 0)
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
                FieldSaveHeader* header = new (328, g_cmcinheritmanager_cpp_name) FieldSaveHeader;
                memset(header, 0, sizeof(*header));
                memcpy(header, save_data->files[0].data, sizeof(*header));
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

                    if (card->start_read(slot, get_file_request(save_data)) == 0)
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
                        if (is_header_valid(save_data, get_save_header(save_data, found_index)) != 0)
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
            object->card_type = -1;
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
            object->card_type = -1;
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
            object->card_type = -1;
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
    else if (!single_slot)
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
    card = new (90, g_cmcinheritmanager_cpp_name) LibMemoryCard;

    if (!card)
    {
        debug_report_error(92, g_cmcinheritmanager_cpp_name, 0xFF98, 0, 0, 0, 0);
        return 0;
    }

    card->init(g_update_list);
    card->open_slot(0, 0, 0);
    card->open_slot(1, 1, 0);
    save_data = new (99, g_cmcinheritmanager_cpp_name) FieldSaveData;

    if (!save_data)
    {
        debug_report_error(101, g_cmcinheritmanager_cpp_name, 0xFF98, 0, 0, 0, 0);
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

    strcpy(directory_pattern, g_save_directory_prefix);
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
    card_type = -1;
    memset(directory_pattern, 0, sizeof(directory_pattern));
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
    single_slot = 0;
    settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS);
    save_id = settings->save_id;
    header_index = 0;
    found_save = 0;
    transfer_result = -1;
    found_save_number = -1;
    found_index = -1;
}
