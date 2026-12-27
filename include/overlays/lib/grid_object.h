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

    /**
     * @brief Free an object through the heap at g_field_allocation_heap when one is set, otherwise through operator delete.
     * @param object Object storage, or null.
     */
    static void operator delete(void* object);

    /**
     * @brief Free an object whose construction failed, the same way as operator delete(void*).
     * @param object Object storage, or null.
     * @param heap Heap selector the object was allocated with.
     */
    static void operator delete(void* object, s32 heap);

    /**
     * @brief Allocate an object from the heap at g_field_allocation_heap when one is set, otherwise through operator
     *        new.
     * @param size Size in bytes.
     * @param heap Heap selector passed on to operator new.
     * @return The allocation.
     */
    static void* operator new(u32 size, s32 heap);

    /**
     * @brief Allocate an array from the heap at g_field_allocation_heap when one is set, otherwise through operator new.
     * @param size Size in bytes.
     * @param heap Heap selector passed on to operator new.
     * @return The allocation.
     */
    static void* operator new[](u32 size, s32 heap);

    /**
     * @brief Free an array through the heap at g_field_allocation_heap when one is set, otherwise through operator delete.
     * @param object Array storage, or null.
     */
    static void operator delete[](void* object);

    /**
     * @brief Free an array whose construction failed, the same way as operator delete[](void*).
     * @param object Array storage, or null.
     * @param heap Heap selector the array was allocated with.
     */
    static void operator delete[](void* object, s32 heap);

#ifdef LIB_DEBUG_BUILD
    /**
     * @brief Allocate an object like operator new(u32, s32), recording where the allocation was made.
     * @param size Size in bytes.
     * @param line Source line of the allocation.
     * @param file Source file name.
     * @return The allocation.
     */
    static void* operator new(u32 size, s32 line, const char* file);

    /** @brief Placement delete matching the debug operator new; does nothing. */
    static void operator delete(void* object, s32 line, const char* file)
    {
    }

    /**
     * @brief Allocate an array like operator new[](u32, s32), recording where the allocation was made.
     * @param size Size in bytes.
     * @param line Source line of the allocation.
     * @param file Source file name.
     * @return The allocation.
     */
    static void* operator new[](u32 size, s32 line, const char* file);

    /** @brief Placement delete matching the debug operator new[]; does nothing. */
    static void operator delete[](void* object, s32 line, const char* file)
    {
    }
#endif
};

#endif
