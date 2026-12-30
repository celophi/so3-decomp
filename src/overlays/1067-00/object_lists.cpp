#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/1067-00/field_delta.h"
#include "clamp.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/particle_effects.h"

/** @brief Report whether node is the list head, ending a circular walk. */
static inline bool is_list_head(const void* head, const void* node)
{
    if (head == node)
    {
        return true;
    }

    return false;
}

/** @brief Report whether area equals the item's battle area, or the context's when the item has none (-1). */
static inline bool same_area(s32 area, const FieldEnemyActor* item)
{
    s32 item_area = item->battle_area == -1 ? g_field_context_ref->context->battle_area : item->battle_area;
    return item_area == area;
}

/** @brief Report whether kind equals the item's battle kind. */
static inline bool same_kind(u8 kind, const FieldEnemyActor* item)
{
    return item->battle_formation == kind;
}

void FieldCallback::reserved_callback()
{
}

/** @brief Default handler that performs no work. */
void FieldListObject::reserved_slot_5()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 FieldObjectManager::get_default_list_kind()
{
    return 4;
}

FieldObjectManager::~FieldObjectManager()
{
    lib_object_detach_owner(&root_transform);
}

/** @brief Ask every listed character to unload. */
void FieldObjectManager::request_character_unloads()
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (!node || list_head() == node)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(node);

        if (object->type_flags & FIELD_TYPE_CHARACTER)
        {
            field_character_request_unload(static_cast<FieldCharacterActor*>(object), 1);
        }
    }
}

/**
 * @brief Pass the renderable entries of each listed character's scene to the g_renderer manager.
 *
 * Inactive characters and characters without a scene are skipped. At most 32
 * entries are collected per character.
 */
void FieldListLinks::submit_character_entries()
{
    void* entries[32];
    FieldListLinks* link = this;

    for (;;)
    {
        link = link->next;

        if (!link || this == link)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(link);

        if ((object->type_flags & FIELD_TYPE_CHARACTER) && object->is_active())
        {
            LibEntryManager* table = (LibEntryManager*)object->scene;

            if (table)
            {
                s32 count = 0;
                void* entry = lib_find_renderable_entry(table, 0);

                while (entry && count < 32)
                {
                    entries[count++] = entry;
                    entry = lib_find_next_renderable_entry(table, entry);
                }

                if (count > 0)
                {
                    lib_renderer_cull_objects(g_renderer, count, entries);
                }
            }
        }
    }
}

/** @brief Clear the footprint flags of every listed actor. */
void FieldObjectManager::clear_actor_footprint_flags()
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (!node || list_head() == node)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(node);

        if (object->type_flags & FIELD_TYPE_ACTOR)
        {
            static_cast<FieldActor*>(object)->footprint_flags = 0;
        }
    }
}

void FieldUpdateList::release_nodes()
{
    FieldListLinks* list = list_head();
    FieldListLinks* current;
    FieldListLinks* node = list->next;

    for (;;)
    {
        current = node;

        if (!node || list == node)
        {
            break;
        }

        node = node->next;
        lib_object_detach_owner(current);
        static_cast<FieldListObject*>(current)->release();
    }
}

/** @brief Delete the node through its virtual destructor. */
void FieldListObject::release()
{
    delete this;
}

/**
 * @brief Put each listed object back in its initial state.
 *
 * Rigid bodies return to their initial pose, type-0x20000 objects are
 * detached and released, and enemies without a parent go back to their
 * spawn position. Afterwards the shared camera image, if any, is destroyed
 * and its user count cleared.
 */
void FieldListLinks::reset_object_states()
{
    FieldObject* current;
    FieldListLinks* node = next;

    for (;;)
    {
        current = static_cast<FieldObject*>(node);

        if (!node || this == node)
        {
            break;
        }

        node = node->next;

        if (current->type_flags & FIELD_TYPE_RIGID_BODY)
        {
            static_cast<FieldRigidBody*>(current)->reset_to_initial_pose(1);
        }
        else if (current->type_flags & FIELD_TYPE_ITEM_DROP)
        {
            lib_object_detach_owner(current);
            current->release();
        }
        else if (current->type_flags & FIELD_TYPE_ENEMY)
        {
            FieldEnemyActor* actor = static_cast<FieldEnemyActor*>(current);

            if (!actor->has_parent())
            {
                actor->set_position(reinterpret_cast<const FieldVec4A*>(&actor->spawn_position));
            }
        }
    }

    FieldSharedCameraImage* holder = g_shared_camera_image;

    if (holder)
    {
        holder->release_held_object();
        holder->users = 0;
    }
}

void FieldCharacterActor::set_position(const FieldVec4A* value)
{
    FieldAnimatedActor::set_position(value);
    home_position = *value;
}

/**
 * @brief Show or hide the listed actors and type-0x20000 objects.
 *
 * Suspended objects are skipped. With mode 2 or more, each object's own
 * is_hidden and models_hidden flags are restored and the player's shadow switch is
 * re-armed; otherwise mode and arg are passed to set_visible.
 * @param mode Visibility passed to set_visible, or 2 or more to restore each object's own settings.
 * @param arg Second set_visible argument when mode is below 2.
 */
