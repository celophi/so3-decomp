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

extern FieldResourceRange g_field_resource_ranges[];

/**
 * @brief Measure the largest free heap block.
 * @return Free bytes.
 */
s32 func_004339F0();

/** @brief Release the scene-resource records and destroy the inherited loader. */
inline FieldRangeLoader::~FieldRangeLoader()
{
    release_requests();
}

/** @brief Release the loader. */
FieldSingleBlockLoader::~FieldSingleBlockLoader()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 2.
 */
s32 FieldRangeLoader::get_default_list_kind()
{
    return 2;
}

/**
 * @brief Once the bundle is read, copy its first block to a fresh buffer and add a 'CHAR' block loader for it to
 *        the field's resource list, then finish; run the base update.
 * @param cancel_request Nonzero cancels; forwarded to the base update.
 */
void FieldSingleBlockLoader::update_requests(s32 cancel_request)
{
    if (!range)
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
        FieldArchiveLoader* block = new (0) FieldArchiveLoader;

        if (!block)
        {
            return;
        }

        FieldArchiveEntry* record = &bundle->entries[0];
        s32 loader_key = key;
        u32 resource_key = record->key;
        u32 kind = record->kind;
        block->allocation = copy;
        block->kind = kind;
        block->resource_key = resource_key & 0x0FFFFFFF;
        block->persistent = false;
        block->started = false;
        block->key = loader_key;
        reinterpret_cast<FieldArchiveList*>(g_field_context_ref->context->archives)->append_node(block, -1);
        request_state = FIELD_REQUEST_COMPLETE;

        if (completion_callback)
        {
            completion_callback->on_notify(0);
        }

        break;
    }
    }

    FieldRangeLoader::update_requests(cancel_request);
}

/**
 * @brief Add a 'CHAR' block loader for the loader's current bundle block to the field's resource list.
 * @param data Block data: the part buffer when streamed, else the finished allocation.
 * @param streamed Nonzero marks the block as a stream to decode.
 */
void FieldScriptResourceLoader::add_char_block_loader(void* data, s32 streamed)
{
    FlushCache(0);
    u8* bundle = reinterpret_cast<u8*>(requests->buffer_address());
    FieldArchiveLoader* block = new (0) FieldArchiveLoader;
    FieldArchiveEntry* record = reinterpret_cast<FieldArchiveEntry*>(bundle + 0x10) + block_index;
    u32 resource_key = record->key & 0x7FFFFFFF;
    s32 loader_key = key;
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
    block->persistent = false;
    block->started = streamed;
    block->key = loader_key;
    reinterpret_cast<FieldArchiveList*>(g_field_context_ref->context->archives)->append_node(block, -1);
}

/**
 * @brief Step the loader to its bundle's next block: finish (release the bundle unless kept, tell the
 *        completion callback) after the last one, else go back to state 3.
 * @param loader Loader to advance.
 */
