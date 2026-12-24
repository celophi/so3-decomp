#include "include_asm.h"
#include "overlays/1070-00/text_00234310.h"
#include "overlays/1070-00/text_002649B0.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/actor_base.h"
#include "angle.h"
#include "ee.h"
#include "main/resident_data.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/transform.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/color_model.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/vector_load_vu0.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/lib/image_model.h"
#include "main/main.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "main/archive.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "main/utility.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/field_frame.h"
#include "main/object_list.h"
#include "overlays/lib/scene.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/glow_effects.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/dust_effect.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/1067-00/path_motion.h"

extern const char D_3351C0[];

extern FieldContextRef* D_001B64B0;

/** Partial callback interface with a method at offset 0x20. */
class FieldCallbackDispatch20
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void callback(void* value);
};

/** @brief Detach the actor and every actor attached to it, then run the base handler. */
void FieldActor::release()
{
    attach_to_parent(0, 0, 0, false);
    FieldListLinks* head = g_field_context_ref->context->object_manager->list_head();
    FieldListLinks* current = head;

    while (true)
    {
        current = current->next;

        if (head == current)
        {
            break;
        }

        FieldActor* actor = static_cast<FieldActor*>(current);

        if (actor->type_flags & FIELD_TYPE_ACTOR)
        {
            if (actor->has_parent() && this == actor->parent)
            {
                actor->attach_to_parent(0, 0, 0, false);
            }
        }
    }

    FieldObject::release();
}

/**
 * @brief Put a scene entry's model and every descendant's model in a draw layer.
 * @param object Receiver, passed down unchanged.
 * @param bits Remaining flag bits, passed down unchanged.
 * @param layer Draw layer; zero clears the display manager.
 * @param index Entry index.
 * @param scene Scene with the entries.
 */
void set_entry_draw_layer(void* object, u32 bits, u8 layer, s32 index, void* scene)
{
    LibEntryManager* manager = static_cast<LibEntryManager*>(scene);
    LibManagedEntry* entry = &manager->entries[index];

    if (entry->unk00)
    {
        return;
    }

    if (entry->metadata->kind == 1)
    {
        LibTransformOwner* model = static_cast<LibTransformOwner*>(entry->handle);

        if (((u32)model->type_id >> 8) == 1)
        {
            model->layer = layer;

            if (layer)
            {
                model->display_manager = reinterpret_cast<LibSceneLayerTable*>(g_renderer)->get_display_manager(layer);
            }
            else
            {
                model->display_manager = 0;
            }
        }
    }

    s32 count = lib_get_entry_child_count(manager, index);

    for (s32 i = 0; i < count; i++)
    {
        set_entry_draw_layer(object, bits, layer, lib_get_entry_child_index(manager, index, i), scene);
    }
}

void set_entry_draw_layer(void* object, u32 bits, u8 layer, s32 index, void* scene);

/**
 * @brief Put a scene entry's model and every descendant's model in the draw layer that a flag word selects.
 * @param object Receiver.
 * @param flags Bit 0 clears the layer; otherwise the lowest set bit above it selects layer 1 to 32.
 * @param index Entry index.
 * @param scene Scene with the entries.
 */
void set_entry_draw_layers(void* object, u32 flags, s32 index, void* scene)
{
    if (flags & 1)
    {
        set_entry_draw_layer(object, 0, 0, index, scene);
        return;
    }

    u32 bits = flags >> 1;

    if (bits == 0)
    {
        return;
    }

    u8 layer;

    for (layer = 1; layer <= 32; layer++)
    {
        if (bits & 1)
        {
            break;
        }

        bits >>= 1;
    }

    set_entry_draw_layer(object, flags >> 1, layer, index, scene);
}

/**
 * @brief Put the actor's scene entry and its descendants in a draw layer.
 * @param flags Bit 0 clears the layer; otherwise the lowest set bit above it selects layer 1 to 32.
 */
void FieldActor::set_draw_layers(u32 flags)
{
    void* entries = scene;
    s32 index = lib_find_entry_index(static_cast<LibEntryManager*>(entries), transform);

    if (flags & 1)
    {
        set_entry_draw_layer(this, 0, 0, index, entries);
        return;
    }

    u32 bits = flags >> 1;

    if (bits == 0)
    {
        return;
    }

    u8 layer;

    for (layer = 1; layer <= 32; layer++)
    {
        if (bits & 1)
        {
            break;
        }

        bits >>= 1;
    }

    set_entry_draw_layer(this, flags >> 1, layer, index, entries);
}

