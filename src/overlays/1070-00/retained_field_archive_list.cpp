#include "include_asm.h"
#include "overlays/1070-00/text_002A4F10.h"
#include "overlays/lib/particle_history.h"
#include "vu0.h"
#include "ee.h"
#include "overlays/lib/grid_cells.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/lib/model.h"
#include "overlays/lib/row_fill.h"
#include "main/resident_data.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/lib/grid_frame.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/particle_step.h"
#include "overlays/lib/particle_step_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/lights.h"
#include "overlays/1067-00/timed_quads.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/image_model.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/render_buffer.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/lib/renderer.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/heap.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/packet_drawer.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1070-00/debug_build.h"

extern const char D_335900[];

extern void* D_001B6620;

void func_121E80(void* owner, void* object);

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002B2710(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

/**
 * @brief Release the loaded allocation unless it was handed over, free the part buffer, and report a resource that is
 *        still in use.
 */
FieldArchiveLoader::~FieldArchiveLoader()
{
    if (allocation && !handed_over)
    {
        resident_queue_allocation_release(g_resident_release_queues, allocation);
    }

    if (buffer)
    {
        delete[] buffer;
    }

    if (ref_count)
    {
        func_002BB300(g_field_context_ref->context->debug_state, 0x6D, resource_key, 0);
    }
    else if (kind == 'CHAR' && !persistent)
    {
        FieldListLinks* head = g_field_context_ref->context->object_manager->list_head();
        FieldListLinks* node = head;

        for (;;)
        {
            node = node->next;

            if (head == node)
            {
                break;
            }

            FieldObject* object = static_cast<FieldObject*>(node);

            if ((object->type_flags & FIELD_TYPE_CHARACTER) && resource_key == object->resource_key && object->scene)
            {
                func_002BB300(g_field_context_ref->context->debug_state, 0x6D, resource_key, (void*)1);
                break;
            }
        }
    }
}

/** @brief Decode the next part of the stream once it is started and ready, until it is decoded. */
void FieldArchiveLoader::update()
{
    if (started && ready && !decoded)
    {
        if (resident_continue_stream_decode(g_resident_resource_decoder, &stream, stream_decode_budget(g_field_context_ref)))
        {
            decoded = 1;
        }
    }
}

s32 func_002B2950(FieldArchiveListView* object, s32 first, s32 second)
{
    FieldResourceListNode* node = &object->sentinel;
    s32 count = 0;

    for (;;)
    {
        node = node->next;

        if (&object->sentinel == node)
        {
            break;
        }

        FieldResourceListEntry* entry = (FieldResourceListEntry*)node;

        if (entry->started &&
            (((entry->kind == 0x43484152 || entry->kind == 0x41545243) &&
              first == (u16)entry->resource_key) ||
             (entry->kind == 0x414E494D && second == (u16)entry->resource_key)))
        {
            count++;
        }
    }

    return count;
}

void func_002B29F0(FieldArchiveListView* object, s32 first, s32 second)
{
    FieldResourceListNode* node = &object->sentinel;

    for (;;)
    {
        node = node->next;

        if (&object->sentinel == node)
        {
            break;
        }

        FieldResourceListEntry* entry = (FieldResourceListEntry*)node;
        u8 enabled = entry->started;

        if (enabled && (enabled ? entry->decoded : 1) &&
            (((entry->kind == 0x43484152 || entry->kind == 0x41545243) &&
              first == (u16)entry->resource_key) ||
             (entry->kind == 0x414E494D && second == (u16)entry->resource_key)))
        {
            entry->ref_count--;
        }
    }
}

void func_002B2AB0(FieldArchiveListView* object, s32 first, s32 second)
{
    FieldResourceListNode* node = &object->sentinel;

    for (;;)
    {
        node = node->next;

        if (&object->sentinel == node)
        {
            break;
        }

        FieldResourceListEntry* entry = (FieldResourceListEntry*)node;
        u8 enabled = entry->started;

        if (enabled && (enabled ? entry->decoded : 1) &&
            (((entry->kind == 0x43484152 || entry->kind == 0x41545243) &&
              first == (u16)entry->resource_key) ||
             (entry->kind == 0x414E494D && second == (u16)entry->resource_key)))
        {
            entry->ref_count++;
        }
    }
}

/**
 * @brief Drop a reference from each loaded character and animation entry with a key, freeing the data of entries
 * that reach zero.
 * @param character_key Key of the CHAR and CTRA entries.
 * @param animation_key Key of the ANIM entries.
 */
void FieldArchiveList::release_character_resources(s32 character_key, u32 animation_key)
{
    LibListSentinel* node = &sentinel;

    for (;;)
    {
        node = node->next;

        if (&sentinel == node)
        {
            break;
        }

        FieldArchiveLoader* entry = reinterpret_cast<FieldArchiveLoader*>(node);
        u8 started = entry->started;

        if (started && (started ? entry->decoded : 1) &&
            (((entry->kind == 'CHAR' || entry->kind == 'ATRC') &&
              character_key == (u16)entry->resource_key) ||
             (entry->kind == 'ANIM' && animation_key == (u16)entry->resource_key)))
        {
            entry->ref_count--;

            if (entry->ref_count <= 0)
            {
                entry->ready = 0;
                entry->decoded = 0;

                if (entry->allocation)
                {
                    resident_queue_allocation_release(g_resident_release_queues, entry->allocation);
                    entry->allocation = 0;
                }
            }
        }
    }
}

void field_release_loader_buffers(FieldResourceLoaderList* owner, s16 load_kind);

/**
 * @brief Allocate a buffer for a packed resource entry and start decoding it as a stream, marking it loaded.
 *
 * When no buffer can be allocated the context's loader list gets load kinds 1 and 2.
 * @param entry Entry to load.
 * @return False when no buffer could be allocated or the stream did not start, otherwise true (also when the entry
 *         has no data).
 */
static inline bool field_start_resource(FieldArchiveLoader* entry)
{
    if (!entry->buffer)
    {
        return true;
    }

    lib_settle_c_heap();
    ResidentResourceHeader* source = (ResidentResourceHeader*)entry->buffer;
    void* heap = resident_exchange_allocation_heap(0);
    u8* buffer = resident_allocate_decode_buffer(g_resident_resource_decoder, source, 0, 1);
    resident_exchange_allocation_heap(heap);
    entry->allocation = buffer;

    if (!entry->allocation)
    {
        FieldResourceLoaderList* owner = g_field_context_ref->context->loader_list;
        field_release_loader_buffers(owner, 1);
        field_release_loader_buffers(owner, 2);
        return false;
    }

    if (!resident_start_stream_decode(g_resident_resource_decoder, &entry->stream,
                                      (ResidentResourceHeader*)entry->buffer, (u8*)RESIDENT_ALIGN_RESOURCE(entry->allocation), 0))
    {
        func_115C20(301, D_335900, 0xA09D, entry->resource_key, 0, 0, 0);
        return false;
    }

    entry->ready = 1;
    entry->decoded = 0;
    return true;
}

/**
 * @brief Decode a packed resource entry into a new buffer from the default heap and mark it loaded and decoded.
 * @param entry Entry to load.
 * @return False when no buffer could be allocated, otherwise true (also when the entry has no data).
 */
static inline bool field_load_resource(FieldArchiveLoader* entry)
{
    ResidentResourceHeader* source = (ResidentResourceHeader*)entry->buffer;

    if (!source)
    {
        return true;
    }

    void* heap = resident_exchange_allocation_heap(0);
    u8* buffer = resident_allocate_decode_buffer(g_resident_resource_decoder, source, 0, 1);
    resident_exchange_allocation_heap(heap);
    entry->allocation = buffer;

    if (!entry->allocation)
    {
        return false;
    }

    resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)entry->buffer,
                                   (void*)RESIDENT_ALIGN_RESOURCE(entry->allocation), 0);
    entry->ready = 1;
    entry->decoded = 1;
    return true;
}

