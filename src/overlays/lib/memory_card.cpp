#include "include_asm.h"
#include "vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "clamp.h"
#include "overlays/lib/blend_transform.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "main/resident_data.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/light_vu0.h"
#include "overlays/lib/memory_card.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/occluder_vu0.h"
#include "overlays/lib/ripple_vu0.h"
#include "overlays/lib/light_random.h"
#include "sdk/main/libkernl_00121940.h"
#include "ee.h"
#include "sdk/main/libmc_0012BB10.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "main/sound_set.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_0013C6D0.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/resource_queue.h"

/** @brief Leave the element uninitialized. */
inline LibClass173490Entry::LibClass173490Entry()
{
}

extern "C" {

/**
 * @brief Virtual slot 0x1C, first after LibListObject's.
 * @return Always four.
 */
s32 LibMemoryCard::func_slot1C()
{
    return 4;
}

/**
 * @brief Set unk54 and every unk2c entry to -1.
 * @param card Memory card object.
 */
void func_00431730(LibMemoryCard* card)
{
    card->unk54 = -1;

    for (s32 i = 0; i < 10; i++)
    {
        card->unk2c[i] = -1;
    }
}

/**
 * @brief Read an unk2c entry.
 * @param card Memory card object.
 * @param index Entry index; the check lets 10 through, which reads unk54.
 * @return The entry, or -1 when the index is out of range.
 */
s32 func_00431770(LibMemoryCard* card, s32 index)
{
    if (index < 0)
    {
        return -1;
    }

    if (index > 10)
    {
        return -1;
    }

    return card->unk2c[index];
}

/**
 * @brief Store a value from 0 to 10 in unk54.
 * @param card Memory card object.
 * @param value Value to store.
 * @return 1 once stored, 0 when the value is out of range.
 */
s32 func_004317B0(LibMemoryCard* card, s32 value)
{
    if (value < 0)
    {
        return 0;
    }

    if (value > 10)
    {
        return 0;
    }

    card->unk54 = value;
    return 1;
}

/** Separator between a card directory and a file name. */
extern "C" char D_00505930[];

/**
 * @brief Move a slot to its next step when its card command succeeded, or to status 0x10 when it failed.
 * @param record Slot record.
 */
static inline void lib_card_step(LibMemoryCardSlot* record)
{
    if (record->result >= 0)
    {
        record->status++;
    }
    else
    {
        record->status = 0x10;
    }
}

/**
 * @brief Advance a slot's file read: open, seek, read, close, then the next file of the request.
 * @param card Memory card object; a pending result index (unk54) receives the read size.
 * @param record Slot record to advance.
 */
extern "C" void func_004317F0(LibMemoryCard* card, LibMemoryCardSlot* record)
{
    LibCardFileBuffer* file = &record->request->files[record->unk44];
    s32 config = record->config;
    s32 slot = config & 0xF;

    switch (record->status & 0xF)
    {
    case 0:
        memset_guess(record->name, 0, sizeof(record->name));
        strcpy_guess(record->name, record->request->directory);
        strcat(record->name, D_00505930);
        strcat(record->name, file->name);
        record->result = sceMcOpen(config >> 4, slot, record->name, 1);
        lib_card_step(record);
        break;
    case 1:
        if (sceMcSync(1, 0, &record->result))
        {
            if (record->result >= 0)
            {
                record->fd = record->result;
                record->result = sceMcSeek(record->fd, file->offset, 0);
            }

            lib_card_step(record);
        }

        break;
    case 2:
        if (sceMcSync(1, 0, &record->result))
        {
            if (record->result >= 0)
            {
                record->result = sceMcRead(record->fd, file->data, file->size);
            }

            lib_card_step(record);
        }

        break;
    case 3:
        if (sceMcSync(1, 0, &record->result))
        {
            if (record->result >= 0)
            {
                if (card->unk54 > 0)
                {
                    card->unk2c[card->unk54] = record->result;
                    card->unk54 = 0;
                }

                record->result = sceMcClose(record->fd);
            }

            lib_card_step(record);
        }

        break;
    case 4:
        if (sceMcSync(1, 0, &record->result))
        {
            if (record->unk44 == record->request->file_count - 1)
            {
                record->status = 0x18;
            }
            else
            {
                record->unk44++;
                record->status = 0x30;
            }
        }

        break;
    }
}

/**
 * @brief Advance a slot's file write: enter (or make) the request's directory, then open, seek, write, close each
 *        file; a file without data only has its size reserved by seeking.
 * @param card Memory card object; unk24 is the open mode, unk28 is set when the request finishes.
 * @param record Slot record to advance.
 */
extern "C" void func_00431AB0(LibMemoryCard* card, LibMemoryCardSlot* record)
{
    LibCardFileBuffer* file = &record->request->files[record->unk44];
    s32 config = record->config;
    s32 slot = config & 0xF;

    switch (record->status & 0xF)
    {
    case 0:
        if (sceMcChdir(config >> 4, slot, record->request->directory, 0) == 0)
        {
            record->status++;
        }

        break;
    case 1:
        if (sceMcSync(1, 0, &record->result))
        {
            if (record->result >= 0)
            {
                record->result = sceMcChdir(config >> 4, slot, D_00505930, 0);
            }
            else if (record->result == -4)
            {
                record->result = sceMcMkdir(config >> 4, slot, record->request->directory);
            }

            lib_card_step(record);
        }

        break;
    case 2:
        if (sceMcSync(1, 0, &record->result))
        {
            if (record->result >= 0)
            {
                memset_guess(record->name, 0, sizeof(record->name));
                strcpy_guess(record->name, record->request->directory);
                strcat(record->name, D_00505930);
                strcat(record->name, file->name);
                record->result = sceMcOpen(config >> 4, slot, record->name, card->unk24);
            }

            lib_card_step(record);
        }

        break;
    case 3:
        if (sceMcSync(1, 0, &record->result))
        {
            if (record->result >= 0)
            {
                record->fd = record->result;
                record->result = sceMcSeek(record->result, file->offset, 0);
            }

            lib_card_step(record);
        }

        break;
    case 4:
        if (sceMcSync(1, 0, &record->result))
        {
            if (record->result >= 0)
            {
                if (file->data == 0)
                {
                    record->result = sceMcSeek(record->fd, file->size, 0);
                }
                else
                {
                    record->result = sceMcWrite(record->fd, file->data, file->size);
                }
            }

            lib_card_step(record);
        }

        break;
    case 5:
        if (sceMcSync(1, 0, &record->result))
        {
            if (record->result >= 0)
            {
                record->result = sceMcClose(record->fd);
            }

            lib_card_step(record);
        }

        break;
    case 6:
        if (sceMcSync(1, 0, &record->result))
        {
            if (record->unk44 == record->request->file_count - 1)
            {
                record->status = 0x18;
                card->unk28 = 1;
            }
            else
            {
                record->unk44++;
                record->status = 0x42;
            }
        }

        break;
    }
}

/**
 * @brief Advance a slot's file read.
 * @param card Memory card object.
 * @param record Slot record to advance.
 */
extern "C" void func_004317F0(LibMemoryCard* card, LibMemoryCardSlot* record);

/**
 * @brief Advance a slot's card check.
 * @param card Memory card object.
 * @param record Slot record to advance.
 */
extern "C" void func_00432090(LibMemoryCard* card, LibMemoryCardSlot* record);

/** @brief Advance the current slot's command; a card command that fails to start sets the slot's status to 0x18. */
void LibMemoryCard::update()
{
    LibMemoryCardSlot* record = &slots[unk1e];
    s32 slot = record->config & 0xF;

    switch (record->status & ~0xF)
    {
    case 0x10:
        func_00432090(this, record);
        break;
    case 0x20:
        if (sceMcFormat(record->config >> 4, slot) == 0)
        {
            record->status = 0x18;
        }

        break;
    case 0x30:
        func_004317F0(this, record);
        break;
    case 0x40:
        func_00431AB0(this, record);
        break;
    case 0x60:
        if (sceMcGetDir(record->config >> 4, slot, record->name, record->unk7C, record->unk78,
                        reinterpret_cast<void*>((reinterpret_cast<u32>(record->buffer) + 0x3F) & ~0x3F)) == 0)
        {
            record->status = 0x18;
        }

        break;
    case 0xC0:
        if (sceMcSetFileInfo(record->config >> 4, slot, record->name, record->buffer, record->unk78) == 0)
        {
            record->status = 0x18;
        }

        break;
    }
}

/**
 * @brief Find a slot that can start a file operation: the card library is set up, the slot is open, its card is
 *        ready and its last operation finished.
 * @param card Memory card object.
 * @param slot Slot index.
 * @return The slot's record, or null.
 */
static inline LibMemoryCardSlot* lib_memory_card_idle_slot(LibMemoryCard* card, u32 slot)
{
    LibMemoryCardSlot* record;

    if (!card->initialized || slot >= LIB_MEMORY_CARD_SLOT_COUNT)
    {
        return 0;
    }

    record = &card->slots[slot];

    if (record->card_state != LIB_MEMORY_CARD_STATE_READY)
    {
        return 0;
    }

    if ((record->status & LIB_MEMORY_CARD_STATUS_GROUP_MASK) != LIB_MEMORY_CARD_STATUS_DONE)
    {
        return 0;
    }

    if (!(record->state_flags & LIB_MEMORY_CARD_SLOT_OPEN))
    {
        return 0;
    }

    return record;
}

/**
 * @brief Start an operation: an idle slot takes it as its status, a running one queues it in the busy byte.
 * @param record Slot record.
 * @param operation Operation code.
 */
static inline void lib_memory_card_start_operation(LibMemoryCardSlot* record, u8 operation)
{
    if (record->status == LIB_MEMORY_CARD_STATUS_DONE)
    {
        record->status = operation;
    }
    else
    {
        record->busy = operation;
    }
}

/**
 * @brief Start looking for a file on the card in a slot.
 * @param card Memory card object.
 * @param slot Slot index.
 * @param name File to look for.
 * @param unk7C Stored in the slot at 0x7C.
 * @param unk78 Stored in the slot at 0x78.
 * @param buffer Buffer the probe reads into; it is aligned to 64 bytes first.
 * @return 0 once started, -1 when the slot can't start an operation.
 */
s32 lib_memory_card_probe_file(LibMemoryCard* card, u32 slot, const char* name, s32 unk7C, s32 unk78, u8* buffer)
{
    LibMemoryCardSlot* record = lib_memory_card_idle_slot(card, slot);

    if (!record)
    {
        return -1;
    }

    lib_memory_card_start_operation(record, LIB_MEMORY_CARD_OP_PROBE_FILE);
    record->result = 0;
    record->buffer = reinterpret_cast<u8*>((reinterpret_cast<u32>(buffer) + 63) & ~63);
    record->unk78 = unk78;
    record->unk7C = unk7C;
    strncpy_guess(record->name, name, sizeof(record->name));
    return 0;
}

/**
 * @brief Advance a slot's card check: start reading the card info, wait for it, or wait for the running command.
 * @param card Memory card object.
 * @param record Slot record to advance.
 */
void func_00432090(LibMemoryCard* card, LibMemoryCardSlot* record)
{
    s32 result = -1;
    s32 config = record->config;
    s32 port = config & 0xF;

    switch (record->status & 0xF)
    {
        case 0:
            if (!(record->state_flags & 1))
            {
                if (!(record->state_flags & 4))
                {
                    if (sceMcGetInfo(config >> 4, port, &record->card_state, &record->free_space, &record->formatted) == 0)
                    {
                        record->status++;
                    }
                }
                else if (sceMcGetInfo(config >> 4, port, &record->card_state, 0, 0) == 0)
                {
                    record->status++;
                }
            }
            else
            {
                memset_guess(record, 0, sizeof(LibMemoryCardSlot));
            }

            break;

        case 1:
            if (sceMcSync(1, 0, &result))
            {
                if (result == 0)
                {
                    record->state_flags |= 4;
                }
                else
                {
                    record->state_flags &= ~4;
                }

                if (!record->busy)
                {
                    record->status--;
                }
                else
                {
                    record->status = record->busy;
                    record->busy = 0;
                }

                if (card->unk1e == 1 && !card->ready)
                {
                    card->ready = 1;
                }

                card->unk1e++;

                if (card->unk1e >= 2)
                {
                    card->unk1e = 0;
                }
            }

            break;

        case 8:
            if (sceMcSync(1, 0, &record->result))
            {
                record->state_flags &= ~4;
                record->status = LIB_MEMORY_CARD_STATUS_DONE;
            }

            break;
    }
}

/**
 * @brief Read the result of a slot's last operation.
 * @param card Memory card object.
 * @param slot Slot index.
 * @param result Receives the result when one is ready; cleared first. May be null.
 * @return 1 with a result, 0 while the slot is busy or its status has no result, -1 when the card library isn't set
 *         up or the slot doesn't exist.
 */
s32 lib_memory_card_get_result(LibMemoryCard* card, s32 slot, s32* result)
{
    if (result)
    {
        *result = 0;
    }

    if (!card->initialized || slot >= LIB_MEMORY_CARD_SLOT_COUNT)
    {
        return -1;
    }

    if (card->slots[slot].busy)
    {
        return 0;
    }

    u8 status = card->slots[slot].status;

    if (status != 0 && (status & LIB_MEMORY_CARD_STATUS_GROUP_MASK) != LIB_MEMORY_CARD_STATUS_DONE)
    {
        return 0;
    }

    if (result)
    {
        *result = card->slots[slot].result;
    }

    return 1;
}

/**
 * @brief Start a file transfer on the card in a slot.
 * @param card Memory card object.
 * @param slot Slot index.
 * @param request Files to transfer; the slot keeps the pointer until it finishes.
 * @return 0 once started, -1 when the slot can't start an operation.
 */
s32 lib_memory_card_start_transfer(LibMemoryCard* card, u32 slot, LibCardFileRequest* request)
{
    LibMemoryCardSlot* record = lib_memory_card_idle_slot(card, slot);

    if (!record)
    {
        return -1;
    }

    lib_memory_card_start_operation(record, LIB_MEMORY_CARD_OP_TRANSFER);
    record->result = 0;
    record->unk44 = 0;
    record->request = request;
    return 0;
}

/**
 * @brief Start operation 0xC0 on the card in a slot for a named file.
 * @param card Memory card object.
 * @param slot Slot index.
 * @param name File name, copied into the slot.
 * @param unk78 Stored in the slot at 0x78.
 * @param buffer Stored as the slot's buffer, without aligning it.
 * @return 0 once started, -1 when the slot can't start an operation.
 */
s32 func_004323E0(LibMemoryCard* card, u32 slot, const char* name, s32 unk78, u8* buffer)
{
    LibMemoryCardSlot* record = lib_memory_card_idle_slot(card, slot);

    if (!record)
    {
        return -1;
    }

    lib_memory_card_start_operation(record, LIB_MEMORY_CARD_OP_C0);
    record->result = 0;
    record->buffer = buffer;
    record->unk78 = unk78;
    strncpy_guess(record->name, name, sizeof(record->name));
    return 0;
}

/**
 * @brief Start operation 0x40 on the card in a slot for a file request.
 * @param card Memory card object.
 * @param slot Slot index.
 * @param request Files to work on; the slot keeps the pointer until it finishes.
 * @return 0 once started, -1 when the slot can't start an operation.
 */
s32 func_004324D0(LibMemoryCard* card, u32 slot, LibCardFileRequest* request)
{
    LibMemoryCardSlot* record = lib_memory_card_idle_slot(card, slot);

    if (!record)
    {
        return -1;
    }

    lib_memory_card_start_operation(record, LIB_MEMORY_CARD_OP_40);
    record->result = 0;
    record->unk44 = 0;
    record->request = request;
    return 0;
}

/**
 * @brief Start operation 0x20 on the card in a slot.
 * @param card Memory card object.
 * @param slot Slot index.
 * @return 0 once started, -1 when the slot can't start an operation.
 */
s32 func_004325A0(LibMemoryCard* card, u32 slot)
{
    LibMemoryCardSlot* record = lib_memory_card_idle_slot(card, slot);

    if (!record)
    {
        return -1;
    }

    lib_memory_card_start_operation(record, LIB_MEMORY_CARD_OP_20);
    record->result = 0;
    return 0;
}

/**
 * @brief Open a slot that isn't running anything: clear its record and mark it open.
 * @param card Memory card object.
 * @param slot Slot index.
 * @param enabled Low bit goes to bit 4 of the slot's config.
 * @param flags Low two bits go to bits 0-1 of the slot's config.
 */
void lib_memory_card_open_slot(LibMemoryCard* card, s32 slot, u32 enabled, u32 flags)
{
    LibMemoryCardSlot* record;

    if (!card->initialized || slot < 0 || slot >= LIB_MEMORY_CARD_SLOT_COUNT)
    {
        return;
    }

    record = &card->slots[slot];

    if (record->status)
    {
        return;
    }

    memset_guess(record, 0, sizeof(LibMemoryCardSlot));
    record->config = ((enabled & 1) << 4) | (flags & 3);
    record->status = LIB_MEMORY_CARD_STATUS_DONE;
    record->state_flags = LIB_MEMORY_CARD_SLOT_OPEN;
}

/**
 * @brief Set the card's word at 0x24.
 * @param card Memory card.
 * @param value New value.
 */
void func_00432710(LibMemoryCard* card, u32 value)
{
    card->unk24 = value;
}

/** Static storage the card's slot records are carved from: both records plus room to align them. */
extern "C" u8 lib_memory_card_slot_storage[];

/**
 * @brief Set up the card library and the slot records, then add the card to an update list.
 * @param card Memory card object.
 * @param list List to add the card to, or null.
 * @return 1 once set up, 0 when it already was or the card library failed to start.
 */
s32 lib_memory_card_init(LibMemoryCard* card, LibUpdateList* list)
{
    if (card->initialized || sceMcInit() != 0)
    {
        return 0;
    }

    card->slot_storage = lib_memory_card_slot_storage;

    if (!card->slot_storage)
    {
        return 0;
    }

    memset_guess(card->slot_storage, 0, LIB_MEMORY_CARD_SLOT_COUNT * sizeof(LibMemoryCardSlot) + 64);
    card->slots = reinterpret_cast<LibMemoryCardSlot*>((reinterpret_cast<u32>(card->slot_storage) + 63) & ~63);
    card->initialized = 1;
    card->unk1e = 0;

    if (list)
    {
        list->append_node(card, -1);
    }

    return 1;
}

/** @brief Wait for the card command in progress, then detach and queue the object once the library is set up. */
void LibMemoryCard::destroy()
{
    s32 command;
    s32 result;

    if (!sceMcSync(1, &command, &result))
    {
        sceMcSync(0, &command, &result);
    }

    if (initialized)
    {
        lib_object_detach_owner(this);
        resident_enqueue_object(g_resident_release_queues, this);
    }
}

/** @brief Destroy the memory card object. */
LibMemoryCard::~LibMemoryCard()
{
}

/** @brief Initialize the memory card object. */
LibMemoryCard::LibMemoryCard()
{
    slots = 0;
    slot_storage = 0;
    initialized = 0;
    unk1e = 0;
    ready = 0;
    unk24 = 0x202;
    unk28 = 0;
    unk54 = -1;

    for (s32 i = 0; i < 10; i++)
    {
        unk2c[i] = -1;
    }
}
}
