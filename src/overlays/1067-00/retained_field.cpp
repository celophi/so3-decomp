#include "include_asm.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/resident_data.h"
#include "main/decode_stream.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/lib/renderer.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/heap.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/1067-00/retained_field.h"

void field_release_loader_buffers(FieldResourceLoaderList* owner, s16 load_kind);

/**
 * @brief Release the retained resource's buffers, clear its object lists and detach it from the context.
 */
void FieldSavedState::release_retained_resource()
{
    delete saved_markers;
    saved_markers = 0;
    list4.release_nodes();
    list0.release_nodes();
    list1.release_nodes();
    list2.release_nodes();
    list3.release_nodes();
    list5.release_nodes();
    delete transition_callback;
    g_field_context_ref->context->transition_callback = 0;
}

/**
 * @brief Hand the retained resource's object lists back to the field: each node is detached and appended to the
 * context list it came from.
 */
void FieldSavedState::return_object_lists()
{
    {
        FieldUpdateList* destination = reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds);
        FieldListLinks* current;
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&list0.sentinel)->next;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldListLinks*>(&list0.sentinel) == node)
            {
                break;
            }

            node = node->next;
            lib_object_detach_owner(current);
            destination->append_node(current, -1);
        }
    }

    {
        FieldUpdateList* destination = g_field_context_ref->context->controllers;
        FieldListLinks* current;
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&list1.sentinel)->next;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldListLinks*>(&list1.sentinel) == node)
            {
                break;
            }

            node = node->next;
            lib_object_detach_owner(current);
            destination->append_node(current, -1);
        }
    }

    {
        FieldEffectList* objects = static_cast<FieldEffectList*>(g_field_context_ref->context->effects);
        FieldListLinks* current;
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&list2.sentinel)->next;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldListLinks*>(&list2.sentinel) == node)
            {
                break;
            }

            node = node->next;
            lib_object_detach_owner(current);
            objects->append_node(current, -1);
        }
    }

    {
        FieldEventShapeList* shapes = static_cast<FieldEventShapeList*>(g_field_context_ref->context->event_shapes);
        FieldListLinks* current;
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&list3.sentinel)->next;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldListLinks*>(&list3.sentinel) == node)
            {
                break;
            }

            node = node->next;
            lib_object_detach_owner(current);
            shapes->append_node(current, -1);
        }
    }

    {
        FieldLoaderManager* loaders = static_cast<FieldLoaderManager*>(g_field_context_ref->context->loader_manager);
        FieldListLinks* current;
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&list5.sentinel)->next;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldListLinks*>(&list5.sentinel) == node)
            {
                break;
            }

            node = node->next;
            lib_object_detach_owner(current);
            loaders->append_node(current, -1);
        }
    }
}

/**
 * @brief Take the field's objects into the retained resource: each node of the context lists is detached and
 * appended to the resource's matching list.
 */
void FieldSavedState::take_object_lists()
{
    {
        FieldUpdateList* source = reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds);
        FieldListLinks* current;
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&source->sentinel)->next;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldListLinks*>(&source->sentinel) == node)
            {
                break;
            }

            node = node->next;
            lib_object_detach_owner(current);
            list0.append_node(current, -1);
        }
    }

    {
        FieldUpdateList* source = g_field_context_ref->context->controllers;
        FieldListLinks* current;
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&source->sentinel)->next;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldListLinks*>(&source->sentinel) == node)
            {
                break;
            }

            node = node->next;
            lib_object_detach_owner(current);
            list1.append_node(current, -1);
        }
    }

    {
        FieldEffectList* objects = static_cast<FieldEffectList*>(g_field_context_ref->context->effects);
        FieldListLinks* current;
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&objects->FieldUpdateList::sentinel)->next;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldListLinks*>(&objects->FieldUpdateList::sentinel) == node)
            {
                break;
            }

            node = node->next;
            lib_object_detach_owner(current);
            list2.append_node(current, -1);
        }
    }

    {
        FieldEventShapeList* shapes = static_cast<FieldEventShapeList*>(g_field_context_ref->context->event_shapes);
        FieldListLinks* current;
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&shapes->sentinel)->next;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldListLinks*>(&shapes->sentinel) == node)
            {
                break;
            }

            node = node->next;
            lib_object_detach_owner(current);
            list3.append_node(current, -1);
        }
    }

    {
        FieldLoaderManager* loaders = static_cast<FieldLoaderManager*>(g_field_context_ref->context->loader_manager);
        FieldListLinks* current;
        FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&loaders->FieldUpdateList::sentinel)->next;

        for (;;)
        {
            current = node;

            if (reinterpret_cast<FieldListLinks*>(&loaders->FieldUpdateList::sentinel) == node)
            {
                break;
            }

            node = node->next;
            lib_object_detach_owner(current);
            list5.append_node(current, -1);
        }
    }
}

