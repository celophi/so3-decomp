#ifndef SO3_OVERLAYS_LIB_LIGHT_GLARE_INLINES_H
#define SO3_OVERLAYS_LIB_LIGHT_GLARE_INLINES_H

#include "overlays/lib/light_glare.h"

#ifdef __cplusplus
/** @brief Detach and destroy the image capture, if there is one. */
inline void LibClass1728A0::release_capture()
{
    if (capture)
    {
        lib_object_detach_owner(capture);
        capture->destroy();
        capture = 0;
    }
}
#endif

#endif
