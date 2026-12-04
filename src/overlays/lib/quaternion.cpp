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

#define HALF_PI 1.57079637050628662109375f

/**
 * @brief Interpolate along the shorter quaternion arc and normalize the result.
 *
 * Same result as lib_quaternion_slerp, but the sines run on the VU0 microprogram while the CPU waits.
 * @param output Aligned destination quaternion; may alias either input.
 * @param first First aligned quaternion.
 * @param second Second aligned quaternion.
 * @param fraction Interpolation fraction.
 */
extern "C" void lib_quaternion_slerp_async(FieldVec4B* output, const FieldVec4B* first, const FieldVec4B* second, float fraction)
{
    float linear_threshold = 0.01f;
    float dot = ((first->x * second->x + first->y * second->y) + first->z * second->z) + first->w * second->w;
    float full_weight = 1.0f;
    bool negative;
    float angle;

    if (!(dot < 0.0f))
    {
        negative = false;
        angle = func_004CD010(dot);
    }
    else
    {
        negative = true;
        angle = func_004CD010(-dot);
    }

    if (angle < linear_threshold)
    {
        FieldVec4A weights;
        weights.y = fraction;
        weights.x = full_weight - fraction;

        if (negative)
        {
            vu0_quaternion_linear_negative(first, second, &weights);
        }
        else
        {
            vu0_quaternion_linear_positive(first, second, &weights);
        }
    }
    else if (negative)
    {
        func_004CD2C0(angle * (full_weight - fraction), angle * fraction, angle);
        vu0_quaternion_spherical_negative_wait(first, second);
    }
    else
    {
        func_004CD2C0(angle * (full_weight - fraction), angle * fraction, angle);
        vu0_quaternion_spherical_positive_wait(first, second);
    }

    vu0_quaternion_norm_begin();
    ee_prefetch(output);
    vu0_quaternion_norm_finish(output);
}

/**
 * @brief Convert a quaternion by mapping each matrix row from (x, y, z) to (x, -z, y).
 * @param quaternion Source quaternion.
 * @return Quaternion extracted from the converted matrix.
 */
extern "C" FieldVec4B func_004CD570(const FieldVec4B& quaternion)
{
    LibMatrix44Value source = func_004CE980(quaternion);
    LibMatrix44Value converted;
    FieldVec4B result;
    ((unsigned __int128*)&converted)[0] = 0;
    ((unsigned __int128*)&converted)[1] = 0;
    ((unsigned __int128*)&converted)[2] = 0;
    ((unsigned __int128*)&converted)[3] = 0;
    const FieldVec4A& source_row1 = matrix_row_vector(source, 1);
    FieldVec4A& row1 = matrix_row_vector(converted, 1);
    const FieldVec4A& source_row2 = matrix_row_vector(source, 2);
    FieldVec4A& row2 = matrix_row_vector(converted, 2);
    converted.m[0][0] = source.m[0][0];
    row1.x = source_row1.x;
    row2.x = source_row2.x;
    converted.m[0][1] = -source.m[0][2];
    row1.y = -source_row1.z;
    row2.y = -source_row2.z;
    converted.m[0][2] = source.m[0][1];
    row1.z = source_row1.y;
    row2.z = source_row2.y;
    converted.m[3][3] = 1.0f;
    lib_matrix_to_quaternion(&result, &converted);
    return result;
}

/**
 * @brief Interpolate along the shorter quaternion arc and normalize the result.
 * @param output Aligned destination quaternion; may alias either input.
 * @param first First aligned quaternion.
 * @param second Second aligned quaternion.
 * @param fraction Interpolation fraction.
 */
extern "C" void lib_quaternion_slerp(FieldVec4B* output, const FieldVec4B* first, const FieldVec4B* second, float fraction)
{
    float dot = ((first->x * second->x + first->y * second->y) + first->z * second->z) + first->w * second->w;
    bool negative;
    float angle;

    if (!(dot < 0.0f))
    {
        negative = false;
        angle = func_004CD010(dot);
    }
    else
    {
        negative = true;
        angle = func_004CD010(-dot);
    }

    if (angle < 0.01f)
    {
        FieldVec4A weights;
        weights.y = fraction;
        weights.x = 1.0f - fraction;

        if (negative)
        {
            vu0_quaternion_linear_negative(first, second, &weights);
        }
        else
        {
            vu0_quaternion_linear_positive(first, second, &weights);
        }
    }
    else if (negative)
    {
        FieldVec4A sines;
        func_004CA090(&sines, angle * (1.0f - fraction), angle * fraction, angle);
        vu0_quaternion_spherical_negative(first, second);
    }
    else
    {
        FieldVec4A sines;
        func_004CA090(&sines, angle * (1.0f - fraction), angle * fraction, angle);
        vu0_quaternion_spherical_positive(first, second);
    }

    vu0_quaternion_norm_begin();
    vu0_quaternion_norm_finish(output);
}

/**
 * @brief Build the unit quaternion for a rotation about an axis.
 * @param output Receives the quaternion.
 * @param axis_angle Axis in x, y and z, angle in radians in w.
 */
