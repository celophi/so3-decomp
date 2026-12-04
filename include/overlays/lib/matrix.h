#ifndef SO3_OVERLAYS_LIB_MATRIX_H
#define SO3_OVERLAYS_LIB_MATRIX_H

#include "types.h"
#include "main/decode.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "main/main.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/quaternion.h"

#ifdef __cplusplus
struct LibCullBox;
struct LibProjectionVolume;
#else
typedef struct LibCullBox LibCullBox;
typedef struct LibProjectionVolume LibProjectionVolume;
#endif

#ifdef __cplusplus
extern "C" {

/**
 * @brief Build a matrix at a position that looks along a direction.
 * @param output Destination matrix.
 * @param position Eye position.
 * @param direction Direction to face.
 * @param roll Roll angle in radians.
 */
void lib_matrix_look_at(LibMatrix44Value* output, const FieldVec4B* position, const FieldVec4B* direction, float roll);

/**
 * @brief Compute the VU0 sine and cosine approximations for an angle.
 * @param angle Angle in radians.
 * @param output Aligned vector receiving cosine in z and sine in w; x and y retain shared polynomial coefficients.
 */
void lib_compute_sine_cosine_pair(float angle, LibVector4* output);

/**
 * @brief Extract a quaternion after mapping each matrix row from (x, y, z) to (x, -z, y).
 * @param source Source matrix.
 * @param output Destination quaternion.
 */
void func_004CCCF0(const LibMatrix44Value* source, FieldVec4B* output);

/**
 * @brief Evaluate the degree-nine VU0 tangent: sine over cosine of one angle.
 * @param angle Angle in radians.
 * @return Approximated tangent.
 */
float func_004CC070(float angle);

/**
 * @brief Evaluate the degree-six Taylor polynomial for exp(value).
 * @param value Polynomial argument.
 * @return Polynomial approximation to exp(value).
 */
float func_004CCD90(float value);
#endif

/**
 * @brief Compute the fog mapping offset + reciprocal_scale / z for perspective fog.
 * @param offset Receives the constant fog coefficient.
 * @param reciprocal_scale Receives the reciprocal-distance fog coefficient.
 * @param far_factor Fog factor at the far distance.
 * @param near_factor Fog factor at the near distance.
 * @param near_plane Near-plane distance; must differ from far_plane.
 * @param far_plane Far-plane distance.
 */
void lib_compute_perspective_fog_coefficients(float* offset, float* reciprocal_scale, float far_factor, float near_factor,
                                              float near_plane, float far_plane);
#ifdef __cplusplus
/**
 * @brief Compute dot(point - origin, direction) over the xyz components.
 * @param point Aligned point vector.
 * @param direction Aligned vector supplying the dot-product coefficients.
 * @param origin Aligned vector subtracted from point.
 * @return The xyz dot product.
 */
float lib_dot_point_offset(const LibVector4* point, const LibVector4* direction, const LibVector4* origin);

/**
 * @brief Compute the inverse-rotated positive z direction of a unit quaternion.
 * @param quaternion Unit quaternion to evaluate.
 * @param output Vector receiving the direction in xyz and 1 in w.
 */
void lib_quaternion_inverse_z_direction(const FieldVec4B* quaternion, FieldVec4A* output);

/**
 * @brief Build a quaternion from an origin-to-target direction and supplied z rotation.
 * @param output Four-float quaternion destination.
 * @param target Target position measured from the origin.
 * @param z_angle Rotation about z in radians.
 */
void lib_quaternion_from_direction_xz(float* output, const LibVector4* target, float z_angle);

/**
 * @brief Build a directional shadow projection onto a plane.
 * @param output Projection matrix destination.
 * @param direction Projection direction; its xyz dot product with the plane normal must be nonzero.
 * @param plane Plane equation coefficients (normal.x, normal.y, normal.z, offset).
 */
void lib_build_directional_shadow_matrix(LibMatrix44Value* output, const FieldVec4A* direction, const FieldVec4A* plane);

/**
 * @brief Build the homogeneous shadow matrix dot(light, plane) * I - light * plane transpose.
 * @param output Projection matrix destination.
 * @param light Homogeneous light vector; w distinguishes a point from a direction.
 * @param plane Plane equation coefficients (normal.x, normal.y, normal.z, offset).
 */
void lib_build_projective_shadow_matrix(LibMatrix44Value* output, const FieldVec4A* light, const FieldVec4A* plane);

/**
 * @brief Build the plane through three points: the normal is the cross product of the normalized directions from the
 *        origin to the other two points, and the fourth component is minus the normal dotted with the origin.
 * @param plane Receives the normal and the distance term.
 * @param origin Point on the plane the two directions start from.
 * @param first Second point.
 * @param second Third point.
 */
void func_004CC7A0(float* plane, const float* origin, const float* first, const float* second);

}
#endif

#ifdef __cplusplus

/**
 * @brief Test an oriented box against a projection volume.
 * @param volume View volume.
 * @param box Box in view space.
 * @return Nonzero when the box reaches into the volume.
 */
extern "C" s32 func_004CAB20(const LibProjectionVolume* volume, const LibCullBox* box);
/** Local perspective volume used by visibility tests. */
struct LibProjectionVolume
{
    /** @brief Recompute the derived perspective-volume coefficients. */
    void update_coefficients();

    FieldVec4A origin;
    FieldVec4A x_axis;
    FieldVec4A y_axis;
    FieldVec4A z_axis;
    float near_half_width;
    float near_half_height;
    float near_distance;
    float far_distance;
    float far_near_ratio;
    float unk54;
    float unk58;
};

/** Partial oriented box Lib tests against the view. */
struct LibCullBox
{
    LibVector4 center;
    FieldVec4B axes[3];
    LibVector4 half_extents;
};
#endif

#endif
