#include "include_asm.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"

extern "C" void func_001FF7F0(class FieldClass150D00*, u32);

extern "C" void func_001FF5A0(FieldFlaggedPointerA0* object, s32 key, u32 option);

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

FieldClass150D00::~FieldClass150D00()
{
}

/** @brief Start the interpolation and clear the pending-index flag. */
void FieldClass150D00::func_00208C30()
{
    FieldClass151460::func_00208C30();
    unk70 &= ~0x10u;
}

/**
 * @brief Follow a new transform; unless flag 8 is set, also save the position and the pending index.
 * @param source Transform to follow, or null.
 * @param flags Update options.
 */
void FieldClass150D00::func_00209160(void* source, u32 flags)
{
    FieldClass151460::func_00209160(source, flags);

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
void FieldClass150D00::func_00208AB0()
{
    FieldClass151460::func_00208AB0();
    func_001FF5A0(reinterpret_cast<FieldFlaggedPointerA0*>(this), 0, 1);
}

void func_001FF400(u8* object)
{
    *(FieldLocalQword*)(object + 0x10) = *(FieldLocalQword*)(object + 0x90);
    *(FieldLocalQword*)(object + 0x30) = *(FieldLocalQword*)(object + 0x90);
    s32 next = *(s32*)(object + 0xA8);

    if (next >= 0) {
        *(s32*)(object + 0xA4) = next;
        func_001FF5A0((FieldFlaggedPointerA0*)object, *(u32*)(object + 0xA4), 1);
        *(u32*)(object + 0x70) |= 0x10;
    }
}

void func_001FF460(u8* object)
{
    *(FieldLocalQword*)(object + 0x90) = *(FieldLocalQword*)(object + 0x10);
    if (*(u32*)(object + 0x70) & 0x10) *(u32*)(object + 0xA8) = *(u32*)(object + 0xA4);
    else *(u32*)(object + 0xA8) = -1;
}

void func_001FF4A0(FieldFlaggedPointerA0* object, void* value)
{
    if ((object->unk70 & 0x10) && object->unka0 == value)
    {
        object->unka0 = 0;
    }
}

/**
 * @brief Report whether the motion is busy.
 * @return True while interpolating, while flag 4 is set, or while the byte at 0xAC is set.
 */
bool FieldClass150D00::func_00208C80() const
{
    if (FieldClass151460::func_00208C80()) return true;
    if (unk70 & 4) return true;
    return unkAC;
}

void func_001FF530(FieldFlaggedPointerA0* object, void* value, u32 option)
{
    object->unka0 = value;
    object->unk81_0 = 0;

    if (value == 0) {
        object->unk70 &= ~0x10u;
        object->unka4 = -1;
    } else {
        object->unk70 |= 0x10;
        func_001FF7F0(reinterpret_cast<FieldClass150D00*>(object), option);
    }
}

/**
 * @brief Select a listed object by key, or clear the selection for key -1.
 * @param object Receiver to update.
 * @param key Object key, or -1.
 * @param option Option passed to the selection helper.
 */
extern "C" void func_001FF5A0(FieldFlaggedPointerA0* object, s32 key, u32 option)
{
    if (key == -1)
    {
        func_001FF530(object, 0, 0);
        return;
    }

    FieldFlaggedListObject* found = func_001DEE30((FieldFlaggedListObject*)g_field_context_ref->context->unk04, key, 2);

    if (found != 0)
    {
        object->unka4 = key;
        func_001FF530(object, found, option);
    }
}

void func_001FF630(u8* object, float first, float second)
{
    *(float*)(object + 0x78) = first - *(float*)(object + 0x34);
    float zero = 0.0f;
    if (second != zero) *(float*)(object + 0x78) = *(float*)(object + 0x78) / second;
    *(float*)(object + 0x7C) = first;
    *(float*)(object + 0x74) = second;
    *(u32*)(object + 0x70) = (*(u32*)(object + 0x70) & ~0x10u) | 4;
}

/** Partial camera context whose byte at 0x36E selects the camera mode. */
struct FieldCameraMode36E
{
    u8 unk00[0x36E];
    u8 mode;
};

/**
 * @brief Read the target's position: its transform's translation when it has a model, otherwise its stored position.
 * @param target Followed object.
 * @param position Receives the position.
 */
static inline void field_target_position(FieldClass152430* target, FieldVec4B* position)
{
    if (target->test_unk148())
    {
        LibTransform* transform = static_cast<LibTransform*>(target->unk80);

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
            position->set(target->unk20);
        }
    }
    else
    {
        position->set(target->unk20);
    }
}

/**
 * @brief Add the follower's offset, rotated by the target's orientation, to a position.
 * @param offset Offset to rotate.
 * @param target Followed object.
 * @param position Position to move.
 */
static inline void field_add_target_offset(const void* offset, FieldClass152430* target, FieldVec4B* position)
{
    LibMatrix44Value matrix;
    FieldVec4B rotated;

    vu0_start_microprogram_720_vf5(&target->unk30);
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
 * @param object Follower.
 * @param target Followed object.
 * @param position Position to move.
 */
extern "C" void func_001FF680(FieldClass150D00* object, FieldClass152430* target, FieldVec4B* position)
{
    field_add_target_offset(&object->unk50, target, position);
}

/**
 * @brief Read the followed object's position.
 * @param object Follower.
 * @param target Followed object.
 * @param position Receives the position.
 */
extern "C" void func_001FF740(FieldClass150D00* object, FieldClass152430* target, FieldVec4B* position)
{
    if (target)
    {
        field_target_position(target, position);
    }
}

/**
 * @brief Move to the followed object's position, or its offset point in camera mode 3.
 * @param object Follower.
 * @param snap Nonzero to also move the base position.
 */
extern "C" void func_001FF7F0(FieldClass150D00* object, u32 snap)
{
    FieldVec4B position;
    FieldClass152430* target = object->unka0;

    if (target)
    {
        field_target_position(target, &position);
    }

    if (reinterpret_cast<FieldCameraMode36E*>(g_field_context_ref->context->unk14)->mode == 3)
    {
        field_add_target_offset(&object->unk50, object->unka0, &position);
    }
    else if (object->unka0->unk78 & 8)
    {
        float height = object->unka0->unkA4;
        position.y -= 0.8f * height;
    }

    // TODO: The game builds this difference and never reads it; it may be left over from a removed distance check.
    FieldVec4B difference;
    difference = reinterpret_cast<const FieldVec4B&>(object->unk30) - position;
    reinterpret_cast<FieldVec4B&>(object->unk30) = position;

    if (snap)
    {
        object->unk10 = object->unk30;
    }
}

/** @brief Advance the timed height change and the selection, update the base motion, then move the transform. */
void FieldClass150D00::func_00208E60()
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
            func_001FF7F0(this, 0);
        }

        FieldClass151460::func_00208E60();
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

        if (g_field_context_ref->context->unk08->current_object && unk00)
        {
            FieldVec4B position = reinterpret_cast<const FieldVec4B&>(unk10) + reinterpret_cast<const FieldVec4B&>(unk20);
            unk00->set_translation_vector(reinterpret_cast<const LibVector4*>(&position));
        }
    }
}
