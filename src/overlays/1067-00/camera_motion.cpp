#include "include_asm.h"
#include "overlays/lib/heap_probe.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/script_object.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/look_at_transform.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/camera_motion.h"

struct FieldState544 { u8 pad[0x544]; float source; };

struct FieldState260 { u8 pad[0x260]; FieldVec4A unk260; };
struct FieldMotion3 {
    u8 pad00[0x70]; u32 flags;
    float duration;
    float change;
    float target;
    u8 pad80[0x74]; float current;
    u8 padF8[0xC]; float fallback;
};

/** @brief Reset the base motion, then the scale, the turn state and the motion flags. */
void FieldClass1514D0::func_00208AB0()
{
    FieldClass151460::func_00208AB0();
    unk70 = 0;
    unk210_3 = 0;
    unkB0 = 1.0f;
    unkB4 = 1.0f;
    unkB8 = 1.0f;
    unkE0 = 0;
    unkE4 = 0;
    unkEC = 0;
    unkE8 = 0;
    unk70 |= 0x200;
}

/**
 * @brief Create the motion's eased-value object unless it already has one.
 * @param motion Motion state.
 * @return One when the motion has the object, zero when it could not be allocated.
 */
s32 func_002094E0(FieldMotionF0* motion)
{
    if (!motion->unk90)
    {
        motion->unk90 = new (0) FieldObject1573D0;

        if (!motion->unk90)
        {
            return 0;
        }
    }

    return 1;
}

/**
 * @brief Delete the motion's eased-value object and clear its curve flag.
 * @param motion Motion state.
 */
void func_00209640(FieldMotionF0* motion)
{
    delete motion->unk90;
    motion->unk90 = 0;
    motion->curve_active = 0;
}

extern "C" void func_00209780(FieldMotionF0* object, float target, float duration)
{
    object->start = object->source->source;
    object->target = target;
    object->duration = duration;

    if (duration > 0.0f)
    {
        object->step = (object->target - object->start) / object->duration;
    }
    else
    {
        object->step = object->target - object->start;
    }

    object->flags |= 0x200;
}

/**
 * @brief Start the camera motion's screen offset, or with a zero x stop it and clear the offsets and velocities.
 * @param motion Camera motion to update.
 * @param x Horizontal offset; zero stops the offset.
 * @param y Vertical offset.
 */
void func_002097F0(FieldClass1514D0* motion, float x, float y)
{
    if (x == 0.0f)
    {
        motion->unk210_3 = 0;
        motion->unk20 = FieldVec4A(0.0f);
        FieldClass152410* camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);
        camera->unk250.unk20 = FieldVec4A(0.0f);
        motion->unk1A0 = FieldVec4A(0.0f);
        motion->unk1B0 = FieldVec4A(0.0f);
    }
    else
    {
        motion->unk210_3 = 1;
        motion->unk1C0 = x;
        motion->unk1C4 = y;
        motion->unk1C8 = 0.0f;
    }
}

extern "C" void func_002098C0(FieldMotionRange* object, float target, float duration)
{
    if (target == 0.0f)
    {
        FieldVec4A measured;
        FieldVec4A delta;
        FieldVec4A length;
        const FieldVec4A& center = static_cast<FieldState260*>(g_field_context_ref->context->unk14)->unk260;
        delta = object->position;
        delta.x -= center.x;
        delta.y -= center.y;
        delta.z -= center.z;
        measured = delta;
        vu0_length_xyz(&length, &measured);
        object->target = length.x;
    }
    else
    {
        object->target = target;
    }

    if (duration == 0.0f)
    {
        object->start = object->target;
    }
    else
    {
        object->duration = duration;
        object->step = (object->target - object->start) / object->duration;
        object->flags |= 0x100;
    }
}

/**
 * @brief Restore the saved scale, view offsets, field of view and offset, clear the motion flags, turn back to the
 * saved yaw and place the camera at the field camera's position plus its rotated offset.
 * @param object Camera motion.
 */