void lib_quaternion_from_axis_angle(FieldVec4B* output, const LibVector4* axis_angle)
{
    quaternion_from_axis_angle(output, axis_angle);
}

/**
 * @brief Normalize a quaternion in place.
 * @param quaternion Quaternion to normalize.
 */
void lib_normalize_quaternion(FieldVec4B* quaternion)
{
    normalize_quaternion(quaternion);
}

/**
 * @brief Build a quaternion's rotation matrix with the VU0 microprogram at 0x720.
 * @param quaternion Source quaternion.
 * @return Rotation matrix.
 */
static inline LibMatrix44Value quaternion_rotation_matrix(const void* quaternion)
{
    LibMatrix44Value result;
    vu0_start_microprogram_720_vf5(quaternion);
    vu0_wait_microprogram();
    vu0_store_vf8_vf11(&result);
    return result;
}

/**
 * @brief Extract rotation angles from a quaternion, through its rotation matrix.
 * @param angles Receives the angles about x, y and z.
 * @param quaternion Source quaternion.
 */
void func_004CD8C0(LibVector4* angles, const LibVector4* quaternion)
{
    LibVector4 result;
    FieldVec4B normalized(quaternion->x, quaternion->y, quaternion->z, quaternion->w);

    normalize_quaternion(&normalized);

    LibMatrix44Value matrix = quaternion_rotation_matrix(quaternion);

    result.z = -func_00142048(matrix.m[0][1]);
    float cosine = lib_cosine(result.z);

    if (cosine != 0.0f)
    {
        result.x = -func_004CD010(matrix.m[1][1] / cosine);

        if (-cosine * matrix.m[2][1] < 0.0f)
        {
            result.x = -result.x;
        }

        result.y = func_004CD010(matrix.m[0][0] / cosine);

        if (cosine * matrix.m[0][2] > 0.0f)
        {
            result.y = -result.y;
        }
    }
    else
    {
        result.x = 0.0f;
        result.y = 0.0f;
    }

    *reinterpret_cast<unsigned __int128*>(angles) = *reinterpret_cast<const unsigned __int128*>(&result);
}

/**
 * @brief Extract rotation components from a quaternion.
 * @param angles Destination rotation vector.
 * @param quaternion Source quaternion.
 */
void func_004CDA40(LibVector4* angles, const LibVector4* quaternion)
{
    LibVector4 result;
    FieldVec4B normalized(quaternion->x, quaternion->y, quaternion->z, quaternion->w);

    normalize_quaternion(&normalized);

    LibMatrix44Value matrix = quaternion_rotation_matrix(quaternion);

    result.x = -func_00142048(matrix.m[1][2]);
    float cosine = lib_cosine(result.x);

    if (cosine != 0.0f)
    {
        result.z = func_004CD010(matrix.m[1][1] / cosine);

        if (-cosine * matrix.m[1][0] < 0.0f)
        {
            result.z = -result.z;
        }

        result.y = func_004CD010(matrix.m[2][2] / cosine);

        if (cosine * matrix.m[2][0] > 0.0f)
        {
            result.y = -result.y;
        }
    }
    else
    {
        result.y = 0.0f;
        result.z = 0.0f;
    }

    *reinterpret_cast<unsigned __int128*>(angles) = *reinterpret_cast<const unsigned __int128*>(&result);
}

/**
 * @brief Build the unit quaternion for three rotation angles about the positive axes: the product (y * x) * z of the
 *        three rotations, normalized.
 * @param orientation Receives the quaternion.
 * @param angles Angles in radians about x, y and z.
 */
extern "C" void func_004CDBC0(LibVector4* orientation, const LibVector4* angles)
{
    LibVector4 x_axis;
    LibVector4 y_axis;
    LibVector4 z_axis;
    FieldVec4B x_rotation;
    FieldVec4B y_rotation;
    FieldVec4B z_rotation;
    FieldVec4B rotation;

    set_vector(&x_axis, 1.0f, 0.0f, 0.0f, angles->x);
    set_vector(&y_axis, 0.0f, 1.0f, 0.0f, angles->y);
    set_vector(&z_axis, 0.0f, 0.0f, 1.0f, angles->z);
    quaternion_from_axis_angle(&x_rotation, &x_axis);
    quaternion_from_axis_angle(&y_rotation, &y_axis);
    quaternion_from_axis_angle(&z_rotation, &z_axis);
    rotation = multiply_rotations(y_rotation, x_rotation);
    rotation = multiply_rotations(rotation, z_rotation);
    normalize_quaternion(&rotation);
    *reinterpret_cast<FieldVec4B*>(orientation) = rotation;
}

/**
 * @brief Build the unit quaternion for three rotation angles about the negative axes: the product (y * z) * x of the
 *        three rotations, normalized.
 * @param output Receives the quaternion.
 * @param angles Angles in radians about x, y and z.
 */
