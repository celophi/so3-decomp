#include "include_asm.h"
#include "overlays/1067-00/retained_resource_loader.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/lib/heap_probe.h"

/** 0x5C-byte zeroed record stored in the resident entry table under RESIDENT_ENTRY_BATTLE_MENU_POSITIONS, which lib frees again. */
struct FieldBlockEntry
{
    u8 unk00[0x5C];
};

/**
 * @brief Allocate a zeroed record and store it in the resident entry table.
 * @return The entry table's store result.
 */
u32 create_field_block_entry()
{
    FieldBlockEntry* entry = ::new (0) FieldBlockEntry;
    memset(entry, 0, sizeof(FieldBlockEntry));
    return resident_store_entry(resident_get_entry_table(resident_get_system()), entry, RESIDENT_ENTRY_BATTLE_MENU_POSITIONS);
}

// TODO: FieldContextResourceLoader keeps its destructor out of line, but this one inlines it.
/** @brief Destroy the context loader state. */
inline FieldContextResourceLoader::~FieldContextResourceLoader()
{
}

/** @brief Destroy the loader. */
FieldInventionInfoLoader::~FieldInventionInfoLoader()
{
}

/**
 * @brief Mark the field context busy once, then start reads only while the field is idle.
 * @param must_wait One while another loader goes first, which drops a running read; zero to go on.
 */
void FieldInventionInfoLoader::update_requests(s32 must_wait)
{
    if (!paused_preload)
    {
        g_field_context_ref->context->loader->preload_paused = 1;
        paused_preload = 1;
    }

    switch (request_state)
    {
    case FIELD_REQUEST_IDLE:
    {
        if (must_wait)
        {
            break;
        }

        if (!(g_field_context_ref->context->sounds->music_delay <= 0.0f))
        {
            break;
        }

        if (resource_reads_busy())
        {
            break;
        }

        for (; current_request < request_count; current_request++)
        {
            if (!requests[current_request].is_loaded)
            {
                break;
            }
        }

        lib_settle_c_heap();
        FlushCache(0);
        void* buffer = lib_allocate_highest(requests[current_request].byte_capacity + 0x80, 0);
        FieldSceneResourceRequest* record = &requests[current_request];
        record->buffer_base = (u32)buffer;
        record->borrows_buffer = 0;
        start_current_read();
        break;
    }

    case 2:
        request_state = FIELD_REQUEST_COMPLETE;
        break;
    default:
        FieldSceneResourceLoader::update_requests(must_wait);
        break;
    case FIELD_REQUEST_COMPLETE:
        break;
    }
}

// TODO: An unreferenced second copy of FieldSceneResourceLoader::start_current_read; nothing here calls it.
/**
 * @brief Start the request for the current record when its buffer address is nonzero.
 */
void FieldSceneResourceLoader::start_current_read_copy2()
{
    FieldSceneResourceRequest* record = &requests[current_request];

    if (record->buffer_address())
    {
        FieldCallback* owner = this;
        u32 submitted_byte_count = record->byte_capacity;
        resident_queue_resource_request(g_resource_queue, record->file_key, (void*)record->buffer_address(), FIELD_RESOURCE_READ_TAG, request_priority, owner, submitted_byte_count, 0,
                                        RESIDENT_REQUEST_READ);
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();
        record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);
        request_state = FIELD_REQUEST_READING;
        callback_ready = 0;
    }
}

// TODO: An unreferenced second copy of FieldSceneResourceLoader::advance_requests; nothing here calls it.
/**
 * @brief Advance the current request and skip marked records after it finishes.
 */
void FieldSceneResourceLoader::advance_requests_copy2()
{
    if (!request_ready())
    {
        return;
    }

    if (request_state == FIELD_REQUEST_READING)
    {
        if (resource_reads_busy())
        {
            return;
        }

        FieldSceneResourceRequest* record = &requests[current_request];
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();

        if (resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0))
        {
            return;
        }

        for (; current_request < request_count; )
        {
            current_request++;

            if (!requests[current_request].is_loaded)
            {
                break;
            }
        }

        if (current_request >= request_count)
        {
            request_state = FIELD_REQUEST_COMPLETE;
        }
        else
        {
            request_state = FIELD_REQUEST_IDLE;
        }
    }

    callback_ready = 0;
}

