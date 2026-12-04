#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_00137290.h"
#include "main/heap.h"
#include "main/dma_queue.h"
#include "overlays/lib/semaphore.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/stream_thread.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/palette_blend_channel.h"
#include "overlays/lib/occluder.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/matrix_vu0.h"
#include "vu0.h"
#include "overlays/lib/cull_vu0.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/direction_vu0.h"
#include "overlays/lib/quaternion_inlines.h"
#include "ee.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "clamp.h"
#include "main/resident_data.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "include_asm.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/render_channel.h"
#include "overlays/lib/model.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/palette_blend_vu0.h"
#include "overlays/lib/display_manager_inlines.h"

void lib_quaternion_from_axis_angle(FieldVec4B* output, const LibVector4* axis_angle);
void func_004CDA40(LibVector4* angles, const LibVector4* quaternion);
extern "C" void func_004CEF20(const LibMatrix44Value* input, LibMatrix44Value* output);
void func_004CEFD0(const LibMatrix44Value* input, LibMatrix44Value* output);
extern "C" void func_004CF1C0(const LibMatrix44Value* input, LibMatrix44Value* output);
extern "C" void func_004CFF80(LibMatrix44Value* matrix);

// TODO: The renderer's destructor inlines this member's destructor, so it's inline here; its out-of-line copy still
// comes from the vtable.
/** @brief Destroy the list. */
inline LibClass178B30::~LibClass178B30()
{
}

// TODO: The target unrolls the recursion eight calls deep and calls the node count getter's out-of-line copy (kept
// in text_0046AE20) at the last level, so the getter is inline in this unit and auto inlining runs at depth eight.
#pragma push
#pragma auto_inline on
#pragma inline_depth(8)

/**
 * @brief Return how many nodes the list holds.
 * @return Node count.
 */
inline u32 LibListReceiver::get_node_count() const
{
    return node_count;
}
#pragma pop

/** @brief Destroy the list receiver and its sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}

/** @brief Apply the enabled camera-facing rotation components. */
void LibTransform::update()
{
    if (draw_flags & (LIB_DRAW_FACE_CAMERA_X | LIB_DRAW_FACE_CAMERA_Y | LIB_DRAW_FACE_CAMERA_Z))
    {
        LibCamera* camera;

        if (display_manager != 0)
        {
            camera = static_cast<LibCamera*>(display_manager->current_display);
        }
        else
        {
            camera = static_cast<LibCamera*>(g_display_manager->current_display);
        }

        if (camera != 0)
        {
            if (camera->matrix_ready == 0)
            {
                camera->update_transform_matrix();
            }

            LibVector4 angles;
            const float* camera_angles = camera->rotation_angles;
            func_004CDA40(&angles, &orientation);

            if (draw_flags & LIB_DRAW_FACE_CAMERA_X)
            {
                angles.x = -camera_angles[0];
            }

            if (draw_flags & LIB_DRAW_FACE_CAMERA_Y)
            {
                angles.y = camera_angles[1];
            }

            if (draw_flags & LIB_DRAW_FACE_CAMERA_Z)
            {
                angles.z = -camera_angles[2];
            }

            angles.y += 3.1415927f;
            set_rotation_vector(&angles);
            matrix_ready = 0;
        }
    }
}

/**
 * @brief Mark the inverse as rebuilt and invert the transposed matrix, with the cheaper routine when the transform
 *        has no scale.
 * @param transform Transform whose inverse is rebuilt.
 */
void func_004D9E70(LibTransform* transform)
{
    LibVector4 error;

    vu0_start_microprogram_7f0_rows(&transform->transform);
    transform->unk20e_2 = 1;
    vu0_wait_microprogram();
    vu0_scale_error_vf6();
    vu0_read_vf6(&error);

    if (error.x < 1e-6f && error.y < 1e-6f && error.z < 1e-6f)
    {
        func_004CEF20(&transform->transposed_transform, &transform->inverse_transform);
    }
    else
    {
        func_004CF1C0(&transform->transposed_transform, &transform->inverse_transform);
    }
}

/**
 * @brief Copy local transform state and its inherited state.
 * @param source Transform to copy.
 */
