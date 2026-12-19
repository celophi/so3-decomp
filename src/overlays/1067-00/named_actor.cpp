#include "include_asm.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/light_random.h"
#include "main/entry_table.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "vu0.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/animation.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/particle_effects.h"

enum
{
    SCENE_MODEL_TYPE = 0x100
};

/** How far a broken actor is moved up, out of sight. */
static const float BROKEN_ACTOR_LIFT = 100000.0f;

/** "SBLOCK", a scene entry name prefix. */
extern const char g_sblock_name_prefix[];

/** "SHADOW", a scene entry name prefix. */
extern const char g_shadow_name_prefix[];

/** "PBDEL", the name prefix of entries whose draw flag follows the actor. */
extern const char g_pbdel_name_prefix[];

struct FieldSceneHolder
{
    u8 unk00[0x7C];
    void* scene;
};

struct FieldSceneNodeHeader
{
    u8 unk00[0x6C];
    u16 type;
};

/** Scene entry found by name, with its position, rotation and scale vectors. */
struct FieldSceneEntryPose
{
    u8 unk00[0x20];
    FieldVec4A position;
    FieldVec4A rotation;
    FieldVec4A scale;
};

/**
 * @brief Return the field context's current object.
 * @return The current object.
 */
static inline FieldActor* current_field_object()
{
    return static_cast<FieldActor*>(g_field_context_ref->context->loader->current_object);
}

void wake_body(void* object);

