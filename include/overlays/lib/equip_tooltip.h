#ifndef SO3_OVERLAYS_LIB_EQUIP_TOOLTIP_H
#define SO3_OVERLAYS_LIB_EQUIP_TOOLTIP_H

#include "types.h"
#include "gs.h"
#include "main/dma_queue.h"
#include "main/system.h"
#include "main/utility.h"
#include "sdk/main/libdma_0012B2C8.h"

class EquipFactorTooltip;

/** Hide the equipment menu's factor tooltip by clearing its visible byte at 0xCB. */
void lib_factor_tooltip_hide(void* object);

/**
 * @brief Show the factors of an allocation in the tooltip at a position, unless it's already showing; an invalid
 * allocation, one without the factor flag or one without factors hides it.
 * @param object Factor tooltip.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param z Depth.
 * @param identifier One-based allocation ID.
 * @param flag Unused; the equipment menu passes zero.
 */
void lib_factor_tooltip_show(EquipFactorTooltip* object, float x, float y, float z, s16 identifier, u32 flag);

/**
 * @brief Set the tooltip up: an empty container with its frame and eight factor texts, hidden.
 * @param object Factor tooltip.
 * @return One, or zero when a drawing storage can't be allocated.
 */
s32 lib_factor_tooltip_init(EquipFactorTooltip* object);

#endif
