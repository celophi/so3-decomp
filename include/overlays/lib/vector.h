#ifndef SO3_OVERLAYS_LIB_VECTOR_H
#define SO3_OVERLAYS_LIB_VECTOR_H

#include "types.h"
#include "main/object.h"
#include "main/packet.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "main/main.h"
#include "sdk/main/libgraph_0012EAC8.h"

class FieldVec4B;
struct LibVector4;

/**
 * 16-byte aligned four-float vector. Assignment copies all 16 bytes with one
 * 128-bit load and store.
 */
class FieldVec4A
{
public:
    FieldVec4A()
    {
    }

    /**
     * @brief Copy all four components.
     * @param other Vector to copy.
     */
    FieldVec4A(const FieldVec4A& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
    }

    /**
     * @brief Copy all four components from a FieldVec4B.
     * @param other Vector to copy.
     */
    inline FieldVec4A(const FieldVec4B& other);

    /**
     * @brief Set the four components.
     * @param px First component.
     * @param py Second component.
     * @param pz Third component.
     * @param pw Fourth component.
     */
    FieldVec4A(float px, float py, float pz, float pw)
    {
        x = px;
        y = py;
        z = pz;
        w = pw;
    }

    /**
     * @brief Set all four components to one value.
     * @param value Value for each component.
     */
    FieldVec4A(float value)
    {
        x = value;
        y = value;
        z = value;
        w = value;
    }

    /**
     * @brief Set the first three components, leaving the fourth unset.
     * @param px First component.
     * @param py Second component.
     * @param pz Third component.
     */
    FieldVec4A(float px, float py, float pz)
    {
        x = px;
        y = py;
        z = pz;
    }

    /**
     * @brief Copy all four components.
     * @param other Vector to copy.
     * @return This vector.
     */
    FieldVec4A& operator=(const FieldVec4A& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
        return *this;
    }

    /**
     * @brief Copy all four components from a FieldVec4B.
     * @param other Vector to copy.
     * @return This vector.
     */
    inline FieldVec4A& operator=(const FieldVec4B& other);

    /**
     * @brief Copy all four components.
     * @param other Vector to copy.
     */
    void set(const FieldVec4A* other)
    {
        *this = *other;
    }

    /**
     * @brief Scale all four components.
     * @param scale Factor to multiply by.
     * @return A copy of this vector.
     */
    FieldVec4A operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        w *= scale;
        return *this;
    }

    /**
     * @brief Add the first three components of another vector.
     * @param other Vector to add.
     * @return A copy of this vector.
     */
    inline FieldVec4A add(const FieldVec4B& other);

    /**
     * @brief Add the first three components of another vector.
     * @param other Vector to add.
     * @return A copy of this vector.
     */
    inline FieldVec4A operator+=(const FieldVec4B& other);

    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

/**
 * Second 16-byte aligned four-float vector type. It has a copy constructor, and
 * its assignments (from FieldVec4A or FieldVec4B) copy all 16 bytes and return
 * a copy, which leaves a 16-byte stack temporary in the caller.
 */
class FieldVec4B
{
public:
    inline FieldVec4B();

    /**
     * @brief Copy all four components.
     * @param other Vector to copy.
     */
    FieldVec4B(const FieldVec4B& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
    }

    /**
     * @brief Set the four components.
     * @param px First component.
     * @param py Second component.
     * @param pz Third component.
     * @param pw Fourth component.
     */
    FieldVec4B(float px, float py, float pz, float pw)
    {
        x = px;
        y = py;
        z = pz;
        w = pw;
    }

    /**
     * @brief Copy all four components from a FieldVec4A.
     * @param other Vector to copy.
     */
    FieldVec4B(const FieldVec4A& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
    }

    /**
     * @brief Copy all four components from a FieldVec4A without returning a copy.
     * @param other Vector to copy.
     */
    void set(const FieldVec4A& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
    }

    /**
     * @brief Copy all four components from a FieldVec4A without returning a copy.
     * @param other Vector to copy.
     */
    void set(const FieldVec4A* other)
    {
        set(*other);
    }

    /**
     * @brief Copy all four components without returning a copy.
     * @param other Vector to copy.
     */
    void set(const FieldVec4B& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
    }

    /** @brief Clear all four components. */
    inline void clear();

