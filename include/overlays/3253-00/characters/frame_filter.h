#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_FRAME_FILTER_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_FRAME_FILTER_H

#include "types.h"

struct Battle26DE60Object;
struct Battle26DE60Object4;
struct Battle26E060Object;

void* construct_frame_filter(Battle26E060Object* self);

/**
 * @brief Prepare the filter for a display and register it as an effect.
 * @param self Frame filter.
 * @param display Display whose picture is used.
 * @return 1 on success, otherwise 0.
 */
s32 set_up_frame_filter(Battle26DE60Object4* self, Battle26DE60Object* display);

#endif