/** @brief Clear the first two object lists, then destroy the lists and the script context. */
FieldSavedState::~FieldSavedState()
{
    list0.release_nodes();
    list1.release_nodes();
}

/** Marker on the player's marker list. */
struct FieldMarkerNode : public FieldListLinks
{
    u8 unk0c[0xDC];
    float unke8;
    char name[0x10];
    u8 unkfc;
    s8 unkfd;
};

/** @brief Initialize the script registers, stack depth and command flags. */
inline FieldScriptContext::FieldScriptContext()
{
    delay = 0.0f;
    stack_depth = 0;
    instruction_index = 0;
    active_packet = 0;
    result = 0;
    event_mode = 0;
    party_saved = 0;
}

/** @brief Save the field's state: script context, player markers, camera, context links and flags. */
FieldSavedState::FieldSavedState()
{
    unk8d0 = -1;
    context74 = 0;
    unk8b8 = 0;
    FieldUpdateList* markers;
    ResidentContextLoader* loader = g_field_context_ref->context->loader;
    resource_index = loader->map_index;
    step_ground_kind = loader->step_ground_kind;
    step_sound_bank = loader->step_sound_bank;
    FieldMapObject* player = reinterpret_cast<FieldMapObject*>(loader->current_object);

    if (player)
    {
        player_map_flags = player->map_flags;

        if (player->shape_channel)
        {
            move_shape_entries(reinterpret_cast<FieldMapShapeChannel*>(player->shape_channel), &list4);
        }

        player_color_modulation = player->color_modulation;
        shape_heights = player->shape_heights;
        markers = &player->doors;

        if (markers->node_count)
        {
            saved_markers = static_cast<FieldSavedMarker*>(resident_heap_allocate(g_field_context_ref->context->field_heap, 0x180));

            if (saved_markers)
            {
                memset_guess(saved_markers, 0, 0x180);
                s32 i = 0;
                FieldSavedMarker* saved = saved_markers;
                FieldMarkerNode* node = reinterpret_cast<FieldMarkerNode*>(markers);

                for (;;)
                {
                    node = static_cast<FieldMarkerNode*>(node->next);

                    if (reinterpret_cast<FieldMarkerNode*>(markers) == node)
                    {
                        break;
                    }

                    memcpy_guess(saved->name, node->name, 0x10);
                    saved->unk14 = 0;
                    i++;
                    saved->unk00 = node->unke8;
                    saved->unk15 = node->unkfd;
                    saved++;

                    if (i >= 0x10)
                    {
                        break;
                    }
                }
            }
        }
        else
        {
            saved_markers = 0;
        }
    }

    context14 = g_field_context_ref->context->camera;
    FieldTransformMotion* motion = &static_cast<FieldCamera*>(context14)->motion;
    FieldTransformMotion* view = &static_cast<FieldCamera*>(context14)->focus;

    if (motion)
    {
        unk7d0 = motion->current_position;
    }

    if (view)
    {
        unk7e0 = view->current_position;
    }

    memcpy_guess(camera_name, static_cast<FieldCamera*>(context14)->camera_name, 0x11);
    camera_mode = static_cast<FieldCamera*>(context14)->mode;

    if (motion)
    {
        unk800 = motion->target_offset;
    }

    if (view)
    {
        unk810 = view->target_offset;
    }

    FieldDisplayScript* field = reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script);
    script = *field;
    script.owner = 0;
    ResidentContextMenuCamera* receiver_source = g_field_context_ref->context->menu_camera;
    receiver.unk00 = receiver_source->open_packet_offset;
    receiver.unk04 = receiver_source->open_packet;
    receiver.unk08 = receiver_source->close_packet_offset;
    receiver.unk0c = receiver_source->close_packet;
    context3c = static_cast<FieldEventShapeList*>(g_field_context_ref->context->event_shapes);
    context04 = static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager);
    context6c = static_cast<ResidentHeap*>(g_field_context_ref->context->field_heap);
    context34 = static_cast<FieldLoaderManager*>(g_field_context_ref->context->loader_manager);
    context4c = g_field_context_ref->context->controllers;
    context54 = static_cast<FieldEffectList*>(g_field_context_ref->context->effects);
    context58 = g_field_context_ref->context->sounds;
    context64 = g_field_context_ref->context->item_panel;
    context24 = g_field_context_ref->context->sound_banks;
    context28 = g_field_context_ref->context->status_panel;
    context68 = reinterpret_cast<FieldOccluderList*>(g_field_context_ref->context->occluders);
    FieldMapWindow* batch = g_field_context_ref->context->loader->map_window;
    map_caption_key = -1;

    if (batch)
    {
        map_caption_key = batch->caption_key;
    }

    unk8ed_1 = g_field_context_ref->context->unkde_5;
    unk8ed_2 = g_field_context_ref->context->unkdf_1;
    battle_music = g_field_context_ref->context->scripted_battle.music;
    unk8bc = g_field_context_ref->context->unkd4;
    object_slots = g_field_context_ref->context->object_slots;
    fixed_frame_step = g_fixed_frame_step;
    uses_scene_clear_color = loader->uses_scene_clear_color;
    unk8ed_7 = static_cast<FieldDiscNotice*>(g_field_context_ref->context->disc_notice)->unk34_2;
    action_prompt_active = g_field_context_ref->context->action_prompt_active;
    transition_callback = g_field_context_ref->context->transition_callback;
    g_field_context_ref->context->transition_callback = 0;
    FieldCharacterActor* character = static_cast<FieldCharacterActor*>(g_field_context_ref->context->player);
    player_position = character->position;
    memcpy_guess(player_shape_contacts, character->shape_contacts, 0x40);
    return_position = field->return_position;
    return_rotation = field->return_rotation;
    return_camera_heading = field->return_camera_heading;
    battle_area = g_field_context_ref->context->battle_area;
    battle_starting = g_field_context_ref->context->state_flags.battle_starting;
    menu_open = g_field_context_ref->context->state_flags.menu_open;
    action_prompt_disabled = g_field_context_ref->context->action_prompt_disabled;
    unk8ee_3 = static_cast<LibRenderer*>(g_renderer)->unk4468->unkaf;
    unk8ee_2 = static_cast<LibRenderer*>(g_renderer)->unk4464->unkaf;
    unk8ec = field->unk59c;
    resident_store_entry(resident_get_entry_table(resident_get_system()), this, 5);
}

