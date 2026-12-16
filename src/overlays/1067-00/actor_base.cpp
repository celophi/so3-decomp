#include "include_asm.h"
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
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/color_model.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/vector_load_vu0.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/actor_base.h"

// TODO: The transitions inline all six Lib base destructors, and so does the unit's ~LibTransformOwner copy.
#pragma inline_depth(6)

extern "C" void func_4CEE30(float* vector);

/**
 * @brief Run the base handler.
 * @param other Other object.
 * @return Status result.
 */
s32 FieldClass152430::func_00204480(void* other)
{
    return FieldClass151510::func_00204480(other);
}

/** @brief Detach the actor and every actor attached to it, then run the base handler. */
void FieldClass152430::func_001DD7B0()
{
    func_00226CC0(this, 0, 0, 0, false);
    FieldClass150060* head = (FieldClass150060*)g_field_context_ref->context->unk04;
    FieldClass150060* current = head;

    while (true)
    {
        current = current->unk08;

        if (head == current)
        {
            break;
        }

        FieldClass152430* actor = static_cast<FieldClass152430*>(current);

        if (actor->unk78 & 0x2)
        {

            if (actor->test_unk148() && this == actor->unk148)
            {
                func_00226CC0(actor, 0, 0, 0, false);
            }
        }
    }

    FieldClass150F90::func_001DD7B0();
}

/**
 * @brief Put a scene entry's model and every descendant's model in a draw layer.
 * @param object Receiver, passed down unchanged.
 * @param bits Remaining flag bits, passed down unchanged.
 * @param bucket Draw layer; zero clears the display manager.
 * @param index Entry index.
 * @param table Scene with the entries.
 */
extern "C" void func_00226A50(void* object, u32 bits, u8 bucket, s32 index, void* table)
{
    LibEntryManager* manager = static_cast<LibEntryManager*>(table);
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
            model->layer = bucket;

            if (bucket)
            {
                model->display_manager = reinterpret_cast<LibSceneLayerTable*>(g_renderer)->get_display_manager(bucket);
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
        func_00226A50(object, bits, bucket, lib_get_entry_child_index(manager, index, i), table);
    }
}

/**
 * @brief Forward a flag word to func_00226A50: bit 0 passes bucket zero, otherwise the lowest set bit above bit 0
 * gives a bucket from 1 to 32.
 * @param object Receiver.
 * @param flags Flag word.
 * @param index Entry index.
 * @param table Entry table.
 */
extern "C" void func_00226B90(void* object, u32 flags, s32 index, void* table)
{
    if (flags & 1)
    {
        func_00226A50(object, 0, 0, index, table);
        return;
    }

    u32 bits = flags >> 1;

    if (bits == 0)
    {
        return;
    }

    u8 bucket;

    for (bucket = 1; bucket <= 32; bucket++)
    {
        if (bits & 1)
        {
            break;
        }

        bits >>= 1;
    }

    func_00226A50(object, flags >> 1, bucket, index, table);
}

/**
 * @brief Forward a flag word to func_00226A50 with the actor's entry: bit 0 passes bucket zero, otherwise the lowest
 * set bit above bit 0 gives a bucket from 1 to 32.
 * @param flags Flag word.
 */
