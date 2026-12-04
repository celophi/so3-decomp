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

#ifdef __cplusplus
class LibClass1734D0;
#else
typedef struct LibClass1734D0 LibClass1734D0;
#endif

#ifdef __cplusplus

/** LibUpdateList subclass with vtable D_00178B30 in main data, holding the renderer's occluders. */
class LibClass178B30 : public LibUpdateList
{
public:
    virtual ~LibClass178B30();

    LibOccluder* nodes[128];
    float nearest_depth;
    u8 unk27c[0xC];
};
#endif

#endif
