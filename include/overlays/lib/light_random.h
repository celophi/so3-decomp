#ifndef SO3_OVERLAYS_LIB_LIGHT_RANDOM_H
#define SO3_OVERLAYS_LIB_LIGHT_RANDOM_H

#include "types.h"

/** Seed of the 1664525/1013904223 linear congruential sequence Lib's lights draw from. */
extern u32 g_random_seed;

/**
 * @brief Advance the light random seed.
 * @return New seed.
 */
static inline u32 lib_light_random()
{
    g_random_seed = 1664525L * g_random_seed + 1013904223L;
    return g_random_seed;
}

/**
 * @brief Turn the next light random seed into a fraction by using its low 23 bits as a float mantissa.
 * @return Random value from 0 up to 1.
 */
static inline float lib_light_random_fraction()
{
    u32 bits = (lib_light_random() & 0x7FFFFF) | 0x3F800000;
    return *(float*)&bits - 1.0f;
}

#endif
