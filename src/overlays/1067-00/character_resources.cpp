#include "include_asm.h"
#include "main/archive.h"
#include "main/resident_data.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/transitions.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/1067-00/character_resources.h"

/** File offset and size of one range in a field resource file. */
struct FieldResourceRange
{
    u32 offset;
    u32 byte_count;
};

extern "C" FieldResourceRange D_30A1A0[];

/**
 * @brief Measure the largest free heap block.
 * @return Free bytes.
 */
extern "C" s32 func_004339F0();

/** @brief Release the scene-resource records and destroy the inherited loader. */
inline FieldClass152270::~FieldClass152270()
{
    release_requests();
}

/** @brief Release the loader. */
FieldClass1521C0::~FieldClass1521C0()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 2.
 */
s32 FieldClass152270::get_default_list_kind()
{
    return 2;
}

/**
 * @brief Once the bundle is read, copy its first block to a fresh buffer and add a 'CHAR' block loader for it to
 *        the field's resource list, then finish; run the base update.
 * @param cancel_request Nonzero cancels; forwarded to the base update.
 */
void FieldClass1521C0::update_requests(s32 cancel_request)
{
    if (!unk3c)
    {
        return;
    }

    switch (request_state)
    {
    case 2:
    {
        FieldArchive* bundle = reinterpret_cast<FieldArchive*>(requests->buffer_address());
        void* previous_heap = resident_exchange_allocation_heap(0);
        u8* copy = new (0) u8[bundle->entries[0].size + 0x80];
        resident_exchange_allocation_heap(previous_heap);
        memcpy_guess(reinterpret_cast<void*>((reinterpret_cast<u32>(copy) + 0x7F) & ~0x7F),
                     reinterpret_cast<u8*>(bundle) + bundle->entries[0].offset,
                     bundle->entries[0].size);
        requests->release_buffer();
        FieldClass150DF0* block = new (0) FieldClass150DF0;

        if (!block)
        {
            return;
        }

        FieldArchiveEntry* record = &bundle->entries[0];
        s32 key = unk38;
        u32 resource_key = record->key;
        u32 kind = record->kind;
        block->allocation = copy;
        block->kind = kind;
        block->resource_key = resource_key & 0x0FFFFFFF;
        block->unk49_0 = false;
        block->started = false;
        block->key = key;
        reinterpret_cast<FieldClass150E10*>(g_field_context_ref->context->unk2c)->append_node(block, -1);
        request_state = 5;

        if (completion_callback)
        {
            completion_callback->func_001DDB30(0);
        }

        break;
    }
    }

    FieldClass152270::update_requests(cancel_request);
}

/**
 * @brief Add a 'CHAR' block loader for the loader's current bundle block to the field's resource list.
 * @param loader Loader whose current block is added.
 * @param data Block data: the part buffer when streamed, else the finished allocation.
 * @param streamed Nonzero marks the block as a stream to decode.
 */
extern "C" void func_0021EB00(FieldClass152220* loader, void* data, s32 streamed)
{
    FlushCache(0);
    u8* bundle = reinterpret_cast<u8*>(loader->requests->buffer_address());
    FieldClass150DF0* block = new (0) FieldClass150DF0;
    FieldArchiveEntry* record = reinterpret_cast<FieldArchiveEntry*>(bundle + 0x10) + loader->unk44;
    u32 resource_key = record->key & 0x7FFFFFFF;
    s32 key = loader->unk38;
    u32 kind = record->kind;

    if (streamed)
    {
        block->buffer = data;
    }
    else
    {
        block->allocation = data;
    }

    block->kind = kind;
    block->resource_key = resource_key & 0x0FFFFFFF;
    block->unk49_0 = false;
    block->started = streamed;
    block->key = key;
    reinterpret_cast<FieldClass150E10*>(g_field_context_ref->context->unk2c)->append_node(block, -1);
}

/**
 * @brief Step the loader to its bundle's next block: finish (release the bundle unless kept, tell the
 *        completion callback) after the last one, else go back to state 3.
 * @param loader Loader to advance.
 */
static inline void advance_block(FieldClass152220* loader)
{
    FlushCache(0);
    u8* bundle = reinterpret_cast<u8*>(loader->requests->buffer_address());
    loader->unk44++;

    if (reinterpret_cast<s32*>(bundle)[1] <= loader->unk44)
    {
        if (!loader->unk2f)
        {
            loader->requests->release_buffer();
        }

        loader->request_state = 5;

        if (loader->completion_callback)
        {
            loader->completion_callback->func_001DDB30(0);
        }
    }
    else
    {
        loader->request_state = 3;
    }
}

/**
 * @brief Load the bundle's blocks one at a time: flagged blocks are copied and handed to a block loader to
 *        decode, the rest are stream-decoded here over several updates; run the base update.
 * @param cancel_request One cancels a pending start; zero starts loading.
 */
