#include "include_asm.h"
#include "vu0.h"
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
#include "overlays/1067-00/light_actor.h"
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
#include "overlays/1070-00/debug_build.h"
#include "overlays/1067-00/rigid_body.h"
#include "main/decode.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_actor_commands.h"

extern const char g_sblock_name_prefix[];
extern const char g_shadow_name_prefix[];
extern const char g_pbdel_name_prefix[];
extern const char g_block_character_cpp_name[];

FieldLightingTask::~FieldLightingTask()
{
}

/**
 * @brief Report the list kind used when registration requests the default.
 * @return Two.
 */
s32 FieldLightingTask::get_default_list_kind()
{
    return 2;
}

/**
 * @brief Turn the lighting on or off for the models of an entry tree, skipping SBLOCK, SHADOW and PBDEL models.
 * @param target Scene entry handle to start from.
 */
void FieldLightingTask::apply_lighting(void* target)
{
    char name[32];
    LibScene* scene = static_cast<LibScene*>(g_field_context_ref->context->loader->current_object->scene);
    s32 index = lib_find_entry_index(scene, target);

    if (index == -1)
    {
        return;
    }

    LibModelBase* model = static_cast<LibModelBase*>(target);

    lib_copy_entry_name(scene, index, name);

    if (model->type_id == LIB_MODEL_TYPE && strncmp(name, g_sblock_name_prefix, 6) != 0 && strncmp(name, g_shadow_name_prefix, 6) != 0 &&
        strncmp(name, g_pbdel_name_prefix, 5) != 0)
    {
        if (enable)
        {
            lib_model_set_part_markers(model);
            model->light_mask |= 0x80000000;

            if (!flag_saved)
            {
                flag_saved = 1;
                LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(model->resource));

                if (mesh->unk54 & 1)
                {
                    *saved_flag = 1;
                    mesh->unk54 &= ~1;
                }
                else
                {
                    *saved_flag = 0;
                }
            }
        }
        else
        {
            lib_model_clear_part_markers(model);
            model->light_mask &= 0x7FFFFFFF;

            if (!flag_saved)
            {
                flag_saved = 1;

                if (*saved_flag)
                {
                    reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(model->resource))->unk54 |= 1;
                    model->resource->unk01 |= 1;
                }
            }
        }
    }

    s32 count = lib_get_entry_child_count(scene, index);

    for (s32 i = 0; i < count; i++)
    {
        apply_lighting(lib_get_entry_child(scene, index, i));
    }
}

/** @brief Unless cancelled or the field is suspended, apply the lighting once, then unlink from the owner and release. */
void FieldLightingTask::update()
{
    ResidentContext* context = g_field_context_ref->context;

    if (!context->is_suspended && !cancelled && !context->unkde_2)
    {
        apply_lighting(root);
    }

    actor->lighting_task = 0;
    lib_object_detach_owner(this);
    release();
}

/**
 * @brief Set or clear draw flag 0 on the PBDEL models of an entry tree, following the awake draw flag.
 * @param target Scene entry handle to start from.
 */
void FieldNamedActor::set_model_draw_flag(void* target)
{
    char name[32];
    LibScene* scene = static_cast<LibScene*>(g_field_context_ref->context->loader->current_object->scene);
    s32 index = lib_find_entry_index(scene, target);

    if (index == -1)
    {
        return;
    }

    LibTransformOwner* object = static_cast<LibTransformOwner*>(target);

    lib_copy_entry_name(scene, index, name);

    if ((object->type_id == LIB_MODEL_TYPE || LIB_IS_MODEL_TYPE(object->type_id)) && strncmp(name, g_pbdel_name_prefix, 5) == 0)
    {
        if (awake_draw_flag)
        {
            object->draw_flags |= 1;
        }
        else
        {
            object->draw_flags &= ~1;
        }
    }

    s32 count = lib_get_entry_child_count(scene, index);

    for (s32 i = 0; i < count; i++)
    {
        set_model_draw_flag(lib_get_entry_child(scene, index, i));
    }
}

/**
 * @brief Get a field object's scene.
 * @param object Field object.
 * @return Its scene.
 */
inline void* field_object_scene(const FieldObject* object)
{
    return object->scene;
}

/**
 * @brief Get the loader's current field object.
 * @param loader Field loader.
 * @return Its current object.
 */
inline void* loader_current_object(const FieldLoader* loader)
{
    return loader->current_object;
}

/**
 * @brief Get the field loader of a context reference.
 * @param ref Context reference.
 * @return The field loader.
 */
inline FieldLoader* field_context_loader(ResidentContextRef* ref)
{
    return ref->context->loader;
}

/**
 * @brief Set a model's base colour factor and update its combined factor.
 * @param model Model to update.
 * @param color_factor Colour factor to set.
 */
inline void set_model_base_color(LibColorModel* model, const LibVector4* color_factor)
{
    copy_vector(&model->base_color_factor, color_factor);
    vu0_multiply_xyzw(&model->combined_color_factor, &model->base_color_factor, &model->color_modulation);
}