/**
 * @brief Load the selected character and animation resources.
 * @param character_key Key of character resources to process.
 * @param animation_key Key of animation resources to process.
 * @param mode Select synchronous loading when nonzero.
 * @return One when loading succeeds and the resident state permits it, otherwise zero.
 */
u8 FieldArchiveList::load_character_resources(s32 character_key, s32 animation_key, u8 mode)
{
    LibListSentinel* node = &sentinel;
    bool result = true;

    while (result)
    {
        node = node->next;

        if (&sentinel == node)
        {
            break;
        }

        FieldArchiveLoader* entry = reinterpret_cast<FieldArchiveLoader*>(node);
        u8 started = entry->started;

        if (started && !(started ? entry->decoded : 1) &&
            ((entry->kind == 'CHAR' && character_key == (u16)entry->resource_key) ||
             (entry->kind == 'ANIM' && animation_key == (u16)entry->resource_key)))
        {
            if (!mode)
            {
                result = false;
            }

            if (!entry->ready)
            {
                if (mode)
                {
                    if (!field_load_resource(entry))
                    {
                        result = false;
                    }
                }
                else if (!field_start_resource(entry))
                {
                    result = false;
                }
            }
        }
    }

    FieldLoader* loader = g_field_context_ref->context->loader;

    if (!loader)
    {
        result = false;
    }
    else if (!loader->map_ready)
    {
        result = false;
    }

    return result;
}

/**
 * @brief Destroy every listed object whose key matches.
 * @param key Key of the objects to destroy.
 */
void FieldArchiveList::destroy_matching(s32 key)
{
    FieldListLinks* current;
    FieldListLinks* node = list_head()->next;

    for (;;)
    {
        current = node;

        if (!node || list_head() == node)
        {
            break;
        }

        node = node->next;

        if (key == static_cast<FieldArchiveLoader*>(current)->key)
        {
            static_cast<FieldListObject*>(current)->release();
        }
    }
}

