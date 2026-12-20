#ifndef SO3_OVERLAYS_LIB_IMAGE_REGISTRY_H
#define SO3_OVERLAYS_LIB_IMAGE_REGISTRY_H

#include "types.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "main/main.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/render_buffer.h"

class LibRenderResource;

/** Fixed-capacity table of the registered render resources, with vtable D_178B10 in main data. */
class LibImageRegistry : public LibListObject
{
public:
    /**
     * @brief Allocate an empty table.
     * @param capacity Number of resources the table can hold.
     */
    LibImageRegistry(s32 capacity);

    /** @brief Release the table, then detach from the owner. */
    virtual ~LibImageRegistry();

    /**
     * @brief Report the list kind used when registration requests the default.
     * @return Sixteen.
     */
    virtual s32 get_default_list_kind();

    /** @brief Clear each registered resource's second state byte. */
    virtual void update();

    /**
     * @brief Remove a resource from the registry, keeping the rest in order.
     * @param resource Resource to remove; nothing happens when it isn't registered.
     */
    void func_004D0260(LibRenderResource* resource);

    /**
     * @brief Append a resource to the registry.
     * @param resource Resource to add.
     * @return One, or zero when the registry is full.
     */
    s32 func_004D02E0(LibRenderResource* resource);

    /**
     * @brief Step the search cursor down to the next registered resource.
     * @return The resource at the cursor, or null once the cursor has passed the first one.
     */
    LibRenderResource* next_entry()
    {
        return cursor < 0 ? 0 : entries[cursor--];
    }

    LibRenderResource** entries;
    s32 capacity;
    s32 count;
    s32 cursor;
};

#endif
