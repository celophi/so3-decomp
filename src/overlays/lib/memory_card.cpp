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
inline LibVectorEntry::LibVectorEntry()
{
}

/**
 * @brief Virtual slot 0x1C, first after LibListObject's.
 * @return Always four.
 */
s32 LibMemoryCard::func_slot1C()
{
    return 4;
}

/** @brief Forget every recorded read size and stop recording. */
void LibMemoryCard::reset_read_sizes()
{
    read_size_index = -1;

    for (s32 i = 0; i < LIB_MEMORY_CARD_READ_SIZE_COUNT; i++)
    {
        read_sizes[i] = -1;
    }
}

/**
 * @brief Get a recorded read size.
 * @param index Index the size was recorded under; the check lets 10 through, which reads the record index.
 * @return Byte count of that read, or -1 when the index is out of range or nothing was recorded.
 */
s32 LibMemoryCard::get_read_size(s32 index)
{
    if (index < 0)
    {
        return -1;
    }

    if (index > LIB_MEMORY_CARD_READ_SIZE_COUNT)
    {
        return -1;
    }

    return read_sizes[index];
}

/**
 * @brief Record the byte count of the next file read under an index.
 * @param index Index from 0 to 10; zero records nothing.
 * @return 1 once set, 0 when the index is out of range.
 */
s32 LibMemoryCard::record_next_read_size(s32 index)
{
    if (index < 0)
    {
        return 0;
    }

    if (index > LIB_MEMORY_CARD_READ_SIZE_COUNT)
    {
        return 0;
    }

    read_size_index = index;
    return 1;
}

/** Separator between a card directory and a file name. */
extern char g_lib_card_path_separator[];

/**
 * @brief Move a slot to its next step when its card command succeeded, or back to its card check when it failed.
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
        record->status = LIB_MEMORY_CARD_STATUS_DONE;
    }
}

/**
 * @brief Advance a slot's file read: open, seek, read, close each file of the request.
 * @param record Slot record to advance.
 */
void LibMemoryCard::update_read(LibMemoryCardSlot* record)
{
    LibCardFileBuffer* file = &record->request->files[record->file_index];
    s32 config = record->config;
    s32 slot = config & 0xF;

    switch (record->status & 0xF)
    {
    case 0:
        memset(record->name, 0, sizeof(record->name));
        strcpy(record->name, record->request->directory);
        strcat(record->name, g_lib_card_path_separator);
        strcat(record->name, file->name);
        record->result = sceMcOpen(config >> 4, slot, record->name, SCE_RDONLY);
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
                if (read_size_index > 0)
                {
                    read_sizes[read_size_index] = record->result;
                    read_size_index = 0;
                }

                record->result = sceMcClose(record->fd);
            }

            lib_card_step(record);
        }

        break;
    case 4:
        if (sceMcSync(1, 0, &record->result))
        {
            if (record->file_index == record->request->file_count - 1)
            {
                record->status = LIB_MEMORY_CARD_STATUS_FINISHING;
            }
            else
            {
                record->file_index++;
                record->status = LIB_MEMORY_CARD_OP_READ;
            }
        }

        break;
    }
}

/**
 * @brief Advance a slot's file write: enter (or make) the request's directory, then open, seek, write, close each
 *        file; a file without data only has its size reserved by seeking.
 * @param record Slot record to advance.
 */
void LibMemoryCard::update_write(LibMemoryCardSlot* record)
{
    LibCardFileBuffer* file = &record->request->files[record->file_index];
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
                record->result = sceMcChdir(config >> 4, slot, g_lib_card_path_separator, 0);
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
                memset(record->name, 0, sizeof(record->name));
                strcpy(record->name, record->request->directory);
                strcat(record->name, g_lib_card_path_separator);
                strcat(record->name, file->name);
                record->result = sceMcOpen(config >> 4, slot, record->name, open_mode);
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
            if (record->file_index == record->request->file_count - 1)
            {
                record->status = LIB_MEMORY_CARD_STATUS_FINISHING;
                write_finished = 1;
            }
            else
            {
                record->file_index++;
                record->status = LIB_MEMORY_CARD_OP_WRITE + 2;
            }
        }

        break;
    }
}

