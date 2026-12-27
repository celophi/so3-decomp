#ifndef SO3_OVERLAYS_LIB_LIGHTS_H
#define SO3_OVERLAYS_LIB_LIGHTS_H

#include "types.h"
#include "overlays/lib/pointer_list.h"
#include "overlays/lib/vector.h"

class LibSceneLight;

/** Lights that push the particles of a grid. */
class LibLightPointerList : public LibPointerList
{
public:
    /**
     * @brief Allocate room for a number of lights.
     * @param size Capacity to allocate.
     */
    LibLightPointerList(s32 size) : LibPointerList(size)
    {
    }

    virtual ~LibLightPointerList()
    {
    }

    /**
     * @brief Add up the light vectors the list's switched-on lights give at a point.
     * @param point Point being lit.
     * @param normal Normal at the point.
     * @param result Receives the sum.
     */
    void sum_lights(const LibVector4* point, const LibVector4* normal, LibVector4* result);

    /**
     * @brief Bring a transform's matrices up to date, put every light in the list into its space, and sum the lights of
     *        kind zero, which don't depend on the point, into the list's ambient vector.
     * @param source Transform the lights are brought into.
     */
    void transform_into(LibTransform* source);

    u8 unk0c[4];
    LibVectorEntry ambient;
    u8 has_positional;
    u8 unk21[0xF];
};

/** Return the fixed integer value 6. */
s32 func_00434F20(void* object);

#endif
