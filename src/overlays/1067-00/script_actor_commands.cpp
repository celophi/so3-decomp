#include "include_asm.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/release_rings.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/track_actor.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/heap_probe.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/field_light.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"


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

            if (state->is_resident() && state->commands.is_finished())
            {
                return true;
            }
        }
    }

    return false;
}

/** @brief Destroy the callback object. */
FieldDisplayEffectRequest::~FieldDisplayEffectRequest()
{
}

/** @brief Apply the packed callback fields, then unlink and release this object. */
void FieldDisplayEffectRequest::update()
{
    g_display_manager->set_display_effect(g_display, enabled != 0, unk19 != 0, unk1a != 0, level, 0xFFFFFF);
    lib_object_detach_owner(this);
    release();
}

/**
 * @brief Report this object's default list kind.
 * @return Always 16.
 */
s32 FieldDisplayEffectRequest::get_default_list_kind()
{
    return 16;
}

/** @brief Unlink the callback and add it to the resident queue. */
void FieldDisplayEffectRequest::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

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
    find_owner();
    float ticks = *(const float*)current++;
    u32 flags = *current;
    FieldLinkFastForwardRequest* object = new(0) FieldLinkFastForwardRequest;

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
 * @brief Queue enabling or disabling a named scene entry of the selected actor.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_enable_scene_entry(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());
    FieldEnableSceneEntryCommand* object = new FieldEnableSceneEntryCommand((*current & 1) != 0, current + 1);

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
    owner = static_cast<FieldNamedActor*>(find_owner());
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
        remove_loader_by_key(g_field_context_ref->context->loader_manager, key, 0);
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
    u8 status = loader_state_for_key(g_field_context_ref->context->loader_manager, key, 0);

    switch (status)
    {
    case 0xFE:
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
    case 5:
        return 1;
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
    FieldScriptResourceLoader* loader = new FieldScriptResourceLoader;
    point_loader_at_file(loader, key);
    FieldResourceLoaderList* manager = g_field_context_ref->context->loader_list;
    LibUpdateList& list = *manager;
    list.append_node(loader, -1);
    return 1;
}

/** @brief Release the scene-resource records and destroy the inherited loader. */
FieldRangeLoader::~FieldRangeLoader()
{
    release_requests();
}

