#ifndef SO3_OVERLAYS_3454_00_INTERFACE_RESULT_WIDGETS_H
#define SO3_OVERLAYS_3454_00_INTERFACE_RESULT_WIDGETS_H

#include "types.h"

struct Battle22F9C0Object;
class BattleResultFrame;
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

#endif