extern "C" void func_004CE040(LibVector4* output, const LibVector4* angles)
{
    LibVector4 x_axis;
    LibVector4 y_axis;
    LibVector4 z_axis;
    FieldVec4B x_rotation;
    FieldVec4B y_rotation;
    FieldVec4B z_rotation;
    FieldVec4B rotation;

    set_vector(&x_axis, -1.0f, 0.0f, 0.0f, angles->x);
    set_vector(&y_axis, 0.0f, -1.0f, 0.0f, angles->y);
    set_vector(&z_axis, 0.0f, 0.0f, -1.0f, angles->z);
    quaternion_from_axis_angle(&x_rotation, &x_axis);
    quaternion_from_axis_angle(&y_rotation, &y_axis);
    quaternion_from_axis_angle(&z_rotation, &z_axis);
    rotation = multiply_rotations(y_rotation, z_rotation);
    rotation = multiply_rotations(rotation, x_rotation);
    normalize_quaternion(&rotation);
    *reinterpret_cast<FieldVec4B*>(output) = rotation;
}

/**
 * @brief Build the unit quaternion for three rotation angles.
 *
 * The x and y angles turn about the negative axes and z about the positive axis. The result is the product
 * z * (x * y) of the three rotations, normalized.
 * @param output Receives the quaternion.
 * @param angles Angles in radians about x, y and z.
 */
void lib_quaternion_from_euler(FieldVec4B* output, const float* angles)
{
    LibVector4 x_axis;
    LibVector4 y_axis;
    LibVector4 z_axis;
    FieldVec4B x_rotation;
    FieldVec4B y_rotation;
    FieldVec4B z_rotation;
    FieldVec4B rotation;

    set_vector(&x_axis, -1.0f, 0.0f, 0.0f, angles[0]);
    set_vector(&y_axis, 0.0f, -1.0f, 0.0f, angles[1]);
    set_vector(&z_axis, 0.0f, 0.0f, 1.0f, angles[2]);
    quaternion_from_axis_angle(&x_rotation, &x_axis);
    quaternion_from_axis_angle(&y_rotation, &y_axis);
    quaternion_from_axis_angle(&z_rotation, &z_axis);
    rotation = multiply_rotations(x_rotation, y_rotation);
    *output = multiply_rotations(z_rotation, rotation);
    normalize_quaternion(output);
}

/**
 * @brief Build a quaternion's rotation matrix with the VU0 microprogram at 0x720.
 * @param quaternion Source quaternion.
 * @return Rotation matrix.
 */
LibMatrix44Value func_004CE930(const FieldVec4B& quaternion)
{
    LibMatrix44Value result;
    vu0_start_microprogram_720_vf5(&quaternion);
    vu0_wait_microprogram();
    vu0_store_vf8_vf11(&result);
    return result;
}

/**
 * @brief Build a matrix from quaternion products, retaining the quaternion's squared norm.
 * @param quaternion Quaternion components in x, y, z, w order.
 * @return Row-vector rotation matrix with the squared norm in its homogeneous diagonal.
 */
extern "C" LibMatrix44Value func_004CE980(const FieldVec4B& quaternion)
{
    LibMatrix44Value result;
    float xx = quaternion.x * quaternion.x;
    float yy = quaternion.y * quaternion.y;
    float zz = quaternion.z * quaternion.z;
    float ww = quaternion.w * quaternion.w;
    float xy = 2.0f * quaternion.x * quaternion.y;
    float wz = 2.0f * quaternion.w * quaternion.z;
    float yz = 2.0f * quaternion.y * quaternion.z;
    float wx = 2.0f * quaternion.w * quaternion.x;
    float xz = 2.0f * quaternion.x * quaternion.z;
    float wy = 2.0f * quaternion.w * quaternion.y;
    float w_plus_x = ww + xx;
    float w_minus_x = ww - xx;
    result.m[0][0] = w_plus_x - yy - zz;
    result.m[0][1] = xy + wz;
    result.m[0][2] = xz - wy;
    result.m[0][3] = 0.0f;
    FieldVec4A& row1 = matrix_row_vector(result, 1);
    row1.x = xy - wz;
    row1.y = (yy + w_minus_x) - zz;
    row1.z = yz + wx;
    row1.w = 0.0f;
    FieldVec4A& row2 = matrix_row_vector(result, 2);
    row2.x = xz + wy;
    row2.y = yz - wx;
    row2.z = zz + (w_minus_x - yy);
    row2.w = 0.0f;
    FieldVec4A& row3 = matrix_row_vector(result, 3);
    row3.x = 0.0f;
    row3.y = 0.0f;
    row3.z = 0.0f;
    row3.w = zz + (yy + w_plus_x);
    return result;
}

/**
 * @brief Add all four components to a quaternion and return its updated value.
 * @param first Quaternion to update.
 * @param second Quaternion components to add.
 * @return Copy of the updated quaternion.
 */
extern "C" FieldVec4B lib_quaternion_add_assign(FieldVec4B& first, const FieldVec4B& second)
{
    first.x = first.x + second.x;
    first.y = first.y + second.y;
    first.z = first.z + second.z;
    first.w = first.w + second.w;
    return first;
}

/**
 * @brief Multiply a quaternion by a second quaternion and return its updated value.
 * @param first Quaternion to update with first * second.
 * @param second Right-hand quaternion factor.
 * @return Copy of the updated quaternion.
 */
