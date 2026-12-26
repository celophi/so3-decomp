#include "include_asm.h"
#include "clamp.h"
#include "overlays/1070-00/text_00202FB0.h"
#include "overlays/1070-00/text_00213F40.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/character.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/model.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "overlays/1067-00/height_map_object.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/transform_list.h"
#include "main/decode.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/field_frame.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "main/sound.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/timed_command_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/shape_channel.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/lib/battle_setup.h"
#include "main/sound_set.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/buffer_slots.h"
#include "main/utility.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/resource_channel.h"
#include "overlays/1070-00/text_00223F90.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "overlays/1067-00/cell_drift_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "main/object.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "angle.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/link_system.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/script_flow_commands.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_script.h"
#include "main/input.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/pad_vibration.h"
#include "main/system.h"
#include "main/entry_table.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/script_camera_commands.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "main/heap.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1070-00/debug_build.h"

extern const char D_334B78[];
extern const char D_334B88[];

extern const char D_334B60[];

/**
 * @brief Test the option lock of a debug state.
 * @param state Debug state.
 * @return One when its options are locked, otherwise zero.
 */
// TODO: The shared inline tests this with one comparison; only this split with a u8 matches here.
static inline u8 options_are_locked(const FieldDebugState* state)
{
    return state->options_locked <= 0 ? 0 : 1;
}

/**
 * @brief Test whether the debug options are locked.
 * @param state Debug state, or null.
 * @return Whether there is a debug state with its options locked.
 */
static inline bool debug_options_locked(const FieldDebugState* state)
{
    return state ? options_are_locked(state) : 0;
}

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
    return item->battle_kind == kind;
}

/** Partial callback interface with a method at vtable offset 0x10. */
class FieldCallbackDispatch10
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void callback();
};

/** Partial callback interface with a three-output method at offset 0x34. */
class FieldCallbackOutputs34
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void callback(float value, u32* first, u32* second, u32* third);
};

typedef struct PackedModePair
{
    u8 lowMode : 4;
    u8 highMode : 4;
    u8 hasModeFour : 1;
    u8 unk01_1_7 : 7;
} PackedModePair;

typedef struct PackedModesOwner
{
    u8 unk00[0x2A];
    PackedModePair at2a;
} PackedModesOwner;

struct FieldFloatState50
{
    u8 pad00[0x50];
    float value50;
};

s32 func_00221FB0(void* object)
{
    return 4;
}

FieldObjectManager::~FieldObjectManager()
{
    lib_object_detach_owner(&root_transform);
}

/** @brief Call func_0027C630 on every listed character. */
void FieldObjectManager::func_00222090()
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
            func_0027C630(object);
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

/** @brief Clear the tint flags of every listed actor. */
void FieldObjectManager::clear_actor_tint_flags()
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
            static_cast<FieldActor*>(object)->tint_flags = 0;
        }
    }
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

            if ((object->type_flags & FIELD_TYPE_ACTOR) && !object->has_id_flags(FIELD_OBJECT_ID_SUSPENDED))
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

            if ((object->type_flags & FIELD_TYPE_ACTOR) && !object->has_id_flags(FIELD_OBJECT_ID_SUSPENDED))
            {
                object->set_visible(mode, arg);
            }
        }
    }
}

/**
 * @brief Call field_object_reload_resource for each listed actor.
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
            field_object_reload_resource(object);
        }
    }
}

/**
 * @brief Test the listed shaped objects other than self with collision_hits_segment.
 *
 * Named actor bases without type bit 0x200, inactive actors, actors without
 * collision and actors without a shape channel are skipped.
 * @param self Object to skip; nothing is tested while it is invincible.
 * @param arg0 First argument passed to collision_hits_segment.
 * @param arg1 Second argument passed to collision_hits_segment.
 * @return 1 when a test succeeds, otherwise 0.
 */