/**
 * @brief Get a scene node's type.
 * @param object Scene node.
 * @return Its type; models are LIB_MODEL_TYPE.
 */
inline s32 scene_node_type(const LibTransformOwner* object)
{
    return object->type_id;
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
/**
 * @brief Set the base colour factor of every model in a scene entry tree.
 * @param target Scene entry handle to start from.
 * @param color_factor Colour factor to set.
 */
void FieldNamedActor::set_base_color_factor(void* target, const void* color_factor)
{
    LibColorModel* model = static_cast<LibColorModel*>(target);

    if (scene_node_type(model) == LIB_MODEL_TYPE || LIB_IS_MODEL_TYPE(scene_node_type(model)))
    {
        set_model_base_color(model, static_cast<const LibVector4*>(color_factor));
    }

    LibScene* scene = static_cast<LibScene*>(
        field_object_scene(static_cast<const FieldObject*>(loader_current_object(field_context_loader(g_field_context_ref)))));
    s32 index = lib_find_entry_index(scene, target);

    if (index == -1)
    {
        return;
    }

    s32 count = lib_get_entry_child_count(scene, index);

    for (s32 i = 0; i < count; i++)
    {
        set_base_color_factor(lib_get_entry_child(scene, index, i), color_factor);
    }
}
#pragma pop

/**
 * @brief Set the base colour factor of the actor's models while the current field object is loaded.
 * @param object Actor.
 * @param color_factor Colour factor to set.
 */
static inline void apply_color_factor(FieldNamedActor* object, const void* color_factor)
{
    FieldObject* current = g_field_context_ref->context->loader->current_object;

    if (object->transform != 0 && current != 0 && current->scene != 0)
    {
        object->set_base_color_factor(object->transform, color_factor);
    }
}

// TODO: keeps the call to set_base_color_factor, which would otherwise be inlined here.
#pragma push
#pragma inline_depth(1)
/**
 * @brief Set the base colour factor of the actor's models while the current field object is loaded.
 * @param color_factor Colour factor to set.
 */
void FieldNamedActor::set_models_color_factor(const void* color_factor)
{
    apply_color_factor(this, color_factor);
}
#pragma pop

void wake_body(void* object);

/** @brief When it wakes neighbours, wake the linked actors instead, or run the base handler when it has none. */
void FieldNamedActor::wake_nearby_bodies()
{
    if (wakes_neighbours)
    {
        bool found = false;

        for (s32 i = 0; i < NAMED_ACTOR_LINK_COUNT; i++)
        {
            if (linked_actors[i] != 0)
            {
                found = true;
                wake_body(linked_actors[i]);
            }
        }

        if (!found)
        {
            FieldRigidBody::wake_nearby_bodies();
        }
    }
}

/**
 * @brief Finish breaking: unless it fades, start the break effect at the actor; a NAMED_ACTOR_DROPS_ITEM actor
 *        also drops an item while the item counter is on and has items left.
 */
void FieldNamedActor::finish_breaking()
{
    if (!(settings & NAMED_ACTOR_FADE_ON_BREAK))
    {
        FieldActorBurstEffect* effect = new FieldActorBurstEffect;

        effect->centre = *get_position();
        effect->radius = 0.25f * shape_root->bounding_sphere.w;
        g_field_context_ref->context->effects->append_node(effect, -1);
    }

    FieldDisplayScript* script = g_field_context_ref->context->script;

    if ((settings & NAMED_ACTOR_DROPS_ITEM) && test_script_flag(script, FIELD_FLAG_PROMPT_COUNTER))
    {
        FieldRuntimeValues* section =
            (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES);

        if (section->fixed.item_drops_left > 0 &&
            g_field_context_ref->context->item_panel->spawn_item_drop(get_position()))
        {
            section->fixed.item_drops_left--;

            if (g_action_prompt != 0)
            {
                g_action_prompt->show_counter(section->fixed.item_drops_left);
            }
        }
    }
}

/**
 * @brief Give the actor a break flag: break it at once when the flag is already set, otherwise put it back intact.
 * @param object Named actor.
 * @param break_flag Runtime flag recording the break, -1 for none, or -2 to keep the current one.
 */
void set_break_flag(void* object, s32 break_flag)
{
    FieldNamedActor* actor = static_cast<FieldNamedActor*>(object);

    if (break_flag != -2)
    {
        actor->break_flag = break_flag;
    }

    if (actor->break_flag != -1)
    {
        if (test_script_flag(g_field_context_ref->context->script, actor->break_flag))
        {
            break_named_actor(actor, BREAK_AT_ONCE);
        }
        else
        {
            actor->break_stage = NAMED_ACTOR_INTACT;
            actor->break_timer = 0.0f;
            actor->start_color_fade(0.0f, FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f), 0);
        }

        actor->settings |= NAMED_ACTOR_HAS_BREAK_FLAG;
    }
    else
    {
        actor->settings &= ~NAMED_ACTOR_HAS_BREAK_FLAG;
    }
}