void FieldClass152220::update_requests(s32 cancel_request)
{
    if (!unk3c)
    {
        return;
    }

    switch (request_state)
    {
    case 6:
        if (cancel_request == 1)
        {
            break;
        }
    case 2:
        unk44 = 0;

        if (!cancel_request)
        {
            request_state = 3;
        }
        else
        {
            request_state = 6;
            break;
        }
    case 3:
    {
        u8* bundle = reinterpret_cast<u8*>(requests->buffer_address());
        u8* copy;
        void* heap;
        u8* source = bundle + (reinterpret_cast<FieldArchiveEntry*>(bundle + 0x10) + unk44)->offset;

        if ((reinterpret_cast<FieldArchiveEntry*>(bundle + 0x10) + unk44)->key & 0x80000000)
        {
            heap = resident_exchange_allocation_heap(0);
            copy = new (0) u8[(reinterpret_cast<FieldArchiveEntry*>(bundle + 0x10) + unk44)->size];
            resident_exchange_allocation_heap(heap);

            if (!copy)
            {
                field_reclaim_loader_buffers(static_cast<FieldResourceLoaderList*>(owner), this);
                return;
            }

            memcpy_guess(copy, source, (reinterpret_cast<FieldArchiveEntry*>(bundle + 0x10) + unk44)->size);
            func_0021EB00(this, copy, 1);
            advance_block(this);
            break;
        }

        FlushCache(0);
        u8 reclaimed = 0;

        if (func_004339F0() < 0x100000)
        {
            reclaimed = field_reclaim_loader_buffers(static_cast<FieldResourceLoaderList*>(owner), this);
        }

        void* previous_heap = resident_exchange_allocation_heap(0);
        u8* buffer = resident_allocate_decode_buffer(g_resident_resource_decoder, reinterpret_cast<ResidentResourceHeader*>(source), 0, 1);
        resident_exchange_allocation_heap(previous_heap);

        if (!buffer && reclaimed)
        {
            buffer = resident_allocate_decode_buffer(g_resident_resource_decoder, reinterpret_cast<ResidentResourceHeader*>(source), 0, 1);
        }

        unk40 = buffer;

        if (!unk40)
        {
            return;
        }

        resident_start_stream_decode(g_resident_resource_decoder, &unk48, reinterpret_cast<ResidentResourceHeader*>(source),
                                     reinterpret_cast<u8*>((reinterpret_cast<u32>(unk40) + 0x7F) & ~0x7F), 0);
        request_state = 4;
    }
    case 4:
        if (resident_continue_stream_decode(g_resident_resource_decoder, &unk48, func_002910D0(g_field_context_ref)))
        {
            func_0021EB00(this, unk40, 0);
            advance_block(this);
            unk40 = 0;
        }

        break;
    }

    FieldClass152270::update_requests(cancel_request);
}

/** @brief Release every request slot, then drop the scene's resource entry for this loader's key. */
void FieldClass152270::release_requests()
{
    field_release_scene_resource_requests(reinterpret_cast<FieldLateNodes*>(this));
    func_00201CF0(g_field_context_ref->context->unk2c, unk38);
}

/** @brief Queue the first request as a ranged read when the loader has a file offset, else start a whole-file read. */
void FieldClass152270::start_current_read()
{
    u32 offset = *static_cast<u32*>(unk3c);

    if (offset)
    {
        FieldSceneResourceRequest* record = requests;
        u32 submitted_byte_count = record->byte_capacity;
        FieldClass1DD400* owner = this;
        resident_queue_resource_range_request(g_resource_queue, record->file_key, (void*)record->buffer_address(), offset >> 11, submitted_byte_count, 0x80000000, -1, owner);
        u32 byte_count = requests->byte_capacity;
        u32 buffer_address = requests->buffer_address();
        requests->request_address = resident_find_resource_request(g_resource_queue, requests->file_key, buffer_address, 0x80000000, byte_count, 0);
        request_state = 1;
    }
    else
    {
        FieldSceneResourceLoader::start_current_read();
    }
}

/**
 * @brief Allocate the scene-resource buffer or advance an existing read.
 * @param cancel_request Nonzero prevents a new read and is forwarded for an active read.
 */
void FieldClass152270::update_requests(s32 cancel_request)
{
    switch (request_state)
    {
    case 0:
    {
        ResidentContext* context = g_field_context_ref->context;

        if (!context->unkdd.unk4 && !context->unkde_1 && !cancel_request)
        {
            FieldResourceRange* range = static_cast<FieldResourceRange*>(unk3c);

            if (range->offset)
            {
                requests->set_capacity(range->byte_count);
            }
            else
            {
                requests->set_capacity(resident_get_resource_size(g_resource_archive, requests->file_key));
            }

            FlushCache(0);
            void* buffer = func_00433880((requests->byte_capacity + 0x7FF) & ~0x7FF, 0x80);

            if (!buffer)
            {
                field_reclaim_loader_buffers(static_cast<FieldResourceLoaderList*>(owner), this);
                return;
            }

            FieldSceneResourceRequest* record = requests;
            record->buffer_base = reinterpret_cast<u32>(buffer);
            record->unk08_0 = 0;
            start_current_read();
        }

        break;
    }
    default:
        FieldSceneResourceLoader::update_requests(cancel_request);
        break;
    }

    if (request_state == 5)
    {
        lib_object_detach_owner(this);
        static_cast<FieldClass1522C0*>(g_field_context_ref->context->unk34)->append_node(this, -1);
    }
}

