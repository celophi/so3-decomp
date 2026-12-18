#include "include_asm.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"

/**
 * @brief Measure the vector's xyz length.
 * @param v Vector to measure.
 * @return Length of the xyz components.
 */
static inline float field_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

FieldFollowMotion::~FieldFollowMotion()
{
}

/** @brief Start the interpolation and clear the pending-index flag. */
void FieldFollowMotion::start_interpolation()
{
    FieldTransformMotion::start_interpolation();
    unk70 &= ~0x10u;
}

/**
 * @brief Follow a new transform; unless flag 8 is set, also save the position and the pending index.
 * @param source Transform to follow, or null.
 * @param flags Update options.
 */
void FieldFollowMotion::follow_transform(void* source, u32 flags)
{
    FieldTransformMotion::follow_transform(source, flags);

    if (!(flags & 8))
    {
        *reinterpret_cast<FieldLocalQword*>(&unk90) = *reinterpret_cast<const FieldLocalQword*>(&unk10);

        if (unk70 & 0x10)
        {
            unka8 = unka4;
        }
        else
        {
            unka8 = -1;
        }
    }
}

/** @brief Reset the base motion, then reselect entry zero. */
void FieldFollowMotion::reset_motion()
{
    FieldTransformMotion::reset_motion();
    select_target(0, 1);
}

/** @brief Return to the saved position and reselect the saved object, if any. */
void FieldFollowMotion::restore_saved_position()
{
    reinterpret_cast<FieldLocalQword&>(unk10) = reinterpret_cast<FieldLocalQword&>(unk90);
    reinterpret_cast<FieldLocalQword&>(unk30) = reinterpret_cast<FieldLocalQword&>(unk90);
    s32 next = unka8;

    if (next >= 0)
    {
        unka4 = next;
        select_target(unka4, 1);
        unk70 |= 0x10;
    }
}

/** @brief Save the position and, while following, the followed object's key. */
void FieldFollowMotion::save_position()
{
    reinterpret_cast<FieldLocalQword&>(unk90) = reinterpret_cast<FieldLocalQword&>(unk10);

    if (unk70 & 0x10)
    {
        unka8 = unka4;
    }
    else
    {
        unka8 = -1;
    }
}

/**
 * @brief Stop following an object that is going away.
 * @param target Object being released; nothing changes unless it is the followed one.
 */
void FieldFollowMotion::release_target(void* target)
{
    if ((unk70 & 0x10) && unka0 == target)
    {
        unka0 = 0;
    }
}

/**
 * @brief Report whether the motion is busy.
 * @return True while interpolating, while flag 4 is set, or while the byte at 0xAC is set.
 */
bool FieldFollowMotion::is_busy() const
{
    if (FieldTransformMotion::is_busy()) return true;
    if (unk70 & 4) return true;
    return unkAC;
}

/**
 * @brief Store the followed object and update the following flag; a new object is moved to at once.
 * @param target Object to follow, or null.
 * @param option Passed to move_to_target.
 */
void FieldFollowMotion::set_target(void* target, u32 option)
{
    unka0 = static_cast<FieldActor*>(target);
    unk81_0 = 0;

    if (target == 0)
    {
        unk70 &= ~0x10u;
        unka4 = -1;
    }
    else
    {
        unk70 |= 0x10;
        move_to_target(option);
    }
}

/**
 * @brief Select a listed object by key, or clear the selection for key -1.
 * @param key Object key, or -1.
 * @param option Option passed to set_target.
 */
void FieldFollowMotion::select_target(s32 key, u32 option)
{
    if (key == -1)
    {
        set_target(0, 0);
        return;
    }

    FieldObject* found = static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->find_object_by_id(key, 2);

    if (found != 0)
    {
        unka4 = key;
        set_target(found, option);
    }
}

void set_float_target(u8* object, float first, float second)
{
    *(float*)(object + 0x78) = first - *(float*)(object + 0x34);
    float zero = 0.0f;
    if (second != zero) *(float*)(object + 0x78) = *(float*)(object + 0x78) / second;
    *(float*)(object + 0x7C) = first;
    *(float*)(object + 0x74) = second;
    *(u32*)(object + 0x70) = (*(u32*)(object + 0x70) & ~0x10u) | 4;
}