extern "C" FieldVec4B lib_quaternion_multiply_assign(FieldVec4B& first, const FieldVec4B& second)
{
    vu0_quaternion_multiply_assign(&first, &second);
    return first;
}

/**
 * @brief Divide a quaternion's conjugate by its squared norm.
 * @param quaternion Quaternion to invert.
 * @return Inverse quaternion.
 */
extern "C" FieldVec4B lib_quaternion_inverse(const FieldVec4B& quaternion)
{
    FieldVec4B result;
    float w = quaternion.w;
    float reciprocal_norm = 1.0f / (((quaternion.x * quaternion.x + quaternion.y * quaternion.y) + quaternion.z * quaternion.z) + w * w);
    result.w = w * reciprocal_norm;
    result.x = -quaternion.x * reciprocal_norm;
    result.y = -quaternion.y * reciprocal_norm;
    result.z = -quaternion.z * reciprocal_norm;
    return result;
}

/**
 * @brief Extract three rotation components from a matrix.
 * @param angles Destination for three floats.
 * @param matrix Transformation matrix.
 */
void func_004CEBA0(float* angles, const LibMatrix44Value* matrix)
{
    LibMatrix44Value rows;

    vu0_start_microprogram_830_matrix(matrix);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&rows);
    angles[0] = -func_00142048(rows.m[1][2]);
    float cosine = lib_cosine(angles[0]);

    if (cosine != 0.0f)
    {
        angles[2] = func_004CD010(rows.m[1][1] / cosine);

        if (-cosine * rows.m[1][0] < 0.0f)
        {
            angles[2] = -angles[2];
        }

        angles[1] = func_004CD010(rows.m[2][2] / cosine);

        if (cosine * rows.m[2][0] > 0.0f)
        {
            angles[1] = -angles[1];
        }
    }
    else
    {
        angles[1] = 0.0f;
        angles[2] = 0.0f;
    }
}

/**
 * @brief Transpose a matrix.
 * @param input Source matrix.
 * @return Transposed matrix.
 */
LibMatrix44Value func_004CECD0(const LibMatrix44Value& input)
{
    LibMatrix44Value result;
    ee_transpose_matrix(&result, &input);
    return result;
}

/**
 * @brief Replace a position with direction angles toward a target, using the XY plane for heading.
 * @param value Source position, overwritten with elevation in x, heading in z, and w set to one.
 * @param target Target position; only x, y, and z are read.
 * @param y_angle Angle to store in the y component.
 */
extern "C" void lib_direction_angles_xy(LibVector4* value, const LibVector4* target, float y_angle)
{
    FieldVec4A delta;
    delta.x = target->x - value->x;
    delta.y = target->y - value->y;
    delta.z = target->z - value->z;
    float x_squared = delta.x * delta.x;
    float y_squared = delta.y * delta.y;

    if (x_squared == 0.0f && y_squared == 0.0f)
    {
        if (delta.z < 0.0f)
        {
            value->x = HALF_PI;
        }
        else
        {
            value->x = -HALF_PI;
        }

        value->z = 0.0f;
    }
    else
    {
        float horizontal_squared = x_squared + y_squared;
        float horizontal_distance = __sqrt(horizontal_squared, horizontal_squared);
        value->x = func_00142148(-delta.z, horizontal_distance);
        value->z = func_00142148(delta.x, delta.y);
    }

    value->y = y_angle;
    value->w = 1.0f;
}

/**
 * @brief Replace a position with direction angles toward a target, using the XZ plane for heading.
 * @param value Source position, overwritten with elevation in x, heading in y, and w set to one.
 * @param target Target position; only x, y, and z are read.
 * @param z_angle Angle to store in the z component.
 */
extern "C" void lib_direction_angles_xz(LibVector4* value, const LibVector4* target, float z_angle)
{
    float dx = target->x - value->x;
    float dy = target->y - value->y;
    float dz = target->z - value->z;
    FieldVec4A delta(dx, dy, dz, 0.0f);
    float x_squared = delta.x * delta.x;
    float z_squared = delta.z * delta.z;

    if (x_squared == 0.0f && z_squared == 0.0f)
    {
        if (delta.y < 0.0f)
        {
            value->x = HALF_PI;
        }
        else
        {
            value->x = -HALF_PI;
        }

        value->y = 0.0f;
    }
    else
    {
        float horizontal_squared = x_squared + z_squared;
        float horizontal_distance = __sqrt(horizontal_squared, horizontal_squared);
        value->x = func_00142148(-delta.y, horizontal_distance);
        value->y = func_00142148(delta.x, delta.z);
    }

    value->z = z_angle;
    value->w = 1.0f;
}

/**
 * @brief Invert an orthonormal rotation and its row-vector translation.
 * @param input Source matrix.
 * @param output Destination matrix, distinct from input.
 */
extern "C" void func_004CEF20(const LibMatrix44Value* input, LibMatrix44Value* output)
{
    ((unsigned __int128*)output)[0] = 0;
    ((unsigned __int128*)output)[1] = 0;
    ((unsigned __int128*)output)[2] = 0;
    ((unsigned __int128*)output)[3] = 0;
    output->m[0][0] = 1.0f;
    output->m[1][1] = 1.0f;
    output->m[2][2] = 1.0f;
    output->m[3][3] = 1.0f;
    s32 row;
    s32 column;

    for (row = 0; row < 3; row++)
    {
        for (column = 0; column < 3; column++)
        {
            float* output_row = output->m[row];
            const float* input_row = input->m[column];
            output_row[column] = input_row[row];
        }
    }

    vu0_inverse_translation(output, input);
}