/**
 * @brief Hide or restore draw flag 1 on a model entry and its children.
 * @param target Scene entry handle to start from.
 * @param restore Nonzero restores the flag saved in state bit 5; zero saves the first model's flag and clears it.
 * @param saved Whether the flag was saved already.
 */
void FieldNamedActor::set_model_hidden(void* target, s32 restore, bool saved)
{
    LibTransformOwner* object = static_cast<LibTransformOwner*>(target);

    if (object->type_id == LIB_MODEL_TYPE)
    {
        if (restore != 0)
        {
            if (saved_model_flag)
            {
                object->draw_flags |= 2;
            }
        }
        else
        {
            if (!saved)
            {
                if (object->draw_flags & 2)
                {
                    saved_model_flag = 1;
                }
                else
                {
                    saved_model_flag = 0;
                }

                saved = true;
            }

            object->draw_flags &= ~2;
        }
    }

    LibScene* scene = static_cast<LibScene*>(g_field_context_ref->context->loader->current_object->scene);
    s32 index = lib_find_entry_index(scene, target);

    if (index == -1)
    {
        return;
    }

    s32 count = lib_get_entry_child_count(scene, index);

    for (s32 i = 0; i < count; i++)
    {
        set_model_hidden(lib_get_entry_child(scene, index, i), restore, saved);
    }
}

/** @brief Start a fresh lighting task that turns the lighting off. */
void FieldNamedActor::turn_lighting_off()
{
    if (lighting_task != 0)
    {
        lighting_task->cancelled = 1;
    }

    lighting_task = new FieldLightingTask;
    lighting_task->attach(this, 0, transform, &saved_mesh_flag);
    g_update_list->append_node(lighting_task, -1);
    lighting_on = 0;

    if (g_shared_camera_image != 0)
    {
        g_shared_camera_image->release_reference();
    }
}

/** @brief Unless the actor fades when it breaks, start a fresh lighting task that turns the lighting on. */
void FieldNamedActor::turn_lighting_on()
{
    if (settings & NAMED_ACTOR_FADE_ON_BREAK)
    {
        return;
    }

    if (lighting_task != 0)
    {
        lighting_task->cancelled = 1;
    }

    lighting_task = new FieldLightingTask;
    lighting_task->attach(this, 1, transform, &saved_mesh_flag);
    g_update_list->append_node(lighting_task, -1);
    lighting_on = 1;

    if (g_shared_camera_image != 0)
    {
        g_shared_camera_image->acquire_image_reference();
    }
}

/** @brief Run the actor's wake script, when it has one. */
void FieldNamedActor::run_wake_script()
{
    if (wake_script != 0)
    {
        g_field_context_ref->context->script
            ->select_packet(wake_script, OBJECT_SCRIPT_PACKET(object_id, SCRIPT_PACKET_EVENT));
    }
}

/**
 * @brief Start grey particle cells where the actor entered the water, when the particle effect exists.
 * @param position Point the actor entered the water.
 * @param level Strength of the cells.
 */
void FieldNamedActor::on_water_entry(const FieldVec4A* position, float level)
{
    if (g_falling_dust_effect != 0)
    {
        static_cast<FieldParticleEffect*>(g_falling_dust_effect)->claim_grey_cells(reinterpret_cast<const LibVector4*>(position), 1, level);
    }
}

/**
 * @brief Burst sparks, then play a sound placed at the point unless one with that ID is already playing.
 * @param position Impact point.
 * @param impulse Impact impulse; its length picks the sound and volume.
 * @param sound_id Sound ID.
 */
void FieldNamedActor::on_splash(const FieldVec4A* position, const FieldVec4A* impulse, u32 sound_id)
{
    if (g_spark_effect != 0)
    {
        g_spark_effect->burst(position, impulse);
    }

    if (find_sound_by_id(g_field_context_ref->context->sounds, sound_id) != 0)
    {
        return;
    }

    FieldPlacedSound* sound = new (552, g_block_character_cpp_name) FieldPlacedSound;

    if (sound != 0)
    {
        FieldVec4A length;
        u32 number;
        s32 volume;

        vu0_length_xyz(&length, impulse);
        s32 level = (s32)length.x * 4;

        if (level < 10)
        {
            number = 0xD4;
            volume = level * 6;
        }
        else
        {
            level -= 10;
            volume = level * 12;
            number = 0xC2;

            if (volume > 0x7F)
            {
                volume = 0x7F;
            }
        }

        sound->place_sound(sound_id, position, number, volume, 0, 0);
        g_field_context_ref->context->sounds->append_node(sound, -1);
    }
}

/**
 * @brief Out of the water, shake the camera for a hard enough impact, then run the base handler.
 * @param position Impact point, passed to the base handler.
 * @param impulse Impact impulse.
 */