/** A rigid body's root shape as far as its bounding sphere. */
struct FieldShapeRootSphere
{
    u8 unk00[0x10];
    FieldVec4B sphere;
};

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

    if (scene->entries[index].unk00 == 0)
    {
        LibModelBase* model = static_cast<LibModelBase*>(target);

        lib_copy_entry_name(scene, index, name);

        if (model->type_id == SCENE_MODEL_TYPE && strncmp(name, g_sblock_name_prefix, 6) != 0 && strncmp(name, g_shadow_name_prefix, 6) != 0 &&
            strncmp(name, g_pbdel_name_prefix, 5) != 0)
        {
            if (enable)
            {
                func_004A29D0(model);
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
                func_004A2370(model);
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
    if (!g_field_context_ref->context->is_suspended && !cancelled)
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

    if (scene->entries[index].unk00 == 0)
    {
        LibTransformOwner* object = static_cast<LibTransformOwner*>(target);

        lib_copy_entry_name(scene, index, name);

        if ((object->type_id == SCENE_MODEL_TYPE || ((u32)object->type_id >> 8) == 1) && strncmp(name, g_pbdel_name_prefix, 5) == 0)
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
    }

    s32 count = lib_get_entry_child_count(scene, index);

    for (s32 i = 0; i < count; i++)
    {
        set_model_draw_flag(lib_get_entry_child(scene, index, i));
    }
}

/**
 * @brief Set the base colour factor of every model in a scene entry tree.
 * @param target Scene entry handle to start from.
 * @param color_factor Colour factor to set.
 */
void FieldNamedActorModels::set_base_color_factor(void* target, const void* color_factor)
{
    LibScene* scene = static_cast<LibScene*>(g_field_context_ref->context->loader->current_object->scene);
    s32 index = lib_find_entry_index(scene, target);

    if (index == -1)
    {
        return;
    }

    if (scene->entries[index].unk00 == 0)
    {
        LibColorModel* model = static_cast<LibColorModel*>(target);

        if (model->type_id == SCENE_MODEL_TYPE || ((u32)model->type_id >> 8) == 1)
        {
            copy_vector(&model->base_color_factor, static_cast<const LibVector4*>(color_factor));
            model->update_combined_color_factor();
        }
    }

    s32 count = lib_get_entry_child_count(scene, index);

    for (s32 i = 0; i < count; i++)
    {
        set_base_color_factor(lib_get_entry_child(scene, index, i), color_factor);
    }
}

/**
 * @brief Set the base colour factor of the actor's models while the current field object is loaded.
 * @param object Actor.
 * @param color_factor Colour factor to set.
 */
static inline void apply_color_factor(FieldNamedActorModels* object, const void* color_factor)
{
    FieldObject* current = g_field_context_ref->context->loader->current_object;

    if (object->transform != 0 && current != 0 && current->scene != 0)
    {
        object->set_base_color_factor(object->transform, color_factor);
    }
}

/**
 * @brief Set the base colour factor of the actor's models while the current field object is loaded.
 * @param color_factor Colour factor to set.
 */
void FieldNamedActorModels::set_models_color_factor(const void* color_factor)
{
    apply_color_factor(this, color_factor);
}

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
        FieldActorBurstEffect* effect = new (0) FieldActorBurstEffect;

        effect->centre = *get_position();
        effect->radius = 0.25f * static_cast<FieldShapeRootSphere*>(shape_root)->sphere.w;
        static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->append_node(effect, -1);
    }

    ResidentContextScript* script = g_field_context_ref->context->script;

    if ((settings & NAMED_ACTOR_DROPS_ITEM) && test_script_flag(script, FIELD_FLAG_PROMPT_COUNTER))
    {
        ResidentHudSection1B4* section =
            (ResidentHudSection1B4*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

        if ((s32)section->unk1b0 > 0 &&
            reinterpret_cast<FieldItemPanel*>(g_field_context_ref->context->item_panel)->spawn_item_drop(get_position()))
        {
            section->unk1b0--;

            if (D_001B6428 != 0)
            {
                reinterpret_cast<FieldCountOwner34*>(D_001B6428)->show_counter(section->unk1b0);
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
            break_named_actor(actor, 1);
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
    LibScene* scene = static_cast<LibScene*>(g_field_context_ref->context->loader->current_object->scene);
    s32 index = lib_find_entry_index(scene, target);

    if (index == -1)
    {
        return;
    }

    if (scene->entries[index].unk00 == 0)
    {
        LibTransformOwner* object = static_cast<LibTransformOwner*>(target);

        if (object->type_id == SCENE_MODEL_TYPE)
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

    if (D_001B645C != 0)
    {
        D_001B645C->release_reference();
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

    if (D_001B645C != 0)
    {
        D_001B645C->acquire_image_reference();
    }
}

/**
 * @brief Run the actor's wake script, when it has one.
 * @param object Named actor.
 */
void run_wake_script(void* object)
{
    FieldNamedActor* actor = static_cast<FieldNamedActor*>(object);

    if (actor->wake_script != 0)
    {
        reinterpret_cast<FieldScript*>(g_field_context_ref->context->script)
            ->select_packet(actor->wake_script, (actor->object_id << 16) | 0x203);
    }
}

/**
 * @brief FieldNamedActor's water entry handler: start grey particle cells at the point, when the particle effect exists.
 * @param object Actor; unused.
 * @param position Point the actor entered the water.
 * @param strength Strength of the cells.
 */
void named_actor_on_water_entry(void* object, void* position, float strength)
{
    if (g_field_class_155f30 != 0)
    {
        static_cast<FieldParticleEffect*>(g_field_class_155f30)->claim_grey_cells(static_cast<const LibVector4*>(position), 1, strength);
    }
}

/**
 * @brief Burst sparks, then play a sound placed at the point unless one with that ID is already playing.
 * @param position Impact point.
 * @param impulse Impact impulse; its length picks the pitch and volume.
 * @param sound_id Sound ID.
 */
void FieldNamedActor::on_splash(const FieldVec4A* position, const FieldVec4A* impulse, u32 sound_id)
{
    if (g_spark_effect != 0)
    {
        g_spark_effect->burst(position, impulse);
    }

    if (find_node_by_key(reinterpret_cast<FieldSoundIdList*>(g_field_context_ref->context->sounds), sound_id) != 0)
    {
        return;
    }

    FieldPlacedSound* sound = new (0) FieldPlacedSound;

    if (sound != 0)
    {
        FieldVec4A length;
        u32 pitch;
        s32 volume;

        vu0_length_xyz(&length, impulse);
        s32 level = (s32)length.x * 4;

        if (level < 10)
        {
            pitch = 0xF8;
            volume = level * 6;
        }
        else
        {
            level -= 10;
            volume = level * 12;
            pitch = 0xE2;

            if (volume > 0x7F)
            {
                volume = 0x7F;
            }
        }

        sound->place_sound(sound_id, position, pitch, volume, 0, 0);
        reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->append_node(sound, -1);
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

// TODO: Nothing calls this and its body is restart_motion's, so it may really be an out-of-line copy of that inline.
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
        apply_blend_mode((void*)1);
        start_color_fade(duration, FieldVec4A(4.0f, 4.0f, 4.0f, 4.0f), -1);

        FieldPlacedSound* sound = new (0) FieldPlacedSound;

        if (sound != 0)
        {
            sound->place_sound(-1, get_position(), 0x25A, 0x7F, ((g_random_seed = 1664525L * g_random_seed + 1013904223L) & 0x7FF) - 0x400, 0);
            reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->append_node(sound, -1);
        }
    }
    else
    {
        apply_blend_mode((void*)2);
        start_color_fade(duration, FieldVec4A(1.0f, 1.0f, 1.0f, 0.0f), -1);
    }
}

/**
 * @brief Break the actor: at once, lifting it away, or by starting the 40-frame break fade unless it is already
 *        breaking.
 * @param object Named actor.
 * @param flags Bit 0 breaks the actor at once.
 */
void break_named_actor(FieldRigidBody* object, u32 flags)
{
    FieldNamedActor* actor = static_cast<FieldNamedActor*>(object);

    if (flags & 1)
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
    actor->apply_blend_mode((void*)1);

    FieldPairAt08* pair = static_cast<FieldPairAt08*>(actor->shape_root);

    if (pair != 0)
    {
        pair->shape_mask_0 = 0;
        pair->shape_mask_1 = 0;
    }
}

/**
 * @brief Restore the two bytes the actor saved from its root shape, when it has one.
 * @param target Root shape.
 * @param first Byte for offset 8.
 * @param second Byte for offset 9.
 */
static inline void set_pair_bytes(FieldPairAt08* target, s8 first, s8 second)
{
    if (target != 0)
    {
        target->shape_mask_0 = first;
        target->shape_mask_1 = second;
    }
}

/**
 * @brief Restore the two bytes the actor saved from its root shape, when it has one.
 * @param owner Actor; unused.
 * @param target Root shape.
 * @param first Byte for offset 8.
 * @param second Byte for offset 9.
 */
void restore_shape_bytes(void* owner, FieldPairAt08* target, s8 first, s8 second)
{
    set_pair_bytes(target, first, second);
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

    FieldPairAt08* pair = static_cast<FieldPairAt08*>(shape_root);

    if (pair != 0)
    {
        pair->shape_mask_0 = 0;
        pair->shape_mask_1 = 0;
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
            (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
        set_packed_flag(values, actor->break_flag, 1);
    }

    if (actor->break_script != 0)
    {
        reinterpret_cast<FieldScript*>(g_field_context_ref->context->script)
            ->select_packet(actor->break_script, (actor->object_id << 16) | 0x203);
    }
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
                apply_color_factor(reinterpret_cast<FieldNamedActorModels*>(this), &color);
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
                apply_blend_mode((void*)-1);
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

/**
 * @brief Get a field object's scene.
 * @param object Field object.
 * @return Its scene.
 */
inline void* field_object_scene(const FieldSceneHolder* object)
{
    return object->scene;
}

/**
 * @brief Get the loader's current field object.
 * @param context Loader.
 * @return The current field object.
 */
inline void* loader_current_object(const ResidentContextLoader* context)
{
    return context->current_object;
}

/**
 * @brief Get the field context's loader.
 * @param ref Holder of the current field context.
 * @return The loader.
 */
inline ResidentContextLoader* field_context_loader(ResidentContextRef* ref)
{
    return ref->context->loader;
}

/**
 * @brief Get a scene node's type.
 * @param object Scene node.
 * @return Its type; models are SCENE_MODEL_TYPE.
 */
inline s32 scene_node_type(const FieldSceneNodeHeader* object)
{
    return object->type;
}

// TODO: The search inlines itself twice before calling itself, which only inline_depth(2) reproduces.
#pragma push
#pragma inline_depth(2)
/**
 * @brief Find the first scene model node at or below a node, depth first.
 * @param object Unused; passed down the search.
 * @param node Node to start from.
 * @return The node found, or null.
 */
inline void* find_first_model_node(void* object, void* node)
{
    if (scene_node_type(static_cast<const FieldSceneNodeHeader*>(node)) == SCENE_MODEL_TYPE)
    {
        return node;
    }

    LibScene* scene = static_cast<LibScene*>(
        field_object_scene(static_cast<const FieldSceneHolder*>(loader_current_object(field_context_loader(g_field_context_ref)))));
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
void FieldNamedActorModels::apply_model_colors(void* target)
{
    char name[32];
    FieldNamedActor* actor = reinterpret_cast<FieldNamedActor*>(this);
    LibScene* scene = static_cast<LibScene*>(g_field_context_ref->context->loader->current_object->scene);
    s32 index = lib_find_entry_index(scene, target);

    if (scene->entries[index].unk00 == 0)
    {
        LibColorModel* model = static_cast<LibColorModel*>(target);

        if (model->type_id == SCENE_MODEL_TYPE || ((u32)model->type_id >> 8) == 1)
        {
            model->set_blend_mode(blend_mode);
            lib_copy_entry_name(scene, lib_find_entry_index(scene, model), name);

            if (strncmp(name, g_sblock_name_prefix, 6) == 0 || strncmp(name, g_shadow_name_prefix, 6) == 0 || strncmp(name, g_pbdel_name_prefix, 5) == 0)
            {
                FieldVec4A inverse(1.0f / actor->color.x, 1.0f / actor->color.y, 1.0f / actor->color.z,
                                   1.0f / actor->color.w);

                copy_vector(&model->color_modulation, reinterpret_cast<const LibVector4*>(&inverse));
                model->update_combined_color_factor();
            }
            else
            {
                copy_vector(&model->color_modulation, reinterpret_cast<const LibVector4*>(&actor->color));
                model->update_combined_color_factor();
            }
        }
    }

    s32 count = lib_get_entry_child_count(scene, index);

    for (s32 i = 0; i < count; i++)
    {
        apply_model_colors(lib_get_entry_child(scene, index, i));
    }
}

/**
 * @brief FieldNamedActor's blend mode handler: store a new blend mode and apply it down the model tree.
 * @param blend_mode New blend mode, or -1 to keep the current one.
 */
void FieldNamedActorModels::apply_blend_mode(s32 blend_mode)
{
    if (blend_mode != -1)
    {
        this->blend_mode = blend_mode;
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
            break_named_actor(this, 1);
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
    apply_color_factor(reinterpret_cast<FieldNamedActorModels*>(this), &FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f));
    set_pair_bytes(static_cast<FieldPairAt08*>(shape_root), saved_shape_mask_0, saved_shape_mask_1);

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
    static_cast<LibTransformOwner*>(transform)->update_transform_matrix();
    func_00433730(*reinterpret_cast<void**>(transform_matrix), &unk44c[4], get_position());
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
        ->add_transform_attachment(static_cast<FieldShapeOwner18*>(shape_root));

    if (!initial_pose_saved)
    {
        initial_position = position;
        initial_rotation = rotation;
        initial_pose_saved = 1;
    }
}

/**
 * @brief While the current field object is fading in, bind the named scene entry, reset the colour fade and run the
 * base handler; a broken actor is lifted away again.
 * @return Zero when there is no current object or it is not fading in, otherwise one.
 */
s32 FieldNamedActor::reload()
{
    FieldActor* current = current_field_object();

    if (current == 0)
    {
        return 0;
    }

    if (!(current->activation_delay < 0.0f))
    {
        return 0;
    }

    FieldSceneEntryPose* entry =
        static_cast<FieldSceneEntryPose*>(lib_find_named_entry(static_cast<LibEntryManager*>(current->scene), name));
    FieldShapeTreeRecord* record = find_name_record(reinterpret_cast<FieldNameGroup24BE00**>(current->shape_channel));

    if (entry == 0 || record == 0)
    {
        return 1;
    }

    bind_source(entry, record, *reinterpret_cast<void**>(current->shape_channel), friction);
    apply_blend_mode((void*)-1);
    start_color_fade(0.0f, color, -1);
    FieldRigidBody::reload();
    set_model_draw_flag(transform);

    if (broken)
    {
        position.y += BROKEN_ACTOR_LIFT;

        FieldPairAt08* pair = static_cast<FieldPairAt08*>(shape_root);

        if (pair != 0)
        {
            pair->shape_mask_0 = 0;
            pair->shape_mask_1 = 0;
        }
    }

    if (lighting_task != 0)
    {
        lighting_task->root = transform;
        g_update_list->append_node(lighting_task, -1);
    }

    return 1;
}

/** Word at offset 0x1E0 of the current field object, whose bit 7 makes its named actors drop items. */
struct FieldObjectFlags1E0
{
    u8 unk00[0x1E0];
    u32 flags;
};

/**
 * @brief Find the named transform in the current field object's entries.
 * @param current Current field object.
 * @param name Entry name.
 * @return The transform, or null.
 */
static inline FieldSceneEntryPose* find_named_transform(FieldActor* current, const char* name)
{
    return static_cast<FieldSceneEntryPose*>(lib_find_named_entry(static_cast<LibEntryManager*>(current->scene), name));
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
    strncpy_guess(this->name, name, 0x10);
    this->name[16] = 0;
    FieldActor* current = current_field_object();
    FieldSceneEntryPose* entry = find_named_transform(current, this->name);
    FieldShapeTreeRecord* record = find_name_record(reinterpret_cast<FieldNameGroup24BE00**>(current->shape_channel));

    if (entry == 0 || record == 0)
    {
        return 0;
    }

    position = entry->position;
    rotation = entry->rotation;
    scale = entry->scale;
    bind_source(entry, record, *reinterpret_cast<void**>(current_field_object()->shape_channel), body_friction);
    initial_lifetime = lifetime;
    this->lifetime = lifetime;
    settings |= (reinterpret_cast<FieldObjectFlags1E0*>(current)->flags & 0x80) ? NAMED_ACTOR_DROPS_ITEM : 0;
    reinterpret_cast<FieldNamedActorSettingsView*>(this)->apply_settings(settings);
    saved_shape_mask_0 = static_cast<FieldShapeTreeRecord*>(shape_root)->shape_mask_0;
    saved_shape_mask_1 = static_cast<FieldShapeTreeRecord*>(shape_root)->shape_mask_1;
    return 1;
}

/**
 * @brief Get the actor's bounding sphere in world space.
 * @return Sphere centre, with the radius in w.
 */
FieldVec4B FieldNamedActor::world_bounding_sphere()
{
    if (!static_cast<LibTransform*>(this->transform)->matrix_ready)
    {
        static_cast<LibTransform*>(this->transform)->update_transform_matrix();
    }

    LibTransform* transform = static_cast<LibTransform*>(this->transform);
    FieldVec4B sphere;
    sphere.x = transform->base_transform.m[0][3];
    sphere.y = transform->base_transform.m[1][3];
    sphere.z = transform->base_transform.m[2][3];
    sphere.w = 1.0f;
    sphere += static_cast<FieldShapeRootSphere*>(shape_root)->sphere;
    sphere.w = static_cast<FieldShapeRootSphere*>(shape_root)->sphere.w;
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
    memset_guess(linked_actors, 0, sizeof(linked_actors));
    type_flags |= FIELD_TYPE_NAMED_ACTOR;
}

FieldNamedActorBase::~FieldNamedActorBase()
{
}

/** @brief Run the base handler, then clear the break, blink and fade state. */
void FieldNamedActor::stop_motion()
{
    FieldRigidBody::stop_motion();
    breaking = 0;
    broken = 0;
    fading = 0;
    blinking = 0;
    lifetime_running = 0;
    break_stage = NAMED_ACTOR_INTACT;
    blink_time = 0;
}

/** @brief Run the base handler unless the actor is breaking or broken. */
void FieldNamedActor::resolve_collisions()
{
    u8 flags = breaking | broken;

    if (flags == 0)
    {
        FieldRigidBody::resolve_collisions();
    }
}

/** @brief Run the base handler unless the actor is breaking or broken. */
void FieldNamedActor::step_physics()
{
    u8 flags = breaking | broken;

    if (flags == 0)
    {
        FieldRigidBody::step_physics();
    }
}
