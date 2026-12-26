#ifndef SO3_OVERLAYS_3253_00_INTERFACE_CAMERA_ELEMENT_H
#define SO3_OVERLAYS_3253_00_INTERFACE_CAMERA_ELEMENT_H

#include "types.h"
#include "overlays/3454-00/battle_camera.h"


/**
 * @brief Pass the position, target, roll and scales of the battle camera on to the renderer's camera and the display.
 * Also steps the filter that is switched on while actors are hidden.
 * @param self Battle camera.
 */
void apply_camera_state(BattleCamera* self);

#endif
