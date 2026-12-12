#ifndef SO3_OVERLAYS_LIB_SCREEN_RECT_INLINES_H
#define SO3_OVERLAYS_LIB_SCREEN_RECT_INLINES_H

#include "overlays/lib/render_channels.h"

#ifdef __cplusplus

/** @brief Clear the rectangle. */
inline LibScreenRect::LibScreenRect()
{
    height = 0;
    width = 0;
    y = 0;
    x = 0;
}

#endif

#endif
