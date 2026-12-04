#ifndef SO3_OVERLAYS_LIB_LOOK_AT_TRANSFORM_H
#define SO3_OVERLAYS_LIB_LOOK_AT_TRANSFORM_H

#include "types.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "main/main.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/transform.h"

#ifdef __cplusplus

/** Transform that faces an optional target with a roll about the viewing direction. */
class LibLookAtTransform : public LibTransform
{
public:
    /** @brief Initialize the transform without a look-at target or roll. */
    LibLookAtTransform();

    virtual ~LibLookAtTransform();

    /**
     * @brief Copy the look-at target and inherited transform state.
     * @param source Transform to copy; its roll angle is not copied.
     */
    virtual void copy_look_at_state(const LibLookAtTransform* source);

    /** @brief Update the matrix to face the target when one is attached. */
    virtual void update_transform_matrix();

    LibTransform* look_at_target;
    float roll_angle;
};
#endif

#endif
