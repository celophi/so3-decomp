#ifndef SO3_OVERLAYS_1067_00_RESOURCE_CHANNEL_H
#define SO3_OVERLAYS_1067_00_RESOURCE_CHANNEL_H

#include "types.h"
#include "overlays/1067-00/map_object.h"

/** FieldShapeChannel with vtable D_155560 in main data that owns an aligned copy of its resource blob. */
class FieldBlobShapeChannel : public FieldShapeChannel
{
public:
    FieldBlobShapeChannel()
    {
        blob_copy = 0;
    }

    /** @brief Free the resource copy, then destroy the inherited storage. */
    virtual ~FieldBlobShapeChannel();

#ifdef SO3_FIELD_1070
    /** @brief Show the shape lines while their debug option is on, creating them first once there is shape data. */
    virtual void update_channel();
#else
    /** @brief Do nothing. */
    virtual void update_channel();
#endif

    /**
     * @brief Copy another channel's resource blob into new aligned storage and bind it.
     * @param other Source channel.
     */
    virtual void copy_channel(FieldShapeChannel* other);

    /**
     * @brief Copy a resource blob into new aligned storage and bind it to the channel.
     * @param data Resource blob, aligned up to 0x80 bytes before use.
     * @return The bind result, or zero when the storage cannot be allocated.
     */
    s32 bind_blob(u8* data);

    u8* source_blob;
    u8* blob_copy;
};

#endif