/**
 * @brief Report this object's default list kind.
 * @return Always 1.
 */
s32 FieldScriptContext::get_default_list_kind()
{
    return 1;
}

/**
 * @brief Return the fixed script state value.
 * @return One.
 */
s32 FieldScriptContext::can_run_scripts()
{
    return 1;
}

/**
 * @brief Read the field frame increment.
 * @return Current frame increment.
 */
float FieldScriptContext::current_scale()
{
    return g_frame_ticks;
}

/** @brief Queue the script object for release. */
void FieldScriptContext::release()
{
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Detach the loader and queue it for release. */
void FieldArchiveLoader::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Release the loaded allocation unless it was handed over, and free the part buffer. */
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

/**
 * @brief Drop a reference from the decoded 'CHAR', 'ATRC' and 'ANIM' resources with matching keys.
 * @param character_key Low-halfword key of 'CHAR' and 'ATRC' resources.
 * @param animation_key Low-halfword key of 'ANIM' resources.
 */
void FieldArchiveListView::decrement_counters(s32 character_key, u32 animation_key)
{
    FieldResourceListNode* node = &sentinel;

    for (;;)
    {
        node = node->next;

        if (&sentinel == node)
        {
            break;
        }

        FieldResourceListEntry* entry = (FieldResourceListEntry*)node;
        u8 started = entry->started;

        if (started && (started ? entry->decoded : 1) &&
            (((entry->kind == 'CHAR' || entry->kind == 'ATRC') &&
              character_key == (u16)entry->resource_key) ||
             (entry->kind == 'ANIM' && animation_key == (u16)entry->resource_key)))
        {
            entry->ref_count--;
        }
    }
}

/**
 * @brief Add a reference to the decoded 'CHAR', 'ATRC' and 'ANIM' resources with matching keys.
 * @param character_key Low-halfword key of 'CHAR' and 'ATRC' resources.
 * @param animation_key Low-halfword key of 'ANIM' resources.
 */
void FieldArchiveListView::increment_counters(s32 character_key, s32 animation_key)
{
    FieldResourceListNode* node = &sentinel;

    for (;;)
    {
        node = node->next;

        if (&sentinel == node)
        {
            break;
        }

        FieldResourceListEntry* entry = (FieldResourceListEntry*)node;
        u8 started = entry->started;

        if (started && (started ? entry->decoded : 1) &&
            (((entry->kind == 'CHAR' || entry->kind == 'ATRC') &&
              character_key == (u16)entry->resource_key) ||
             (entry->kind == 'ANIM' && animation_key == (u16)entry->resource_key)))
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
void FieldArchiveListView::release_character_resources(s32 character_key, u32 animation_key)
{
    FieldResourceListNode* node = &sentinel;

    for (;;)
    {
        node = node->next;

        if (&sentinel == node)
        {
            break;
        }

        FieldResourceListEntry* entry = (FieldResourceListEntry*)node;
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
                    resident_queue_allocation_release(g_resident_release_queues, (void*)entry->allocation);
                    entry->allocation = 0;
                }
            }
        }
    }
}