/**
 * @brief Read the target's position: its transform's translation when it has a model, otherwise its stored position.
 * @param target Followed object.
 * @param position Receives the position.
 */
static inline void field_target_position(FieldActor* target, FieldVec4B* position)
{
    if (target->has_parent())
    {
        LibTransform* transform = static_cast<LibTransform*>(target->transform);

        if (transform)
        {
            if (!transform->matrix_ready)
            {
                transform->update_transform_matrix();
            }

            position->x = transform->base_transform.m[0][3];
            position->y = transform->base_transform.m[1][3];
            position->z = transform->base_transform.m[2][3];
            position->w = 1.0f;
        }
        else
        {
            position->set(target->position);
        }
    }
    else
    {
        position->set(target->position);
    }
}

/**
 * @brief Add the follower's offset, rotated by the target's orientation, to a position.
 * @param offset Offset to rotate.
 * @param target Followed object.
 * @param position Position to move.
 */
static inline void field_add_target_offset(const void* offset, FieldActor* target, FieldVec4B* position)
{
    LibMatrix44Value matrix;
    FieldVec4B rotated;

    vu0_start_microprogram_720_vf5(&target->rotation);
    matrix_row_vector(matrix, 3).x = 0.0f;
    matrix_row_vector(matrix, 3).y = 0.0f;
    matrix_row_vector(matrix, 3).z = 0.0f;
    matrix_row_vector(matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&matrix);
    func_00433730(&matrix, offset, &rotated);
    *position += rotated;
}

/**
 * @brief Add the follower's offset, rotated by the followed object's orientation, to a position.
 * @param target Followed object.
 * @param position Position to move.
 */
void FieldFollowMotion::add_rotated_offset(FieldActor* target, FieldVec4B* position)
{
    field_add_target_offset(&unk50, target, position);
}

/**
 * @brief Read the followed object's position.
 * @param target Followed object.
 * @param position Receives the position.
 */
void FieldFollowMotion::get_followed_position(FieldActor* target, FieldVec4B* position)
{
    if (target)
    {
        field_target_position(target, position);
    }
}

/**
 * @brief Move to the followed object's position, or its offset point in camera mode 3.
 * @param snap Nonzero to also move the base position.
 */
void FieldFollowMotion::move_to_target(u32 snap)
{
    FieldVec4B position;
    FieldActor* target = unka0;

    if (target)
    {
        field_target_position(target, &position);
    }

    if ((u8)static_cast<FieldCamera*>(g_field_context_ref->context->camera)->mode == 3)
    {
        field_add_target_offset(&unk50, unka0, &position);
    }
    else if (unka0->type_flags & 8)
    {
        float height = unka0->height;
        position.y -= 0.8f * height;
    }

    // TODO: The game builds this difference and never reads it; it may be left over from a removed distance check.
    FieldVec4B difference;
    difference = reinterpret_cast<const FieldVec4B&>(unk30) - position;
    reinterpret_cast<FieldVec4B&>(unk30) = position;

    if (snap)
    {
        unk10 = unk30;
    }
}

/** @brief Advance the timed height change and the selection, update the base motion, then move the transform. */
void FieldFollowMotion::update_motion()
{
    if (!func_00291110(g_field_context_ref) && unk00 && !unk81_2)
    {
        if (unk70 & 0x4)
        {
            unk74 -= field_frame_ticks();

            if (unk74 <= 0.0f)
            {
                unk30.y = unk7c;
                unk70 &= ~0x4u;
            }
            else
            {
                unk30.y += unk78 * field_frame_ticks();
            }
        }

        if ((unk70 & 0x10) && unka0)
        {
            move_to_target(0);
        }

        FieldTransformMotion::update_motion();
        FieldVec4B difference;
        difference = reinterpret_cast<const FieldVec4B&>(unk30) - reinterpret_cast<const FieldVec4B&>(unk10);

        if (field_length(difference) > 0.0f)
        {
            unkAC = true;
        }
        else
        {
            unkAC = false;
        }

        if (g_field_context_ref->context->loader->current_object && unk00)
        {
            FieldVec4B position = reinterpret_cast<const FieldVec4B&>(unk10) + reinterpret_cast<const FieldVec4B&>(unk20);
            unk00->set_translation_vector(reinterpret_cast<const LibVector4*>(&position));
        }
    }
}