void FieldListLinks::set_actors_visible(s8 mode, s32 arg)
{
    FieldListLinks* link = this;

    if (mode >= 2)
    {
        for (;;)
        {
            link = link->next;

            if (this == link)
            {
                break;
            }

            FieldObject* object = static_cast<FieldObject*>(link);

            if ((object->type_flags & (FIELD_TYPE_ACTOR | FIELD_TYPE_ITEM_DROP)) && !object->has_id_flags(FIELD_OBJECT_ID_SUSPENDED))
            {
                object->set_visible(!object->is_hidden, 0);
                object->set_models_visible(!object->models_hidden);

                if (object->type_flags & FIELD_TYPE_PLAYER)
                {
                    FieldPlayerActor* actor = static_cast<FieldPlayerActor*>(object);
                    schedule_shadow_switch(actor, actor->shadow_copies_shown);
                }
            }
        }
    }
    else
    {
        for (;;)
        {
            link = link->next;

            if (!link || this == link)
            {
                break;
            }

            FieldObject* object = static_cast<FieldObject*>(link);

            if ((object->type_flags & (FIELD_TYPE_ACTOR | FIELD_TYPE_ITEM_DROP)) && !object->has_id_flags(FIELD_OBJECT_ID_SUSPENDED))
            {
                object->set_visible(mode, arg);
            }
        }
    }
}

/**
 * @brief Load each listed actor's resource again.
 * @param arg Unused interface argument.
 */
void FieldObjectManager::on_notify(void* arg)
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (!node || list_head() == node)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(node);

        if (object->type_flags & FIELD_TYPE_ACTOR)
        {
            static_cast<FieldActor*>(object)->reload_resource();
        }
    }
}

/**
 * @brief Test the listed shaped objects other than self with collision_hits_segment.
 *
 * Named actor bases without type bit 0x200, inactive actors, actors without
 * collision and actors without a shape channel are skipped.
 * @param self Object to skip; nothing is tested while it passes through objects.
 * @param arg0 First argument passed to collision_hits_segment.
 * @param arg1 Second argument passed to collision_hits_segment.
 * @return 1 when a test succeeds, otherwise 0.
 */
bool FieldListLinks::test_listed_shapes(FieldActor* self, void* arg0, void* arg1)
{
    if (self->has_actor_flags(ACTOR_FLAG_PASS_THROUGH_OBJECTS))
    {
        return 0;
    }

    FieldListLinks* link = this;
    FieldListLinks* skip = self;

    for (;;)
    {
        link = link->next;

        if (!link || this == link)
        {
            break;
        }

        if (link == skip)
        {
            continue;
        }

        FieldObject* object = static_cast<FieldObject*>(link);
        u32 flags = object->type_flags;

        if (!(flags & FIELD_TYPE_SHAPED))
        {
            continue;
        }

        if ((flags & FIELD_TYPE_NAMED_ACTOR_BASE) && !(flags & 0x200))
        {
            continue;
        }

        FieldActor* body = static_cast<FieldActor*>(object);

        if (!body->is_active())
        {
            continue;
        }

        if (body->has_actor_flags(ACTOR_FLAG_NO_COLLISION))
        {
            continue;
        }

        FieldShapeChannel* shape = body->shape_channel;

        if (shape && collision_hits_segment(shape->get_shape(), arg0, arg1))
        {
            return 1;
        }
    }

    return 0;
}

FieldShapeResource* FieldShapeChannel::get_shape()
{
    return this;
}

/**
 * @brief Test whether the actor is loaded, past its activation delay and not hidden.
 * @return True when it is.
 */
bool FieldActor::is_active()
{
    if (!FieldObject::is_active())
    {
        return false;
    }

    return is_hidden ? false : true;
}

/**
 * @brief Find the first listed shaped object whose shape overlaps the target's shape (collisions_touch).
 *
 * The target itself, named actor bases without type bit 0x200, players still
 * repelling, inactive actors, actors without collision and actors without a
 * shape channel are skipped. When the target is an enemy that ignores player
 * contact, players are skipped; enemies are skipped when they ignore player
 * contact themselves or the target is a player still repelling.
 * @param target In: object whose shape is tested; nothing is tested while it passes through objects. Out: the object found.
 * @return True when an object is found; it is also stored in last_match.
 */
bool FieldObjectManager::find_overlapping_object(FieldActor** target)
{
    if ((*target)->has_actor_flags(ACTOR_FLAG_PASS_THROUGH_OBJECTS))
    {
        return false;
    }

    bool active = false;

    if (((*target)->type_flags & FIELD_TYPE_PLAYER) && static_cast<FieldPlayerActor*>(*target)->repel_time > 0.0f)
    {
        active = true;
    }

    FieldListLinks* link = list_head();
    FieldShapeChannel* own = (*target)->shape_channel;

    for (;;)
    {
        link = link->next;

        if (!link || list_head() == link)
        {
            break;
        }

        if (link == *target)
        {
            continue;
        }

        FieldObject* object = static_cast<FieldObject*>(link);
        u32 flags = object->type_flags;

        if (!(flags & FIELD_TYPE_SHAPED))
        {
            continue;
        }

        if ((flags & FIELD_TYPE_NAMED_ACTOR_BASE) && !(flags & 0x200))
        {
            continue;
        }

        if ((flags & FIELD_TYPE_PLAYER) && static_cast<FieldPlayerActor*>(object)->repel_time > 0.0f)
        {
            continue;
        }

        FieldActor* body = static_cast<FieldActor*>(object);

        if (!body->is_active())
        {
            continue;
        }

        if (body->has_actor_flags(ACTOR_FLAG_NO_COLLISION))
        {
            continue;
        }

        if (((*target)->type_flags & FIELD_TYPE_ENEMY) && static_cast<FieldEnemyActor*>(*target)->ignores_player_contact && (body->type_flags & FIELD_TYPE_PLAYER))
        {
            continue;
        }

        if ((body->type_flags & FIELD_TYPE_ENEMY) && (static_cast<FieldEnemyActor*>(body)->ignores_player_contact || active))
        {
            continue;
        }

        FieldShapeChannel* shape = body->shape_channel;

        if (shape && collisions_touch(shape->get_shape(), own->get_shape()))
        {
            last_match = body;
            *target = body;
            return true;
        }
    }

    return false;
}

