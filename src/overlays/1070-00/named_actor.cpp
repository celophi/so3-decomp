#include "include_asm.h"
#include "vu0.h"
#include "overlays/1070-00/text_00202FB0.h"
#include "overlays/1070-00/text_00284BF0.h"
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
#include "overlays/1067-00/attached_actor.h"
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

void func_0020E850(void* receiver, void* child);

extern void* D_001B64E4;

void func_00265A70(void* owner, void* value, s32 enabled);

/** Partial receiver with a child pointer at 0x80 and word at 0x88. */
struct FieldOptionalChild80
{
    u8 unk00[0x80];
    void* unk80;
    u32 unk84;
    s32 unk88;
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/named_actor", func_0020C490);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/named_actor", func_0020C760);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/named_actor", func_0020C7F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/named_actor", func_0020C930);

void* func_0020CBC0(const FieldContext08Target* object)
{
    return object->unk7c;
}

FieldContext08Target* func_0020CBD0(const FieldContext08* object)
{
    return object->unkdc;
}

FieldContext08* func_0020CBE0(const FieldContextRef* ref)
{
    return ref->context->unk08;
}

void func_0020CBF0(FieldVectorProduct560* object, const unsigned __int128* source)
{
    object->unk560 = *source;
    vu0_multiply_xyzw(&object->unk580, &object->unk560, &object->unk570);
}

u16 func_0020CC20(const FieldObjectFlags* object)
{
    return object->unk6e;
}

void func_0020CC30(FieldVector* out, const FieldVector* left, const FieldVector* right)
{
    vu0_multiply_xyzw(out, left, right);
}

void func_0020CC50(unsigned __int128* out, const unsigned __int128* source)
{
    *out = *source;
}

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

/**
 * @brief Set the base colour factor of the actor's models while the current field object is loaded.
 * @param color_factor Colour factor to set.
 */
void FieldNamedActor::set_models_color_factor(const void* color_factor)
{
    apply_color_factor(this, color_factor);
}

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
            (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/named_actor", func_0020CF70);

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
            ->select_packet(wake_script, (object_id << 16) | 0x203);
    }
}

void func_0020D3E0(void* unused, void* value)
{
    if (D_001B64E4 != 0)
    {
        func_00265A70(D_001B64E4, value, 1);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/named_actor", func_0020D410);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/named_actor", func_0020D810);

static const float BROKEN_ACTOR_LIFT = 100000.0f;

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

    FieldShapeDescriptor* pair = actor->shape_root;

    if (pair != 0)
    {
        pair->shape_masks[0] = 0;
        pair->shape_masks[1] = 0;
    }
}

void func_0020DC30(void* object, FieldBytePair* pair, s8 first, s8 second)
{
    if (pair != 0)
    {
        pair->unk08 = first;
        pair->unk09 = second;
    }
}

void func_0020DC50(FieldBytePairOwner* object)
{
    object->unk590_0 = 1;
    object->unk590_1 = 1;
    object->unk58d = 4;
    object->unk570 = 40.0f;
    FieldBytePair* pair = object->unk448;

    if (pair != 0)
    {
        pair->unk08 = 0;
        pair->unk09 = 0;
    }

    func_0020D240(object);
    func_0020D810(object, 70.0f);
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
 * @brief Test two nonzero words and the cleared bit-five flag at offset 0x8C.
 * @param object Receiver to inspect.
 * @return One when both words are nonzero and the flag is clear, otherwise zero.
 */
s32 func_0020DDA0(const FieldWordFlags8C* object)
{
    if (object->unk80 == 0 || object->unk448 == 0 || object->unk8c_5 != 0)
    {
        return 0;
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/named_actor", func_0020DDF0);

/**
 * @brief Get a scene node's type.
 * @param object Scene node.
 * @return Its type; models are SCENE_MODEL_TYPE.
 */
inline s32 scene_node_type(const LibTransformOwner* object)
{
    return object->type_id;
}

enum
{
    SCENE_MODEL_TYPE = 0x100
};

/**
 * @brief Get a field object's scene.
 * @param object Field object.
 * @return Its scene.
 */
inline void* field_object_scene(const FieldObject* object)
{
    return object->scene;
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma optimization_level 4
#pragma inline_depth(2)
INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/named_actor", find_first_model_node__FPvPv);

void* find_first_model_node(void* object, void* node);
#pragma pop

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/named_actor", func_0020E850);

/** Store a non-sentinel word and update the receiver's optional child. */
void func_0020EA40(void* object, s32 value)
{
    FieldOptionalChild80* state = (FieldOptionalChild80*)object;

    if (value != -1)
    {
        state->unk88 = value;
    }

    if (state->unk80 != 0)
    {
        func_0020E850(object, state->unk80);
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/named_actor", func_0020EB10);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/named_actor", func_0020EF10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/named_actor", func_0020F180);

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