/** @brief Advance the current slot's command; a card command that fails to start finishes the operation at once. */
void LibMemoryCard::update()
{
    LibMemoryCardSlot* record = &slots[polled_slot];
    s32 slot = record->config & 0xF;

    switch (record->status & ~0xF)
    {
    case LIB_MEMORY_CARD_STATUS_DONE:
        update_card_check(record);
        break;
    case LIB_MEMORY_CARD_OP_FORMAT:
        if (sceMcFormat(record->config >> 4, slot) == 0)
        {
            record->status = LIB_MEMORY_CARD_STATUS_FINISHING;
        }

        break;
    case LIB_MEMORY_CARD_OP_READ:
        update_read(record);
        break;
    case LIB_MEMORY_CARD_OP_WRITE:
        update_write(record);
        break;
    case LIB_MEMORY_CARD_OP_GET_DIR:
        if (sceMcGetDir(record->config >> 4, slot, record->name, record->directory_mode, record->count_or_flags,
                        reinterpret_cast<void*>((reinterpret_cast<u32>(record->entries) + 0x3F) & ~0x3F)) == 0)
        {
            record->status = LIB_MEMORY_CARD_STATUS_FINISHING;
        }

        break;
    case LIB_MEMORY_CARD_OP_SET_FILE_INFO:
        if (sceMcSetFileInfo(record->config >> 4, slot, record->name, record->entries, record->count_or_flags) == 0)
        {
            record->status = LIB_MEMORY_CARD_STATUS_FINISHING;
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

    if (record->card_type != LIB_MEMORY_CARD_TYPE_PS2)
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
 * @brief Start listing the card directory entries that match a name (sceMcGetDir) in a slot; the result is the number
 *        of entries read.
 * @param slot Slot index.
 * @param pattern Directory or file name pattern.
 * @param mode Zero to start a listing, nonzero to continue it.
 * @param max_entries Most entries to read.
 * @param entries Entry table the listing goes to; it is aligned to 64 bytes first.
 * @return 0 once started, -1 when the slot can't start an operation.
 */
s32 LibMemoryCard::start_list_directory(u32 slot, const char* pattern, s32 mode, s32 max_entries, u8* entries)
{
    LibMemoryCardSlot* record = lib_memory_card_idle_slot(this, slot);

    if (!record)
    {
        return -1;
    }

    lib_memory_card_start_operation(record, LIB_MEMORY_CARD_OP_GET_DIR);
    record->result = 0;
    record->entries = reinterpret_cast<u8*>((reinterpret_cast<u32>(entries) + 63) & ~63);
    record->count_or_flags = max_entries;
    record->directory_mode = mode;
    strncpy(record->name, pattern, sizeof(record->name));
    return 0;
}

/**
 * @brief Advance a slot's card check: start reading the card info, wait for it, or wait for the running command.
 * @param record Slot record to advance.
 */
void LibMemoryCard::update_card_check(LibMemoryCardSlot* record)
{
    s32 result = -1;
    s32 config = record->config;
    s32 slot = config & 0xF;

    switch (record->status & 0xF)
    {
        case 0:
            if (!(record->state_flags & 1))
            {
                if (!(record->state_flags & LIB_MEMORY_CARD_SLOT_SAME_CARD))
                {
                    if (sceMcGetInfo(config >> 4, slot, &record->card_type, &record->free_space, &record->formatted) == 0)
                    {
                        record->status++;
                    }
                }
                else if (sceMcGetInfo(config >> 4, slot, &record->card_type, 0, 0) == 0)
                {
                    record->status++;
                }
            }
            else
            {
                memset(record, 0, sizeof(LibMemoryCardSlot));
            }

            break;

        case 1:
            if (sceMcSync(1, 0, &result))
            {
                if (result == 0)
                {
                    record->state_flags |= LIB_MEMORY_CARD_SLOT_SAME_CARD;
                }
                else
                {
                    record->state_flags &= ~LIB_MEMORY_CARD_SLOT_SAME_CARD;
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

                if (polled_slot == 1 && !ready)
                {
                    ready = 1;
                }

                polled_slot++;

                if (polled_slot >= 2)
                {
                    polled_slot = 0;
                }
            }

            break;

        case 8:
            if (sceMcSync(1, 0, &record->result))
            {
                record->state_flags &= ~LIB_MEMORY_CARD_SLOT_SAME_CARD;
                record->status = LIB_MEMORY_CARD_STATUS_DONE;
            }

            break;
    }
}

/**
 * @brief Read the result of a slot's last operation.
 * @param slot Slot index.
 * @param result Receives the result when one is ready; cleared first. May be null.
 * @return 1 with a result, 0 while the slot is busy or its status has no result, -1 when the card library isn't set
 *         up or the slot doesn't exist.
 */
s32 LibMemoryCard::get_result(s32 slot, s32* result)
{
    if (result)
    {
        *result = 0;
    }

    if (!initialized || slot >= LIB_MEMORY_CARD_SLOT_COUNT)
    {
        return -1;
    }

    if (slots[slot].busy)
    {
        return 0;
    }

    u8 status = slots[slot].status;

    if (status != 0 && (status & LIB_MEMORY_CARD_STATUS_GROUP_MASK) != LIB_MEMORY_CARD_STATUS_DONE)
    {
        return 0;
    }

    if (result)
    {
        *result = slots[slot].result;
    }

    return 1;
}

/**
 * @brief Start reading a file request's files from the card in a slot.
 * @param slot Slot index.
 * @param request Files to read; the slot keeps the pointer until it finishes.
 * @return 0 once started, -1 when the slot can't start an operation.
 */
s32 LibMemoryCard::start_read(u32 slot, LibCardFileRequest* request)
{
    LibMemoryCardSlot* record = lib_memory_card_idle_slot(this, slot);

    if (!record)
    {
        return -1;
    }

    lib_memory_card_start_operation(record, LIB_MEMORY_CARD_OP_READ);
    record->result = 0;
    record->file_index = 0;
    record->request = request;
    return 0;
}

/**
 * @brief Start changing a file's information (sceMcSetFileInfo) on the card in a slot.
 * @param slot Slot index.
 * @param name File name, copied into the slot.
 * @param flags Which parts of the information to change.
 * @param info New information, a directory entry; not aligned.
 * @return 0 once started, -1 when the slot can't start an operation.
 */
s32 LibMemoryCard::start_set_file_info(u32 slot, const char* name, s32 flags, u8* info)
{
    LibMemoryCardSlot* record = lib_memory_card_idle_slot(this, slot);

    if (!record)
    {
        return -1;
    }

    lib_memory_card_start_operation(record, LIB_MEMORY_CARD_OP_SET_FILE_INFO);
    record->result = 0;
    record->entries = info;
    record->count_or_flags = flags;
    strncpy(record->name, name, sizeof(record->name));
    return 0;
}

/**
 * @brief Start writing a file request's files to the card in a slot, making the directory when it's missing.
 * @param slot Slot index.
 * @param request Files to write; the slot keeps the pointer until it finishes.
 * @return 0 once started, -1 when the slot can't start an operation.
 */
s32 LibMemoryCard::start_write(u32 slot, LibCardFileRequest* request)
{
    LibMemoryCardSlot* record = lib_memory_card_idle_slot(this, slot);

    if (!record)
    {
        return -1;
    }

    lib_memory_card_start_operation(record, LIB_MEMORY_CARD_OP_WRITE);
    record->result = 0;
    record->file_index = 0;
    record->request = request;
    return 0;
}

/**
 * @brief Start formatting the card in a slot.
 * @param slot Slot index.
 * @return 0 once started, -1 when the slot can't start an operation.
 */
s32 LibMemoryCard::start_format(u32 slot)
{
    LibMemoryCardSlot* record = lib_memory_card_idle_slot(this, slot);

    if (!record)
    {
        return -1;
    }

    lib_memory_card_start_operation(record, LIB_MEMORY_CARD_OP_FORMAT);
    record->result = 0;
    return 0;
}

/**
 * @brief Open a slot that isn't running anything: clear its record and mark it open.
 * @param slot Slot index.
 * @param port Card port; its low bit goes to bit 4 of the slot's config.
 * @param card_slot Card slot on that port; its low two bits go to bits 0-1 of the slot's config.
 */
void LibMemoryCard::open_slot(s32 slot, u32 port, u32 card_slot)
{
    LibMemoryCardSlot* record;

    if (!initialized || slot < 0 || slot >= LIB_MEMORY_CARD_SLOT_COUNT)
    {
        return;
    }

    record = &slots[slot];

    if (record->status)
    {
        return;
    }

    memset(record, 0, sizeof(LibMemoryCardSlot));
    record->config = ((port & 1) << 4) | (card_slot & 3);
    record->status = LIB_MEMORY_CARD_STATUS_DONE;
    record->state_flags = LIB_MEMORY_CARD_SLOT_OPEN;
}

/**
 * @brief Set the mode writes open their files with.
 * @param mode sceMcOpen mode flags.
 */
void LibMemoryCard::set_open_mode(u32 mode)
{
    open_mode = mode;
}

/** Static storage the card's slot records are carved from: both records plus room to align them. */
extern u8 lib_memory_card_slot_storage[];

/**
 * @brief Set up the card library and the slot records, then add the card to an update list.
 * @param list List to add the card to, or null.
 * @return 1 once set up, 0 when it already was or the card library failed to start.
 */
s32 LibMemoryCard::init(LibUpdateList* list)
{
    if (initialized || sceMcInit() != 0)
    {
        return 0;
    }

    slot_storage = lib_memory_card_slot_storage;

    if (!slot_storage)
    {
        return 0;
    }

    memset(slot_storage, 0, LIB_MEMORY_CARD_SLOT_COUNT * sizeof(LibMemoryCardSlot) + 64);
    slots = reinterpret_cast<LibMemoryCardSlot*>((reinterpret_cast<u32>(slot_storage) + 63) & ~63);
    initialized = 1;
    polled_slot = 0;

    if (list)
    {
        list->append_node(this, -1);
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
    polled_slot = 0;
    ready = 0;
    open_mode = SCE_CREAT | SCE_WRONLY;
    write_finished = 0;
    read_size_index = -1;

    for (s32 i = 0; i < LIB_MEMORY_CARD_READ_SIZE_COUNT; i++)
    {
        read_sizes[i] = -1;
    }
}
