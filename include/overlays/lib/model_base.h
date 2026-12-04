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

#ifdef __cplusplus
class LibResourceBuffer;
#else
typedef struct LibResourceBuffer LibResourceBuffer;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Process the supplied object with two additional values.
 * @param object Input object.
 * @param arg1 First additional value.
 * @param arg2 Second additional value.
 * @return Processing result.
 */
void* func_00448A10(void* object, u32 arg1, u32 arg2);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

extern "C" {
    /**
     * @brief Find the model's render-data record for an index and report its image's two keys.
     * @param model Model whose mesh holds the records.
     * @param index Record index.
     * @param first_key Receives the image's first key.
     * @param second_key Receives the image's second key.
     */
    void func_004D5E10(LibModel* model, s32 index, u32* first_key, u32* second_key);
    /**
     * @brief Remove a resource from the registry, keeping the rest in order.
     * @param registry Registry to search.
     * @param resource Resource to remove; nothing happens when it isn't registered.
     */
    void func_004D0260(LibImageRegistry* registry, LibRenderResource* resource);

    /**
     * @brief Append a resource to the registry.
     * @param registry Registry to fill.
     * @param resource Resource to add.
     * @return One, or zero when the registry is full.
     */
    s32 func_004D02E0(LibImageRegistry* registry, LibRenderResource* resource);
}

/**
 * @brief Hand the camera's view-projection matrix to the VU0 microprogram at 0x1F0.
 * @param camera Camera whose matrices are used.
 */
extern "C" void lib_load_camera_screen_matrix(const LibCamera* camera);

/** Transform subclass between D_178A90 and D_174610, with vtable D_172000 in main data. */
class LibClass172000 : public LibTransformOwner
{
public:
    /** @brief Initialize the transform subclass. */
    LibClass172000();

    virtual ~LibClass172000()
    {
    }
};
#endif

#endif
