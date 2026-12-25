#ifndef SO3_OVERLAYS_3454_00_INTERFACE_ENCOUNTER_BANNER_H
#define SO3_OVERLAYS_3454_00_INTERFACE_ENCOUNTER_BANNER_H

#include "types.h"

struct Battle242B00Window;
struct Battle2439A0Object2;

/**
 * @brief Draw the banner that tells how the battle started.
 * @param self Encounter banner.
 */
void draw_encounter_banner(Battle242B00Window* self);

/**
 * @brief Set up the banner for a rear attack, an ambush or a surrounded party.
 * @param self Encounter banner.
 * @return Nonzero on success.
 */
s32 init_encounter_banner(Battle2439A0Object2* self);

#endif
