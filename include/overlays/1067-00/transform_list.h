#ifndef SO3_OVERLAYS_1067_00_TRANSFORM_LIST_H
#define SO3_OVERLAYS_1067_00_TRANSFORM_LIST_H

#include "types.h"
#include "overlays/lib/camera_packet.h"

/** Transform list used by the field context. */
class FieldTransformList : public LibPacketList
{
public:
    /** @brief Initialize the transform list and its packet buffer. */
    FieldTransformList()
    {
        type_id = 0x4100;

        forget_packet_buffer();

        allocate_packet_buffer(0x1000);
    }

#ifdef SO3_FIELD_1070
    /**
     * @brief Start with a packet buffer of a given size.
     * @param size Buffer size.
     */
    FieldTransformList(s32 size)
    {
        type_id = 0x4100;
        forget_packet_buffer();
        allocate_packet_buffer(size);
    }
#endif

    /** @brief Remove every object from the list. */
    virtual ~FieldTransformList();

    /** @brief Centre the bounding sphere on the context object's position, then update the list. */
    virtual void update();

    /**
     * @brief Return the list's bounding sphere.
     * @return The sphere at offset 0x120.
     */
    virtual const LibVector4* get_bounding_sphere();

    LibVector4 bounding_sphere;
};

#endif
