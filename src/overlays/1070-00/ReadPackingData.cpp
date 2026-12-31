#include "include_asm.h"
#include "align.h"
#include "main/archive.h"
#include "main/resident_data.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/transitions.h"
#include "overlays/1067-00/ReadFileData.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/ReadPackingData.h"
#include "overlays/1067-00/field_context.h"
#include "overlays/1070-00/debug_build.h"

extern const char g_read_packing_data_cpp_name[];
extern const char g_comp_end_x_format[];
extern const char g_decomp_end_x_format[];
extern const char g_read_of_seek_file_format[];
extern const char g_read_data_text[];
extern const char g_read_of_seek_finish_format[];
extern const char g_read_file_data_h_name[];

#define BLOCK_DECODE_FREE_MEMORY 0x100000

/** @brief Release the requests and the listed blocks. */
inline FieldRangeLoader::~FieldRangeLoader()
{
    release_requests();
}

/** @brief Destroy the loader. */
FieldSoundBankLoader::~FieldSoundBankLoader()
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
 * @brief Reset request slots, counts, and the completion callback. Existing buffer addresses are cleared without
 *        freeing their storage.
 */
void FieldSceneResourceLoader::reset_requests()
{
    if (requests != 0)
    {
        for (s32 i = 0; i < request_capacity; ++i)
        {
            requests[i].reset_request();
        }
    }

    completion_callback = 0;
    keep_buffer = 0;
    request_count = 0;
    current_request = 0;
}

/**
 * @brief Once the file is read, list a copy of its sound bank with the field's resources.
 * @param must_wait One while another loader goes first, which drops a running read; zero to go on.
 */
void FieldSoundBankLoader::update_requests(s32 must_wait)
{
    if (!range || field_debug_locked(g_field_context_ref->context->debug_state) || g_field_context_ref->context->map_reloading)
    {
        return;
    }

    switch (request_state)
    {
    case FIELD_REQUEST_READ:
    {
        FieldArchive* bundle = reinterpret_cast<FieldArchive*>(requests->buffer_address());
        void* previous_heap = resident_exchange_allocation_heap(0);
        u8* copy = new (415, g_read_packing_data_cpp_name) u8[bundle->entries[0].size + 0x80];
        resident_exchange_allocation_heap(previous_heap);
        memcpy(align_128(copy), bundle->block(0), bundle->entries[0].size);
        requests->release_buffer();
        FieldArchiveLoader* block = new (419, g_read_packing_data_cpp_name) FieldArchiveLoader;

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
        block->resource_key = resource_key & FIELD_ARCHIVE_KEY_ID;
        block->persistent = false;
        block->started = false;
        block->key = loader_key;
        g_field_context_ref->context->archives->append_node(block, LibUpdateList::DEFAULT_NODE_KIND);
        request_state = FIELD_REQUEST_COMPLETE;

        if (completion_callback)
        {
            completion_callback->on_notify(0);
        }

        break;
    }
    }

    FieldRangeLoader::update_requests(must_wait);
}

/**
 * @brief List the current block with the field's resources.
 * @param data The block's data.
 * @param packed One when the data is still packed, zero when it is decoded.
 */
void FieldScriptResourceLoader::add_block_loader(void* data, s32 packed)
{
    FlushCache(0);
    FieldArchive* bundle = reinterpret_cast<FieldArchive*>(requests->buffer_address());
    FieldArchiveLoader* block = new (355, g_read_packing_data_cpp_name) FieldArchiveLoader;

    if (!block)
    {
        debug_report_error(358, g_read_packing_data_cpp_name, 0xA0E9, 0, 0, 0, 0);
        return;
    }

    FieldArchiveEntry* entries = bundle->entries;
    FieldArchiveEntry* record = &entries[block_index];
    u32 resource_key = record->key & ~FIELD_ARCHIVE_KEY_STAY_PACKED;
    s32 loader_key = key;
    u32 kind = record->kind;

    if (packed)
    {
        block->buffer = data;
    }
    else
    {
        block->allocation = data;
    }

    block->kind = kind;
    block->resource_key = resource_key & FIELD_ARCHIVE_KEY_ID;
    block->persistent = false;
    block->started = packed;
    block->key = loader_key;
    g_field_context_ref->context->archives->append_node(block, LibUpdateList::DEFAULT_NODE_KIND);
}

