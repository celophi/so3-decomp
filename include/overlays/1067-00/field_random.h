#ifndef SO3_OVERLAYS_1067_00_FIELD_RANDOM_H
#define SO3_OVERLAYS_1067_00_FIELD_RANDOM_H

#include "overlays/lib/light_random.h"

/**
 * @brief Advance the field random seed with the 1664525/1013904223 linear congruential step.
 * @return New seed.
 */
static inline u32 field_random()
{
    return D_001B65B8 = 1664525L * D_001B65B8 + 1013904223L;
}

/**
 * @brief Draw the next field random value below a limit.
 * @param range Exclusive upper limit.
 * @return Value from 0 up to range - 1.
 */
static inline u32 field_random_spread(u32 range)
{
    return field_random() % range;
}

#endif