FieldShapeResource* FieldBoundShapeChannel::get_shape()
{
    return &body_shape;
}

/**
 * @brief Find a listed object, not a copy, that has a resource's scene loaded.
 * @param key Resource key.
 * @return The first matching object, or null if none matches.
 */
FieldObject* FieldObjectManager::find_loaded_object_by_resource(s32 key)
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (!node || list_head() == node)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(node);

        if (!object->is_copy && key == object->resource_key && object->scene != 0)
        {
            return object;
        }
    }

    return 0;
}

/**
 * @brief Sort field nodes by height and run their update handlers.
 *
 * Keep snapshot entry zero in place. Skip detached and
 * suspended nodes, then release the snapshot after all passes.
 */
void FieldObjectManager::update_nodes()
{
    if (g_field_context_ref->context->state_flags.menu_active)
    {
        return;
    }

    active_node_count = node_count;
    active_node_buffer = new(0) void*[active_node_count];
    lib_list_collect_nodes_by_kind(this, active_node_buffer);

    for (bool swapped = true; swapped;)
    {
        swapped = false;

        for (s32 i = 1; i < active_node_count - 1; i++)
        {
            FieldObject* first = static_cast<FieldObject*>(active_node_buffer[i]);
            FieldObject* second = static_cast<FieldObject*>(active_node_buffer[i + 1]);
            float first_key = (first->type_flags & FIELD_TYPE_RIGID_BODY) ? static_cast<FieldRigidBody*>(first)->world_centre.y : first->position.y;
            float second_key = (second->type_flags & FIELD_TYPE_RIGID_BODY) ? static_cast<FieldRigidBody*>(second)->world_centre.y : second->position.y;

            if (first_key > second_key)
            {
                active_node_buffer[i] = second;
                swapped = true;
                active_node_buffer[i + 1] = first;
            }
        }
    }

    s32 count = active_node_count;
    FieldObject* focus = g_field_context_ref->context->loader->current_object;

    if (!focus || (focus && focus->activation_delay <= 0.0f))
    {
        for (active_node_index = 0; active_node_index < active_node_count; active_node_index++)
        {
            FieldObject* object = static_cast<FieldObject*>(active_node_buffer[active_node_index]);

            if (object && object->is_listed && !object->has_id_flags(FIELD_OBJECT_ID_SUSPENDED))
            {
                lib_update_list_update_node(this, object);
            }
        }

        for (s32 i = 0; i < count; i++)
        {
            FieldObject* object = static_cast<FieldObject*>(active_node_buffer[i]);

            if (object && object->is_listed && !object->has_id_flags(FIELD_OBJECT_ID_SUSPENDED) && (object->type_flags & FIELD_TYPE_ACTOR))
            {
                static_cast<FieldActor*>(object)->step_motion();
            }
        }

        for (s32 i = 0; i < count; i++)
        {
            FieldObject* object = static_cast<FieldObject*>(active_node_buffer[i]);

            if (object && object->is_listed && !object->has_id_flags(FIELD_OBJECT_ID_SUSPENDED) && (object->type_flags & FIELD_TYPE_ACTOR)
                && object->is_active())
            {
                static_cast<FieldActor*>(object)->resolve_collisions();
            }
        }

        for (s32 i = 0; i < count; i++)
        {
            FieldObject* object = static_cast<FieldObject*>(active_node_buffer[i]);

            if (object && object->is_listed && !object->has_id_flags(FIELD_OBJECT_ID_SUSPENDED) && (object->type_flags & FIELD_TYPE_ACTOR)
                && object->is_active())
            {
                static_cast<FieldActor*>(object)->step_physics();
            }
        }
    }

    for (s32 j = 0; j < count; j++)
    {
        FieldObject* object = static_cast<FieldObject*>(active_node_buffer[j]);

        if (object && object->is_listed && !object->has_id_flags(FIELD_OBJECT_ID_SUSPENDED))
        {
            object->apply_motion();
        }
    }

    delete[] active_node_buffer;
    active_node_buffer = 0;
}

/** @brief Perform the default actor handler. */
void FieldObject::apply_motion()
{
}

/** @brief Perform the default actor handler. */
void FieldActor::step_physics()
{
}

/** @brief Keep the current position as the previous one and clear the correction. */
void FieldActor::step_motion()
{
    begin_motion_frame();
}

/**
 * @brief Turn fog on or off in the scene of every listed object that has one.
 * @param flag Nonzero for fog.
 */
void FieldObjectManager::set_scene_fog(s32 flag)
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (!node || list_head() == node)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(node);

        if (object->scene)
        {
            lib_scene_set_fog((LibEntryManager*)object->scene, flag != 0, 0);
        }
    }
}

/**
 * @brief Queue listed objects for release on the field context's rings.
 * @param only_keyed Nonzero to skip objects whose id is zero.
 */
void FieldObjectManager::queue_object_releases(s32 only_keyed)
{
    FieldListLinks* node = list_head()->next;

    for (;;)
    {
        FieldListLinks* current = node;

        if (!node || list_head() == node)
        {
            break;
        }

        node = node->next;

        if (!only_keyed || static_cast<FieldObject*>(current)->object_id)
        {
            field_release_queue_push(g_field_context_ref->context->release_rings, current);
        }
    }
}