void LibTransform::copy_offset_transform_state(const LibTransform* source)
{
    if (source->draw_flags & 0x20)
    {
        draw_flags |= 0x20;
    }

    func_004DA050(this, source->unk200);
    func_00479090(&offset_translation, source->get_offset_translation());
    lib_rebuild_offset_transform(this);
    lib_transform_set_dirty(this, 1);
    func_004DA040(&offset_rotation, source->get_offset_rotation());
    lib_rebuild_offset_transform(this);
    lib_transform_set_dirty(this, 1);
    func_00479090(&offset_scale, source->get_offset_scale());
    lib_rebuild_offset_transform(this);
    lib_transform_set_dirty(this, 1);
    unk20c = source->unk20c;
    parent_transform = source->parent_transform;
    LibTransformOwner::copy_transform_state(source);
}

/**
 * @brief Copy a complete local vector.
 * @param output Destination vector.
 * @param input Source vector.
 */
extern "C" void func_004DA040(LibVector4* output, const LibVector4* input)
{
    copy_vector(output, input);
}

/**
 * @brief Store the local scalar and update its threshold flag.
 *
 * With LIB_DRAW_FLAG_0020 set, LIB_DRAW_FLAG_0040 marks a scalar below one half; under a parent the scalar is
 * first multiplied by the chain's combined factor (which already includes it).
 * @param object Transform receiver.
 * @param value Local scalar value.
 */
void func_004DA050(LibTransform* object, float value)
{
    object->unk200 = value;

    if ((object->unk20c & 0x200) && object->parent_transform != 0)
    {
        value *= func_004DA0F0(object);
    }

    if (object->get_draw_flags() & LIB_DRAW_FLAG_0020)
    {
        if (value >= 0.5f)
        {
            object->draw_flags &= ~LIB_DRAW_FLAG_0040;
        }
        else
        {
            object->draw_flags |= LIB_DRAW_FLAG_0040;
        }
    }
}

// TODO: The target unrolls the recursion five calls deep and calls the flag getter out of line at the sixth, whose
// copy then follows this function; that only happens with auto inlining and an inline depth of five.
#pragma push
#pragma auto_inline on
#pragma inline_depth(5)

/**
 * @brief Return the transform's flags.
 * @param object Transform.
 * @return Flags.
 */
inline u16 func_004DA2B0(const LibTransform* object)
{
    return object->unk20c;
}

/**
 * @brief Multiply the transform's factor by its parents' while they have flag 0x200 set.
 * @param transform Transform.
 * @return Combined factor.
 */
extern "C" float func_004DA0F0(LibTransform* transform)
{
    if (func_004DA2B0(transform) & 0x200)
    {
        if (transform->parent_transform != 0)
        {
            return transform->unk200 * func_004DA0F0(transform->parent_transform);
        }

        return transform->unk200;
    }

    return transform->unk200;
}
#pragma pop

/**
 * @brief Mark each transform in the parent chain dirty.
 * @param object First transform, or null.
 */
extern "C" void lib_invalidate_transform_chain(LibTransform* object)
{
    for (; object != 0; object = object->parent_transform)
    {
        object->matrix_ready = 0;
    }
}

#define LIB_IK_ALIGNED_COSINE 0.99999988f
#define LIB_IK_SETTLED_DISTANCE 1.0f

/**
 * @brief Turn the joints above a transform so that it reaches toward a target (cyclic coordinate descent).
 * @param end Transform at the end of the chain.
 * @param target Target point, in the same space as the base transforms.
 * @param links Most parent joints to turn per iteration.
 * @param iterations Most passes over the chain.
 * @param include_root Nonzero to also turn the chain's root.
 * @param weight Fraction of each joint's full correction to apply.
 */