/**
 * @brief Copy a matrix row by row.
 * @param matrix Destination matrix.
 * @param other Source matrix.
 * @return A copy of the destination, built from its rows.
 */
static inline LibMatrix44Value assign_matrix_rows(LibMatrix44Value& matrix, const LibMatrix44Value& other)
{
    matrix_row_vector(matrix, 0) = matrix_row_vector(other, 0);
    matrix_row_vector(matrix, 1) = matrix_row_vector(other, 1);
    matrix_row_vector(matrix, 2) = matrix_row_vector(other, 2);
    matrix_row_vector(matrix, 3) = matrix_row_vector(other, 3);
    return LibMatrix44Value(matrix_row_vector(matrix, 0), matrix_row_vector(matrix, 1), matrix_row_vector(matrix, 2), matrix_row_vector(matrix, 3));
}

#pragma push
#pragma inline_depth(6)
/**
 * @brief Attach an actor to a parent, or detach it, keeping its position, rotation and scale.
 * @param parent New parent, or null to detach.
 * @param name Name of the parent's entry to attach to, or null or empty for its own transform.
 * @param force Nonzero to attach again to the same parent, without converting the placement to the parent's space.
 * @param keep_offset Nonzero to store the parent only, leaving the transform alone.
 * @return 1 when done, 0 when the actor has no transform or the parent has no such entry.
 */
s32 FieldActor::attach_to_parent(FieldObject* parent, const char* name, s32 force, s32 keep_offset)
{
    FieldObject* previous = this->parent;

    if (previous == parent && !force)
    {
        return 1;
    }

    if (parent && !keep_offset && !this->transform)
    {
        return 0;
    }

    if (parent)
    {
        this->parent = parent;

        if (keep_offset)
        {
            parent_stored_only = 1;
        }
        else
        {
            if (this->parent && !force)
            {
                LibTransform* transform = this->transform;
                position.x = transform->transform.m[0][3];
                position.y = transform->transform.m[1][3];
                position.z = transform->transform.m[2][3];
                position.w = 1.0f;
            }

            parent_stored_only = 0;
            LibTransform* point;

            if (!name || !name[0])
            {
                point = parent->transform;
            }
            else
            {
                memcpy(parent_entry_name, name, 16);
                parent_entry_name[16] = 0;

                if (!parent->scene)
                {
                    return 0;
                }

                point = static_cast<LibTransform*>(lib_find_named_entry(parent->scene, parent_entry_name));

                if (!point)
                {
                    this->parent = 0;
                    func_002BB0E0(g_field_context_ref->context->debug_state, 0x61, parent_entry_name);
                    return 0;
                }
            }

            if (!force)
            {
                LibMatrix44Value matrix;

                if (!point->matrix_ready)
                {
                    point->update_transform_matrix();
                }

                lib_invert_matrix(&point->base_transform, &matrix);

                if (!this->transform->matrix_ready)
                {
                    this->transform->update_transform_matrix();
                }

                assign_matrix_rows(matrix, lib_multiply_matrices(matrix, *this->transform->get_transform_matrix()));
                position.x = matrix.m[0][3];
                position.y = matrix.m[1][3];
                position.z = matrix.m[2][3];
                lib_matrix_to_quaternion(reinterpret_cast<FieldVec4B*>(&rotation), &matrix);
            }

            saved_parent_transform = this->transform->parent_transform;
            this->transform->parent_transform = point;
            this->transform->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
            this->transform->set_orientation(reinterpret_cast<LibVector4*>(&rotation));
            this->transform->set_scale_vector(reinterpret_cast<LibVector4*>(&scale));
            LibTransform* transform = this->transform;
            transform->transform_dirty = 1;
            transform->matrix_ready = 0;
            transform->unk51 = 0;
            this->transform->update_transform_matrix();
        }
    }
    else
    {
        if (previous && !parent_stored_only && this->transform)
        {
            if (!this->transform->matrix_ready)
            {
                this->transform->update_transform_matrix();
            }

            LibTransform* transform = this->transform;
            position.x = transform->transform.m[0][3];
            position.y = transform->transform.m[1][3];
            position.z = transform->transform.m[2][3];
            position.w = 1.0f;
            lib_matrix_to_quaternion(reinterpret_cast<FieldVec4B*>(&rotation), this->transform->get_transform_matrix());
            this->transform->parent_transform = saved_parent_transform;
            this->transform->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
            this->transform->set_orientation(reinterpret_cast<LibVector4*>(&rotation));
            this->transform->set_scale_vector(reinterpret_cast<LibVector4*>(&scale));
            this->transform->update_transform_matrix();
        }

        saved_parent_transform = 0;
        this->parent = 0;
        parent_stored_only = 0;
    }

    return 1;
}
#pragma pop