/**
 * @brief Update the listed objects, then point the context's FieldBattleResourcePreloader at the nearest enemy.
 *
 * Skipped while context flags or the focus object block it. Otherwise runs
 * update_nodes, then finds the enemy with a battle group nearest to the
 * player. The context's FieldBattleResourcePreloader, created on first use,
 * is updated through select_battle when its battle differs from
 * that enemy's.
 */
void FieldObjectManager::update()
{
    ResidentContext* ctx = g_field_context_ref->context;

    if (ctx->state_flags.battle_starting || ctx->is_disc_notice_shown() || g_field_context_ref->context->is_suspended
        || g_field_context_ref->context->state_flags.exit_pending || !g_field_context_ref->context->loader->current_object)
    {
        return;
    }

    if (g_field_context_ref->context->state_flags.menu_open)
    {
        return;
    }

    update_nodes();
    FieldObject* focus = g_field_context_ref->context->loader->current_object;

    if (!focus)
    {
        return;
    }

    if (!focus->is_active())
    {
        return;
    }

    if (g_field_context_ref->context->script->event_active)
    {
        return;
    }

    if (g_field_context_ref->context->loader->shapes_hold_objects)
    {
        return;
    }

    const FieldVec4A* center = &g_field_context_ref->context->player->position;
    FieldEnemyActor* nearest = 0;
    float best = 3.4028235e38f;
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(this);

    for (;;)
    {
        node = node->next;

        if (!node || is_list_head(this, node))
        {
            break;
        }

        FieldEnemyActor* item = static_cast<FieldEnemyActor*>(node);

        if (!(item->type_flags & FIELD_TYPE_ENEMY) || item->has_id_flags(FIELD_OBJECT_ID_SUSPENDED) || item->battle_id == -1)
        {
            continue;
        }

        FieldDelta delta;
        delta = field_delta(item->position, *center);
        float distance = field_length(delta);

        if (distance < best)
        {
            best = distance;
            nearest = item;
        }
    }

    if (!nearest)
    {
        return;
    }

    FieldBattleResourcePreloader* preloader = g_field_context_ref->context->battle_preloader;

    if (!preloader)
    {
        preloader = new(0) FieldBattleResourcePreloader;
        g_field_context_ref->context->battle_preloader = preloader;
        g_field_context_ref->context->loader_list->insert(preloader);
    }

    s32 current_id = preloader->battle_id;

    if (nearest->battle_id != current_id || !same_area(preloader->battle_area, nearest) || !same_kind(preloader->battle_formation, nearest))
    {
        s32 id = nearest->battle_id;
        u8 kind = nearest->battle_formation;
        preloader->select_battle(id, (nearest->battle_area == -1 ? g_field_context_ref->context->battle_area : nearest->battle_area), kind, -1, 1);
    }
}

void FieldResourcePreloader::allocate_requests(s32 count)
{
    if (uses_current_heap)
    {
        if (requests)
        {
            delete[] requests;
        }

        requests = new(0) FieldPreloadRequest[count];
    }
    else
    {
        void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->field_heap);

        if (requests)
        {
            delete[] requests;
        }

        requests = new(0) FieldPreloadRequest[count];
        resident_exchange_allocation_heap(heap);
    }

    request_capacity = count;
}

FieldPreloadRequest::FieldPreloadRequest()
{
    read_complete = 0;
    cancel_pending = 0;
}

void FieldResourcePreloader::reset_requests()
{
    s32 i;

    if (requests)
    {
        for (i = 0; i < request_capacity; i++)
        {
            FieldPreloadRequest* record = &requests[i];
            record->file_key = -1;
            record->buffer_base = 0;
            record->request_address = 0;
            record->is_loaded = 0;
            record->release_when_done = 1;
            record->borrows_buffer = 0;
            record->is_unaligned = 0;
            record->slot_index = 0;
            record->kind = 0;
        }
    }

    completion_callback = 0;
    keep_buffer = 0;
    request_count = 0;
    current_request = 0;
}

FieldResourcePreloader::FieldResourcePreloader()
{
    unk2c = 0x80;
    request_capacity = 0;
    request_priority = FIELD_RESOURCE_PRIORITY;
    requests = 0;
    callback_ready = 0;
    uses_current_heap = 0;
    reset_requests();
}

/**
 * @brief Test whether the map is loaded and running, with no menu open.
 * @return True when it is.
 */
bool FieldMapObject::is_active()
{
    ResidentContext* context = g_field_context_ref->context;

    if (!context->loader->map_ready || context->state_flags.menu_active || context->is_suspended)
    {
        return false;
    }

    return FieldObject::is_active();
}

/**
 * @brief Detach the field object, then invoke its removal handler.
 * @param list Unused interface argument.
 * @param object Field object to detach and remove.
 */
void field_detach_and_release(void* list, void* object)
{
    lib_object_detach_owner(object);
    static_cast<FieldListObject*>(object)->release();
}

/**
 * @brief Find a listed object by id among the types in a mask.
 * @param key Object id.
 * @param mask Type flags; the object must have at least one of them.
 * @return The first matching object, or null if none matches.
 */
FieldObject* FieldObjectManager::find_object_by_id(s32 key, u32 mask)
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (!node || list_head() == node)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(node);

        if ((mask & object->type_flags) && key == object->object_id)
        {
            return object;
        }
    }

    return 0;
}

/** @brief Create the reflection of every listed character. */
void FieldObjectManager::create_character_reflections()
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (!node || list_head() == node)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(node);

        if (object->type_flags & FIELD_TYPE_CHARACTER)
        {
            field_character_create_reflection(static_cast<FieldCharacterActor*>(object));
        }
    }
}