extern "C" void func_002099B0(FieldClass1514D0* object)
{
    object->unkB4 = object->unkB0 = object->unkB8;
    object->unk98 = object->unk94 = object->unk9C;
    object->unkCC = object->unkC8 = object->unkD0;
    object->unkF0.set(object->unk110);
    object->unk70 &= ~0xEF;
    func_0020A600(object, object->unk150.y - object->unk140.y, 0.0f);

    FieldVec4B quaternion;
    FieldVec4B point;
    FieldVec4B axis(0.0f, 1.0f, 0.0f, object->unk140.y);
    lib_quaternion_from_axis_angle(&quaternion, reinterpret_cast<LibVector4*>(&axis));
    object->unk170 = reinterpret_cast<FieldVec4A&>(quaternion);
    object->unk1D0 = func_004CE930(quaternion);
    const FieldClass150D00& camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk250;
    object->unkF0.w = 1.0f;
    func_00433730(&object->unk1D0, &object->unkF0, &point);
    const FieldVec4A& origin = camera.unk10;
    point += origin;
    object->unk00->set_translation_vector(reinterpret_cast<LibVector4*>(&point));
    object->unk10 = reinterpret_cast<FieldVec4A&>(point);
    object->unk30 = reinterpret_cast<FieldVec4A&>(point);
}

extern "C" void func_00209B30(FieldCopyState* object)
{
    object->dstB8 = object->srcB0;
    object->dst9C = object->src94;
    object->dstD0 = object->srcC8;
    object->dst110 = object->srcF0;
    object->dst150 = object->src140;
}

// TODO: the target keeps both join pads, which only happens with conditional rebuilding off.
#pragma push
#pragma opt_rebuildconditionals off
/**
 * @brief Report whether the motion is busy.
 * @return True while interpolating or while one of the low four motion flags is set.
 */
bool FieldClass1514D0::func_00208C80() const
{
    if (FieldClass151460::func_00208C80()) return true;
    return (unk70 & 0xF) != 0;
}
#pragma pop

extern "C" void func_00209BB0(FieldMotion2* object, float target, float duration)
{
    if (target == 3.402823466e+38f)
    {
        target = object->fallback;
    }

    object->change = target - object->current;
    float zero = 0.0f;

    if (duration != zero)
    {
        object->change /= duration;
    }

    object->target = target;
    object->duration = duration;
    object->flags |= 8;
}

extern "C" void func_00209C20(FieldMotion3* object, float target, float duration)
{
    if (target == 3.402823466e+38f)
    {
        target = object->fallback;
    }

    object->change = target - object->current;
    float zero = 0.0f;

    if (duration != zero)
    {
        object->change /= duration;
    }

    object->target = target;
    object->duration = duration;
    object->flags |= 4;
}

extern "C" void func_00209C90(FieldMotionC8* object, float target, float duration)
{
    float zero = 0.0f;

    if (duration != zero)
    {
        object->duration = duration;
        object->target = target;
        object->change = (target - object->current) / duration;
        object->flags |= 0x20;
    }
    else
    {
        object->current = target;
        object->previous = target;
        object->flags &= ~0x20u;
    }
}

/**
 * @brief Wrap an angle into [-pi, pi] by at most one turn.
 * @param angle Angle to wrap in place.
 */
static inline void wrap_half_turn(float& angle)
{
    if (angle > 3.1415927f)
    {
        angle -= 6.2831855f;
    }

    if (angle < -3.1415927f)
    {
        angle += 6.2831855f;
    }
}

/**
 * @brief Turn the angle motion towards a target by the shorter way: at once with no duration, otherwise over it.
 * @param object Angle motion.
 * @param target Angle to reach.
 * @param duration Time the turn takes; zero applies it at once.
 */
extern "C" void func_00209CF0(FieldMotionAngle* object, float target, float duration)
{
    object->duration = duration;
    wrap_half_turn(object->current);
    wrap_half_turn(object->previous);
    float delta = target - object->current;
    wrap_half_turn(delta);

    if (delta == 0.0f)
    {
        return;
    }

    if (duration == 0.0f)
    {
        object->current = object->previous = delta + object->current;
        return;
    }

    float zero = 0.0f;

    if (duration != zero)
    {
        object->change = delta / duration;
    }

    object->target = delta + object->current;
    object->flags |= 2;
}

/**
 * @brief Store a rotation, turn its yaw by the turn rate wrapped to one revolution, and rebuild the yaw quaternion.
 * @param object Turning object.
 * @param rotation Rotation to store; its y component is the yaw.
 */