extern "C" void lib_solve_ik_chain(LibTransform* end, const LibVector4* target, s32 links, s32 iterations, s32 include_root, float weight)
{
    LibVector4 position;
    LibVector4 start;
    LibVector4 current;
    LibMatrix44Value inverse;
    LibVector4 dot;
    LibVector4 axis;
    FieldVec4B rotation;

    if (!end->matrix_ready)
    {
        end->update_transform_matrix();
    }

    for (s32 iteration = 0; iteration < iterations; iteration++)
    {
        start.x = end->transform.m[0][3];
        start.y = end->transform.m[1][3];
        start.z = end->transform.m[2][3];
        start.w = 1.0f;

        LibTransform* joint = end;

        for (s32 link = 0; link < links; link++)
        {
            LibTransform* child = joint;
            joint = joint->parent_transform;

            if (joint == 0)
            {
                break;
            }

            if (!include_root && joint->parent_transform == 0)
            {
                break;
            }

            func_004CEFD0(lib_get_parent_matrix(child), &inverse);
            position.x = end->base_transform.m[0][3];
            position.y = end->base_transform.m[1][3];
            position.z = end->base_transform.m[2][3];
            position.w = 1.0f;
            ee_transpose_matrix(&inverse, &inverse);
            vu0_direction_pair_begin(&inverse, &position, target);

            // TODO: I'm guessing the threshold was a local here; it's the only shape that loads it between the two VU0 blocks.
            float limit = LIB_IK_ALIGNED_COSINE;

            vu0_direction_pair_dot_cross();
            vu0_direction_pair_store_dot(&dot);

            if (dot.x < limit)
            {
                vu0_store_unit_cross(&axis);
                axis.w = weight * func_004CD010(dot.x);
                lib_quaternion_from_axis_angle(&rotation, &axis);
                vu0_quaternion_multiply_assign(&rotation, reinterpret_cast<const FieldVec4B*>(&joint->orientation));
                joint->copy_orientation(reinterpret_cast<const LibVector4*>(&rotation));

                LibTransform* dirty = end;

                for (s32 i = 0; i <= link; i++)
                {
                    dirty->matrix_ready = 0;
                    dirty = dirty->parent_transform;
                }

                end->update_transform_matrix();
            }
        }

        current.x = end->base_transform.m[0][3];
        current.y = end->base_transform.m[1][3];
        current.z = end->base_transform.m[2][3];
        current.w = 1.0f;

        if (fabsf(current.x - start.x) < LIB_IK_SETTLED_DISTANCE && fabsf(current.y - start.y) < LIB_IK_SETTLED_DISTANCE && fabsf(current.z - start.z) < LIB_IK_SETTLED_DISTANCE)
        {
            break;
        }
    }
}

/**
 * @brief Extract the transform's translation column.
 * @param object Transform owner.
 * @return Translation coordinates with homogeneous component one.
 */
extern "C" FieldVec4B func_004DA6F0(const LibTransform* object)
{
    FieldVec4B result;
    result.x = object->transform.m[0][3];
    result.y = object->transform.m[1][3];
    result.z = object->transform.m[2][3];
    result.w = 1.0f;
    return result;
}

#define LIB_TRANSFORM_FLAGS_01C0 0x1C0

/**
 * @brief Work out a transform's world position from its scale, rotation, translation, parent and offset, without
 *        touching its cached matrices.
 * @param object Transform.
 * @param position Receives the position, with w set to one.
 */
extern "C" void func_004DA730(LibTransform* object, LibVector4* position)
{
    LibTransform* parent = object->parent_transform;
    const LibMatrix44Value* parent_matrix = parent != 0 ? &parent->base_transform : 0;
    LibMatrix44Value result;

    vu0_load_scale_vf17(&object->scale);
    vu0_load_rotation_vf5(&object->orientation);
    vu0_load_translation_vf16(&object->translation);
    vu0_start_microprogram_728();

    if (parent_matrix != 0)
    {
        vu0_load_rows_vf1_vf3(parent_matrix);
        ee_prefetch(&object->offset_transform);
        vu0_start_microprogram_ae8();

        if (!(object->unk20c & LIB_TRANSFORM_FLAGS_01C0))
        {
            vu0_wait_microprogram();
            vu0_start_microprogram_830_scale_rows();
        }

        LibMatrix44Value* output = &result;
        vu0_load_matrix_vf5_vf7_vf4(&object->offset_transform);
        vu0_multiply_store_result_vf4(output);
    }
    else
    {
        vu0_scale_rotation_rows();
        LibMatrix44Value* output = &result;
        vu0_load_matrix_vf5_vf8(&object->offset_transform);
        vu0_multiply_store_result_vf8(output);
    }

    position->x = result.m[0][3];
    position->y = result.m[1][3];
    position->z = result.m[2][3];
    position->w = 1.0f;
}