/**
 * @brief Invert a rigid transform: transpose its rotation and rotate the negated translation back.
 * @param input Transform to invert.
 * @param output Receives the inverse.
 */
void func_004CEFD0(const LibMatrix44Value* input, LibMatrix44Value* output)
{
    LibVector4 translation;

    ((unsigned __int128*)output)[0] = 0;
    ((unsigned __int128*)output)[1] = 0;
    ((unsigned __int128*)output)[2] = 0;
    ((unsigned __int128*)output)[3] = 0;
    output->m[0][0] = 1.0f;
    output->m[1][1] = 1.0f;
    output->m[2][2] = 1.0f;
    output->m[3][3] = 1.0f;
    translation.x = input->m[0][3];
    translation.y = input->m[1][3];
    translation.z = input->m[2][3];
    vu0_rotate_translation_vf4(&translation, input);
    ee_transpose_matrix(output, input);
    vu0_store_vf4(&translation);
    matrix_row_vector(*output, 0).w = -translation.x;
    matrix_row_vector(*output, 1).w = -translation.y;
    matrix_row_vector(*output, 2).w = -translation.z;
}

/**
 * @brief Invert an orthonormal rotation and its translation column.
 * @param input Source transformation matrix.
 * @return Inverse transformation matrix.
 */
extern "C" LibMatrix44Value func_004CF0B0(const LibMatrix44Value& input)
{
    LibMatrix44Value result;
    FieldVec4B translation;
    ((unsigned __int128*)&result)[0] = 0;
    ((unsigned __int128*)&result)[1] = 0;
    ((unsigned __int128*)&result)[2] = 0;
    ((unsigned __int128*)&result)[3] = 0;
    result.m[0][0] = 1.0f;
    result.m[1][1] = 1.0f;
    result.m[2][2] = 1.0f;
    result.m[3][3] = 1.0f;

    for (s32 row = 0; row < 3; row++)
    {
        for (s32 column = 0; column < 3; column++)
        {
            float* output_row = result.m[row];
            const float* input_row = input.m[column];
            output_row[column] = input_row[row];
        }
    }

    translation.x = input.m[0][3];
    translation.y = input.m[1][3];
    translation.z = input.m[2][3];
    vu0_transform_translation(&translation, &input);
    result.m[0][3] = -translation.x;
    result.m[1][3] = -translation.y;
    result.m[2][3] = -translation.z;
    return result;
}

/**
 * @brief Invert a nonsingular matrix.
 * @param input Source matrix.
 * @param output Destination matrix, which may alias input.
 */
extern "C" void func_004CF1C0(const LibMatrix44Value* input, LibMatrix44Value* output)
{
    s32 permutation[4];
    LibMatrix44Value work;
    LibMatrix44Value scaled;
    vu0_inverse_load(input);
    permutation[0] = 0;
    vu0_inverse_maximum_row1();
    permutation[1] = 1;
    vu0_inverse_maximum_row2();
    permutation[2] = 2;
    vu0_inverse_maximum_row3();
    permutation[3] = 3;
    vu0_inverse_divide_x();
    *(FieldVec4A*)work.m[0] = matrix_row_vector(*input, 0);
    vu0_inverse_scale_row0();
    *(FieldVec4A*)work.m[1] = matrix_row_vector(*input, 1);
    vu0_inverse_scale_row1();
    vu0_inverse_store_row0(&scaled);
    *(FieldVec4A*)work.m[2] = matrix_row_vector(*input, 2);
    vu0_inverse_scale_row2();
    vu0_inverse_store_row1(&scaled);
    *(FieldVec4A*)work.m[3] = matrix_row_vector(*input, 3);
    vu0_inverse_scale_row3();
    vu0_inverse_store_row2(&scaled);
    s32 index;

    for (s32 column = 0; column < 4; column++)
    {
        float pivot_weight = -1.0f;

        for (s32 row = column; row < 4; row++)
        {
            const float* scaled_column = scaled.m[column];
            float candidate = scaled_column[permutation[row]];

            if (!(candidate <= pivot_weight))
            {
                pivot_weight = candidate;
                index = row;
            }
        }

        s32 pivot_row = permutation[index];

        if (index != column)
        {
            permutation[index] = permutation[column];
            permutation[column] = pivot_row;
        }

        s32 row;
        float* work_column = work.m[column];
        pivot_weight = 1.0f / work_column[pivot_row];

        for (row = column + 1; row < 4; row++)
        {
            s32 next_row = permutation[row];
            work_column[next_row] *= pivot_weight;
            float factor = work_column[next_row];

            for (index = column + 1; index < 4; index++)
            {
                float* work_row = work.m[index];
                work_row[next_row] -= factor * work_row[pivot_row];
            }
        }
    }

    for (s32 row = 0; row < 4; row++)
    {
        for (s32 column = 0; column < 4; column++)
        {
            s32 pivot_row = permutation[column];
            float value = (float)(pivot_row == row);

            for (s32 inner = 0; inner < column; inner++)
            {
                const float* work_row = work.m[inner];
                const float* output_row = output->m[row];
                value -= work_row[pivot_row] * output_row[inner];
            }

            output->m[row][column] = value;
        }

        for (s32 column = 3; column >= 0; column--)
        {
            float value = output->m[row][column];
            s32 pivot_row = permutation[column];

            for (s32 inner = column + 1; inner < 4; inner++)
            {
                const float* work_row = work.m[inner];
                const float* output_row = output->m[row];
                value -= work_row[pivot_row] * output_row[inner];
            }

            const float* work_row = work.m[column];
            float* output_row = output->m[row];
            output_row[column] = value / work_row[pivot_row];
        }
    }
}