extern "C" void func_00209EB0(FieldClass1514D0* object, const FieldVec4A* rotation)
{
    object->unk140 = *rotation;
    object->unk140.y += object->unk130;

    if (object->unk140.y < 0.0f)
    {
        object->unk140.y += 6.2831855f;
    }

    if (object->unk140.y >= 6.2831855f)
    {
        object->unk140.y -= 6.2831855f;
    }

    float angle = object->unk140.y;
    LibVector4 axis;
    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.w = angle;
    axis.z = 0.0f;
    lib_quaternion_from_axis_angle(reinterpret_cast<FieldVec4B*>(&object->unk160), &axis);
}

/**
 * @brief Add a point's first three components to an offset.
 * @param offset Offset, whose fourth component the sum keeps.
 * @param point Point to add.
 * @return The sum.
 */
static inline FieldVec4B field_offset_point(const FieldVec4A& offset, const FieldVec4B& point)
{
    FieldVec4B result(offset);
    result.x += point.x;
    result.y += point.y;
    result.z += point.z;
    return result;
}

/**
 * @brief Copy a FieldVec4B into a FieldVec4A.
 * @param destination Vector receiving the copy.
 * @param source Vector to copy.
 */
static inline void field_store_vector(FieldVec4A& destination, const FieldVec4B& source)
{
    destination = reinterpret_cast<const FieldVec4A&>(source);
}

/**
 * @brief Rebuild the yaw quaternion and matrix from the stored yaw, then place the object at the camera origin plus its rotated offset.
 * @param object Turning object.
 */
extern "C" void func_00209F50(FieldClass1514D0* object)
{
    FieldVec4B quaternion;
    FieldVec4B origin;
    LibVector4 axis;
    float angle = object->unk140.y;
    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.w = angle;
    axis.z = 0.0f;
    lib_quaternion_from_axis_angle(&quaternion, &axis);
    object->unk160 = reinterpret_cast<FieldVec4A&>(quaternion);
    object->unk1D0 = func_004CE930(quaternion);
    object->unk180 = 1.0f;
    object->unk70 &= ~0x81;
    object->unk170 = reinterpret_cast<FieldVec4A&>(quaternion);
    FieldClass152410* camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);
    reinterpret_cast<FieldVec4A&>(origin) = camera->unk250.unk30;
    camera->unk250.unk10 = reinterpret_cast<FieldVec4A&>(origin);
    object->unkF0.w = 1.0f;
    const FieldVec4A& offset = reinterpret_cast<const FieldVec4A&>(object->unkF0);
    field_store_vector(object->unk10, origin = field_offset_point(func_004CF6C0(object->unk1D0, offset), origin));
    object->unk30 = reinterpret_cast<FieldVec4A&>(origin);
}

/**
 * @brief Re-aim the camera from a source, then ease the offset height and distance, the field of view and the turn
 * from their old values to the new ones.
 * @param object Camera controller.
 * @param source Source passed to the controller's aim handler.
 * @param duration Time the changes take.
 */
extern "C" void func_0020A090(FieldClass1514D0* object, void* source, float duration)
{
    LibCamera* camera = static_cast<LibCamera*>(object->unk00);
    float fov = camera->horizontal_fov;
    float turn = object->unk130;
    FieldVec4B offset = object->unkF0;
    object->func_00209160(source, 0);
    object->unkF0.set(offset);
    offset = reinterpret_cast<const FieldVec4B&>(object->unk100) - offset;
    object->unk78 = offset.y / duration;
    object->unk7c = object->unk100.y;
    object->unk74 = duration;
    object->unk70 |= 0x4;
    object->unk124 = offset.z / duration;
    object->unk128 = object->unk100.z;
    object->unk120 = duration;
    object->unk70 |= 0x8;
    object->unkC8 = fov;
    object->unkDC = static_cast<LibCamera*>(object->unk00)->horizontal_fov;
    object->unkD8 = (object->unkDC - fov) / duration;
    object->unkD4 = duration;
    object->unk70 |= 0x40;
    static_cast<LibCamera*>(object->unk00)->horizontal_fov = fov;
    func_0020A600(object, object->unk130 - turn, duration);
    object->unk70 |= 0x80;
}

