#ifndef SO3_OVERLAYS_1067_00_FIELD_DELTA_H
#define SO3_OVERLAYS_1067_00_FIELD_DELTA_H

#include "overlays/lib/vector.h"
#include "vu0.h"

/** @brief Vector passed to the VU0 length helper; copied as one quadword. */
class FieldDelta
{
public:
    FieldDelta() {}

    FieldDelta(const FieldDelta& other) { *(unsigned __int128*)this = *(const unsigned __int128*)&other; }

    FieldDelta(const FieldVec4A& other) { *(unsigned __int128*)this = *(const unsigned __int128*)&other; }

    FieldDelta operator=(const FieldDelta& other)
    {
        *(unsigned __int128*)this = *(const unsigned __int128*)&other;
        return *this;
    }

    float x, y, z, w;
} __attribute__((aligned(16)));

/** @brief Return a - b in x, y and z; w keeps a's value. */
static inline FieldDelta field_delta(const FieldVec4A& a, const FieldVec4A& b)
{
    FieldVec4A result;
    result = a;
    result.x -= b.x;
    result.y -= b.y;
    result.z -= b.z;
    return result;
}

/** @brief Length of v's x, y and z through the VU0 helper. */
static inline float field_length(const FieldDelta& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/** @brief Length of v's x, y and z through the VU0 helper, read in place. */
static inline float field_vector_length(const FieldVec4A& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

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

#endif
