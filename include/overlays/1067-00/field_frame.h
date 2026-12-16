#ifndef SO3_OVERLAYS_1067_00_FIELD_FRAME_H
#define SO3_OVERLAYS_1067_00_FIELD_FRAME_H

#include "main/resident_data.h"

/**
 * @brief Read the field frame increment.
 * @return Current frame increment.
 */
static inline float field_frame_ticks()
{
    return g_frame_ticks;
}

/**
 * @brief Read the field frame time.
 * @return Current frame time in seconds.
 */
static inline float field_frame_seconds()
{
    return g_frame_seconds;
}

#endif