extern void* __vt__24FieldSceneResourceLoader[];

// TODO: An unreferenced second copy of FieldSceneResourceLoader's deleting destructor; nothing here calls it. A
// destructor can't be defined twice, so this one writes the vtable pointers itself and runs the base destructors.
/**
 * @brief Release the request records, run the base destructors and free the loader when asked.
 * @param flags Positive to free the storage.
 * @return The loader.
 */
FieldSceneResourceLoader* FieldSceneResourceLoader::deleting_destructor_copy(s16 flags)
{
    if (this != 0)
    {
        *reinterpret_cast<void***>(this) = __vt__24FieldSceneResourceLoader;
        *reinterpret_cast<void***>(reinterpret_cast<u8*>(this) + 0x18) = __vt__24FieldSceneResourceLoader + 11;

        if (requests)
        {
            release_requests();
            delete[] requests;
            requests = 0;
        }

        this->FieldResourceLoadTask::~FieldResourceLoadTask();

        if (flags > 0)
        {
            ::operator delete(this);
        }
    }

    return this;
}

// TODO: An unreferenced second copy of FieldSceneResourceLoader::update_requests; nothing here calls it.
/**
 * @brief Advance record requests or handle a requested cancellation.
 * @param must_wait One while another loader goes first, which drops a running read; zero to go on.
 */
void FieldSceneResourceLoader::update_requests_copy2(s32 must_wait)
{
    switch (request_state)
    {
    case FIELD_REQUEST_IDLE:
        if (!must_wait && requests)
        {
            FlushCache(0);
            FieldSceneResourceRequest* record = &requests[current_request];
            void* buffer = allocate_scene_buffer(round_up_to_sector(record->byte_capacity), 1);

            if (buffer)
            {
                record->buffer_base = (u32)buffer;
                record->borrows_buffer = 0;
                start_current_read();
            }
        }

        break;
    case FIELD_REQUEST_READING:
        if (must_wait == 1)
        {
            for (s32 i = 0; i < request_count; i++)
            {
                FieldSceneResourceRequest* record = &requests[i];
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);
            }

            request_state = FIELD_REQUEST_CANCELLED;
        }
        else
        {
            FieldSceneResourceRequest* record = &requests[current_request];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();

            if (!resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0) && !resource_reads_busy())
            {
                on_notify(0);
            }
        }

        break;
    case FIELD_REQUEST_CANCELLED:
        if (!must_wait)
        {
            start_current_read();
        }

        break;
    case FIELD_REQUEST_RECLAIMING:
    {
        bool done = true;
        FieldSceneResourceRequest* records = requests;

        for (s32 i = 0; i < request_count; i++)
        {
            FieldSceneResourceRequest* record = &records[i];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();
            record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);

            if (record->request_address)
            {
                done = false;
            }
        }

        if (resource_reads_busy())
        {
            done = false;
        }

        if (done)
        {
            for (s32 i = 0; i < request_capacity; i++, records++)
            {
                records->release_buffer();
            }

            current_request = 0;
            request_state = FIELD_REQUEST_IDLE;
        }

        break;
    }

    case FIELD_REQUEST_REMOVING:
    {
        bool done = true;
        FieldSceneResourceRequest* record = requests;

        for (s32 i = 0; i < request_count; i++, record++)
        {
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();
            record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);

            if (record->request_address)
            {
                done = false;
            }
        }

        if (resource_reads_busy())
        {
            done = false;
        }

        if (done)
        {
            release();
        }

        break;
    }
    }

    advance_requests();
}

// TODO: An unreferenced second copy of FieldSceneResourceLoader::poll_request_release; nothing here calls it.
/**
 * @brief Finish or cancel pending records.
 * @return One if a buffer was present before cleanup, two if a buffer remains pending, otherwise zero.
 */
