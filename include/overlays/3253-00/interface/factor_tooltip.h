#ifndef SO3_OVERLAYS_3253_00_INTERFACE_FACTOR_TOOLTIP_H
#define SO3_OVERLAYS_3253_00_INTERFACE_FACTOR_TOOLTIP_H

#include "types.h"

struct Battle226F00Object8;
struct Battle229210Object2;
class BattleFactorTooltip;

/**
 * @brief Show the tooltip with up to eight texts, once the cursor has rested long enough.
 * @param self Tooltip.
 * @param texts Text numbers, zero after the last one.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param delay Ticks to wait.
 */
void show_factor_tooltip(BattleFactorTooltip* self, Battle226F00Object8* texts, float x, float y, float delay);

/**
 * @brief Set the tooltip up with its frame and eight empty texts.
 * @param self Tooltip.
 * @param windows Menu windows that own the tooltip.
 * @return One on success, else zero.
 */
s32 init_factor_tooltip(Battle229210Object2* self, void* windows);

#endif
