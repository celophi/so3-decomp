#ifndef SO3_OVERLAYS_LIB_CAMERA_CONTEXT_INLINES_H
#define SO3_OVERLAYS_LIB_CAMERA_CONTEXT_INLINES_H

#include "overlays/lib/camera_context.h"

/**
 * @brief Body of set_scale, which initialize also inlines.
 * @param filtered Nonzero to copy the scaled area back with bilinear filtering.
 * @param scale_x Horizontal scale.
 * @param scale_y Vertical scale.
 * @param pixel_format Pixel format of the scaled area.
 */
inline void LibDisplay::apply_scale(u8 filtered, float scale_x, float scale_y, s16 pixel_format)
{
    display_area.scale_x = scale_x;
    display_area.scale_y = scale_y;
    display_area.scaled = !(scale_x == 1.0f && scale_y == 1.0f);
    display_area.filtered = filtered;
    unk3E65 = 0;
    unk3E66 = 0;
    unk3E68 = 0;
    display_area.pixel_format = pixel_format;

    if (display_area.scaled)
    {
        lib_start_register_list(&buffers[1].environment.gif_tag, LIB_AD_WRITE_COUNT(LibDrawEnvironment));
    }

    resize_display_area();
}

#endif
