#ifndef SO3_OVERLAYS_3454_00_INTERFACE_SCREEN_MASK_H
#define SO3_OVERLAYS_3454_00_INTERFACE_SCREEN_MASK_H

#include "types.h"

struct Battle24F760Object3;
struct Battle24FE90Object;

/**
 * @brief Build the packet that covers the viewport with the current color, in columns 32 pixels wide.
 * @param self Screen fade.
 * @param buffer_index Which of the two packets to build.
 */
void build_screen_fade_packet(Battle24F760Object3* self, s32 buffer_index);

/**
 * @brief Create the packets of a screen fade and start it over the whole viewport.
 * @param self Screen fade.
 * @return 1, or 0 if there was no memory for the packets.
 */
s32 set_up_screen_fade(Battle24FE90Object* self, void* object, s32 value, u16 value2);

#endif
