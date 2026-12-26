#ifndef SO3_OVERLAYS_3253_00_SYSTEM_DISTANCE_PANEL_H
#define SO3_OVERLAYS_3253_00_SYSTEM_DISTANCE_PANEL_H

#include "types.h"

struct Battle207100Owner;
class BattleDistancePanel;

/**
 * @brief Draw the distance panel: its background, its title and the word for the distance.
 * @param self Distance panel.
 * TODO: My guess is that the two words tell short and long range.
 */
void draw_distance_panel(Battle207100Owner* self);

/**
 * @brief Compare the gap between an actor and its target with 500. The state is 0 below that, 1 above it, and 2 when
 * one of them is missing or down.
 * @param self Distance panel.
 */
void update_distance_state(BattleDistancePanel* self);

#endif