void FieldClass152430::func_00226C10(u32 flags)
{
    void* table = unk7c;
    s32 index = lib_find_entry_index(static_cast<LibEntryManager*>(table), unk80);

    if (flags & 1)
    {
        func_00226A50(this, 0, 0, index, table);
        return;
    }

    u32 bits = flags >> 1;

    if (bits == 0)
    {
        return;
    }

    u8 bucket;

    for (bucket = 1; bucket <= 32; bucket++)
    {
        if (bits & 1)
        {
            break;
        }

        bits >>= 1;
    }

    func_00226A50(this, flags >> 1, bucket, index, table);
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
 * @brief Attach an actor to a parent, or detach it, keeping its position, rotation and scale.
 * @param actor Actor to attach.
 * @param parent New parent, or null to detach.
 * @param name Name of the parent's entry to attach to, or null or empty for its own transform.
 * @param force Nonzero to attach again to the same parent, without converting the placement to the parent's space.
 * @param keep_offset Nonzero to store the parent only, leaving the transform alone.
 * @return 1 when done, 0 when the actor has no transform or the parent has no such entry.
 */
extern "C" s32 func_00226CC0(FieldClass152430* actor, FieldFlaggedListObject* parent, const char* name, s32 force, s32 keep_offset)
{
    void* previous = actor->unk148;

    if (previous == parent && !force)
    {
        return 1;
    }

    if (parent && !keep_offset && !actor->unk80)
    {
        return 0;
    }

    if (parent)
    {
        actor->unk148 = parent;

        if (keep_offset)
        {
            actor->unk2e2_0 = 1;
        }
        else
        {
            if (actor->unk148 && !force)
            {
                LibTransform* transform = static_cast<LibTransform*>(actor->unk80);
                actor->unk20.x = transform->transform.m[0][3];
                actor->unk20.y = transform->transform.m[1][3];
                actor->unk20.z = transform->transform.m[2][3];
                actor->unk20.w = 1.0f;
            }

            actor->unk2e2_0 = 0;
            LibTransform* point;

            if (!name || !name[0])
            {
                point = static_cast<LibTransform*>(reinterpret_cast<FieldClass150F90*>(parent)->unk80);
            }
            else
            {
                memcpy_guess(actor->unk150, name, 16);
                actor->unk150[16] = 0;

                if (!parent->unk7c)
                {
                    return 0;
                }

                point = static_cast<LibTransform*>(lib_find_named_entry(static_cast<LibEntryManager*>(parent->unk7c), actor->unk150));

                if (!point)
                {
                    actor->unk148 = 0;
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

                func_004CF1C0(&point->base_transform, &matrix);

                if (!static_cast<LibTransform*>(actor->unk80)->matrix_ready)
                {
                    static_cast<LibTransform*>(actor->unk80)->update_transform_matrix();
                }

                assign_matrix_rows(matrix, func_004CF7C0(matrix, *static_cast<LibTransform*>(actor->unk80)->get_transform_matrix()));
                actor->unk20.x = matrix.m[0][3];
                actor->unk20.y = matrix.m[1][3];
                actor->unk20.z = matrix.m[2][3];
                lib_matrix_to_quaternion(reinterpret_cast<FieldVec4B*>(&actor->unk30), &matrix);
            }

            actor->unk14c = static_cast<LibTransform*>(actor->unk80)->parent_transform;
            static_cast<LibTransform*>(actor->unk80)->parent_transform = point;
            static_cast<LibTransform*>(actor->unk80)->set_translation_vector(reinterpret_cast<LibVector4*>(&actor->unk20));
            static_cast<LibTransform*>(actor->unk80)->set_orientation(reinterpret_cast<LibVector4*>(&actor->unk30));
            static_cast<LibTransform*>(actor->unk80)->set_scale_vector(reinterpret_cast<LibVector4*>(&actor->unk40));
            LibTransform* transform = static_cast<LibTransform*>(actor->unk80);
            transform->transform_dirty = 1;
            transform->matrix_ready = 0;
            transform->unk51 = 0;
            static_cast<LibTransform*>(actor->unk80)->update_transform_matrix();
        }
    }
    else
    {
        if (previous && !actor->unk2e2_0 && actor->unk80)
        {
            if (!static_cast<LibTransform*>(actor->unk80)->matrix_ready)
            {
                static_cast<LibTransform*>(actor->unk80)->update_transform_matrix();
            }

            LibTransform* transform = static_cast<LibTransform*>(actor->unk80);
            actor->unk20.x = transform->transform.m[0][3];
            actor->unk20.y = transform->transform.m[1][3];
            actor->unk20.z = transform->transform.m[2][3];
            actor->unk20.w = 1.0f;
            lib_matrix_to_quaternion(reinterpret_cast<FieldVec4B*>(&actor->unk30), static_cast<LibTransform*>(actor->unk80)->get_transform_matrix());
            static_cast<LibTransform*>(actor->unk80)->parent_transform = actor->unk14c;
            static_cast<LibTransform*>(actor->unk80)->set_translation_vector(reinterpret_cast<LibVector4*>(&actor->unk20));
            static_cast<LibTransform*>(actor->unk80)->set_orientation(reinterpret_cast<LibVector4*>(&actor->unk30));
            static_cast<LibTransform*>(actor->unk80)->set_scale_vector(reinterpret_cast<LibVector4*>(&actor->unk40));
            static_cast<LibTransform*>(actor->unk80)->update_transform_matrix();
        }

        actor->unk14c = 0;
        actor->unk148 = 0;
        actor->unk2e2_0 = 0;
    }

    return 1;
}

/**
 * @brief Pass the actor's display offset and a packet word built from its key to the field display.
 * @param actor Actor receiver.
 */
extern "C" void func_00227090(FieldClass152430* actor)
{
    reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38)->func_0021DC60(actor->unk200, (actor->unk70 << 16) | 0x204);
}

/** @brief Jump the field script to the actor's script offset with its event packet, then set flag 0x40. */
void FieldClass152430::func_002270D0()
{
    reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38)
        ->func_0021DC60(unk1fc, (unk70 << 16) | 0x203);
    unk204 |= 0x40;
}

