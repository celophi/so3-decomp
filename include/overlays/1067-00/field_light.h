#ifndef SO3_OVERLAYS_1067_00_FIELD_LIGHT_H
#define SO3_OVERLAYS_1067_00_FIELD_LIGHT_H

#include "overlays/lib/light.h"

#ifdef __cplusplus
/**
 * @brief Recompute a light's attenuation term from its range.
 * @param light Light to update.
 */
static inline void field_light_update_attenuation(LibLight* light)
{
    switch (light->unk28b)
    {
        case 0:
        case 1:
            light->unk280 = light->unk268 / light->unk27c;
            break;
        case 2:
            light->unk280 = (light->unk268 * light->unk268) / (light->unk27c * light->unk27c);
            break;
    }
}
#endif

#endif
