#ifndef SO3_OVERLAYS_1067_00_FIELD_SEMAPHORE_H
#define SO3_OVERLAYS_1067_00_FIELD_SEMAPHORE_H

#include "types.h"
#include "sdk/main/libkernl_00121940.h"

#ifdef __cplusplus
/** The field's own copy of the kernel semaphore, with vtable D_153AB8 in main data. */
class FieldSemaphore
{
public:
    s32 id;

    /** @brief Start without a kernel semaphore. */
    FieldSemaphore() : id(-1)
    {
    }

    /**
     * @brief Create the kernel semaphore.
     * @param initial Starting count.
     * @param maximum Largest count.
     */
    void create(s32 initial, s32 maximum)
    {
        SemaParam param;
        param.initCount = initial;
        param.maxCount = maximum;
        id = CreateSema(&param);
    }

    /** @brief Delete the kernel semaphore, if one was created. */
    virtual ~FieldSemaphore()
    {
        if (id >= 0)
        {
            DeleteSema(id);
        }
    }
};
#endif

#endif
