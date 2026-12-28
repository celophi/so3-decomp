#include "include_asm.h"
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
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/foot_placement.h"

#define PARENT_NAME_LENGTH 16
#define GRAVITY_CM_PER_S2 980.665f
#define FALL_GRAVITY_SCALE 0.05f
#define FALL_DRAG 0.01f
#define FALL_BOUNCE_DIVISOR 32.0f
#define COLLISION_STEP_SCALE 0.5f
#define TURN_PHYSICS_DELAY 2.0f
#define AIRBORNE_PROBE_DROP 25.0f
#define MAX_GROUND_STEP 100.0f
#define SHORT_STEP_LENGTH 10.0f
#define MIN_STEP_LENGTH 5.0f
#define ESCAPE_SPEED 5.0f
#define ESCAPE_RADIUS 60.0f
#define ESCAPE_ANGLE_STEP (PI / 12.0f)

extern const char g_fld_character_cpp_name[];

/** @brief Detach the actor and every actor attached to it, then stop its sounds and queue it for release. */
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
 * @param layer_bits Layer selection the layer came from; only passed down.
 * @param layer Draw layer; zero clears the display manager.
 * @param index Entry index.
 * @param entries Scene entries.
 */
void FieldActor::set_entry_draw_layer(u32 layer_bits, u8 layer, s32 index, LibScene* entries)
{
    LibManagedEntry* entry = &entries->entries[index];

    if (entry->holds_model_entry)
    {
        return;
    }

    if (entry->metadata->kind == LIB_ENTRY_KIND_MODEL)
    {
        LibTransformOwner* model = static_cast<LibTransformOwner*>(entry->handle);

        if (LIB_IS_MODEL_TYPE(model->type_id))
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

    s32 count = lib_get_entry_child_count(entries, index);

    for (s32 i = 0; i < count; i++)
    {
        set_entry_draw_layer(layer_bits, layer, lib_get_entry_child_index(entries, index, i), entries);
    }
}

/**
 * @brief Put a scene entry and its descendants in the draw layer that a flag word selects.
 * @param actor Actor that shows the entry.
 * @param flags Bit 0 clears the layer; otherwise the lowest set bit above it selects layer 1 to 31.
 * @param index Entry index.
 * @param entries Scene entries.
 */
static inline void select_entry_draw_layer(FieldActor* actor, u32 flags, s32 index, LibScene* entries)
{
    if (flags & 1)
    {
        actor->set_entry_draw_layer(0, 0, index, entries);
        return;
    }

    u32 bits = flags >> 1;

    if (bits == 0)
    {
        return;
    }

    u8 layer;

    for (layer = 1; layer <= LIB_DRAW_LAYER_COUNT; layer++)
    {
        if (bits & 1)
        {
            break;
        }

        bits >>= 1;
    }

    actor->set_entry_draw_layer(flags >> 1, layer, index, entries);
}

/**
 * @brief Put a scene entry's model and every descendant's model in the draw layer that a flag word selects.
 * @param flags Bit 0 clears the layer; otherwise the lowest set bit above it selects layer 1 to 31.
 * @param index Entry index.
 * @param entries Scene entries.
 */
void FieldActor::set_entry_draw_layers(u32 flags, s32 index, LibScene* entries)
{
    select_entry_draw_layer(this, flags, index, entries);
}

/**
 * @brief Put the actor's scene entry and its descendants in a draw layer.
 * @param flags Bit 0 clears the layer; otherwise the lowest set bit above it selects layer 1 to 31.
 */
void FieldActor::set_draw_layers(u32 flags)
{
    LibScene* entries = scene;
    select_entry_draw_layer(this, flags, lib_find_entry_index(entries, transform), entries);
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

/**
 * @brief Read the position a matrix moves the origin to.
 * @param matrix Matrix to read.
 * @param position Receives x, y and z; w is left alone.
 */
static inline void read_matrix_position(const LibMatrix44Value& matrix, FieldVec4A* position)
{
    position->x = matrix.m[0][3];
    position->y = matrix.m[1][3];
    position->z = matrix.m[2][3];
}

/**
 * @brief Copy the actor's position, rotation and scale to its transform.
 * @param actor Actor with a transform.
 */
static inline void push_placement(FieldActor* actor)
{
    actor->transform->set_translation_vector(reinterpret_cast<LibVector4*>(&actor->position));
    actor->transform->set_orientation(reinterpret_cast<LibVector4*>(&actor->rotation));
    actor->transform->set_scale_vector(reinterpret_cast<LibVector4*>(&actor->scale));
}

/**
 * @brief Attach an actor to a parent, or detach it, keeping its position, rotation and scale.
 * @param parent New parent, or null to detach.
 * @param name Name of the parent's entry to attach to, or null or empty for its own transform.
 * @param force Nonzero to attach again to the same parent, without converting the placement to the parent's space.
 * @param follow_position Nonzero to follow the parent's position each frame instead of attaching the transform.
 * @return 1 when done, 0 when the actor has no transform or the parent has no such entry.
 */
s32 FieldActor::attach_to_parent(FieldObject* parent, const char* name, s32 force, s32 follow_position)
{
    FieldObject* previous = this->parent;

    if (previous == parent && !force)
    {
        return 1;
    }

    if (parent && !follow_position && !this->transform)
    {
        return 0;
    }

    if (parent)
    {
        this->parent = parent;

        if (follow_position)
        {
            follows_parent_position = 1;
        }
        else
        {
            if (this->parent && !force)
            {
                read_matrix_position(this->transform->transform, &position);
                position.w = 1.0f;
            }

            follows_parent_position = 0;
            LibTransform* point;

            if (!name || !name[0])
            {
                point = parent->transform;
            }
            else
            {
                memcpy(parent_entry_name, name, PARENT_NAME_LENGTH);
                parent_entry_name[PARENT_NAME_LENGTH] = 0;

                if (!parent->scene)
                {
                    return 0;
                }

                point = static_cast<LibTransform*>(lib_find_named_entry(parent->scene, parent_entry_name));

                if (!point)
                {
                    this->parent = 0;
                    debug_warn_named(g_field_context_ref->context->debug_state, FIELD_WARNING_ATTACH_ENTRY_NOT_FOUND, parent_entry_name);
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
                read_matrix_position(matrix, &position);
                lib_matrix_to_quaternion(reinterpret_cast<FieldVec4B*>(&rotation), &matrix);
            }

            saved_parent_transform = this->transform->parent_transform;
            this->transform->parent_transform = point;
            push_placement(this);
            LibTransform* transform = this->transform;
            transform->transform_dirty = 1;
            transform->matrix_ready = 0;
            transform->matrix_changed = 0;
            this->transform->update_transform_matrix();
        }
    }
    else
    {
        if (previous && !follows_parent_position && this->transform)
        {
            if (!this->transform->matrix_ready)
            {
                this->transform->update_transform_matrix();
            }

            read_matrix_position(this->transform->transform, &position);
            position.w = 1.0f;
            lib_matrix_to_quaternion(reinterpret_cast<FieldVec4B*>(&rotation), this->transform->get_transform_matrix());
            this->transform->parent_transform = saved_parent_transform;
            push_placement(this);
            this->transform->update_transform_matrix();
        }

        saved_parent_transform = 0;
        this->parent = 0;
        follows_parent_position = 0;
    }

    return 1;
}

/** @brief Run the actor's touch script. */
void FieldActor::run_touch_script()
{
    g_field_context_ref->context->script->select_packet(touch_script, OBJECT_SCRIPT_PACKET(object_id, SCRIPT_PACKET_TOUCH));
}

/** @brief Run the actor's talk script, then set ACTOR_FLAG_IN_EVENT. */
void FieldActor::run_event_script()
{
    g_field_context_ref->context->script->select_packet(talk_script, OBJECT_SCRIPT_PACKET(object_id, SCRIPT_PACKET_EVENT));
    actor_flags |= ACTOR_FLAG_IN_EVENT;
}

/** @brief Load the actor's current resource again. */
void FieldActor::reload_resource()
{
    load_resource(resource_key);
}

/**
 * @brief Load the actor resource through the base, make sure the motion track exists and apply the actor's 'ATRC'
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
        motion_track = ::new (569, g_fld_character_cpp_name) FieldActorMotionTrack;
    }

    if (!motion_track)
    {
        debug_report_error(572, g_fld_character_cpp_name, 0xA07D, 0, 0, 0, 0);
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
 * @brief Load the base object again and reattach the actor to its parent.
 * @return One on success, zero when the loading or the reattachment fails.
 */
s32 FieldActor::reload()
{
    if (!FieldObject::reload())
    {
        return 0;
    }

    if (parent && !attach_to_parent(parent, parent_entry_name, 1, follows_parent_position))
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

/**
 * @brief Restore the saved parent transform, unload the base object, delete the motion track and free the owned
 *        shape resource.
 * @param mode Release mode; the release ring passes zero, and only then is the motion track deleted.
 */
void FieldActor::unload(s32 mode)
{
    if (parent && transform)
    {
        transform->parent_transform = saved_parent_transform;
        saved_parent_transform = 0;
    }

    FieldShapedObject::unload(mode);

    if (!mode && motion_track)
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

/**
 * @brief Return the receiver's heading.
 * @return Heading in radians, from its rotation applied to the x axis.
 */
float FieldActor::get_heading()
{
    LibMatrix44Value matrix;
    quaternion_matrix(&matrix, &rotation);
    FieldVec4B forward(1.0f, 0.0f, 0.0f, 1.0f);
    lib_transform_vector(&matrix, &forward, &forward);
    return atan2f(forward.z, forward.x);
}

/**
 * @brief Copy the position, drop it to the ground unless the actor flies or is on an edge, then
 *        reset the previous position and the motion.
 * @param new_position New position, or null to keep the current one.
 */
void FieldActor::set_position(const FieldVec4A* new_position)
{
    if (new_position)
    {
        position = *new_position;
    }

    if (!has_actor_flags(ACTOR_FLAG_ON_EDGE | ACTOR_FLAG_FLYING))
    {
        position.y = query_ground_height();
    }

    previous_position = position;
    displacement = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    correction = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Start the turn to turn_target.
 * @param actor Actor to turn.
 * @param duration Turn duration in seconds before turn_duration_scale; zero turns immediately.
 */
static inline void start_turn(FieldActor* actor, float duration)
{
    if (duration == 0.0f)
    {
        actor->turn_duration = 0.0f;
        actor->rotation = actor->turn_target;
        set_physics_delay(actor, TURN_PHYSICS_DELAY);
    }
    else
    {
        actor->turn_start.set(actor->rotation);
        actor->turn_duration = duration * actor->turn_duration_scale;
        actor->turn_time = 0.0f;
    }
}

/**
 * @brief Build the rotation that faces a direction.
 * @param direction Direction to face.
 * @param rotation Receives the rotation quaternion.
 * @param z_angle Roll around the direction.
 */
static inline void direction_to_rotation(const FieldVec4B* direction, FieldVec4B* rotation, float z_angle)
{
    FieldVec4A angles(0.0f, 0.0f, 0.0f, 1.0f);
    lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&angles), reinterpret_cast<const LibVector4*>(direction), z_angle);
    lib_quaternion_from_euler(rotation, &angles.x);
}

/**
 * @brief Set the actor's rotation, aim its facing along the rotated z axis, and optionally interpolate the turn.
 * @param new_rotation New rotation.
 * @param duration Turn duration; zero turns immediately.
 */
void FieldActor::set_rotation_and_facing(const FieldVec4A* new_rotation, float duration)
{
    LibMatrix44Value matrix;

    turn_target.set(*new_rotation);
    quaternion_matrix(&matrix, &turn_target);
    FieldVec4B forward(0.0f, 0.0f, 1.0f, 1.0f);
    lib_transform_vector(&matrix, &forward, &forward);
    facing = forward;
    start_turn(this, duration);
}

/**
 * @brief Turn the actor to a heading, optionally interpolating it.
 * @param heading Heading in radians.
 * @param duration Turn duration; zero turns immediately.
 */
void FieldActor::set_heading(float heading, float duration)
{
    FieldVec4B direction;
    direction.x = -lib_sine(heading);
    direction.y = 0.0f;
    direction.z = lib_cosine(heading);
    direction_to_rotation(&direction, &turn_target, 0.0f);
    facing = direction;
    start_turn(this, duration);
}

/**
 * @brief Build the rotation that faces a direction.
 * @param direction Direction to face.
 * @param rotation Receives the rotation quaternion.
 * @param z_angle Roll around the direction.
 */
void FieldActor::rotation_facing_direction(const FieldVec4B* direction, FieldVec4B* rotation, float z_angle)
{
    direction_to_rotation(direction, rotation, z_angle);
}

/**
 * @brief Turn the actor to face a direction, optionally interpolating it.
 * @param direction Direction to face; w is the roll around it.
 * @param duration Turn duration; zero turns immediately.
 */
void FieldActor::face_direction(const FieldVec4B* direction, float duration)
{
    FieldVec4B heading = *direction;
    heading.w = 1.0f;

    if (has_actor_flags(ACTOR_FLAG_FLYING) && has_actor_flags(ACTOR_FLAG_LEVEL_FACING))
    {
        heading.y = 0.0f;
    }

    direction_to_rotation(&heading, &turn_target, direction->w);
    facing = *direction;
    start_turn(this, duration);
}

/**
 * @brief Select the shapes that block an actor of this kind for the next shape tests.
 * @param actor Actor to test.
 */
static inline void select_blocking_shapes(const FieldActor* actor)
{
    g_shape_test_mask = actor->actor_kind == ACTOR_KIND_PLAYER ? SHAPE_MASK_PLAYER : SHAPE_MASK_NON_PLAYER;
    g_second_shape_test_mask = SHAPE_MASK_ALL;
}

/**
 * @brief Query the scene's ground height under the actor, from 25 units lower (the y axis points down) while it is airborne.
 * @return Ground height.
 */
float FieldActor::query_ground_height()
{
    FieldLoader* scene = g_field_context_ref->context->loader;
    select_blocking_shapes(this);
    FieldVec4B probe = position;
    probe.w = 1.0f;

    if (has_actor_flags(ACTOR_FLAG_AIRBORNE))
    {
        probe.y += AIRBORNE_PROBE_DROP;
        return scene->ground_height_at(&probe, 0);
    }
    else
    {
        return scene->ground_height_at(&probe, 0);
    }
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

/**
 * @brief Speed up an airborne actor's fall and move it down, or land it when it reaches the ground.
 *
 * FALL_GRAVITY_SCALE is 3/60: the 1/60 makes it a speed per tick, and the 3 makes gravity three times the real one. The
 * bounce's speed is negative after any fall, so it always counts as slow enough to land.
 * @param actor Actor to move.
 * @param height In: ground height. Out: height to put the actor at. The y axis points down.
 */
static inline void fall(FieldActor* actor, float& height)
{
    actor->fall_speed += FALL_GRAVITY_SCALE * (GRAVITY_CM_PER_S2 * g_frame_seconds);
    actor->fall_speed -= FALL_DRAG * actor->fall_speed * field_ticks();
    float fallen = actor->previous_position.y + actor->fall_speed * field_ticks();

    if (fallen < height || field_motion_flag(actor, ACTOR_FLAG_FALL_THROUGH))
    {
        height = fallen;
    }
    else
    {
        actor->fall_speed = -(actor->fall_speed / FALL_BOUNCE_DIVISOR);

        if (actor->fall_speed < 1.0f)
        {
            actor->actor_flags &= ~ACTOR_FLAG_AIRBORNE;
            actor->fall_speed = 0.0f;
        }
    }
}

/** @brief Apply the motion step, settle on the ground or follow the carrier, then sync the transform. */
void FieldActor::apply_motion()
{
    FieldVec4B step = displacement + correction;
    position += step;

    if (!parent)
    {
        if (!field_motion_flag(this, ACTOR_FLAG_ON_EDGE | ACTOR_FLAG_RIGID_BODY))
        {
            float ground;

            if (!field_motion_flag(this, ACTOR_FLAG_IGNORE_GROUND) &&
                (field_length_squared(step) || field_motion_flag(this, ACTOR_FLAG_AIRBORNE | ACTOR_FLAG_SNAP_TO_GROUND) ||
                 actor_kind == ACTOR_KIND_PLAYER))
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
                    fall(this, ground);
                }
                else
                {
                    fall_speed = 0.0f;
                }

                position.y = ground;
            }
        }
    }
    else if (follows_parent_position)
    {
        FieldObject* carrier = parent;
        const LibTransform* transform = carrier->transform;
        FieldVec4B carrier_position;

        if ((carrier->type_flags & (FIELD_TYPE_PROXY | FIELD_TYPE_TRACK)) || !transform)
        {
            carrier_position.set(parent->position);
        }
        else
        {
            field_transform_position(transform, &carrier_position);
        }

        position = carrier_position;
    }

    push_transform();
    reinterpret_cast<FieldVec4B&>(displacement) = position - previous_position;
}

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
 * @brief Test whether the actor is trying to move, even if something holds it back.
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

/**
 * @brief Return a zero vector, which the default argument makes in the caller.
 * @param zero Vector to return.
 * @return The vector.
 */
static inline const FieldVec4B& zero_vector(const FieldVec4B& zero = FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f))
{
    return zero;
}

/**
 * @brief Get the last shape test's whole contact.
 * @return The contact.
 */
static inline const FieldActorContact& last_contact()
{
    return reinterpret_cast<const FieldActorContact&>(g_last_shape_test);
}

/**
 * @brief Look for a spot free of map shapes on a circle around the actor, in 15-degree steps from its direction of
 *        motion, and make the way there its displacement.
 * @param actor Actor to move; its transform is left at the last spot tested.
 * @param map_channel Shapes of the map.
 * @param shape Shape of the actor.
 * @param trial_position Receives the last spot tested.
 * @param offset Way to the spot; y must be zero and w one.
 * @param blocked Receives zero when a free spot is found.
 */
static inline void step_around_obstacle(FieldActor* actor, FieldShapeChannel* map_channel, FieldShapeResource* shape,
                                        FieldVec4B& trial_position, FieldVec4B& offset, u8& blocked)
{
    float turn = 0.0f;
    float heading = atan2f(actor->displacement.z, actor->displacement.x);

    for (; !(turn <= -TWO_PI); turn -= ESCAPE_ANGLE_STEP)
    {
        float angle = heading + turn;
        offset.x = ESCAPE_RADIUS * lib_cosine_degree9(angle);
        offset.z = ESCAPE_RADIUS * lib_sine_degree9(angle);
        trial_position.x = actor->position.x + offset.x;
        trial_position.y = actor->position.y + offset.y;
        trial_position.z = actor->position.z + offset.z;
        trial_position.w = actor->position.w;
        move_transform(actor, &trial_position);
        blocked = map_channel->test_resource(shape);

        if (!blocked)
        {
            actor->displacement = offset;
            break;
        }
    }
}

/**
 * @brief Make a step follow the ground, unless the ground is too far up or down.
 * @param destination Where the step leads.
 * @param start Where the step starts.
 * @param motion Step; its y is set to reach the ground, or to zero.
 */
static inline void follow_ground(const FieldVec4B& destination, const FieldVec4B& start, FieldVec4B& motion)
{
    ResidentContextRef* ref = g_field_context_ref;
    motion.y = ref->context->loader->ground_height_at(&destination, 0) - start.y;

    if (!(ee_abs(motion.y) <= MAX_GROUND_STEP))
    {
        motion.y = 0.0f;
    }
}

/**
 * @brief Check whether what blocks the actor is there to stay: the player (id 0) waits for an actor that is trying to
 *        move, and everyone else waits for the player.
 * @param actor Blocked actor.
 * @param obstacle Actor in the way, or null for the map.
 * @param stays Receives true when the actor has to find another way.
 */
static inline void check_obstacle_stays(const FieldActor* actor, FieldActor* const& obstacle, bool& stays)
{
    stays = false;

    if (actor->object_id)
    {
        if (!obstacle)
        {
            stays = true;
        }
        else if (obstacle->object_id)
        {
            stays = true;
        }
    }
    else if (!obstacle || (obstacle && !has_velocity(obstacle)))
    {
        stays = true;
    }
}

/** @brief Test this frame's motion against the field and the other actors, and keep the part of it that is free. */
void FieldActor::resolve_collisions()
{
    memset(&stuck_contact, 0, sizeof(stuck_contact));

    if (actor_flags & ACTOR_FLAG_ON_EDGE)
    {
        return;
    }

    actor_flags &= ~(ACTOR_FLAG_MOVED_BY_MAP | ACTOR_FLAG_DEFLECTED | ACTOR_FLAG_HIT_MAP | ACTOR_FLAG_HIT_OBJECT);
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
    select_blocking_shapes(this);
    FieldShapeChannel* map_channel = scene->shape_channel;
    FieldShapeResource* shape = shape_channel->get_shape();
    position.w = 1.0f;
    displacement.w = 1.0f;
    correction.w = 1.0f;
    FieldActor* obstacle;
    FieldVec4B motion = displacement + correction;
    FieldVec4B trial_correction(0.0f, 0.0f, 0.0f, 0.0f);
    FieldVec4B trial_position = position;

    if (!field_motion_flag(this, ACTOR_FLAG_ON_EDGE | ACTOR_FLAG_FLYING))
    {
        if (field_length_squared(motion))
        {
            FieldVec4B probe = trial_position + motion;
            follow_ground(probe, trial_position, motion);
        }
        else
        {
            motion.y = 0.0f;
        }
    }

    blocked = carry_point_with_map_shape(static_cast<FieldMapShapeChannel*>(map_channel), shape, reinterpret_cast<FieldVec4A*>(&trial_position));

    if (blocked)
    {
        const LibShapeTestResult& last = g_last_shape_test;
        g_hit_shape_records = g_shape_test_records;
        FieldVec4B normal = trial_position - position;
        lib_normalize4(&normal.x);
        normal *= -last.other_record->half_x;
        normal += trial_position;
        last.owner->load_shape_pair(last.other_owner);
        vu0_load_vf8(&normal);

        if (records_touch(last.record, last.other_record))
        {
            trial_correction = trial_position - position;
        }

        actor_flags |= ACTOR_FLAG_MOVED_BY_MAP;
    }

    FieldVec4B moved = trial_position + motion;
    move_transform(this, &moved);

    if (map_channel->test_resource(shape))
    {
        blocked = true;
        g_hit_shape_records = g_shape_test_records;
        trial_correction.set(zero_vector());
        trial_position.set(position);
    }

    obstacle = 0;
    FieldObjectManager* objects = static_cast<FieldObjectManager*>(this->owner);

    if (!blocked)
    {
        obstacle = this;

        if (objects->find_overlapping_object(&obstacle))
        {
            blocked = true;
            g_hit_shape_records = g_shape_test_records;
        }
    }
    else
    {
        map_contact = last_contact();
    }

    if (blocked)
    {
        correction = zero_vector();
        FieldActorContact hit = last_contact();
        FieldVec4B destination = motion + trial_correction;

        if (!field_motion_flag(this, ACTOR_FLAG_ON_EDGE) &&
            query_move(map_channel, shape, reinterpret_cast<const FieldVec4A*>(&trial_position),
                       reinterpret_cast<const FieldVec4A*>(&destination), reinterpret_cast<FieldVec4A*>(&motion), &obstacle))
        {
            actor_flags |= ACTOR_FLAG_DEFLECTED;
            displacement = motion;
            trial_correction.set(zero_vector());
        }
        else
        {
            if (obstacle)
            {
                actor_flags |= ACTOR_FLAG_HIT_OBJECT;
            }
            else
            {
                actor_flags |= ACTOR_FLAG_HIT_MAP;
            }

            FieldVec4B step = motion;
            bool stepped = false;

            if (!field_motion_flag(this, ACTOR_FLAG_FLYING))
            {
                step.y = 0.0f;
            }

            LibVector4 saved_registers[12];
            float length;
            hit.owner->load_shape_pair(hit.other_owner);

            // Halve the motion each time, stepping back while something is in the way and forward while nothing is.
            for (;;)
            {
                motion *= COLLISION_STEP_SCALE;
                length = field_vector_length(motion);

                if (length < SHORT_STEP_LENGTH && !blocked && !stepped)
                {
                    break;
                }

                if (length <= 0.0f)
                {
                    break;
                }

                if (length <= MIN_STEP_LENGTH)
                {
                    step.set(zero_vector());
                    motion.set(step);
                }

                stepped = true;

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

                vu0_save_vf1_vf9(saved_registers);
                move_transform(this, &destination);
                blocked = map_channel->test_resource(shape);

                if (!blocked)
                {
                    obstacle = this;
                    blocked = objects->find_overlapping_object(&obstacle);
                }

                vu0_restore_vf1_vf9(saved_registers);
            }

            bool obstacle_stays;
            check_obstacle_stays(this, obstacle, obstacle_stays);

            bool stuck = stepped;

            if (!stuck && length == 0.0f)
            {
                stuck = true;
            }

            if (obstacle_stays && blocked && stuck)
            {
                stuck_contact = last_contact();

                if (obstacle && !(obstacle->type_flags & FIELD_TYPE_TREASURE_CHEST))
                {
                    step.set(obstacle->position);
                    reinterpret_cast<FieldVec4B&>(displacement) = position - step;
                }
                else
                {
                    FieldVec4B offset(0.0f, 0.0f, 0.0f, 1.0f);
                    step_around_obstacle(this, map_channel, shape, trial_position, offset, blocked);

                    if (blocked)
                    {
                        displacement = zero_vector();
                    }
                }

                displacement.w = 1.0f;
                lib_normalize4(&displacement.x);
                displacement *= ESCAPE_SPEED;
            }
            else if (stepped)
            {
                displacement = step;
            }
            else
            {
                displacement = zero_vector();
            }
        }
    }

    transform->set_translation_vector(reinterpret_cast<const LibVector4*>(&position));
    transform->update_transform_matrix();
    displacement += trial_correction;

    if (!field_motion_flag(this, ACTOR_FLAG_FLYING))
    {
        displacement.y = 0.0f;
    }
}

/** @brief Update the base object and run the queued commands, then advance the turn toward the target rotation. */
void FieldActor::update()
{
    FieldShapedObject::update();
    commands.update_nodes();

    if (turn_duration == 0.0f)
    {
        return;
    }

    turn_time += g_frame_seconds;
    lib_quaternion_slerp_async(reinterpret_cast<FieldVec4B*>(&rotation), &turn_start, &turn_target, turn_time / turn_duration);

    if (!(turn_time < turn_duration))
    {
        turn_duration = 0.0f;
        rotation = turn_target;
    }
}

/** @brief Keep the current position, clear the displacement, correction, turn and alpha fade, then the commands. */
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

/** @brief Release the motion track, the owned shape resource and the camera's hold on this actor, then destroy the command list. */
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
    actor_kind = ACTOR_KIND_PLAYER;
    facing = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    footprint_flags = 0;
    parent = 0;
    saved_parent_transform = 0;
    follows_parent_position = 0;
    turn_duration_scale = 1.0f;
    shape_data = 0;
    owns_shape_resource = 0;
    memset(&map_contact, 0, sizeof(map_contact));
    memset(parent_entry_name, 0, PARENT_NAME_LENGTH + 1);
    type_flags |= FIELD_TYPE_ACTOR;
}