/** @brief Release the reflection of every listed character. */
void FieldObjectManager::release_character_reflections()
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (!node || list_head() == node)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(node);

        if (object->type_flags & FIELD_TYPE_CHARACTER)
        {
            field_character_release_reflection(static_cast<FieldCharacterActor*>(object));
        }
    }
}

/**
 * @brief Release listed objects, optionally preserving the focus object and clearing its track.
 * @param preserve_focus Nonzero to clear the focus object's track instead of releasing the object.
 */
void FieldListLinks::release_objects(s32 preserve_focus)
{
    FieldListLinks* node = next;
    FieldActor* focus = g_field_context_ref->context->player;

    for (;;)
    {
        FieldListLinks* current = node;

        if (!node || this == node)
        {
            break;
        }

        node = node->next;

        if (!preserve_focus || focus != current)
        {
            lib_object_detach_owner(current);
            static_cast<FieldListObject*>(current)->release();
        }
        else if (focus->motion_track)
        {
            focus->motion_track->clear();
        }
    }
}

/** @brief Clear the listed nodes and release both owned tracks. */
void FieldActorMotionTrack::clear()
{
    FieldMotionTrack::clear();

    if (speed_track)
    {
        speed_track->release_track();
        speed_track = 0;
    }
}

/** @brief Destroy the keyframe object. */
FieldPooledHermiteTrack::~FieldPooledHermiteTrack()
{
}

/** @brief Build the bases, flag the list object and register the transform with the update list. */
FieldObjectManager::FieldObjectManager() : last_match(0)
{
    list_flags |= 4;
    g_update_list->append_node(&root_transform, -1);
}

/**
 * @brief Append a keyframe from an unpacked record; the base ignores it.
 * @param record Keyframe record in the track's own layout.
 */
void FieldHermiteTrackBase::append_key_record(const void* record)
{
}

/** @brief Delete the object through its virtual destructor. */
void FieldHermiteTrackBase::release_track()
{
    delete this;
}

/**
 * @brief Append a keyframe; the root ignores it.
 * @param value Keyframe value; unused.
 * @param first First tangent; unused.
 * @param second Second tangent; unused.
 * @param key Sort key; unused.
 * @return Always zero.
 */
s32 FieldTrackRoot::append_key(const void* value, const void* first, const void* second, float key) const
{
    return 0;
}

/**
 * @brief Replace an indexed keyframe; the root ignores it.
 * @param index Keyframe index; unused.
 * @param key Sort key; unused.
 * @param value Keyframe value; unused.
 * @param first First tangent; unused.
 * @param second Second tangent; unused.
 * @return Always zero.
 */
s32 FieldTrackRoot::set_key(s32 index, float key, const void* value, const void* first, const void* second) const
{
    return 0;
}

/**
 * @brief Insert a keyframe at an index; the root ignores it.
 * @param index Keyframe index; unused.
 * @param key Sort key; unused.
 * @param value Keyframe value; unused.
 * @param first First tangent; unused.
 * @param second Second tangent; unused.
 * @return Always zero.
 */
s32 FieldTrackRoot::insert_key(s32 index, float key, const void* value, const void* first, const void* second) const
{
    return 0;
}

s32 FieldHermiteTrackBase::read_key(s32 index, float* key, float* x, float* y, float* z) const
{
    return 0;
}

/**
 * @brief Store the single keyframe that applies before the key array; the root ignores it.
 * @param value Keyframe value; unused.
 * @param first First tangent; unused.
 * @param second Second tangent; unused.
 * @param key Sort key; unused.
 */
void FieldTrackRoot::add_key(const void* value, const void* first, const void* second, float key)
{
}

void FieldHermiteTrackBase::add_zero_key()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldResourceLoadTask::get_default_list_kind()
{
    return 3;
}

void FieldResourceLoadTask::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

u8 FieldResourceLoadTask::get_load_kind()
{
    return load_kind;
}

/** @brief Default update handler that performs no work. */
void FieldListObject::update()
{
}

void FieldCallback::on_notify(void* arg)
{
}

s32 FieldPreloadRequest::release_buffer()
{
    read_complete = 0;
    cancel_pending = 0;
    return FieldResourceRequest::release_buffer();
}

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldListObject::get_default_list_kind()
{
    return 3;
}

void FieldResourcePreloader::start_current_read()
{
    FieldPreloadRequest* record = &requests[current_request];

    if (record->buffer_address())
    {
        FieldCallback* owner = this;
        u32 submitted_byte_count = record->byte_capacity;
        resident_queue_resource_request(g_resource_queue, record->file_key, (void*)record->buffer_address(), FIELD_RESOURCE_READ_TAG, request_priority, owner, submitted_byte_count, 0, RESIDENT_REQUEST_READ);
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();
        record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);
        request_state = FIELD_REQUEST_READING;
        callback_ready = 0;
    }
}

FieldResourcePreloader::~FieldResourcePreloader()
{
    if (requests)
    {
        release_requests();
        delete[] requests;
        requests = 0;
    }
}

