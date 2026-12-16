#ifndef SO3_OVERLAYS_LIB_QUATERNION_H
#define SO3_OVERLAYS_LIB_QUATERNION_H

#include "types.h"
#include "main/decode.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "main/main.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/vector.h"

#ifdef __cplusplus
class LibMatrix44Value;
#else
typedef struct LibMatrix44Value LibMatrix44Value;
#endif

#ifdef __cplusplus
extern "C" {

/**
 * @brief Extract quaternion components from a rotation matrix.
 * @param output Destination quaternion.
 * @param input Source matrix.
 */
void lib_matrix_to_quaternion(FieldVec4B* output, const LibMatrix44Value* input);

/**
 * @brief Evaluate the native three-angle trigonometric approximation and retain its result in VU0 vf13.
 * @param output Aligned destination for the result, inferred to contain sine values in x, y, and z.
 * @param x First angle in radians.
 * @param y Second angle in radians.
 * @param z Third angle in radians.
 */
void func_004CA090(FieldVec4A* output, float x, float y, float z);

/**
 * @brief Start the native three-angle trigonometric approximation, leaving its result in VU0 vf13.
 *
 * The caller must wait for VU0 before consuming the result.
 * @param x First angle in radians.
 * @param y Second angle in radians.
 * @param z Third angle in radians.
 */
void func_004CD2C0(float x, float y, float z);

/**
 * @brief Evaluate the clamped arc-cosine approximation.
 * @param value Cosine argument.
 * @return Approximated angle in radians.
 */
float func_004CD010(float value);
#endif

/**
 * @brief Evaluate the degree-thirteen VU0 cosine approximation.
 * @param angle Angle in radians.
 * @return Approximated cosine.
 */
float lib_cosine(float angle);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

extern "C" {

    /**
     * @brief Normalize the first three floating-point components in place.
     * @param value At least three components with nonzero squared length.
     */
    void lib_normalize_vector3(float* value);

    /**
     * @brief Normalize four floating-point components in place, leaving a zero vector unchanged.
     * @param value Four components, such as a quaternion.
     */
    void func_004CF640(float* value);

    /**
     * @brief Convert a quaternion by mapping each matrix row from (x, y, z) to (x, -z, y).
     * @param quaternion Source quaternion.
     * @return Quaternion extracted from the converted matrix.
     */
    FieldVec4B func_004CD570(const FieldVec4B& quaternion);

    /**
     * @brief Invert an orthonormal rotation and its row-vector translation.
     * @param input Source matrix.
     * @param output Destination matrix, distinct from input.
     */
    void func_004CEF20(const LibMatrix44Value* input, LibMatrix44Value* output);

    /**
     * @brief Invert an orthonormal rotation and its translation column.
     * @param input Source transformation matrix.
     * @return Inverse transformation matrix.
     */
    LibMatrix44Value func_004CF0B0(const LibMatrix44Value& input);

    /**
     * @brief Invert a nonsingular matrix.
     * @param input Source matrix.
     * @param output Destination matrix, which may alias input.
     */
    void func_004CF1C0(const LibMatrix44Value* input, LibMatrix44Value* output);

    /**
     * @brief Multiply a matrix by a column vector.
     * @param matrix Source matrix.
     * @param value Source vector.
     * @return Transformed vector.
     */
    FieldVec4A func_004CF6C0(const LibMatrix44Value& matrix, const FieldVec4A& value);

    /**
     * @brief Combine two matrices with the VU0 microprogram at 0x250.
     * @param left First matrix (vf1-vf4).
     * @param right Second matrix (vf5-vf8).
     * @return Combined matrix.
     */
    LibMatrix44Value func_004CF7C0(const LibMatrix44Value& left, const LibMatrix44Value& right);

    /**
     * @brief Run a matrix through the VU0 microprogram at 0x2D0.
     * @param input Source matrix (vf1-vf4).
     * @return Result matrix.
     */
    LibMatrix44Value func_004CF580(const LibMatrix44Value& input);

    /**
     * @brief Multiply a row vector by a matrix.
     * @param value Source vector.
     * @param matrix Source matrix.
     * @return Transformed vector.
     */
    FieldVec4A func_004CF830(const FieldVec4B& value, const LibMatrix44Value& matrix);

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
    void func_004CFB20(LibMatrix44Value* output, const LibMatrix44Value& input, float scale, float x_divisor, float y_divisor, float x_offset, float y_offset);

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
    void func_004CFC50(LibMatrix44Value* output, const LibMatrix44Value& input, float scale, float x_divisor, float y_divisor, float x_offset, float y_offset);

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
    void func_004CFD80(LibMatrix44Value* output, float x_scale, float y_scale_factor, float x_offset, float y_offset,
                      float first_depth, float second_depth, float near_plane, float far_plane);

    /**
     * @brief Set the upper 3x3 rotation from three angles.
     * @param output Matrix whose rotation is updated.
     * @param angles Three rotation angles in radians.
     */
    void func_004CFDE0(LibMatrix44Value* output, const float* angles);

    /**
     * @brief Set the upper 3x3 rotation about the Y axis.
     * @param output Matrix whose rotation is updated.
     * @param angle Rotation angle in radians.
     */
    void func_004CFEE0(LibMatrix44Value* output, float angle);

    /**
     * @brief Clear all sixteen matrix components.
     * @param matrix Matrix to clear.
     */
    void func_004CFF80(LibMatrix44Value* matrix);

    /**
     * @brief Extract three rotation components from a matrix.
     * @param angles Destination for three floats.
     * @param matrix Transformation matrix.
     */
    void func_004CEBA0(float* angles, const LibMatrix44Value* matrix);

    /**
     * @brief Extract rotation angles from a quaternion, through its rotation matrix.
     * @param angles Receives the angles about x, y and z.
     * @param quaternion Source quaternion.
     */
    void func_004CD8C0(LibVector4* angles, const LibVector4* quaternion);

    /**
     * @brief Extract rotation components from a quaternion.
     * @param angles Destination rotation vector.
     * @param quaternion Source quaternion.
     */
    void func_004CDA40(LibVector4* angles, const LibVector4* quaternion);

    /**
     * @brief Normalize a quaternion in place.
     * @param quaternion Quaternion to normalize.
     */
    void lib_normalize_quaternion(FieldVec4B* quaternion);

    /**
     * @brief Build the unit quaternion for a rotation about an axis.
     * @param output Receives the quaternion.
     * @param axis_angle Axis in x, y and z, angle in radians in w.
     */
    void lib_quaternion_from_axis_angle(FieldVec4B* output, const LibVector4* axis_angle);

    /**
     * @brief Convert a quaternion to a matrix.
     * @param quaternion Rotation to convert.
     * @return Rotation matrix.
     */
    LibMatrix44Value func_004CE930(const FieldVec4B& quaternion);

    /**
     * @brief Build a matrix from quaternion products, retaining the quaternion's squared norm.
     * @param quaternion Quaternion components in x, y, z, w order.
     * @return Row-vector rotation matrix with the squared norm in its homogeneous diagonal.
     */
    LibMatrix44Value func_004CE980(const FieldVec4B& quaternion);

    /**
     * @brief Build a rotation quaternion from three angles.
     * @param output Destination quaternion.
     * @param angles Angles in radians in x, y and z.
     */
    void func_004CE040(LibVector4* output, const LibVector4* angles);

    /**
     * @brief Transpose a matrix.
     * @param input Source matrix.
     * @return Transposed matrix.
     */
    LibMatrix44Value func_004CECD0(const LibMatrix44Value& input);

    /**
     * @brief Invert a rigid transform.
     * @param input Source transform, or null for the identity.
     * @param output Destination matrix.
     */
    void func_004CEFD0(const LibMatrix44Value* input, LibMatrix44Value* output);

    /**
     * @brief Build a matrix from a camera's screen bounds.
     * @param output Destination matrix.
     * @param min Screen minimum corner.
     * @param max Screen maximum corner.
     * @param distance Projection distance.
     * @param aspect Aspect factor.
     */
    void func_004CF930(LibMatrix44Value* output, const FieldVec4A* min, const FieldVec4A* max, float distance, float aspect);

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
    void func_004CFA30(LibMatrix44Value* output, const FieldVec4A* min, const FieldVec4A* max, float distance, float aspect,
                       float x_offset, float y_offset, float first_depth, float second_depth);
}

#endif

#ifdef __cplusplus
extern "C" {

/**
 * @brief Interpolate along the shorter quaternion arc and normalize the result.
 *
 * Same result as lib_quaternion_slerp, but the sines run on the VU0 microprogram while the CPU waits.
 * @param output Aligned destination quaternion; may alias either input.
 * @param first First aligned quaternion.
 * @param second Second aligned quaternion.
 * @param fraction Interpolation fraction.
 */
void lib_quaternion_slerp_async(FieldVec4B* output, const FieldVec4B* first, const FieldVec4B* second, float fraction);

/**
 * @brief Interpolate along the shorter quaternion arc and normalize the result.
 * @param output Aligned destination quaternion; may alias either input.
 * @param first First aligned quaternion.
 * @param second Second aligned quaternion.
 * @param fraction Interpolation fraction.
 */
void lib_quaternion_slerp(FieldVec4B* output, const FieldVec4B* first, const FieldVec4B* second, float fraction);

/**
 * @brief Add all four components to a quaternion and return its updated value.
 * @param first Quaternion to update.
 * @param second Quaternion components to add.
 * @return Copy of the updated quaternion.
 */
FieldVec4B lib_quaternion_add_assign(FieldVec4B& first, const FieldVec4B& second);

/**
 * @brief Multiply a quaternion by a second quaternion and return its updated value.
 * @param first Quaternion to update with first * second.
 * @param second Right-hand quaternion factor.
 * @return Copy of the updated quaternion.
 */
FieldVec4B lib_quaternion_multiply_assign(FieldVec4B& first, const FieldVec4B& second);

/**
 * @brief Divide a quaternion's conjugate by its squared norm.
 * @param quaternion Quaternion to invert.
 * @return Inverse quaternion.
 */
FieldVec4B lib_quaternion_inverse(const FieldVec4B& quaternion);

/**
 * @brief Replace a position with direction angles toward a target, using the XY plane for heading.
 * @param value Source position, overwritten with elevation in x, heading in z, and w set to one.
 * @param target Target position; only x, y, and z are read.
 * @param y_angle Angle to store in the y component.
 */
void lib_direction_angles_xy(LibVector4* value, const LibVector4* target, float y_angle);

/**
 * @brief Convert rotation angles to an orientation quaternion.
 * @param orientation Receives the quaternion.
 * @param angles Rotation angles in xyz.
 */
void func_004CDBC0(LibVector4* orientation, const LibVector4* angles);

/**
 * @brief Replace a position with direction angles toward a target, using the XZ plane for heading.
 * @param value Source position, overwritten with elevation in x, heading in y, and w set to one.
 * @param target Target position; only x, y, and z are read.
 * @param z_angle Angle to store in the z component.
 */
void lib_direction_angles_xz(LibVector4* value, const LibVector4* target, float z_angle);

/**
 * @brief Build the unit quaternion for three rotation angles.
 *
 * The x and y angles turn about the negative axes and z about the positive axis.
 * @param output Receives the quaternion.
 * @param angles Angles in radians about x, y and z.
 */
void lib_quaternion_from_euler(FieldVec4B* output, const float* angles);

}
#endif

#ifdef __cplusplus

/** Aligned four-row matrix whose assignment returns a copy of the matrix. */
class LibMatrix44Value
{
public:
    LibMatrix44Value()
    {
    }

    /** @brief Set the matrix to the identity transformation. */
    void set_identity();

    /**
     * @brief Copy all sixteen components.
     * @param other Matrix to copy.
     */
    LibMatrix44Value(const LibMatrix44Value& other)
    {
        ((unsigned __int128*)this)[0] = ((const unsigned __int128*)&other)[0];
        ((unsigned __int128*)this)[1] = ((const unsigned __int128*)&other)[1];
        ((unsigned __int128*)this)[2] = ((const unsigned __int128*)&other)[2];
        ((unsigned __int128*)this)[3] = ((const unsigned __int128*)&other)[3];
    }

    /**
     * @brief Build the matrix from its four rows.
     * @param x_row First row.
     * @param y_row Second row.
     * @param z_row Third row.
     * @param w_row Fourth row.
     */
    LibMatrix44Value(const FieldVec4A& x_row, const FieldVec4A& y_row, const FieldVec4A& z_row, const FieldVec4A& w_row)
    {
        ((unsigned __int128*)this)[0] = *(const unsigned __int128*)&x_row;
        ((unsigned __int128*)this)[1] = *(const unsigned __int128*)&y_row;
        ((unsigned __int128*)this)[2] = *(const unsigned __int128*)&z_row;
        ((unsigned __int128*)this)[3] = *(const unsigned __int128*)&w_row;
    }

    /**
     * @brief Copy all components without returning a copy.
     * @param other Source matrix.
     */
    void set(const LibMatrix44Value& other)
    {
        ((unsigned __int128*)this)[0] = ((const unsigned __int128*)&other)[0];
        ((unsigned __int128*)this)[1] = ((const unsigned __int128*)&other)[1];
        ((unsigned __int128*)this)[2] = ((const unsigned __int128*)&other)[2];
        ((unsigned __int128*)this)[3] = ((const unsigned __int128*)&other)[3];
    }

    /**
     * @brief Copy all components.
     * @param other Source matrix.
     * @return A copy of this matrix.
     */
    LibMatrix44Value operator=(const LibMatrix44Value& other)
    {
        ((unsigned __int128*)this)[0] = ((const unsigned __int128*)&other)[0];
        ((unsigned __int128*)this)[1] = ((const unsigned __int128*)&other)[1];
        ((unsigned __int128*)this)[2] = ((const unsigned __int128*)&other)[2];
        ((unsigned __int128*)this)[3] = ((const unsigned __int128*)&other)[3];
        return *this;
    }

    float m[4][4];
} __attribute__((aligned(16)));
#endif

/**
 * @brief View an aligned matrix row as a vector.
 * @param matrix Destination matrix.
 * @param row Row index.
 * @return Writable row vector.
 */
static inline FieldVec4A& matrix_row_vector(LibMatrix44Value& matrix, s32 row)
{
    return *(FieldVec4A*)matrix.m[row];
}

/**
 * @brief View an aligned matrix row as a vector.
 * @param matrix Source matrix.
 * @param index Row index.
 * @return Read-only row vector.
 */
static inline const FieldVec4A& matrix_row_vector(const LibMatrix44Value& matrix, s32 index)
{
    return *(const FieldVec4A*)matrix.m[index];
}

#endif