/**
 * @brief Decode a packed resource entry into a new buffer from the default heap and mark it loaded and decoded.
 * @param entry Entry to load.
 * @return False when no buffer could be allocated, otherwise true (also when the entry has no data).
 */
static inline bool field_load_resource(FieldResourceListEntry* entry)
{
    ResidentResourceHeader* source = (ResidentResourceHeader*)entry->buffer;

    if (!source)
    {
        return true;
    }

    void* heap = resident_exchange_allocation_heap(0);
    u8* buffer = resident_allocate_decode_buffer(g_resident_resource_decoder, source, 0, 1);
    resident_exchange_allocation_heap(heap);
    entry->allocation = (u32)buffer;

    if (!entry->allocation)
    {
        return false;
    }

    resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)entry->buffer,
                                   (void*)((entry->allocation + 0x7F) & ~0x7F), 0);
    entry->ready = 1;
    entry->decoded = 1;
    return true;
}

/**
 * @brief Allocate a buffer for a packed resource entry and start decoding it as a stream, marking it loaded.
 *
 * When no buffer can be allocated the context's loader list gets load kinds 1 and 2.
 * @param entry Entry to load.
 * @return False when no buffer could be allocated or the stream did not start, otherwise true (also when the entry
 *         has no data).
 */
static inline bool field_start_resource(FieldResourceListEntry* entry)
{
    if (!entry->buffer)
    {
        return true;
    }

    func_00433AA0();
    ResidentResourceHeader* source = (ResidentResourceHeader*)entry->buffer;
    void* heap = resident_exchange_allocation_heap(0);
    u8* buffer = resident_allocate_decode_buffer(g_resident_resource_decoder, source, 0, 1);
    resident_exchange_allocation_heap(heap);
    entry->allocation = (u32)buffer;

    if (!entry->allocation)
    {
        FieldResourceLoaderList* owner = (FieldResourceLoaderList*)g_field_context_ref->context->loader_list;
        field_release_loader_buffers(owner, 1);
        field_release_loader_buffers(owner, 2);
        return false;
    }

    if (!resident_start_stream_decode(g_resident_resource_decoder, (ResidentDecodeStream*)entry->stream,
                                      (ResidentResourceHeader*)entry->buffer, (u8*)((entry->allocation + 0x7F) & ~0x7F), 0))
    {
        return false;
    }

    entry->ready = 1;
    entry->decoded = 0;
    return true;
}

