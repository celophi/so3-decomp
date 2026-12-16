#ifndef SO3_OVERLAYS_1067_00_TRANSFORM_LIST_H
#define SO3_OVERLAYS_1067_00_TRANSFORM_LIST_H

#include "types.h"
#include "overlays/lib/camera_packet.h"

#ifdef __cplusplus

/** Transform list used by the field context. */
class FieldClass1534B0 : public LibClass178FC0
{
public:
    /** @brief Initialize the transform list and its packet buffer. */
    FieldClass1534B0()
    {
        type_id = 0x4100;

        func_004E13D0();

        func_004E10B0(0x1000);
    }

    /** @brief Remove every object from the list. */
    virtual ~FieldClass1534B0();

    /** @brief Centre the bounding sphere on the context object's position, then update the list. */
    virtual void update();

    /**
     * @brief Return the list's bounding sphere.
     * @return The sphere at offset 0x120.
     */
    virtual const LibVector4* get_bounding_sphere();

    LibVector4 unk120;
};
#endif

#endif
