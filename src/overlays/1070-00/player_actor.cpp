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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/player_actor", func_00228960);

/**
 * @brief Set the receiver's float at 0x5C to one and call its vtable slot 0x34.
 * @param object Receiver with the initialized field and callback table.
 */
void func_00228A00(void* object)
{
    ((FieldFloatState5C*)object)->value = 1.0f;
    ((FieldCallbackDispatch64*)object)->slot34(0);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/player_actor", func_00228A30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/player_actor", func_00228B30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/player_actor", func_00228D00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/player_actor", func_00228D80);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/player_actor", func_002297A0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/player_actor", func_0022A430);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/player_actor", func_0022A710);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/player_actor", func_0022B2A0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/player_actor", func_0022C3F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/player_actor", func_0022C8F0);

FieldPlayerActor::~FieldPlayerActor()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/player_actor", func_0022D310);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/player_actor", func_0022D540);
