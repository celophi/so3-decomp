#ifndef SO3_CLAMP_H
#define SO3_CLAMP_H

#include "ee.h"

/**
 * @brief Clamp value to [low, high] without branching.
 *
 * Shared by every clamp I've found so far, so it's written once here. Values
 * stored with a bias go through clamp_biased instead.
 * @param value Value to clamp.
 * @param low Lowest allowed value.
 * @param high Highest allowed value.
 * @return value limited to [low, high].
 */
static inline s32 clamp(s32 value, s32 low, s32 high)
{
    value = ee_movn(value, low, value < low);
    value = ee_movz(value, high, value <= high);
    return value;
}

/**
 * @brief Raise value to low without branching.
 *
 * The lower half of clamp on its own, for the key searches that only have a
 * floor.
 * @param value Value to clamp.
 * @param low Lowest allowed value.
 * @return value, or low when value is below it.
 */
static inline s32 clamp_low(s32 value, s32 low)
{
    return ee_movn(value, low, value < low);
}

/**
 * @brief Lower value to high without branching.
 *
 * The upper half of clamp on its own.
 * @param value Value to clamp.
 * @param high Highest allowed value.
 * @return value, or high when value is above it.
 */
static inline s32 clamp_high(s32 value, s32 high)
{
    return ee_movz(value, high, value <= high);
}

#ifdef SO3_FIELD_1070
#define CLAMP_BIAS 10397
#else
#define CLAMP_BIAS 40597
#endif

/**
 * @brief Clamp value to [0, high] the way the game clamps its stored counts (Fol, item counts): add CLAMP_BIAS,
 * clamp, then remove it.
 * @param value Value to clamp.
 * @param high Highest allowed value.
 * @return value limited to [0, high].
 */
static inline s32 clamp_biased(s32 value, s32 high)
{
    value += CLAMP_BIAS;
    value = clamp(value, CLAMP_BIAS, high + CLAMP_BIAS);
    value -= CLAMP_BIAS;
    return value;
}

#endif
