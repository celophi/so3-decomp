#include "include_asm.h"
#include "overlays/1067-00/text_0025E420.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/text_00257750.h"
#include "overlays/1067-00/text_001ED7E0.h"
#include "overlays/1067-00/text_001DED80.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "overlays/1067-00/text_0021DB80.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libkernl_00121940.h"


/**
 * @brief Report whether a list traversal has reached a null link.
 * @param node Traversal link to inspect.
 * @return True when the link is null.
 */
static inline bool null_node(const FieldClass150060* node)
{
    if (node)
    {
        return false;
    }

    return true;
}

/**
 * @brief Ask every listed type-1 loader to remove itself.
 * @return True when every type-1 loader was queued for removal.
 */
extern "C" bool func_0025E420()
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30);
    FieldClass150060* current;
    FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&static_cast<LibUpdateList&>(*manager))->unk08;
    bool result = true;

    for (;;)
    {
        current = node;

        if (null_node(node) || static_cast<void*>(&static_cast<LibUpdateList&>(*manager)) == node)
        {
            break;
        }

        node = node->unk08;

        if (static_cast<FieldResourceLoadTask*>(current)->get_load_kind() == 1 &&
            !static_cast<FieldResourceLoadTask*>(current)->request_removal())
        {
            result = false;
        }
    }

    return result;
}

extern "C" FieldLinkGround* D_001B61B4;
extern "C" u32 D_001B65AC;
extern "C" u32 D_001B651C;
extern "C" u32 D_001B6548;

/** @brief Stop the loader, release its buffers and worker thread, and clear the global ground hooks. */
FieldClass153CD0::~FieldClass153CD0()
{
    func_00258860(this, 0, 0);
    delete[] unk4c;
    unk4c = 0;
    delete unk58;
    unk58 = 0;
    D_001B61B4 = 0;
    D_001B65AC = 0;
    D_001B651C = 0;
    D_001B6548 = 0;
    D_001B654C = 0;
}

/** @brief Clear the loader state, create its semaphore and install its ground test as the link-system hook. */
FieldClass153CD0::FieldClass153CD0()
{
    current_object = 0;
    unke0 = 0;
    unke4 = 0;
    unke8 = 0;
    unkec = 0;
    unk4c = 0;
    unk58 = 0;
    unkcc[0] = 0;
    unkcc[1] = 0;
    unkcc[2] = 0;
    unkcc[3] = 0;
    unkf5_1 = false;
    unkf5_2 = false;
    unkf5_1 = false;
    unkf5_0 = false;
    unk60_0 = false;
    unk60_3 = false;
    unkf5_4 = false;
    unkf5_5 = false;
    unkb8 = 0;
    unkbc = 0;
    unkf3 = 0;
    unkf4 = 0;
    ground.unk44 = 0;
    unk54 = 0;
    unkf1 = 0;
    semaphore.create(1, 1);
    D_001B61B4 = &ground;
}

/**
 * @brief Report ground at height zero under any raised point, with a fixed push depth.
 * @param point Point to test.
 * @param height Receives zero when the point is raised or NaN.
 * @param depth Receives 0.05 when the point is raised or NaN.
 * @return One for a raised or NaN point, otherwise zero.
 */
s32 FieldLinkGround::test(const FieldVec4A* point, float* height, float* depth)
{
    if (!(point->y <= 0.0f))
    {
        *height = 0.0f;
        *depth = 0.05f;
        return 1;
    }

    return 0;
}

/** @brief Free the font image unless it is shared, then the packet. */
FieldPacketDrawer::~FieldPacketDrawer()
{
    if (!shared_font)
    {
        delete font_image;
    }

    delete packet;
}

/**
 * @brief Report this object's default list kind.
 * @return Always 16.
 */
s32 FieldClass153CB0::get_default_list_kind()
{
    return 16;
}

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 FieldClass153CD0::get_default_list_kind()
{
    return 4;
}

/** @brief Detach this object and add it to the resident release queue. */
void FieldClass153CD0::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

// TODO: An unreferenced second copy of FieldSceneResourceLoader::start_current_read; the class it belonged to
// here is unknown.
/**
 * @brief Start the request for the current record when its buffer address is nonzero.
 * @param loader Receiver of the copied method.
 */
extern "C" void func_0025E960(FieldSceneResourceLoader* loader)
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

extern "C" void* __vt__22FieldResourcePreloader[];

