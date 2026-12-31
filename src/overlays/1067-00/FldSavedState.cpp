#include "include_asm.h"
#include "align.h"
#include "overlays/1067-00/NPCCharacter.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/FldScenario.h"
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
#include "overlays/1067-00/FldSavedState.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/HeroCharacter.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/field_context.h"

void field_release_loader_buffers(FieldResourceLoaderList* owner, s16 load_kind);

/**
 * @brief Release the retained resource's buffers, clear its object lists and detach it from the context.
 */
void FieldSavedState::release_retained_resource()
{
    delete door_settings;
    door_settings = 0;
    player_shapes.release_nodes();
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
        FieldUpdateList* destination = g_field_context_ref->context->sounds;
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
        FieldEffectList* objects = g_field_context_ref->context->effects;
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
        FieldEventShapeList* shapes = g_field_context_ref->context->event_shapes;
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
        FieldLoaderManager* loaders = g_field_context_ref->context->loader_manager;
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
        FieldUpdateList* source = g_field_context_ref->context->sounds;
        FieldListLinks* current;
        FieldListLinks* node = source->list_head()->next;

        for (;;)
        {
            current = node;

            if (source->list_head() == node)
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
        FieldListLinks* node = source->list_head()->next;

        for (;;)
        {
            current = node;

            if (source->list_head() == node)
            {
                break;
            }

            node = node->next;
            lib_object_detach_owner(current);
            list1.append_node(current, -1);
        }
    }

    {
        FieldEffectList* objects = g_field_context_ref->context->effects;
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
        FieldEventShapeList* shapes = g_field_context_ref->context->event_shapes;
        FieldListLinks* current;
        FieldListLinks* node = shapes->list_head()->next;

        for (;;)
        {
            current = node;

            if (shapes->list_head() == node)
            {
                break;
            }

            node = node->next;
            lib_object_detach_owner(current);
            list3.append_node(current, -1);
        }
    }

    {
        FieldLoaderManager* loaders = g_field_context_ref->context->loader_manager;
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

/** @brief Initialize the script registers, stack depth and command flags. */
inline FieldScriptContext::FieldScriptContext()
{
    delay = 0.0f;
    stack_depth = 0;
    instruction_index = 0;
    active_packet = 0;
    result = 0;
    event_active = 0;
    party_saved = 0;
}

/** @brief Save the field's state: script context, player markers, camera, context links and flags. */
FieldSavedState::FieldSavedState()
{
    enemy_battle_flag = -1;
    battle_heap = 0;
    battle_heap_block = 0;
    FieldUpdateList* doors;
    FieldLoader* loader = g_field_context_ref->context->loader;
    map_index = loader->map_index;
    step_ground_kind = loader->step_ground_kind;
    step_sound_bank = loader->step_sound_bank;
    FieldMapObject* player = static_cast<FieldMapObject*>(loader->current_object);

    if (player)
    {
        player_map_flags = player->map_flags;

        if (player->shape_channel)
        {
            move_shape_entries(static_cast<FieldMapShapeChannel*>(player->shape_channel), &player_shapes);
        }

        player_color_modulation = player->color_modulation;
        shape_heights = player->shape_heights;
        doors = &player->doors;

        if (doors->node_count)
        {
            door_settings = static_cast<FieldDoorSetting*>(
                resident_heap_allocate(g_field_context_ref->context->field_heap, FIELD_SAVED_DOOR_COUNT * sizeof(FieldDoorSetting)));

            if (door_settings)
            {
                memset(door_settings, 0, FIELD_SAVED_DOOR_COUNT * sizeof(FieldDoorSetting));
                s32 i = 0;
                FieldDoorSetting* saved = door_settings;
                FieldDoor* node = reinterpret_cast<FieldDoor*>(doors);

                for (;;)
                {
                    node = static_cast<FieldDoor*>(node->next);

                    if (reinterpret_cast<FieldDoor*>(doors) == node)
                    {
                        break;
                    }

                    memcpy(saved->name, node->name, 0x10);
                    saved->name[0x10] = 0;
                    i++;
                    saved->frame = node->frame;
                    saved->state = node->state;
                    saved++;

                    if (i >= FIELD_SAVED_DOOR_COUNT)
                    {
                        break;
                    }
                }
            }
        }
        else
        {
            door_settings = 0;
        }
    }

    camera = g_field_context_ref->context->camera;
    FieldTransformMotion* motion = &camera->motion;
    FieldTransformMotion* view = &camera->focus;

    if (motion)
    {
        camera_position = motion->current_position;
    }

    if (view)
    {
        focus_position = view->current_position;
    }

    memcpy(camera_name, camera->camera_name, 0x11);
    camera_mode = camera->mode;

    if (motion)
    {
        camera_offset = motion->target_offset;
    }

    if (view)
    {
        focus_offset = view->target_offset;
    }

    FieldDisplayScript* field = g_field_context_ref->context->script;
    script = *field;
    script.owner = 0;
    FieldMenuCamera* menu_camera = g_field_context_ref->context->menu_camera;
    menu_packets.open_packet_offset = menu_camera->open_packet_offset;
    menu_packets.open_packet = menu_camera->open_packet;
    menu_packets.close_packet_offset = menu_camera->close_packet_offset;
    menu_packets.close_packet = menu_camera->close_packet;
    event_shapes = g_field_context_ref->context->event_shapes;
    object_manager = g_field_context_ref->context->object_manager;
    field_heap = g_field_context_ref->context->field_heap;
    loader_manager = g_field_context_ref->context->loader_manager;
    controllers = g_field_context_ref->context->controllers;
    effects = g_field_context_ref->context->effects;
    sounds = g_field_context_ref->context->sounds;
    item_panel = g_field_context_ref->context->item_panel;
    sound_banks = g_field_context_ref->context->sound_banks;
    status_panel = g_field_context_ref->context->status_panel;
    occluders = g_field_context_ref->context->occluders;
    FieldMapWindow* batch = g_field_context_ref->context->loader->map_window;
    map_caption_key = -1;

    if (batch)
    {
        map_caption_key = batch->caption_key;
    }

    script_map_flag = g_field_context_ref->context->script_map_flag;
    near_save_point = g_field_context_ref->context->near_save_point;
    after_battle_music = g_field_context_ref->context->scripted_battle.music;
    screen_step = g_field_context_ref->context->screen_step;
    object_slots = g_field_context_ref->context->object_slots;
    fixed_frame_step = g_fixed_frame_step;
    uses_scene_clear_color = loader->uses_scene_clear_color;
    unk8ed_7 = g_field_context_ref->context->disc_notice->unk34_2;
    action_prompt_active = g_field_context_ref->context->action_prompt_active;
    transition_callback = g_field_context_ref->context->transition_callback;
    g_field_context_ref->context->transition_callback = 0;
    FieldCharacterActor* character = g_field_context_ref->context->player;
    player_position = character->position;
    memcpy(player_shape_contacts, character->shape_contacts, 0x40);
    return_position = field->return_position;
    return_rotation = field->return_rotation;
    return_camera_heading = field->return_camera_heading;
    battle_area = g_field_context_ref->context->battle_area;
    battle_starting = g_field_context_ref->context->state_flags.battle_starting;
    menu_open = g_field_context_ref->context->state_flags.menu_open;
    action_prompt_disabled = g_field_context_ref->context->action_prompt_disabled;
    glow_enabled = static_cast<LibRenderer*>(g_renderer)->glow_pass->enabled;
    blur_enabled = static_cast<LibRenderer*>(g_renderer)->blur_pass->enabled;
    unk8ec = field->unk59c;
    resident_store_entry(resident_get_entry_table(resident_get_system()), this, RESIDENT_ENTRY_SAVED_FIELD);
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
void FieldArchiveList::decrement_counters(s32 character_key, u32 animation_key)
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
        }
    }
}

/**
 * @brief Add a reference to the decoded 'CHAR', 'ATRC' and 'ANIM' resources with matching keys.
 * @param character_key Low-halfword key of 'CHAR' and 'ATRC' resources.
 * @param animation_key Low-halfword key of 'ANIM' resources.
 */
void FieldArchiveList::increment_counters(s32 character_key, s32 animation_key)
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
            entry->ref_count++;
        }
    }
}

/**
 * @brief Drop a reference from each loaded character and animation entry with a key, freeing the data of entries
 * that reach zero.
 * @param character_key Key of the CHAR and ATRC entries.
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
        return false;
    }

    entry->ready = 1;
    entry->decoded = 0;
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

u32 FieldArchiveList::find_entry_size(u32 kind, u32 key)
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

        if (kind == entry->kind && key == entry->resource_key)
        {
            return (u32)entry->data();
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
                                   align_128(buffer), 0);
    return buffer;
}

/**
 * @brief Find the data of a resource entry, decoding a packed ATRC entry into a new buffer.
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