bool FieldListLinks::test_listed_shapes(FieldActor* self, void* arg0, void* arg1)
{
    if (self->has_actor_flags(ACTOR_FLAG_INVINCIBLE))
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

/**
 * @brief Find the first listed shaped object whose shape overlaps the target's shape (collisions_touch).
 *
 * The target itself, named actor bases without type bit 0x200, players still
 * repelling, inactive actors, actors without collision and actors without a
 * shape channel are skipped. When the target is an enemy that ignores player
 * contact, players are skipped; enemies are skipped when they ignore player
 * contact themselves or the target is a player still repelling.
 * @param target In: object whose shape is tested; nothing is tested while it is invincible. Out: the object found.
 * @return True when an object is found; it is also stored in last_match.
 */
bool FieldObjectManager::find_overlapping_object(FieldActor** target)
{
    if ((*target)->has_actor_flags(ACTOR_FLAG_INVINCIBLE))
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
    active_node_buffer = new (248, D_334B60) void*[active_node_count];

    if (active_node_buffer == 0)
    {
        func_115C20(251, D_334B60, 0x12, active_node_count, 0, 0, 0);
        return;
    }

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

/** Partial receiver containing the source and destination vectors. */
struct FieldVectorInitState
{
    u8 unk00[0x20];
    unsigned __int128 unk20;
    u8 unk30[0x140];
    unsigned __int128 unk170;
    u8 unk180[0x10];
    unsigned __int128 unk190;
};

/** Vector view used to initialize the destination with an identity vector. */
union FieldVectorConstant
{
    unsigned __int128 raw;
    float components[4];
};

/**
 * @brief Copy the source vector and initialize the destination vector.
 * @param object Receiver containing vectors at offsets 0x20, 0x170, and 0x190.
 */
void func_00222D20(void* object)
{
    FieldVectorInitState* state = (FieldVectorInitState*)object;
    state->unk170 = state->unk20;
    FieldVectorConstant identity;
    identity.components[0] = 0.0f;
    identity.components[1] = 0.0f;
    identity.components[2] = 0.0f;
    identity.components[3] = 1.0f;
    state->unk190 = identity.raw;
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
 * is updated through set_resource_selection when its battle differs from
 * that enemy's.
 */
void FieldObjectManager::update()
{
    ResidentContext* ctx = g_field_context_ref->context;

    if (ctx->state_flags.battle_starting || ctx->is_disc_notice_shown() || debug_options_locked(g_field_context_ref->context->debug_state)
        || g_field_context_ref->context->unkde_2 || g_field_context_ref->context->is_suspended
        || g_field_context_ref->context->state_flags.exit_pending || !g_field_context_ref->context->loader->current_object
        || g_field_context_ref->context->state_flags.menu_open)
    {
        return;
    }

    update_nodes();

    if (actor_flags_set(g_field_context_ref->context->player, ACTOR_FLAG_NO_COLLISION))
    {
        return;
    }

    if (field_debug_options(g_field_context_ref->context->debug_state) & 0x2000)
    {
        return;
    }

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

        if (!(item->type_flags & FIELD_TYPE_ENEMY) || item->has_id_flags(FIELD_OBJECT_ID_SUSPENDED) || item->battle_group == -1)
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
        preloader = new (169, D_334B60) FieldBattleResourcePreloader;

        if (!preloader)
        {
            func_115C20(172, D_334B60, 0xA0B0, 0, 0, 0, 0);
            return;
        }

        g_field_context_ref->context->battle_preloader = preloader;
        g_field_context_ref->context->loader_list->insert(preloader);
    }

    s32 current_id = preloader->battle_id;

    if (nearest->battle_group != current_id || !same_area(preloader->battle_level, nearest) || !same_kind(preloader->battle_formation, nearest))
    {
        s32 id = nearest->battle_group;
        u8 kind = nearest->battle_kind;
        preloader->set_resource_selection(id, (nearest->battle_area == -1 ? g_field_context_ref->context->battle_area : nearest->battle_area), kind, -1, 1);
    }
}

/**
 * @brief Replace the request records with new ones.
 * @param count Number of records.
 */
void FieldResourcePreloader::allocate_requests(s32 count)
{
    if (requests)
    {
        delete[] requests;
    }

    requests = new FieldPreloadRequest[count];

    if (!requests)
    {
        func_115C20(209, D_334B88, 0xA119, 0, 0, 0, 0);
        return;
    }

    request_capacity = count;
}

FieldPreloadRequest::FieldPreloadRequest()
{
    read_complete = 0;
}

FieldResourcePreloader::FieldResourcePreloader()
{
    unk2c = 0x80;
    request_capacity = 0;
    request_priority = FIELD_RESOURCE_PRIORITY;
    requests = 0;
    callback_ready = 0;
    debug_watch = -1;
    reset_requests();
}

void func_00223580(void* unused, void* object)
{
    func_4D7EB0(object);
    ((FieldCallbackDispatch10*)object)->callback();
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

/** @brief Create the shadow of every listed character. */
void FieldObjectManager::create_character_shadows()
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
            field_character_create_shadow(object);
        }
    }
}