void FieldNamedActor::on_impact(const FieldVec4A* position, const FieldVec4A* impulse)
{
    if (!in_water)
    {
        FieldVec4A length;

        vu0_length_xyz(&length, impulse);

        if (!(length.x < 300000.0f))
        {
            float strength = 3.3333333e-6f * length.x;

            if (!(strength <= 5.0f))
            {
                strength = 5.0f;
            }

            start_camera_shake(g_field_context_ref->context->script, strength, 12.0f, 5.0f, 1.5f);
        }

        FieldNamedActorBase::on_impact(position, impulse);
    }
}

/**
 * @brief Fade the actor's colour from its current one.
 * @param duration Fade time.
 * @param target_color Colour the fade ends at.
 * @param end_blend_mode Blend mode set when the fade ends, or -1 to keep the current one.
 */
void FieldNamedActor::start_color_fade_copy(float duration, const FieldVec4A& target_color, s32 end_blend_mode)
{
    start_color_fade(duration, target_color, end_blend_mode);
}

/**
 * @brief Run the base unload, then clear the breaking bit and unk58c and detach the lighting task.
 * @param value Release mode; the release ring passes zero.
 */
void FieldNamedActor::unload(s32 value)
{
    FieldRigidBody::unload(value);
    breaking = 0;
    unk58c = 0;

    if (lighting_task != 0)
    {
        lib_object_detach_owner(lighting_task);
    }
}

/**
 * @brief Start the break fade: a bright flash with the break sound, or for NAMED_ACTOR_FADE_ON_BREAK a fade out.
 * @param duration Fade time.
 */
void FieldNamedActor::start_break_fade(float duration)
{
    if (!(settings & NAMED_ACTOR_FADE_ON_BREAK))
    {
        apply_blend_mode(1);
        start_color_fade(duration, FieldVec4A(4.0f, 4.0f, 4.0f, 4.0f), -1);

        FieldPlacedSound* sound = new (484, g_block_character_cpp_name) FieldPlacedSound;

        if (sound != 0)
        {
            sound->place_sound(-1, get_position(), 0x220, 0x7F, ((g_random_seed = 1664525L * g_random_seed + 1013904223L) & 0x7FF) - 0x400, 0);
            g_field_context_ref->context->sounds->append_node(sound, -1);
        }
    }
    else
    {
        apply_blend_mode(2);
        start_color_fade(duration, FieldVec4A(1.0f, 1.0f, 1.0f, 0.0f), -1);
    }
}

static const float BROKEN_ACTOR_LIFT = 100000.0f;

/**
 * @brief Break the actor: at once, lifting it away, or by starting the 40-frame break fade unless it is already
 *        breaking.
 * @param object Named actor.
 * @param flags BREAK_AT_ONCE to skip the fade, or zero.
 */
void break_named_actor(FieldRigidBody* object, u32 flags)
{
    FieldNamedActor* actor = static_cast<FieldNamedActor*>(object);

    if (flags & BREAK_AT_ONCE)
    {
        actor->break_stage = NAMED_ACTOR_BROKEN;
        actor->break_timer = 0.0f;
        actor->lifetime = 0.0f;
        actor->start_color_fade(0.0f, FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f), -1);
        actor->position.y += BROKEN_ACTOR_LIFT;
    }
    else
    {
        if (actor->breaking || actor->broken)
        {
            return;
        }

        actor->break_stage = NAMED_ACTOR_EXPIRING;
        actor->break_timer = 40.0f;
        actor->start_break_fade(40.0f);
        actor->turn_lighting_on();
    }

    actor->lifetime = 0.0f;
    actor->breaking = 1;
    actor->broken = 1;
    actor->apply_blend_mode(1);

    FieldShapeDescriptor* pair = actor->shape_root;

    if (pair != 0)
    {
        pair->shape_masks[0] = 0;
        pair->shape_masks[1] = 0;
    }
}

/**
 * @brief Restore the shape masks the actor saved from its root shape, when it has one.
 * @param target Root shape.
 * @param first First mask.
 * @param second Second mask.
 */
static inline void set_shape_masks(FieldShapeDescriptor* target, s8 first, s8 second)
{
    if (target != 0)
    {
        target->shape_masks[0] = first;
        target->shape_masks[1] = second;
    }
}

/**
 * @brief Restore the shape masks the actor saved from its root shape, when it has one.
 * @param owner Actor; unused.
 * @param target Root shape.
 * @param first First mask.
 * @param second Second mask.
 */
void restore_shape_masks(void* owner, FieldShapeDescriptor* target, s8 first, s8 second)
{
    set_shape_masks(target, first, second);
}

/**
 * @brief Start breaking the actor: flash it, record the break after 20 frames and lift it away after 40.
 */
