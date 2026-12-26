#ifndef SO3_OVERLAYS_3253_00_INTERFACE_SCREEN_MASK_H
#define SO3_OVERLAYS_3253_00_INTERFACE_SCREEN_MASK_H

#include "types.h"

class BattleScreenFade;

/**
 * @brief Build the packet that covers the viewport with the current color, in columns 32 pixels wide.
 * @param self Screen fade.
 * @param buffer_index Which of the two packets to build.
 */
void build_screen_fade_packet(BattleScreenFade* self, s32 buffer_index);

#endif