/** @brief Update the cached transformation matrices. */
void LibTransform::update_transform_matrix()
{
    LibTransform* parent = parent_transform;
    const LibMatrix44Value* parent_matrix;

    if (parent != 0)
    {
        if (!parent->matrix_ready)
        {
            parent->update_transform_matrix();
            transform_dirty = 1;
        }
        else if (parent->unk51)
        {
            transform_dirty = 1;
        }

        parent_matrix = &parent->base_transform;
    }
    else
    {
        parent_matrix = 0;
    }

    if (!transform_dirty)
    {
        matrix_ready = 1;
        return;
    }

    vu0_load_scale_vf17(&scale);
    vu0_load_rotation_vf5(&orientation);
    vu0_load_translation_vf16(&translation);
    vu0_start_microprogram_728();
    unk20e_0 = 0;
    unk20e_1 = 0;
    unk20e_2 = 0;
    matrix_ready = 1;

    if (parent_matrix != 0)
    {
        vu0_load_rows_vf1_vf3(parent_matrix);
        ee_prefetch(&offset_transform);
        vu0_start_microprogram_ae8();
        unk20e_3 = 0;
        transform_dirty = 0;
        unk51 = 1;

        if (!(unk20c & LIB_TRANSFORM_FLAGS_01C0))
        {
            vu0_wait_microprogram();
            vu0_start_microprogram_830_scale_rows();
        }

        LibMatrix44Value* result = &transform;
        const LibMatrix44Value* offset = &offset_transform;
        LibMatrix44Value* base = &base_transform;
        vu0_load_matrix_vf5_vf7_vf4(offset);
        ee_prefetch(base);
        vu0_multiply_store_vf4(base, result);
    }
    else
    {
        unk20e_3 = 0;
        transform_dirty = 0;
        unk51 = 1;
        vu0_scale_rotation_rows();
        LibMatrix44Value* result = &transform;
        const LibMatrix44Value* offset = &offset_transform;
        LibMatrix44Value* base = &base_transform;
        vu0_load_matrix_vf5_vf8(offset);
        ee_prefetch(base);
        vu0_multiply_store_vf8(base, result);
    }
}

/**
 * @brief Rebuild the offset matrix from the stored translation, quaternion and scale.
 * @param object Transform whose offset matrix is updated.
 */
static inline void rebuild_offset_transform(LibTransform* object)
{
    LibMatrix44Value scale;
    LibMatrix44Value rotation;

    func_004CFF80(&scale);
    scale.m[0][0] = object->offset_scale.x;
    scale.m[1][1] = object->offset_scale.y;
    scale.m[2][2] = object->offset_scale.z;
    scale.m[3][3] = 1.0f;
    vu0_load_rotation_vf5(&object->offset_rotation);
    vu0_load_translation_vf16(&object->offset_translation);
    vu0_start_microprogram_728();
    rotation.m[3][0] = 0.0f;
    rotation.m[3][1] = 0.0f;
    rotation.m[3][2] = 0.0f;
    rotation.m[3][3] = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&rotation);
    LibMatrix44Value* output = &object->offset_transform;
    vu0_multiply_matrix(output, &rotation, &scale);
}

/**
 * @brief Rebuild the offset matrix from the stored translation, quaternion and scale.
 * @param object Transform whose offset matrix is updated.
 */
void lib_rebuild_offset_transform(LibTransform* object)
{
    rebuild_offset_transform(object);
}

// TODO: Another destructor that inlines its whole base chain down to LibLink; see LibClass178C00's above.
#pragma push
#pragma inline_depth(7)

/** @brief Stop the object being a sound target if it is one, then destroy the transform owner. */
LibTransform::~LibTransform()
{
    if (unk20e_4)
    {
        resident_sound_clear_target(g_sound, reinterpret_cast<ResidentSoundEmitter*>(this));
    }
}
#pragma pop

/** @brief Initialize the object and its transform state. */
LibTransform::LibTransform()
{
    offset_scale.x = 1.0f;
    offset_scale.y = 1.0f;
    offset_scale.z = 1.0f;
    offset_scale.w = 1.0f;
    unk200 = 1.0f;
    parent_transform = 0;
    unk20c = 0x1FF;
    unk20e_0 = 0;
    unk20e_1 = 0;
    unk20e_2 = 0;
    unk20e_3 = 0;
    unk20e_4 = 0;
    type_id = 2;
    *reinterpret_cast<unsigned __int128*>(&offset_translation) = 0;
    offset_translation.w = 1.0f;
    *reinterpret_cast<unsigned __int128*>(&offset_rotation) = 0;
    offset_rotation.w = 1.0f;
    base_transform.set_identity();
    transform.set_identity();
    rebuild_offset_transform(this);
}