/**
 * @brief Run a matrix through the VU0 microprogram at 0x2D0.
 * @param input Source matrix (vf1-vf4).
 * @return Result matrix.
 */
LibMatrix44Value func_004CF580(const LibMatrix44Value& input)
{
    LibMatrix44Value result;
    vu0_start_microprogram_2d0_vf1_vf4(&input);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&result);
    return result;
}

/**
 * @brief Normalize the first three floating-point components in place.
 * @param value At least three components with nonzero squared length.
 */
void lib_normalize_vector3(float* value)
{
    float scale = ee_rsqrt(1.0f, value[0] * value[0] + value[1] * value[1] + value[2] * value[2]);
    value[0] *= scale;
    value[1] *= scale;
    value[2] *= scale;
}

/**
 * @brief Normalize four floating-point components in place, leaving a zero vector unchanged.
 * @param value Four components, such as a quaternion.
 */
void func_004CF640(float* value)
{
    float length = value[0] * value[0] + value[1] * value[1] + value[2] * value[2] + value[3] * value[3];

    if (length != 0.0f)
    {
        float scale = ee_rsqrt(1.0f, length);
        value[0] *= scale;
        value[1] *= scale;
        value[2] *= scale;
        value[3] *= scale;
    }
}

/**
 * @brief Multiply a matrix by a column vector.
 * @param matrix Source matrix.
 * @param value Source vector.
 * @return Transformed vector.
 */
extern "C" FieldVec4A func_004CF6C0(const LibMatrix44Value& matrix, const FieldVec4A& value)
{
    FieldVec4A result;
    result.x = matrix.m[0][0] * value.x + matrix.m[0][1] * value.y + matrix.m[0][2] * value.z + matrix.m[0][3] * value.w;
    result.y = matrix.m[1][0] * value.x + matrix.m[1][1] * value.y + matrix.m[1][2] * value.z + matrix.m[1][3] * value.w;
    result.z = matrix.m[2][0] * value.x + matrix.m[2][1] * value.y + matrix.m[2][2] * value.z + matrix.m[2][3] * value.w;
    result.w = matrix.m[3][0] * value.x + matrix.m[3][1] * value.y + matrix.m[3][2] * value.z + matrix.m[3][3] * value.w;
    return result;
}

/**
 * @brief Combine two matrices with the VU0 microprogram at 0x250.
 * @param left First matrix (vf1-vf4).
 * @param right Second matrix (vf5-vf8).
 * @return Combined matrix.
 */
LibMatrix44Value func_004CF7C0(const LibMatrix44Value& left, const LibMatrix44Value& right)
{
    LibMatrix44Value result;
    vu0_start_microprogram_250_vf1_vf8(&left, &right);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&result);
    return result;
}

/**
 * @brief Multiply a row vector by a matrix.
 * @param value Source vector.
 * @param matrix Source matrix.
 * @return Transformed vector.
 */
extern "C" FieldVec4A func_004CF830(const FieldVec4B& value, const LibMatrix44Value& matrix)
{
    FieldVec4A result;
    result.x = value.x * matrix.m[0][0] + value.y * matrix.m[1][0] + value.z * matrix.m[2][0] + value.w * matrix.m[3][0];
    result.y = value.y * matrix.m[1][1] + value.x * matrix.m[0][1] + value.z * matrix.m[2][1] + value.w * matrix.m[3][1];
    result.z = value.y * matrix.m[1][2] + value.x * matrix.m[0][2] + value.z * matrix.m[2][2] + value.w * matrix.m[3][2];
    result.w = value.y * matrix.m[1][3] + value.x * matrix.m[0][3] + value.z * matrix.m[2][3] + value.w * matrix.m[3][3];
    return result;
}

/**
 * @brief Build a matrix from a camera's screen bounds.
 * @param output Destination matrix.
 * @param min Screen minimum corner.
 * @param max Screen maximum corner.
 * @param distance Projection distance.
 * @param aspect Aspect factor.
 */
