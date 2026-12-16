#ifndef SO3_OVERLAYS_1067_00_MAP_OBJECT_INLINES_H
#define SO3_OVERLAYS_1067_00_MAP_OBJECT_INLINES_H

#include "overlays/1067-00/map_object.h"
#include "overlays/1067-00/shape_channel.h"

#ifdef __cplusplus
// TODO: Out of line in map_object, but the units including this header inline it.
inline FieldClass151510::~FieldClass151510()
{
    if (unkA8)
    {
        delete unkA8;
        unkA8 = 0;
    }
}
#endif

#endif