static inline void advance_block(FieldScriptResourceLoader* loader)
{
    FlushCache(0);
    u8* bundle = reinterpret_cast<u8*>(loader->requests->buffer_address());
    loader->block_index++;

    if (reinterpret_cast<s32*>(bundle)[1] <= loader->block_index)
    {
        if (!loader->keep_buffer)
        {
            loader->requests->release_buffer();
        }

        loader->request_state = FIELD_REQUEST_COMPLETE;

        if (loader->completion_callback)
        {
            loader->completion_callback->on_notify(0);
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
void FieldScriptResourceLoader::update_requests(s32 cancel_request)
{
    if (!range)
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
        block_index = 0;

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
        u8* source = bundle + (reinterpret_cast<FieldArchiveEntry*>(bundle + 0x10) + block_index)->offset;

        if ((reinterpret_cast<FieldArchiveEntry*>(bundle + 0x10) + block_index)->key & 0x80000000)
        {
            heap = resident_exchange_allocation_heap(0);
            copy = new (0) u8[(reinterpret_cast<FieldArchiveEntry*>(bundle + 0x10) + block_index)->size];
            resident_exchange_allocation_heap(heap);

            if (!copy)
            {
                field_reclaim_loader_buffers(static_cast<FieldResourceLoaderList*>(owner), this);
                return;
            }

            memcpy_guess(copy, source, (reinterpret_cast<FieldArchiveEntry*>(bundle + 0x10) + block_index)->size);
            add_char_block_loader(copy, 1);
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

        decode_buffer = buffer;

        if (!decode_buffer)
        {
            return;
        }

        resident_start_stream_decode(g_resident_resource_decoder, &decode_stream, reinterpret_cast<ResidentResourceHeader*>(source),
                                     reinterpret_cast<u8*>((reinterpret_cast<u32>(decode_buffer) + 0x7F) & ~0x7F), 0);
        request_state = 4;
    }
    case 4:
        if (resident_continue_stream_decode(g_resident_resource_decoder, &decode_stream, stream_decode_budget(g_field_context_ref)))
        {
            add_char_block_loader(decode_buffer, 0);
            advance_block(this);
            decode_buffer = 0;
        }

        break;
    }

    FieldRangeLoader::update_requests(cancel_request);
}

/** @brief Release every request slot, then drop the scene's resource entry for this loader's key. */
void FieldRangeLoader::release_requests()
{
    reinterpret_cast<FieldLateNodes*>(this)->field_release_scene_resource_requests();
    g_field_context_ref->context->archives->destroy_matching(key);
}

/** @brief Read the loader's file range when the range has an offset, else start a whole-file read. */
void FieldRangeLoader::start_current_read()
{
    u32 offset = *static_cast<u32*>(range);

    if (offset)
    {
        FieldSceneResourceRequest* record = requests;
        u32 submitted_byte_count = record->byte_capacity;
        FieldCallback* owner = this;
        resident_queue_resource_range_request(g_resource_queue, record->file_key, (void*)record->buffer_address(), offset >> 11, submitted_byte_count, 0x80000000, -1, owner);
        u32 byte_count = requests->byte_capacity;
        u32 buffer_address = requests->buffer_address();
        requests->request_address = resident_find_resource_request(g_resource_queue, requests->file_key, buffer_address, 0x80000000, byte_count, 0);
        request_state = FIELD_REQUEST_READING;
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
void FieldRangeLoader::update_requests(s32 cancel_request)
{
    switch (request_state)
    {
    case FIELD_REQUEST_IDLE:
    {
        ResidentContext* context = g_field_context_ref->context;

        if (!context->state_flags.battle_starting && !context->is_suspended && !cancel_request)
        {
            FieldResourceRange* file_range = static_cast<FieldResourceRange*>(range);

            if (file_range->offset)
            {
                requests->set_capacity(file_range->byte_count);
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
            record->borrows_buffer = 0;
            start_current_read();
        }

        break;
    }
    default:
        FieldSceneResourceLoader::update_requests(cancel_request);
        break;
    }

    if (request_state == FIELD_REQUEST_COMPLETE)
    {
        lib_object_detach_owner(this);
        static_cast<FieldLoaderManager*>(g_field_context_ref->context->loader_manager)->append_node(this, -1);
    }
}

/** @brief Once the resident read has finished and records may move on, mark the read done (state 2). */
void FieldRangeLoader::advance_requests()
{
    if (request_ready())
    {
        callback_ready = 0;

        if (request_state == FIELD_REQUEST_READING && !field_records_blocked())
        {
            request_state = 2;
        }
    }
}

/**
 * @brief Point a loader at one file range of the current field's resource file, with a fresh request record.
 * @param loader Loader to set up.
 * @param key Range index within the field's ranges, also kept as the loader's key; an index past them leaves the
 *        loader without a range.
 * @return Always 1.
 */
s32 point_loader_at_file(FieldRangeLoader* loader, s32 key)
{
    loader->load_kind = FIELD_LOAD_KIND_SCRIPT;
    s32 index = g_field_context_ref->context->loader->map_index;

    FieldResourceRange* range;

    if (g_field_resources[index].range_count <= key)
    {
        range = 0;
    }
    else
    {
        range = &g_field_resource_ranges[key + g_field_resources[index].first_range];
    }

    loader->range = range;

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
        void* previous_heap = resident_exchange_allocation_heap(g_field_context_ref->context->field_heap);

        if (loader->requests != 0)
        {
            delete[] loader->requests;
        }

        loader->requests = new (0) FieldSceneResourceRequest[1];
        resident_exchange_allocation_heap(previous_heap);
    }

    loader->request_capacity = 1;
    loader->requests->file_key = g_field_resources[index].file_key + 1;
    loader->key = key;
    return 1;
}

/** @brief Initialize the inherited record state. */
FieldSceneResourceRequest::FieldSceneResourceRequest()
{
}

/**
 * @brief Release the requests of every loader in the manager's list.
 */
void FieldLoaderManager::release_all_requests()
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel);

    for (;;)
    {
        node = node->next;

        if (!node || reinterpret_cast<FieldListLinks*>(&sentinel) == node)
        {
            break;
        }

        static_cast<FieldRangeLoader*>(node)->release_requests();
    }
}

/** @brief Update the loaders, then run and drop the completion callback once every loader has finished. */
void FieldLoaderManager::update()
{
    update_nodes();

    if (finished_callback != 0)
    {
        bool finished = true;
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel);

        for (;;)
        {
            node = node->next;

            if (reinterpret_cast<FieldListLinks*>(&sentinel) == node)
            {
                break;
            }

            if (static_cast<FieldRangeLoader*>(node)->request_state < FIELD_REQUEST_COMPLETE)
            {
                finished = false;
            }
        }

        if (finished)
        {
            finished_callback->on_notify(0);
            finished_callback = 0;
        }
    }
}

/**
 * @brief Release every loader's requests and move the loaders to the field's loader list.
 */
void FieldLoaderManager::retire_loaders()
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel)->next;

    for (;;)
    {
        FieldRangeLoader* loader = static_cast<FieldRangeLoader*>(node);

        if (!node || reinterpret_cast<FieldListLinks*>(&sentinel) == node)
        {
            break;
        }

        node = node->next;
        loader->release_requests();
        loader->request_state = FIELD_REQUEST_IDLE;
        lib_object_detach_owner(loader);
        static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list)->append_node(loader, -1);
    }
}