/**
 * @brief Load the selected character and animation resources.
 * @param object Resource list to process.
 * @param character_key Key of character resources to process.
 * @param animation_key Key of animation resources to process.
 * @param mode Select synchronous loading when nonzero.
 * @return One when loading succeeds and the resident state permits it, otherwise zero.
 */
u8 load_character_resources(FieldArchiveListView* object, s32 character_key, s32 animation_key, u8 mode)
{
    FieldResourceListNode* node = &object->sentinel;
    bool result = true;

    while (result)
    {
        node = node->next;

        if (&object->sentinel == node)
        {
            break;
        }

        FieldResourceListEntry* entry = (FieldResourceListEntry*)node;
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

    ResidentContextLoader* loader = g_field_context_ref->context->loader;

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

/** List object keyed by the word at 0x44. */
class FieldKeyedListObject : public FieldListObject
{
public:
    u8 unk14[8];
    u32 unk1c;
    u32 unk20;
    u8 unk24[0x20];
    s32 key;
};

/**
 * @brief Destroy every listed object whose key matches.
 * @param key Key of the objects to destroy.
 */
void FieldArchiveListView::destroy_matching(s32 key)
{
    FieldListLinks* current;
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel)->next;

    for (;;)
    {
        current = node;

        if (!node || reinterpret_cast<FieldListLinks*>(&sentinel) == node)
        {
            break;
        }

        node = node->next;

        if (key == static_cast<FieldKeyedListObject*>(current)->key)
        {
            static_cast<FieldListObject*>(current)->release();
        }
    }
}

/**
 * @brief Destroy every listed object whose resource kind, resource key and key all match.
 * @param object Resource list to walk.
 * @param kind Resource kind to match.
 * @param resource_key Resource key to match.
 * @param key Key to match.
 */
void destroy_matching_listed(FieldArchiveListView* object, u32 kind, u32 resource_key, u32 key)
{
    FieldListLinks* current;
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&object->sentinel)->next;

    for (;;)
    {
        current = node;

        if (!node || reinterpret_cast<FieldListLinks*>(&object->sentinel) == node)
        {
            break;
        }

        node = node->next;
        FieldKeyedListObject* entry = static_cast<FieldKeyedListObject*>(current);

        if (kind == entry->unk1c && resource_key == entry->unk20 && key == entry->key)
        {
            static_cast<FieldListObject*>(current)->release();
        }
    }
}

u32 FieldArchiveListView::find_entry_size(u32 kind, u32 key)
{
    FieldResourceListNode* node = &this->sentinel;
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
static inline u8* field_decode_resource(FieldResourceListEntry* entry)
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
void* FieldArchiveListView::find_entry_data(u32 kind, u32 key, s8* result)
{
    FieldResourceListNode* node = &this->sentinel;
    FieldResourceListNode* sentinel = node;

    for (;;)
    {
        node = node->next;

        if (!node || sentinel == node)
        {
            break;
        }

        FieldResourceListEntry* entry = (FieldResourceListEntry*)node;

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

        return (void*)((entry->allocation + 0x7F) & ~0x7F);
    }

    return 0;
}

/**
 * @brief Destroy the listed objects, keeping the ones flagged to stay when asked to.
 * @param keep_flagged Nonzero keeps the objects with the stay flag.
 */
void FieldArchiveListView::destroy_listed(s32 keep_flagged)
{
    FieldListLinks* current;
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel)->next;

    for (;;)
    {
        current = node;

        if (!node || reinterpret_cast<FieldListLinks*>(&sentinel) == node)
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

    if (context->is_suspended || (context->loader->load_flags & 1))
    {
        return;
    }

    LibUpdateList& list = *this;
    list.update_nodes();
}

void FieldArchiveList::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Report this object's default list kind.
 * @return Always 12.
 */
s32 FieldArchiveList::get_default_list_kind()
{
    return 12;
}

/** @brief Release every node still in the list. */
FieldArchiveList::~FieldArchiveList()
{
    FieldListLinks* current;
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel)->next;

    for (;;)
    {
        current = node;

        if (!node || reinterpret_cast<FieldListLinks*>(&sentinel) == node)
        {
            break;
        }

        node = node->next;
        static_cast<FieldListObject*>(current)->release();
    }
}
