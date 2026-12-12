#ifndef SO3_OVERLAYS_1067_00_FIELD_CLASS_15B130_H
#define SO3_OVERLAYS_1067_00_FIELD_CLASS_15B130_H

#include "types.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/lib/model.h"

#ifdef __cplusplus
/** Partial FieldClass150EB0 with vtable D_15B130 in main data; func_001FE010 builds it. */
class FieldClass15B130 : public FieldClass150EB0
{
public:
    /** @brief Set type bit 0x40000 and clear the extra state, with 0.5 at offset 0x3D4. */
    FieldClass15B130()
    {
        unk78 |= 0x40000;
        unk3c0 = 0;
        unk3c8 = 0;
        unk3c4 = 0;
        unk3cc = 0;
        unk3d0 = 0;
        unk3d4 = 0.5f;
        unk3dc = 0;
        unk3d8 = 0;
        unk3e0_0 = 0;
    }

    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    virtual ~FieldClass15B130();

    /**
     * @brief Run the base handler, then clear unk3c0, unk3c8 and unk3c4.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void func_00204E40(s32 value);

    /**
     * @brief Animate the actor near the player: fade its two named models in while the player is close and out
     *        otherwise, spread them apart, bob the third model and play the approach sound once.
     */
    virtual void update();

    LibColorModel* unk3c0;
    LibColorModel* unk3c4;
    LibColorModel* unk3c8;
    float unk3cc;
    float unk3d0;
    float unk3d4;
    float unk3d8;
    float unk3dc;
    u8 unk3e0_0 : 1;
    u8 unk3e0_1_7 : 7;
    u8 unk3e1[0xF];
};
#endif

#endif
