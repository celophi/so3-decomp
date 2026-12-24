#include "include_asm.h"
#include "vu0.h"
#include "overlays/1070-00/text_00202FB0.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1067-00/character_resources.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/light_random.h"
#include "main/entry_table.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/animation.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_object.h"
#include "main/resident_data.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/idle_command_list.h"
#include "angle.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "main/sound.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/system.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/camera_commands.h"
#include "overlays/1067-00/field_frame.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/resource_channel.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/quaternion_inlines.h"
#include "main/utility.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/music_loader.h"
#include "ee.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/actor_commands.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/transform_list.h"
#include "main/archive.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/transitions.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/model_actor.h"
#include "types.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/image_model.h"
#include "main/release_queue.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/actor_base.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/color_model.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/vector_load_vu0.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/retained_resource_loader.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/1067-00/event_shapes.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/decode.h"
#include "main/main.h"
#include "main/heap.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/1067-00/follow_camera.h"

extern const char D_334670[];
extern const char D_334690[];
extern const char D_3346B0[];
extern const char D_3346D0[];
extern const char D_3346F0[];
extern const char D_334700[];
extern const char D_3347C0[];

/** File offset and size of one range in a field resource file. */
struct FieldResourceRange
{
    u32 offset;
    u32 byte_count;
};

extern FieldResourceRange g_field_resource_ranges[];

extern void* D_001B6620;

extern FieldContextRef* D_001B64B0;

void func_121E80(void* owner, void* object);

void func_00206880(void* object);

void func_002B3010(void* context, u32 value);

static inline FieldStateListElement3C* find_state_element(FieldContext34* object, s32 key);

/**
 * @brief Find the first element whose signed key matches the supplied key.
 * @param object Receiver containing the circular list.
 * @param key Signed key to find.
 * @return The matching element, or null at the sentinel.
 */
static inline FieldStateListElement3C* find_state_element(FieldContext34* object, s32 key)
{
    FieldResourceListNode* node = &object->unk14;

    for (;;)
    {
        node = node->next;

        if (&object->unk14 == node)
        {
            break;
        }

        if (key == ((FieldStateListElement3C*)node)->unk3c)
        {
            return (FieldStateListElement3C*)node;
        }
    }

    return 0;
}

/** @brief Release every request's buffer. */
inline FieldRangeLoader::~FieldRangeLoader()
{
    release_requests();
}

/** @brief Destroy the loader. */
FieldSingleBlockLoader::~FieldSingleBlockLoader()
{
}

s32 func_00204470(void* object)
{
    return 2;
}

void func_00204480(FieldRecordQueue* object)
{
    if (object->unk1c != 0)
    {
        for (s32 index = 0; index < object->unk24; index++)
        {
            FieldRecord1C* record = &object->unk1c[index];
            record->unk0c = -1;
            record->unk04 = 0;
            record->unk10 = 0;
            record->unk16_0 = 0;
            record->unk16_1 = 1;
            record->unk08_0 = 0;
            record->unk16_2 = 0;
            record->unk14 = 0;
            record->unk15 = 0;
        }
    }

    object->unk20 = 0;
    object->unk33 = 0;
    object->unk31 = 0;
    object->unk32 = 0;
}

void func_00204550(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

/**
 * @brief Once the bundle is read, copy its first block to a fresh buffer and add a 'CHAR' block loader for it to
 *        the field's resource list, then finish; run the base update.
 * @param cancel_request Nonzero cancels; forwarded to the base update.
 */
void FieldSingleBlockLoader::update_requests(s32 cancel_request)
{
    if (!range || field_debug_locked(g_field_context_ref->context->debug_state) || g_field_context_ref->context->unkde_2)
    {
        return;
    }

    switch (request_state)
    {
    case 2:
    {
        FieldArchive* bundle = reinterpret_cast<FieldArchive*>(requests->buffer_address());
        void* previous_heap = resident_exchange_allocation_heap(0);
        u8* copy = new (415, D_334670) u8[bundle->entries[0].size + 0x80];
        resident_exchange_allocation_heap(previous_heap);
        memcpy(reinterpret_cast<void*>((reinterpret_cast<u32>(copy) + 0x7F) & ~0x7F),
                     reinterpret_cast<u8*>(bundle) + bundle->entries[0].offset,
                     bundle->entries[0].size);
        requests->release_buffer();
        FieldArchiveLoader* block = new (419, D_334670) FieldArchiveLoader;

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
        g_field_context_ref->context->archives->append_node(block, -1);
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
    FieldArchiveLoader* block = new (355, D_334670) FieldArchiveLoader;

    if (!block)
    {
        func_115C20(358, D_334670, 0xA0E9, 0, 0, 0, 0);
        return;
    }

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
    g_field_context_ref->context->archives->append_node(block, -1);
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
    if (!range || field_debug_locked(g_field_context_ref->context->debug_state) || g_field_context_ref->context->unkde_2)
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
            copy = new (288, D_334670) u8[(reinterpret_cast<FieldArchiveEntry*>(bundle + 0x10) + block_index)->size];
            resident_exchange_allocation_heap(heap);

            if (!copy)
            {
                field_reclaim_loader_buffers(static_cast<FieldResourceLoaderList*>(owner), this);
                return;
            }

            memcpy(copy, source, (reinterpret_cast<FieldArchiveEntry*>(bundle + 0x10) + block_index)->size);
            add_char_block_loader(copy, 1);
            u32 kind = (reinterpret_cast<FieldArchiveEntry*>(bundle + 0x10) + block_index)->kind;
            printf(D_334690, &kind, (reinterpret_cast<FieldArchiveEntry*>(bundle + 0x10) + block_index)->key);
            advance_block(this);
            break;
        }

        u8* buffer;
        FlushCache(0);
        u8 reclaimed = 0;

        if (func_00460080() < 0x100000)
        {
            reclaimed = field_reclaim_loader_buffers(static_cast<FieldResourceLoaderList*>(owner), this);
        }

        void* previous_heap = resident_exchange_allocation_heap(0);
        buffer = resident_allocate_decode_buffer(g_resident_resource_decoder, reinterpret_cast<ResidentResourceHeader*>(source), 0, 1);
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

        if (!resident_start_stream_decode(g_resident_resource_decoder, &decode_stream, reinterpret_cast<ResidentResourceHeader*>(source),
                                          reinterpret_cast<u8*>((reinterpret_cast<u32>(decode_buffer) + 0x7F) & ~0x7F), 0))
        {
            func_115C20(322, D_334670, 0xA06F, requests->file_key, reinterpret_cast<s32*>(requests->buffer_address())[1], block_index, 0);
            return;
        }

        request_state = 4;
    }
    case 4:
        if (resident_continue_stream_decode(g_resident_resource_decoder, &decode_stream, stream_decode_budget(g_field_context_ref)))
        {
            add_char_block_loader(decode_buffer, 0);
            u8* bundle = reinterpret_cast<u8*>(requests->buffer_address());
            u32 kind = (reinterpret_cast<FieldArchiveEntry*>(bundle + 0x10) + block_index)->kind;
            printf(D_3346B0, &kind, (reinterpret_cast<FieldArchiveEntry*>(bundle + 0x10) + block_index)->key);
            advance_block(this);
            decode_buffer = 0;
        }

        break;
    }

    FieldRangeLoader::update_requests(cancel_request);
}