/** @brief Consume the ready flag and enter state two after resident requests finish. */
void FieldClass152270::advance_requests()
{
    if (request_ready())
    {
        callback_ready = 0;

        if (request_state == 1 && !field_records_blocked())
        {
            request_state = 2;
        }
    }
}

/**
 * @brief Point a scene-resource loader at one file range of the current field's resource.
 * @param loader Loader to set up.
 * @param key Range index, also kept as the loader's key.
 * @return Always 1.
 */
s32 func_0021F530(FieldClass152270* loader, s32 key)
{
    loader->load_kind = 0;
    s32 index = g_field_context_ref->context->unk08->unkb8;

    FieldResourceRange* range;

    if (D_303CB0[index].range_count <= key)
    {
        range = 0;
    }
    else
    {
        range = &D_30A1A0[key + D_303CB0[index].first_range];
    }

    loader->unk3c = range;

    if (loader->unk30_0)
    {
        if (loader->requests != 0)
        {
            delete[] loader->requests;
        }

        loader->requests = new (0) FieldSceneResourceRequest[1];
    }
    else
    {
        void* previous_heap = resident_exchange_allocation_heap(g_field_context_ref->context->unk6c);

        if (loader->requests != 0)
        {
            delete[] loader->requests;
        }

        loader->requests = new (0) FieldSceneResourceRequest[1];
        resident_exchange_allocation_heap(previous_heap);
    }

    loader->request_capacity = 1;
    loader->requests->file_key = D_303CB0[index].file_key + 1;
    loader->unk38 = key;
    return 1;
}

/** @brief Initialize the inherited record state. */
FieldSceneResourceRequest::FieldSceneResourceRequest()
{
}

/**
 * @brief Release the requests of every loader in the manager's list.
 * @param manager Loader manager.
 */
extern "C" void func_0021F760(FieldClass1522C0* manager)
{
    FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&manager->sentinel);

    for (;;)
    {
        node = node->unk08;

        if (!node || reinterpret_cast<FieldClass150060*>(&manager->sentinel) == node)
        {
            break;
        }

        static_cast<FieldClass152270*>(node)->release_requests();
    }
}

/** @brief Update the loaders, then run and drop the completion callback once every loader has finished. */
void FieldClass1522C0::update()
{
    update_nodes();

    if (unk90 != 0)
    {
        bool finished = true;
        FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&sentinel);

        for (;;)
        {
            node = node->unk08;

            if (reinterpret_cast<FieldClass150060*>(&sentinel) == node)
            {
                break;
            }

            if (static_cast<FieldClass152270*>(node)->request_state < 5)
            {
                finished = false;
            }
        }

        if (finished)
        {
            unk90->func_001DDB30(0);
            unk90 = 0;
        }
    }
}

/**
 * @brief Release every loader's requests and move the loaders to the field's loader list.
 * @param manager Loader manager.
 */
extern "C" void func_0021F860(FieldClass1522C0* manager)
{
    FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&manager->sentinel)->unk08;

    for (;;)
    {
        FieldClass152270* loader = static_cast<FieldClass152270*>(node);

        if (!node || reinterpret_cast<FieldClass150060*>(&manager->sentinel) == node)
        {
            break;
        }

        node = node->unk08;
        loader->release_requests();
        loader->request_state = 0;
        lib_object_detach_owner(loader);
        static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30)->append_node(loader, -1);
    }
}

/**
 * @brief Find a node by key and invoke its release handler.
 * @param manager Node-list manager.
 * @param key Key to search.
 * @param unused Unused third argument.
 */
void func_0021F900(void* manager, u32 key, u32 unused)
{
    FieldClass152270* loader = static_cast<FieldClass1522C0*>(manager)->find_loader(key);

    if (loader != 0)
    {
        loader->request_removal();
    }
}

/**
 * @brief Report the state byte of the callback registered for a key.
 * @param manager Callback manager.
 * @param key Callback key.
 * @param unused Unused.
 * @return The callback's state byte at offset 0x15, or 0xFE when no callback has the key.
 */
u8 func_0021F960(void* manager, u32 key, u32 unused)
{
    FieldClass152270* loader = static_cast<FieldClass1522C0*>(manager)->find_loader(key);

    if (loader == 0)
    {
        return 0xFE;
    }

    return loader->request_state;
}

/** @brief Release the byte-buffer loader. */
FieldClass152220::~FieldClass152220()
{
}

/** @brief Destroy the field node and its secondary list. */
FieldClass1522C0::~FieldClass1522C0()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldClass1522C0::get_default_list_kind()
{
    return 3;
}

/** @brief Detach this node and queue it for release. */
void FieldClass1522C0::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}
