#ifndef SO3_OVERLAYS_LIB_DISPLAY_MANAGER_INLINES_H
#define SO3_OVERLAYS_LIB_DISPLAY_MANAGER_INLINES_H

#include "overlays/lib/display_manager.h"

/** @brief Start with nothing displayed and object kind bit 2 set. */
inline LibUpdateListObject::LibUpdateListObject()
{
    unk94 = 0;
    current_display = 0;
    effect_enabled = 0;
    object_kind |= 4;
}

#endif
