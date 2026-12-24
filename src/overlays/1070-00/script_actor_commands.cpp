#include "include_asm.h"
#include "overlays/1070-00/text_00274A70.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1070-00/text_001E2B40.h"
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
#include "overlays/1067-00/grid_frame.h"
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
#include "overlays/1067-00/attached_actor.h"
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
#include "overlays/1067-00/field_light.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1070-00/text_002649B0.h"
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
#include "overlays/1067-00/buffer_slots.h"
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

void func_121E80(void* owner, void* object);

extern FieldContextRef* D_001B64B0;

extern void* D_001B6620;

extern u32 D_001B65CC;

struct FieldPointerAt540Local
{
    u8 unk00[0x540];
    const u32* unk540;
};

/** @brief Destroy the queue object. */
FieldWaitActorCommandsTask::~FieldWaitActorCommandsTask()
{
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_0027DB50(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_0027DB80);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_0027DCA0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_0027DE80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_0027DFE0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_0027E0B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_0027E1F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_0027E330);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_0027E480);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_0027E880);

s32 func_0027EA30(void* receiver)
{
    FieldPointerAt540Local* object = (FieldPointerAt540Local*)receiver;
    D_001B65CC = *object->unk540;
    D_001B64B0->context->unkd4 = *object->unk540;
    return 1;
}

s32 func_0027EA60(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_0027EA70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_0027EB00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_0027EC40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_0027EDB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_0027EEB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_0027F020);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_0027F710);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", __dt__18LibLookAtTransformFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_0027F840);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_0027F980);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_0027FAC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_0027FC90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_0027FE40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_0027FF70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_002800A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00280150);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00280260);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00280370);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_002804F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00280630);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00280810);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00280A90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00280B10);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00280D40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00280EE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_002810B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00281130);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00281320);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00281470);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_002815B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_002817D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00281900);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", __mi__FRC10FieldVec4BRC10FieldVec4B);

void func_00281CE0(FieldWordState18* object, u32 value)
{
    object->unk18 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", __ct__16FieldCommandNodeFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00281D40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00281E90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00281FC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00282110);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00282250);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00282390);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_002824C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00282680);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_002827B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00282910);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00282A40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00282B90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00282EB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00283050);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_002832B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00283450);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00283650);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00283970);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00283B00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00283C50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00283D90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00284290);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_002843F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00284530);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_002846E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00284870);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00284A00);

void func_121E80(void* owner, void* object);

void func_4DC5C0(void);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00284CA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00284D10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00284E40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00284F90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_002850C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00285220);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00285410);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_002855A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00285770);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00285980);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00285DA0);

void func_00286050(FieldWordFlags* object, u32 mask)
{
    object->unk78 |= mask;
}

FieldVector* func_00286060(FieldVector* vector, float value)
{
    vector->x = value;
    vector->y = value;
    vector->z = value;
    vector->w = value;
    return vector;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", func_00286080);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_actor_commands", __dt__16FieldScriptLightFv);

void func_00286210(void* destination, const void* source)
{
    *(u32*)((u8*)destination + 0x210) = *(const u32*)((const u8*)source + 0x210);
    func_4DC5C0();
}