/** @brief Release the shadow of every listed character. */
void FieldObjectManager::release_character_shadows()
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
            field_character_release_shadow(object);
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


void func_002239B0(void* object)
{
}

void func_002239C0(void* object)
{
    if (object != 0)
    {
        ((FieldUnaryCallback*)object)->callback(1);
    }
}


s32 func_00223A40(void* object)
{
    return 0;
}

s32 func_00223A50(void* object)
{
    return 0;
}

s32 func_00223A60(void* object)
{
    return 0;
}

s32 func_00223A70(void* object)
{
    return 0;
}

void func_00223A80(void* object)
{
}

void func_00223A90(void* object)
{
}

void func_00223AA0(void* object)
{
    *(u32*)((u8*)object + 0x4C) = 0;
    func_00223D70(object);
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

/**
 * @brief Call the receiver's output callback with zero and one local word.
 * @param object Receiver with the output callback at vtable offset 0x34.
 */
void func_00223C40(void* object)
{
    u32 result = 0;
    ((FieldCallbackOutputs34*)object)->callback(0.0f, &result, &result, &result);
}

void func_00223C80(const void* object, float* value)
{
    const FieldFloatState50* state = (const FieldFloatState50*)object;
    *value = state->value50;
}

/** Record with an observed float at offset 4 and a 16-byte stride. */
struct FieldFloatRecord4
{
    u32 unk00;
    float value04;
    u32 unk08;
    u32 unk0c;
};

/** Receiver prefix with a record pointer at +4 and signed index at +0x20. */
struct FieldIndexedFloatState
{
    u8 pad00[4];
    const FieldFloatRecord4* records;
    u8 pad08[0x18];
    s16 index;
};

/**
 * @brief Store the indexed record's float relative to the first record.
 * @param object Receiver containing the record pointer and signed index.
 * @param result Destination for the difference when the record pointer exists.
 */
void func_00223C90(const FieldIndexedFloatState* object, float* result)
{
    const FieldFloatRecord4* records = object->records;

    if (records != 0)
    {
        *result = records[object->index - 1].value04 - records[0].value04;
    }
}

/** @brief Report a pooled track that is destroyed directly, then release the track storage. */
FieldHermiteTrackBase::~FieldHermiteTrackBase()
{
    if (pooled)
    {
        func_115C20(312, D_334B78, 0x42, 0, 0, 0, 0);
    }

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
    keys = new (330, D_334B78) FieldHermiteKey[count];
    key_capacity = count;

    if (!keys)
    {
        key_capacity = 0;
        func_115C20(335, D_334B78, 0x2C, count, 0, 0, 0);
    }
}

/** Set the low packed mode at 0x2A and record whether either mode equals four. */
void func_00223ED0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at2a.lowMode = mode;
    receiver->at2a.hasModeFour = receiver->at2a.lowMode == 4 || receiver->at2a.highMode == 4;
}