s32 FieldResourcePreloader::request_removal()
{
    switch (request_state)
    {
    case FIELD_REQUEST_READING:
    {
        FieldPreloadRequest* record = requests;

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

void FieldResourcePreloader::release_requests()
{
    s32 i;

    for (i = 0; i < request_capacity; i++)
    {
        FieldPreloadRequest* record = &requests[i];
        record->release_buffer();
    }
}

void FieldResourcePreloader::on_notify(void* arg)
{
    if (!callback_ready)
    {
        FlushCache(0);
        callback_ready = 1;
    }
}

void FieldHermiteTrack::reset()
{
    last_value = 0.0f;
    FieldHermiteTrackBase::reset();
}

s32 FieldHermiteTrack::append_key(const float* x, const float* y, const float* z, float key)
{
    float y_value;
    float z_value;
    z_value = (z == 0) ? 0.0f : *z;
    z = &z_value;
    y_value = (y == 0) ? 0.0f : *y;
    y = &y_value;
    return append_tangent_key(x, y, z, key);
}

s32 FieldHermiteTrack::set_key(s32 index, float key, const float* x, const float* y, const float* z)
{
    float y_value;
    float z_value;
    z_value = (z == 0) ? 0.0f : *z;
    z = &z_value;
    y_value = (y == 0) ? 0.0f : *y;
    y = &y_value;
    return set_tangent_key(index, key, x, y, z);
}

s32 FieldHermiteTrack::insert_key(s32 index, float key, const float* x, const float* y, const float* z)
{
    float y_value;
    float z_value;
    z_value = (z == 0) ? 0.0f : *z;
    z = &z_value;
    y_value = (y == 0) ? 0.0f : *y;
    y = &y_value;
    return insert_tangent_key(index, key, x, y, z);
}

void FieldHermiteTrack::add_key(const float* x, const float* y, const float* z, float key)
{
    float y_value;
    float z_value;
    z_value = (z == 0) ? 0.0f : *z;
    z = &z_value;
    y_value = (y == 0) ? 0.0f : *y;
    y = &y_value;
    add_tangent_key(x, y, z, key);
}

void FieldHermiteTrack::add_zero_key()
{
    float zero = 0.0f;
    add_key(&zero, &zero, &zero, 0.0f);
}

void FieldHermiteTrack::get_rate(float* out) const
{
    *out = rate;
}

void FieldHermiteTrack::get_total_change(float* out) const
{
    FieldHermiteKey* entries = keys;

    if (entries)
    {
        *out = entries[key_count - 1].value - entries[0].value;
    }
}

FieldHermiteTrackBase::~FieldHermiteTrackBase()
{
    free_keys();
}

void FieldHermiteTrackBase::reset()
{
    keys = 0;
    before_mode = 1;
    after_mode = 1;
    key_capacity = 0;
    key_count = 0;
    search_index = -1;
    cycle_count = 0;
    segment_lower = -1;
    segment_upper = -1;
    extends_segment = 0;
    external_keys = 0;
}

/**
 * @brief Replace the owned entry array and record its capacity, or zero capacity on failure.
 * @param count Number of entries to allocate.
 */
void FieldHermiteTrackBase::allocate_keys(s32 count)
{
    external_keys = 0;
    delete[] keys;
    keys = new(0) FieldHermiteKey[count];
    key_capacity = count;

    if (!keys)
    {
        key_capacity = 0;
    }
}

void FieldHermiteTrackBase::set_before_mode(s32 value)
{
    before_mode = value;
    extends_segment = before_mode == LIB_TRACK_END_EXTEND_SEGMENT || after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

void FieldHermiteTrackBase::set_after_mode(s32 value)
{
    after_mode = value;
    extends_segment = before_mode == LIB_TRACK_END_EXTEND_SEGMENT || after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

s32 FieldHermiteTrackBase::get_cycle_count() const
{
    return cycle_count;
}

s16 FieldHermiteTrackBase::get_key_count() const
{
    return key_count;
}

s16 FieldHermiteTrackBase::get_key_capacity() const
{
    return key_capacity;
}

s32 FieldHermiteTrackBase::append_key_impl(const float* x, const float* y, const float* z, float key)
{
    return 0;
}

s32 FieldHermiteTrackBase::set_key_impl(s32 index, float key, const float* x, const float* y, const float* z)
{
    return 0;
}

s32 FieldHermiteTrackBase::insert_key_impl(s32 index, float key, const float* x, const float* y, const float* z)
{
    return 0;
}

void FieldHermiteTrackBase::add_key_impl(const float* x, const float* y, const float* z, float key)
{
}

float FieldHermiteTrackBase::get_zero_value() const
{
    return 0.0f;
}

void FieldHermiteTrackBase::evaluate_to(float key, float* out)
{
    *out = evaluate(key);
}

FieldHermiteKey* FieldHermiteTrackBase::get_keys() const
{
    return keys;
}

void FieldHermiteTrackBase::free_keys()
{
    if (!external_keys)
    {
        delete[] keys;
    }

    keys = 0;
}

float FieldHermiteTrackBase::wrap_key(float value) const
{
    FieldHermiteKey* entries = keys;
    s32 last = key_count - 1;
    float first = entries[0].key;
    float span = entries[last].key - first;
    float cycles = (value - first) / span;
    s32 count;

    if (cycles < 0.0f)
    {
        cycles -= 1.0f;
    }

    count = cycles;

    if (count != 0)
    {
        return value - count * span;
    }

    return value;
}

/**
 * @brief Find the first entry with the requested sort value.
 * @param key Sort value to find.
 * @return The entry's first component, or zero when no entry matches.
 */
float FieldHermiteTrackBase::find_value(float key)
{
    for (s32 index = 0; index < key_count; index++)
    {
        if (keys[index].key == key)
        {
            FieldHermiteKey* entry = keys + index;
            return entry->value;
        }
    }

    return 0.0f;
}

float FieldHermiteTrackBase::get_span() const
{
    s32 last;

    if (key_count < 2)
    {
        return 0.0f;
    }

    last = key_count - 1;
    return keys[last].key - keys[0].key;
}

s32 FieldHermiteTrackBase::has_key_at(float key) const
{
    s16 count = key_count;
    s32 i;

    for (i = 0; i < count; i++)
    {
        if (key == keys[i].key)
        {
            return 1;
        }
    }

    return 0;
}

void FieldHermiteTrackBase::attach_keys(s32 count, FieldHermiteKey* entries)
{
    s32 last = count - 1;
    external_keys = 1;
    keys = entries;
    key_capacity = count;
    key_count = count;
    span = keys[last].key - keys[0].key;
}

s32 FieldHermiteTrack::read_key(s32 index, float* key, float* x, float* y, float* z) const
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = keys[index].key;
    }

    if (x)
    {
        *x = keys[index].value;
    }

    if (y)
    {
        *y = keys[index].in_tangent;
    }

    if (z)
    {
        *z = keys[index].out_tangent;
    }

    return 1;
}

void FieldHermiteTrack::add_tangent_key(const float* x, const float* y, const float* z, float key)
{
    set_before_mode(6);
    single_key.value = *x;
    single_key.in_tangent = *y;
    single_key.out_tangent = *z;
    single_key.key = key;
}

s32 FieldHermiteTrack::insert_tangent_key(s32 index, float key, const float* x, const float* y, const float* z)
{
    s16 count;
    s32 i;

    if (keys == 0)
    {
        return 0;
    }

    count = key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        keys[i] = keys[i - 1];
    }

    keys[index].value = *x;
    keys[index].in_tangent = *y;
    keys[index].out_tangent = *z;
    keys[index].key = key;

    if (index == key_count - 1)
    {
        span = key - keys[0].key;
    }

    key_count++;
    return 1;
}

s32 FieldHermiteTrack::set_tangent_key(s32 index, float key, const float* x, const float* y, const float* z)
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= key_capacity)
    {
        return 0;
    }

    keys[index].value = *x;
    keys[index].in_tangent = *y;
    keys[index].out_tangent = *z;
    keys[index].key = key;

    if (index == key_count - 1)
    {
        span = key - keys[0].key;
    }

    return 1;
}