// TODO: An unreferenced second copy of FieldResourcePreloader's deleting destructor; nothing here calls it. A
// destructor can't be defined twice, so this one writes the vtable pointers itself and runs the base destructors.
/**
 * @brief Release the request records, run the base destructors and free the preloader when asked.
 * @param preloader Preloader to destroy, or null.
 * @param flags Positive to free the storage.
 * @return The preloader.
 */
extern "C" FieldResourcePreloader* func_0025EAD0(FieldResourcePreloader* preloader, s16 flags)
{
    if (preloader != 0)
    {
        *reinterpret_cast<void***>(preloader) = __vt__22FieldResourcePreloader;
        *reinterpret_cast<void***>(reinterpret_cast<u8*>(preloader) + 0x18) = __vt__22FieldResourcePreloader + 11;

        if (preloader->requests)
        {
            preloader->release_requests();
            delete[] preloader->requests;
            preloader->requests = 0;
        }

        preloader->FieldResourceLoadTask::~FieldResourceLoadTask();

        if (flags > 0)
        {
            ::operator delete(preloader);
        }
    }

    return preloader;
}

// TODO: An unreferenced second copy of FieldResourcePreloader::request_removal; the class it belonged to
// here is unknown.
/**
 * @brief Cancel pending reads or queue the preloader for removal.
 *
 * State 1 cancels reads for records that do not borrow their buffers and
 * enters state 7. States 9 and 10 also enter state 7. That state waits for
 * update_requests to finish the reads and queue removal; other states
 * queue the object immediately through func_001DD7B0.
 * @param preloader Receiver of the copied method.
 * @return One after queuing the preloader for removal, otherwise zero.
 */
extern "C" s32 func_0025EBC0(FieldResourcePreloader* preloader)
{
    switch (preloader->request_state)
    {
    case 1:
    {
        FieldPreloadRequest* record = preloader->requests;

        for (s32 i = 0; i < preloader->request_count; i++, record++)
        {
            const FieldResourceRequest* entry = record;

            if (!entry->unk08_0)
            {
                u32 byte_count = entry->byte_capacity;
                u32 buffer_address = entry->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, entry->file_key, buffer_address, 0x80000000, byte_count, 0);
            }
        }

        preloader->request_state = 7;
        break;
    }
    case 9:
    case 10:
        preloader->request_state = 7;
        break;
    case 7:
        break;
    default:
        preloader->func_001DD7B0();
        return 1;
    }

    return 0;
}

/**
 * @brief Release resources in every allocated request slot.
 * @param object Loader view containing the request array and slot capacity.
 */
extern "C" void func_0025ED00(FieldLateNodes* object)
{
    for (int i = 0; i < object->count; i++)
    {
        FieldLateNode20* node = &object->nodes[i];
        node->unk00();
    }
}

/**
 * @brief Flush the cache once and mark the request callback ready.
 * @param object Loader view containing the callback-ready flag.
 */
extern "C" void func_0025ED80(FieldLateFlag30* object)
{
    if (!object->unk30_1)
    {
        FlushCache(0);
        object->unk30_1 = 1;
    }
}

// TODO: An unreferenced second copy of FieldResourcePreloader::start_current_read; the class it belonged to
// here is unknown.
/**
 * @brief Queue a read into the current request's buffer.
 *
 * A missing buffer leaves the request unchanged. Otherwise keeps the resident
 * queue slot in request_address, enters state 1 and clears callback_ready.
 * @param preloader Receiver of the copied method.
 */