void FieldNamedActor::start_breaking()
{
    breaking = 1;
    broken = 1;
    break_stage = NAMED_ACTOR_BREAKING;
    break_timer = 40.0f;

    FieldShapeDescriptor* pair = shape_root;

    if (pair != 0)
    {
        pair->shape_masks[0] = 0;
        pair->shape_masks[1] = 0;
    }

    turn_lighting_on();
    start_break_fade(70.0f);
}

/** @brief When active, run the base motion update, or while breaking, cancel the displacement. */
void FieldNamedActor::step_motion()
{
    if (is_active())
    {
        u8 flags = breaking | broken;

        if (flags == 0)
        {
            FieldRigidBody::step_motion();
        }
        else
        {
            reinterpret_cast<FieldVec4B&>(correction) =
                FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f) - reinterpret_cast<const FieldVec4B&>(displacement);
        }
    }
}

/**
 * @brief Report whether the body has a transform and shapes and isn't hidden.
 * @return True when active.
 */
bool FieldRigidBody::is_active()
{
    if (!transform || !shape_root || is_hidden)
    {
        return 0;
    }

    return 1;
}

/**
 * @brief Count down the break timer and, once it runs out, mark the actor broken, wake its neighbours, turn the
 *        lighting off and lift it out of sight.
 * @param actor Actor to update.
 */
static inline void count_down_drop(FieldNamedActor* actor)
{
    if ((actor->break_timer -= g_frame_ticks) <= 0.0f)
    {
        actor->break_stage = NAMED_ACTOR_BROKEN;
        actor->wake_nearby_bodies();
        actor->turn_lighting_off();
        actor->position.y += BROKEN_ACTOR_LIFT;
        actor->finish_breaking();
    }
}

/**
 * @brief Set or clear one packed runtime flag.
 * @param values Runtime values holding the flags.
 * @param index Flag index.
 * @param value New flag state; any nonzero value sets it.
 */
static inline void set_packed_flag(FieldRuntimeValues* values, s32 index, u32 value)
{
    values->flags[index / 8] = (values->flags[index / 8] & ~(1 << (index % 8))) | ((value != 0) << (index % 8));
}

/**
 * @brief Record the break: set the actor's break flag, if it has one, and run its break script.
 * @param actor Actor that broke.
 */
static inline void set_flag_and_notify(FieldNamedActor* actor)
{
    if (actor->break_flag != -1)
    {
        FieldRuntimeValues* values =
            (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES);
        set_packed_flag(values, actor->break_flag, 1);
    }

    if (actor->break_script != 0)
    {
        g_field_context_ref->context->script
            ->select_packet(actor->break_script, OBJECT_SCRIPT_PACKET(actor->object_id, SCRIPT_PACKET_EVENT));
    }
}

/**
 * @brief Run the base update, then wake the actor once its linked actors are broken, blink it while it is picked,
 *        step its break and lifetime timers and colour fade, and refresh its model flags once it is awake.
 */
