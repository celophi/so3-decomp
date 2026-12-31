#include "include_asm.h"
#include "overlays/1067-00/glow_effects.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/script_object.h"
#include "vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "main/resident_data.h"
#include "overlays/lib/image_model.h"
#include "main/main.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/lib/palette_blend_channel.h"
#include "angle.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/shape_channel.h"
#include "ee.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/lib/quaternion.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/light_actor.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/release_rings.h"
#include "overlays/1067-00/track_actor.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/movie_player.h"
#include "overlays/1067-00/script_list_window.h"
#include "overlays/1067-00/retained_resource_loader.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/lib/animation.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/actor_commands.h"
#include "overlays/lib/light_random.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/1067-00/menu_resources.h"
#include "overlays/1067-00/field_map.h"
#include "overlays/lib/lod_controller.h"
#include "overlays/1067-00/record_selection.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/1067-00/script_inventor_commands.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/script_flow_commands.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/field_script.h"
#include "main/input.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/sound_stream.h"
#include "overlays/lib/save_data.h"
#include "main/entry_table.h"
#include "overlays/lib/movie_player.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1070-00/debug_build.h"
#include "main/release_queue.h"
#include "main/object.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/lib/vector.h"

extern const char g_sce_char_cpp_name[];

/** @brief Destroy the queue object. */
FieldWaitActorCommandsTask::~FieldWaitActorCommandsTask()
{
}

/** @brief Unlink and add this object to the resident queue. */
void FieldWaitActorCommandsTask::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Set the height offset of both of the selected actor's foot placements from the script float.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::set_foot_height_offset(u32 count)
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(find_owner());

    if (!actor || !(actor->type_flags & FIELD_TYPE_CHARACTER))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_COMMAND_WITHOUT_ACTOR, current[-1] >> 8, 0);
        return 1;
    }

    float value = *(const float*)current;
    actor->left_foot->height_offset = value;
    actor->right_foot->height_offset = value;
    return 1;
}

/**
 * @brief Show or hide the models of every enemy actor, as the operand's bit 0 says.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::set_enemy_models_visible(u32 count)
{
    FieldListLinks* head = g_field_context_ref->context->object_manager->list_head();
    FieldListLinks* link = head;

    while (true)
    {
        link = link->next;

        if (head == link)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(link);

        if (object->type_flags & FIELD_TYPE_ENEMY)
        {
            object->set_models_visible((*current & 1) != 0);
        }
    }

    return 1;
}

/**
 * @brief Queue a request to run the selected object's link lists ahead by the script's ticks, with its flags.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_link_fast_forward(u32 count)
{
    FieldObject* owner = find_owner();

    if (!owner || !(owner->type_flags & FIELD_TYPE_CHARACTER))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_COMMAND_WITHOUT_ACTOR, current[-1] >> 8, 0);
        return 1;
    }

    float ticks = *(const float*)current++;
    u32 flags = *current;
    FieldLinkFastForwardRequest* object = ::new (2349, g_sce_char_cpp_name) FieldLinkFastForwardRequest;

    if (object == 0)
    {
        delay = 1.0f;
        return 1;
    }

    object->object_id = (active_packet >> 16) & 0xFFFF;
    object->ticks = ticks;
    object->flags = flags;
    g_update_list->append_node(object, -1);
    return 1;
}

/**
 * @brief Show or hide every enemy actor, as the operand's bit 0 says.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::set_enemies_visible(u32 count)
{
    FieldListLinks* head = g_field_context_ref->context->object_manager->list_head();
    FieldListLinks* link = head;

    while (true)
    {
        link = link->next;

        if (head == link)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(link);

        if (object->type_flags & FIELD_TYPE_ENEMY)
        {
            object->set_visible((*current & 1) != 0, 1);
        }
    }

    return 1;
}

/**
 * @brief Queue showing or hiding a named scene entry of the selected actor.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_show_scene_entry(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner || !(owner->type_flags & FIELD_TYPE_CHARACTER))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_COMMAND_WITHOUT_ACTOR, current[-1] >> 8, 0);
        return 1;
    }

    FieldShowSceneEntryCommand* object = new FieldShowSceneEntryCommand((*current & 1) != 0, current + 1);

    if (object == 0)
    {
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(object, -1);
    return 1;
}

/**
 * @brief Set the selected actor's turn duration scale.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::set_turn_duration_scale(u32 count)
{
    FieldActor* actor = (FieldActor*)find_owner();

    if (!actor || !(actor->type_flags & FIELD_TYPE_ACTOR))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_COMMAND_WITHOUT_ACTOR, current[-1] >> 8, 0);
        return 1;
    }

    actor->turn_duration_scale = *(const float*)current;
    return 1;
}

/**
 * @brief Switch the player to its shadow copies (bit 0 set) or shadow models in five seconds.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::schedule_player_shadow_switch(u32 count)
{
    void* player = g_field_context_ref->context->player;

    if (player != 0)
    {
        schedule_shadow_switch(player, (*current & 1) != 0);
    }

    return 1;
}

/**
 * @brief Queue a light mask change on the selected actor.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_set_light_mask(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner || !(owner->type_flags & FIELD_TYPE_ACTOR))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_COMMAND_WITHOUT_ACTOR, current[-1] >> 8, 0);
        return 1;
    }

    FieldSetLightMaskCommand* object = new FieldSetLightMaskCommand(*current);

    if (object == 0)
    {
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(object, -1);
    return 1;
}

/**
 * @brief Queue a physics start delay on the selected object's command list.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_set_physics_delay(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner || !(owner->type_flags & FIELD_TYPE_ACTOR))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_COMMAND_WITHOUT_ACTOR, current[-1] >> 8, 0);
        return 1;
    }

    FieldSetPhysicsDelayCommand* object = new FieldSetPhysicsDelayCommand(*(const float*)current);

    if (object == 0)
    {
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(object, -1);
    return 1;
}

/**
 * @brief Link the objects whose ids are in the operands (up to 24) to the selected named actor, and set whether
 *        they hold it from bit 31 of the first operand.
 * @param count Number of operands to consume.
 * @return Always one.
 */
s32 FieldDisplayScript::set_linked_actors(u32 count)
{
    FieldObjectManager* list;
    FieldNamedActor* owner;
    FieldObject* object = find_owner();

    if (!object || !(object->type_flags & FIELD_TYPE_NAMED_ACTOR))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_COMMAND_WITHOUT_ACTOR, current[-1] >> 8, 0);
        return 1;
    }

    owner = static_cast<FieldNamedActor*>(object);
    s32 enabled = (*current & 0x80000000) != 0;
    s32 index = 0;
    list = g_field_context_ref->context->object_manager;

    while (index < count)
    {
        FieldObject* found = list->find_object_by_id(*(u16*)current, 0x800);

        if (found && index < 24)
        {
            owner->linked_actors[index] = found;
            owner->held_by_linked_actors = enabled != 0;
        }

        index++;
        current++;
    }

    return 1;
}

/**
 * @brief Queue a draw-layer change on the selected actor.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_set_draw_layers(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner || !(owner->type_flags & FIELD_TYPE_ACTOR))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_COMMAND_WITHOUT_ACTOR, current[-1] >> 8, 0);
        return 1;
    }

    FieldSetDrawLayersCommand* command = new FieldSetDrawLayersCommand(*current);

    if (command == 0)
    {
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Wait for pending releases, then remove the requested resource entries.
 * @param count Operand count.
 * @return Zero while waiting, otherwise one.
 */
s32 FieldDisplayScript::remove_resource_entries(u32 count)
{
    FieldReleaseRings* rings = g_field_context_ref->context->release_rings;

    if (rings->has_pending())
    {
        delay = 1.0f;
        return 0;
    }

    u32 key = *current++;
    FieldArchiveList* resources = g_field_context_ref->context->archives;

    if (count > 1)
    {
        s32 remaining = count - 1;

        while (remaining > 0)
        {
            u32 first = *current++;
            u32 second = *current++;
            resources->destroy_matching_listed(first, second, key);
            remaining -= 2;
        }
    }
    else if (key != 0xFFFFFFFF)
    {
        remove_loader_by_key(g_field_context_ref->context->loader_manager, key, FIELD_LOAD_KIND_SCRIPT);
    }

    return 1;
}

/**
 * @brief Wait until the resource loader with the operand key has finished.
 * @param count Argument count (unused).
 * @return Zero while waiting, otherwise one.
 */
