#ifndef SO3_OVERLAYS_1067_00_FIELD_LIGHT_H
#define SO3_OVERLAYS_1067_00_FIELD_LIGHT_H

#include "overlays/lib/light.h"

/**
 * @brief Recompute the attenuation at the light's cutoff distance from its range and falloff.
 * @param light Light to update.
 */
static inline void field_light_update_attenuation(LibLight* light)
{
    switch (light->falloff)
    {
        case 0:
        case 1:
            light->cutoff_attenuation = light->range / light->cutoff_distance;
            break;
        case 2:
            light->cutoff_attenuation = (light->range * light->range) / (light->cutoff_distance * light->cutoff_distance);
            break;
    }
}

#endif
