#include "include_asm.h"
#include "overlays/1070-00/text_00223F90.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/cell_drift_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "main/object.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_random.h"
#include "main/utility.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_change.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "angle.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/scene_objects.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "clamp.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_flow_commands.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_script.h"
#include "main/input.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/pad_vibration.h"
#include "overlays/lib/character.h"
#include "main/sound.h"
#include "main/sound_set.h"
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
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1070-00/debug_build.h"

extern const char D_334BF0[];

/** Switches the player's shadow models between blended and plain strips; vtable D_152320 in main data. */
class FieldPlayerShadowStripSetup : public FieldListObject
{
public:
    FieldPlayerShadowStripSetup()
    {
        pending = 0;
        count = 0;

        for (s32 i = 0; i < 4; i++)
        {
            models[i] = 0;
        }
    }

    virtual ~FieldPlayerShadowStripSetup();

    /**
     * @brief Report this object's default list kind.
     * @return Always 14.
     */
    virtual s32 get_default_list_kind();

    /** @brief Reapply the models' draw setup once while the owner allows it, then clear the request. */
    virtual void update();

    LibModel* models[4];
    FieldObject* owner;
    s8 count;
    u8 pending : 1;
    u8 blended : 1;
    u8 unk29_2_7 : 6;
    u8 unk2a[2];
};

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

struct FieldBitState204
{
    u8 pad00[0x204];
    u32 value204;
};

/** Partial receiver containing the float initialized by func_00228A00. */
struct FieldFloatState5C
{
    u8 unk00[0x5C];
    float value;
};

FieldPlayerShadowStripSetup::~FieldPlayerShadowStripSetup()
{
}

s32 func_00228770(void* object)
{
    return 14;
}