s32 FieldDisplayScript::wait_for_resource_loader(u32 count)
{
    u32 key = *current;
    u8 status = loader_state_for_key(g_field_context_ref->context->loader_manager, key, FIELD_LOAD_KIND_SCRIPT);

    switch (status)
    {
    case FIELD_LOADER_NOT_FOUND:
    {
        FieldResourceLoaderList* manager = g_field_context_ref->context->loader_list;
        FieldListLinks* node = manager->list_head();

        while (true)
        {
            node = node->next;

            if (manager->list_head() == node)
            {
                break;
            }

            FieldRangeLoader* loader = static_cast<FieldRangeLoader*>(node);
            u8 kind = loader->get_load_kind();

            if (!kind && key == loader->key)
            {
                delay = 1.0f;
                return 0;
            }
        }

        return 1;
    }
    case FIELD_REQUEST_COMPLETE:
        return 1;
    // Never reached: loader_state_for_key has no 0xFF.
    case 0xFF:
    {
        FieldResourceLoaderList* manager = g_field_context_ref->context->loader_list;
        FieldListLinks* node = manager->list_head();

        while (true)
        {
            node = node->next;

            if (manager->list_head() == node)
            {
                break;
            }

            FieldRangeLoader* loader = static_cast<FieldRangeLoader*>(node);
            u8 kind = loader->get_load_kind();

            if (!kind && key == loader->key)
            {
                delay = 1.0f;
                return 0;
            }
        }
    }

        break;
    default:
        delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Create and register the selected resource loader without advancing the operand.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::create_resource_loader(u32 count)
{
    s32 key = *current;
    FieldResourceLoaderList* loaders = g_field_context_ref->context->loader_list;
    FieldListLinks* node = loaders->list_head();

    for (;;)
    {
        node = node->next;

        if (loaders->list_head() == node)
        {
            break;
        }

        FieldResourceLoadTask* task = static_cast<FieldResourceLoadTask*>(node);

        if (task->get_load_kind() == FIELD_LOAD_KIND_SCRIPT && key == static_cast<FieldRangeLoader*>(task)->key)
        {
            debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_RESOURCE_ALREADY_LOADED, key, 0);
            return 1;
        }
    }

    FieldLoaderManager* finished = g_field_context_ref->context->loader_manager;

    if (finished && find_loader_by_key(finished, key, FIELD_LOAD_KIND_SCRIPT))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_RESOURCE_ALREADY_LOADED, key, 0);
        return 1;
    }

    FieldScriptResourceLoader* loader = new FieldScriptResourceLoader;
    point_loader_at_file(loader, key);

    if (!loader)
    {
        debug_report_error(2114, g_sce_char_cpp_name, 0xA06D, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    FieldResourceLoaderList* manager = g_field_context_ref->context->loader_list;
    LibUpdateList& list = *manager;
    list.append_node(loader, -1);
    return 1;
}

/**
 * @brief Set the screen step as the base command does, and keep it in the field context for a saved field.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::set_screen_step(u32 count)
{
    g_screen_step = *current;
    g_field_context_ref->context->screen_step = *current;
    return 1;
}

/**
 * @brief Skip this command, as the base script does.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::ignore_opcode_d0(u32 count)
{
    return 1;
}

/**
 * @brief Set how many wagons the selected actor pulls.
 * @param count Argument count (unused).
 * @return One.
 */
s32 FieldDisplayScript::set_actor_wagon_count(u32 count)
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(find_owner());

    if (!actor || !(actor->type_flags & FIELD_TYPE_CHARACTER))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_COMMAND_WITHOUT_ACTOR, current[-1] >> 8, 0);
        return 1;
    }

    set_wagon_count(actor, *(const s8*)current);
    return 1;
}

/**
 * @brief Queue switching the selected actor to an alternative model, or back to its own.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_select_model(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner || !(owner->type_flags & FIELD_TYPE_CHARACTER))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_COMMAND_WITHOUT_ACTOR, current[-1] >> 8, 0);
        return 1;
    }

    FieldSelectModelCommand* command = new FieldSelectModelCommand(*current);

    if (command == 0)
    {
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Move the selected actor to a keyed object's position and heading, optionally syncing their animation frames.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::snap_to_object(u32 count)
{
    FieldAnimatedActor* actor = (FieldAnimatedActor*)find_owner();

    if (!actor)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_COMMAND_WITHOUT_ACTOR, current[-1] >> 8, 0);
        return 1;
    }

    u32 key = *current++;
    u32 flags = *current;
    FieldAnimatedActor* other =
        static_cast<FieldAnimatedActor*>(g_field_context_ref->context->object_manager->find_object_by_id(key, FIELD_TYPE_ACTOR));

    if (!other)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_COMMAND_WITHOUT_ACTOR, key, 0);
        return 1;
    }

    actor->set_position(&other->position);
    actor->set_rotation_and_facing(&other->rotation, 0.0f);

    if ((flags & 1) && (actor->type_flags & FIELD_TYPE_CHARACTER) && (other->type_flags & FIELD_TYPE_CHARACTER))
    {
        FieldMotionNode* source = other->motion_list->current;
        FieldMotionNode* target = actor->motion_list->current;
        float length = source->animation->length;
        target->frame = field_wrap(source->frame, length);
    }

    return 1;
}

/**
 * @brief Load alternative models for the selected character, or release them when the first operand is OWN_MODEL_KEY.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldDisplayScript::load_alternative_models(u32 count)
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(find_owner());

    if (!actor || !(actor->type_flags & FIELD_TYPE_CHARACTER))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_COMMAND_WITHOUT_ACTOR, current[-1] >> 8, 0);
        return 1;
    }

    if (*(const s32*)current == OWN_MODEL_KEY)
    {
        release_alternative_models(actor);
    }
    else
    {
        for (u32 i = 0; i < count; ++i)
        {
            s32 model = *(const s32*)current++;
            load_alternative_model(actor, model);
        }
    }

    return 1;
}

/**
 * @brief Queue setting the eye, mouth and eyelid pictures the mask picks on the selected actor.
 * @param count Number of operand words; the mask defaults to both rows without a second word.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_set_face_parts(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner || !(owner->type_flags & FIELD_TYPE_CHARACTER))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_COMMAND_WITHOUT_ACTOR, current[-1] >> 8, 0);
        return 1;
    }

    u32 value = *current++;
    u32 mask = FACE_PART_EYE_ROW | FACE_PART_MOUTH_ROW;

    if (count > 1)
    {
        mask = *current;
    }

    FieldSetFacePartsCommand* command = new FieldSetFacePartsCommand(value, mask);

    if (command == 0)
    {
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue giving the selected named actor the operand break flag.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_set_break_flag(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner || !(owner->type_flags & FIELD_TYPE_NAMED_ACTOR))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_SET_BREAK_FLAG, 0, 0);
        return 1;
    }

    FieldSetBreakFlagCommand* command = new FieldSetBreakFlagCommand(*current);

    if (command == 0)
    {
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * Light with vtable D_150670 in main data, created by the script command at 0x1F33E0. Its transform slots point at
 * this overlay's copies.
 */
class FieldScriptLight : public LibLight
{
public:
    virtual ~FieldScriptLight();

    static void* operator new(u32 size);

    static void operator delete(void* object);

    /**
     * @brief Default transform hook that performs no work.
     */
    virtual void render();

    /**
     * @brief Store the translation coordinates and mark the transform dirty.
     * @param x Horizontal translation.
     * @param y Vertical translation.
     * @param z Third translation component.
     */
    virtual void set_translation(float x, float y, float z);

    /**
     * @brief Copy the translation vector and mark the transform dirty.
     * @param value Translation vector to copy.
     */
    virtual void set_translation_vector(const LibVector4* value);

    /**
     * @brief Copy the translation vector and mark the transform dirty.
     * @param value Translation vector to copy.
     */
    virtual void copy_translation(const LibVector4* value);

    /**
     * @brief Build the rotation quaternion from three angles and mark the transform dirty.
     * @param x First rotation angle.
     * @param y Second rotation angle.
     * @param z Third rotation angle.
     */
    virtual void set_rotation(float x, float y, float z);

    /**
     * @brief Build the rotation quaternion from an angle vector and mark the transform dirty.
     * @param value Rotation angles to convert.
     */
    virtual void set_rotation_vector(const LibVector4* value);

    /**
     * @brief Build the rotation quaternion from an angle vector and mark the transform dirty.
     * @param value Rotation angles to convert.
     */
    virtual void convert_rotation(const LibVector4* value);

    /**
     * @brief Copy the rotation quaternion and mark the transform dirty.
     * @param value Quaternion to copy.
     */
    virtual void set_orientation(const LibVector4* value);

    /**
     * @brief Copy the rotation quaternion and mark the transform dirty.
     * @param value Quaternion to copy.
     */
    virtual void copy_orientation(const LibVector4* value);