/**
 * @brief Follow a new camera, then refresh the turn, the saved offset, the field of view, the distance to the field
 * centre and the sound listener.
 * @param source Camera to follow, or null.
 * @param flags Bit 1 eases the turn to the new heading; bit 0 rebuilds the yaw and places the camera.
 */
void FieldClass1514D0::func_00209160(void* source, u32 flags)
{
    if (unk81_2)
    {
        return;
    }

    FieldClass151460::func_00209160(source, flags);
    LibCamera* camera = static_cast<LibCamera*>(source);
    float turn = func_0020A340(this, camera);

    if (flags & 2)
    {
        func_0020A600(this, turn - unk130, 10.0f);
    }

    if (flags & 1)
    {
        func_00209F50(this);
    }

    unk130 = turn;
    unk100 = reinterpret_cast<const FieldVec4A&>(unkF0);
    unkC8 = camera->horizontal_fov;

    FieldVec4A measured;
    FieldVec4A delta;
    FieldVec4A length;
    const FieldVec4A& center = static_cast<FieldState260*>(g_field_context_ref->context->unk14)->unk260;
    delta = unk10;
    delta.x -= center.x;
    delta.y -= center.y;
    delta.z -= center.z;
    measured = delta;
    vu0_length_xyz(&length, &measured);
    unk18C = length.x;
    unk188 = unk18C;
    resident_sound_set_listener(g_sound, unk00, 300.0f, 1000.0f);
}

/**
 * @brief Measure the camera's look-at target: store the height and ground distance from the camera, and return the
 * heading of the target around the camera.
 * @param object Camera controller; receives the height in unkF0.y and the distance in unkF0.z.
 * @param camera Camera transform.
 * @return Heading in radians, or zero when the camera has no target.
 */
extern "C" float func_0020A340(FieldClass1514D0* object, LibLookAtTransform* camera)
{
    LibTransform* target = camera->look_at_target;

    if (!target)
    {
        return 0.0f;
    }

    object->unkF0.y = camera->translation.y - target->translation.y;
    float dx = target->translation.x - camera->translation.x;
    float dz = target->translation.z - camera->translation.z;
    object->unkF0.z = ee_sqrt_in_place(dx * dx + dz * dz);

    float angle;

    if (dx > 0.01f || dx < -0.01f)
    {
        angle = 1.5707964f + atanf(dz / dx);

        if (dx < 0.0f)
        {
            angle = angle + 3.1415927f;
        }
    }
    else if (dz < 0.0f)
    {
        angle = 0.0f;
    }
    else
    {
        angle = 3.1415927f;
    }

    return angle;
}

/**
 * @brief Set the camera motion's yaw, wrapped to [0, 2pi): over a duration, or at once by rebuilding the matrix and
 * placing the camera at the field origin plus its rotated offset.
 * @param object Camera motion.
 * @param angle New yaw.
 * @param duration Time the turn takes; zero or less applies it at once.
 */
extern "C" void func_0020A470(FieldClass1514D0* object, float angle, float duration)
{
    object->unk180 = 0.0f;
    object->unk160 = object->unk170;
    object->unk140.y = angle;

    if (object->unk140.y >= 6.2831855f)
    {
        object->unk140.y -= 6.2831855f;
    }

    if (object->unk140.y < 0.0f)
    {
        object->unk140.y += 6.2831855f;
    }

    if (duration > 0.0f)
    {
        object->unk184 = duration;
        object->unk70 |= 0x1;
        return;
    }

    FieldVec4B quaternion;
    FieldVec4B point;
    FieldVec4B axis(0.0f, 1.0f, 0.0f, object->unk140.y);
    lib_quaternion_from_axis_angle(&quaternion, reinterpret_cast<LibVector4*>(&axis));
    object->unk1D0 = func_004CE930(quaternion);
    object->unkF0.w = 1.0f;
    func_00433730(&object->unk1D0, &object->unkF0, &point);
    const FieldVec4A& origin = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk250.unk30;
    field_store_vector(object->unk30, point += origin);
    object->unk10 = reinterpret_cast<FieldVec4A&>(point);
}

/**
 * @brief Turn the camera motion's yaw by an angle, wrapped to [0, 2pi): over a duration, or at once by rebuilding the
 * matrix and placing the camera at the field origin plus its rotated offset.
 * @param object Camera motion.
 * @param angle Angle to add to the yaw.
 * @param duration Time the turn takes; zero or less applies it at once.
 */