/**
 * @brief Move the loader on to its next block, or finish after the last one.
 * @param loader Loader to advance.
 */
static inline void advance_block(FieldScriptResourceLoader* loader)
{
    FlushCache(0);
    FieldArchive* bundle = reinterpret_cast<FieldArchive*>(loader->requests->buffer_address());
    loader->block_index++;

    if (bundle->entry_count <= loader->block_index)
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
        loader->request_state = FIELD_REQUEST_NEXT_BLOCK;
    }
}

/**
 * @brief Allocate the buffer a block is decoded into, freeing other loaders' buffers when memory is short.
 * @param loader Loader that keeps its own buffers.
 * @param source Packed block.
 * @return The buffer, or null when there is no room yet.
 */
static inline u8* allocate_block_buffer(FieldScriptResourceLoader* loader, ResidentResourceHeader* source)
{
    u8* buffer;
    FlushCache(0);
    u8 reclaimed = 0;

    if (lib_largest_free_block() < BLOCK_DECODE_FREE_MEMORY)
    {
        reclaimed = field_reclaim_loader_buffers(static_cast<FieldResourceLoaderList*>(loader->owner), loader);
    }

    void* previous_heap = resident_exchange_allocation_heap(0);
    buffer = resident_allocate_decode_buffer(g_resident_resource_decoder, source, 0, 1);
    resident_exchange_allocation_heap(previous_heap);

    if (!buffer && reclaimed)
    {
        buffer = resident_allocate_decode_buffer(g_resident_resource_decoder, source, 0, 1);
    }

    return buffer;
}

/**
 * @brief Once the file is read, copy or decode its blocks one at a time and list each with the field's resources.
 * @param must_wait One while another loader goes first, which drops a running read; zero to go on.
 */
void FieldScriptResourceLoader::update_requests(s32 must_wait)
{
    if (!range || field_debug_locked(g_field_context_ref->context->debug_state) || g_field_context_ref->context->map_reloading)
    {
        return;
    }

    switch (request_state)
    {
    case FIELD_REQUEST_WAITING:
        if (must_wait == 1)
        {
            break;
        }
    case FIELD_REQUEST_READ:
        block_index = 0;

        if (!must_wait)
        {
            request_state = FIELD_REQUEST_NEXT_BLOCK;
        }
        else
        {
            request_state = FIELD_REQUEST_WAITING;
            break;
        }
    case FIELD_REQUEST_NEXT_BLOCK:
    {
        FieldArchive* bundle = reinterpret_cast<FieldArchive*>(requests->buffer_address());
        u8* copy;
        ResidentResourceHeader* source = bundle->block(block_index);

        if (bundle->entries[block_index].key & FIELD_ARCHIVE_KEY_STAY_PACKED)
        {
            void* heap = resident_exchange_allocation_heap(0);
            copy = new (288, g_read_packing_data_cpp_name) u8[bundle->entries[block_index].size];
            resident_exchange_allocation_heap(heap);

            if (!copy)
            {
                field_reclaim_loader_buffers(static_cast<FieldResourceLoaderList*>(owner), this);
                return;
            }

            memcpy(copy, source, bundle->entries[block_index].size);
            add_block_loader(copy, 1);
            u32 kind = bundle->entries[block_index].kind;
            printf(g_comp_end_x_format, &kind, bundle->entries[block_index].key);
            advance_block(this);
            break;
        }

        decode_buffer = allocate_block_buffer(this, source);

        if (!decode_buffer)
        {
            return;
        }

        if (!resident_start_stream_decode(g_resident_resource_decoder, &decode_stream, source,
                                          reinterpret_cast<u8*>(align_128(decode_buffer)), 0))
        {
            debug_report_error(322, g_read_packing_data_cpp_name, 0xA06F, requests->file_key, reinterpret_cast<FieldArchive*>(requests->buffer_address())->entry_count, block_index, 0);
            return;
        }

        request_state = FIELD_REQUEST_DECODING;
    }
    case FIELD_REQUEST_DECODING:
        if (resident_continue_stream_decode(g_resident_resource_decoder, &decode_stream, stream_decode_budget(g_field_context_ref)))
        {
            add_block_loader(decode_buffer, 0);
            FieldArchive* bundle = reinterpret_cast<FieldArchive*>(requests->buffer_address());
            u32 kind = bundle->entries[block_index].kind;
            printf(g_decomp_end_x_format, &kind, bundle->entries[block_index].key);
            advance_block(this);
            decode_buffer = 0;
        }

        break;
    }

    FieldRangeLoader::update_requests(must_wait);
}

