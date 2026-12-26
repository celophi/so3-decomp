#ifndef SO3_OVERLAYS_3253_00_SYSTEM_DISTANCE_PANEL_H
#define SO3_OVERLAYS_3253_00_SYSTEM_DISTANCE_PANEL_H

#include "types.h"

struct Battle207100Owner;
struct Battle2080C0Object3;

/**
 * @brief Draw the distance panel: its background, the player's label in a versus battle, its title and the word for
 * the distance.
 * @param self Distance panel.
 * TODO: My guess is that the two words tell short and long range.
 */
void draw_distance_panel(Battle207100Owner* self);

/**
 * @brief Compare the gap between an actor and its target with 500. The state is 0 below that, 1 above it, and 2 when
 * one of them is missing or down.
 * @param self Distance panel.
 */
void update_distance_state(Battle2080C0Object3* self);

#endif