/** Set the high packed mode at 0x2A and record whether either mode equals four. */
void func_00223F30(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at2a.highMode = mode;
    receiver->at2a.hasModeFour = receiver->at2a.lowMode == 4 || receiver->at2a.highMode == 4;
}

void func_4D7EB0(void* object);

/** Partial callback interface with methods at offsets 0x64 through 0x70. */
class FieldCallbackDispatch64
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34(s32 value);

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual void slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void slot58();

    virtual void slot5c();

    virtual void slot60();

    virtual void slot64();

    virtual void slot68();

    virtual void slot6c();

    virtual void slot70();

    virtual void slot74();

    virtual void slot78();

    virtual float slot7c();
};

u32 func_00223F90(const void* object)
{
    return *(const u32*)((const u8*)object + 0x18);
}

s32 func_00223FA0(const void* object)
{
    return *(const s16*)((const u8*)object + 0x20);
}

s32 func_00223FB0(void* object)
{
    return 0;
}

s32 func_00223FC0(void* object)
{
    return 0;
}

s32 func_00223FD0(void* object)
{
    return 0;
}

void func_00223FE0(void* object)
{
}

float func_00223FF0(void* object)
{
    return 0.0f;
}

/**
 * @brief Store the receiver's virtual float result in the supplied output.
 * @param object Receiver with the float callback at vtable offset 0x7C.
 * @param output Destination for the returned float.
 */
void func_00224000(void* object, float* output)
{
    *output = ((FieldCallbackDispatch64*)object)->slot7c();
}

u32 func_00224030(const void* object)
{
    return *(const u32*)((const u8*)object + 0x04);
}

typedef struct FloatKeyScanEntry_text_00223F90_10
{
    float key00;
    u8 unk04[0x8];
    float key0c;
} FloatKeyScanEntry_text_00223F90_10;

typedef struct FloatKeyScanOwner_text_00223F90_10
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_00223F90_10* entries;
    u8 unk08[0x18];
    s16 count20;
} FloatKeyScanOwner_text_00223F90_10;

/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibFloatCurveTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] key_array;
    }

    key_array = 0;
}

/**
 * @brief Adjust a scalar key by whole spans determined from the endpoint records.
 * @param key Scalar key whose normalized span quotient must fit in a signed word.
 * @return Key minus the computed number of endpoint spans, or the key for zero spans.
 */
float LibFloatCurveTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibFloatCurveTrackKey* entries = key_array;
    LibFloatCurveTrackKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float quotient = (key - first) / span;
    s32 periods;

    if (quotient < 0.0f)
    {
        quotient -= 1.0f;
    }

    periods = quotient;

    if (periods != 0)
    {
        return key - (float)periods * span;
    }

    return key;
}

/**
 * @brief Find the value stored with the first exactly equal scalar key.
 * @param key Scalar key to find.
 * @return The first matching value, or zero when the key is absent.
 */
float LibFloatCurveTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].key)
        {
            LibFloatCurveTrackKey* entry = key_array + index;
            return entry->value;
        }
    }

    return 0.0f;
}

