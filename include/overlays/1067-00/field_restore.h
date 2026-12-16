#ifndef SO3_OVERLAYS_1067_00_FIELD_RESTORE_H
#define SO3_OVERLAYS_1067_00_FIELD_RESTORE_H

#include "types.h"
#include "overlays/1067-00/context_resource_loader.h"

#ifdef __cplusplus
struct FieldVec4A;
#else
typedef struct FieldVec4A FieldVec4A;
#endif

#ifdef __cplusplus
/**
 * @brief Field list object that steps a five-state sequence, with vtable D_15B860 in main data.
 *
 * The 0x70-byte object raises the context's unkde_1 flag while it exists. Its
 * FieldClass1DD400 base at offset 0x14 receives the stop request.
 */
class FieldClass15B860 : public FieldListObject, public FieldClass1DD400
{
public:
    /**
     * @brief Store the resource index, reset the state and raise the context flag.
     * @param resource_index Scene resource to load once the saved script is back.
     */
    FieldClass15B860(s32 resource_index);

    virtual ~FieldClass15B860();

    /**
     * @brief Report this object's default list kind.
     * @return Always 5.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach this object and add it to the resident object queue. */
    virtual void func_001DD7B0();

    /** @brief Step the sequence: restore the saved script, wait for the loader, restore the camera motion, then finish. */
    virtual void update();

    /**
     * @brief Request a stop by setting flag bit zero.
     * @param arg Unused.
     */
    virtual void func_001DDB30(void* arg);

    u8 unk18[0x28];
    FieldVec4A unk40;
    FieldContextResourceLoader* loader;
    FieldClass1DD400* unk54;
    s32 resource_index;
    s32 state;
    u8 stop_requested : 1;
    u8 unk60_1_7 : 7;
    u8 unk61[0xF];
};
#endif

#endif