/** Partial callback interface with a two-argument method at vtable offset 0x64. */
class FieldCallbackDispatch64TwoArgs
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

    virtual void slot34();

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

    virtual void dispatch(void* object, u32 value);
};

/** Partial shared context containing this callback at offset 0x38. */
struct FieldCallbackContext38TwoArgs
{
    u8 unk00[0x38];
    FieldCallbackDispatch64TwoArgs* callback;
};

/** Receiver values forwarded by func_00271940. */
struct FieldCallbackInput71940
{
    u8 unk00[0x70];
    u32 index;
    u8 unk74[0x18C];
    void* object;
};

/**
 * @brief Dispatch receiver fields through the shared callback.
 * @param object Receiver containing the callback arguments.
 */
void func_00271940(const FieldCallbackInput71940* object)
{
    FieldCallbackContext38TwoArgs* context =
        (FieldCallbackContext38TwoArgs*)D_001B64B0->context;
    context->callback->dispatch(object->object,
                                (object->index << 16) | 0x204);
}

/** @brief Run the actor's talk script, then set the in-event flag. */
void FieldActor::run_event_script()
{
    g_field_context_ref->context->script
        ->select_packet(talk_script, (object_id << 16) | 0x203);
    actor_flags |= ACTOR_FLAG_IN_EVENT;
}

/**
 * @brief Pass the receiver's value at offset 0x74 to its callback at 0x20.
 * @param object Receiver with the callback value at offset 0x74.
 */
void func_002719E0(void* object)
{
    ((FieldCallbackDispatch20*)object)->callback(*(void**)((u8*)object + 0x74));
}

/**
 * @brief Load the actor resource through the base, make sure the motion list exists and apply the actor's 'ATRC'
 *        resource.
 * @param key Resource key, or -1.
 * @return One on success, zero otherwise.
 */
s32 FieldActor::load_resource(s32 key)
{
    if (!FieldShapedObject::load_resource(key))
    {
        return 0;
    }

    if (!motion_track)
    {
        motion_track = ::new (569, D_3351C0) FieldActorMotionTrack;
    }

    if (!motion_track)
    {
        func_115C20(572, D_3351C0, 0xA07D, 0, 0, 0, 0);
        return 0;
    }

    void* resource = g_field_context_ref->context->archives->find_entry_data('ATRC', key, &owns_shape_resource);

    if (resource)
    {
        set_shape_resource(resource);
    }

    return 1;
}

/**
 * @brief Run the base handler and reattach the actor to its parent.
 * @return One on success, zero when the base handler or the reattachment fails.
 */
s32 FieldActor::reload()
{
    if (!FieldObject::reload())
    {
        return 0;
    }

    if (parent && !attach_to_parent(parent, parent_entry_name, 1, parent_stored_only))
    {
        return 0;
    }

    return 1;
}

/** @brief Release the speed track, then destroy the motion track. */
FieldActorMotionTrack::~FieldActorMotionTrack()
{
    if (speed_track)
    {
        speed_track->release_track();
        speed_track = 0;
    }
}

#pragma push
#pragma inline_depth(6)
/**
 * @brief Restore the saved parent transform, run the base handler, save the motion tracks and free the owned buffer.
 * @param value Release mode; the release ring passes zero, and only then are the tracks saved.
 */
void FieldActor::unload(s32 value)
{
    if (parent && transform)
    {
        transform->parent_transform = saved_parent_transform;
        saved_parent_transform = 0;
    }

    FieldShapedObject::unload(value);

    if (!value && motion_track)
    {
        delete motion_track;
        motion_track = 0;
    }

    if (owns_shape_resource && shape_resource)
    {
        owns_shape_resource = 0;
        delete shape_resource;
        shape_resource = 0;
    }
}
#pragma pop