/** @brief Release the requests, and destroy the blocks this loader listed. */
void FieldRangeLoader::release_requests()
{
    FieldSceneResourceLoader::release_requests();
    g_field_context_ref->context->archives->destroy_matching(key);
}

/** @brief Read the loader's file range when the range has an offset, else start a whole-file read. */
void FieldRangeLoader::start_current_read()
{
    u32 offset = range->offset;

    if (offset)
    {
        FieldSceneResourceRequest* record = requests;
        u32 submitted_byte_count = record->byte_capacity;
        FieldCallback* callback = this;
        resident_queue_resource_range_request(g_resource_queue, record->file_key, (void*)record->buffer_address(), offset / DISC_SECTOR_SIZE, submitted_byte_count, FIELD_RESOURCE_READ_TAG, -1, callback);
        u32 byte_count = requests->byte_capacity;
        u32 buffer_address = requests->buffer_address();
        requests->request_address = resident_find_resource_request(g_resource_queue, requests->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);
        request_state = FIELD_REQUEST_READING;
        printf(g_read_of_seek_file_format, requests->file_key, requests->buffer_address());

        if (debug_watch != -1)
        {
            debug_remove_watch(debug_watch);
        }

        debug_watch = debug_add_watch(g_read_data_text, &request_state, sizeof(request_state));
    }
    else
    {
        FieldSceneResourceLoader::start_current_read();
    }
}

/**
 * @brief Allocate the scene-resource buffer or advance an existing read.
 * @param must_wait One while another loader goes first, which drops a running read; zero to go on.
 */