extern "C" void func_0020A600(FieldClass1514D0* object, float angle, float duration)
{
    object->unk180 = 0.0f;
    object->unk160 = object->unk170;
    object->unk140.y += angle;

    if (object->unk140.y >= 6.2831855f)
    {
        object->unk140.y -= 6.2831855f;
    }

    if (object->unk140.y < 0.0f)
    {
        object->unk140.y += 6.2831855f;
    }

    if (duration > 0.0f)
    {
        object->unk184 = duration;
        object->unk70 |= 0x1;
        return;
    }

    FieldVec4B quaternion;
    FieldVec4B point;
    FieldVec4B axis(0.0f, 1.0f, 0.0f, object->unk140.y);
    lib_quaternion_from_axis_angle(&quaternion, reinterpret_cast<LibVector4*>(&axis));
    object->unk1D0 = func_004CE930(quaternion);
    object->unkF0.w = 1.0f;
    func_00433730(&object->unk1D0, &object->unkF0, &point);
    const FieldVec4A& origin = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk250.unk30;
    field_store_vector(object->unk30, point += origin);
    object->unk10 = reinterpret_cast<FieldVec4A&>(point);
}

/**
 * @brief Build the unit quaternion for a rotation about an axis.
 * @param quaternion Receives the quaternion.
 * @param axis Axis in x, y and z, angle in radians in w.
 */
static inline void quaternion_from_axis_angle(FieldVec4B* quaternion, const FieldVec4B& axis)
{
    const LibVector4* axis_angle = reinterpret_cast<const LibVector4*>(&axis);
    lib_quaternion_from_axis_angle(quaternion, axis_angle);
}

/**
 * @brief Move the camera behind a followed object: read its position, add the camera offset rotated by its
 *        orientation, then turn toward the camera source and rebuild the yaw quaternion and matrix.
 * @param object Camera controller.
 * @param target Followed object.
 * @param position Receives the camera position.
 */
extern "C" void func_0020A790(FieldClass1514D0* object, FieldClass152430* target, FieldVec4B* position)
{
    if (!target->func_00204420())
    {
        return;
    }

    LibMatrix44Value matrix;
    FieldVec4B offset;
    FieldVec4B quaternion;

    if (target->test_unk148())
    {
        LibTransform* transform = static_cast<LibTransform*>(target->unk80);

        if (!transform->matrix_ready)
        {
            transform->update_transform_matrix();
        }

        position->x = transform->base_transform.m[0][3];
        position->y = transform->base_transform.m[1][3];
        position->z = transform->base_transform.m[2][3];
        position->w = 1.0f;
        matrix.set(*transform->get_transform_matrix());
        matrix.m[0][3] = 0.0f;
        matrix.m[1][3] = 0.0f;
        matrix.m[2][3] = 0.0f;
    }
    else
    {
        position->set(target->unk20);
        vu0_start_microprogram_720_vf5(&target->unk30);
        matrix_row_vector(matrix, 3).x = 0.0f;
        matrix_row_vector(matrix, 3).y = 0.0f;
        matrix_row_vector(matrix, 3).z = 0.0f;
        matrix_row_vector(matrix, 3).w = 1.0f;
        vu0_wait_microprogram();
        vu0_store_rows_vf8_vf10(&matrix);
    }

    func_00433730(&matrix, &object->unk50, &offset);
    *position += offset;

    float turn = func_0020A340(object, reinterpret_cast<LibLookAtTransform*>(object->unk00));
    object->unk140.y = turn;

    quaternion_from_axis_angle(&quaternion, FieldVec4B(0.0f, 1.0f, 0.0f, turn));
    object->unk170 = reinterpret_cast<FieldVec4A&>(quaternion);
    object->unk160 = reinterpret_cast<FieldVec4A&>(quaternion);
    object->unk1D0 = func_004CE930(quaternion);
    object->unk180 = 1.0f;
}

/**
 * @brief Create the motion's eased-value object unless it already has one.
 * @param motion Camera motion.
 * @return True when the motion has the object, false when it could not be allocated.
 */