    /**
     * @brief Store the quaternion components and mark the transform dirty.
     * @param x First quaternion component.
     * @param y Second quaternion component.
     * @param z Third quaternion component.
     * @param w Scalar quaternion component.
     */
    virtual void set_orientation_components(float x, float y, float z, float w);

    /**
     * @brief Store the scale components and mark the transform dirty.
     * @param x Horizontal scale factor.
     * @param y Vertical scale factor.
     * @param z Third scale factor.
     */
    virtual void set_scale(float x, float y, float z);

    /**
     * @brief Copy the scale vector and mark the transform dirty.
     * @param value Scale vector to copy.
     */
    virtual void set_scale_vector(const LibVector4* value);

    /**
     * @brief Copy the scale vector and mark the transform dirty.
     * @param value Scale vector to copy.
     */
    virtual void copy_scale(const LibVector4* value);

    /**
     * @brief Clear the inherited state byte.
     */
    virtual void set_default_draw_bucket();

    /**
     * @brief Default output hook that returns zero.
     * @param output Caller output; unused.
     * @return Zero.
     */
    virtual s32 get_box_cull_center(void* output);

    /**
     * @brief Test whether the supplied value is negative.
     * @param value Value to test.
     * @param mode Additional caller mode; unused.
     * @return One if the value is negative, otherwise zero.
     */
    virtual s32 set_fade_alpha(float value, float mode);

    /**
     * @brief Read the stored translation vector.
     * @return Pointer to the translation vector.
     */
    virtual const LibVector4* get_bounding_sphere();

    /**
     * @brief Default matrix hook that performs no work.
     * @param matrix Caller matrix; unused.
     * @param context Caller context; unused.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Return the default transform creation result.
     * @return Null.
     */
    virtual LibTransformOwner* clone();

    /**
     * @brief Default receiver hook that performs no work.
     */
    virtual void release_clone();

    /**
     * @brief Read the additional local translation.
     * @return Stored translation vector; only xyz is used to build the offset matrix.
     */
    virtual const LibVector4* get_offset_translation() const;

    /**
     * @brief Read the additional local rotation.
     * @return Stored quaternion in x, y, z, w order.
     */
    virtual const LibVector4* get_offset_rotation() const;

    /**
     * @brief Read the additional local scale.
     * @return Stored scale vector; only xyz is used to build the offset matrix.
     */
    virtual const LibVector4* get_offset_scale() const;

    /**
     * @brief Return the object transformation matrix.
     * @return Transformation matrix.
     */
    virtual const LibMatrix44Value* get_transform_matrix();

    /**
     * @brief Copy the look-at target and inherited transform state.
     * @param source Transform to copy.
     */
    virtual void copy_look_at_state(const LibLookAtTransform* source);

    u8 unk2a0[0x10];
};

/**
 * @brief Create a light and the actor that drives it from the script operands.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::create_light_actor(u32 count)
{
    FieldLightActor* actor = new FieldLightActor;

    if (!actor)
    {
        return 1;
    }

    LibLight* light = new FieldScriptLight;

    if (!light)
    {
        return 1;
    }

    actor->object_id = *current++;
    LibVector4 position;
    position.x = (float)(s32)*current++;
    position.y = (float)(s32)*current++;
    position.z = (float)(s32)*current++;
    light->set_translation_vector(&position);
    light->kind = *(const u8*)current;
    light->set_falloff(*current++ >> 8);
    light->mask = *current++;
    u32 flags = *current++;

    if (flags & 0x1)
    {
        light->has_cutoff = 1;
    }
    else
    {
        light->has_cutoff = 0;
    }

    if (flags & 0x4)
    {
        light->unk290 = 1;
    }
    else
    {
        light->unk290 = 0;
    }

    if (flags & 0x10)
    {
        light->unk288 = 1;
    }
    else
    {
        light->unk288 = 0;
    }

    if (flags & 0x20)
    {
        light->unk289 = 1;
    }
    else
    {
        light->unk289 = 0;
    }

    if (flags & 0x40)
    {
        light->unk28e = 1;
    }
    else
    {
        light->unk28e = 0;
    }

    if (flags & 0x80)
    {
        light->unk28a = 1;
    }
    else
    {
        light->unk28a = 0;
    }

    if (flags & 0x100)
    {
        light->unk28c = 1;
    }
    else
    {
        light->unk28c = 0;
    }

    light->color.w = *(const float*)current++;
    u32 color = *current++;
    light->color.x = (float)(color & 0xFF) / 255.0f;
    light->color.y = (float)((color >> 8) & 0xFF) / 255.0f;
    light->color.z = (float)((color >> 16) & 0xFF) / 255.0f;
    float near = *(const float*)current++;
    light->set_range(*(const float*)current++);
    float range = *(const float*)current++;
    light->unk284 = *(const float*)current++;
    light->cone_angle = *(const float*)current++;
    lib_light_update_cone(light);
    light->outer_cone_angle = *(const float*)current++;
    lib_light_update_cone(light);
    light->unk274 = near;
    light->set_cutoff_distance(range);
    g_light_list->append_node(light, -1);
    actor->own_light(light);
    g_field_context_ref->context->object_manager->append_node(actor, LibUpdateList::DEFAULT_NODE_KIND);
    return 1;
}

/** @brief Leave the element uninitialized. */
inline LibVectorEntry::LibVectorEntry()
{
}

/**
 * @brief Set all four components to one value.
 * @param value Value for every component.
 */
inline LibVectorEntry::LibVectorEntry(float value)
{
    x = value;
    y = value;
    z = value;
    w = value;
}

/** @brief Set the vector to (0, 0, 0, 1). */
inline void LibVectorEntry::set_identity()
{
    *(unsigned __int128*)this = 0;
    w = 1.0f;
}

/**
 * @brief Set the light's transform type ID.
 * @param type Type ID.
 */
inline void LibLight::set_light_type(u32 type)
{
    type_id = type;
}

// TODO: Lib keeps this constructor out of line, but the light constructor copy here inlines it, so it is only inline
// in this unit.
/** @brief Initialize the transform without a look-at target or roll. */
inline LibLookAtTransform::LibLookAtTransform()
{
    look_at_target = 0;
    roll_angle = 0.0f;
}

// TODO: The game calls this constructor from FieldDisplayScript::create_light_actor and keeps this copy after it, so its body only follows
// that caller here.
/** @brief Start as a white type-3 light with the default cone and ranges, every mask bit and no direction. */
inline LibLight::LibLight() : color(1.0f)
{
    cone_angle = 40.0f;
    packed_intensity = 0.0f;
    range = 480.0f;
    unk274 = 0.0f;
    outer_cone_angle = 44.0f;
    cutoff_distance = 1.0f;
    unk288 = 0;
    unk289 = 0;
    unk28a = 0;
    falloff = 0;
    unk28c = 0;
    has_cutoff = 0;
    unk28e = 0;
    enabled = 0;
    unk290 = 0;
    unk291 = 0;
    kind = 0;
    mask = 7;
    set_light_type(3);
    direction.set_identity();
}

/** @brief Destroy the look-at transform and its transform base. */
inline LibLookAtTransform::~LibLookAtTransform()
{
}