void func_00227130(void* object)
{
    FieldClass150F90* actor = static_cast<FieldClass150F90*>(object);
    actor->func_00204A10(actor->unk74);
}

/**
 * @brief Load the actor resource through the base, make sure the motion list exists and apply the actor's 'ATRC'
 *        resource.
 * @param key Resource key, or -1.
 * @return One on success, zero otherwise.
 */
s32 FieldClass152430::func_00204A10(s32 key)
{
    if (!FieldClass151510::func_00204A10(key))
    {
        return 0;
    }

    if (!unk144)
    {
        unk144 = new FieldClass15B890;
    }

    void* resource = func_00201EA0(g_field_context_ref->context->unk2c, 'ATRC', key, &unk2e1);

    if (resource)
    {
        func_0020BF50(resource);
    }

    return 1;
}

/**
 * @brief Run the base handler, reattach the actor to its parent and rebuild the saved motion tracks.
 * @return One on success, zero when the base handler or the reattachment fails.
 */
s32 FieldClass152430::func_00205140()
{
    if (!FieldClass150F90::func_00205140())
    {
        return 0;
    }

    if (unk148 && !func_00226CC0(this, static_cast<FieldFlaggedListObject*>(unk148), unk150, 1, unk2e2_0))
    {
        return 0;
    }

    if (unk144)
    {
        static_cast<FieldClass15B890*>(unk144)->func_002DBC50();
    }

    return 1;
}

/**
 * @brief Restore the saved parent transform, run the base handler, save the motion tracks and free the owned buffer.
 * @param value Release mode; the release ring passes zero, and only then are the tracks saved.
 */
void FieldClass152430::func_00204E40(s32 value)
{
    if (unk148 && unk80)
    {
        static_cast<LibTransform*>(unk80)->parent_transform = unk14c;
        unk14c = 0;
    }

    FieldClass151510::func_00204E40(value);

    if (!value && unk144)
    {
        static_cast<FieldClass15B890*>(unk144)->func_002DBDC0(&unk20);
    }

    if (unk2e1 && unkAC)
    {
        unk2e1 = 0;
        delete unkAC;
        unkAC = 0;
    }
}

/**
 * @brief Return the receiver's heading.
 * @param object Field receiver.
 * @return Heading in radians, from its rotation applied to the x axis.
 */
