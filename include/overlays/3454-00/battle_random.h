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

/**
 * @brief Draw a random value below a limit, with the same low 23 bits of the next seed.
 * @param limit Upper limit.
 * @return Random value from 0 up to limit.
 */
static inline float battle_random_below(float limit)
{
    union
    {
        u32 bits;
        float value;
    } data;

    data.bits = (lib_light_random() & 0x7FFFFF) | 0x3F800000;
    return limit * (data.value - 1.0f);
}

/**
 * @brief Draw a random fraction like battle_random_fraction, building the float in place through its bits.
 * @return Random value from 0 up to 1.
 */
static inline float battle_random_unit()
{
    float value;
    *(u32*)&value = (lib_light_random() & 0x7FFFFF) | 0x3F800000;
    return value - 1.0f;
}

/**
 * @brief Draw a random value below a limit like battle_random_below, building the float in place through its bits.
 * @param limit Upper limit.
 * @return Random value from 0 up to limit.
 */
static inline float battle_random_scaled(float limit)
{
    float value;
    *(u32*)&value = (lib_light_random() & 0x7FFFFF) | 0x3F800000;
    return limit * (value - 1.0f);
}

#endif