/**
 * @brief Queue putting the selected light actor back to its first values.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_restore_light(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner || !(owner->type_flags & FIELD_TYPE_LIGHT_ACTOR))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_COMMAND_WITHOUT_ACTOR, current[-1] >> 8, 0);
        return 1;
    }

    FieldRestoreLightCommand* command = new FieldRestoreLightCommand(*current);

    if (!command)
    {
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a change of the picture on the selected actor's eye textures.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_set_gaze_cell(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner || !(owner->type_flags & FIELD_TYPE_CHARACTER))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_COMMAND_WITHOUT_ACTOR, current[-1] >> 8, 0);
        return 1;
    }

    FieldSetGazeCellCommand* command = new FieldSetGazeCellCommand(*current);

    if (!command)
    {
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a move of the selected actor's gaze: a goal for each eye and a frame count.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_move_gaze(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner || !(owner->type_flags & FIELD_TYPE_CHARACTER))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_COMMAND_WITHOUT_ACTOR, current[-1] >> 8, 0);
        return 1;
    }

    float left_x = *(const float*)current++;
    float left_y = *(const float*)current++;
    float right_x = *(const float*)current++;
    float right_y = *(const float*)current++;
    float frames = *current;
    FieldMoveGazeCommand* command =
        new FieldMoveGazeCommand(left_x, left_y, right_x, right_y, frames);

    if (!command)
    {
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue an attach-to-keyed-object command on the selected object.
 * @param count Number of operand words; without a name the name is cleared.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_attach_actor(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner || !(owner->type_flags & FIELD_TYPE_ACTOR))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_COMMAND_WITHOUT_ACTOR, current[-1] >> 8, 0);
        return 1;
    }

    u32 key = *current++;

    if (owner->type_flags & FIELD_TYPE_TRACK)
    {
        key |= ATTACH_KEY_FOLLOW_POSITION;
    }

    FieldAttachActorCommand* command = new FieldAttachActorCommand(key, count > 1 ? (const char*)current : 0);

    if (!command)
    {
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue setting the script the selected named actor runs when it wakes up.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_set_wake_script(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner || !(owner->type_flags & FIELD_TYPE_NAMED_ACTOR))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_NAMED_ACTOR_SET_SCRIPT, 0, 0);
        return 1;
    }

    FieldSetWakeScriptCommand* command = new FieldSetWakeScriptCommand(*current);

    if (!command)
    {
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue setting the script the selected named actor runs when it breaks.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_set_break_script(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner || !(owner->type_flags & FIELD_TYPE_NAMED_ACTOR))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_NAMED_ACTOR_SET_SCRIPT, 0, 0);
        return 1;
    }

    FieldSetBreakScriptCommand* command = new FieldSetBreakScriptCommand(*current);

    if (!command)
    {
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Clear the selected actor's animation key and second command list, then reset its state.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::restart_idle_motion(u32 count)
{
    FieldCharacterActor* actor = (FieldCharacterActor*)find_owner();

    if (!actor || !(actor->type_flags & FIELD_TYPE_ANIMATED))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_RESTART_IDLE_MOTION, 0, 0);
        return 1;
    }

    actor->saved_motion.key = -1;

    if (actor->idle_commands != 0)
    {
        actor->idle_commands->release_nodes();
    }

    actor->play_idle_motion();
    return 1;
}

/**
 * @brief Make the selected actor stop talking after its queued commands.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_stop_talking(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_STOP_TALKING, 0, 0);
        return 1;
    }

    FieldStopTalkingCommand* command = new FieldStopTalkingCommand;

    if (!command)
    {
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Make the selected actor start talking after its queued commands.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_start_talking(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_START_TALKING, 0, 0);
        return 1;
    }

    FieldStartTalkingCommand* command = new FieldStartTalkingCommand;

    if (!command)
    {
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a volume and voice change of the sound with an id on the selected actor.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_change_sound(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_CHANGE_SOUND, 0, 0);
        return 1;
    }

    u32 id = *current++;
    u32 volume = *current++;
    u32 pitch = *current++;
    u32 frames = *current++;
    FieldChangeSoundCommand* command = new FieldChangeSoundCommand(id, volume, pitch, frames);

    if (!command)
    {
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue stopping the sound with an id on the selected actor.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_stop_sound(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_STOP_SOUND, 0, 0);
        return 1;
    }

    u32 id = *current++;
    u32 fade_out = *current++;
    FieldStopSoundCommand* command = new FieldStopSoundCommand(id, fade_out);

    if (!command)
    {
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a sound with five operand words and an optional name on the selected actor.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_play_sound(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_PLAY_SOUND, 0, 0);
        return 1;
    }

    u32 id = *current++;
    u32 sound = *current++;
    u32 volume = *current++;
    u32 pitch = *current++;
    u32 fade_in = *current++;
    const char* name = 0;

    if (count > 5)
    {
        name = (const char*)current;
    }

    FieldPlaySoundCommand* command = new FieldPlaySoundCommand(id, sound, volume, pitch, fade_in, name);

    if (!command)
    {
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a change of the selected actor's eye mode.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_set_eye_mode(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner || !(owner->type_flags & FIELD_TYPE_CHARACTER))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_SET_EYE_MODE, 0, 0);
        return 1;
    }

    float rate = *(const float*)current++;
    s32 mode = *current++;
    float target = count > 2 ? *(const float*)current : 0.0f;
    FieldSetEyeModeCommand* command = new FieldSetEyeModeCommand(rate, mode, target);

    if (!command)
    {
        debug_report_error(1536, g_sce_char_cpp_name, 0xA120, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Set the selected character's step sound, or clear it and set its ground kind and sound bank.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldDisplayScript::set_step_sound(u32 count)
{
    FieldCharacterActor* actor = (FieldCharacterActor*)find_owner();

    if (actor == 0 || !(actor->type_flags & FIELD_TYPE_CHARACTER))
    {
        return 1;
    }

    s32 ground_kind = *current++;
    s32 sound_bank = *current++;
    s32 sound = -1;

    if (count > 2)
    {
        sound = *current;
    }

    if (sound != -1)
    {
        actor->step_sound = sound;
    }
    else
    {
        actor->step_sound = -1;

        if (ground_kind >= 0)
        {
            actor->step_ground_kind = ground_kind;
        }

        if (sound_bank >= 0)
        {
            actor->step_sound_bank = sound_bank;
        }
    }

    return 1;
}

/**
 * @brief Set the selected character's step sound kind.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::set_step_sound_kind(u32 count)
{
    FieldCharacterActor* actor = (FieldCharacterActor*)find_owner();

    if (!actor || !(actor->type_flags & FIELD_TYPE_CHARACTER))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_CHARACTER_STEP_SOUND_OR_FACE_MORPH, 0, 0);
        return 1;
    }

    actor->step_sound_kind = *(const s32*)current;
    return 1;
}

/**
 * @brief Queue two scalars for one of the selected actor's face morphs.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_set_face_morph(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner || !(owner->type_flags & FIELD_TYPE_CHARACTER))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_CHARACTER_STEP_SOUND_OR_FACE_MORPH, 0, 0);
        return 1;
    }

    u32 slot = *current++;
    float goal_weight = *(const float*)current++;
    float frames = *current;
    FieldSetFaceMorphCommand* command = new FieldSetFaceMorphCommand(slot, goal_weight, frames);

    if (!command)
    {
        debug_report_error(1474, g_sce_char_cpp_name, 0xA11F, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Set or clear the mask in the selected actor's footprint flags, as the second operand's bit 0 says.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::set_footprint_flags(u32 count)
{
    FieldActor* actor = (FieldActor*)find_owner();

    if (actor == 0)
    {
        return 1;
    }

    const u32* operand = current++;
    u32 mask = *operand;

    if (*current & 1)
    {
        actor->footprint_flags |= mask;
    }
    else
    {
        actor->footprint_flags &= ~mask;
    }

    return 1;
}

/**
 * @brief Queue aiming the selected actor's light at an object plus an offset.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_aim_light(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner || (owner && !(owner->type_flags & FIELD_TYPE_LIGHT_ACTOR)))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_AIM_LIGHT, 0, 0);
        return 1;
    }

    u32 key = *current++;
    FieldVec4A offset;
    offset.x = *(const float*)current++;
    offset.y = *(const float*)current++;
    offset.z = *(const float*)current;
    FieldAimLightCommand* command = new FieldAimLightCommand(key, offset);

    if (!command)
    {
        debug_report_error(1424, g_sce_char_cpp_name, 0xA0A9, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue an intensity fade on the selected light actor, defaulting the target to its initial intensity.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_fade_light_intensity(u32 count)
{
    FieldLightActor* owner = static_cast<FieldLightActor*>(find_owner());

    if (!owner || (owner && !(owner->type_flags & FIELD_TYPE_LIGHT_ACTOR)))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_FADE_LIGHT, 0, 0);
        return 1;
    }

    float duration = *current++;
    float target;

    if (count > 1)
    {
        target = *(const float*)current++;
    }
    else
    {
        target = owner->initial.intensity;
    }

    FieldFadeLightIntensityCommand* command = new FieldFadeLightIntensityCommand(target, duration);

    if (!command)
    {
        debug_report_error(1397, g_sce_char_cpp_name, 0xA0A7, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Store the selected object's position and object id in the script's vector result.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::store_selected_position(u32 count)
{
    FieldObject* object = find_owner();

    if (!object)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_STORE_POSITION, 0, 0);
        return 1;
    }

    reinterpret_cast<float&>(variables[0]) = object->position.x;
    reinterpret_cast<float&>(variables[1]) = object->position.y;
    reinterpret_cast<float&>(variables[2]) = object->position.z;
    variables[3] = object->object_id;
    return 1;
}

/**
 * @brief Store the flag and the push, normalising the direction with a fourth component of one.
 * @param flag Flag.
 * @param amount Push amount.
 * @param direction Push direction.
 */
inline FieldHoldBodyCommand::FieldHoldBodyCommand(bool flag, float amount, const FieldVec4A& direction)
{
    code = FIELD_COMMAND_HOLD_BODY;
    this->hold = flag;
    this->amount = amount;
    this->direction = direction;
    this->direction.w = 1.0f;
    lib_normalize4(&this->direction.x);
}

