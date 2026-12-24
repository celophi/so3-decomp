#ifndef SO3_OVERLAYS_3454_00_BATTLE_RANDOM_H
#define SO3_OVERLAYS_3454_00_BATTLE_RANDOM_H

#include "overlays/lib/light_random.h"

/**
 * @brief Advance the random seed with the 1664525/1013904223 linear congruential step.
 * @return New seed.
 */
static inline u32 battle_random()
{
    return g_random_seed = 1664525L * g_random_seed + 1013904223L;
}

/**
 * @brief Draw a random fraction by using the low 23 bits of the next seed as a float mantissa.
 * @return Random value from 0 up to 1.
 */
static inline float battle_random_fraction()
{
    return lib_light_random_fraction();
}

#endif
