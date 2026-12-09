#include "include_asm.h"
#include "overlays/1067-00/text_00291B80.h"
#include "overlays/1067-00/text_002DA0D0.h"
#include "overlays/1067-00/text_001ED7E0.h"
#include "overlays/1067-00/text_001DED80.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "overlays/1067-00/text_0021DB80.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"


/** 0x5C-byte zeroed record stored in the resident entry table under key 0x9525090. */
struct FieldEntry291B80
{
    u8 unk00[0x5C];
};

/**
 * @brief Allocate a zeroed record and store it in the resident entry table.
 * @return The entry table's store result.
 */
extern "C" u32 func_00291B80()
{
    FieldEntry291B80* entry = ::new (0) FieldEntry291B80;
    memset_guess(entry, 0, sizeof(FieldEntry291B80));
    return resident_store_entry(resident_get_entry_table(resident_get_system()), entry, 0x9525090);
}

// TODO: FieldContextResourceLoader keeps its destructor out of line, but this one inlines it.
/** @brief Destroy the context loader state. */
inline FieldContextResourceLoader::~FieldContextResourceLoader()
{
}

// TODO: FieldHeapSceneResourceLoader keeps its destructor out of line, but this one inlines it.
/** @brief Destroy the inherited resource-loader state. */
inline FieldHeapSceneResourceLoader::~FieldHeapSceneResourceLoader()
{
}

/** @brief Destroy the loader. */
FieldClass157240::~FieldClass157240()
{
}

/**
 * @brief Mark the field context busy once, then start reads only while the field is idle.
 * @param cancel_request One requests cancellation; zero advances loading.
 */
void FieldClass157240::update_requests(s32 cancel_request)
{
    if (!unk4c)
    {
        g_field_context_ref->context->unk08->unkf5_1 = 1;
        unk4c = 1;
    }

    switch (request_state)
    {
    case 0:
    {
        if (cancel_request)
        {
            break;
        }

        if (!(g_field_context_ref->context->unk58->unk1e0 <= 0.0f))
        {
            break;
        }

        if (field_records_blocked())
        {
            break;
        }

        for (; current_request < request_count; current_request++)
        {
            if (!requests[current_request].unk16_0)
            {
                break;
            }
        }

        func_00433AA0();
        FlushCache(0);
        void* buffer = func_00433880(requests[current_request].byte_capacity + 0x80, 0);
        FieldSceneResourceRequest* record = &requests[current_request];
        record->buffer_base = (u32)buffer;
        record->unk08_0 = 0;
        start_current_read();
        break;
    }

    case 2:
        request_state = 5;
        break;
    default:
        FieldSceneResourceLoader::update_requests(cancel_request);
        break;
    case 5:
        break;
    }
}

// TODO: An unreferenced second copy of FieldSceneResourceLoader::start_current_read; nothing here calls it.
/**
 * @brief Start the request for the current record when its buffer address is nonzero.
 * @param loader Receiver of the copied method.
 */
extern "C" void func_00291E60(FieldSceneResourceLoader* loader)
{
    FieldSceneResourceRequest* record = &loader->requests[loader->current_request];

    if (record->buffer_address())
    {
        FieldClass1DD400* owner = loader;
        u32 submitted_byte_count = record->byte_capacity;
        resident_queue_resource_request(g_resource_queue, record->file_key, (void*)record->buffer_address(), 0x80000000, loader->unk28, owner, submitted_byte_count, 0, 1);
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();
        record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
        loader->request_state = 1;
        loader->callback_ready = 0;
    }
}

// TODO: An unreferenced second copy of FieldSceneResourceLoader::advance_requests; nothing here calls it.
/**
 * @brief Advance the current request and skip marked records after it finishes.
 * @param loader Receiver of the copied method.
 */
