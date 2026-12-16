#ifndef SO3_OVERLAYS_1067_00_RESOURCE_BUFFER_LOADER_H
#define SO3_OVERLAYS_1067_00_RESOURCE_BUFFER_LOADER_H

#include "types.h"
#include "overlays/1067-00/battle_start.h"

#ifdef __cplusplus
/**
 * @brief Field list object that loads resource 2 into its own buffer, with vtable D_15B1D0 in main data.
 *
 * The 0x2C-byte object's FieldClass1DD400 base at offset 0x14 receives the
 * stop request; the receiver member at 0x18 is told when the read completes.
 */
class FieldClass15B1D0 : public FieldListObject, public FieldClass1DD400
{
public:
    FieldClass15B1D0();

    virtual ~FieldClass15B1D0();

    /**
     * @brief Report this object's default list kind.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and add it to the resident release queue. */
    virtual void func_001DD7B0();

    /** @brief Run the field shutdown once the load has finished and a stop was requested. */
    virtual void update();

    /**
     * @brief Request a stop.
     * @param arg Unused.
     */
    virtual void func_001DDB30(void* arg);

    FieldClass15AD20 receiver;
    u8* buffer;
    s32 stage;
    u8 stop_requested;
};
#endif

#endif