float func_00224180(const FieldFloatValueSequence20* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldFloatValueEntry16* last = object->entries + lastIndex;
    return last->unk00 - object->entries[0].unk00;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_002241D0(void* object, float key)
{
    FloatKeyScanOwner_text_00223F90_10* receiver = static_cast<FloatKeyScanOwner_text_00223F90_10*>(object);
    s16 count = receiver->count20;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

void func_00224220(FieldFloatSequenceState2C* object, s32 count, FieldFloatValueEntry16* entries)
{
    object->flags2b_1 = 1;
    object->entries = entries;
    object->count22 = count;
    object->count20 = count;
    const FieldFloatValueEntry16* last = object->entries + (count - 1);
    object->range1c = last->unk00 - object->entries[0].unk00;
}

/**
 * @brief Read an indexed keyframe.
 * @param index Keyframe index.
 * @param key Receives the sort key.
 * @param value Receives the value.
 * @param first Receives the incoming tangent.
 * @param second Receives the outgoing tangent.
 * @return One when the index is within the capacity, otherwise zero.
 */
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

/**
 * @brief Store a single entry in the cached entry.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Sort value.
 */
void LibFloatCurveTrack::set_single_curve_key(const float* value, const float* in_tangent, const float* out_tangent, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    single_key.value = *value;
    single_key.in_tangent = *in_tangent;
    single_key.out_tangent = *out_tangent;
    single_key.key = key;
}

/**
 * @brief Insert three values and their key before an existing entry.
 * @param index Nonnegative insertion index, less than the current entry count.
 * @param key Key associated with the inserted entry.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return One if inserted, or zero if storage, index, or remaining capacity is invalid.
 */
s32 LibFloatCurveTrack::insert_curve_key(s32 index, float key, const float* value, const float* in_tangent, const float* out_tangent)
{
    s32 cursor;

    if (!key_array)
    {
        return 0;
    }

    if (index >= state.key_count)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    for (cursor = state.key_count; cursor > index; cursor--)
    {
        LibFloatCurveTrackKey* destination = &key_array[cursor];
        LibFloatCurveTrackKey* source = &key_array[cursor - 1];
        destination->key = source->key;
        destination->value = source->value;
        destination->in_tangent = source->in_tangent;
        destination->out_tangent = source->out_tangent;
    }

    key_array[index].value = *value;
    key_array[index].in_tangent = *in_tangent;
    key_array[index].out_tangent = *out_tangent;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    state.key_count++;
    return 1;
}

/**
 * @brief Replace an indexed three-value entry and update the span for the last entry.
 * @param index Nonnegative entry index, checked against capacity.
 * @param key Key associated with the entry.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return One if stored, or zero if storage is absent or the index is outside capacity.
 */
bool LibFloatCurveTrack::replace_curve_key(s32 index, float key, const float* value, const float* in_tangent, const float* out_tangent)
{
    if (!key_array)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    key_array[index].value = *value;
    key_array[index].in_tangent = *in_tangent;
    key_array[index].out_tangent = *out_tangent;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    return 1;
}

/**
 * @brief Append three values and their key, updating the span and entry count.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Key associated with the new entry.
 * @return One if appended, or zero if storage is absent or capacity is exhausted.
 */
bool LibFloatCurveTrack::append_curve_key(const float* value, const float* in_tangent, const float* out_tangent, float key)
{
    if (!key_array)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    key_array[state.key_count].value = *value;
    key_array[state.key_count].in_tangent = *in_tangent;
    key_array[state.key_count].out_tangent = *out_tangent;
    key_array[state.key_count].key = key;
    state.span = key - key_array[0].key;
    state.key_count++;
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

/**
 * @brief Normalize a key across the cached span and store its signed period count.
 * @param key Key whose period count is representable as a signed 32-bit integer.
 * @return Normalized key, with odd-period reflection selected by the control fields.
 */
float LibFloatCurveTrackBase::update_cycle_count(float key)
{
    float first = key_array[0].key;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibFloatCurveTrackKey* last_entry = key_array + last_index;
            float last = last_entry->key;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the entries around a key, starting from the cached cursor.
 * @param key Key to place.
 * @param lower Receives the lower entry index.
 * @param upper Receives the upper entry index.
 * @return One when the active end mode extends the first or last segment, otherwise zero.
 */
u8 LibFloatCurveTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < key_array[index].key)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < key_array[next].key))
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

    state.search_index = index;
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_00224CE0(void* object)
{
    ((FieldCallbackDispatch64*)object)->slot64();
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_00224D10(void* object)
{
    ((FieldCallbackDispatch64*)object)->slot68();
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_00224D40(void* object)
{
    ((FieldCallbackDispatch64*)object)->slot6c();
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_00224D70(void* object)
{
    ((FieldCallbackDispatch64*)object)->slot70();
}