/**
 * @brief Return the receiver's heading.
 * @return Heading in radians, from its rotation applied to the x axis.
 */
float FieldActor::get_heading()
{
    LibMatrix44Value matrix;

    vu0_start_microprogram_720_vf5(&rotation);
    matrix_row_vector(matrix, 3).x = 0.0f;
    matrix_row_vector(matrix, 3).y = 0.0f;
    matrix_row_vector(matrix, 3).z = 0.0f;
    matrix_row_vector(matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&matrix);
    FieldVec4B forward(1.0f, 0.0f, 0.0f, 1.0f);
    lib_transform_vector(&matrix, &forward, &forward);
    return atan2f(forward.z, forward.x);
}

/**
 * @brief Copy the position, drop it to the ground unless held, then reset the cached position and motion.
 * @param value Vector to copy, or null to keep the current one.
 */
void FieldActor::set_position(const FieldVec4A* value)
{
    if (value)
    {
        position = *value;
    }

    if (!has_actor_flags(0x202))
    {
        position.y = query_ground_height();
    }

    previous_position = position;
    displacement = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    correction = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Set the actor's rotation, aim its facing along the rotated z axis, and optionally interpolate the turn.
 * @param object Actor to update.
 * @param rotation New rotation.
 * @param duration Interpolation duration; zero updates immediately.
 */
void set_rotation_and_facing(void* object, const FieldVector2624* rotation, float duration)
{
    FieldActor* actor = static_cast<FieldActor*>(object);
    LibMatrix44Value matrix;

    actor->turn_target = *reinterpret_cast<const FieldVec4A*>(rotation);
    vu0_start_microprogram_720_vf5(&actor->turn_target);
    matrix_row_vector(matrix, 3).x = 0.0f;
    matrix_row_vector(matrix, 3).y = 0.0f;
    matrix_row_vector(matrix, 3).z = 0.0f;
    matrix_row_vector(matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&matrix);
    FieldVec4B forward(0.0f, 0.0f, 1.0f, 1.0f);
    lib_transform_vector(&matrix, &forward, &forward);
    actor->facing = reinterpret_cast<const FieldVec4A&>(forward);

    if (duration == 0.0f)
    {
        actor->turn_duration = 0.0f;
        actor->rotation = actor->turn_target;
        set_physics_delay(actor, 2.0f);
    }
    else
    {
        actor->turn_start = actor->rotation;
        actor->turn_duration = duration * actor->turn_duration_scale;
        actor->turn_time = 0.0f;
    }
}

/**
 * @brief Update the actor heading, optionally interpolating it.
 * @param actor Actor whose orientation to update.
 * @param heading Heading in radians.
 * @param duration Interpolation duration; zero updates immediately.
 */
void update_heading(FieldActor* actor, float heading, float duration)
{
    FieldVec4A direction;
    FieldVec4A angles;
    direction.x = -lib_sine(heading);
    direction.y = 0.0f;
    direction.z = lib_cosine(heading);
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    angles.w = 1.0f;
    lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&angles), reinterpret_cast<LibVector4*>(&direction), 0.0f);
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&actor->turn_target), &angles.x);
    actor->facing = direction;

    if (duration == 0.0f)
    {
        actor->turn_duration = 0.0f;
        actor->rotation = actor->turn_target;
        set_physics_delay(actor, 2.0f);
    }
    else
    {
        actor->turn_start = actor->rotation;
        actor->turn_duration = duration * actor->turn_duration_scale;
        actor->turn_time = 0.0f;
    }
}

/**
 * @brief Build the rotation that faces a direction.
 * @param object Unused.
 * @param direction Direction to face.
 * @param rotation Receives the rotation quaternion.
 * @param z_angle Roll around the direction.
 */
void rotation_facing_direction(void* object, const void* direction, float* rotation, float z_angle)
{
    float angles[4];
    angles[0] = 0.0f;
    angles[1] = 0.0f;
    angles[2] = 0.0f;
    angles[3] = 1.0f;
    lib_direction_angles_xz(reinterpret_cast<LibVector4*>(angles), static_cast<const LibVector4*>(direction), z_angle);
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(rotation), angles);
}