extern "C" void func_004CF930(LibMatrix44Value* output, const FieldVec4A* min, const FieldVec4A* max, float distance, float aspect)
{
    float far = max->z;
    float near = min->z;
    float two = 2.0f;
    float centre_x;
    float centre_y;
    float width;
    // TODO: limit holds min->y and then 4090 because that's the only way I've found to match the target's order.
    float limit;
    width = max->x;
    centre_x = min->x;
    width -= centre_x;
    width /= two;
    limit = min->y;
    centre_y = limit + (max->y - limit) / two;
    centre_x += width;
    ((unsigned __int128*)output)[0] = 0;
    ((unsigned __int128*)output)[1] = 0;
    ((unsigned __int128*)output)[2] = 0;
    ((unsigned __int128*)output)[3] = 0;
    limit = 4090.0f;
    float x = ee_abs(centre_x);
    x = limit - (x - 2048.0f);
    float y = ee_abs(centre_y);
    y = 4090.0f - (y - 2048.0f);
    output->m[0][0] = (2.0f * distance) / x;
    output->m[1][1] = (2.0f * distance * aspect) / y;
    output->m[2][2] = (far + near) / (far - near);
    output->m[2][3] = (-2.0f * (far * near)) / (far - near);
    output->m[3][2] = 1.0f;
}

/**
 * @brief Build a clip matrix from a camera's screen bounds and depth range.
 * @param output Destination matrix.
 * @param min Screen minimum corner.
 * @param max Screen maximum corner.
 * @param distance Projection distance.
 * @param aspect Aspect factor.
 * @param x_offset Horizontal projection offset.
 * @param y_offset Vertical projection offset.
 * @param first_depth First depth-range coefficient.
 * @param second_depth Second depth-range coefficient.
 */
extern "C" void func_004CFA30(LibMatrix44Value* output, const FieldVec4A* min, const FieldVec4A* max, float distance, float aspect, float x_offset,
                              float y_offset, float first_depth, float second_depth)
{
    float two = 2.0f;
    float centre_x;
    float centre_y;
    float width;
    // TODO: As in func_004CF930, limit holds min->y and then 4090 because that's the only way I've found to match.
    float limit;
    width = max->x;
    centre_x = min->x;
    width -= centre_x;
    width /= two;
    limit = min->y;
    centre_y = limit + (max->y - limit) / two;
    centre_x += width;
    ((unsigned __int128*)output)[0] = 0;
    ((unsigned __int128*)output)[1] = 0;
    ((unsigned __int128*)output)[2] = 0;
    ((unsigned __int128*)output)[3] = 0;
    limit = 4090.0f;
    float x = ee_abs(centre_x);
    x = limit - (x - 2048.0f);
    float y = ee_abs(centre_y);
    y = 4090.0f - (y - 2048.0f);
    output->m[0][0] = x / 2.0f;
    output->m[1][1] = y / 2.0f;
    output->m[2][2] = (first_depth - second_depth) / 2.0f;
    output->m[2][3] = (first_depth + second_depth) / 2.0f;
    output->m[0][3] = x_offset;
    output->m[1][3] = y_offset;
    output->m[3][3] = 1.0f;
}

/**
 * @brief Compose a projection that exchanges depth and homogeneous coordinates with an inverse transform.
 * @param output Destination matrix.
 * @param input Orthonormal source transformation.
 * @param scale Projection scale, halved before division.
 * @param x_divisor Divisor for the horizontal scale.
 * @param y_divisor Divisor for the vertical scale.
 * @param x_offset Horizontal projection offset.
 * @param y_offset Vertical projection offset.
 */
extern "C" void func_004CFB20(LibMatrix44Value* output, const LibMatrix44Value& input, float scale, float x_divisor, float y_divisor,
                            float x_offset, float y_offset)
{
    LibMatrix44Value inverse = func_004CF0B0(input);
    LibMatrix44Value projection;
    ((unsigned __int128*)&projection)[0] = 0;
    ((unsigned __int128*)&projection)[1] = 0;
    ((unsigned __int128*)&projection)[2] = 0;
    ((unsigned __int128*)&projection)[3] = 0;
    projection.m[0][0] = 1.0f;
    projection.m[1][1] = 1.0f;
    projection.m[2][2] = 1.0f;
    projection.m[3][3] = 1.0f;
    projection.m[2][2] = 0.0f;
    projection.m[3][2] = 1.0f;
    projection.m[2][3] = 1.0f;
    projection.m[3][3] = 0.0f;
    projection.m[0][3] = x_offset;
    projection.m[1][3] = y_offset;
    float half_scale = 0.5f * scale;
    projection.m[0][0] = half_scale / x_divisor;
    projection.m[1][1] = half_scale / y_divisor;
    vu0_multiply_matrix(output, &projection, &inverse);
}

/**
 * @brief Compose a projection with third-column offsets with an inverse transform.
 * @param output Destination matrix.
 * @param input Orthonormal source transformation.
 * @param scale Projection scale, halved before division.
 * @param x_divisor Divisor for the horizontal scale.
 * @param y_divisor Divisor for the vertical scale.
 * @param x_offset Horizontal projection offset.
 * @param y_offset Vertical projection offset.
 */
