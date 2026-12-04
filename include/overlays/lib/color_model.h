#ifndef SO3_OVERLAYS_LIB_COLOR_MODEL_H
#define SO3_OVERLAYS_LIB_COLOR_MODEL_H

#include "types.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "main/main.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/display_manager.h"
#include "overlays/lib/render_buffer.h"

#ifdef __cplusplus
class LibRenderResource;
#else
typedef struct LibRenderResource LibRenderResource;
#endif

#ifdef __cplusplus

/** One 0x68-byte layer record of a scene. */
struct LibSceneLayer
{
    LibDisplayManager* display_manager;
    u8 unk04[0x64];
};

// TODO: This is LibRenderer::layers seen 0x64 bytes early (each LibRenderLayer's display_manager at +4), indexed by
// layer number; LibColorModel::update only matches through this indexing, not layers[layer - 1].
/** Partial view of the update list that owns a scene's objects, reaching its layer records. */
struct LibSceneLayerTable
{
    /**
     * @brief Read a layer's display manager.
     * @param layer Layer index.
     * @return The layer's display manager.
     */
    LibDisplayManager* get_display_manager(s32 layer)
    {
        return layers[layer].display_manager;
    }

    u8 unk00[0xB30C];
    LibSceneLayer layers[1];
};
#endif

#endif
