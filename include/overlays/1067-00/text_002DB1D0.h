#ifndef SO3_OVERLAYS_1067_00_TEXT_002DB1D0_H
#define SO3_OVERLAYS_1067_00_TEXT_002DB1D0_H

#include "types.h"
#include "overlays/1067-00/text_002DA0D0.h"
#include "overlays/1067-00/text_001DD3C0.h"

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
     * @brief Store the source object, reset the state and raise the context flag.
     * @param source Object read by the update.
     */
    FieldClass15B860(void* source);

    virtual ~FieldClass15B860();

    /**
     * @brief Report this object's default list kind.
     * @return Always 5.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach this object and add it to the resident object queue. */
    virtual void func_001DD7B0();

    virtual void update();

    /**
     * @brief Request a stop by setting flag bit zero.
     * @param arg Unused.
     */
    virtual void func_001DDB30(void* arg);

    u8 unk18[0x38];
    s32 unk50;
    FieldClass1DD400* unk54;
    void* source;
    s32 state;
    u8 stop_requested : 1;
    u8 unk60_1_7 : 7;
    u8 unk61[0xF];
};
#endif

#endif