s32 FieldSceneResourceLoader::poll_request_release_copy2()
{
    s32 result = 0;
    FieldSceneResourceRequest* records = requests;

    switch (request_state)
    {
    case FIELD_REQUEST_READING:
    {
        for (s32 i = 0; i < request_count; i++)
        {
            const FieldResourceRequest* record = records + i;

            if (!record->borrows_buffer)
            {
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);
            }
        }

        request_state = FIELD_REQUEST_RECLAIMING;
        break;
    }

    case FIELD_REQUEST_RECLAIMING:
        break;
    case FIELD_REQUEST_CANCELLED:
        if (resource_reads_busy())
        {
            break;
        }
    default:
    {
        for (s32 i = 0; i < request_count; i++)
        {
            FieldSceneResourceRequest* record = records + i;

            if (record->buffer_address())
            {
                result = 1;
                break;
            }
        }

        for (s32 i = 0; i < request_capacity; i++)
        {
            records[i].release_buffer();
        }

        request_state = FIELD_REQUEST_IDLE;
        current_request = 0;
        break;
    }
    }

    if (result != 1)
    {
        for (s32 i = 0; i < request_count; i++)
        {
            FieldSceneResourceRequest* record = records + i;

            if (record->buffer_address())
            {
                result = 2;
                break;
            }
        }
    }

    return result;
}

// TODO: An unreferenced second copy of FieldSceneResourceLoader::request_removal; nothing here calls it.
/**
 * @brief Cancel pending reads or queue the loader for removal.
 *
 * State 1 cancels reads for records that do not borrow their buffers and
 * enters state 7. States 9 and 10 also enter state 7. That state waits for
 * update_requests to finish the reads and queue removal; other states
 * queue the object immediately through release.
 * @return One after queuing the loader for removal, otherwise zero.
 */
s32 FieldSceneResourceLoader::request_removal_copy()
{
    switch (request_state)
    {
    case FIELD_REQUEST_READING:
    {
        FieldSceneResourceRequest* record = requests;

        for (s32 i = 0; i < request_count; i++, record++)
        {
            const FieldResourceRequest* entry = record;

            if (!entry->borrows_buffer)
            {
                u32 byte_count = entry->byte_capacity;
                u32 buffer_address = entry->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, entry->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);
            }
        }

        request_state = FIELD_REQUEST_REMOVING;
        break;
    }
    case FIELD_REQUEST_CANCELLED:
    case FIELD_REQUEST_RECLAIMING:
        request_state = FIELD_REQUEST_REMOVING;
        break;
    case FIELD_REQUEST_REMOVING:
        break;
    default:
        release();
        return 1;
    }

    return 0;
}

// TODO: An unreferenced second copy of FieldSceneResourceLoader::release_requests; nothing here calls it.
/**
 * @brief Release resources in every allocated request slot.
 */
void FieldSceneResourceLoader::release_requests_copy3()
{
    for (s32 index = 0; index < request_capacity; index++)
    {
        requests[index].release_buffer();
    }
}

// TODO: An unreferenced second copy of FieldSceneResourceLoader::on_notify; nothing here calls it.
/**
 * @brief Flush the cache once and mark the request callback ready.
 * @param arg Callback argument; unused.
 */
void FieldSceneResourceLoader::on_notify_copy3(void* arg)
{
    if (!callback_ready)
    {
        FlushCache(0);
        callback_ready = 1;
    }
}

/**
 * @brief Allocate a 128-byte-aligned buffer, retrying after other listed loaders release storage.
 * @param size Requested buffer size in bytes.
 * @param mode Nonzero for the library allocator, zero for the resident allocator.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
void* FieldListObject::allocate_loader_buffer(u32 size, s32 mode)
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(owner);

    for (s32 attempt = 0; attempt < 8; attempt++)
    {
        void* result;

        if (mode)
        {
            lib_settle_c_heap();
            result = lib_allocate_highest(size, 128);
        }
        else
        {
            result = memalign(128, size);
        }

        if (result)
        {
            return result;
        }

        if (manager->node_count == 1 || !field_reclaim_loader_buffers(manager, this))
        {
            break;
        }
    }

    return 0;
}
