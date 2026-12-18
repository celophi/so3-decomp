#ifndef SO3_OVERLAYS_LIB_OCCLUDER_H
#define SO3_OVERLAYS_LIB_OCCLUDER_H

#include "types.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "main/main.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/scene_objects.h"

class LibClass1734D0;

class LibCamera;
class LibMatrix44Value;

/** LibUpdateList subclass with vtable D_00178B30 in main data, holding the renderer's occluders. */
class LibClass178B30 : public LibUpdateList
{
public:
    virtual ~LibClass178B30();

    /**
     * @brief Collect up to 128 occluders, upload the ones in view to VU0 (nine qwords each from qword 8) and note the
     *        nearest one's depth.
     * @param camera Camera to test against.
     * @param matrix Depth-scaled view matrix.
     * @return Number of occluders uploaded.
     */
    s32 func_00430E00(LibCamera* camera, const LibMatrix44Value* matrix);

    LibOccluder* nodes[128];
    float nearest_depth;
    u8 unk27c[0xC];
};

#endif
