#ifndef SO3_OVERLAYS_LIB_MODEL_BASE_H
#define SO3_OVERLAYS_LIB_MODEL_BASE_H

#include "types.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "main/main.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "main/system.h"
#include "main/utility.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "overlays/lib/model.h"
#include "overlays/lib/image_registry.h"

class LibResourceBuffer;

/**
 * @brief Process the supplied object with two additional values.
 * @param object Input object.
 * @param arg1 First additional value.
 * @param arg2 Second additional value.
 * @return Processing result.
 */
void* func_00448A10(void* object, u32 arg1, u32 arg2);

/**
 * @brief Hand the camera's view-projection matrix to the VU0 microprogram at 0x1F0.
 * @param camera Camera whose matrices are used.
 */
void lib_load_camera_screen_matrix(const LibCamera* camera);

/** Transform owner that builds its packet in the renderer's second pass, with vtable D_172000 in main data. */
class LibSecondPassTransform : public LibTransformOwner
{
public:
    /** @brief Build in the second pass. */
    LibSecondPassTransform();

    virtual ~LibSecondPassTransform()
    {
    }
};

#endif