/**
 * @brief Turn the actor to face a direction, optionally interpolating it.
 * @param vector Direction to face.
 * @param duration Interpolation duration; zero updates immediately.
 */
void FieldActor::face_direction(const FieldVec4B* vector, float duration)
{
    FieldVec4A direction = *reinterpret_cast<const FieldVec4A*>(vector);
    FieldVec4A angles;
    direction.w = 1.0f;

    if (has_actor_flags(0x2) && has_actor_flags(0x800000))
    {
        direction.y = 0.0f;
    }

    float z_angle = vector->w;
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    angles.w = 1.0f;
    lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&angles), reinterpret_cast<LibVector4*>(&direction), z_angle);
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&turn_target), &angles.x);
    facing = *reinterpret_cast<const FieldVec4A*>(vector);

    if (duration == 0.0f)
    {
        turn_duration = 0.0f;
        rotation = turn_target;
        set_physics_delay(this, 2.0f);
    }
    else
    {
        turn_start = rotation;
        turn_duration = duration * turn_duration_scale;
        turn_time = 0.0f;
    }
}

/**
 * @brief Select the shape layer for the actor's kind and query the scene's ground height at the actor's position.
 * @return Ground height.
 */
float FieldActor::query_ground_height()
{
    FieldLoader* scene = g_field_context_ref->context->loader;
    g_shape_test_mask = actor_kind == 0 ? 2 : 1;
    g_second_shape_test_mask = 0xFF;
    FieldVec4B probe = reinterpret_cast<const FieldVec4B&>(position);
    probe.w = 1.0f;

    if (has_actor_flags(ACTOR_FLAG_AIRBORNE))
    {
        probe.y += 25.0f;
        return scene->ground_height_at(&probe, 0);
    }
    else
    {
        return scene->ground_height_at(&probe, 0);
    }
}

/**
 * @brief Read a transform's position from its combined matrix.
 * @param transform Transform to read.
 * @param position Receives the position, with w set to one.
 */
static inline void field_carrier_position(const LibTransform* transform, FieldVec4B* position)
{
    position->x = transform->base_transform.m[0][3];
    position->y = transform->base_transform.m[1][3];
    position->z = transform->base_transform.m[2][3];
    position->w = 1.0f;
}

/**
 * @brief Measure the vector's squared xyz length.
 * @param v Vector to measure.
 * @return Squared length of the xyz components.
 */
static inline float field_length_squared(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_squared_xyz(&v, &out);
    return out.x;
}

/** @brief Apply the motion step, settle on the ground or follow the carrier, then sync the transform. */
void FieldActor::apply_motion()
{
    FieldVec4B step = reinterpret_cast<const FieldVec4B&>(displacement) + reinterpret_cast<const FieldVec4B&>(correction);
    reinterpret_cast<FieldVec4B&>(position) += step;

    if (!parent)
    {
        if (!field_motion_flag(this, ACTOR_FLAG_ON_EDGE | ACTOR_FLAG_RIGID_BODY))
        {
            float ground;

            if (!field_motion_flag(this, 0x8000000) &&
                (field_length_squared(step) || field_motion_flag(this, ACTOR_FLAG_AIRBORNE | ACTOR_FLAG_SNAP_TO_GROUND) || !actor_kind))
            {
                ground = query_ground_height();
                actor_flags &= ~ACTOR_FLAG_SNAP_TO_GROUND;
            }
            else
            {
                ground = position.y;
            }

            if (field_motion_flag(this, ACTOR_FLAG_FLYING))
            {
                if (ground < position.y)
                {
                    position.y = ground;
                }
            }
            else
            {
                if (field_motion_flag(this, ACTOR_FLAG_AIRBORNE))
                {
                    fall_speed += 0.05f * (980.665f * g_frame_seconds);
                    fall_speed -= 0.01f * fall_speed * field_ticks();
                    float height = previous_position.y + fall_speed * field_ticks();

                    if (height < ground || field_motion_flag(this, ACTOR_FLAG_FALL_THROUGH))
                    {
                        ground = height;
                    }
                    else
                    {
                        fall_speed = -(fall_speed / 32.0f);

                        if (fall_speed < 1.0f)
                        {
                            actor_flags &= ~ACTOR_FLAG_AIRBORNE;
                            fall_speed = 0.0f;
                        }
                    }
                }
                else
                {
                    fall_speed = 0.0f;
                }

                position.y = ground;
            }
        }
    }
    else if (parent_stored_only)
    {
        FieldObject* carrier = parent;
        const LibTransform* transform = static_cast<const LibTransform*>(carrier->transform);
        FieldVec4B carrier_position;

        if ((carrier->type_flags & (FIELD_TYPE_PROXY | FIELD_TYPE_TRACK)) || !transform)
        {
            carrier_position.set(parent->position);
        }
        else
        {
            field_carrier_position(transform, &carrier_position);
        }

        reinterpret_cast<FieldVec4B&>(position).set(carrier_position);
    }

    push_transform();
    reinterpret_cast<FieldVec4B&>(displacement) =
        reinterpret_cast<const FieldVec4B&>(position) - reinterpret_cast<const FieldVec4B&>(previous_position);
}

