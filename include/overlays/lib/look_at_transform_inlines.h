#ifndef SO3_OVERLAYS_LIB_LOOK_AT_TRANSFORM_INLINES_H
#define SO3_OVERLAYS_LIB_LOOK_AT_TRANSFORM_INLINES_H

#include "overlays/lib/look_at_transform.h"

#ifdef __cplusplus
/** @brief Initialize the transform without a look-at target or roll. */
inline LibLookAtTransform::LibLookAtTransform()
{
    look_at_target = 0;
    roll_angle = 0.0f;
}

// TODO: The light's destructor inlines its base's, which text_0046AE20 keeps out of line, so the base destructor is
// only inline in this unit.
inline LibLookAtTransform::~LibLookAtTransform()
{
}
#endif

#endif