extern "C" void func_0025EDD0(FieldResourcePreloader* preloader)
{
    FieldPreloadRequest* record = &preloader->requests[preloader->current_request];

    if (record->buffer_address())
    {
        FieldClass1DD400* owner = preloader;
        u32 submitted_byte_count = record->byte_capacity;
        resident_queue_resource_request(g_resource_queue, record->file_key, (void*)record->buffer_address(), 0x80000000, preloader->request_priority, owner, submitted_byte_count, 0, 1);
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();
        record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
        preloader->request_state = 1;
        preloader->callback_ready = 0;
    }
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
extern "C" FieldSceneResourceLoader* func_0025EF40(FieldSceneResourceLoader* loader, s16 flags)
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

// TODO: An unreferenced second copy of FieldResourcePreloader::request_removal; the class it belonged to
// here is unknown.
/**
 * @brief Cancel pending reads or queue the preloader for removal.
 *
 * State 1 cancels reads for records that do not borrow their buffers and
 * enters state 7. States 9 and 10 also enter state 7. That state waits for
 * update_requests to finish the reads and queue removal; other states
 * queue the object immediately through func_001DD7B0.
 * @param preloader Receiver of the copied method.
 * @return One after queuing the preloader for removal, otherwise zero.
 */
extern "C" s32 func_0025F030(FieldResourcePreloader* preloader)
{
    switch (preloader->request_state)
    {
    case 1:
    {
        FieldPreloadRequest* record = preloader->requests;

        for (s32 i = 0; i < preloader->request_count; i++, record++)
        {
            const FieldResourceRequest* entry = record;

            if (!entry->unk08_0)
            {
                u32 byte_count = entry->byte_capacity;
                u32 buffer_address = entry->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, entry->file_key, buffer_address, 0x80000000, byte_count, 0);
            }
        }

        preloader->request_state = 7;
        break;
    }
    case 9:
    case 10:
        preloader->request_state = 7;
        break;
    case 7:
        break;
    default:
        preloader->func_001DD7B0();
        return 1;
    }

    return 0;
}

/**
 * @brief Release resources in every allocated request slot.
 * @param object Loader view containing the request array and slot capacity.
 */
extern "C" void func_0025F170(FieldLateNodes* object)
{
    for (int i = 0; i < object->count; i++)
    {
        FieldLateNode20* node = &object->nodes[i];
        node->unk00();
    }
}

/**
 * @brief Flush the cache once and mark the request callback ready.
 * @param object Loader view containing the callback-ready flag.
 */
extern "C" void func_0025F1F0(FieldLateFlag30* object)
{
    if (!object->unk30_1)
    {
        FlushCache(0);
        object->unk30_1 = 1;
    }
}

/**
 * @brief Find the first record of a kind whose buffer address is nonzero.
 * @param loader Loader whose records are searched.
 * @param kind Record kind to find.
 * @return The record, or null when none qualifies.
 */
extern "C" FieldSceneResourceRequest* func_0025F240(FieldSceneResourceLoader* loader, u8 kind)
{
    for (s32 i = 0; i < loader->request_count; i++)
    {
        if (loader->requests[i].kind == kind && loader->requests[i].buffer_address())
        {
            return &loader->requests[i];
        }
    }

    return 0;
}

// TODO: An unreferenced second copy of FieldSceneResourceLoader::poll_request_release; the class it belonged to
// here is unknown.
/**
 * @brief Finish or cancel pending records.
 * @param loader Receiver of the copied method.
 * @return One if a buffer was present before cleanup, two if a buffer remains pending, otherwise zero.
 */
extern "C" s32 func_0025F2F0(FieldSceneResourceLoader* loader)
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

// TODO: An unreferenced second copy of FieldSceneResourceLoader::update_requests; the class it belonged to
// here is unknown.
/**
 * @brief Advance record requests or handle a requested cancellation.
 * @param loader Receiver of the copied method.
 * @param cancel_request One requests cancellation; zero advances reads.
 */
extern "C" void func_0025F5A0(FieldSceneResourceLoader* loader, s32 cancel_request)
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

// TODO: An unreferenced second copy of FieldSceneResourceLoader::advance_requests; the class it belonged to
// here is unknown.
/**
 * @brief Advance the current request and skip marked records after it finishes.
 * @param loader Receiver of the copied method.
 */
extern "C" void func_0025FAB0(FieldSceneResourceLoader* loader)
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

// TODO: An unreferenced second copy of FieldResourcePreloader::poll_request_release; the class it belonged to
// here is unknown.
/**
 * @brief Finish or cancel pending record requests and report their remaining state.
 * @param preloader Receiver of the copied method.
 * @return One when cancelled storage remains, two when requests remain, or zero otherwise.
 */
extern "C" s32 func_0025FC50(FieldResourcePreloader* preloader)
{
    s32 result = 0;
    FieldPreloadRequest* records = preloader->requests;

    switch (preloader->request_state)
    {
    case 1:
    {
        for (s32 i = 0; i < preloader->request_count; i++)
        {
            const FieldResourceRequest* record = records + i;

            if (!record->unk08_0)
            {
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
            }
        }

        preloader->request_state = 10;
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
        for (s32 i = 0; i < preloader->request_count; i++)
        {
            FieldPreloadRequest* record = records + i;

            if (record->buffer_address())
            {
                result = 1;
                break;
            }
        }

        for (s32 i = 0; i < preloader->request_capacity; i++)
        {
            records[i].release_buffer();
        }

        preloader->request_state = 0;
        preloader->current_request = 0;
        break;
    }
    }

    if (result != 1)
    {
        for (s32 i = 0; i < preloader->request_count; i++)
        {
            FieldPreloadRequest* record = records + i;

            if (record->buffer_address())
            {
                result = 2;
                break;
            }
        }
    }

    return result;
}

