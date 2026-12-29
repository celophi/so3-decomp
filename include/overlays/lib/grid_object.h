#ifndef SO3_OVERLAYS_LIB_GRID_OBJECT_H
#define SO3_OVERLAYS_LIB_GRID_OBJECT_H

#include "types.h"
#include "overlays/lib/debug_allocation.h"
#include "overlays/lib/counted_list.h"

/** Object that is allocated from the heap at g_field_allocation_heap when one is set, like all parts of a particle grid. */
class LibGridObject : public LibLink
{
public:
    virtual ~LibGridObject()
    {
    }

    static void operator delete(void* object);

    static void operator delete(void* object, s32 heap);

    static void* operator new(u32 size, s32 heap);

    static void* operator new[](u32 size, s32 heap);

    static void operator delete[](void* object);

    static void operator delete[](void* object, s32 heap);

#ifdef LIB_DEBUG_BUILD
    static void* operator new(u32 size, s32 line, const char* file);

    static void operator delete(void* object, s32 line, const char* file)
    {
    }

    static void* operator new[](u32 size, s32 line, const char* file);

    static void operator delete[](void* object, s32 line, const char* file)
    {
    }
#endif
};

#endif