extern "C" void func_004CFC50(LibMatrix44Value* output, const LibMatrix44Value& input, float scale, float x_divisor, float y_divisor,
                            float x_offset, float y_offset)
{
    LibMatrix44Value inverse = func_004CF0B0(input);
    LibMatrix44Value projection;
    ((unsigned __int128*)&projection)[0] = 0;
    ((unsigned __int128*)&projection)[1] = 0;
    ((unsigned __int128*)&projection)[2] = 0;
    ((unsigned __int128*)&projection)[3] = 0;
    projection.m[0][0] = 1.0f;
    projection.m[1][1] = 1.0f;
    projection.m[2][2] = 1.0f;
    projection.m[3][3] = 1.0f;
    projection.m[0][2] = x_offset;
    projection.m[1][2] = y_offset;
    float half_scale = 0.5f * scale;
    projection.m[0][0] = half_scale / x_divisor;
    projection.m[1][1] = half_scale / y_divisor;
    vu0_multiply_matrix(output, &projection, &inverse);
}

/**
 * @brief Build a perspective matrix with depth-range coefficients.
 * @param output Destination matrix.
 * @param x_scale Horizontal projection scale.
 * @param y_scale_factor Multiplier for the vertical projection scale.
 * @param x_offset Horizontal projection offset.
 * @param y_offset Vertical projection offset.
 * @param first_depth First depth-range coefficient.
 * @param second_depth Second depth-range coefficient.
 * @param near_plane Near clipping distance.
 * @param far_plane Far clipping distance.
 */
extern "C" void func_004CFD80(LibMatrix44Value* output, float x_scale, float y_scale_factor, float x_offset, float y_offset,
                            float first_depth, float second_depth, float near_plane, float far_plane)
{
    ((unsigned __int128*)output)[0] = 0;
    ((unsigned __int128*)output)[1] = 0;
    ((unsigned __int128*)output)[2] = 0;
    ((unsigned __int128*)output)[3] = 0;
    output->m[0][0] = x_scale;
    output->m[0][2] = x_offset;
    output->m[1][1] = y_scale_factor * x_scale;
    float span = far_plane - near_plane;
    output->m[1][2] = y_offset;
    output->m[2][2] = (first_depth * far_plane - second_depth * near_plane) / span;
    output->m[2][3] = (far_plane * near_plane * (second_depth - first_depth)) / span;
    output->m[3][2] = 1.0f;
}

/**
 * @brief Set the upper 3x3 rotation from three angles.
 * @param output Matrix whose rotation is updated.
 * @param angles Three rotation angles in radians.
 */
extern "C" void func_004CFDE0(LibMatrix44Value* output, const float* angles)
{
    float cosine_x = cosf_guess(angles[0]);
    float sine_x = sinf_guess(angles[0]);
    float cosine_y = cosf_guess(angles[1]);
    float sine_y = sinf_guess(angles[1]);
    float cosine_z = cosf_guess(angles[2]);
    float sine_z = sinf_guess(angles[2]);
    float sine_x_sine_y = sine_x * sine_y;
    output->m[0][0] = cosine_y * cosine_z - sine_z * sine_x_sine_y;
    output->m[1][0] = -cosine_x * sine_z;
    float cosine_y_sine_x = cosine_y * sine_x;
    output->m[2][0] = -sine_y * cosine_z - sine_z * cosine_y_sine_x;
    output->m[0][1] = cosine_y * sine_z + cosine_z * sine_x_sine_y;
    output->m[1][1] = cosine_x * cosine_z;
    output->m[2][1] = -sine_y * sine_z + cosine_z * cosine_y_sine_x;
    output->m[0][2] = cosine_x * sine_y;
    output->m[1][2] = -sine_x;
    output->m[2][2] = cosine_y * cosine_x;
}

/**
 * @brief Set the upper 3x3 rotation about the Y axis.
 * @param output Matrix whose rotation is updated.
 * @param angle Rotation angle in radians.
 */
extern "C" void func_004CFEE0(LibMatrix44Value* output, float angle)
{
    float cosine = cosf_guess(angle);
    float sine = sinf_guess(angle);
    output->m[0][0] = cosine;
    output->m[1][0] = 0.0f;
    output->m[2][0] = -sine;
    output->m[0][1] = 0.0f;
    output->m[1][1] = 1.0f;
    output->m[2][1] = 0.0f;
    output->m[0][2] = sine;
    output->m[1][2] = 0.0f;
    output->m[2][2] = cosine;
}

/** @brief Set the matrix to the identity transformation. */
void LibMatrix44Value::set_identity()
{
    ((unsigned __int128*)this)[0] = 0;
    ((unsigned __int128*)this)[1] = 0;
    ((unsigned __int128*)this)[2] = 0;
    ((unsigned __int128*)this)[3] = 0;
    m[0][0] = 1.0f;
    m[1][1] = 1.0f;
    m[2][2] = 1.0f;
    m[3][3] = 1.0f;
}

/**
 * @brief Clear all sixteen matrix components.
 * @param matrix Matrix to clear.
 */
extern "C" void func_004CFF80(LibMatrix44Value* matrix)
{
    ((unsigned __int128*)matrix)[0] = 0;
    ((unsigned __int128*)matrix)[1] = 0;
    ((unsigned __int128*)matrix)[2] = 0;
    ((unsigned __int128*)matrix)[3] = 0;
}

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