float func_002273B0(FieldClass152430* object)
{
    LibMatrix44Value matrix;

    vu0_start_microprogram_720_vf5(&object->unk30);
    matrix_row_vector(matrix, 3).x = 0.0f;
    matrix_row_vector(matrix, 3).y = 0.0f;
    matrix_row_vector(matrix, 3).z = 0.0f;
    matrix_row_vector(matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&matrix);
    FieldVec4B forward(1.0f, 0.0f, 0.0f, 1.0f);
    func_00433730(&matrix, &forward, &forward);
    return func_00142148(forward.z, forward.x);
}

/**
 * @brief Copy the position, drop it to the ground unless held, then reset the cached position and motion.
 * @param value Vector to copy, or null to keep the current one.
 */
void FieldClass152430::func_00205710(const FieldVec4A* value)
{
    if (value)
    {
        unk20 = *value;
    }

    if (!test_unk204(0x202))
    {
        unk20.y = func_00227840();
    }

    unk170 = unk20;
    unk180 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk190 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Set the actor's rotation, aim its facing along the rotated z axis, and optionally interpolate the turn.
 * @param object Actor to update.
 * @param vector New rotation.
 * @param duration Interpolation duration; zero updates immediately.
 */
void func_002274F0(void* object, const FieldVector2624* vector, float duration)
{
    FieldClass152430* actor = static_cast<FieldClass152430*>(object);
    LibMatrix44Value matrix;

    actor->unk1d0 = *reinterpret_cast<const FieldVec4A*>(vector);
    vu0_start_microprogram_720_vf5(&actor->unk1d0);
    matrix_row_vector(matrix, 3).x = 0.0f;
    matrix_row_vector(matrix, 3).y = 0.0f;
    matrix_row_vector(matrix, 3).z = 0.0f;
    matrix_row_vector(matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&matrix);
    FieldVec4B forward(0.0f, 0.0f, 1.0f, 1.0f);
    func_00433730(&matrix, &forward, &forward);
    actor->unk1a0 = reinterpret_cast<const FieldVec4A&>(forward);

    if (duration == 0.0f)
    {
        actor->unk1f0 = 0.0f;
        actor->unk30 = actor->unk1d0;
        func_002040E0(actor, 2.0f);
    }
    else
    {
        actor->unk1e0 = actor->unk30;
        actor->unk1f0 = duration * actor->unk1f8;
        actor->unk1f4 = 0.0f;
    }
}

/**
 * @brief Update the actor heading, optionally interpolating it.
 * @param actor Actor whose orientation to update.
 * @param heading Heading in radians.
 * @param duration Interpolation duration; zero updates immediately.
 */
void func_00227610(FieldClass152430* actor, float heading, float duration)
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
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&actor->unk1d0), &angles.x);
    actor->unk1a0 = direction;

    if (duration == 0.0f)
    {
        actor->unk1f0 = 0.0f;
        actor->unk30 = actor->unk1d0;
        func_002040E0(actor, 2.0f);
    }
    else
    {
        actor->unk1e0 = actor->unk30;
        actor->unk1f0 = duration * actor->unk1f8;
        actor->unk1f4 = 0.0f;
    }
}

/**
 * @brief Build a four-float value, pass it through the library helper, and copy it to output.
 * @param unused0 Unused first argument.
 * @param unused1 Unused second argument.
 * @param output Destination for the four floats.
 * @param unused2 Unused float argument.
 */
void func_002276F0(void* unused0, const void* unused1, float* output, float unused2)
{
    float vector[4];
    vector[0] = 0.0f;
    vector[1] = 0.0f;
    vector[2] = 0.0f;
    vector[3] = 1.0f;
    func_4CEE30(vector);
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(output), vector);
}

/**
 * @brief Turn the actor to face a direction, optionally interpolating it.
 * @param actor Actor whose orientation to update.
 * @param vector Direction to face.
 * @param duration Interpolation duration; zero updates immediately.
 */