void FieldNamedActor::update()
{
    FieldObject::update();

    if (is_active())
    {
        u8 flags = this->breaking | broken;

        if (flags == 0)
        {
            FieldNamedActorBase::update();
        }
        else
        {
            reinterpret_cast<FieldUpdateList*>(&commands)->update_nodes();
        }

        blink_time += g_frame_ticks;

        if (held_by_linked_actors && held && !this->breaking && !broken)
        {
            bool all_broken = true;

            for (s32 i = 0; i < NAMED_ACTOR_LINK_COUNT; i++)
            {
                FieldNamedActor* other = static_cast<FieldNamedActor*>(linked_actors[i]);

                if (other && (other->asleep || other->held))
                {
                    u8 other_flags = other->breaking | other->broken;

                    if (other_flags == 0)
                    {
                        all_broken = false;
                        break;
                    }
                }
            }

            if (all_broken)
            {
                set_asleep(0);
                held = 0;
            }
        }

        if (blinking)
        {
            u8 breaking = this->breaking | broken;

            if (breaking)
            {
                blinking = 0;
            }
            else
            {
                const float blink = (s32)blink_time % 32 > 16 ? 1.0f : 0.5f;
                FieldVec4B color = FieldVec4B(1.0f, 1.0f, 1.0f, 1.0f) * blink + FieldVec4B(1.0f, 1.0f, 1.0f, 1.0f);
                set_models_color_factor(&color);
            }
        }

        switch (break_stage)
        {
        case NAMED_ACTOR_BREAKING:
            if ((break_timer -= g_frame_ticks) <= 20.0f)
            {
                break_stage = NAMED_ACTOR_BREAK_RECORDED;
                set_flag_and_notify(this);
            }

            break;
        case NAMED_ACTOR_BREAK_RECORDED:
            count_down_drop(this);
            break;
        }

        if (lifetime > 0.0f)
        {
            if (lifetime_running)
            {
                if ((lifetime -= g_frame_ticks) <= 0.0f)
                {
                    break_named_actor(this, 0);
                    set_flag_and_notify(this);
                }
            }
            else if (!asleep)
            {
                lifetime_running = 1;
            }
        }

        switch (break_stage)
        {
        case NAMED_ACTOR_EXPIRING:
            count_down_drop(this);
            break;
        }

        if (fading)
        {
            fade_time += g_frame_ticks;

            if (fade_time >= fade_duration)
            {
                fading = 0;
                reinterpret_cast<FieldVec4B&>(color) = fade_target_color;

                if (fade_end_blend_mode != -1)
                {
                    blend_mode = fade_end_blend_mode;
                }
            }
            else
            {
                float t = fade_time / fade_duration;
                reinterpret_cast<FieldVec4B&>(color) = fade_start_color + (reinterpret_cast<const FieldVec4B&>(fade_target_color) - fade_start_color) * t;
                color.w = fade_start_color.w + (fade_target_color.w - fade_start_color.w) * (fade_time / fade_duration);
            }
        }

        LibBlendTarget* model = static_cast<LibBlendTarget*>(find_first_model_node(this, transform));

        if (model)
        {
            FieldVec4A* scale = &model->unk570;

            if (scale->x != color.x || scale->y != color.y || scale->z != color.z || scale->w != color.w)
            {
                apply_blend_mode(BLEND_MODE_KEEP);
            }
        }

        if (!asleep && !model_flag_cleared)
        {
            set_model_hidden(transform, 0, false);
            model_flag_cleared = 1;
        }

        if (!asleep && !awake_draw_flag)
        {
            awake_draw_flag = 1;
            set_model_draw_flag(transform);
        }
    }
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma optimization_level 4
#pragma inline_depth(2)
/**
 * @brief Find the first scene model node at or below a node, depth first.
 * @param object Unused; passed down the search.
 * @param node Node to start from.
 * @return The node found, or null.
 */
inline void* find_first_model_node(void* object, void* node)
{
    if (scene_node_type(static_cast<const LibTransformOwner*>(node)) == LIB_MODEL_TYPE)
    {
        return node;
    }

    LibScene* scene = static_cast<LibScene*>(
        field_object_scene(static_cast<const FieldObject*>(loader_current_object(field_context_loader(g_field_context_ref)))));
    s32 index = lib_find_entry_index(scene, node);
    s32 count = lib_get_entry_child_count(scene, index);

    for (s32 i = 0; i < count; i++)
    {
        void* found = find_first_model_node(object, lib_get_entry_child(scene, index, i));

        if (found)
        {
            return found;
        }
    }

    return 0;
}
#pragma pop

/**
 * @brief Give every model in a scene entry tree the actor's blend mode and colour; the SBLOCK, SHADOW and PBDEL
 *        models get the inverse colour.
 * @param target Scene entry handle to start from.
 */
void FieldNamedActor::apply_model_colors(void* target)
{
    char name[32];
    LibScene* scene = static_cast<LibScene*>(g_field_context_ref->context->loader->current_object->scene);

    LibColorModel* model = static_cast<LibColorModel*>(target);

    if (model->type_id == LIB_MODEL_TYPE || LIB_IS_MODEL_TYPE(model->type_id))
    {
        model->set_blend_mode(blend_mode);
        lib_copy_entry_name(scene, lib_find_entry_index(scene, model), name);

        if (strncmp(name, g_sblock_name_prefix, 6) == 0 || strncmp(name, g_shadow_name_prefix, 6) == 0 || strncmp(name, g_pbdel_name_prefix, 5) == 0)
        {
            const FieldVec4A& inverse = FieldVec4A(1.0f / color.x, 1.0f / color.y, 1.0f / color.z, 1.0f / color.w);

            copy_vector(&model->color_modulation, reinterpret_cast<const LibVector4*>(&inverse));
            vu0_multiply_xyzw(&model->combined_color_factor, &model->base_color_factor, &model->color_modulation);
        }
        else
        {
            copy_vector(&model->color_modulation, reinterpret_cast<const LibVector4*>(&color));
            vu0_multiply_xyzw(&model->combined_color_factor, &model->base_color_factor, &model->color_modulation);
        }
    }

    s32 index = lib_find_entry_index(scene, target);
    s32 count = lib_get_entry_child_count(scene, index);

    for (s32 i = 0; i < count; i++)
    {
        apply_model_colors(lib_get_entry_child(scene, index, i));
    }
}

/**
 * @brief Store a new blend mode and apply it down the model tree.
 * @param mode Blend mode, or BLEND_MODE_KEEP to keep the current one.
 */
void FieldNamedActor::apply_blend_mode(s32 mode)
{
    if (mode != BLEND_MODE_KEEP)
    {
        blend_mode = mode;
    }

    if (transform != 0)
    {
        apply_model_colors(transform);
    }
}

/**
 * @brief Run reset_to_initial_pose, keeping the actor broken only when asked and its break flag is set.
 * @param keep_broken Bit 0 keeps a recorded break.
 */
void FieldNamedActor::reset_keeping_break(u8 keep_broken)
{
    u32 flags = settings;

    settings = flags & ~NAMED_ACTOR_HAS_BREAK_FLAG;

    if ((keep_broken & 1) && break_flag != -1 && test_script_flag(g_field_context_ref->context->script, break_flag))
    {
        settings = flags;
    }

    reset_to_initial_pose(1);
    settings = flags;
}

/**
 * @brief Put the actor back as it started: pose, settings, colour, shape bytes, lighting and model flags. An actor
 *        with a break flag is only lifted away again when that flag is set.
 * @param clear_commands Nonzero first clears the command list.
 */
void FieldNamedActor::reset_to_initial_pose(s32 clear_commands)
{
    if (clear_commands)
    {
        reinterpret_cast<FieldUpdateList*>(&commands)->release_nodes();
    }

    if (settings & NAMED_ACTOR_HAS_BREAK_FLAG)
    {
        if (break_flag != -1 && test_script_flag(g_field_context_ref->context->script, break_flag))
        {
            break_named_actor(this, BREAK_AT_ONCE);
        }

        return;
    }

    FieldRigidBody::reset_to_initial_pose(1);
    lifetime = initial_lifetime;

    if (settings & NAMED_ACTOR_NO_NEIGHBOUR_WAKE)
    {
        wakes_neighbours = 0;
    }

    if (settings & NAMED_ACTOR_START_AWAKE)
    {
        asleep = 0;
    }

    if (settings & NAMED_ACTOR_SETTING_4)
    {
        grouped = 1;
    }

    if (settings & NAMED_ACTOR_START_HELD)
    {
        held = 1;
    }

    start_color_fade(0.0f, FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f), 0);
    set_models_color_factor(&FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f));
    set_shape_masks(shape_root, saved_shape_mask_0, saved_shape_mask_1);

    if (lighting_on)
    {
        if (lighting_task != 0)
        {
            lighting_task->cancelled = 1;
        }

        lighting_task = new FieldLightingTask;
        lighting_task->attach(this, 0, transform, &saved_mesh_flag);
        g_update_list->append_node(lighting_task, -1);
        lighting_on = 0;
    }

    awake_draw_flag = 0;
    set_model_draw_flag(transform);
    transform->update_transform_matrix();
    lib_transform_vector(transform_matrix, &local_centre, get_position());
    model_flag_cleared = 0;
    set_model_hidden(transform, 1, false);
}

