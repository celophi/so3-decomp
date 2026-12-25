#ifndef SO3_OVERLAYS_3454_00_SYSTEM_COOLDOWN_ICONS_H
#define SO3_OVERLAYS_3454_00_SYSTEM_COOLDOWN_ICONS_H

#include "types.h"

struct Battle1FE120Object2;

/**
 * @brief Draw an icon with a pulsing image over it for every command that is on cooldown. An icon blinks shortly
 * before its time is over.
 * @param self Cooldown icons.
 */
void draw_cooldown_icons(Battle1FE120Object2* self);

#endif