/** @brief Construct the common resource-loader state and clear its scene descriptor. */
FieldRangeLoader::FieldRangeLoader()
{
    range = 0;
    load_kind = 4;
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
 * @brief Pass the signed byte operand to the receiver.
 * @param count Argument count (unused).
 * @return One.
 */
s32 FieldDisplayScript::set_actor_dangling_slots(u32 count)
{
    void* state = find_owner();
    set_dangling_slot_count(static_cast<FieldCharacterActor*>(state), *(const s8*)current);
    return 1;
}

/**
 * @brief Queue a change of the selected actor's current model node.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_select_model_node(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());
    FieldSelectModelNodeCommand* command = new FieldSelectModelNodeCommand(*current);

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
    u32 key = *current++;
    u32 flags = *current;
    FieldAnimatedActor* other =
        static_cast<FieldAnimatedActor*>(g_field_context_ref->context->object_manager->find_object_by_id(key, 2));

    actor->set_position(&other->position);
    set_rotation_and_facing(actor, &other->rotation, 0.0f);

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
 * @brief Load an alternative model for each operand on the selected character, or release its attached resources
 * when the first operand is -1.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldDisplayScript::load_alternative_models(u32 count)
{
    void* actor = find_owner();

    if (*(const s32*)current == -1)
    {
        release_attached_resources(static_cast<FieldCharacterActor*>(actor));
    }
    else
    {
        for (u32 i = 0; i < count; ++i)
        {
            s32 model = *(const s32*)current++;
            load_alternative_model(static_cast<FieldCharacterActor*>(actor), model);
        }
    }

    return 1;
}

/**
 * @brief Queue a packed byte command on the selected object.
 * @param count Number of operand words; the mask defaults to 3 without a second word.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_packed_bytes(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());
    u32 value = *current++;
    u32 mask = 3;

    if (count > 1)
    {
        mask = *current;
    }

    FieldPackedBytesCommand* command = new FieldPackedBytesCommand(value, mask);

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

    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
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
 * @brief Create a light-following actor and its light from the script operands.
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
    light->falloff = *current++ >> 8;
    field_light_update_attenuation(light);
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
    light->range = *(const float*)current++;
    field_light_update_attenuation(light);
    float range = *(const float*)current++;
    light->unk284 = *(const float*)current++;
    light->cone_angle = *(const float*)current++;
    lib_light_update_cone(light);
    light->outer_cone_angle = *(const float*)current++;
    lib_light_update_cone(light);
    light->unk274 = near;
    light->cutoff_distance = range;
    field_light_update_attenuation(light);
    g_light_list->append_node(light, -1);
    actor->light = light;
    actor->bind_transform(light);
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
 * @brief Queue a transform restore on the selected object's command list.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_restore_transform(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());
    FieldRestoreTransformCommand* command = new FieldRestoreTransformCommand(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a change of the cell the selected actor's eye blend shows.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_set_face_cell(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());
    FieldSetFaceCellCommand* command = new FieldSetFaceCellCommand(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue an eye blend coordinate move with four goals and a frame count on the selected actor.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_move_face_coordinates(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());
    float second_x = *(const float*)current++;
    float second_y = *(const float*)current++;
    float first_x = *(const float*)current++;
    float first_y = *(const float*)current++;
    float frames = *current;
    FieldMoveFaceCoordinatesCommand* command =
        new FieldMoveFaceCoordinatesCommand(second_x, second_y, first_x, first_y, frames);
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
    u32 key = *current++;

    if (owner->type_flags & FIELD_TYPE_TRACK)
    {
        key |= 0x80000000;
    }

    FieldAttachActorCommand* command = new FieldAttachActorCommand(key, count > 1 ? (const char*)current : 0);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue storing the operand word as the selected character's right foot.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_set_right_foot(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());
    FieldSetRightFootCommand* command = new FieldSetRightFootCommand(*current);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue storing the operand word as the selected character's left foot.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_set_left_foot(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());
    FieldSetLeftFootCommand* command = new FieldSetLeftFootCommand(*current);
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
    actor->saved_motion.key = -1;

    if (actor->idle_commands != 0)
    {
        actor->idle_commands->release_nodes();
    }

    actor->play_idle_motion();
    return 1;
}

/**
 * @brief Queue the selected actor's idle animation.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_idle_animation_command(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());
    FieldQueueIdleAnimationCommand* command = new FieldQueueIdleAnimationCommand;
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldWaitThenReactCommand reaction command on the selected object.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_wait_then_react(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());
    FieldWaitThenReactCommand* command = new FieldWaitThenReactCommand;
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
    u32 id = *current++;
    u32 volume = *current++;
    u32 command5 = *current++;
    u32 argument = *current++;
    FieldChangeSoundCommand* command = new FieldChangeSoundCommand(id, volume, command5, argument);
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
    u32 id = *current++;
    u32 mode = *current++;
    FieldStopSoundCommand* command = new FieldStopSoundCommand(id, mode);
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
    u32 id = *current++;
    u32 sound = *current++;
    u32 volume = *current++;
    u32 low = *current++;
    u32 value = *current++;
    const char* name = 0;

    if (count > 5)
    {
        name = (const char*)current;
    }

    FieldPlaySoundCommand* command = new FieldPlaySoundCommand(id, sound, volume, low, value, name);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue an eye blend mode and rate change on the selected actor.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_set_eye_blend_mode(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());
    float rate = *(const float*)current++;
    s32 mode = *current++;
    float target = count > 2 ? *(const float*)current : 0.0f;
    FieldSetEyeBlendModeCommand* command = new FieldSetEyeBlendModeCommand(rate, mode, target);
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
    u32 slot = *current++;
    float goal_weight = *(const float*)current++;
    float frames = *current;
    FieldSetFaceMorphCommand* command = new FieldSetFaceMorphCommand(slot, goal_weight, frames);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Set or clear the mask in the selected actor's tint flags, as the second operand's bit 0 says.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::set_tint_flags(u32 count)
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
        actor->tint_flags |= mask;
    }
    else
    {
        actor->tint_flags &= ~mask;
    }

    return 1;
}

/**
 * @brief Queue a follow of the object with a key, at an offset, on the selected actor.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_follow_object(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());
    u32 key = *current++;
    FieldVec4A offset;
    offset.x = *(const float*)current++;
    offset.y = *(const float*)current++;
    offset.z = *(const float*)current;
    FieldFollowObjectCommand* command = new FieldFollowObjectCommand(key, offset);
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
    float duration = *current++;
    float target;

    if (count > 1)
    {
        target = *(const float*)current++;
    }
    else
    {
        target = owner->initial_intensity;
    }

    FieldFadeLightIntensityCommand* command = new FieldFadeLightIntensityCommand(target, duration);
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
    code = 0x100A6;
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
    FieldBreakNamedActorCommand* command = new FieldBreakNamedActorCommand(*current);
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
    FieldSelectMotionSetCommand* command = new FieldSelectMotionSetCommand(*current);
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
    FieldWaitColorFadeCommand* command = new FieldWaitColorFadeCommand;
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

// TODO: The game calls FieldVec4B's and the command base's inline helpers here instead of inlining them, which only
// an inline depth of one reproduces; I don't know what the original did here.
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
    u32 close_sound = 0;

    if (count)
    {
        close_sound = *current;
    }

    FieldCloseNearbyDoorCommand* command = new FieldCloseNearbyDoorCommand(close_sound);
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
    FieldWaitDoorCommand* command = new FieldWaitDoorCommand;
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue having the selected actor drive the nearest free door.
 * @param count Number of operand words.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_drive_nearest_door(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());
    u32 value = 0;

    if (count)
    {
        value = *current;
    }

    FieldDriveNearestDoorCommand* command = new FieldDriveNearestDoorCommand(value);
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
    FieldSetTouchScriptCommand* command = new FieldSetTouchScriptCommand(*current);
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
    FieldSetTalkScriptCommand* command = new FieldSetTalkScriptCommand(*current);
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
    FieldWaitLandingCommand* command = new FieldWaitLandingCommand;
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a jump with a heading in degrees, a fall speed and a forward speed on the selected actor.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_jump(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());
    float angle = *current++ * 6.2831855f / 360.0f;
    float first = *(const float*)current++;
    float second = *(const float*)current;
    FieldJumpCommand* command = new FieldJumpCommand(angle, first, second);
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
    FieldRestartIdleCommandsCommand* command = new FieldRestartIdleCommandsCommand;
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
    FieldSetTimerCommand* command = new FieldSetTimerCommand(*current);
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
    FieldWaitIdleCommandsCommand* command = new FieldWaitIdleCommandsCommand;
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
    u32 value = 0;

    if (count)
    {
        value = *current;
    }

    FieldStartIdleCommandsCommand* command = new FieldStartIdleCommandsCommand(value);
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
        FieldHandToUpdateListCommand* command = new FieldHandToUpdateListCommand(animation);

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
    u32 features = *current++;
    bool enable = *current++ != 0;
    float scalar = 0.0f;

    if (count > 2)
    {
        scalar = *(const float*)current++;
    }

    FieldSetActorFeaturesCommand* command = new FieldSetActorFeaturesCommand(features, scalar, enable);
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
    float* operands = (float*)current;
    float duration = ((u32*)operands)[3];
    FieldScaleCommand* command = new FieldScaleCommand(operands[0], operands[1], operands[2], duration);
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
    FieldSetMoveSpeedCommand* command = new FieldSetMoveSpeedCommand((*current * 100) / 3600.0f * frame_seconds_at(&g_frame_seconds));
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
    FieldSetPositionCommand* command = new FieldSetPositionCommand(((s32*)current)[0], ((s32*)current)[1], ((s32*)current)[2]);
    owner->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a FieldSelectEventCommand command with the operand offset on the selected object.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::queue_select_event(u32 count)
{
    FieldActor* owner = static_cast<FieldActor*>(find_owner());
    FieldSelectEventCommand* command = new FieldSelectEventCommand(*current);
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
        float drop = 0.0f;
        float ground_offset = -30.0f;

        if (count > 6)
        {
            drop = *current++;

            if (count > 7)
            {
                ground_offset = *(s32*)current;
            }
        }

        command = new FieldMovementModeCommand(mode, speed, x, y, z, w, drop, ground_offset);
        break;
    }
    case MOVE_MODE_FOLLOW:
    {
        float speed = *(const float*)current++;
        u32 target_id = *current++;
        float min_distance = *current++;
        FieldVec4A rotation(0.0f, 0.0f, 0.0f, 0.0f);
        float max_distance = 3.4028235e+38f;

        if (count > 4)
        {
            max_distance = *current++;

            if (count > 5)
            {
                rotation.x = *(const float*)current++;
                rotation.y = *(const float*)current++;
                rotation.z = *(const float*)current++;
            }
        }

        command = new FieldMovementModeCommand(mode, speed, target_id, min_distance, max_distance, rotation);
        break;
    }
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
    FieldSetTrackRepeatModeCommand* command = new FieldSetTrackRepeatModeCommand(*current);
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
    FieldAppendTrackKeysCommand* command = new FieldAppendTrackKeysCommand;
    const u32* source = current;
    s32 byte_count = count * 4;
    command->records = resident_heap_allocate(g_field_context_ref->context->field_heap, byte_count);

    if (command->records != 0)
    {
        memcpy(command->records, source, byte_count);
        command->record_count = (s32)count / 10;
    }

    actor->commands.append_node(command, -1);
    return 1;
}

/**
 * @brief Queue a restart of the selected actor's motion track with an optional setting byte and scalar.
 * @param count Number of supplied operands.
 * @return Always one.
 */
s32 FieldDisplayScript::queue_start_track(u32 count)
{
    FieldActor* actor = static_cast<FieldActor*>(find_owner());
    u8 setting = 0;
    float value = 0.0f;

    if (count)
    {
        setting = (u8)*current++;
    }

    if (count > 1)
    {
        value = *(const float*)current++;
    }

    FieldStartTrackCommand* command = new FieldStartTrackCommand(setting, value);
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
    actor->clear_commands();

    if (actor->motion_track)
    {
        actor->motion_track->clear();
    }

    return 1;
}

/** @brief Clear the actor command queue, and pick the track back up when the actor moves along one. */
void FieldCharacterActor::clear_commands()
{
    commands.release_nodes();
    commands.delay = 0;

    if (move_mode == MOVE_MODE_TRACK)
    {
        follows_track = 1;
    }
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

    if (actor->is_resident() && actor->commands.is_finished())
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
    FieldWaitAlphaFadeCommand* command = new FieldWaitAlphaFadeCommand;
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
    float alpha = *(const float*)current++;
    u32 blend_arg = *current++;
    float duration = *current;
    FieldAlphaFadeCommand* command = new FieldAlphaFadeCommand(alpha, blend_arg, duration);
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
    FieldRemoveActorCommand* command = new FieldRemoveActorCommand;
    actor->commands.append_node(command, -1);
    actor->keep_unloaded = 1;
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
    FieldSetTimerCommand* command = new FieldSetTimerCommand((float)*current);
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
    FieldLoaderStorage* storage = (FieldLoaderStorage*)resident_find_entry(resident_get_entry_table(resident_get_system()), 6);

    if (storage->state == 1)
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
 * @brief Create a named actor once the resident timer allows the operation.
 * @param count Argument count (unused).
 * @return One when the actor was queued, zero while waiting.
 */
s32 FieldDisplayScript::create_named_actor_when_timer_allows(u32 count)
{
    FieldObject* map = g_field_context_ref->context->loader->current_object;

    if (map && map->activation_delay <= 0.0f)
    {
        u32 key = *current++;
        char name[17];
        strncpy(name, (const char*)current, 16);
        name[16] = 0;
        FieldLightActor* actor = new FieldLightActor;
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
    actor->object_id = key;

    if (actor->bind_scene_entry(name, first, mask, duration))
    {
        if (!create_singleton_effects())
        {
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

        FieldProxyActor* actor = new FieldProxyActor;
        actor->bind_named_node(name);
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
    actor->shared_motion_set = selected;
    u32 flags = count > 7 ? *current++ : 0;

    if (flags & 0x1)
    {
        actor->is_streamed = 1;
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
            g_link_arrays_use_retained = 0;
            return 0;
        }

        g_link_arrays_use_retained = 0;
        actor->play_idle_motion();
    }

    if (flags & 0x4)
    {
        actor->actor_flags |= 0x4;
    }

    if (flags & 0x8)
    {
        actor->actor_flags |= 0x80000;
    }

    if (flags & 0x10)
    {
        actor->transform_locked = 1;
    }

    FieldLoaderStorage* storage = (FieldLoaderStorage*)resident_find_entry(resident_get_entry_table(resident_get_system()), 6);

    if (storage->state == 1)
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
    update_heading(actor, heading, 0.0f);
    g_field_context_ref->context->object_manager->append_node(actor, LibUpdateList::DEFAULT_NODE_KIND);
    return 1;
}

// TODO: The game calls the constructor's inline helpers here instead of inlining them, which only an inline depth of
// one reproduces.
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

    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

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

/**
 * @brief Read a transform's additional local translation; the field transforms' vtables share this copy.
 * @param transform Transform to read.
 * @return Stored translation.
 */
const LibVector4* transform_offset_translation(const LibTransform* transform)
{
    return &transform->offset_translation;
}

/**
 * @brief Read a transform's additional local rotation; the field transforms' vtables share this copy.
 * @param transform Transform to read.
 * @return Stored quaternion in x, y, z, w order.
 */
const LibVector4* transform_offset_rotation(const LibTransform* transform)
{
    return &transform->offset_rotation;
}

/**
 * @brief Read a transform's additional local scale; the field transforms' vtables share this copy.
 * @param transform Transform to read.
 * @return Stored scale vector.
 */
const LibVector4* transform_offset_scale(const LibTransform* transform)
{
    return &transform->offset_scale;
}

/** @brief Add this object to the resident queue. */
void FieldScriptAttachment::release()
{
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Start the request for the current record when its buffer address is nonzero. */
void FieldSceneResourceLoader::start_current_read()
{
    FieldSceneResourceRequest* record = &requests[current_request];

    if (record->buffer_address())
    {
        FieldCallback* owner = this;
        u32 submitted_byte_count = record->byte_capacity;
        resident_queue_resource_request(g_resource_queue, record->file_key, (void*)record->buffer_address(), FIELD_RESOURCE_READ_TAG, request_priority, owner, submitted_byte_count, 0, 1);
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();
        record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);
        request_state = 1;
        callback_ready = 0;
    }
}

/** @brief Release the retained record array and destroy the common loader. */
FieldSceneResourceLoader::~FieldSceneResourceLoader()
{
    if (requests)
    {
        release_requests();
        delete[] requests;
        requests = 0;
    }
}

/**
 * @brief Get a request's buffer address: the base itself when borrowed or unaligned, otherwise rounded up to 128 bytes.
 * @param record Request to read.
 * @return Buffer address.
 */
// TODO: Same as FieldResourceRequest::buffer_address, but calling that member here comes out 8 bytes longer.
static inline u32 request_buffer_address(FieldSceneResourceRequest* record)
{
    if (record->borrows_buffer || record->is_unaligned)
    {
        return record->buffer_base;
    }

    return (record->buffer_base + 127) & ~0x7F;
}

/**
 * @brief Cancel pending reads or detach the loader, according to its state.
 * @return One after detaching, otherwise zero.
 */
s32 FieldSceneResourceLoader::request_removal()
{
    switch (request_state)
    {
    case 1:
    {
        FieldSceneResourceRequest* record = requests;

        for (s32 i = 0; i < request_count; ++i, ++record)
        {
            if (!record->borrows_buffer)
            {
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = request_buffer_address(record);
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);
            }
        }

        request_state = 7;
        break;
    }

    case 9:
    case 10:
        request_state = 7;
        break;
    case 7:
        break;
    default:
        release();
        return 1;
    }

    return 0;
}

/**
 * @brief Release resources in every allocated request slot.
 */
void FieldSceneResourceLoader::release_requests()
{
    for (s32 index = 0; index < request_capacity; index++)
    {
        requests[index].release_buffer();
    }
}

/**
 * @brief Flush the cache once and mark the request callback ready.
 * @param arg Callback argument; unused.
 */
void FieldSceneResourceLoader::on_notify(void* arg)
{
    if (!callback_ready)
    {
        FlushCache(0);
        callback_ready = 1;
    }
}

/**
 * @brief Finish or cancel pending records.
 * @return One if a buffer was present before cleanup, two if a buffer remains pending, otherwise zero.
 */
s32 FieldSceneResourceLoader::poll_request_release()
{
    s32 result = 0;
    FieldSceneResourceRequest* records = requests;

    switch (request_state)
    {
    case 1:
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

        request_state = 10;
        break;
    }

    case 10:
        break;
    case 9:
        if (field_records_blocked())
        {
            break;
        }
    default:
    {
        for (s32 i = 0; i < request_count; i++)
        {
            FieldSceneResourceRequest* record = records + i;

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

        request_state = 0;
        current_request = 0;
        break;
    }
    }

    if (result != 1)
    {
        for (s32 i = 0; i < request_count; i++)
        {
            FieldSceneResourceRequest* record = records + i;

            if (record->buffer_address())
            {
                result = 2;
                break;
            }
        }
    }

    return result;
}

/**
 * @brief Advance record requests or handle a requested cancellation.
 * @param cancel_request One requests cancellation; zero advances reads.
 */
void FieldSceneResourceLoader::update_requests(s32 cancel_request)
{
    switch (request_state)
    {
    case 0:
        if (!cancel_request && requests)
        {
            FlushCache(0);
            FieldSceneResourceRequest* record = &requests[current_request];
            void* buffer = allocate_scene_buffer((record->byte_capacity + 0x7FF) & ~0x7FF, 1);

            if (buffer)
            {
                record->buffer_base = (u32)buffer;
                record->borrows_buffer = 0;
                start_current_read();
            }
        }

        break;
    case 1:
        if (cancel_request == 1)
        {
            for (s32 i = 0; i < request_count; i++)
            {
                FieldSceneResourceRequest* record = &requests[i];
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);
            }

            request_state = 9;
        }
        else
        {
            FieldSceneResourceRequest* record = &requests[current_request];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();

            if (!resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0) && !field_records_blocked())
            {
                on_notify(0);
            }
        }

        break;
    case 9:
        if (!cancel_request)
        {
            start_current_read();
        }

        break;
    case 10:
    {
        bool done = true;
        FieldSceneResourceRequest* records = requests;

        for (s32 i = 0; i < request_count; i++)
        {
            FieldSceneResourceRequest* record = &records[i];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();
            record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);

            if (record->request_address)
            {
                done = false;
            }
        }

        if (field_records_blocked())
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
            request_state = 0;
        }

        break;
    }

    case 7:
    {
        bool done = true;
        FieldSceneResourceRequest* record = requests;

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

        if (field_records_blocked())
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

/** @brief Advance the current request and skip marked records after it finishes. */
void FieldSceneResourceLoader::advance_requests()
{
    if (!request_ready())
    {
        return;
    }

    if (request_state == 1)
    {
        if (field_records_blocked())
        {
            return;
        }

        FieldSceneResourceRequest* record = &requests[current_request];
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();

        if (resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0))
        {
            return;
        }

        for (; current_request < request_count; )
        {
            current_request++;

            if (!requests[current_request].is_loaded)
            {
                break;
            }
        }

        if (current_request >= request_count)
        {
            request_state = 5;
        }
        else
        {
            request_state = 0;
        }
    }

    callback_ready = 0;
}

/**
 * @brief Allocate a 128-byte-aligned buffer, retrying after other listed loaders release storage.
 * @param size Requested buffer size in bytes.
 * @param mode Nonzero to use the Lib allocation path, zero to use the resident allocator.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
void* FieldListObject::allocate_scene_buffer(u32 size, s32 mode)
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(owner);

    for (s32 attempt = 0; attempt < 8; attempt++)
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
