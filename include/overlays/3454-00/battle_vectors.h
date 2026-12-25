#ifndef SO3_OVERLAYS_3454_00_BATTLE_VECTORS_H
#define SO3_OVERLAYS_3454_00_BATTLE_VECTORS_H

#include "overlays/lib/vector.h"

/**
 * @brief Add the first three components of two vectors.
 * @param out Result; takes the first vector's w.
 * @param first First vector.
 * @param second Second vector.
 */
static inline void add_xyz(FieldVec4A* out, const FieldVec4A* first, const FieldVec4A* second)
{
    out->x = first->x + second->x;
    out->y = first->y + second->y;
    out->z = first->z + second->z;
    out->w = first->w;
}

/**
 * @brief Subtract the first three components of two vectors.
 * @param out Result; takes the first vector's w.
 * @param first First vector.
 * @param second Second vector.
 */
static inline void subtract_xyz(FieldVec4A* out, const FieldVec4A* first, const FieldVec4A* second)
{
    out->x = first->x - second->x;
    out->y = first->y - second->y;
    out->z = first->z - second->z;
    out->w = first->w;
}

/**
 * @brief Subtract two vectors on the ground plane.
 * @param out Result: y is zero, w the first vector's.
 * @param first First vector.
 * @param second Second vector.
 */
static inline void subtract_xz(FieldVec4A* out, const FieldVec4A* first, const FieldVec4A* second)
{
    out->x = first->x - second->x;
    out->y = 0.0f;
    out->z = first->z - second->z;
    out->w = first->w;
}

/**
 * @brief Subtract the first three components of a vector in place.
 * @param vector Vector to change; keeps its w.
 * @param other Vector to subtract.
 * @return Copy of the changed vector.
 */
static inline FieldVec4A subtract_vector(FieldVec4A& vector, const FieldVec4A& other)
{
    vector.x -= other.x;
    vector.y -= other.y;
    vector.z -= other.z;
    return vector;
}

/**
 * @brief Multiply all four components of a vector.
 * @param vector Vector to change.
 * @param scale Factor.
 * @return Copy of the changed vector.
 */
static inline FieldVec4A scale_vector(FieldVec4A& vector, float scale)
{
    vector.x *= scale;
    vector.y *= scale;
    vector.z *= scale;
    vector.w *= scale;

    return vector;
}

/**
 * @brief Divide a numerator by the square root of a value with the EE scalar instruction, into a register of its own.
 * @param numerator Numerator.
 * @param value Value under the square root.
 * @return numerator / sqrt(value) produced by rsqrt.s.
 * @see rsqrt.s in the EE Core Instruction Set Manual; search_effect_hit in 3454-00.
 */
static inline float ee_rsqrt_separate(float numerator, float value)
{
    float result;
    // TODO: The compiler's __rsqrt gives the same operands but schedules the rest differently; check if this was asm.
    asm __volatile__("rsqrt.s %0, %1, %2" : "=f"(result) : "f"(numerator), "f"(value));
    return result;
}

#endif