/**
 * @brief Queue holding the selected rigid body asleep, or letting it go with an optional push.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_hold_body(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner || !(owner->type_flags & FIELD_TYPE_NAMED_ACTOR))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_HOLD_BODY, 0, 0);
        return 1;
    }

    bool flag = *current++ != 0;
    float amount = 0.0f;
    FieldVec4A direction(0.0f, 0.0f, 0.0f, 0.0f);

    if (count > 1)
    {
        float* operands = (float*)current;
        amount = operands[0];
        direction.x = operands[1];
        direction.y = operands[2];
        direction.z = operands[3];
    }

    FieldHoldBodyCommand* command = new FieldHoldBodyCommand(flag, amount, direction);

    if (!command)
    {
        debug_report_error(1353, g_sce_char_cpp_name, 0xA0A3, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue breaking the selected named actor, or resetting its pose, as the operand flags say.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_break_named_actor(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner || !(owner->type_flags & FIELD_TYPE_NAMED_ACTOR))
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_BREAK_NAMED_ACTOR, 0, 0);
        return 1;
    }

    FieldBreakNamedActorCommand* command = new FieldBreakNamedActorCommand(*current);

    if (!command)
    {
        debug_report_error(1321, g_sce_char_cpp_name, 0xA0A2, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a motion set change on the selected actor.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_select_motion_set(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_SELECT_MOTION_SET, 0, 0);
        return 1;
    }

    FieldSelectMotionSetCommand* command = new FieldSelectMotionSetCommand(*current);

    if (!command)
    {
        debug_report_error(1299, g_sce_char_cpp_name, 0xA09E, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue look-at settings on the selected actor; a zero reach becomes effectively endless.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_look_at(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_LOOK_AT, 0, 0);
        return 1;
    }

    u32 packed = *current++;
    float reach = 500.0f;
    float turn_rate = 1.0f;
    float gesture_rate = turn_rate;

    if (count > 1)
    {
        reach = *current++;

        if (reach == 0.0f)
        {
            reach = 9999999.0f;
        }

        if (count > 2)
        {
            turn_rate = *(const float*)current++;

            if (count > 3)
            {
                gesture_rate = *(const float*)current;
            }
        }
    }

    FieldLookAtCommand* command = new FieldLookAtCommand(packed, reach, turn_rate, gesture_rate);

    if (!command)
    {
        debug_report_error(1277, g_sce_char_cpp_name, 0xA098, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a wait for the selected actor's colour fade.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_wait_color_fade(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_WAIT_COLOR_FADE, 0, 0);
        return 1;
    }

    FieldWaitColorFadeCommand* command = new FieldWaitColorFadeCommand;

    if (!command)
    {
        debug_report_error(1241, g_sce_char_cpp_name, 0xA096, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Read three packed colour bytes as a vector of fractions of 256.
 * @param script Script whose next word supplies the bytes.
 * @param vector Receives the three components.
 */
static inline void read_packed_color(FieldScript* script, FieldVec4A& vector)
{
    u32 packed = *script->current++;
    vector.x = (packed & 0xFF) / 256.0f;
    vector.y = ((packed >> 8) & 0xFF) / 256.0f;
    vector.z = ((packed >> 16) & 0xFF) / 256.0f;
}

#pragma push
#pragma inline_depth(1)
/**
 * @brief Queue a colour fade on the selected actor.
 * @param count Number of operand words; fewer than three starts from the object's colour.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_color_fade(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_COLOR_FADE, 0, 0);
        return 1;
    }

    FieldVec4A from;
    FieldVec4A to;

    if (count > 2)
    {
        read_packed_color(this, from);
    }
    else
    {
        from = owner->initial_color;
    }

    read_packed_color(this, to);
    float duration = *current;
    FieldColorFadeCommand* command = new FieldColorFadeCommand(from, to, duration);

    if (!command)
    {
        debug_report_error(1219, g_sce_char_cpp_name, 0xA095, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}
#pragma pop

/**
 * @brief Queue closing the first door the selected actor drives near it, with an optional close sound.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_close_nearby_door(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_CLOSE_DOOR, 0, 0);
        return 1;
    }

    u32 close_sound = 0;

    if (count)
    {
        close_sound = *current;
    }

    FieldCloseNearbyDoorCommand* command = new FieldCloseNearbyDoorCommand(close_sound);

    if (!command)
    {
        debug_report_error(1182, g_sce_char_cpp_name, 0xA094, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a wait while the selected actor is still going through a door.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_wait_door(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_WAIT_DOOR, 0, 0);
        return 1;
    }

    FieldWaitDoorCommand* command = new FieldWaitDoorCommand;

    if (!command)
    {
        debug_report_error(1158, g_sce_char_cpp_name, 0xA093, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue having the selected actor open the nearest free door.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_open_nearest_door(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_OPEN_DOOR, 0, 0);
        return 1;
    }

    u32 sound = 0;

    if (count)
    {
        sound = *current;
    }

    FieldOpenNearestDoorCommand* command = new FieldOpenNearestDoorCommand(sound);

    if (!command)
    {
        debug_report_error(1136, g_sce_char_cpp_name, 0xA092, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a touch script change on the selected actor.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_set_touch_script(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_SET_TOUCH_SCRIPT, 0, 0);
        return 1;
    }

    FieldSetTouchScriptCommand* command = new FieldSetTouchScriptCommand(*current);

    if (!command)
    {
        debug_report_error(1112, g_sce_char_cpp_name, 0xA091, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a talk script change on the selected actor.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_set_talk_script(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_SET_TALK_SCRIPT, 0, 0);
        return 1;
    }

    FieldSetTalkScriptCommand* command = new FieldSetTalkScriptCommand(*current);

    if (!command)
    {
        debug_report_error(1090, g_sce_char_cpp_name, 0xA090, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a wait for the selected actor to land.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_wait_landing(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_WAIT_LANDING, 0, 0);
        return 1;
    }

    FieldWaitLandingCommand* command = new FieldWaitLandingCommand;

    if (!command)
    {
        debug_report_error(1068, g_sce_char_cpp_name, 0xA08F, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a jump on the selected actor: an angle in degrees from the way it faces, a fall speed and a forward speed.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_jump(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_JUMP, 0, 0);
        return 1;
    }

    float angle = *current++ * 6.2831855f / 360.0f;
    float first = *(const float*)current++;
    float second = *(const float*)current;
    FieldJumpCommand* command = new FieldJumpCommand(angle, first, second);

    if (!command)
    {
        debug_report_error(1046, g_sce_char_cpp_name, 0xA08E, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a restart of the selected actor's idle command list.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_restart_idle_commands(u32 count)
{
    FieldAnimatedActor* owner = static_cast<FieldAnimatedActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_RESTART_IDLE_COMMANDS, 0, 0);
        return 1;
    }

    FieldRestartIdleCommandsCommand* command = new FieldRestartIdleCommandsCommand;

    if (!command)
    {
        debug_report_error(1021, g_sce_char_cpp_name, 0xA08D, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a delay on the selected actor's idle command list.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_idle_delay(u32 count)
{
    FieldAnimatedActor* owner = static_cast<FieldAnimatedActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_IDLE_DELAY, 0, 0);
        return 1;
    }

    FieldDelayCommand* command = new FieldDelayCommand(*current);

    if (!command)
    {
        debug_report_error(999, g_sce_char_cpp_name, 0xA08C, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->idle_commands->append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a wait for the selected actor's idle command list.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_wait_idle_commands(u32 count)
{
    FieldAnimatedActor* owner = static_cast<FieldAnimatedActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_WAIT_IDLE_COMMANDS, 0, 0);
        return 1;
    }

    FieldWaitIdleCommandsCommand* command = new FieldWaitIdleCommandsCommand;

    if (!command)
    {
        debug_report_error(977, g_sce_char_cpp_name, 0xA08B, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue starting the selected actor's queued idle commands with the optional options word.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_start_idle_commands(u32 count)
{
    FieldAnimatedActor* owner = static_cast<FieldAnimatedActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_START_IDLE_COMMANDS, 0, 0);
        return 1;
    }

    u32 value = 0;

    if (count)
    {
        value = *current;
    }

    FieldStartIdleCommandsCommand* command = new FieldStartIdleCommandsCommand(value);

    if (!command)
    {
        debug_report_error(955, g_sce_char_cpp_name, 0xA08A, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Clear the selected actor's second list, then queue one command per five operand words that adds an
 *        animation command to it.
 * @param count Number of operand words.
 * @return Zero while the actor is busy or has no animation list, otherwise one.
 */