extern "C" void func_00291FD0(FieldSceneResourceLoader* loader)
{
    if (!loader->request_ready())
    {
        return;
    }

    if (loader->request_state == 1)
    {
        if (field_records_blocked())
        {
            return;
        }

        FieldSceneResourceRequest* record = &loader->requests[loader->current_request];
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();

        if (resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0))
        {
            return;
        }

        for (; loader->current_request < loader->request_count; )
        {
            loader->current_request++;

            if (!loader->requests[loader->current_request].unk16_0)
            {
                break;
            }
        }

        if (loader->current_request >= loader->request_count)
        {
            loader->request_state = 5;
        }
        else
        {
            loader->request_state = 0;
        }
    }

    loader->callback_ready = 0;
}

extern "C" void* __vt__24FieldSceneResourceLoader[];

// TODO: An unreferenced second copy of FieldSceneResourceLoader's deleting destructor; nothing here calls it. A
// destructor can't be defined twice, so this one writes the vtable pointers itself and runs the base destructors.
/**
 * @brief Release the request records, run the base destructors and free the loader when asked.
 * @param loader Loader to destroy, or null.
 * @param flags Positive to free the storage.
 * @return The loader.
 */
extern "C" FieldSceneResourceLoader* func_00292170(FieldSceneResourceLoader* loader, s16 flags)
{
    if (loader != 0)
    {
        *reinterpret_cast<void***>(loader) = __vt__24FieldSceneResourceLoader;
        *reinterpret_cast<void***>(reinterpret_cast<u8*>(loader) + 0x18) = __vt__24FieldSceneResourceLoader + 11;

        if (loader->requests)
        {
            loader->release_requests();
            delete[] loader->requests;
            loader->requests = 0;
        }

        loader->FieldResourceLoadTask::~FieldResourceLoadTask();

        if (flags > 0)
        {
            ::operator delete(loader);
        }
    }

    return loader;
}

// TODO: An unreferenced second copy of FieldSceneResourceLoader::update_requests; nothing here calls it.
/**
 * @brief Advance record requests or handle a requested cancellation.
 * @param loader Receiver of the copied method.
 * @param cancel_request One requests cancellation; zero advances reads.
 */
extern "C" void func_00292260(FieldSceneResourceLoader* loader, s32 cancel_request)
{
    switch (loader->request_state)
    {
    case 0:
        if (!cancel_request && loader->requests)
        {
            FlushCache(0);
            FieldSceneResourceRequest* record = &loader->requests[loader->current_request];
            void* buffer = field_allocate_scene_buffer(loader, (record->byte_capacity + 0x7FF) & ~0x7FF, 1);

            if (buffer)
            {
                record->buffer_base = (u32)buffer;
                record->unk08_0 = 0;
                loader->start_current_read();
            }
        }

        break;
    case 1:
        if (cancel_request == 1)
        {
            for (s32 i = 0; i < loader->request_count; i++)
            {
                FieldSceneResourceRequest* record = &loader->requests[i];
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
            }

            loader->request_state = 9;
        }
        else
        {
            FieldSceneResourceRequest* record = &loader->requests[loader->current_request];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();

            if (!resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0) && !field_records_blocked())
            {
                loader->func_001DDB30(0);
            }
        }

        break;
    case 9:
        if (!cancel_request)
        {
            loader->start_current_read();
        }

        break;
    case 10:
    {
        bool done = true;
        FieldSceneResourceRequest* records = loader->requests;

        for (s32 i = 0; i < loader->request_count; i++)
        {
            FieldSceneResourceRequest* record = &records[i];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();
            record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);

            if (record->request_address)
            {
                done = false;
            }
        }

        if (field_records_blocked())
        {
            done = false;
        }

        if (done)
        {
            for (s32 i = 0; i < loader->request_capacity; i++, records++)
            {
                records->release_buffer();
            }

            loader->current_request = 0;
            loader->request_state = 0;
        }

        break;
    }

    case 7:
    {
        bool done = true;
        FieldSceneResourceRequest* record = loader->requests;

        for (s32 i = 0; i < loader->request_count; i++, record++)
        {
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();
            record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);

            if (record->request_address)
            {
                done = false;
            }
        }

        if (field_records_blocked())
        {
            done = false;
        }

        if (done)
        {
            loader->func_001DD7B0();
        }

        break;
    }
    }

    loader->advance_requests();
}

