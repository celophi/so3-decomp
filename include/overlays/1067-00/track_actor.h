#ifndef SO3_OVERLAYS_1067_00_TRACK_ACTOR_H
#define SO3_OVERLAYS_1067_00_TRACK_ACTOR_H

#include "types.h"
#include "overlays/1067-00/actor_base.h"

#ifdef __cplusplus

/** 0x300-byte actor whose scalar track is retained at offset 0x144. */
class FieldClass1570D0 : public FieldClass152430
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Set the actor flags and create its scalar track. */
    FieldClass1570D0()
    {
        unk78 |= 0x2000;
        unk204 |= 0x2 | 0x4 | 0x8;
        unk144 = new FieldClass15B890;
        unk2f0 = 0;
        unk2e0 = 1;
    }

    virtual ~FieldClass1570D0();

    /**
     * @brief Report the stored moving flag.
     * @return Flag at offset 0x2F0.
     */
    virtual bool func_002039C0() const;

    /**
     * @brief Start moving along the scalar track.
     * @param setting Unused.
     * @param value Unused.
     */
    virtual void func_002039B0(u8 setting, float value);

    /**
     * @brief Create the scalar track if it is missing and clear the two low flags at offset 0x8C, without loading.
     * @return Always one.
     */
    virtual s32 func_00205140();

    /** @brief Save the position and, while moving, take the scalar track's next step as the velocity. */
    virtual void func_001DE3D0();

    bool unk2f0;
};
#endif

#endif