static inline bool create_eased_value(FieldClass1514D0* motion)
{
    if (!motion->unk90)
    {
        motion->unk90 = new (0) FieldObject1573D0;

        if (!motion->unk90)
        {
            return false;
        }
    }

    return true;
}

/**
 * @brief Add a point's first three components to a vector.
 * @param vector Vector, whose fourth component the sum keeps.
 * @param point Point to add.
 * @return The sum.
 */
static inline FieldVec4B add_point(const FieldVec4B& vector, const FieldVec4A& point)
{
    FieldVec4B result(vector);
    result.x += point.x;
    result.y += point.y;
    result.z += point.z;
    return result;
}

/**
 * @brief Test whether the camera has a depth-of-field effect.
 * @param camera Camera to test.
 * @return True when the effect exists.
 */
static inline bool has_depth_of_field(const FieldClass152410* camera)
{
    if (camera->depth_of_field)
    {
        return true;
    }

    return false;
}

/**
 * @brief Divide all four components of a vector.
 * @param left Vector to divide.
 * @param right Divisor.
 * @return The divided vector.
 */
static inline FieldVec4B operator/(const FieldVec4B& left, float right)
{
    float scale = 1.0f / right;
    FieldVec4B result(left);
    result.x *= scale;
    result.y *= scale;
    result.z *= scale;
    result.w *= scale;
    return result;
}

/**
 * @brief Step the camera: ease its yaw, offset, roll, zoom, field of view and fog, keep it out of the scenery, lean it
 * after a turn, shake it, then move the followed transform.
 */