void load_shape_pair(void* first, void* second);

/**
 * @brief Return a vector's xyz length.
 * @param v Vector to measure.
 * @return Length of the xyz components.
 */
static inline float field_vector_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Test whether the actor's velocity is nonzero.
 * @param actor Actor to test.
 * @return True when x, y or z is nonzero.
 */
static inline bool has_velocity(const FieldActor* actor)
{
    return actor->velocity.x != 0.0f || actor->velocity.y != 0.0f || actor->velocity.z != 0.0f;
}

/**
 * @brief Move the actor's transform to a position and rebuild its matrices.
 * @param actor Actor to move.
 * @param position New position.
 */
static inline void move_transform(FieldActor* actor, const void* position)
{
    actor->transform->set_translation_vector(static_cast<const LibVector4*>(position));
    actor->transform->update_transform_matrix();
    mark_transpose_current(actor->transform);
}

/** @brief Test this frame's motion against the field and the other actors, and keep the part of it that is free. */
void FieldActor::resolve_collisions()
{
    memset(&wall_contact, 0, sizeof(wall_contact));

    if (actor_flags & ACTOR_FLAG_ON_EDGE)
    {
        return;
    }

    actor_flags &= ~(ACTOR_FLAG_PUSHED_OUT | ACTOR_FLAG_DEFLECTED | ACTOR_FLAG_HIT_MAP | ACTOR_FLAG_HIT_OBJECT);
    FieldShapedObject* scene = static_cast<FieldShapedObject*>(g_field_context_ref->context->loader->current_object);

    if (!shape_channel || !scene || field_motion_flag(this, ACTOR_FLAG_NO_COLLISION))
    {
        return;
    }

    if (!scene->shape_channel)
    {
        return;
    }

    u8 blocked;
    g_shape_test_mask = actor_kind == 0 ? 2 : 1;
    g_second_shape_test_mask = 0xFF;
    FieldShapeChannel* channel = scene->shape_channel;
    FieldShapeResource* other = shape_channel->get_shape();
    position.w = 1.0f;
    displacement.w = 1.0f;
    correction.w = 1.0f;
    FieldActor* found;
    FieldVec4B motion = reinterpret_cast<const FieldVec4B&>(displacement) + reinterpret_cast<const FieldVec4B&>(correction);
    FieldVec4B trial_correction(0.0f, 0.0f, 0.0f, 0.0f);
    FieldVec4B trial_position = reinterpret_cast<const FieldVec4B&>(position);

    if (!field_motion_flag(this, ACTOR_FLAG_ON_EDGE | ACTOR_FLAG_FLYING))
    {
        if (field_length_squared(motion))
        {
            FieldVec4B probe = trial_position + motion;
            ResidentContextRef* ref = g_field_context_ref;
            motion.y = ref->context->loader->ground_height_at(&probe, 0) - trial_position.y;

            if (!(ee_abs(motion.y) <= 100.0f))
            {
                motion.y = 0.0f;
            }
        }
        else
        {
            motion.y = 0.0f;
        }
    }

    blocked = test_transform_attachments(reinterpret_cast<FieldMapShapeChannel*>(channel), other, reinterpret_cast<FieldVec4A*>(&trial_position));

    if (blocked)
    {
        const LibShapeTestResult& last = g_last_shape_test;
        g_hit_shape_records = g_shape_test_records;
        FieldVec4B normal = trial_position - reinterpret_cast<const FieldVec4B&>(position);
        lib_normalize4(&normal.x);
        normal *= -last.other_record->half_x;
        normal += trial_position;
        load_shape_pair(last.owner, last.other_owner);
        vu0_load_vf8(&normal);

        if (records_touch(last.record, last.other_record))
        {
            trial_correction = trial_position - reinterpret_cast<const FieldVec4B&>(position);
        }

        actor_flags |= ACTOR_FLAG_PUSHED_OUT;
    }

    FieldVec4B moved = trial_position + motion;
    move_transform(this, &moved);

    if (channel->test_resource(other))
    {
        const FieldVec4B* zero = &FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
        blocked = true;
        g_hit_shape_records = g_shape_test_records;
        trial_correction.set(*zero);
        trial_position.set(position);
    }

    found = 0;
    FieldObjectManager* list = static_cast<FieldObjectManager*>(this->owner);

    if (!blocked)
    {
        found = this;

        if (list->find_overlapping_object(&found))
        {
            blocked = true;
            g_hit_shape_records = g_shape_test_records;
        }
    }
    else
    {
        const FieldActorContact& last = reinterpret_cast<const FieldActorContact&>(g_last_shape_test);
        ground_contact = last;
    }

    if (blocked)
    {
        const FieldVec4B* zero = &FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
        reinterpret_cast<FieldVec4B&>(correction).set(*zero);
        const FieldActorContact& last = reinterpret_cast<const FieldActorContact&>(g_last_shape_test);
        FieldActorContact hit = last;
        FieldVec4B destination = motion + trial_correction;

        if (!field_motion_flag(this, ACTOR_FLAG_ON_EDGE) && query_move(channel, other, reinterpret_cast<const FieldVec4A*>(&trial_position),
                                                             reinterpret_cast<const FieldVec4A*>(&destination), reinterpret_cast<FieldVec4A*>(&motion), &found))
        {
            actor_flags |= ACTOR_FLAG_DEFLECTED;
            reinterpret_cast<FieldVec4B&>(displacement).set(motion);
            const FieldVec4B* zero = &FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
            trial_correction.set(*zero);
        }
        else
        {
            if (found)
            {
                actor_flags |= ACTOR_FLAG_HIT_OBJECT;
            }
            else
            {
                actor_flags |= ACTOR_FLAG_HIT_MAP;
            }

            FieldVec4B step = motion;
            bool moved_any = false;

            if (!field_motion_flag(this, ACTOR_FLAG_FLYING))
            {
                step.y = 0.0f;
            }

            LibVector4 saved[12];
            float length;
            load_shape_pair(hit.owner, hit.other_owner);

            for (;;)
            {
                motion *= 0.5f;
                length = field_vector_length(motion);

                if (length < 10.0f && !blocked && !moved_any)
                {
                    break;
                }

                if (length <= 0.0f)
                {
                    break;
                }

                if (length <= 5.0f)
                {
                    const FieldVec4B* zero = &FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
                    step.set(*zero);
                    motion.set(step);
                }

                moved_any = true;

                if (blocked)
                {
                    step -= motion;
                }
                else
                {
                    step += motion;
                }

                destination = trial_position + step;
                vu0_load_vf8(&destination);
                blocked = records_touch(hit.record, hit.other_record);

                if (blocked)
                {
                    continue;
                }

                vu0_save_vf1_vf9(saved);
                move_transform(this, &destination);
                blocked = channel->test_resource(other);

                if (!blocked)
                {
                    found = this;
                    blocked = list->find_overlapping_object(&found);
                }

                vu0_restore_vf1_vf9(saved);
            }

            bool still = false;

            if (object_id)
            {
                if (!found)
                {
                    still = true;
                }
                else if (found->object_id)
                {
                    still = true;
                }
            }
            else if (!found || (found && !has_velocity(found)))
            {
                still = true;
            }

            bool stuck = moved_any;

            if (!stuck && length == 0.0f)
            {
                stuck = true;
            }

            if (still && blocked && stuck)
            {
                const FieldActorContact& last = reinterpret_cast<const FieldActorContact&>(g_last_shape_test);
                wall_contact = last;

                if (found && !(found->type_flags & FIELD_TYPE_TREASURE_CHEST))
                {
                    step.set(found->position);
                    reinterpret_cast<FieldVec4B&>(displacement) = reinterpret_cast<const FieldVec4B&>(position) - step;
                }
                else
                {
                    FieldVec4B offset(0.0f, 0.0f, 0.0f, 1.0f);
                    float turn = 0.0f;
                    float heading = atan2f(displacement.z, displacement.x);

                    for (; !(turn <= -TWO_PI); turn -= 0.2617994f)
                    {
                        float angle = heading + turn;
                        offset.x = 60.0f * lib_cosine_degree9(angle);
                        offset.z = 60.0f * lib_sine_degree9(angle);
                        trial_position.x = position.x + offset.x;
                        trial_position.y = position.y + offset.y;
                        trial_position.z = position.z + offset.z;
                        trial_position.w = position.w;
                        move_transform(this, &trial_position);
                        blocked = channel->test_resource(other);

                        if (!blocked)
                        {
                            reinterpret_cast<FieldVec4B&>(displacement).set(offset);
                            break;
                        }
                    }

                    if (blocked)
                    {
                        const FieldVec4B* zero = &FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
                        reinterpret_cast<FieldVec4B&>(displacement).set(*zero);
                    }
                }

                displacement.w = 1.0f;
                lib_normalize4(&displacement.x);
                reinterpret_cast<FieldVec4B&>(displacement) *= 5.0f;
            }
            else if (moved_any)
            {
                reinterpret_cast<FieldVec4B&>(displacement).set(step);
            }
            else
            {
                const FieldVec4B* zero = &FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
                reinterpret_cast<FieldVec4B&>(displacement).set(*zero);
            }
        }
    }

    transform->set_translation_vector(reinterpret_cast<const LibVector4*>(&position));
    transform->update_transform_matrix();
    reinterpret_cast<FieldVec4B&>(displacement) += trial_correction;

    if (!field_motion_flag(this, ACTOR_FLAG_FLYING))
    {
        displacement.y = 0.0f;
    }
}

