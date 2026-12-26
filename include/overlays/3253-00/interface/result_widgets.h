#ifndef SO3_OVERLAYS_3253_00_INTERFACE_RESULT_WIDGETS_H
#define SO3_OVERLAYS_3253_00_INTERFACE_RESULT_WIDGETS_H

#include "types.h"

struct Battle22F9C0Object;
struct Battle230080Object;
struct Battle230080Object2;
struct Battle230080Object3;

/**
 * @brief Set up a bonus label of the win page.
 * @param self Bonus label.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param depth Drawing depth.
 * @param number Percentage to show, or 0 for a label without a number.
 * @return True when all parts were created.
 */
bool init_bonus_label(Battle22F9C0Object* self, float x, float y, s32 depth, s32 number);

/**
 * @brief Set up a colored quad that grows when it appears.
 * @param self Quad.
 * @param corners Corner positions.
 * @param colors Edge color and fill color.
 * @param starts_hidden Nonzero to keep the quad hidden at first.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @return Nonzero on success, 0 without memory.
 */
s32 init_growing_quad(Battle230080Object* self, Battle230080Object2* corners, Battle230080Object3* colors, s32 starts_hidden, float x, float y);

#endif