s32 FieldDisplayScript::queue_start_animation(u32 count)
{
    FieldCharacterActor* owner = (FieldCharacterActor*)find_owner();

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_START_ANIMATION, 0, 0);
        return 1;
    }

    if (!owner->is_active() && !owner->is_streamed)
    {
        delay = 1.0f;
        return 0;
    }

    if (!owner->idle_commands)
    {
        delay = 1.0f;
        return 0;
    }

    owner->idle_commands->release_nodes();
    count /= 5;

    for (u32 i = 0; i < count; i++)
    {
        s32 mode = *current++;
        u32 key = *current++;
        float speed = *(const float*)current++;
        float start = *(const float*)current++;
        float blend = *(const float*)current++;
        FieldStartAnimationCommand* animation = new FieldStartAnimationCommand(key, mode, speed, start, blend, 0.0f, 0);

        if (!animation)
        {
            debug_report_error(928, g_sce_char_cpp_name, 0xA089, 0, 0, 0, 0);
            delay = 1.0f;
            return 1;
        }

        FieldAppendIdleCommandCommand* command = new FieldAppendIdleCommandCommand(animation);

        if (!command)
        {
            return 1;
        }

        owner->commands.append_node(command, -1);
    }

    return 1;
}

/**
 * @brief Queue setting or clearing actor features with a mask, a flag and an optional scalar on the selected actor.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_set_actor_features(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_SET_FEATURES, 0, 0);
        return 1;
    }

    u32 features = *current++;
    bool enable = *current++ != 0;
    float scalar = 0.0f;

    if (count > 2)
    {
        scalar = *(const float*)current++;
    }

    FieldSetActorFeaturesCommand* command = new FieldSetActorFeaturesCommand(features, scalar, enable);

    if (!command)
    {
        debug_report_error(890, g_sce_char_cpp_name, 0xA088, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue an enemy behavior with optional scalars and point list on the selected actor.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_enemy_behavior(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_ENEMY_BEHAVIOR, 0, 0);
        return 1;
    }

    u32 behavior = *current++;
    float sight_range = 0.0f;
    float chase_speed = sight_range;
    float chase_interval = sight_range;
    u32 point_count = 0;
    const u32* points = 0;

    if (count > 1)
    {
        sight_range = *current++;
        chase_speed = *(const float*)current++;
        chase_interval = *current++;

        if (count > 4)
        {
            points = current;
            point_count = (count - 4) / 3;
        }
    }

    FieldSetEnemyBehaviorCommand* command = new FieldSetEnemyBehaviorCommand(behavior, sight_range, chase_speed, chase_interval, point_count, points);

    if (!command)
    {
        debug_report_error(864, g_sce_char_cpp_name, 0xA059, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a scale change over a duration on the selected actor.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_scale(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_SCALE, 0, 0);
        return 1;
    }

    float* operands = (float*)current;
    float duration = ((u32*)operands)[3];
    FieldScaleCommand* command = new FieldScaleCommand(operands[0], operands[1], operands[2], duration);

    if (!command)
    {
        debug_report_error(829, g_sce_char_cpp_name, 0xA062, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a turn toward the object with a key, with a duration and an optional offset, on the selected actor.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_face_object(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_FACE_OBJECT, 0, 0);
        return 1;
    }

    u32 key = *current++;
    float duration = *current++ / 60.0f;
    FieldVec4A offset(0.0f, 0.0f, 0.0f, 0.0f);

    if (count > 2)
    {
        offset.x = *(const float*)current++;
        offset.y = *(const float*)current++;
        offset.z = *(const float*)current;
    }

    FieldFaceObjectCommand* command = new FieldFaceObjectCommand(key, duration, offset);

    if (!command)
    {
        debug_report_error(805, g_sce_char_cpp_name, 0xA061, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldTurnCommand turn towards a heading or a direction on the selected object.
 * @param count Number of operand words; two selects the heading form.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_turn(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());
    FieldTurnCommand* command;

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_TURN, 0, 0);
        return 1;
    }

    if (count == 2)
    {
        float heading = (3.1415927f * (2.0f * (float)*(s32*)current++)) / 360.0f;
        float duration = *current;
        command = new FieldTurnCommand(heading, duration);
    }
    else
    {
        FieldVec4A direction;
        direction.x = *(const float*)current++;
        direction.y = *(const float*)current++;
        direction.z = *(const float*)current++;
        direction.w = 0.0f;
        float duration = *current++;

        if (count > 4)
        {
            direction.w = *(const float*)current++;
        }

        command = new FieldTurnCommand(direction, duration);
    }

    if (!command)
    {
        debug_report_error(775, g_sce_char_cpp_name, 0xA060, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Read a frame step through a pointer.
 * @param step Frame step to read.
 * @return The step.
 */
static inline float frame_seconds_at(const float* step)
{
    return *step;
}

/**
 * @brief Queue a move speed change on the selected actor; the operand is per hour and is converted to per frame.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_set_move_speed(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_SET_MOVE_SPEED, 0, 0);
        return 1;
    }

    FieldSetMoveSpeedCommand* command = new FieldSetMoveSpeedCommand((*current * 100) / 3600.0f * frame_seconds_at(&g_frame_seconds));

    if (!command)
    {
        debug_report_error(739, g_sce_char_cpp_name, 0xA05F, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a move to a position with three integer components on the selected actor.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_set_position(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_SET_POSITION, 0, 0);
        return 1;
    }

    FieldSetPositionCommand* command = new FieldSetPositionCommand(((s32*)current)[0], ((s32*)current)[1], ((s32*)current)[2]);

    if (!command)
    {
        debug_report_error(717, g_sce_char_cpp_name, 0xA05E, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue starting the script at the operand offset for the selected actor.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_run_script(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_RUN_SCRIPT, 0, 0);
        return 1;
    }

    FieldRunScriptCommand* command = new FieldRunScriptCommand(*current);

    if (!command)
    {
        debug_report_error(693, g_sce_char_cpp_name, 0xA05D, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldMovementModeCommand mode command with the parameters its mode uses on the selected object.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_movement_mode(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());
    FieldMovementModeCommand* command;

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_MOVEMENT_MODE, 0, 0);
        return 1;
    }

    s32 mode = *current++;

    switch (mode)
    {
    case MOVE_MODE_NONE:
        command = new FieldMovementModeCommand(mode);
        break;
    case MOVE_MODE_WANDER:
    {
        float speed = *(const float*)current++;
        float x = *(s32*)current++;
        float y = *(s32*)current++;
        float z = *(s32*)current++;
        float w = *current++;
        float height = 0.0f;
        float ground_offset = -30.0f;

        if (count > 6)
        {
            height = *current++;

            if (count > 7)
            {
                ground_offset = *(s32*)current;
            }
        }

        command = new FieldMovementModeCommand(mode, speed, x, y, z, w, height, ground_offset);
        break;
    }
    case MOVE_MODE_FOLLOW:
    {
        float speed = *(const float*)current++;
        u32 target_id = *current++;
        float min_distance = *current++;
        FieldVec4A offset(0.0f, 0.0f, 0.0f, 0.0f);
        float max_distance = 3.4028235e+38f;

        if (count > 4)
        {
            max_distance = *current++;

            if (count > 5)
            {
                offset.x = *(const float*)current++;
                offset.y = *(const float*)current++;
                offset.z = *(const float*)current++;
            }
        }

        command = new FieldMovementModeCommand(mode, speed, target_id, min_distance, max_distance, offset);
        break;
    }
    }

    if (!command)
    {
        debug_report_error(671, g_sce_char_cpp_name, 0xA05C, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldWaitMovementCommand command with the optional operand flags on the selected object.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_wait_movement(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_WAIT_MOVEMENT, 0, 0);
        return 1;
    }

    u32 flags;

    if (count)
    {
        flags = *current;
    }
    else
    {
        flags = 1;
    }

    FieldWaitMovementCommand* command = new FieldWaitMovementCommand(flags);

    if (!command)
    {
        debug_report_error(609, g_sce_char_cpp_name, 0xA05B, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue setting the repeat mode of the selected actor's motion track.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_set_track_repeat_mode(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());

    if (!owner)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_TRACK_REPEAT_MODE, 0, 0);
        return 1;
    }

    FieldSetTrackRepeatModeCommand* command = new FieldSetTrackRepeatModeCommand(*current);

    if (!command)
    {
        debug_report_error(584, g_sce_char_cpp_name, 0xA028, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue appending the operand track keys (ten words each) to the selected actor's motion track.
 * @param word_count Number of record words to copy.
 * @param count Argument count.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_append_track_keys(u32 count)
{
    FieldActor* actor = static_cast<FieldActor*>(find_owner());

    if (!actor)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_APPEND_TRACK_KEYS, 0, 0);
        return 1;
    }

    FieldAppendTrackKeysCommand* command = new FieldAppendTrackKeysCommand;

    if (!command)
    {
        debug_report_error(561, g_sce_char_cpp_name, 0xA076, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    const u32* source = current;
    s32 byte_count = count * 4;
    command->records = g_field_context_ref->context->field_heap->allocate(byte_count, 0);

    if (command->records != 0)
    {
        memcpy(command->records, source, byte_count);
        command->record_count = (s32)count / 10;
    }

    actor->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a restart of the selected actor's motion track with optional TRACK_UPDATE_ flags and lean scale.
 * @param count Number of supplied operands.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_start_track(u32 count)
{
    FieldActor* actor = static_cast<FieldActor*>(find_owner());

    if (!actor)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_START_TRACK, 0, 0);
        return 1;
    }

    u8 flags = 0;
    float lean_scale = 0.0f;

    if (count)
    {
        flags = (u8)*current++;
    }

    if (count > 1)
    {
        lean_scale = *(const float*)current++;
    }

    FieldStartTrackCommand* command = new FieldStartTrackCommand(flags, lean_scale);

    if (!command)
    {
        debug_report_error(539, g_sce_char_cpp_name, 0xA075, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    actor->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Clear the actor's commands and attached scalar track.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::reset_actor_command_queue(u32 count)
{
    FieldActor* actor = (FieldActor*)find_owner();

    if (!actor)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_RESET_COMMANDS, 0, 0);
        return 1;
    }

    actor->commands.release_nodes();
    actor->commands.delay = 0.0f;

    if (actor->motion_track)
    {
        actor->motion_track->clear();
    }

    return 1;
}

/**
 * @brief Test whether a resident actor still has pending commands.
 * @return True when a matching actor has pending commands.
 */