void FieldRangeLoader::update_requests(s32 must_wait)
{
    switch (request_state)
    {
    case FIELD_REQUEST_IDLE:
    {
        ResidentContext* context = g_field_context_ref->context;

        if (!context->state_flags.battle_starting && !context->map_reloading && !context->is_suspended && !must_wait)
        {
            if (range->offset)
            {
                requests->set_capacity(range->byte_count);
            }
            else
            {
                requests->set_capacity(resident_get_resource_size(g_resource_archive, requests->file_key));
            }

            u32 byte_capacity = requests->byte_capacity;
            FlushCache(0);
            void* buffer = lib_allocate_highest(byte_capacity + 0x80, 0x40);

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
        FieldSceneResourceLoader::update_requests(must_wait);
        break;
    }

    if (request_state == FIELD_REQUEST_COMPLETE)
    {
        lib_object_detach_owner(this);
        g_field_context_ref->context->loader_manager->append_node(this, LibUpdateList::DEFAULT_NODE_KIND);
    }
}

/** @brief Once the resident read has finished, mark the file as read. */
void FieldRangeLoader::advance_requests()
{
    if (!request_ready())
    {
        return;
    }

    callback_ready = 0;

    if (request_state == FIELD_REQUEST_READING)
    {
        printf(g_read_of_seek_finish_format, key);
        request_state = FIELD_REQUEST_READ;
    }
}

/**
 * @brief Replace a loader's requests with fresh ones.
 * @param loader Loader to change.
 * @param count Number of requests.
 */
static inline void allocate_loader_requests(FieldRangeLoader* loader, s32 count)
{
    if (loader->requests != 0)
    {
        delete[] loader->requests;
    }

    loader->requests = ::new FieldSceneResourceRequest[count];

    if (!loader->requests)
    {
        debug_report_error(209, g_read_file_data_h_name, 0xA119, 0, 0, 0, 0);
        return;
    }

    loader->request_capacity = count;
}

// TODO: Only level 4 keeps the table offset in a register across the allocation; I don't know why yet.
#pragma push
#pragma optimization_level 4
/**
 * @brief Point a loader at one file range of the current field's resource file, with a fresh request record.
 * @param loader Loader to set up.
 * @param key Range index within the field's ranges, also kept as the loader's key; an index past them leaves the
 *        loader without a range.
 * @return One, or zero when the index is past the ranges.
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

    if (!loader->range)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_FILE_HAS_NO_RANGE, key, 0);
        return 0;
    }

    allocate_loader_requests(loader, 1);

    loader->requests->file_key = g_field_resources[index].file_key + 1;
    loader->key = key;
    return 1;
}
#pragma pop

/** @brief Initialize the inherited record state. */
FieldSceneResourceRequest::FieldSceneResourceRequest()
{
}

/**
 * @brief Release the requests of every loader in the manager's list.
 */
void FieldLoaderManager::release_all_requests()
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (!node || list_head() == node)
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
        FieldListLinks* node = list_head();

        for (;;)
        {
            node = node->next;

            if (list_head() == node)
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
 * @brief Send every loader back to the field's loader list, to read its file again.
 */
void FieldLoaderManager::reload_all_requests()
{
    FieldListLinks* node = list_head()->next;

    for (;;)
    {
        FieldRangeLoader* loader = static_cast<FieldRangeLoader*>(node);

        if (!node || list_head() == node)
        {
            break;
        }

        node = node->next;
        loader->release_requests();
        loader->request_state = FIELD_REQUEST_IDLE;
        lib_object_detach_owner(loader);
        g_field_context_ref->context->loader_list->append_node(loader, LibUpdateList::DEFAULT_NODE_KIND);
    }
}

/**
 * @brief Ask the loader with a key to remove itself.
 * @param manager The field's loader manager.
 * @param key Loader key.
 * @param load_kind Unused.
 */
void remove_loader_by_key(FieldLoaderManager* manager, u32 key, u32 load_kind)
{
    FieldRangeLoader* loader = manager->find_loader(key);

    if (loader != 0)
    {
        loader->request_removal();
    }
}

/**
 * @brief Report the request state of the loader with a key.
 * @param manager The field's loader manager.
 * @param key Loader key.
 * @param load_kind Unused.
 * @return The loader's request state, or FIELD_LOADER_NOT_FOUND when no loader has the key.
 */
u8 loader_state_for_key(FieldLoaderManager* manager, u32 key, u32 load_kind)
{
    FieldRangeLoader* loader = manager->find_loader(key);

    if (loader == 0)
    {
        return FIELD_LOADER_NOT_FOUND;
    }

    return loader->request_state;
}

/**
 * @brief Find the loader with a key.
 * @param manager The field's loader manager.
 * @param key Loader key.
 * @param load_kind Unused.
 * @return The loader, or null.
 */
FieldRangeLoader* find_loader_by_key(FieldLoaderManager* manager, u32 key, u32 load_kind)
{
    return manager->find_loader(key);
}

/** @brief Destroy the script loader. */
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

extern const char g_read_data_text[];
extern const char g_read_file_adr_format[];
extern const char g_read_data_destruction_text[];
extern const char g_read_data_destruction_text_2[];
extern const char g_read_data_destruction_text_3[];
extern const char g_read_data_destruction_text_4[];

#define FIELD_LOADER_READ_MESSAGE g_read_file_adr_format
#define FIELD_LOADER_WATCH_NAME g_read_data_text
#define FIELD_LOADER_RECLAIMED_MESSAGE g_read_data_destruction_text
#define FIELD_LOADER_REMOVED_MESSAGE g_read_data_destruction_text_2
#define FIELD_LOADER_RELEASED_MESSAGE g_read_data_destruction_text_3
#define FIELD_LOADER_DELETED_MESSAGE g_read_data_destruction_text_4
#define FIELD_LOADER FieldSceneResourceLoader
#define FIELD_LOADER_REQUEST FieldSceneResourceRequest
#define FIELD_LOADER_ALLOCATE allocate_scene_buffer
#include "overlays/1070-00/ReadFileDataMethods.h"

#include "overlays/1070-00/resource_loader_allocate.h"