/**
 * @brief Take the transform owner's position and rotation until the initial pose is saved; run the base handler,
 * add the shapes to the current object's shape channel, then save the initial pose once.
 * @param transform_owner Transform owner.
 * @param root Root shape owner.
 * @param shape_data Shape data.
 * @param body_friction Friction other bodies meet against this one.
 */
void FieldNamedActor::bind_source(void* transform_owner, void* root, void* shape_data, float body_friction)
{
    if (!initial_pose_saved)
    {
        position = static_cast<FieldObject*>(transform_owner)->position;
        rotation = static_cast<FieldObject*>(transform_owner)->rotation;
    }

    FieldRigidBody::bind_source(transform_owner, root, shape_data, body_friction);
    reinterpret_cast<FieldMapShapeChannel*>(static_cast<FieldActor*>(g_field_context_ref->context->loader->current_object)->shape_channel)
        ->add_transform_attachment(shape_root);

    if (!initial_pose_saved)
    {
        initial_position = position;
        initial_rotation = rotation;
        initial_pose_saved = 1;
    }
}

/**
 * @brief Return the field context's current map object.
 * @return The current map object.
 */
static inline FieldMapObject* current_map_object()
{
    return static_cast<FieldMapObject*>(g_field_context_ref->context->loader->current_object);
}

/**
 * @brief While the current field object is fading in, bind the named scene entry, reset the colour fade and run the
 * base handler; a broken actor is lifted away again.
 * @return False when there is no current object or it is not fading in.
 */
bool FieldNamedActor::reload()
{
    FieldMapObject* current = current_map_object();

    if (current == 0)
    {
        return false;
    }

    if (!(current->activation_delay < 0.0f))
    {
        return false;
    }

    LibOrientedTransform* entry =
        static_cast<LibOrientedTransform*>(lib_find_named_entry(current->scene, name));
    FieldShapeDescriptor* record = find_name_record(reinterpret_cast<FieldShapeAttributes**>(current->shape_channel));

    if (entry == 0 || record == 0)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NAMED_PIECE_NOT_FOUND, 0, 0);
        return true;
    }

    bind_source(entry, record, *reinterpret_cast<void**>(current->shape_channel), friction);
    apply_blend_mode(BLEND_MODE_KEEP);
    start_color_fade(0.0f, color, -1);
    FieldRigidBody::reload();
    set_model_draw_flag(transform);

    if (broken)
    {
        position.y += BROKEN_ACTOR_LIFT;

        FieldShapeDescriptor* pair = shape_root;

        if (pair != 0)
        {
            pair->shape_masks[0] = 0;
            pair->shape_masks[1] = 0;
        }
    }

    if (lighting_task != 0)
    {
        lighting_task->root = transform;
        g_update_list->append_node(lighting_task, -1);
    }

    return true;
}