/**
 * @brief Ask the loader with a key to remove itself.
 * @param manager The field's loader manager.
 * @param key Loader key.
 * @param unused Unused.
 */
void remove_loader_by_key(void* manager, u32 key, u32 unused)
{
    FieldRangeLoader* loader = static_cast<FieldLoaderManager*>(manager)->find_loader(key);

    if (loader != 0)
    {
        loader->request_removal();
    }
}

/**
 * @brief Report the request state of the loader with a key.
 * @param manager The field's loader manager.
 * @param key Loader key.
 * @param unused Unused.
 * @return The loader's request state, or 0xFE when no loader has the key.
 */
u8 loader_state_for_key(void* manager, u32 key, u32 unused)
{
    FieldRangeLoader* loader = static_cast<FieldLoaderManager*>(manager)->find_loader(key);

    if (loader == 0)
    {
        return 0xFE;
    }

    return loader->request_state;
}

/** @brief Release the byte-buffer loader. */
FieldScriptResourceLoader::~FieldScriptResourceLoader()
{
}

/** @brief Destroy the loader manager. */
FieldLoaderManager::~FieldLoaderManager()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldLoaderManager::get_default_list_kind()
{
    return 3;
}

/** @brief Detach this node and queue it for release. */
void FieldLoaderManager::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}
