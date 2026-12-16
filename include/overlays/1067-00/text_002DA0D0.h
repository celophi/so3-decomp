#ifndef SO3_OVERLAYS_1067_00_TEXT_002DA0D0_H
#define SO3_OVERLAYS_1067_00_TEXT_002DA0D0_H

#include "types.h"
#include "overlays/1067-00/text_002D8410.h"
#include "overlays/1067-00/text_001DD3C0.h"

#ifdef __cplusplus
#include "overlays/1067-00/text_0026EE10.h"
#include "overlays/1067-00/text_0021DB80.h"

/** Context resource loader with vtable D_157240 in main data, created by FieldClass15B830. */
class FieldClass157240 : public FieldContextResourceLoader
{
public:
    FieldClass157240()
    {
    }

    virtual ~FieldClass157240();

    /**
     * @brief Advance the loader's requests.
     * @param cancel_request One requests cancellation; zero advances loading.
     */
    virtual void update_requests(s32 cancel_request);

    u8 unk4c;
};

/**
 * @brief Field list object that drives a context resource loader, with vtable D_15B830 in main data.
 *
 * The 0x30-byte object comes from the Lib heap. Its FieldClass1DD400 base at
 * offset 0x14 receives the stop request.
 */
class FieldClass15B830 : public FieldListObject, public FieldClass1DD400
{
public:
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    FieldClass15B830();

    virtual ~FieldClass15B830();

    /**
     * @brief Report this object's default list kind.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach this object and add it to the resident object queue. */
    virtual void func_001DD7B0();

    /** @brief Step the shutdown: save the script and camera motion, release the field's objects, then load the menu scene. */
    virtual void update();

    /**
     * @brief Request a stop by setting flag bit zero.
     * @param arg Unused.
     */
    virtual void func_001DDB30(void* arg);

    u32 unk18;
    FieldClass157240* loader;
    s32 state;
    u32 unk24;
    s32 unk28;
    u8 stop_requested : 1;
    u8 state_saved : 1;
    u8 unk2c_2_7 : 6;
    u8 unk2d[3];
};

#endif

#endif
