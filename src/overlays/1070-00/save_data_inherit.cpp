#include "include_asm.h"
#include "overlays/1070-00/text_00305890.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/memory_card.h"
#include "overlays/1067-00/save_data.h"
#include "overlays/1067-00/buffer_slots.h"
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
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/credits.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/1067-00/script_object.h"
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

s32 func_0030A180(void* object)
{
    return 4;
}

u8 func_0030A190(const FieldTwoSlotState* object)
{
    return object->unk66;
}

s16 func_0030A1A0(const FieldTwoSlotState* object, s32 index)
{
    return object->unk5e[index];
}

void func_0030A1B0(FieldTwoSlotState* object, s16 index)
{
    object->unk64 = index;
    object->unk5e[object->unk64] = -1;
    object->unk5c[object->unk64] = 0;
    object->unk7c = 0;
    object->unk80 = 0;
    object->unk66 = 0;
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/save_data_inherit", func_0030A450);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/save_data_inherit", func_0030ABC0);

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
    settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS);
    save_id = settings->save_id;
    header_index = 0;
    found_save = 0;
    transfer_result = -1;
    found_save_number = -1;
    found_index = -1;
}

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
