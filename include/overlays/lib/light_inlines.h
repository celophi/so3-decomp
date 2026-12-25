#ifndef SO3_OVERLAYS_LIB_LIGHT_INLINES_H
#define SO3_OVERLAYS_LIB_LIGHT_INLINES_H

#include "overlays/lib/light.h"

inline void LibLight::set_light_type(u32 type)
{
    set_type_id(type);
}

/** @brief Start as a white type-3 light with the default cone and ranges, every mask bit and no direction. */
inline LibLight::LibLight() : color(1.0f)
{
    cone_angle = 40.0f;
    packed_intensity = 0.0f;
    range = 480.0f;
    unk274 = 0.0f;
    outer_cone_angle = 44.0f;
    cutoff_distance = 1.0f;
    unk288 = 0;
    unk289 = 0;
    unk28a = 0;
    falloff = 0;
    unk28c = 0;
    has_cutoff = 0;
    unk28e = 0;
    enabled = 0;
    unk290 = 0;
    unk291 = 0;
    kind = 0;
    mask = 7;
    set_light_type(3);
    direction.set_identity();
}

#endif