// TODO: An unreferenced second copy of FieldSceneResourceLoader::poll_request_release; nothing here calls it.
/**
 * @brief Finish or cancel pending records.
 * @param loader Receiver of the copied method.
 * @return One if a buffer was present before cleanup, two if a buffer remains pending, otherwise zero.
 */
extern "C" s32 func_00292770(FieldSceneResourceLoader* loader)
{
    s32 result = 0;
    FieldSceneResourceRequest* records = loader->requests;

    switch (loader->request_state)
    {
    case 1:
    {
        for (s32 i = 0; i < loader->request_count; i++)
        {
            const FieldResourceRequest* record = records + i;

            if (!record->unk08_0)
            {
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
            }
        }

        loader->request_state = 10;
        break;
    }

    case 10:
        break;
    case 9:
        if (field_records_blocked())
        {
            break;
        }
    default:
    {
        for (s32 i = 0; i < loader->request_count; i++)
        {
            FieldSceneResourceRequest* record = records + i;

            if (record->buffer_address())
            {
                result = 1;
                break;
            }
        }

        for (s32 i = 0; i < loader->request_capacity; i++)
        {
            records[i].release_buffer();
        }

        loader->request_state = 0;
        loader->current_request = 0;
        break;
    }
    }

    if (result != 1)
    {
        for (s32 i = 0; i < loader->request_count; i++)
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
 * queue the object immediately through func_001DD7B0.
 * @param loader Receiver of the copied method.
 * @return One after queuing the loader for removal, otherwise zero.
 */
extern "C" s32 func_00292A20(FieldSceneResourceLoader* loader)
{
    switch (loader->request_state)
    {
    case 1:
    {
        FieldSceneResourceRequest* record = loader->requests;

        for (s32 i = 0; i < loader->request_count; i++, record++)
        {
            const FieldResourceRequest* entry = record;

            if (!entry->unk08_0)
            {
                u32 byte_count = entry->byte_capacity;
                u32 buffer_address = entry->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, entry->file_key, buffer_address, 0x80000000, byte_count, 0);
            }
        }

        loader->request_state = 7;
        break;
    }
    case 9:
    case 10:
        loader->request_state = 7;
        break;
    case 7:
        break;
    default:
        loader->func_001DD7B0();
        return 1;
    }

    return 0;
}

// TODO: An unreferenced second copy of FieldSceneResourceLoader::release_requests; nothing here calls it.
/**
 * @brief Release resources in every allocated request slot.
 * @param object Loader view containing the request array and slot capacity.
 */
extern "C" void func_00292B60(FieldLateNodes* object)
{
    for (int i = 0; i < object->count; i++)
    {
        FieldLateNode20* node = &object->nodes[i];
        node->unk00();
    }
}

// TODO: An unreferenced second copy of FieldSceneResourceLoader::func_001DDB30; nothing here calls it.
/**
 * @brief Flush the cache once and mark the request callback ready.
 * @param object Loader view containing the callback-ready flag.
 */
extern "C" void func_00292BE0(FieldLateFlag30* object)
{
    if (!object->unk30_1)
    {
        FlushCache(0);
        object->unk30_1 = 1;
    }
}

/**
 * @brief Allocate a 128-byte-aligned buffer, retrying after other listed loaders release storage.
 * @param loader Loader attached to the resource list.
 * @param size Requested buffer size in bytes.
 * @param mode Nonzero for the library allocator, zero for the resident allocator.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
extern "C" void* func_00292C30(FieldListObject* loader, u32 size, s32 mode)
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(loader->owner);

    for (s32 attempt = 0; attempt < 8; attempt++)
    {
        void* result;

        if (mode)
        {
            func_00433AA0();
            result = func_00433880(size, 128);
        }
        else
        {
            result = memalign(128, size);
        }

        if (result)
        {
            return result;
        }

        if (manager->node_count == 1 || !field_reclaim_loader_buffers(manager, loader))
        {
            break;
        }
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00291B80", func_00292D10);