/**
 * @brief Destroy every listed loader whose resource kind, resource key and key all match.
 * @param kind Resource kind to match.
 * @param resource_key Resource key to match.
 * @param key Key to match.
 */
void FieldArchiveList::destroy_matching_listed(u32 kind, u32 resource_key, u32 key)
{
    FieldListLinks* current;
    FieldListLinks* node = list_head()->next;

    for (;;)
    {
        current = node;

        if (!node || list_head() == node)
        {
            break;
        }

        node = node->next;
        FieldArchiveLoader* entry = static_cast<FieldArchiveLoader*>(current);

        if (kind == entry->kind && resource_key == entry->resource_key && key == entry->key)
        {
            static_cast<FieldListObject*>(current)->release();
        }
    }
}

u32 func_002B3140(FieldArchiveListView* object, u32 kind, u32 key)
{
    FieldResourceListNode* node = &object->sentinel;
    FieldResourceListNode* sentinel = node;

    for (;;)
    {
        node = node->next;

        if (!node || sentinel == node)
        {
            break;
        }

        FieldResourceListEntry* entry = (FieldResourceListEntry*)node;

        if (kind == entry->kind && key == entry->resource_key)
        {
            return entry->started ? entry->buffer : entry->allocation;
        }
    }

    return 0;
}

/**
 * @brief Decode a packed resource entry into a new buffer from the default heap.
 * @param entry Entry whose packed data to decode.
 * @return The new buffer, or null when the entry has no data or no buffer could be allocated.
 */
static inline u8* field_decode_resource(FieldArchiveLoader* entry)
{
    ResidentResourceHeader* source = (ResidentResourceHeader*)entry->buffer;

    if (!source)
    {
        return 0;
    }

    void* heap = resident_exchange_allocation_heap(0);
    u8* buffer = resident_allocate_decode_buffer(g_resident_resource_decoder, source, 0, 1);
    resident_exchange_allocation_heap(heap);

    if (!buffer)
    {
        return 0;
    }

    resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)entry->buffer,
                                   (void*)(((u32)buffer + 0x7F) & ~0x7F), 0);
    return buffer;
}

/**
 * @brief Find the data of a resource entry, decoding a packed CTRA entry into a new buffer.
 * @param kind Resource kind to match.
 * @param key Resource key to match.
 * @param result Byte receiving 1 when the data was decoded into a new buffer and 0 otherwise, or null.
 * @return The entry's data, the new buffer, or null when no matching entry exists or decoding fails.
 */
void* FieldArchiveList::find_entry_data(u32 kind, u32 key, s8* result)
{
    LibListSentinel* node = &this->sentinel;
    LibListSentinel* sentinel = node;

    for (;;)
    {
        node = node->next;

        if (!node || sentinel == node)
        {
            break;
        }

        FieldArchiveLoader* entry = reinterpret_cast<FieldArchiveLoader*>(node);

        if (kind != entry->kind || key != entry->resource_key)
        {
            continue;
        }

        if (kind == 'ATRC' && entry->started)
        {
            if (result)
            {
                *result = 1;
            }

            return field_decode_resource(entry);
        }

        if (result)
        {
            *result = 0;
        }

        return (void*)RESIDENT_ALIGN_RESOURCE(entry->allocation);
    }

    return 0;
}

/**
 * @brief Destroy the listed objects, keeping the ones flagged to stay when asked to.
 * @param keep_flagged Nonzero keeps the objects with the stay flag.
 */
void FieldArchiveList::destroy_listed(s32 keep_flagged)
{
    FieldListLinks* current;
    FieldListLinks* node = list_head()->next;

    for (;;)
    {
        current = node;

        if (!node || list_head() == node)
        {
            break;
        }

        node = node->next;

        if (reinterpret_cast<FieldArchiveLoader*>(current)->persistent && keep_flagged)
        {
            continue;
        }

        static_cast<FieldListObject*>(current)->release();
    }
}

/** @brief Update the inherited node list while both context gates are clear. */
void FieldArchiveList::update()
{
    ResidentContext* context = g_field_context_ref->context;

    if (!context->loader)
    {
        return;
    }

    if (context->is_suspended || context->loader->is_loading)
    {
        return;
    }

    LibUpdateList& list = *this;
    list.update_nodes();
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002B3410(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

s32 func_002B3440(void* object)
{
    return 12;
}

/** @brief Release every node still in the list. */
FieldArchiveList::~FieldArchiveList()
{
    FieldListLinks* current;
    FieldListLinks* node = list_head()->next;

    for (;;)
    {
        current = node;

        if (!node || list_head() == node)
        {
            break;
        }

        node = node->next;
        static_cast<FieldListObject*>(current)->release();
    }
}