// TODO: An unreferenced second copy of FieldResourcePreloader::update_requests; the class it belonged to
// here is unknown.
/**
 * @brief Advance resource reads or wait for their cancellation and cleanup.
 * @param preloader Receiver of the copied method.
 * @param flag One to request cancellation, zero to continue loading.
 */
extern "C" void func_0025FF00(FieldResourcePreloader* preloader, s32 flag)
{
    switch (preloader->request_state)
    {
    case 0:
        if (!flag && preloader->requests)
        {
            FlushCache(0);
            FieldPreloadRequest* record = &preloader->requests[preloader->current_request];
            void* buffer = field_allocate_preload_buffer(preloader, (record->byte_capacity + 0x7FF) & ~0x7FF, 1);

            if (buffer)
            {
                record->buffer_base = (u32)buffer;
                record->unk08_0 = 0;
                preloader->start_current_read();
            }
        }

        break;
    case 1:
        if (flag == 1)
        {
            for (s32 i = 0; i < preloader->request_count; i++)
            {
                FieldPreloadRequest* record = &preloader->requests[i];
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
            }

            preloader->request_state = 9;
        }
        else
        {
            FieldPreloadRequest* record = &preloader->requests[preloader->current_request];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();

            if (!resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0) && !field_records_blocked())
            {
                preloader->func_001DDB30(0);
            }
        }

        break;
    case 9:
        if (!flag)
        {
            preloader->start_current_read();
        }

        break;
    case 10:
    {
        bool done = true;
        FieldPreloadRequest* records = preloader->requests;

        for (s32 i = 0; i < preloader->request_count; i++)
        {
            FieldPreloadRequest* record = &records[i];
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
            for (s32 i = 0; i < preloader->request_capacity; i++, records++)
            {
                records->release_buffer();
            }

            preloader->current_request = 0;
            preloader->request_state = 0;
        }

        break;
    }
    case 7:
    {
        bool done = true;
        FieldPreloadRequest* record = preloader->requests;

        for (s32 i = 0; i < preloader->request_count; i++, record++)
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
            preloader->func_001DD7B0();
        }

        break;
    }
    }

    preloader->advance_requests();
}

// TODO: An unreferenced second copy of FieldResourcePreloader::advance_requests; the class it belonged to
// here is unknown.
/**
 * @brief Advance past the completed read and skip requests marked as finished.
 * @param preloader Receiver of the copied method.
 */
extern "C" void func_00260410(FieldResourcePreloader* preloader)
{
    if (!preloader->callback_ready)
    {
        return;
    }

    if (preloader->request_state == 1)
    {
        if (field_records_blocked())
        {
            return;
        }

        FieldPreloadRequest* record = &preloader->requests[preloader->current_request];
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();

        if (resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0))
        {
            return;
        }

        for (; preloader->current_request < preloader->request_count;)
        {
            preloader->current_request++;

            if (!preloader->requests[preloader->current_request].unk16_0)
            {
                break;
            }
        }

        if (preloader->current_request >= preloader->request_count)
        {
            preloader->request_state = 5;
        }
        else
        {
            preloader->request_state = 0;
        }
    }

    preloader->callback_ready = 0;
}

/**
 * @brief Allocate a 128-byte-aligned buffer, retrying after other listed loaders release storage.
 * @param loader Loader attached to the resource list.
 * @param size Requested buffer size in bytes.
 * @param mode Nonzero for the library allocator, zero for the resident allocator.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
extern "C" void* func_002605B0(FieldListObject* loader, u32 size, s32 mode)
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

/**
 * @brief Allocate a 128-byte-aligned buffer, retrying after other listed loaders release storage.
 * @param loader Loader attached to the resource list.
 * @param size Requested buffer size in bytes.
 * @param mode Nonzero for the library allocator, zero for the resident allocator.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
extern "C" void* func_00260690(FieldListObject* loader, u32 size, s32 mode)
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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0025E420", func_00260790);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0025E420", func_002607A0);
