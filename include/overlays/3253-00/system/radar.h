#ifndef SO3_OVERLAYS_3253_00_SYSTEM_RADAR_H
#define SO3_OVERLAYS_3253_00_SYSTEM_RADAR_H

#include "types.h"

struct Battle206230Object11;

/**
 * @brief Draw the radar: its frame and one dot for every actor. The controlled member and the highlighted target get
 * an outline.
 * @param self Radar.
 * @param index Packet to fill.
 */
void draw_radar(Battle206230Object11* self, s32 index);

#endif