    /**
     * @brief Compute the inverse-rotated positive z direction of a unit quaternion.
     * @param output Vector receiving the direction in xyz and 1 in w.
     */
    void lib_quaternion_inverse_z_direction(FieldVec4A* output) const;

    /**
     * @brief Interpolate between two rotations along the curve their control rotations shape.
     * @param from Rotation at the start of the segment.
     * @param to Rotation at the end of the segment.
     * @param from_control Control rotation of the start key.
     * @param to_control Control rotation of the end key.
     * @param t Position in the segment, zero to one.
     */
    void func_004CCE10(const FieldVec4B* from, const FieldVec4B* to, const FieldVec4B* from_control, const FieldVec4B* to_control, float t);

    /**
     * @brief Start a spherical interpolation between two rotations (linear when they're within about 18 degrees of
     *        parallel); the result is left in vf16 with its normalization pending in Q, for vu0_quaternion_norm_finish.
     * @param from Rotation at t = 0.
     * @param to Rotation at t = 1.
     * @param t Interpolation position.
     */
    void func_004CCEE0(const FieldVec4B* from, const FieldVec4B* to, float t);

    /**
     * @brief Copy all four components from a FieldVec4A.
     * @param other Vector to copy.
     * @return A copy of this vector.
     */
    FieldVec4B operator=(const FieldVec4A& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
        return *this;
    }

    /**
     * @brief Copy all four components.
     * @param other Vector to copy.
     * @return A copy of this vector.
     */
    FieldVec4B operator=(const FieldVec4B& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
        return *this;
    }