/** @brief Update the base actor and its node list, then advance the turn toward the target rotation. */
void FieldActor::update()
{
    FieldShapedObject::update();
    reinterpret_cast<FieldUpdateList*>(&commands)->update_nodes();

    if (turn_duration == 0.0f)
    {
        return;
    }

    turn_time += g_frame_seconds;
    lib_quaternion_slerp_async(reinterpret_cast<FieldVec4B*>(&rotation), reinterpret_cast<FieldVec4B*>(&turn_start),
                               reinterpret_cast<FieldVec4B*>(&turn_target), turn_time / turn_duration);

    if (!(turn_time < turn_duration))
    {
        turn_duration = 0.0f;
        rotation = turn_target;
    }
}

/** @brief Keep the current position, clear the displacement, correction, turn and flag bit 0, then the commands. */
void FieldActor::stop_motion()
{
    previous_position = position;
    displacement = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    correction = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    turn_duration = 0.0f;
    actor_flags &= ~ACTOR_FLAG_ALPHA_FADING;
    commands.release_nodes();
    commands.delay = 0.0f;
}

inline FieldActorCommandList::~FieldActorCommandList()
{
}

/** @brief Release the shadow, the owned buffer and the camera's hold on this actor, then destroy the command list. */
FieldActor::~FieldActor()
{
    delete motion_track;
    motion_track = 0;

    if (owns_shape_resource && shape_resource)
    {
        ::operator delete(shape_resource);
        shape_resource = 0;
    }

    FieldCamera* camera = g_field_context_ref->context->camera;

    if (camera)
    {
        camera->focus.release_target(this);
    }
}

/** @brief Start with no motion, unit turn scale, no parent, the command list owned by this actor, and the actor type set. */
FieldActor::FieldActor()
{
    commands.actor = this;
    stop_motion();
    actor_flags = 0;
    motion_track = 0;
    talk_script = 0;
    touch_script = 0;
    fall_speed = 0.0f;
    forward_speed = 0;
    actor_kind = 0;
    facing = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    tint_flags = 0;
    parent = 0;
    saved_parent_transform = 0;
    parent_stored_only = 0;
    turn_duration_scale = 1.0f;
    shape_data = 0;
    owns_shape_resource = 0;
    memset(&ground_contact, 0, sizeof(ground_contact));
    memset(parent_entry_name, 0, 0x11);
    type_flags |= FIELD_TYPE_ACTOR;
}
