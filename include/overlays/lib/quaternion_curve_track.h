#ifndef SO3_OVERLAYS_LIB_QUATERNION_CURVE_TRACK_H
#define SO3_OVERLAYS_LIB_QUATERNION_CURVE_TRACK_H

#include "types.h"
#include "angle.h"
#include "ee.h"
#include "gs.h"
#include "include_asm.h"
#include "main/resident_data.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "clamp.h"
#include "main/system.h"
#include "main/utility.h"
#include "vu0.h"
#include "overlays/lib/tracks.h"

extern LibTrackPool<LibPooledQuaternionCurveTrack>* g_quaternion_curve_track_pool;

/**
 * @brief Return a vector, or a zeroed fallback when it is missing.
 * @param vector Optional vector.
 * @param zero Storage for the zero vector.
 * @return The vector, or zero after clearing it.
 */
static inline const FieldVec4A* track_vector(const FieldVec4A* vector, FieldVec4A* zero)
{
    if (!vector)
    {
        zero->x = 0.0f;
        zero->y = 0.0f;
        zero->z = 0.0f;
        zero->w = 0.0f;
        return zero;
    }

    return vector;
}

#endif