/** @brief Reapply the models' draw setup once while the owner allows it, then clear the request. */
void FieldPlayerShadowStripSetup::update()
{
    if (pending && (owner->is_hidden ? false : true))
    {
        for (s32 i = 0; i < count; i++)
        {
            if (blended)
            {
                models[i]->use_blended_strips();
            }
            else
            {
                models[i]->use_plain_strips();
            }
        }
    }

    pending = 0;
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma inline_depth(6)
// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma inline_depth(6)
// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma inline_depth(6)
/**
 * @brief Play the next edge step's animation from the given frame, then make it the owner's edge step.
 * @param arg Pointer to the frame to start from.
 */
void FieldPlayerMotionCallback::on_notify(void* arg)
{
    FieldPlayerActor* actor = owner;
    FieldMotionList* motion = actor->motion_list;

    if (next_edge_step != -1)
    {
        u16 flags = 4;

        if (is_reversed)
        {
            flags |= 3;
        }

        float frame = *static_cast<float*>(arg);
        motion->set_parameters((motion_key << 16) | actor->motion_set, flags, frame, frame, 0.0f, 1.0f, -1.0f);
    }

    owner->edge_step = next_edge_step;
}
#pragma pop
#pragma pop
#pragma pop

/**
 * @brief On a slope of 0.3 or more, raise the movement state to 2 (walking) or 3 (running), unless the actor uses the
 *        alternate idle.
 * @param state Movement state word.
 */
void FieldPlayerActor::update_movement_state(s32* state)
{
    if (uses_alternate_idle)
    {
        return;
    }

    if (*state == 0)
    {
        if (!(slope < 0.3f))
        {
            *state = 2;
        }
    }
    else if (!(slope < 0.3f))
    {
        *state = 3;
    }
}

/**
 * @brief Store a model's color modulation, then recompute its combined color factor.
 * @param model Model to update.
 * @param modulation Color modulation to store.
 */
static inline void set_color_modulation(LibColorModel* model, const LibVector4* modulation)
{
    copy_vector(&model->color_modulation, modulation);
    vu0_multiply_xyzw(&model->combined_color_factor, &model->base_color_factor, &model->color_modulation);
}

/**
 * @brief Run the base handler, then give both attached models the actor's blend mode and color modulation.
 * @param arg Argument passed to the base handler.
 */
void FieldPlayerActor::apply_blend_mode(void* arg)
{
    FieldCharacterActor::apply_blend_mode(arg);

    LibShadowModelCopy** models = shadow_copies;

    for (s32 i = 0; i < 2; i++, models++)
    {
        if (*models)
        {
            (*models)->set_blend_mode(blend_mode);
            set_color_modulation(*models, reinterpret_cast<const LibVector4*>(&color));
        }
    }
}

/**
 * @brief Set the receiver's float at 0x5C to one and call its vtable slot 0x34.
 * @param object Receiver with the initialized field and callback table.
 */
void func_00228A00(void* object)
{
    ((FieldFloatState5C*)object)->value = 1.0f;
    ((FieldCallbackDispatch64*)object)->slot34(0);
}

/**
 * @brief Apply the enable state to the scene, re-arming the actor's effect when enabled; the two attached
 * models stay hidden either way.
 * @param enable Whether the actor's scene is enabled.
 */
void FieldPlayerActor::set_models_visible(u8 enable)
{
    if (!scene)
    {
        return;
    }

    if (!enable)
    {
        FieldCharacterActor::set_models_visible(enable);
    }
    else if (!shadow_switch_pending)
    {
        schedule_shadow_switch(next_shadow_copies_shown);
    }

    LibShadowModelCopy** models = shadow_copies;

    for (s32 i = 0; i < 2; i++)
    {
        if (models[i])
        {
            models[i]->draw_flags |= LIB_DRAW_HIDDEN;
        }
    }
}

#pragma push
#pragma inline_depth(6)
/**
 * @brief Show or hide the player, then refresh the attached models and list.
 * @param enable Nonzero to show the player.
 * @param update Nonzero to store the setting on the player.
 */
void FieldPlayerActor::set_visible(u8 enable, s32 update)
{
    FieldCharacterActor::set_visible(enable, update);

    if (enable)
    {
        if (!shadow_switch_pending)
        {
            schedule_shadow_switch(next_shadow_copies_shown);
        }

        if (scene)
        {
            for (LibTransformOwner* entry = static_cast<LibTransformOwner*>(
                     lib_find_renderable_entry(scene, 0));
                 entry != 0;
                 entry = static_cast<LibTransformOwner*>(
                     lib_find_next_renderable_entry(scene, entry)))
            {
                if (entry->type_id == LIB_SHADOW_MODEL_TYPE)
                {
                    entry->draw_flags |= LIB_DRAW_HIDDEN;
                }
            }
        }

        if (reflection)
        {
            reflection->set_models_visible(0);
        }
    }
    else if (shadow_switch_pending)
    {
        shadow_switch_pending = 0;
        shadow_copies_shown = next_shadow_copies_shown;
    }

    LibShadowModelCopy** models = shadow_copies;

    for (s32 i = 0; i < 2; i++)
    {
        if (models[i])
        {
            models[i]->draw_flags |= LIB_DRAW_HIDDEN;
        }
    }
}
#pragma pop

/**
 * @brief Switch the player between its shadow models and shadow copies in five seconds.
 * @param object Player actor.
 * @param flag Whether the shadow copies are shown when the delay runs out.
 */
void schedule_shadow_switch(void* object, s32 flag)
{
    FieldPlayerActor* player = static_cast<FieldPlayerActor*>(object);

    player->shadow_switch_pending = 1;
    player->next_shadow_copies_shown = flag;
    player->shadow_switch_delay = 5.0f;
    FieldDebugState* state = g_field_context_ref->context->debug_state;

    if (!flag)
    {
        state->options &= ~0x10000;
    }
    else
    {
        state->options |= 0x10000;
    }
}

#pragma push
#pragma inline_depth(6)
/**
 * @brief Knock the actor back: store the target and duration, reset its state and motion, and play the hit sound.
 * @param actor Actor to knock back.
 * @param position Knock-back target.
 * @param duration Knock-back duration.
 */
void knock_back(FieldPlayerActor* actor, const FieldVec4A* position, float duration)
{
    actor->knockback_velocity = *position;
    actor->knockback_time = duration;
    actor->move_state = MOVE_STATE_SCRIPTED;
    actor->turn_duration = 0.0f;

    if (actor->idle_commands)
    {
        actor->idle_commands->release_nodes();
    }

    actor->play_idle_motion();
    actor->motion_list->set_parameters(actor->motion_set | 0x320000, 0, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
    FieldMotionList* motion = actor->motion_list;
    motion->loop_count = -2;
    motion->callback = 0;
    FieldSoundObject* sound = new FieldSoundObject;

    if (sound)
    {
        setup_object_sound(sound, -1, actor, 0,
                      (g_field_context_ref->context->update_count & 1) + 0x116, 0x7F, 0, 0);
        g_field_context_ref->context->sounds->append_node(sound, -1);
    }
}
#pragma pop

/**
 * @brief Test whether the object may act now: the base test passes and the field has a current object.
 * @return True when it may.
 */
bool FieldPlayerActor::is_active()
{
    if (!FieldCharacterActor::is_active())
    {
        return false;
    }

    return g_field_context_ref->context->loader->current_object ? true : false;
}

/**
 * @brief Check whether the actor may act on the field action button now.
 * @param confirm Nonzero to only check the conditions; zero also needs the button and calls create_action_prompt.
 * @return 1 when allowed (or create_action_prompt's result), otherwise 0. A pending one-shot block is cleared and
 * returns 0.
 */
s32 FieldPlayerActor::can_act(s32 confirm)
{
    if (skip_next_action && !confirm)
    {
        skip_next_action = false;
        return 0;
    }

    ResidentContext* context = g_field_context_ref->context;
    FieldDisplayScript* flags = context->script;
    FieldLoader* loader = context->loader;

    if (!loader)
    {
        return 1;
    }

    if (!loader->current_object)
    {
        return 1;
    }

    if (!(static_cast<FieldMapObject*>(loader->current_object)->map_flags & 0x1000))
    {
        FieldMapWindow* target = loader->map_window;

        if (!target)
        {
            return 0;
        }

        if (!target->shows_explored_cells())
        {
            return 0;
        }
    }

    if (g_field_context_ref->context->action_prompt_disabled)
    {
        return 0;
    }

    if (!test_script_flag(flags, 0x4E9) && !test_script_flag(flags, 0x80F) && !test_script_flag(flags, 0x810))
    {
        return 0;
    }

    if (confirm)
    {
        return 1;
    }

    if (g_field_context_ref->context->is_disc_notice_shown() ||
        g_field_context_ref->context->action_prompt_active ||
        // TODO: The 0xFFFF does nothing to a u16, but without it the button bits load after the mask. I think the
        // original read the pressed buttons through a macro.
        !(g_field_context_ref->context->input->pressed[0] &
          (g_field_context_ref->settings_record->extra_buttons & 0xFFFF)))
    {
        return 0;
    }

    return create_action_prompt(0);
}

bool sphere_touches_record(FieldPlayerActor* actor, const LibVector4* sphere, const LibShapeTestResult* hit);

/**
 * @brief Test whether any of a vector's first three components is nonzero.
 * @param vector Vector to test.
 * @return True when x, y or z is nonzero.
 */
static inline bool is_nonzero_xyz(const FieldVec4A& vector)
{
    return vector.x != 0.0f || vector.y != 0.0f || vector.z != 0.0f;
}

s32 queue_camera_switch(void* object, void* handle, u32 flags, float duration);

/**
 * @brief Pick the ground entry under the player. Once the player has kept moving into a kind-3 shape for 30 ticks,
 *        start the edge action for the side of the shape's record the player is on and keep a copy of the contact.
 */
void FieldPlayerActor::resolve_collisions()
{
    FieldMapShapeChannel* shape = static_cast<FieldMapShapeChannel*>(
        static_cast<FieldShapedObject*>(g_field_context_ref->context->loader->current_object)->shape_channel);

    if (shape && shape->get_shape()->data)
    {
        g_shape_test_mask = 0xFF;
        g_second_shape_test_mask = 0xFF;
        FieldVec4A query = position;
        query.y -= 30.0f;
        void* entry = find_camera_entry(shape, &query);

        if (entry)
        {
            queue_camera_switch(g_field_context_ref->context->camera, entry, 4, 45.0f);
        }
    }

    memset(&this->ground_contact, 0, sizeof(this->ground_contact));
    this->FieldActor::resolve_collisions();

    if (this->ground_contact.owner && !is_moving() && is_nonzero_xyz(facing) &&
        this->ground_contact.owner->kind == 3 && !this->ground_contact.record->info.shape_type)
    {
        float ticks = g_frame_ticks;
        this->edge_push_time += ticks;

        if (this->edge_push_time >= 30.0f && this->waist_transform)
        {
            FieldShapeRecord* record = this->ground_contact.record;
            LibTransform* transform = reinterpret_cast<LibTransform*>(this->ground_contact.owner->transform);

            if (!transform->matrix_ready)
            {
                transform->update_transform_matrix();
            }

            LibMatrix44Value matrix;
            vu0_start_microprogram_2d0_vf1_vf4(transform->get_transform_matrix());
            vu0_wait_microprogram();
            vu0_store_vf1_vf4(&matrix);
            FieldVec4B local;
            lib_transform_vector(&matrix, &position, &local);
            const FieldVec4B& offset = reinterpret_cast<const FieldVec4B&>(record->centre);
            local -= offset;

            if (!(local.x < -record->half_x) && local.x <= record->half_x)
            {
                FieldVec4A direction;
                LibVector4 sphere;

                if (local.z > 0.0f)
                {
                    this->motion_list->set_parameters(this->motion_set | 0x340000, 4, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
                    this->edge_step = 0;
                    this->edge_backward = 0;
                    // TODO: Taking the temporary's address is what gives the game's stack slot and register-held address
                    // here.
                    const FieldVec4A* forward = &FieldVec4A(0.0f, 0.0f, -1.0f, 1.0f);
                    direction = *forward;
                }
                else
                {
                    set_vector(&sphere, 0.0f, 80.0f, 30.0f, 30.0f);

                    u8 touching =
                        sphere_touches_record(this, &sphere, reinterpret_cast<const LibShapeTestResult*>(&this->ground_contact));

                    if (!touching)
                    {
                        return;
                    }

                    this->motion_list->set_parameters(this->motion_set | 0x380000, 7, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
                    this->edge_step = 1;
                    this->edge_backward = 1;
                    // TODO: Taking the temporary's address is what gives the game's stack slot and register-held address
                    // here.
                    const FieldVec4A* forward = &FieldVec4A(0.0f, 0.0f, -1.0f, 1.0f);
                    direction = *forward;
                    FieldChannelVolume& volume = static_cast<FieldBoundShapeChannel*>(this->shape_channel)->volume;
                    FieldVec4B* spheres = volume.spheres;
                    float depth = ee_abs(local.z);
                    depth += 30.0f + (record->half_z + spheres[0].w);
                    this->edge_distance = depth;
                }

                this->set_models_visible(0);
                matrix = lib_quaternion_to_matrix(reinterpret_cast<const FieldVec4B&>(transform->orientation));
                lib_transform_vector(&matrix, &direction, &direction);
                lib_normalize4(&direction.x);
                direction.w = 0.0f;
                face_direction(reinterpret_cast<const FieldVec4B*>(&direction), 0.25f);
                this->edge_direction = direction;
                this->actor_flags |= ACTOR_FLAG_ON_EDGE;
                this->actor_flags &= ~ACTOR_FLAG_EDGE_CLIMBING;

                if (this->waist_transform)
                {
                    this->edge_root_height = this->waist_transform->translation.y;
                }
                else
                {
                    this->edge_root_height = 0.0f;
                }

                this->edge_contact = this->ground_contact;
                FieldShapeDescriptor* owner = this->edge_contact.owner;
                owner->shape_masks[0] = owner->shape_masks[0] & ~2;
                this->unk6d2_1 = 0;
                this->edge_path_blocked = 0;
            }
            else
            {
                this->edge_push_time = 0.0f;
            }
        }

        return;
    }

    this->edge_push_time = 0.0f;
}

/**
 * @brief Drop the motion list's current node and release its two blend nodes.
 * @param motion Motion list to clear.
 */
static inline void clear_motion_nodes(FieldMotionList* motion)
{
    motion->current = 0;

    for (s32 i = 0; i < 2; i++)
    {
        if (motion->cache[i])
        {
            motion->cache[i]->release();
            motion->cache[i] = 0;
        }
    }
}

/**
 * @brief Reset the look-at helper to its defaults, with no target and no head or spine entry.
 * @param look Look-at helper to reset.
 */
static inline void reset_look_at(FieldLookAtState* look)
{
    look->head = 0;
    look->spine = 0;
    look->index = 0;
    look->mode = 1;
    look->flags = 0;
    look->gesture_angle = 0.0f;
    look->gesture_time = 0.0f;
    look->turn_speed = 1.0f;
    look->gesture_speed = 1.0f;
    look->tracking = 0;
    look->nod_rising = 0;
    look->nod_falling = 0;
    look->max_distance = 500.0f;
    look->head_angles.set(FieldVec4A(0.0f, 0.0f, 1.0f, 1.0f));
    look->look_angles.set(FieldVec4A(0.0f, 0.0f, 1.0f, 1.0f));
    look->look_direction.set(FieldVec4A(0.0f, 0.0f, 1.0f, 1.0f));
    look->target_object = 0;
}

/**
 * @brief Reset the player's look-at helper, when it has one, and point it back at the player.
 * @param player Player whose helper to reset.
 */
static inline void restart_look_at(FieldPlayerActor* player)
{
    if (player->look_at)
    {
        reset_look_at(static_cast<FieldLookAtState*>(player->look_at));
        static_cast<FieldLookAtState*>(player->look_at)->bind_to_actor(player);
    }
}

// TODO: The game calls the look-at reset's vector helpers here instead of inlining them while the vector copies
// stay inline, which only an inline depth of two with the reset nested in another helper reproduces.
#pragma push
#pragma inline_depth(2)
/**
 * @brief Put the player back in its default state: clear its motion vectors and flags, the foot placement, the blend
 * and the motion list, then, with a model, reset the look-at helper and the slot objects.
 * @param keep Nonzero to keep the current hold flag and counters.
 */
void FieldPlayerActor::reset_state(s32 keep)
{
    displacement = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    correction = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    facing = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    extra_velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    speed = 0.0f;
    coast_speed = 0;
    walk_scale = 1.0f;
    run_scale = 1.0f;
    turn_duration_scale = 1.0f;
    landing_timer = 20.0f;
    record_timer = 0;
    input_delay = 3.0f;
    repel_time = 0.0f;
    root_rotation = rotation;
    move_state = 0;
    key_table = g_default_key_table;
    always_runs = 0;
    step_sound = -1;

    FieldResourceDescriptor* resource = &g_field_resources[g_field_context_ref->context->loader->map_index];

    if (!resource->auxiliary_file_offset)
    {
        step_sound_kind = 1;
    }
    else
    {
        step_sound_kind = 9;
    }

    is_lit = 1;
    light_refresh = 1;
    color.w = 1.0f;
    apply_blend_mode(0);

    if (!keep)
    {
        schedule_shadow_switch(0);
    }
    else
    {
        schedule_shadow_switch(next_shadow_copies_shown);
    }

    set_shadow_alpha_write(1);

    if (left_foot)
    {
        static_cast<FieldFootPlacement*>(left_foot)->height_offset = 0.0f;
    }

    if (right_foot)
    {
        static_cast<FieldFootPlacement*>(right_foot)->height_offset = 0.0f;
    }

    step_ground_kind = 0;
    step_sound_bank = 0;
    event_move_mode = MOVE_MODE_NONE;
    paused_move_mode = MOVE_MODE_NONE;
    move_mode = MOVE_MODE_NONE;
    unk600 = 0;

    if (eye_blend)
    {
        eye_blend->set_mode_and_rates(1.0f, 0.0f, 4);
    }

    attach_to_parent(0, 0, 0, false);
    memset(&edge_contact, 0, sizeof(edge_contact));
    commands.release_nodes();
    commands.delay = 0.0f;
    // TODO: Taking the temporary's address is what gives the game's stack slot order here.
    const FieldVec4A* one = &FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f);
    reinterpret_cast<FieldVec4B&>(color) = *one;
    apply_blend_mode(0);
    actor_flags &= ~(ACTOR_FLAG_ALPHA_FADING | ACTOR_FLAG_FLYING | ACTOR_FLAG_NO_COLLISION | ACTOR_FLAG_IN_EVENT | ACTOR_FLAG_AIRBORNE |
                     ACTOR_FLAG_ON_EDGE | ACTOR_FLAG_NO_FOOT_EFFECTS | ACTOR_FLAG_EDGE_CLIMBING | ACTOR_FLAG_FALL_THROUGH |
                     ACTOR_FLAG_IGNORE_GROUND | 0x10000000);
    set_physics_delay(this, 0.0f);

    if (motion_list)
    {
        clear_motion_nodes(motion_list);

        FieldMotionNode* node = motion_list->current;

        if (node)
        {
            node->loop_count = 1;
            node->callback = 0;
        }

        motion_list->set_parameters(motion_set, 4, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
        bind_motion_target(motion_list, root_entry);
        motion_list->flags &= ~0x200;
    }

    if (scene)
    {
        restart_look_at(this);

        lib_scene_set_fog(scene,
                      g_field_context_ref->context->camera->active_camera->fog_enabled, 0);

        for (s32 i = 0; i < 6; i++)
        {
            if (expression_morphs[i])
            {
                expression_morphs[i]->start(0.0f, 0.0f);
            }
        }

        for (s32 i = 0; i < 4; i++)
        {
            if (mouth_morphs[i])
            {
                mouth_morphs[i]->start(0.0f, 0.0f);
            }
        }

        set_visible(1, 1);
    }
}
#pragma pop

FieldVector* func_00229DF0(FieldVector* vector, float x, float y, float z, float w)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
    vector->w = w;
    return vector;
}

/**
 * @brief Test whether the player can push an actor (ACTOR_FLAG_PLAYER_PUSHABLE).
 * @param actor Actor to test.
 * @return One when it can, otherwise zero.
 */
static inline s32 player_can_push(const FieldActor* actor)
{
    if (actor->actor_flags & ACTOR_FLAG_PLAYER_PUSHABLE)
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Push a character along the player's facing when it is player-pushable or following someone.
 * @param player Player doing the push.
 * @param actor Actor to push.
 */
static inline void push_actor(FieldPlayerActor* player, FieldActor* actor)
{
    if (!(actor->type_flags & FIELD_TYPE_CHARACTER))
    {
        return;
    }

    u8 pushable = player_can_push(actor);

    if (pushable || static_cast<FieldCharacterActor*>(actor)->move_mode == MOVE_MODE_FOLLOW)
    {
        FieldVec4B direction = reinterpret_cast<const FieldVec4B&>(player->velocity);
        direction.w = 1.0f;
        lib_normalize4(&direction.x);
        static_cast<FieldCharacterActor*>(actor)->start_push(&direction);
    }
}

/**
 * @brief Test whether a character can move by an offset, pushing the actor it touches.
 * @param actor Actor that moves.
 * @param channel Actor's channel.
 * @param other Shape the actor is tested against.
 * @param position Actor position.
 * @param offset Requested move.
 * @param out Receives the move that was free.
 * @param target In: actor to push. Out: actor touched.
 * @return Zero when blocked, one when free.
 */
s32 character_query_move(FieldCharacterActor* actor, FieldShapeChannel* channel, FieldShapeResource* other,
                         const FieldVec4A* position, const FieldVec4A* offset, FieldVec4A* out, FieldActor** target);

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma inline_depth(6)
/**
 * @brief Test a move against a shape; when it is blocked, try headings up to 70 degrees either side in 7-degree
 *        steps and take the first one that is free.
 * @param channel Player's channel.
 * @param other Shape the player is tested against.
 * @param position Player position.
 * @param offset Requested move; only x and z are used.
 * @param out Receives the free move that was found.
 * @param target In: actor to push. Out: actor touched, or null.
 * @return Zero when a move was found or the player is blocked, one when the move is free.
 */
s32 FieldPlayerActor::query_move(FieldShapeChannel* channel, FieldShapeResource* other, const FieldVec4A* position, const FieldVec4A* offset, FieldVec4A* out,
                                FieldActor** target)
{
    u8 blocked;

    if (g_field_context_ref->context->script->event_active)
    {
        return character_query_move(this, channel, other, position, offset, out, target);
    }

    FieldObjectManager* list = static_cast<FieldObjectManager*>(this->owner);
    FieldActor* actor = *target;

    if (actor)
    {
        push_actor(this, actor);
    }

    float heading;
    float length = offset->z * offset->z + offset->x * offset->x;

    if (length == 0.0f)
    {
        return 0;
    }

    length = ee_sqrt_in_place(length);

    if (!(length <= 30.0f))
    {
        return 0;
    }

    LibVector4 point;
    LibVector4 saved[12];
    heading = atan2f(offset->z, offset->x);
    // TODO: The whole 0x60 bytes are copied here, so I think g_last_shape_test is really a FieldActorContact.
    const FieldActorContact& last = reinterpret_cast<const FieldActorContact&>(g_last_shape_test);
    FieldActorContact hit = last;
    FieldActor* found = 0;
    FieldVec4A move(0.0f, 0.0f, 0.0f, 1.0f);
    float step = 0.0f;

    while (step < 1.22173059f)
    {
        step += 0.122173056f;

        for (s32 side = 0; side < 2; side++)
        {
            float angle;

            if (side == 0)
            {
                angle = heading + step;

                if (!(angle < TWO_PI))
                {
                    angle -= TWO_PI;
                }
            }
            else
            {
                angle = heading - step;

                if (angle < 0.0f)
                {
                    angle += TWO_PI;
                }
            }

            move.x = length * lib_cosine_degree9(angle);
            move.z = length * lib_sine_degree9(angle);
            vu0_save_vf1_vf9(saved);
            point.x = position->x + move.x;
            point.y = position->y + move.y;
            point.z = position->z + move.z;
            point.w = position->w;
            point.w = 1.0f;
            this->transform->set_translation_vector(&point);
            this->transform->update_transform_matrix();
            mark_transpose_current(this->transform);
            g_shape_test_records = g_hit_shape_records;
            g_second_shape_test_records = other->data->prefix.records;
            blocked = shapes_touch(hit.owner, reinterpret_cast<FieldShapeDescriptor*>(other->data + 1));

            if (!blocked)
            {
                blocked = channel->test_resource(other);

                if (!blocked)
                {
                    found = this;
                    blocked = list->find_overlapping_object(&found);

                    if (blocked)
                    {
                        push_actor(this, found);
                    }
                    else
                    {
                        found = 0;
                    }
                }
            }

            vu0_restore_vf1_vf9(saved);

            if (!blocked)
            {
                *out = move;
                break;
            }
        }

        if (!blocked)
        {
            break;
        }
    }

    if (blocked)
    {
        *target = found;
        return 0;
    }

    *target = 0;
    vu0_save_vf1_vf9(saved);
    blocked = channel->test_resource(other);

    if (!blocked)
    {
        found = this;

        if (list->find_overlapping_object(&found))
        {
            *target = found;
            blocked = 1;
        }
    }

    vu0_restore_vf1_vf9(saved);

    if (blocked)
    {
        return 0;
    }

    return 1;
}
#pragma pop

/**
 * @brief Subtract two points' x, y and z, keeping the first one's w.
 * @param first Point to subtract from.
 * @param second Point to subtract.
 * @return The offset.
 */
static inline FieldVec4A difference(const FieldVec4A& first, const FieldVec4A& second)
{
    FieldVec4A result = first;
    result.x -= second.x;
    result.y -= second.y;
    result.z -= second.z;
    return result;
}

/**
 * @brief Measure an offset's length in the ground plane.
 * @param offset Offset to measure.
 * @return Length of its x and z.
 */
static inline float planar_length(FieldVec4A offset)
{
    float squared = offset.x * offset.x + offset.z * offset.z;
    return ee_sqrt_in_place(squared);
}

#pragma push
#pragma inline_depth(6)
/**
 * @brief Find the first live actor touching the player and fire its contact handler.
 * @return 1 when an actor was touched, otherwise 0.
 */
s32 FieldPlayerActor::fire_contact_handler()
{
    FieldObjectManager* manager = g_field_context_ref->context->object_manager;
    FieldListLinks* list = manager->list_head();

    if (manager->object_count() == 1)
    {
        return 0;
    }

    FieldListLinks* link = list;

    for (;;)
    {
        link = link->next;

        if (!link)
        {
            break;
        }

        if (object_list_end(list, link))
        {
            break;
        }

        FieldActor* actor = static_cast<FieldActor*>(link);
        u32 flags = actor->type_flags;

        if (!(flags & FIELD_TYPE_ACTOR) || (flags & FIELD_TYPE_PLAYER))
        {
            continue;
        }

        if ((field_debug_options(g_field_context_ref->context->debug_state) & 0x2000) || field_motion_flag(this, ACTOR_FLAG_NO_COLLISION))
        {
            if ((actor->type_flags & FIELD_TYPE_ENEMY) && static_cast<FieldEnemyActor*>(actor)->battle_group != -1)
            {
                continue;
            }
        }

        if (!actor->is_active() || !actor->touch_script)
        {
            continue;
        }

        bool touch = false;

        if (actor->type_flags & FIELD_TYPE_ENEMY)
        {
            if (!(repel_time <= 0.0f))
            {
                continue;
            }

            if (static_cast<FieldEnemyActor*>(actor)->ignores_player_contact)
            {
                touch = true;
            }
        }

        if (!touch)
        {
            float height = actor->height;
            const FieldVec4A* position = &actor->position;

            if (this->position.y < actor->position.y - height || !(this->position.y - this->height <= actor->position.y))
            {
                continue;
            }

            float distance = planar_length(difference(*position, this->position));
            float radius = actor->radius;
            distance -= this->radius + 1.2f * radius;

            if (!(distance <= 0.0f))
            {
                continue;
            }
        }
        else
        {
            if (!actor->shape_channel)
            {
                continue;
            }

            g_shape_test_mask = 0xFF;
            g_second_shape_test_mask = 0xFF;
            FieldShapeChannel* shape = actor->shape_channel;

            if (!collisions_touch(shape_channel->get_shape(), shape))
            {
                continue;
            }
        }

        actor->run_touch_script();

        if (g_action_prompt)
        {
            g_action_prompt->start_delay = 5.0f;
        }

        return 1;
    }

    return 0;
}
#pragma pop

/**
 * @brief Return a vector's xyz length.
 * @param vector Vector to measure.
 * @return Length.
 */
static inline float vector_length(const FieldVec4A* vector)
{
    FieldVec4A length;
    vu0_length_xyz(&length, vector);
    return length.x;
}


/** Nearest actor found so far and its distance from the player. */
struct FieldActionTarget
{
    FieldActor* actor;
    float distance;
    u8 unk08;
};


#pragma push
#pragma inline_depth(6)
/**
 * @brief Run the nearest actor the player can act on: start its event or its script, and turn the player to it.
 */
void FieldPlayerActor::handle_action_button()
{
    if (g_field_context_ref->context->action_prompt_active)
    {
        return;
    }

    if (field_motion_flag(this, ACTOR_FLAG_ON_EDGE))
    {
        return;
    }

    FieldObjectManager* manager = g_field_context_ref->context->object_manager;
    FieldListLinks* list = manager->list_head();

    if (manager->object_count() == 1)
    {
        return;
    }

    FieldActionTarget nearest;
    FieldVec4A view = difference(g_field_context_ref->context->camera->motion.current_position,
                                 g_field_context_ref->context->camera->focus.current_position);
    FieldVec4A player_head;
    LibMatrix44Value player_matrix;
    LibMatrix44Value player_inverse;
    float range = vector_length(&view);

    if (range < 1000.0f)
    {
        range = 100.0f;
    }
    else if (range > 2000.0f)
    {
        range = 150.0f;
    }
    else
    {
        range = 100.0f + 0.05f * (range - 1000.0f);
    }

    nearest.actor = 0;
    nearest.distance = 3.4028235e38f;
    nearest.unk08 = 0;
    FieldListLinks* link = list;
    bool prepared = false;

    for (;;)
    {
        link = link->next;

        if (!link)
        {
            break;
        }

        if (object_list_end(list, link))
        {
            break;
        }

        FieldActor* actor = static_cast<FieldActor*>(link);
        u32 flags = actor->type_flags;

        if (!(flags & FIELD_TYPE_ACTOR) || (flags & FIELD_TYPE_PLAYER))
        {
            continue;
        }

        if (field_motion_flag(actor, ACTOR_FLAG_IN_EVENT))
        {
            continue;
        }

        flags = actor->type_flags;

        if (flags & FIELD_TYPE_TREASURE_CHEST)
        {
            if (static_cast<FieldTreasureChest*>(actor)->is_opened() || static_cast<FieldTreasureChest*>(actor)->lid_shown_open)
            {
                continue;
            }
        }
        else if (!(flags & FIELD_TYPE_CHARACTER) || !actor->talk_script)
        {
            continue;
        }

        if (!actor->transform || !actor->is_active())
        {
            continue;
        }

        LibTransform* transform = actor->transform;
        FieldVec4A position;
        position.x = transform->transform.m[0][3];
        position.y = transform->transform.m[1][3];
        position.z = transform->transform.m[2][3];
        position.w = 1.0f;

        float height = actor->height;

        if (this->position.y < position.y - 0.5f * height || !(this->position.y - 120.0f <= position.y))
        {
            continue;
        }

        FieldVec4A offset = difference(position, this->position);
        float distance = offset.x * offset.x + offset.z * offset.z;
        distance = ee_sqrt_in_place(distance);
        float radius = actor->radius;
        distance -= 0.5f * (this->radius + radius);

        if (actor->type_flags & FIELD_TYPE_TREASURE_CHEST)
        {
            if (!(distance <= 0.55f * range))
            {
                continue;
            }
        }
        else if (!(distance <= range))
        {
            continue;
        }

        if (actor->type_flags & (FIELD_TYPE_CHARACTER | FIELD_TYPE_TREASURE_CHEST))
        {
            LibMatrix44Value inverse(this->transform->transform);
            inverse.m[0][3] = 0.0f;
            inverse.m[1][3] = 0.0f;
            inverse.m[2][3] = 0.0f;
            vu0_start_microprogram_2d0_vf1_vf4(&inverse);
            vu0_wait_microprogram();
            vu0_store_vf1_vf4(&inverse);
            FieldVec4A local;
            offset.y = 0.0f;
            offset.w = 1.0f;
            lib_transform_vector(&inverse, &offset, &local);
            float angle = atan2f(local.x, local.z);

            if (!(angle <= 0.7853982f) || angle < -0.7853982f)
            {
                continue;
            }
        }

        FieldShapedObject* scene = static_cast<FieldShapedObject*>(g_field_context_ref->context->loader->current_object);

        if (field_motion_flag(actor, ACTOR_FLAG_TALK_LINE_OF_SIGHT) && scene)
        {
            FieldShapeChannel* shape = scene->shape_channel;

            if (shape)
            {
                if (!prepared)
                {
                    g_shape_test_mask = 0xFF;
                    g_second_shape_test_mask = 0xFF;
                    prepared = true;
                    player_matrix.set(*this->transform->get_transform_matrix());
                    vu0_start_microprogram_2d0_vf1_vf4(&player_matrix);
                    vu0_wait_microprogram();
                    vu0_store_vf1_vf4(&player_inverse);
                    LibTransform* head = get_look_at_head(this);

                    if (head)
                    {
                        player_head.x = head->base_transform.m[0][3];
                        player_head.y = head->base_transform.m[1][3];
                        player_head.z = head->base_transform.m[2][3];
                        player_head.w = 1.0f;
                        lib_transform_vector(&player_inverse, &player_head, &player_head);
                        player_head.z += 15.0f;
                    }
                    else
                    {
                        const FieldVec4A* fallback = &FieldVec4A(0.0f, -150.0f, 15.0f, 1.0f);
                        player_head = *fallback;
                    }
                }

                FieldVec4A actor_head;
                LibMatrix44Value actor_matrix = *actor->transform->get_transform_matrix();
                LibMatrix44Value actor_inverse;
                vu0_start_microprogram_2d0_vf1_vf4(&actor_matrix);
                vu0_wait_microprogram();
                vu0_store_vf1_vf4(&actor_inverse);
                LibTransform* head = 0;

                if (actor->type_flags & FIELD_TYPE_CHARACTER)
                {
                    head = get_look_at_head(static_cast<FieldCharacterActor*>(actor));
                }

                if (head)
                {
                    actor_head.x = head->base_transform.m[0][3];
                    actor_head.y = head->base_transform.m[1][3];
                    actor_head.z = head->base_transform.m[2][3];
                    actor_head.w = 1.0f;
                    lib_transform_vector(&actor_inverse, &actor_head, &actor_head);
                    actor_head.z += 15.0f;
                }
                else if (actor->type_flags & FIELD_TYPE_CHARACTER)
                {
                    const FieldVec4A* fallback = &FieldVec4A(0.0f, -150.0f, 15.0f, 1.0f);
                    actor_head = *fallback;
                }
                else
                {
                    const FieldVec4A* fallback = &FieldVec4A(0.0f, -30.0f, 0.0f, 1.0f);
                    actor_head = *fallback;
                }

                FieldVec4B query[2];
                FieldVec4A point = player_head;
                point.x += 15.0f;
                actor_head.x -= 15.0f;
                lib_transform_vector(&player_matrix, &point, &query[0]);
                lib_transform_vector(&actor_matrix, &actor_head, &query[1]);

                if (shape->test_vectors(query))
                {
                    point.x -= 30.0f;
                    actor_head.x += 30.0f;
                    lib_transform_vector(&player_matrix, &point, &query[0]);
                    lib_transform_vector(&actor_matrix, &actor_head, &query[1]);

                    if (shape->test_vectors(query))
                    {
                        continue;
                    }
                }
            }
        }

        if (nearest.distance > distance)
        {
            nearest.distance = distance;
            nearest.actor = actor;
        }
    }

    if (nearest.actor)
    {
        if (nearest.actor->type_flags & FIELD_TYPE_TREASURE_CHEST)
        {
            FieldTreasureChest* event = static_cast<FieldTreasureChest*>(nearest.actor);
            bool in_reach;

            if (event->position.y + 75.0f < this->position.y)
            {
                in_reach = false;
            }
            else
            {
                in_reach = true;
            }

            event->open_chest(in_reach);

            if (in_reach)
            {
                motion_list->set_parameters(motion_set | 0x3A0000, 0, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
                set_move_state(MOVE_STATE_SCRIPTED);
                FieldSoundObject* sound = new FieldSoundObject;
                setup_object_sound(sound, -1, this, 0, 0x11C, 0x7F, 0, 0);
                g_field_context_ref->context->sounds->append_node(sound, -1);
            }
        }
        else
        {
            nearest.actor->run_event_script();
            actor_flags |= ACTOR_FLAG_IN_EVENT;
        }

        FieldVec4B direction = nearest.actor->position;
        direction -= reinterpret_cast<const FieldVec4B&>(this->position);
        direction.y = 0.0f;
        direction.w = 0.0f;
        face_direction(&direction, 0.25f);
        const FieldVec4A* still = &FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        velocity = *still;
        event_move_mode = move_mode;
    }
}
#pragma pop

/** @brief Reset the player to its idle animation, then load its animations until they are all loaded. */
void FieldPlayerActor::play_idle_motion()
{
    FieldCharacterActor::play_idle_motion();

    while (!load_next_animations())
    {
    }
}

/**
 * @brief Pick an actor's step sound kind from the current map: 1 when the map has no auxiliary file, otherwise 9.
 * @param actor Actor to update.
 */
static inline void pick_step_sound_kind(FieldCharacterActor* actor)
{
    FieldLoader* loader = g_field_context_ref->context->loader;
    FieldResourceDescriptor* resource = &g_field_resources[loader->map_index];

    if (resource->auxiliary_file_offset == 0)
    {
        actor->step_sound_kind = 1;
    }
    else
    {
        actor->step_sound_kind = 9;
    }
}

/** @brief Pick the step sound kind from the current map: 1 when the map has no auxiliary file, otherwise 9. */
void FieldPlayerActor::select_step_sound_kind()
{
    pick_step_sound_kind(this);
}

extern const char g_waist_entry_name[];

extern LibRenderer* g_active_renderer;

extern u8 g_allow_lod_parents;

extern u8 g_build_shadow_models;

#pragma push
#pragma inline_depth(6)
/**
 * @brief Load the actor's scene, then attach a strip-setup object and up to two shadow copies to its shadow
 * models, find its named entry and kind-0x1C entry, and pick the initial state.
 */
void FieldPlayerActor::load_scene_with_shadows()
{
    has_shadow_model = 0;
    g_build_shadow_models = 1;
    g_allow_lod_parents = 1;
    g_active_renderer = static_cast<LibRenderer*>(g_renderer);
    u8 loaded = FieldCharacterActor::load_resource(resource_key);
    g_allow_lod_parents = 0;
    g_active_renderer = 0;
    g_build_shadow_models = 0;

    if (!loaded)
    {
        return;
    }

    strip_setup = reinterpret_cast<LibListObject*>(new (653, D_334BF0) FieldPlayerShadowStripSetup());

    if (strip_setup)
    {
        reinterpret_cast<FieldPlayerShadowStripSetup*>(strip_setup)->owner = this;
        g_update_list->append_node(strip_setup, -1);
    }

    LibTransformOwner* entry = static_cast<LibTransformOwner*>(lib_find_renderable_entry(this->scene, 0));
    s32 count = 0;

    for (; entry != 0;
         entry = static_cast<LibTransformOwner*>(
             lib_find_next_renderable_entry(this->scene, entry)))
    {
        if (entry->type_id == LIB_SHADOW_MODEL_TYPE)
        {
            has_shadow_model = 1;
            FieldPlayerShadowStripSetup* setup = reinterpret_cast<FieldPlayerShadowStripSetup*>(strip_setup);

            if (setup && setup->count < 4)
            {
                setup->models[setup->count] = static_cast<LibModel*>(entry);
                setup->count++;
            }

            LibShadowModel* model = static_cast<LibShadowModel*>(entry);
            model->color = 0;
            model->LibModelBase::children.unk88 = 2;

            if (count < 2)
            {
                shadow_copies[count] = new (672, D_334BF0) LibShadowModelCopy();

                if (shadow_copies[count])
                {
                    LibShadowModelCopy* copy = shadow_copies[count];
                    copy->build_from_shadow(static_cast<LibRenderer*>(g_renderer), model);
                    copy->dest_alpha_masked = 1;
                    copy->dest_alpha_test = copy->dest_alpha_masked ? 2 : 0;
                    copy->header_dirty = 1;
                    copy->plane_offset = 4.0f;
                    copy->probe_spread = 50.0f;
                    copy->probe_depth = 131.0f;
                    copy->draw_flags |= 1;
                    count++;
                }
            }
        }
    }

    is_unloaded = 0;
    waist_transform = static_cast<LibTransform*>(lib_find_named_entry(this->scene, g_waist_entry_name));

    if (unk90)
    {
        unk90->unk18 = 0;
    }

    bind_shape_channel();

    if (!shape_channel->shape_lines)
    {
        shape_channel->create_shape_lines();
    }

    pick_step_sound_kind(this);
    this->radial_field = 0;
    s32 i;
    s32 total;
    LibManagedEntry* current;
    LibEntryManager* manager = this->scene;
    total = manager->header->count;
    i = 0;

    // TODO: A plain for loop gives the same code, but with the entry pointer loaded before the guard and the
    // manager, pointer and count in other registers. A guarded do-while with named locals is the only form that
    // matches.
    if (i < total)
    {
        current = manager->entries;

        do
        {
            if (current->metadata->kind == 0x1C)
            {
                this->radial_field = static_cast<LibRadialField*>(this->scene->entries[i].handle);
                this->radial_field->falloff = 150.0f;
                break;
            }

            i++;
            current++;
        } while (i < total);
    }

    set_shadow_alpha_write(1);
}
#pragma pop

/**
 * @brief Unless the actor is on an edge, test the field's conditional shapes with the buttons pressed this frame.
 * @return One when a shape dispatched its event, otherwise zero.
 */
s32 FieldPlayerActor::run_contact_handler()
{
    ResidentContext* context;
    u32 buttons;

    if (actor_flags & ACTOR_FLAG_ON_EDGE)
    {
        return 0;
    }

    context = g_field_context_ref->context;
    buttons = context->input->pressed[0];

    if (buttons != 0)
    {
        return context->event_shapes->test_conditional_shapes(this, buttons);
    }

    return 0;
}

/**
 * @brief Test whether a sphere moved by the actor's transform touches the record of an earlier shape hit.
 * @param actor Actor whose transform moves the sphere.
 * @param sphere Aligned sphere: centre in xyz, radius in w.
 * @param hit Copy of the shape test result that found the record.
 * @return Whether the sphere touches the record.
 */
bool sphere_touches_record(FieldPlayerActor* actor, const LibVector4* sphere, const LibShapeTestResult* hit)
{
    LibTransform* transform = reinterpret_cast<LibTransform*>(hit->owner->transform);
    g_shape_test_transform = transform;

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    if (!transpose_is_current(transform))
    {
        transpose_transform(transform);
    }

    refresh_shape_scale(transform);
    LibMatrix44Value transposed;
    LibMatrix44Value inverse;
    LibVector4 scales;
    const LibMatrix44Value* matrix = &transform->transposed_transform;
    float scale = shape_transform_matrices(actor->transform, &transposed, &inverse);
    scales.x = transform->max_scale;
    scales.y = scale;
    vu0_load_shape_pair(matrix, &transposed, &scales);
    return sphere_hits_record(hit->record, sphere, &transposed);
}

/**
 * @brief Take the player off the edge: clear ACTOR_FLAG_ON_EDGE and ACTOR_FLAG_EDGE_CLIMBING, set bit 1 of the edge
 *        shape's flags and show the models again.
 */
void FieldAnimatedActor::leave_edge()
{
    FieldPlayerActor* player = static_cast<FieldPlayerActor*>(this);

    player->actor_flags &= ~(ACTOR_FLAG_ON_EDGE | ACTOR_FLAG_EDGE_CLIMBING);

    if (player->edge_contact.owner)
    {
        player->edge_contact.owner->shape_masks[0] |= 2;
    }

    player->set_models_visible(1);
}

/**
 * @brief Get the length of a vector's xyz part.
 * @param v Vector to measure.
 * @return The length.
 */
static inline float vector_length_xyz(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Fill a motion callback.
 * @param callback Callback to fill.
 * @param owner Actor that plays the motion.
 * @param key Animation id.
 * @param index Edge step the motion leads to, or -1.
 * @param reversed Whether to play it backwards.
 */
static inline void queue_motion(FieldPlayerMotionCallback* callback, FieldPlayerActor* owner, u16 key, s16 index, u8 reversed)
{
    callback->owner = owner;
    callback->motion_key = key;
    callback->next_edge_step = index;
    callback->is_reversed = reversed;
}

extern s16 g_edge_step_next_forward[];

extern s16 g_edge_step_next_backward[];

extern u16 g_edge_step_animations[];

/**
 * @brief Move the actor by a velocity for this frame, or along the edge while ACTOR_FLAG_ON_EDGE is set.
 * @param requested Requested velocity.
 * @param mode Movement mode; the player's input passes one.
 * @return The velocity actually applied.
 */
FieldVec4B FieldPlayerActor::move_by_velocity(const FieldVec4B& requested, s32 mode)
{
    FieldVec4B moved(0.0f, 0.0f, 0.0f, 1.0f);

    if (actor_flags_set(this, ACTOR_FLAG_ON_EDGE))
    {
        velocity = vector_ref(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
        g_shape_test_mask = 2;
        g_second_shape_test_mask = 0xFF;
        position.w = 1.0f;
        float height = g_field_context_ref->context->loader
                           ->ground_height_at(reinterpret_cast<FieldVec4B*>(&position), 0);

        if ((edge_step >= 3 && edge_step < 5 && height - 4.0f < position.y && !(4.0f + height <= position.y)) || edge_step == -1)
        {
            move_state = 0;
            key_table = g_default_key_table;
            edge_push_time = 0.0f;
            coast_speed = 0.0f;
            speed = 0.0f;
            motion_list->set_parameters(motion_set, 4, 0.0f, 0.0f, edge_step == -1 ? 0.0f : 8.0f, 1.0f, -1.0f);
            actor_flags &= ~(ACTOR_FLAG_ON_EDGE | ACTOR_FLAG_EDGE_CLIMBING);

            if (edge_contact.owner)
            {
                edge_contact.owner->shape_masks[0] |= 2;
            }

            set_models_visible(1);
            velocity = edge_direction;
            velocity.y = 0.0f;
            query_ground_height();
        }
        else
        {
            bool turning = true;
            u8 backward = edge_backward;
            LibMatrix44Value rotation_matrix = lib_quaternion_to_matrix(reinterpret_cast<FieldVec4B&>(rotation));

            if (edge_step >= 3)
            {
                float side = ee_abs(requested.x);
                float forward = ee_abs(requested.z);

                if (forward > side)
                {
                    edge_path_blocked = 0;
                }
                else if (forward < side)
                {
                    edge_path_blocked = 1;
                }

                if (!edge_path_blocked)
                {
                    if (requested.z > 0.0f)
                    {
                        backward = 0;
                    }
                    else if (requested.z < 0.0f)
                    {
                        backward = 1;
                    }

                    if (edge_step == 5)
                    {
                        edge_step = 3;
                        motion_list->restart_current(0);

                        u16 flags = 4;

                        if (backward)
                        {
                            flags |= 3;
                        }

                        motion_list->set_parameters(motion_set | 0x360000, flags, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
                        FieldVec4B step(0.0f, 0.0f, -20.0f, 1.0f);
                        turning = false;
                        lib_transform_vector(&rotation_matrix, &step, &step);
                        reinterpret_cast<FieldVec4B&>(position) += step;
                    }
                }
                else
                {
                    if (requested.x < 0.0f)
                    {
                        backward = 0;
                    }
                    else if (requested.x > 0.0f)
                    {
                        backward = 1;
                    }

                    if (edge_step != 5)
                    {
                        edge_step = 5;
                        motion_list->restart_current(0);

                        u16 flags = 4;

                        if (backward)
                        {
                            flags |= 3;
                        }

                        motion_list->set_parameters(motion_set | 0x330000, flags, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
                        FieldVec4B step(0.0f, 0.0f, 20.0f, 1.0f);
                        turning = false;
                        lib_transform_vector(&rotation_matrix, &step, &step);
                        reinterpret_cast<FieldVec4B&>(position) += step;
                    }
                }
            }
            else
            {
                edge_path_blocked = 0;
            }

            if (turning)
            {
                if (edge_backward != backward)
                {
                    u16 key = g_edge_step_animations[edge_step * 3];
                    u16 flags = 4;

                    if (backward)
                    {
                        flags |= 2;
                    }

                    float start;

                    if (motion_list->current)
                    {
                        LibAnimation* animation = motion_list->current->animation;
                        float length = animation->length;
                        start = field_wrap(motion_list->current->frame, length);
                    }
                    else
                    {
                        start = 0.0f;
                    }

                    motion_list->set_parameters(motion_set | (key << 16), flags, start, 0.0f, 0.0f, 1.0f, -1.0f);
                }
                else
                {
                    s32 next;

                    if (backward)
                    {
                        next = g_edge_step_next_backward[edge_step * 3];
                    }
                    else
                    {
                        next = g_edge_step_next_forward[edge_step * 3];
                    }

                    u16 key = next == -1 ? 0xFFFF : g_edge_step_animations[next * 3];
                    queue_motion(&motion_callback, this, key, next, edge_backward);
                    motion_list->restart_current(&motion_callback);
                }
            }

            edge_backward = backward;
            g_shape_test_transform = edge_contact.transform;
            bool blocked = false;

            if (!edge_path_blocked)
            {
                if (requested.z > 0.0f && edge_step > 1)
                {
                    blocked = true;
                    LibVector4 sphere;
                    set_vector(&sphere, 0.0f, -185.0f, 30.0f, 30.0f);

                    if (!sphere_touches_record(this, &sphere, reinterpret_cast<const LibShapeTestResult*>(&edge_contact)))
                    {
                        FieldVec4B probe(0.0f, -145.0f, 90.0f, 1.0f);
                        lib_transform_vector(transform->get_transform_matrix(), &probe, &probe);
                        float ground = g_field_context_ref->context->loader
                                           ->ground_height_at(&probe, 0);

                        if (probe.y - 10.0f < ground && !(30.0f + probe.y <= ground) && probe.y != ground)
                        {
                            motion_list->set_parameters(motion_set | 0x380000, 4, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
                            set_models_visible(0);
                            edge_step = 1;
                            actor_flags |= ACTOR_FLAG_EDGE_CLIMBING;
                            FieldVec4B direction = edge_direction;
                            direction.y = 0.0f;
                            face_direction(&direction, 1.0f);
                            velocity = edge_direction;
                            velocity.y = 0.0f;
                        }
                        else
                        {
                            blocked = false;
                        }
                    }
                }
                else if (requested.z < 0.0f && edge_step > 1)
                {
                    blocked = true;
                }
            }

            if (edge_step < 3)
            {
                FieldMotionList* motion = motion_list;
                moved = motion->advance_selected(reinterpret_cast<void*>(edge_backward), 1.5f);
            }
            else
            {
                FieldVec4A probe;

                if (requested.x > 0.0f)
                {
                    probe = vector_ref(FieldVec4A(60.0f, -50.0f, 30.0f, 30.0f));
                }
                else
                {
                    probe = vector_ref(FieldVec4A(-60.0f, -50.0f, 30.0f, 30.0f));
                }

                if ((!edge_path_blocked && !blocked) || (edge_path_blocked && !sphere_touches_record(this, reinterpret_cast<const LibVector4*>(&probe),
                                                                                             reinterpret_cast<const LibShapeTestResult*>(&edge_contact))))
                {
                    moved.set(vector_ref(FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f)));
                }
                else
                {
                    moved = motion_list->advance_selected(reinterpret_cast<void*>(edge_backward), vector_length_xyz(requested));
                }
            }

            if (edge_step != 5)
            {
                moved.x = 0.0f;
            }
            else
            {
                moved.y = 0.0f;
            }

            if (edge_step > 1)
            {
                moved.z = 0.0f;
            }
            else if (edge_backward)
            {
                if (edge_distance > 0.0f)
                {
                    moved.z *= 1.3f;
                    edge_distance = edge_distance - moved.z;
                }
                else
                {
                    moved.z = 0.0f;
                }
            }
            else
            {
                moved.z *= 1.3f;
            }

            lib_transform_vector(&rotation_matrix, &moved, &moved);
            LibVector4& translation = waist_transform->translation;
            translation.y = edge_root_height;

            if (edge_step == 5)
            {
                translation.x = 0.0f;
            }
        }
    }
    else
    {
        moved = FieldAnimatedActor::move_by_velocity(requested, mode);
    }

    return moved;
}

/**
 * @brief Test whether the player moves along the world axes instead of the camera's.
 * @param player Player to test.
 * @return One while the player is on an edge (ACTOR_FLAG_ON_EDGE), otherwise zero.
 */
static inline s32 has_world_axes(const FieldPlayerActor* player)
{
    if (player->actor_flags & ACTOR_FLAG_ON_EDGE)
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Keep the player's position as the previous one and reset the velocity.
 * @param player Player to update.
 */
static inline void begin_player_frame(FieldPlayerActor* player)
{
    // TODO: This is begin_motion_frame, but only a reference to the temporary gives the game's stack layout here.
    player->previous_position = player->position;
    const FieldVec4A& rest = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    player->correction = rest;
}

/**
 * @brief Move the player from the left stick, or from the d-pad when the stick is centred: running scales by twice
 * run_scale unless the walk button is held, walking by walk_scale, and small deflections are ignored. The move turns
 * with the camera unless the player is on an edge, and while input_delay counts down the player stands still.
 */
void FieldPlayerActor::step_motion()
{
    FieldLoader* scene = g_field_context_ref->context->loader;

    if (g_field_context_ref->context->script->event_active || (actor_flags & ACTOR_FLAG_IN_EVENT) || (scene && !scene->map_ready))
    {
        FieldCharacterActor::step_motion();
        return;
    }

    if (input_delay > 0.0f)
    {
        float ticks = g_frame_ticks;
        input_delay -= ticks;
        return;
    }

    begin_player_frame(this);
    FieldVec4B move(0.0f, 0.0f, 0.0f, 1.0f);
    FieldInputState* input = g_field_context_ref->context->input;
    s32 stick_x = input->left_x;
    s32 stick_y = input->left_y;

    if (stick_x || stick_y)
    {
        move.x = stick_x / 80.0f;
        move.z = -stick_y / 80.0f;

        ResidentContextRef* ref = g_field_context_ref;
        u16 walk = ref->settings_record->cancel_buttons;

        if (!(ref->context->input->held[0] & walk) && !always_runs)
        {
            move.x *= 2.0f * run_scale;
            move.z *= 2.0f * run_scale;

            if (ee_max_tied(ee_abs(move.x), ee_abs(move.z)) < 1.5f)
            {
                move = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
            }
        }
        else if (ee_max_tied(ee_abs(move.x), ee_abs(move.z)) < 0.5f)
        {
            move = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
        }
        else
        {
            move.x *= walk_scale;
            move.z *= walk_scale;
        }
    }

    if (vector_length_xyz(move) == 0.0f)
    {
        if (g_field_context_ref->context->input->held[0] & 0x80)
        {
            move.x = -1.0f;
        }

        if (g_field_context_ref->context->input->held[0] & 0x20)
        {
            move.x = 1.0f;
        }

        if (g_field_context_ref->context->input->held[0] & 0x10)
        {
            move.z = 1.0f;
        }

        if (g_field_context_ref->context->input->held[0] & 0x40)
        {
            move.z = -1.0f;
        }

        u16 walk = g_field_context_ref->settings_record->cancel_buttons;

        if (!(g_field_context_ref->context->input->held[0] & walk) &&
            !always_runs)
        {
            move.x *= 2.0f * run_scale;
            move.z *= 2.0f * run_scale;
        }
        else
        {
            move.x *= walk_scale;
            move.z *= walk_scale;
        }
    }

    float speed = ee_max(ee_abs(move.x), ee_abs(move.z));
    lib_normalize_vector3(&move.x);
    move.x *= speed;
    move.z *= speed;
    u8 world_axes = has_world_axes(this);

    if (!world_axes)
    {
        FieldCamera* camera = g_field_context_ref->context->camera;
        move = camera->transform_direction(move);
    }

    reinterpret_cast<FieldVec4B&>(velocity) = move;
    move = move_by_velocity(move, 1);
    reinterpret_cast<FieldVec4B&>(correction) = move - reinterpret_cast<const FieldVec4B&>(displacement) +
                                                    reinterpret_cast<const FieldVec4B&>(extra_velocity);

    if (eye_blend)
    {
        eye_blend->advance_frame();
    }
}

/**
 * @brief Clear a foot's first flag when its second is set, and its third when its fourth is set.
 * @param foot Foot to settle.
 */
static inline void settle_foot(FieldFootPlacement* foot)
{
    if (foot->just_lifted && foot->lifted)
    {
        foot->just_lifted = 0;
    }

    if (foot->just_landed && foot->landed)
    {
        foot->just_landed = 0;
    }
}

/**
 * @brief Test the buttons pressed this frame against a mask.
 * @param mask Buttons to test.
 * @return The pressed buttons in the mask.
 */
static inline u32 buttons_pressed(u32 mask)
{
    return g_field_context_ref->context->input->pressed[0] & mask;
}

/**
 * @brief Subtract the first three components of one vector from a copy of another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return The difference, with left's fourth component.
 */
static inline FieldVec4B offset_from(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B result(left);
    return result.subtract(right);
}

#pragma push
#pragma inline_depth(6)
/**
 * @brief Count down the timers, run the field update and the move, turn the camera from the shoulder buttons and
 * blink the actor while it is invulnerable.
 */
void FieldPlayerActor::update()
{
    if (!update_unless_paused())
    {
        return;
    }

    if (actor_flags_set(this, ACTOR_FLAG_INVINCIBLE) && invincible_time > 0.0f)
    {
        invincible_time -= g_frame_ticks;

        if (invincible_time <= 0.0f)
        {
            invincible_time = 0.0f;
            actor_flags &= ~ACTOR_FLAG_INVINCIBLE;
        }
    }

    if (shadow_switch_pending && strip_setup)
    {
        if (shadow_switch_delay > 0.0f)
        {
            shadow_switch_delay -= g_frame_ticks;
        }
        else
        {
            shadow_switch_pending = 0;
            u8 show_copies = next_shadow_copies_shown;
            LibEntryManager* entries = scene;
            LibTransformOwner* found = 0;

            if (entries)
            {
                for (LibTransformOwner* entry = static_cast<LibTransformOwner*>(lib_find_renderable_entry(entries, 0));
                     entry != 0; entry = static_cast<LibTransformOwner*>(lib_find_next_renderable_entry(entries, entry)))
                {
                    if (entry->type_id == LIB_SHADOW_MODEL_TYPE)
                    {
                        if (show_copies)
                        {
                            entry->draw_flags |= LIB_DRAW_HIDDEN;
                        }
                        else
                        {
                            entry->draw_flags &= ~LIB_DRAW_HIDDEN;
                        }

                        found = entry;
                    }
                }
            }

            LibShadowModelCopy** models = g_field_context_ref->context->player->shadow_copies;

            for (s32 i = 0; i < 2; i++, models++)
            {
                LibShadowModelCopy* model = *models;

                if (model)
                {
                    if (show_copies)
                    {
                        model->draw_flags &= ~LIB_DRAW_HIDDEN;
                    }
                    else
                    {
                        model->draw_flags |= LIB_DRAW_HIDDEN;
                    }
                }
            }

            if (reflection)
            {
                reflection->set_models_visible(show_copies);
            }

            if (found && strip_setup)
            {
                FieldPlayerShadowStripSetup* effect = reinterpret_cast<FieldPlayerShadowStripSetup*>(strip_setup);
                effect->blended = show_copies;
                effect->pending = 1;
            }

            shadow_copies_shown = show_copies;
        }
    }

    if (g_field_context_ref->context->script->event_active)
    {
        switch (move_mode)
        {
        case MOVE_MODE_KNOCKBACK:
            if (knockback_time > 0.0f)
            {
                knockback_time -= g_frame_ticks;
            }
            else
            {
                reinterpret_cast<FieldVec4B&>(knockback_velocity) *= 0.85f;
            }

            reinterpret_cast<FieldVec4B&>(correction) =
                offset_from(reinterpret_cast<FieldVec4B&>(knockback_velocity), reinterpret_cast<FieldVec4B&>(displacement));
            velocity = vector_ref(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
            turn_duration = 0.0f;
            break;

        default:
            actor_kind = 1;
            FieldCharacterActor::update();
            actor_kind = 0;
            break;
        }

        return;
    }

    if (reflection)
    {
        reflection->update();
    }

    if (!g_field_context_ref->context->state_flags.battle_starting && !(update_overlapping_shapes(0) & 2) &&
        !fire_contact_handler() && !can_act(0) &&
        buttons_pressed(g_field_context_ref->settings_record->confirm_buttons))
    {
        handle_action_button();
    }

    idle_time += field_frame_ticks();
    FieldAnimatedActor::update();

    if (record_timer <= 0.0f)
    {
        if (update_footsteps())
        {
            record_timer = 15.0f;
        }
    }
    else
    {
        record_timer -= field_frame_ticks();
        landing_timer = 0.0f;

        if (left_foot)
        {
            settle_foot(static_cast<FieldFootPlacement*>(left_foot));
        }

        if (right_foot)
        {
            settle_foot(static_cast<FieldFootPlacement*>(right_foot));
        }
    }

    if (!actor_flags_set(this, ACTOR_FLAG_ON_EDGE))
    {
        float x = ee_abs(velocity.x);
        float z = ee_abs(velocity.z);

        if (x > 0.001f || z > 0.001f)
        {
            FieldVec4B heading = reinterpret_cast<const FieldVec4B&>(velocity);
            heading.w = 0.0f;
            face_direction(&heading, 0.25f);
            float angle = rotation.x * turn_target.x + rotation.y * turn_target.y + rotation.z * turn_target.z + rotation.w * turn_target.w;
            angle = acosf(angle);
            turn_duration = 0.5f * angle / PI;

            if (g_field_context_ref->context->camera->mode == 3)
            {
                turn_duration *= 6.0f;
            }
            else if (always_runs)
            {
                turn_duration *= 3.0f;
            }
        }
        else if (g_field_context_ref->context->camera->mode == 3)
        {
            turn_duration = 0.0f;
        }
    }

    if (g_field_context_ref->context->input->held[0] & 0x100)
    {
        actor_flags |= ACTOR_FLAG_NO_COLLISION;
    }
    else
    {
        actor_flags &= ~ACTOR_FLAG_NO_COLLISION;
    }

    FieldCameraMotion* view = &g_field_context_ref->context->camera->motion;

    if (!(view->motion_flags & 0x80 ? true : false))
    {
        ResidentContext* context = g_field_context_ref->context;

        if (context->camera->mode != 3)
        {
            u32 held = context->input->held[0];

            if (held & 0x400)
            {
                turn_yaw(view, 2.0943952f * field_frame_seconds(), 10.0f);
            }
            else if (held & 0x800)
            {
                turn_yaw(view, -2.0943952f * field_frame_seconds(), 10.0f);
            }
            else if (context->input->pressed[0] & 8)
            {
                view->set_yaw(view->heading, 15.0f);
            }
        }
    }

    apply_lit_colour();

    if (repel_time > 0.0f)
    {
        FieldLoader* scene = g_field_context_ref->context->loader;

        if (scene)
        {
            if (!scene->map_window)
            {
                repel_time = 0.0f;
            }
            else if (scene)
            {
                FieldMapObject* current = static_cast<FieldMapObject*>(scene->current_object);

                // TODO: the game compares the map index signed here but unsigned in FieldLoader's own code.
                if (!scene->map_window->shows_explored_cells() && current && !(current->map_flags & 0x1000) &&
                    (static_cast<s32>(scene->map_index) < 0xCD || static_cast<s32>(scene->map_index) > 0xD2))
                {
                    repel_time = 0.0f;
                }
            }

            repel_time -= field_frame_ticks();

            if (repel_time > 0.0f)
            {
                if (g_field_context_ref->context->update_count & 2)
                {
                    color.w = 0.1f;
                }
                else
                {
                    color.w = 1.0f;
                }

                apply_blend_mode(reinterpret_cast<void*>(2));
            }
            else
            {
                color.w = 1.0f;
                apply_blend_mode(0);
            }
        }
    }

    if (radial_field)
    {
        float length = vector_length_xyz(reinterpret_cast<FieldVec4B&>(displacement));
        radial_field->min_push = length;
    }
}
#pragma pop

FieldPlayerActor::~FieldPlayerActor()
{
}

/** @brief Start with no attached models or effect, the scale at one and the state bits clear. */
FieldPlayerActor::FieldPlayerActor()
{
    motion_callback.motion_key = 0;
    object_id = 0;
    actor_kind = 0;
    resource_key = 0;
    edge_push_time = 0;
    step_sound_kind = 1;
    unk600 = 0;
    memset(&edge_contact, 0, sizeof(edge_contact));
    memset(&wall_contact, 0, sizeof(wall_contact));
    extra_velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    always_runs = 0;
    shadow_copies_shown = 0;
    saved_shadow_copies_shown = 0;
    shadow_switch_pending = 0;
    has_shadow_model = 0;
    skip_next_action = 0;
    shadow_copies[0] = 0;
    shadow_copies[1] = 0;
    strip_setup = 0;
    radial_field = 0;
    walk_scale = 1.0f;
    run_scale = 1.0f;
    repel_time = 0.0f;
    record_timer = 0;
    input_delay = 0.0f;
    set_type_bits(FIELD_TYPE_PLAYER);
}

void func_0022D480(void* object)
{
    FieldBitState204* state = (FieldBitState204*)object;
    state->value204 &= ~0x40;
}

/**
 * @brief Destroy the actor's two attached models and its owned effect object.
 * @param object Actor whose models are released.
 */
static inline void release_attachments(FieldPlayerActor* object)
{
    for (s32 i = 0; i < 2; i++)
    {
        if (object->shadow_copies[i])
        {
            object->shadow_copies[i]->destroy();
            object->shadow_copies[i] = 0;
        }
    }

    if (object->strip_setup)
    {
        lib_object_detach_owner(object->strip_setup);
        object->strip_setup->destroy();
        object->strip_setup = 0;
    }
}

/** @brief Destroy the two attached models and the owned effect object, then run the base handler. */
void FieldPlayerActor::release()
{
    release_attachments(this);
    FieldCharacterActor::release();
}

/**
 * @brief Release the player's attached models, then unload it as a character.
 * @param mode Unload mode.
 */
void FieldPlayerActor::unload(s32 mode)
{
    release_attachments(this);
    FieldCharacterActor::unload(mode);
}
