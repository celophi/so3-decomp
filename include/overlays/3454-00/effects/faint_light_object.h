#ifndef SO3_OVERLAYS_3454_00_EFFECTS_FAINT_LIGHT_OBJECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_FAINT_LIGHT_OBJECT_H

#include "types.h"

class BattleFaintLightModelEntry;

/**
 * @brief Get one color channel of a faint light.
 * @param light Light to read.
 * @param channel Color and channel to read, one bit each.
 * @return Value of the channel.
 */
u32 get_faint_light_color(u8* light, u8 channel);

/**
 * @brief Change the colors of a faint light.
 * @param light Light to change.
 * @param color New color.
 * @param channels Which of the two colors and which channels to replace, one bit each.
 */
void set_faint_light_color(u8* light, s32 color, u8 channels);

/**
 * @brief Change the size of a faint light.
 * @param light Light to change.
 * @param radius New radius.
 */
void set_faint_light_radius(u8* light, float radius);

#endif