static inline bool field_actor_commands_pending()
{
    FieldListLinks* list = g_field_context_ref->context->object_manager->list_head();
    FieldListLinks* node = list;

    for (;;)
    {
        node = node->next;

        if (list == node)
        {
            break;
        }

        FieldObject* actor = static_cast<FieldObject*>(node);

        if (actor->type_flags & FIELD_TYPE_CHARACTER)
        {
            FieldCharacterActor* state = static_cast<FieldCharacterActor*>(actor);

            if (state->is_resident() && state->commands.is_busy())
            {
                return true;
            }
        }
    }

    return false;
}

/** @brief Keep the resident script waiting until actor commands finish, then unlink and queue this object. */
void FieldWaitActorCommandsTask::update()
{
    if (field_actor_commands_pending())
    {
        g_field_context_ref->context->script->delay = 1.0f;
    }
    else
    {
        lib_object_detach_owner(this);
        release();
    }
}

/**
 * @brief Queue a callback while resident actors have pending commands.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::wait_for_actor_commands(u32 count)
{
    FieldWaitActorCommandsTask* command = new FieldWaitActorCommandsTask;

    if (!command)
    {
        debug_report_error(462, g_sce_char_cpp_name, 0xA0F6, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    command->unk1c = (float)*current;

    if (field_actor_commands_pending())
    {
        append_node(command, -1);
        delay = 1.0f;
    }
    else
    {
        command->release();
    }

    return 1;
}

/**
 * @brief Wait while the selected actor has command-list activity.
 * @param count Argument count (unused).
 * @return Zero while waiting, otherwise one.
 */
s32 FieldDisplayScript::wait_for_actor(u32 count)
{
    FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(find_owner());

    if (!actor)
    {
        return 1;
    }

    if (actor->is_resident() && actor->commands.is_busy())
    {
        delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Detach the selected object from the object manager and release it.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::remove_selected_object(u32 count)
{
    void* object = find_owner();

    if (!object)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_OBJECT_REMOVE, 0, 0);
        return 1;
    }

    field_detach_and_release(g_field_context_ref->context->object_manager, object);
    return 1;
}

/**
 * @brief Queue a wait for the selected actor's alpha fade.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_wait_alpha_fade(u32 count)
{
    FieldActor* actor = static_cast<FieldActor*>(find_owner());

    if (!actor)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_WAIT_ALPHA_FADE, 0, 0);
        return 1;
    }

    FieldWaitAlphaFadeCommand* command = new FieldWaitAlphaFadeCommand;

    if (!command)
    {
        debug_report_error(417, g_sce_char_cpp_name, 0xA057, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    actor->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue an alpha fade for the selected actor.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_alpha_fade(u32 count)
{
    FieldActor* actor = static_cast<FieldActor*>(find_owner());

    if (!actor)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_ALPHA_FADE, 0, 0);
        return 1;
    }

    float alpha = *(const float*)current++;
    u32 blend_mode = *current++;
    float duration = *current;
    FieldAlphaFadeCommand* command = new FieldAlphaFadeCommand(alpha, blend_mode, duration);

    if (!command)
    {
        debug_report_error(395, g_sce_char_cpp_name, 0xA056, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    actor->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue removal of the selected actor and keep it unloaded meanwhile.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_remove_actor(u32 count)
{
    FieldActor* actor = static_cast<FieldActor*>(find_owner());

    if (!actor)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_REMOVE, 0, 0);
        return 1;
    }

    FieldRemoveActorCommand* command = new FieldRemoveActorCommand;

    if (!command)
    {
        debug_report_error(367, g_sce_char_cpp_name, 0xA055, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    actor->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a delay on the selected actor's command list.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_delay(u32 count)
{
    FieldActor* actor = static_cast<FieldActor*>(find_owner());

    if (!actor)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_ACTOR_DELAY, 0, 0);
        return 1;
    }

    FieldDelayCommand* command = new FieldDelayCommand((float)*current);

    if (!command)
    {
        debug_report_error(345, g_sce_char_cpp_name, 0xA054, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    actor->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Create an actor at the script coordinates or a matching resident position.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::create_actor_at(u32 count)
{
    s32 position_count;
    FieldTrackActor* actor = new FieldTrackActor;

    if (!actor)
    {
        return 1;
    }

    actor->object_id = *current++;
    FieldVec4A position;
    position.x = (float)(s32)*current++;
    position.y = (float)(s32)*current++;
    position.z = (float)(s32)*current;
    FieldLoaderStorage* storage = (FieldLoaderStorage*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_LOADER_STORAGE);

    if (storage->state == FIELD_START_SAVED_POSITIONS)
    {
        position_count = (u8)storage->position_count;

        for (s32 index = 0; index < position_count; ++index)
        {
            const FieldVec4A& entry = storage->positions[index];

            if (reinterpret_cast<const s32&>(entry.w) == actor->object_id)
            {
                position = entry;
                position.w = 1.0f;
                break;
            }
        }
    }

    actor->set_position(&position);
    g_field_context_ref->context->object_manager->append_node(actor, LibUpdateList::DEFAULT_NODE_KIND);
    return 1;
}

/**
 * @brief Create the actor that drives a named light of the map, once the map is ready.
 * @param count Argument count (unused).
 * @return One when the actor was queued, zero while waiting.
 */
s32 FieldDisplayScript::create_map_light_actor(u32 count)
{
    FieldObject* map = g_field_context_ref->context->loader->current_object;

    if (map && map->activation_delay <= 0.0f)
    {
        u32 key = *current++;
        char name[17];
        strncpy(name, (const char*)current, 16);
        name[16] = 0;
        FieldLightActor* actor = new FieldLightActor;

        if (!actor)
        {
            debug_report_error(298, g_sce_char_cpp_name, 0xA0F5, 0, 0, 0, 0);
            delay = 1.0f;
            return 1;
        }

        actor->object_id = key;
        actor->bind_named_node(name);
        g_field_context_ref->context->object_manager->append_node(actor, LibUpdateList::DEFAULT_NODE_KIND);
        return 1;
    }

    delay = 1.0f;
    return 0;
}

/**
 * @brief Create a named actor once the resident focus is ready.
 * @param count Argument count (unused).
 * @return Zero while waiting for the focus, otherwise one.
 */