    /**
     * @brief Scale all four components.
     * @param scale Factor to multiply by.
     * @return A copy of this vector.
     */
    FieldVec4B operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        w *= scale;
        return *this;
    }

    /**
     * @brief Add the first three components of another vector.
     * @param other Vector to add.
     * @return A copy of this vector.
     */
    FieldVec4B add(const FieldVec4A& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    /**
     * @brief Add the first three components of another vector.
     * @param other Vector to add.
     * @return A copy of this vector.
     */
    FieldVec4B operator+=(const FieldVec4A& other)
    {
        add(other);
        return *this;
    }

    /**
     * @brief Add the first three components of another vector.
     * @param other Vector to add.
     * @return A copy of this vector.
     */
    FieldVec4B add(const FieldVec4B& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    /**
     * @brief Add the first three components of another vector.
     * @param other Vector to add.
     * @return A copy of this vector.
     */
    FieldVec4B operator+=(const FieldVec4B& other)
    {
        add(other);
        return *this;
    }

    /**
     * @brief Subtract the first three components of another vector.
     * @param other Vector to subtract.
     * @return A copy of this vector.
     */
    FieldVec4B subtract(const FieldVec4B& other)
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    /**
     * @brief Subtract the first three components of another vector.
     * @param other Vector to subtract.
     * @return A copy of this vector.
     */
    FieldVec4B operator-=(const FieldVec4B& other)
    {
        subtract(other);
        return *this;
    }

    /**
     * @brief Multiply the first three components by another vector's.
     * @param other Vector to multiply by.
     * @return A copy of this vector.
     */
    FieldVec4B multiply(const FieldVec4B& other)
    {
        x *= other.x;
        y *= other.y;
        z *= other.z;
        return *this;
    }

    /**
     * @brief Multiply the first three components by another vector's.
     * @param other Vector to multiply by.
     * @return A copy of this vector.
     */
    FieldVec4B operator*=(const FieldVec4B& other)
    {
        multiply(other);
        return *this;
    }

    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

inline FieldVec4A::FieldVec4A(const FieldVec4B& other)
{
    *(unsigned __int128*)this = *(const unsigned __int128*)&other;
}

inline FieldVec4A& FieldVec4A::operator=(const FieldVec4B& other)
{
    *(unsigned __int128*)this = *(const unsigned __int128*)&other;
    return *this;
}

inline FieldVec4A FieldVec4A::add(const FieldVec4B& other)
{
    x += other.x;
    y += other.y;
    z += other.z;
    return *this;
}

inline FieldVec4A FieldVec4A::operator+=(const FieldVec4B& other)
{
    add(other);
    return *this;
}

/** Aligned four-float vector the field camera keeps its target orientation in. */
class FieldVec4C
{
public:
    inline FieldVec4C();

    /**
     * @brief Set all four components to one value.
     * @param value Value for each component.
     */
    inline FieldVec4C(float value);

    /**
     * @brief Copy all four components.
     * @param other Vector to copy.
     */
    FieldVec4C(const FieldVec4C& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
    }

    /**
     * @brief Copy all four components.
     * @param other Vector to copy.
     * @return A copy of this vector.
     */
    inline FieldVec4C operator=(const FieldVec4C& other);

#ifdef SO3_FIELD_1070
    /**
     * @brief Copy all four components.
     * @param other Vector to copy.
     * @return A copy of this vector.
     */
    FieldVec4C operator=(const FieldVec4A& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
        return *this;
    }

    /**
     * @brief Copy all four components without returning a copy.
     * @param other Vector to copy.
     */
    void set(const FieldVec4A& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
    }

#endif
    /**
     * @brief Copy all four components without returning a copy.
     * @param other Vector to copy.
     */
    void set(const FieldVec4B& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
    }

    /**
     * @brief Copy all four components without returning a copy.
     * @param other Vector to copy.
     */
    void set(const FieldVec4C& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
    }

    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

/**
 * @brief Subtract the first three components of one vector from another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return The difference, with left's fourth component.
 */
static inline FieldVec4B operator-(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B result(left);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
}

/**
 * @brief Scale all four components of a vector.
 * @param left Vector to scale.
 * @param right Scale.
 * @return The scaled vector.
 */
static inline FieldVec4B operator*(const FieldVec4B& left, float right)
{
    FieldVec4B result(left);
    result.x *= right;
    result.y *= right;
    result.z *= right;
    result.w *= right;
    return result;
}

/**
 * @brief Add the first three components of two vectors.
 * @param left First vector.
 * @param right Second vector.
 * @return The sum, with left's fourth component.
 */
static inline FieldVec4B operator+(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B result(left);
    result.x += right.x;
    result.y += right.y;
    result.z += right.z;
    return result;
}

/**
 * @brief Add the first three components of two vectors.
 * @param left First vector.
 * @param right Second vector.
 * @return The sum, with left's fourth component.
 */
static inline FieldVec4B operator+(const FieldVec4A& left, const FieldVec4A& right)
{
    FieldVec4B result(left);
    result.x += right.x;
    result.y += right.y;
    result.z += right.z;
    return result;
}

/**
 * @brief Subtract the first three components of one vector from another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return The difference, with left's fourth component.
 */
static inline FieldVec4B operator-(const FieldVec4A& left, const FieldVec4A& right)
{
    FieldVec4B result(left);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
}

/**
 * @brief Subtract the first three components of one vector from another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return The difference, with left's fourth component.
 */
static inline FieldVec4B operator-(const FieldVec4A& left, const FieldVec4B& right)
{
    FieldVec4B result(left);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
}

/**
 * @brief Subtract the first three components of one vector from another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return The difference, with left's fourth component.
 */
static inline FieldVec4B operator-(const FieldVec4B& left, const FieldVec4A& right)
{
    FieldVec4B result(left);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
}

/**
 * @brief Divide all four components of a vector.
 * @param left Vector to divide.
 * @param right Divisor.
 * @return The divided vector.
 */
static inline FieldVec4B operator/(const FieldVec4B& left, float right)
{
    FieldVec4B result(left);
    float scale = 1.0f / right;
    result.x *= scale;
    result.y *= scale;
    result.z *= scale;
    result.w *= scale;
    return result;
}

class LibLight;
class LibMatrix44Value;

/** Four aligned floating-point vector components. */
struct LibVector4
{
    /**
     * @brief Find the squared distance from a point to a segment and the fraction along it of the closest point.
     * @param point Aligned point.
     * @param fraction Receives the fraction along the axis.
     * @return The squared distance.
     */
    float func_004CA180(const LibVector4* point, float* fraction) const;

    /**
     * @brief Find the squared distance between two segments and the fractions along them of the closest points.
     * @param second Aligned second segment: start, then axis.
     * @param first_fraction Receives the fraction along the first segment.
     * @param second_fraction Receives the fraction along the second segment.
     * @return The squared distance.
     */
    float func_004CA270(const LibVector4* second, float* first_fraction, float* second_fraction) const;

    /**
     * @brief Copy a complete local vector.
     * @param input Source vector.
     */
    void func_004DA040(const LibVector4* input);

    /**
     * @brief Extract rotation angles from a quaternion, through its rotation matrix.
     * @param quaternion Source quaternion.
     */
    void func_004CD8C0(const LibVector4* quaternion);

    /**
     * @brief Read a light's direction (its transform's y axis) from its current transform matrix.
     * @param light Light.
     */
    void lib_light_get_direction(LibLight* light);

    /**
     * @brief Store the angles of a rotation, in radians about x, y and z.
     * @param quaternion The rotation.
     */
    void set_angles_from_quaternion(const LibVector4* quaternion);

    /**
     * @brief Convert rotation angles to an orientation quaternion.
     * @param angles Rotation angles in xyz.
     */
    void func_004CDBC0(const LibVector4* angles);

    /**
     * @brief Test whether a segment touches a box moved by the matrix in vf1-vf4, its half extents grown by vf5.y,
     *        recording where it enters and leaves.
     * @param half_extents Aligned half extents in xyz.
     * @param start Aligned segment start.
     * @param end Aligned segment end.
     * @return Whether the segment touches the box.
     */
    bool func_0045B360(const void* half_extents, const LibVector4* start, const LibVector4* end) const;

    /**
     * @brief Build a rotation quaternion from three angles.
     * @param angles Angles in radians in x, y and z.
     */
    void func_004CE040(const LibVector4* angles);

    /**
     * @brief Test whether a segment touches a sphere moved by the matrix in vf1-vf4, its radius scaled by vf5.x and grown
     *        by vf5.y, recording where it enters and leaves.
     * @param start Aligned segment start.
     * @param end Aligned segment end.
     * @return Whether the segment touches the sphere.
     */
    bool func_0045B740(const LibVector4* start, const LibVector4* end) const;

    /**
     * @brief Test whether a point moved by a matrix lies inside an axis-aligned box whose half extents are scaled by vf5.x.
     * @param half_extents Aligned half extents in xyz.
     * @param point Aligned point to test.
     * @param matrix Aligned matrix that moves the point into the box's space.
     * @return Whether the point is inside (or on) the box.
     */
    bool func_0045BD50(const void* half_extents, const LibVector4* point, const LibMatrix44Value* matrix) const;

    /**
     * @brief Replace a position with direction angles toward a target, using the XY plane for heading.
     * @param target Target position; only x, y, and z are read.
     * @param y_angle Angle to store in the y component.
     */
    void lib_direction_angles_xy(const LibVector4* target, float y_angle);

    /**
     * @brief Test whether a point is inside a sphere moved by the matrix in vf1-vf4 and scaled by vf5.x.
     * @param point Point to test.
     * @return Whether the point is inside (or on) the sphere.
     */
    bool func_0045BE60(const LibVector4* point) const;

    /**
     * @brief Clip a ray against a box moved by the matrix in vf1-vf4 and store where it enters and leaves.
     * @param half_extents Box half extents.
     * @param ray Aligned ray: origin, then direction.
     * @param points Receives the entry point, then the exit point when the ray leaves the box.
     * @return How many points were stored.
     */
    s32 func_0045C420(const float* half_extents, const LibVector4* ray, LibVector4* points) const;

    /**
     * @brief Find where a ray, from its origin on, enters and leaves a sphere moved by the matrix in vf1-vf4.
     * @param ray Aligned ray: origin, then direction.
     * @param points Receives the entry point, then the exit point when both lie ahead of the origin.
     * @return How many points were stored.
     */
    s32 func_0045C770(const LibVector4* ray, LibVector4* points) const;

    /**
     * @brief Test whether a ray passes through a box moved by the matrix in vf1-vf4, by its separating axes.
     * @param half_extents Aligned half extents in xyz.
     * @param ray Aligned ray: origin, then direction.
     * @return Whether no axis separates them.
     */
    bool func_0045C910(const void* half_extents, const LibVector4* ray) const;

    /**
     * @brief Test whether a ray, from its origin on, passes through a sphere moved by the matrix in vf1-vf4 and scaled
     *        by vf5.x.
     * @param ray Ray: origin, then unit direction.
     * @return Whether the ray touches the sphere.
     */
    bool func_0045CB40(const LibVector4* ray) const;

    /**
     * @brief Compute dot(point - origin, direction) over the xyz components.
     * @param direction Aligned vector supplying the dot-product coefficients.
     * @param origin Aligned vector subtracted from point.
     * @return The xyz dot product.
     */
    float lib_dot_point_offset(const LibVector4* direction, const LibVector4* origin) const;

    /**
     * @brief Test whether a sphere, moved by vf1-vf4 or vf5-vf8, overlaps a box moved by a matrix.
     * @param half_extents Aligned half extents in xyz.
     * @param sphere Aligned sphere: centre in xyz, radius in w.
     * @param second Non-zero to move the sphere by vf5-vf8 and scale it by vf9.y rather than vf1-vf4 and vf9.x.
     * @param matrix Aligned matrix that moves the sphere into the box's space.
     * @return Whether they overlap.
     */
    bool func_0045E240(const void* half_extents, const LibVector4* sphere, s32 second, const void* matrix) const;

    /**
     * @brief Test whether two boxes, moved by the matrices in vf1-vf4 and vf5-vf8, overlap.
     * @param first_half_extents Aligned half extents of the first box in xyz.
     * @param second_centre Second box centre.
     * @param second_half_extents Aligned half extents of the second box in xyz.
     * @return Whether they overlap.
     */
    bool func_0045E400(const void* first_half_extents, const LibVector4* second_centre, const void* second_half_extents) const;

    /**
     * @brief Test whether two spheres, moved by the matrices in vf1-vf4 and vf5-vf8 and scaled by vf9.x and vf9.y, touch.
     * @param second Second sphere.
     * @return Whether they overlap or touch.
     */
    bool func_0045E980(const LibVector4* second) const;

    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

/**
 * @brief Copy a vector as one 128-bit value.
 *
 * Plain assignment copies four words; the game uses this for most copies.
 * @param destination Vector receiving the copy.
 * @param source Vector to copy.
 */
static inline void copy_vector(LibVector4* destination, const LibVector4* source)
{
    *(unsigned __int128*)destination = *(const unsigned __int128*)source;
}

/**
 * @brief Zero all four components with one 128-bit store.
 * @param vector Vector to clear.
 */
static inline void clear_vector(LibVector4* vector)
{
    *(unsigned __int128*)vector = 0;
}

/**
 * @brief Set all four components of a vector.
 * @param vector Vector to set.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 * @param w Fourth component.
 */
static inline void set_vector(LibVector4* vector, float x, float y, float z, float w)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
    vector->w = w;
}

/**
 * 16-byte vector that Lib keeps its constructors and identity setter out of line for: LibClass173490's grid arrays
 * and a light's colour, position and direction.
 */
struct LibVectorEntry
{
    inline LibVectorEntry();

    /**
     * @brief Set all four components to one value.
     * @param value Value for every component.
     */
    inline LibVectorEntry(float value);

    /**
     * @brief Set the four components.
     * @param px First component.
     * @param py Second component.
     * @param pz Third component.
     * @param pw Fourth component.
     */
    LibVectorEntry(float px, float py, float pz, float pw)
    {
        x = px;
        y = py;
        z = pz;
        w = pw;
    }

    /**
     * @brief Copy all 16 bytes.
     * @param other Element to copy.
     * @return This element.
     */
    LibVectorEntry& operator=(const LibVectorEntry& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
        return *this;
    }

    /** @brief Set the vector to (0, 0, 0, 1). */
    inline void set_identity();

    float x;
    float y;
    float z;
    float w;
};

/**
 * @brief Copy a light vector as one 128-bit value, like copy_vector does for LibVector4.
 * @param destination Vector receiving the copy.
 * @param source Vector to copy.
 */
static inline void copy_vector(LibVectorEntry* destination, const LibVectorEntry* source)
{
    *(unsigned __int128*)destination = *(const unsigned __int128*)source;
}

/**
 * @brief Copy a vector into a light vector as one 128-bit value.
 * @param destination Vector receiving the copy.
 * @param source Vector to copy.
 */
static inline void copy_vector(LibVectorEntry* destination, const LibVector4* source)
{
    *(unsigned __int128*)destination = *(const unsigned __int128*)source;
}

/**
 * @brief Copy a light vector into a vector as one 128-bit value.
 * @param destination Vector receiving the copy.
 * @param source Vector to copy.
 */
static inline void copy_vector(LibVector4* destination, const LibVectorEntry* source)
{
    *(unsigned __int128*)destination = *(const unsigned __int128*)source;
}

#endif