void FieldClass1514D0::func_00208E60()
{
    if (!unk210_4)
    {
        if (create_eased_value(this))
        {
            unk210_4 = true;
        }
    }

    if (func_00291110(g_field_context_ref))
    {
        return;
    }

    if (!static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk250.unk00)
    {
        return;
    }

    FieldVec4B previous = reinterpret_cast<const FieldVec4B&>(unk170);

    if (unk81_2)
    {
        return;
    }

    FieldVec4B rotation;
    FieldVec4B target;

    if (unk70 & 1)
    {
        if (unk184 > 0.0f)
        {
            unk180 += field_ticks() / unk184;
        }
        else
        {
            unk180 = 1.0f;
        }

        if (unk180 < 0.0f)
        {
            unk180 = 0.0f;
        }

        if (unk180 >= 1.0f)
        {
            unk180 = 1.0f;
            unk70 &= ~0x81;
        }

        quaternion_from_axis_angle(&target, FieldVec4B(0.0f, 1.0f, 0.0f, unk140.y));
        lib_quaternion_slerp_async(&rotation, reinterpret_cast<const FieldVec4B*>(&unk160), &target, unk180);

        if (!(unk70 & 1))
        {
            unk160 = reinterpret_cast<const FieldVec4A&>(target);
        }
    }
    else
    {
        quaternion_from_axis_angle(&rotation, FieldVec4B(0.0f, 1.0f, 0.0f, unk140.y));
    }

    unk170 = reinterpret_cast<const FieldVec4A&>(rotation);
    quaternion_matrix(&unk1D0, &rotation);

    if (unk70 & 2)
    {
        unkA0 -= field_ticks();

        if (unkA0 <= 0.0f)
        {
            unk98 = unkAC;
            unk70 &= ~2;
        }
        else
        {
            unk98 += unkA8 * field_ticks();
        }
    }

    if (unk70 & 4)
    {
        unk74 -= field_ticks();

        if (unk74 <= 0.0f)
        {
            unkF0.y = unk7c;
            unk70 &= ~4;
        }
        else
        {
            unkF0.y += unk78 * field_ticks();
        }
    }

    if (unk70 & 8)
    {
        unk120 -= field_ticks();

        if (unk120 <= 0.0f)
        {
            unkF0.z = unk128;
            unk70 &= ~8;
        }
        else
        {
            unkF0.z += unk124 * field_ticks();
        }
    }

    if ((unk70 & 0x40) && unk00)
    {
        unkD4 -= field_ticks();

        if (unkD4 <= 0.0f)
        {
            unkC8 = unkDC;
            unk70 &= ~0x40;
        }
        else
        {
            unkC8 += unkD8 * field_ticks();
        }

        static_cast<LibCamera*>(unk00)->horizontal_fov = unkC8;
    }

    if (unk70 & 0x20)
    {
        unkBC -= field_ticks();

        if (unkBC <= 0.0f)
        {
            unkB4 = unkC4;
            unk70 &= ~0x20;
        }
        else
        {
            unkB4 += unkC0 * field_ticks();
        }
    }
    else if (unk90)
    {
        unk90->update();

        FieldObject1573D0* eased = unk90;

        if (eased->running)
        {
            unkB4 = eased->value;

            if (eased->finished)
            {
                eased->running = 0;
            }
        }
    }

    if ((unk70 & 0x200) && unk00)
    {
        unkE8 -= field_ticks();
        unkE0 += unkEC * field_ticks();

        if (unkE8 <= 0.0f)
        {
            unkE0 = unkE4;
            unk70 &= ~0x200;
        }

        static_cast<LibCamera*>(unk00)->set_near_fog_fraction(unkE0);
    }

    if (unk70 & 0x100)
    {
        unk190 -= field_ticks();
        unk188 += unk194 * field_ticks();

        if (unk190 <= 0.0f)
        {
            unk188 = unk18C;
            unk70 &= ~0x100;
        }
    }

    FieldClass152410* camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);
    FieldClass150D00* focus = &camera->unk250;

    switch (camera->unk36e)
    {
    case 1:
    {
        float turn = func_0020A340(this, reinterpret_cast<LibLookAtTransform*>(unk00));
        unk140.y = turn;
        quaternion_from_axis_angle(&rotation, FieldVec4B(0.0f, 1.0f, 0.0f, turn));
        unk170 = reinterpret_cast<const FieldVec4A&>(rotation);
        unk160 = reinterpret_cast<const FieldVec4A&>(rotation);
        unk1D0 = func_004CE930(rotation);
        unk180 = 1.0f;
        break;
    }

    case 0:
    {
        unkF0.w = 1.0f;
        FieldVec4B point = unkF0;
        func_00433730(&unk1D0, &point, &point);
        D_001B6288 = 0x80;
        D_001B628C = 0xFF;
        FieldClass151510* scene = static_cast<FieldClass151510*>(g_field_context_ref->context->unk08->current_object);

        if (scene && focus)
        {
            FieldClass154D20* channel = scene->unkA8;

            if (scene->func_00204420() && channel)
            {
                FieldVec4B origin = reinterpret_cast<const FieldVec4B&>(focus->unk30);
                origin.w = 1.0f;
                FieldVec4B end = point + origin;
                end.w = 1.0f;
                u8 hit = func_0045BD20(channel, &origin, &end);

                if (hit)
                {
                    float back = 0.0f;
                    float limit = unkF0.z;
                    limit = ee_abs(limit);

                    for (;;)
                    {
                        if (limit - back < 200.0f || !hit)
                        {
                            break;
                        }

                        end.set(unkF0);
                        back += 10.0f;
                        end.w = 1.0f;
                        end.y -= back;
                        end.z -= back;
                        func_00433730(&unk1D0, &end, &end);
                        const FieldVec4A& centre = focus->unk30;
                        FieldVec4B probe = add_point(end, centre);
                        probe.w = 1.0f;
                        hit = func_0045BD20(channel, &origin, &probe);
                    }

                    if (back != 0.0f)
                    {
                        point.set(end);
                        point.y -= 100.0f;
                    }
                }
            }
        }

        const FieldVec4A& centre = camera->unk250.unk30;
        point += centre;
        point.w = 1.0f;
        unk30 = reinterpret_cast<const FieldVec4A&>(point);
        break;
    }

    case 3:
    {
        FieldClass152430* actor = focus->unka0;
        FieldVec4B place(0.0f, 0.0f, 0.0f, 0.0f);
        func_0020A790(this, actor, &place);
        unk30 = reinterpret_cast<const FieldVec4A&>(place);
        break;
    }
    }

    if (unk210_0_1)
    {
        LibMatrix44Value before;
        LibMatrix44Value after;
        quaternion_matrix(&before, &previous);
        quaternion_matrix(&after, &unk170);
        vu0_start_microprogram_2d0_vf1_vf4(&before);
        vu0_wait_microprogram();
        vu0_store_vf1_vf4(&before);
        after = func_004CF7C0(before, after);
        FieldVec4B axis(1.0f, 0.0f, 0.0f, 1.0f);
        func_00433730(&after, &axis, &axis);
        float angle = axis.x != 0.0f ? atanf(axis.z / axis.x) : 0.0f;

        if (angle > 0.07f)
        {
            angle = 0.07f;
        }

        if (angle < -0.07f)
        {
            angle = -0.07f;
        }

        if (unk210_0_1 == 1)
        {
            angle = -angle;
        }

        func_00209CF0(reinterpret_cast<FieldMotionAngle*>(this), 10.0f * angle, 30.0f);
    }

    if (unk210_3)
    {
        if (unk1C8 <= 0.0f)
        {
            s32 range = 100.0f * unk1C0;
            unk1C8 = unk1C0 / unk1C4 + 0.01f * resident_random_range(0, range);

            if (!focus->func_00208C80())
            {
                FieldVec4B angles = reinterpret_cast<const FieldVec4B&>(unk10);
                lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&angles), reinterpret_cast<const LibVector4*>(&focus->unk10), 0.0f);
                FieldVec4B quaternion;
                lib_quaternion_from_euler(&quaternion, &angles.x);
                LibMatrix44Value matrix;
                quaternion_matrix(&matrix, &quaternion);
                unk1A0.x = 0.01f * resident_random_range(-range, range);
                unk1A0.y = 0.01f * resident_random_range(-range, range);
                unk1A0.z = 0.0f;
                func_00433730(&matrix, &unk1A0, &unk1A0);
            }
            else
            {
                const FieldVec4A* zero = &FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
                unk1A0 = *zero;
            }

            reinterpret_cast<FieldVec4B&>(unk1B0) = (reinterpret_cast<const FieldVec4B&>(unk1A0) - reinterpret_cast<const FieldVec4B&>(unk20)) / unk1C8;
        }
        else
        {
            unk1C8 -= field_ticks();
            FieldVec4B offset = reinterpret_cast<const FieldVec4B&>(focus->unk20);
            offset += reinterpret_cast<const FieldVec4B&>(unk1B0) * field_ticks();
            focus->unk20 = reinterpret_cast<const FieldVec4A&>(offset);
        }
    }

    FieldClass151460::func_00208E60();
    func_00208C90(unk98, &unk94, 0.1f, 1.0f);
    func_00208C90(unkB4, &unkB0, 0.1f, 1.0f);

    if (!g_field_context_ref->context->unk08->current_object)
    {
        return;
    }

    LibCamera* view = static_cast<LibCamera*>(unk00);

    if (!view)
    {
        return;
    }

    FieldVec4B place = reinterpret_cast<const FieldVec4B&>(unk10) + reinterpret_cast<const FieldVec4B&>(unk20);
    place.w = 1.0f;
    view->set_translation_vector(reinterpret_cast<const LibVector4*>(&place));
    view->roll_angle = unk94;

    if (reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1))->widescreen)
    {
        view->width_scale = 0.8148148f * unkB0;
    }
    else
    {
        view->width_scale = unkB0;
    }

    if (!has_depth_of_field(static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)))
    {
        view->unk244 = unk188;
    }
}

/** @brief Delete the eased-value object, then destroy the base motion. */
FieldClass1514D0::~FieldClass1514D0()
{
    delete unk90;
    unk90 = 0;
}

/** @brief Set the default scale, view offset, axes and matrix. */
FieldClass1514D0::FieldClass1514D0()
{
    unk80 = 0;
    unk94 = 0.0f;
    unkB0 = 1.0f;
    unk9C = unk98 = unk94;
    unkB8 = unkB4 = unkB0;
    unk184 = 10.0f;
    unk90 = 0;
    unkF0 = FieldVec4A(0.0f, -320.0f, 160.0f, 1.0f);
    unk130 = 0;
    unk140 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk160 = FieldVec4A(0.0f, 1.0f, 0.0f, 0.0f);
    unk170 = FieldVec4A(0.0f, 1.0f, 0.0f, 0.0f);
    unk1A0 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk1B0 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk180 = 1.0f;
    unk210_2 = 1;
    unk210_3 = 0;
    unk12C = 0;
    unk210_0_1 = 0;
    unk90 = 0;
    unk1D0.set_identity();
}