/**
 * @brief Initialize the receiver and update its shared context value.
 * @param object Receiver containing the value at offset 0x3C.
 */
void func_00205090(void* object)
{
    func_00206880(object);
    func_002B3010(D_001B64B0->context->unk2c, *(u32*)((u8*)object + 0x3C));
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
        printf(D_3346D0, requests->file_key, requests->buffer_address());

        if (debug_watch != -1)
        {
            func_00115490(debug_watch);
        }

        debug_watch = func_001154E0(D_3346F0, &request_state, sizeof(request_state));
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

        if (!context->state_flags.battle_starting && !context->unkde_2 && !context->is_suspended && !cancel_request)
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
        FieldSceneResourceLoader::update_requests(cancel_request);
        break;
    }

    if (request_state == FIELD_REQUEST_COMPLETE)
    {
        lib_object_detach_owner(this);
        g_field_context_ref->context->loader_manager->append_node(this, -1);
    }
}

/** @brief Once the resident read has finished, mark the read done (state 2). */
void FieldRangeLoader::advance_requests()
{
    if (!static_cast<const FieldRangeLoader*>(this)->callback_ready)
    {
        return;
    }

    callback_ready = 0;

    if (request_state == FIELD_REQUEST_READING)
    {
        printf(D_334700, key);
        request_state = 2;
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
        func_115C20(209, D_3347C0, 0xA119, 0, 0, 0, 0);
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
        func_002BB300(g_field_context_ref->context->debug_state, 0xD, key, 0);
        return 0;
    }

    allocate_loader_requests(loader, 1);

    loader->requests->file_key = g_field_resources[index].file_key + 1;
    loader->key = key;
    return 1;
}
#pragma pop

FieldRecord1C* func_00205620(FieldRecord1C* record)
{
    record->unk0c = -1;
    record->unk04 = 0;
    record->unk10 = 0;
    record->unk16_0 = 0;
    record->unk16_1 = 1;
    record->unk08_0 = 0;
    record->unk16_2 = 0;
    record->unk14 = 0;
    record->unk15 = 0;
    return record;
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

            if (static_cast<FieldRangeLoader*>(node)->request_state < 5)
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
        g_field_context_ref->context->loader_list->append_node(loader, -1);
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

u8 func_002058A0(FieldContext34* object, s32 key)
{
    FieldStateListElement3C* found = find_state_element(object, key);

    if (found == 0)
    {
        return 0xFE;
    }

    return found->unk15;
}

FieldStateListElement3C* func_002058F0(FieldContext34* object, s32 key, s32 unused)
{
    return find_state_element(object, key);
}

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldRangeLoader::get_default_list_kind()
{
    return 3;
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

extern const char D_3346F0[];
extern const char D_334720[];
extern const char D_334740[];
extern const char D_334760[];
extern const char D_334780[];
extern const char D_3347A0[];

#define FIELD_LOADER_READ_MESSAGE D_334720
#define FIELD_LOADER_WATCH_NAME D_3346F0
#define FIELD_LOADER_RECLAIMED_MESSAGE D_334740
#define FIELD_LOADER_REMOVED_MESSAGE D_334760
#define FIELD_LOADER_RELEASED_MESSAGE D_334780
#define FIELD_LOADER_DELETED_MESSAGE D_3347A0
#define FIELD_LOADER FieldSceneResourceLoader
#define FIELD_LOADER_REQUEST FieldSceneResourceRequest
#define FIELD_LOADER_ALLOCATE allocate_scene_buffer
#include "overlays/1070-00/resource_loader_methods.h"

#include "overlays/1070-00/resource_loader_allocate.h"
#include "overlays/1070-00/debug_build.h"