s32 FieldDisplayScript::create_actor_when_focused(u32 count)
{
    FieldObject* focus = g_field_context_ref->context->loader->current_object;

    if (!focus || !focus->is_active())
    {
        delay = 1.0f;
        return 0;
    }

    u32 key = *current++;
    float first = *(const float*)current++;
    float duration = (float)(s32)*current++;
    u32 mask = *current++;
    const char* name = (const char*)current;
    FieldNamedActor* actor = new FieldNamedActor;

    if (!actor)
    {
        debug_report_error(265, g_sce_char_cpp_name, 0xA0F3, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    actor->object_id = key;

    if (actor->bind_scene_entry(name, first, mask, duration))
    {
        if (!create_singleton_effects())
        {
            debug_report_error(273, g_sce_char_cpp_name, 0xA0F4, 0, 0, 0, 0);
            delay = 1.0f;
            return 1;
        }

        g_field_context_ref->context->object_manager->append_node(actor, LibUpdateList::DEFAULT_NODE_KIND);
    }
    else
    {
        actor->release();
    }

    return 1;
}

/**
 * @brief Create a named actor when the resident timer allows it.
 * @param count Number of script operands.
 * @return One when the actor was queued, zero while waiting.
 */
s32 FieldDisplayScript::create_actor_when_timer_allows(u32 count)
{
    FieldObject* focus = g_field_context_ref->context->loader->current_object;

    if (focus && focus->activation_delay <= 0.0f)
    {
        u32 key = *current++;
        char name[17];
        u32 flags = 0;
        strncpy(name, (const char*)current, 16);
        name[16] = 0;

        if (count > 5)
        {
            current += 4;
            flags = *current;
        }

        FieldListLinks* objects = g_field_context_ref->context->object_manager->list_head();
        FieldListLinks* node = objects;

        for (;;)
        {
            node = node->next;

            if (objects == node)
            {
                break;
            }

            FieldProxyActor* other = static_cast<FieldProxyActor*>(node);

            if ((other->type_flags & FIELD_TYPE_PROXY) && !strcmp(other->node_name, name))
            {
                debug_warn_named(g_field_context_ref->context->debug_state, FIELD_WARNING_PROXY_ALREADY_EXISTS, name);
                return 1;
            }
        }

        FieldProxyActor* actor = new FieldProxyActor;

        if (!actor)
        {
            debug_report_error(227, g_sce_char_cpp_name, 0xA0F2, 0, 0, 0, 0);
            delay = 1.0f;
            return 1;
        }

        if (!actor->bind_named_node(name))
        {
            actor->release();
            debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_PROXY_NODE_NOT_FOUND, 0, 0);
            return 1;
        }

        actor->object_id = key;

        if (flags & 0x1)
        {
            actor->shown_on_map = 1;
        }

        g_field_context_ref->context->object_manager->append_node(actor, LibUpdateList::DEFAULT_NODE_KIND);
        return 1;
    }

    delay = 1.0f;
    return 0;
}

/**
 * @brief Initialize an actor from script operands and queue it after loading its resources.
 * @param actor Actor to initialize.
 * @param count Number of supplied operands.
 * @param previous Previously selected actor; unused.
 * @return One when queued, zero when actor resource loading fails.
 */
s32 FieldDisplayScript::init_actor_from_script(FieldCharacterActor* actor, u32 count, FieldObject* previous)
{
    actor->object_id = *current++;
    s32 key = *current++;
    actor->resource_key = key;
    FieldVec4A position;
    position.x = (float)(s32)*current++;
    position.y = (float)(s32)*current++;
    position.z = (float)(s32)*current++;
    float heading = (3.1415927f * (2.0f * (float)*current++)) / 360.0f;
    s32 selected = count > 6 ? *current++ : key;
    actor->motion_set = selected;
    actor->default_motion_set = selected;
    u32 flags;

    if (count > 7)
    {
        flags = *current++;
    }
    else
    {
        flags = 0;
    }

    if (flags & 0x1)
    {
        actor->is_streamed = 1;

        FieldListLinks* objects = g_field_context_ref->context->object_manager->list_head();
        FieldListLinks* node = objects;

        for (;;)
        {
            node = node->next;

            if (objects == node)
            {
                break;
            }

            FieldCharacterActor* other = static_cast<FieldCharacterActor*>(node);

            if ((other->type_flags & FIELD_TYPE_CHARACTER) && key == other->resource_key && !other->is_streamed)
            {
                debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_CHARACTER_LOADED_BOTH_WAYS, key, 0);
            }
        }
    }
    else
    {
        g_field_context_ref->context->archives->load_character_resources(key, key, 1);

        if (flags & 0x20)
        {
            g_link_arrays_use_retained = 1;
        }

        if (!actor->load_resource(key))
        {
            debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_ACTOR_RESOURCE_NOT_LOADED, key, 0);
            g_link_arrays_use_retained = 0;
            return 0;
        }

        g_link_arrays_use_retained = 0;
        actor->play_idle_motion();

        FieldListLinks* objects = g_field_context_ref->context->object_manager->list_head();
        FieldListLinks* node = objects;

        for (;;)
        {
            node = node->next;

            if (objects == node)
            {
                break;
            }

            FieldCharacterActor* other = static_cast<FieldCharacterActor*>(node);

            if ((other->type_flags & FIELD_TYPE_CHARACTER) && key == other->resource_key && other->is_streamed)
            {
                debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_CHARACTER_LOADED_BOTH_WAYS, key, 0);
            }
        }
    }

    if (flags & 0x4)
    {
        actor->actor_flags |= ACTOR_FLAG_NO_DUST;
    }

    if (flags & 0x8)
    {
        actor->actor_flags |= ACTOR_FLAG_NO_FOOT_EFFECTS;
    }

    if (flags & 0x10)
    {
        actor->transform_locked = 1;
    }

    FieldLoaderStorage* storage = (FieldLoaderStorage*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_LOADER_STORAGE);

    if (storage->state == FIELD_START_SAVED_POSITIONS)
    {
        s32 size = (u8)storage->position_count;

        for (s32 index = 0; index < size; ++index)
        {
            const FieldVec4A& entry = storage->positions[index];

            if (reinterpret_cast<const s32&>(entry.w) == actor->object_id)
            {
                position = entry;
                position.w = 1.0f;
                break;
            }
        }
    }

    actor->set_position(&position);
    actor->set_heading(heading, 0.0f);
    g_field_context_ref->context->object_manager->append_node(actor, LibUpdateList::DEFAULT_NODE_KIND);
    return 1;
}

#pragma push
#pragma inline_depth(1)
/**
 * @brief Create a FieldEnemyActor actor unless its event flag is set or a previously selected actor is waiting.
 * @param count Number of operands supplied; a ninth operand selects the event flag.
 * @return Zero while the previous actor is waiting, otherwise one.
 */
s32 FieldDisplayScript::create_enemy_actor(u32 count)
{
    s32 flag = -1;

    if (count > 8)
    {
        flag = current[8];
    }

    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES);

    if (values && flag != -1)
    {
        s32 result = (values->temporary_flags[flag / 8] & (1 << (flag % 8))) != 0;

        if (result != 0)
        {
            return 1;
        }
    }

    FieldObject* previous = g_field_context_ref->context->object_manager->find_loaded_object_by_resource(current[1]);

    if (previous && !(previous->activation_delay <= 0.0f))
    {
        delay = 1.0f;
        return 0;
    }

    FieldEnemyActor* actor = new FieldEnemyActor;

    if (!actor)
    {
        debug_report_error(83, g_sce_char_cpp_name, 0xA058, 0, 0, 0, 0);
        delay = 1.0f;
        return 0;
    }

    if (!init_actor_from_script(actor, count, previous))
    {
        actor->release();
    }

    actor->actor_flags |= ACTOR_FLAG_SNAP_TO_GROUND;
    actor->battle_flag = flag;
    actor->spawn_position.set(actor->position);
    return 1;
}
#pragma pop

/**
 * @brief Create an actor once a previously selected actor is ready.
 * @param count Number of operands supplied.
 * @return Zero while the previous actor is waiting, otherwise one.
 */
s32 FieldDisplayScript::create_actor_after_previous(u32 count)
{
    FieldObject* previous = g_field_context_ref->context->object_manager->find_loaded_object_by_resource(current[1]);

    if (previous && !(previous->activation_delay <= 0.0f))
    {
        delay = 1.0f;
        return 0;
    }

    FieldCharacterActor* actor = new FieldCharacterActor;

    if (!actor)
    {
        debug_report_error(49, g_sce_char_cpp_name, 0xA053, 0, 0, 0, 0);
        delay = 1.0f;
        return 0;
    }

    if (!init_actor_from_script(actor, count, previous))
    {
        actor->release();
    }

    return 1;
}

/** @brief Destroy the light and its look-at base. */
inline LibLight::~LibLight()
{
}

/** @brief Destroy the light. */
FieldScriptLight::~FieldScriptLight()
{
}

/**
 * @brief Copy the look-at target and inherited transform state.
 * @param source Transform to copy.
 */
void FieldScriptLight::copy_look_at_state(const LibLookAtTransform* source)
{
    look_at_target = source->look_at_target;
    LibTransform::copy_offset_transform_state(source);
}