/**
 * @brief Find the named transform in the current field object's entries.
 * @param current Current field object.
 * @param name Entry name.
 * @return The transform, or null.
 */
static inline LibOrientedTransform* find_named_transform(FieldMapObject* current, const char* name)
{
    return static_cast<LibOrientedTransform*>(lib_find_named_entry(current->scene, name));
}

/**
 * @brief Bind the actor to the current object's scene entry with the given name, taking its pose, and store
 *        its settings.
 * @param name Scene entry name.
 * @param body_friction Friction other bodies meet against this one.
 * @param settings NAMED_ACTOR_ bits; NAMED_ACTOR_DROPS_ITEM is added when the current object asks for it.
 * @param lifetime Time the actor lasts once it first moves, or negative for no limit.
 * @return One when found, zero otherwise.
 */
s32 FieldNamedActor::bind_scene_entry(const char* name, float body_friction, u32 settings, float lifetime)
{
    strncpy(this->name, name, 0x10);
    this->name[16] = 0;
    FieldMapObject* current = current_map_object();
    LibOrientedTransform* entry = find_named_transform(current, this->name);
    FieldShapeDescriptor* record = find_name_record(reinterpret_cast<FieldShapeAttributes**>(current->shape_channel));

    if (entry == 0 || record == 0)
    {
        debug_warn_named(g_field_context_ref->context->debug_state, FIELD_WARNING_NAMED_PIECE_NOT_FOUND, name);
        return 0;
    }

    position = reinterpret_cast<const FieldVec4A&>(entry->translation);
    rotation = reinterpret_cast<const FieldVec4A&>(entry->orientation);
    scale = reinterpret_cast<const FieldVec4A&>(entry->scale);
    bind_source(entry, record, *reinterpret_cast<void**>(current_map_object()->shape_channel), body_friction);
    initial_lifetime = lifetime;
    this->lifetime = lifetime;
    settings |= (current->map_flags & MAP_FLAG_NAMED_ACTORS_DROP_ITEMS) ? NAMED_ACTOR_DROPS_ITEM : 0;
    apply_settings(settings);
    saved_shape_mask_0 = shape_root->shape_masks[0];
    saved_shape_mask_1 = shape_root->shape_masks[1];
    return 1;
}

/**
 * @brief Get the actor's bounding sphere in world space.
 * @return Sphere centre, with the radius in w.
 */
FieldVec4B FieldNamedActor::world_bounding_sphere()
{
    if (!this->transform->matrix_ready)
    {
        this->transform->update_transform_matrix();
    }

    LibTransform* transform = this->transform;
    FieldVec4B sphere;
    sphere.x = transform->base_transform.m[0][3];
    sphere.y = transform->base_transform.m[1][3];
    sphere.z = transform->base_transform.m[2][3];
    sphere.w = 1.0f;
    sphere += shape_root->bounding_sphere;
    sphere.w = shape_root->bounding_sphere.w;
    return sphere;
}

/** @brief Start intact with no settings, scripts, break flag, lighting task or linked actors, and no lifetime limit. */
FieldNamedActor::FieldNamedActor()
{
    stop_motion();
    lifetime = -1.0f;
    settings = 0;
    break_script = 0;
    wake_script = 0;
    unk58c = 0;
    saved_mesh_flag = 0;
    lighting_on = 0;
    saved_model_flag = 0;
    model_flag_cleared = 0;
    held_by_linked_actors = 0;
    awake_draw_flag = 0;
    initial_pose_saved = 0;
    break_flag = -1;
    lighting_task = 0;
    memset(linked_actors, 0, sizeof(linked_actors));
    type_flags |= FIELD_TYPE_NAMED_ACTOR;
}

/** @brief Release the lighting task and give the shapes their saved masks back. */
FieldNamedActor::~FieldNamedActor()
{
    if (lighting_task != 0)
    {
        lib_object_detach_owner(lighting_task);
        lighting_task->release();
        lighting_task = 0;
    }

    if (shape_root != 0)
    {
        set_shape_masks(shape_root, saved_shape_mask_0, saved_shape_mask_1);
    }
}

/**
 * @brief Only store the hidden flag, leaving the scene alone.
 * @param enable Nonzero to show.
 * @param update Nonzero to store !enable in the hidden flag.
 */
void FieldRigidBody::set_visible(u8 enable, s32 update)
{
    if (update != 0)
    {
        is_hidden = !enable;
    }
}

/**
 * @brief Copy the new position when one is given, without snapping to the ground.
 * @param value New position, or null.
 */
void FieldRigidBody::set_position(const FieldVec4A* value)
{
    if (value != 0)
    {
        position = *value;
    }
}