void func_00227740(FieldClass152430* actor, const FieldVec4B* vector, float duration)
{
    FieldVec4A direction = *reinterpret_cast<const FieldVec4A*>(vector);
    FieldVec4A angles;
    direction.w = 1.0f;

    if (actor->test_unk204(0x2) && actor->test_unk204(0x800000))
    {
        direction.y = 0.0f;
    }

    float z_angle = vector->w;
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    angles.w = 1.0f;
    lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&angles), reinterpret_cast<LibVector4*>(&direction), z_angle);
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&actor->unk1d0), &angles.x);
    actor->unk1a0 = *reinterpret_cast<const FieldVec4A*>(vector);

    if (duration == 0.0f)
    {
        actor->unk1f0 = 0.0f;
        actor->unk30 = actor->unk1d0;
        func_002040E0(actor, 2.0f);
    }
    else
    {
        actor->unk1e0 = actor->unk30;
        actor->unk1f0 = duration * actor->unk1f8;
        actor->unk1f4 = 0.0f;
    }
}

/**
 * @brief Select the shape layer for the actor's kind and query the scene's ground height at the actor's position.
 * @return Ground height.
 */
float FieldClass152430::func_00227840()
{
    FieldClass153CD0* scene = reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08);
    D_001B6288 = unk2e0 == 0 ? 2 : 1;
    D_001B628C = 0xFF;
    FieldVec4B position = reinterpret_cast<const FieldVec4B&>(unk20);
    position.w = 1.0f;

    if (test_unk204(0x100))
    {
        position.y += 25.0f;
        return scene->func_00259270(&position, 0);
    }
    else
    {
        return scene->func_00259270(&position, 0);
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

/** @brief Apply the motion step, settle on the ground or follow the carrier, then sync the transform. */
void FieldClass152430::func_001DE3B0()
{
    FieldVec4B step = reinterpret_cast<const FieldVec4B&>(unk180) + reinterpret_cast<const FieldVec4B&>(unk190);
    reinterpret_cast<FieldVec4B&>(unk20) += step;

    if (!unk148)
    {
        if (!field_motion_flag(this, 0xA00))
        {
            float ground;

            if (!field_motion_flag(this, 0x8000000) &&
                (field_length_squared(step) || field_motion_flag(this, 0x180) || !unk2e0))
            {
                ground = func_00227840();
                unk204 &= ~0x80;
            }
            else
            {
                ground = unk20.y;
            }

            if (field_motion_flag(this, 2))
            {
                if (ground < unk20.y)
                {
                    unk20.y = ground;
                }
            }
            else
            {
                if (field_motion_flag(this, 0x100))
                {
                    unk20c += 0.05f * (980.665f * g_frame_seconds);
                    unk20c -= 0.01f * unk20c * field_ticks();
                    float height = unk170.y + unk20c * field_ticks();

                    if (height < ground || field_motion_flag(this, 0x1000000))
                    {
                        ground = height;
                    }
                    else
                    {
                        unk20c = -(unk20c / 32.0f);

                        if (unk20c < 1.0f)
                        {
                            unk204 &= ~0x100;
                            unk20c = 0.0f;
                        }
                    }
                }
                else
                {
                    unk20c = 0.0f;
                }

                unk20.y = ground;
            }
        }
    }
    else if (unk2e2_0)
    {
        FieldClass150F90* carrier = static_cast<FieldClass150F90*>(unk148);
        const LibTransform* transform = static_cast<const LibTransform*>(carrier->unk80);
        FieldVec4B position;

        if ((carrier->unk78 & 0x2100) || !transform)
        {
            position.set(static_cast<FieldClass150F90*>(unk148)->unk20);
        }
        else
        {
            field_carrier_position(transform, &position);
        }

        reinterpret_cast<FieldVec4B&>(unk20).set(position);
    }

    func_00204FC0(this);
    reinterpret_cast<FieldVec4B&>(unk180) =
        reinterpret_cast<const FieldVec4B&>(unk20) - reinterpret_cast<const FieldVec4B&>(unk170);
}

extern "C" void func_45F2B0(void* first, void* second);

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
 * @brief Test whether the actor's vector at offset 0x1C0 is nonzero.
 * @param actor Actor to test.
 * @return True when x, y or z is nonzero.
 */
static inline bool has_velocity(const FieldClass152430* actor)
{
    return actor->unk1c0.x != 0.0f || actor->unk1c0.y != 0.0f || actor->unk1c0.z != 0.0f;
}

/**
 * @brief Move the actor's transform to a position and rebuild its matrices.
 * @param actor Actor to move.
 * @param position New position.
 */
static inline void move_transform(FieldClass152430* actor, const void* position)
{
    static_cast<LibTransform*>(actor->unk80)->set_translation_vector(static_cast<const LibVector4*>(position));
    static_cast<LibTransform*>(actor->unk80)->update_transform_matrix();
    mark_transpose_current(static_cast<LibTransform*>(actor->unk80));
}

/** @brief Test this frame's motion against the field and the other actors, and keep the part of it that is free. */
void FieldClass152430::func_00227CC0()
{
    memset_guess(&unk280, 0, sizeof(unk280));

    if (unk204 & 0x200)
    {
        return;
    }

    unk204 &= ~0x20007000;
    FieldClass151510* scene = static_cast<FieldClass151510*>(g_field_context_ref->context->unk08->current_object);

    if (!unkA8 || !scene || field_motion_flag(this, 8))
    {
        return;
    }

    if (!scene->unkA8)
    {
        return;
    }

    u8 blocked;
    D_001B6288 = unk2e0 == 0 ? 2 : 1;
    D_001B628C = 0xFF;
    FieldClass154D20* channel = scene->unkA8;
    FieldClass1515D0* other = unkA8->func_001DDCD0();
    unk20.w = 1.0f;
    unk180.w = 1.0f;
    unk190.w = 1.0f;
    FieldClass152430* found;
    FieldVec4B motion = reinterpret_cast<const FieldVec4B&>(unk180) + reinterpret_cast<const FieldVec4B&>(unk190);
    FieldVec4B correction(0.0f, 0.0f, 0.0f, 0.0f);
    FieldVec4B position = reinterpret_cast<const FieldVec4B&>(unk20);

    if (!field_motion_flag(this, 0x202))
    {
        if (field_length_squared(motion))
        {
            FieldVec4B probe = position + motion;
            ResidentContextRef* ref = g_field_context_ref;
            motion.y = reinterpret_cast<FieldClass153CD0*>(ref->context->unk08)->func_00259270(&probe, 0) - position.y;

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

    blocked = func_0020CE40(reinterpret_cast<FieldClass151640*>(channel), other, reinterpret_cast<FieldVec4A*>(&position));

    if (blocked)
    {
        const LibShapeTestResult1C& last = D_0050CB30;
        D_001B6438 = D_001B656C;
        FieldVec4B normal = position - reinterpret_cast<const FieldVec4B&>(unk20);
        func_004CF640(&normal.x);
        normal *= -reinterpret_cast<FieldShapeRecord20*>(last.unk10)->unk00;
        normal += position;
        func_45F2B0(last.unk04, last.unk08);
        vu0_load_vf8(&normal);

        if (func_0045EA10(static_cast<FieldShapeRecord20*>(last.unk0c), static_cast<FieldShapeRecord20*>(last.unk10)))
        {
            correction = position - reinterpret_cast<const FieldVec4B&>(unk20);
        }

        unk204 |= 0x20000000;
    }

    FieldVec4B moved = position + motion;
    move_transform(this, &moved);

    if (func_0020D330(channel, other))
    {
        const FieldVec4B* zero = &FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
        blocked = true;
        D_001B6438 = D_001B656C;
        correction.set(*zero);
        position.set(unk20);
    }

    found = 0;
    FieldListOwner94* list = reinterpret_cast<FieldListOwner94*>(this->owner);

    if (!blocked)
    {
        found = this;

        if (func_001DDD30(list, &found))
        {
            blocked = true;
            D_001B6438 = D_001B656C;
        }
    }
    else
    {
        const FieldShapeContact60& last = reinterpret_cast<const FieldShapeContact60&>(D_0050CB30);
        unk220 = last;
    }

    if (blocked)
    {
        const FieldVec4B* zero = &FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
        reinterpret_cast<FieldVec4B&>(unk190).set(*zero);
        const FieldShapeContact60& last = reinterpret_cast<const FieldShapeContact60&>(D_0050CB30);
        FieldShapeContact60 hit = last;
        FieldVec4B destination = motion + correction;

        if (!field_motion_flag(this, 0x200) && func_002039A0(channel, other, reinterpret_cast<const FieldVec4A*>(&position),
                                                             reinterpret_cast<const FieldVec4A*>(&destination), reinterpret_cast<FieldVec4A*>(&motion), &found))
        {
            unk204 |= 0x4000;
            reinterpret_cast<FieldVec4B&>(unk180).set(motion);
            const FieldVec4B* zero = &FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
            correction.set(*zero);
        }
        else
        {
            if (found)
            {
                unk204 |= 0x1000;
            }
            else
            {
                unk204 |= 0x2000;
            }

            FieldVec4B step = motion;
            bool moved_any = false;

            if (!field_motion_flag(this, 2))
            {
                step.y = 0.0f;
            }

            LibVector4 saved[12];
            float length;
            func_45F2B0(hit.owner, hit.unk08);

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

                destination = position + step;
                vu0_load_vf8(&destination);
                blocked = func_0045EA10(hit.record, static_cast<FieldShapeRecord20*>(hit.unk10));

                if (blocked)
                {
                    continue;
                }

                vu0_save_vf1_vf9(saved);
                move_transform(this, &destination);
                blocked = func_0020D330(channel, other);

                if (!blocked)
                {
                    found = this;
                    blocked = func_001DDD30(list, &found);
                }

                vu0_restore_vf1_vf9(saved);
            }

            bool still = false;

            if (unk70)
            {
                if (!found)
                {
                    still = true;
                }
                else if (found->unk70)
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
                const FieldShapeContact60& last = reinterpret_cast<const FieldShapeContact60&>(D_0050CB30);
                reinterpret_cast<FieldShapeContact60&>(unk280) = last;

                if (found && !(found->unk78 & 0x200))
                {
                    step.set(found->unk20);
                    reinterpret_cast<FieldVec4B&>(unk180) = reinterpret_cast<const FieldVec4B&>(unk20) - step;
                }
                else
                {
                    FieldVec4B offset(0.0f, 0.0f, 0.0f, 1.0f);
                    s32 count = unk2e0 == 0 ? 2 : 1;

                    for (s32 i = 0; i < count; i++)
                    {
                        float turn = 0.0f;
                        float heading = func_00142148(unk180.z, unk180.x);
                        float radius = i == 0 ? 60.0f : 200.0f;

                        while (!(turn <= -6.2831855f))
                        {
                            float angle = heading + turn;
                            offset.x = radius * lib_cosine_degree9(angle);
                            offset.z = radius * lib_sine_degree9(angle);
                            position.x = unk20.x + offset.x;
                            position.y = unk20.y + offset.y;
                            position.z = unk20.z + offset.z;
                            position.w = unk20.w;
                            move_transform(this, &position);
                            blocked = func_0020D330(channel, other);

                            if (!blocked)
                            {
                                found = this;
                                blocked = func_001DDD30(list, &found);

                                if (!blocked)
                                {
                                    reinterpret_cast<FieldVec4B&>(unk180).set(offset);
                                    break;
                                }
                            }

                            turn -= 0.2617994f;
                        }

                        if (!blocked)
                        {
                            break;
                        }
                    }

                    if (blocked)
                    {
                        const FieldVec4B* zero = &FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
                        reinterpret_cast<FieldVec4B&>(unk180).set(*zero);
                    }
                }

                unk180.w = 1.0f;
                func_004CF640(&unk180.x);
                reinterpret_cast<FieldVec4B&>(unk180) *= 5.0f;
            }
            else if (moved_any)
            {
                reinterpret_cast<FieldVec4B&>(unk180).set(step);
            }
            else
            {
                const FieldVec4B* zero = &FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
                reinterpret_cast<FieldVec4B&>(unk180).set(*zero);
            }
        }
    }

    static_cast<LibTransform*>(unk80)->set_translation_vector(reinterpret_cast<const LibVector4*>(&unk20));
    static_cast<LibTransform*>(unk80)->update_transform_matrix();
    reinterpret_cast<FieldVec4B&>(unk180) += correction;

    if (!field_motion_flag(this, 2))
    {
        unk180.y = 0.0f;
    }
}

/** @brief Update the base actor and its node list, then advance the turn toward the target rotation. */
void FieldClass152430::update()
{
    FieldClass151510::update();
    reinterpret_cast<FieldClass1502A0*>(&unkc4)->update_nodes();

    if (unk1f0 == 0.0f)
    {
        return;
    }

    unk1f4 += g_frame_seconds;
    lib_quaternion_slerp_async(reinterpret_cast<FieldVec4B*>(&unk30), reinterpret_cast<FieldVec4B*>(&unk1e0), reinterpret_cast<FieldVec4B*>(&unk1d0), unk1f4 / unk1f0);

    if (!(unk1f4 < unk1f0))
    {
        unk1f0 = 0.0f;
        unk30 = unk1d0;
    }
}

/**
 * @brief Copy the vector at 0x20 to 0x170, set the vectors at 0x180 and 0x190 to (0, 0, 0, 1), clear 0x1F0 and
 * flag bit 0, then call slot 30.
 */
void FieldClass152430::func_00228DD0()
{
    unk170 = unk20;
    unk180 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    unk190 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    unk1f0 = 0.0f;
    unk204 &= ~1;
    func_00203A30();
}

// TODO: The game inlines this into ~FieldClass152430 and keeps a copy after it, so I've made it inline here.
inline FieldClass152E50::~FieldClass152E50()
{
}

/** @brief Release the shadow, the owned buffer and the camera's hold on this actor, then destroy the command list. */
FieldClass152430::~FieldClass152430()
{
    delete unk144;
    unk144 = 0;

    if (unk2e1 && unkAC)
    {
        ::operator delete(unkAC);
        unkAC = 0;
    }

    FieldClass152410* camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);

    if (camera)
    {
        func_001FF4A0(reinterpret_cast<FieldFlaggedPointerA0*>(&camera->unk250), this);
    }
}

/** @brief Release the scalar track and record array, then destroy the list. */
FieldClass15B890::~FieldClass15B890()
{
    if (unk90)
    {
        unk90->func_001DF230();
        unk90 = 0;
    }

    delete[] unk98;
    unk98 = 0;
}

/** @brief Start with no motion, unit scale, the command list owned by this actor, and type bit 0x2 set. */
FieldClass152430::FieldClass152430()
{
    unkc4.unk7c = this;
    func_00228DD0();
    unk204 = 0;
    unk144 = 0;
    unk1fc = 0;
    unk200 = 0;
    unk20c = 0.0f;
    unk210 = 0;
    unk2e0 = 0;
    unk1a0 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    unk1c0 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    unk208 = 0;
    unk148 = 0;
    unk14c = 0;
    unk2e2_0 = 0;
    unk1f8 = 1.0f;
    unkB0 = 0;
    unk2e1 = 0;
    memset_guess(&unk220, 0, sizeof(unk220));
    memset_guess(unk150, 0, 0x11);
    unk78 |= 2;
}
