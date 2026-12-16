#ifndef SO3_OVERLAYS_1067_00_RESOURCE_CHANNEL_H
#define SO3_OVERLAYS_1067_00_RESOURCE_CHANNEL_H

#include "types.h"
#include "overlays/1067-00/map_object.h"

#ifdef __cplusplus

/** FieldClass154D20 with vtable D_155560 in main data that owns an aligned copy of its resource blob. */
class FieldClass155560 : public FieldClass154D20
{
public:
    FieldClass155560()
    {
        unk14 = 0;
    }

    /** @brief Free the resource copy, then destroy the inherited storage. */
    virtual ~FieldClass155560();

    /** @brief Do nothing. */
    virtual void func_0020BDA0();

    /**
     * @brief Copy another channel's resource blob into new aligned storage and bind it.
     * @param other Source channel.
     */
    virtual void func_0020BD00(FieldClass154D20* other);

    u8* unk10;
    u8* unk14;
};
#endif

#endif