s32 FieldHermiteTrack::append_tangent_key(const float* x, const float* y, const float* z, float key)
{
    if (keys == 0)
    {
        return 0;
    }

    if (key_count >= key_capacity)
    {
        return 0;
    }

    keys[key_count].value = *x;
    keys[key_count].in_tangent = *y;
    keys[key_count].out_tangent = *z;
    keys[key_count].key = key;
    span = key - keys[0].key;
    key_count++;
    return 1;
}

/**
 * @brief Evaluate the track with cached interpolation, wrapping and endpoint extrapolation.
 * @param key Sort value.
 * @return Evaluated value; updates the cached value and its scaled change.
 */
float FieldHermiteTrack::evaluate(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    u8 extrapolate;
    float result;

    if (!keys || !key_count)
    {
        return 0.0f;
    }

    if (search_index >= key_capacity)
    {
        search_index = 0;
    }

    if (key_count == 1 && (!(key < keys[0].key) || this->before_mode != 6))
    {
        return keys[0].value;
    }

    extrapolate = 0;

    if (key < keys[0].key && this->before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = fold_key(key);

        if (this->cycle_count)
        {
            if (this->before_mode == LIB_TRACK_END_HOLD && this->cycle_count < 0)
            {
                return keys[0].value;
            }

            if (this->after_mode == LIB_TRACK_END_HOLD && this->cycle_count > 0)
            {
                return keys[key_count - 1].value;
            }
        }

        extrapolate = find_segment(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (!extrapolate)
    {
        if (segment_lower != lower || segment_upper != upper)
        {
            segment_lower = lower;
            segment_upper = upper;
            FieldHermiteKey* first = lower >= 0 ? keys + lower : &single_key;
            s32 last = key_count - 1;

            if (upper == last && ((!(key < keys[0].key) && after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
                                (key < keys[0].key && before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
            {
                FieldHermiteKey* entries = keys;
                segment.set_segment(&first->value, &first->out_tangent, &entries[0].value, &entries[0].in_tangent,
                                   first->key, entries[upper].key);
            }
            else if (lower < upper)
            {
                FieldHermiteKey* second = keys + upper;
                segment.set_segment(&first->value, &first->out_tangent, &second->value, &second->in_tangent, first->key, second->key);
            }
            else
            {
                FieldHermiteKey* second = keys + last;
                segment.set_segment(&first->value, &first->out_tangent, &second->value, &second->in_tangent, first->key, second->key);
            }
        }

        result = lib_float_segment_interpolate(&segment, wrapped_key);

        if (this->cycle_count && ((before_mode == LIB_TRACK_END_OFFSET_CYCLE && this->cycle_count < 0) || (after_mode == LIB_TRACK_END_OFFSET_CYCLE && this->cycle_count > 0)))
        {
            float delta = keys[key_count - 1].value - keys[0].value;
            result += delta * cycle_count;
        }
    }
    else if (wrapped_key < key)
    {
        s32 count = key_count;
        FieldHermiteKey* entries = keys;
        FieldHermiteKey* last_entry = entries + (count - 1);
        FieldHermiteKey* previous_entry = entries + (count - 2);
        float last_key = last_entry->key;
        float previous_key = previous_entry->key;
        float slope = entries[count - 1].in_tangent / (last_key - previous_key);
        result = entries[count - 1].value + slope * (key - last_key);
    }
    else
    {
        FieldHermiteKey* entries = keys;
        float first_key = entries[0].key;
        result = entries[0].value + (entries[0].out_tangent / (entries[1].key - first_key)) * (key - first_key);
    }

    rate = g_inverse_frame_ticks * (result - last_value);
    last_value = result;
    return result;
}

/**
 * @brief Cancel the reads, or release the buffers once no read is pending.
 * @return A FIELD_RELEASE value.
 */
s32 FieldResourcePreloader::poll_request_release()
{
    s32 result = 0;
    FieldPreloadRequest* records = requests;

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
            FieldPreloadRequest* record = records + i;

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

void FieldResourcePreloader::update_requests(s32 flag)
{
    switch (request_state)
    {
    case FIELD_REQUEST_IDLE:
        if (!flag && requests)
        {
            FlushCache(0);
            FieldPreloadRequest* record = &requests[current_request];
            void* buffer = allocate_preload_buffer(round_up_to_sector(record->byte_capacity), 1);

            if (buffer)
            {
                record->buffer_base = (u32)buffer;
                record->borrows_buffer = 0;
                start_current_read();
            }
        }

        break;
    case FIELD_REQUEST_READING:
        if (flag == 1)
        {
            for (s32 i = 0; i < request_count; i++)
            {
                FieldPreloadRequest* record = &requests[i];
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);
            }

            request_state = FIELD_REQUEST_CANCELLED;
        }
        else
        {
            FieldPreloadRequest* record = &requests[current_request];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();

            if (!resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0) && !resource_reads_busy())
            {
                on_notify(0);
            }
        }

        break;
    case FIELD_REQUEST_CANCELLED:
        if (!flag)
        {
            start_current_read();
        }

        break;
    case FIELD_REQUEST_RECLAIMING:
    {
        bool done = true;
        FieldPreloadRequest* records = requests;

        for (s32 i = 0; i < request_count; i++)
        {
            FieldPreloadRequest* record = &records[i];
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
        FieldPreloadRequest* record = requests;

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

void FieldResourcePreloader::advance_requests()
{
    if (!callback_ready)
    {
        return;
    }

    if (request_state == FIELD_REQUEST_READING)
    {
        if (resource_reads_busy())
        {
            return;
        }

        FieldPreloadRequest* record = &requests[current_request];
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();

        if (resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0))
        {
            return;
        }

        for (; current_request < request_count;)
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

/**
 * @brief Allocate a 128-byte-aligned buffer, retrying after other listed loaders release storage.
 * @param size Requested buffer size in bytes.
 * @param mode Nonzero for the library allocator, zero for the resident allocator.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
void* FieldListObject::allocate_preload_buffer(u32 size, s32 mode)
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(owner);

    for (s32 attempt = 0; attempt < FIELD_ALLOCATION_ATTEMPTS; attempt++)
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

/**
 * @brief Copy the segment's end values and tangents and cache its key range, using 1.0f when the range is empty.
 * @param from_value Start value.
 * @param from_tangent Start tangent.
 * @param to_value End value.
 * @param to_tangent End tangent.
 * @param start Start key.
 * @param end End key.
 */
void FieldHermiteSegment::set_segment(const float* from_value, const float* from_tangent, const float* to_value,
                                      const float* to_tangent, float start, float end)
{
    start_value = *from_value;
    start_key = start;
    start_tangent = *from_tangent;
    end_value = *to_value;
    end_key = end;
    end_tangent = *to_tangent;
    key_span = end - start;

    if (key_span == 0.0f)
    {
        key_span = 1.0f;
    }
}

float FieldHermiteTrackBase::fold_key(float key)
{
    float first = keys[0].key;
    float cycles = (key - first) / span;

    if (key < first)
    {
        cycles -= 1.0f;
    }

    cycle_count = cycles;

    if (cycle_count != 0)
    {
        float result = key - cycle_count * span;

        if ((before_mode == LIB_TRACK_END_PING_PONG && cycle_count < 0) || (after_mode == LIB_TRACK_END_PING_PONG && cycle_count > 0))
        {
            s32 index = key_count - 1;
            float last = keys[index].key;

            if (cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the segment containing a key, or select endpoint extrapolation.
 * @param key Sort value.
 * @param lower Receives the lower entry index.
 * @param upper Receives the upper entry index.
 * @return Nonzero when the key requires endpoint extrapolation.
 */
u8 FieldHermiteTrackBase::find_segment(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (extends_segment)
    {
        if (before_mode == LIB_TRACK_END_EXTEND_SEGMENT && cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            search_index = 0;
            return 1;
        }

        if (after_mode == LIB_TRACK_END_EXTEND_SEGMENT && cycle_count > 0)
        {
            *lower = key_count - 2;
            *upper = key_count - 1;
            search_index = key_count - 2;
            return 1;
        }
    }

    index = search_index;
    count = key_count;

    while (index > 0 && key < keys[index].key)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < keys[next].key))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    search_index = index;
    return 0;
}

s32 FieldHermiteTrackBase::append_key(const float* x, const float* y, const float* z, float key)
{
    return append_key_impl(x, y, z, key);
}

s32 FieldHermiteTrackBase::set_key(s32 index, float key, const float* x, const float* y, const float* z)
{
    return set_key_impl(index, key, x, y, z);
}

s32 FieldHermiteTrackBase::insert_key(s32 index, float key, const float* x, const float* y, const float* z)
{
    return insert_key_impl(index, key, x, y, z);
}

void FieldHermiteTrackBase::add_key(const float* x, const float* y, const float* z, float key)
{
    add_key_impl(x, y, z, key);
}
