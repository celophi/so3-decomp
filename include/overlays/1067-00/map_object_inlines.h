#ifndef SO3_OVERLAYS_1067_00_MAP_OBJECT_INLINES_H
#define SO3_OVERLAYS_1067_00_MAP_OBJECT_INLINES_H

#include "overlays/1067-00/map_object.h"
#include "overlays/1067-00/shape_channel.h"

// TODO: Out of line in map_object, but the units including this header inline it.
inline FieldShapedObject::~FieldShapedObject()
{
    if (shape_channel)
    {
        delete shape_channel;
        shape_channel = 0;
    }
}

#endif
