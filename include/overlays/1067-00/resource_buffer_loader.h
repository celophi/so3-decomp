#ifndef SO3_OVERLAYS_1067_00_RESOURCE_BUFFER_LOADER_H
#define SO3_OVERLAYS_1067_00_RESOURCE_BUFFER_LOADER_H

#include "types.h"
#include "overlays/1067-00/BattleSwitcher.h"

/**
 * @brief Leaves the field for another program, with vtable D_15B1D0 in main data: it reads resource 2 into its own
 * buffer, releases the field and hands the buffer over as the context's exit program before the shutdown sequence.
 *
 * Its FieldCallback base hears when the field change request finishes; receiver hears when the read completes.
 */
class FieldProgramExit : public FieldListObject, public FieldCallback
{
public:
    FieldProgramExit();

    virtual ~FieldProgramExit();

    /**
     * @brief Report this object's default list kind.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and add it to the resident release queue. */
    virtual void release();

    /** @brief Run the field shutdown once the load has finished and a stop was requested. */
    virtual void update();

    /**
     * @brief Note that the field change has released the field.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

    FieldCalledFlagCallback receiver;
    u8* buffer;
    s32 stage;
    u8 field_released;
};

#endif
