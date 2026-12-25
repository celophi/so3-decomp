#ifndef SO3_OVERLAYS_3454_00_INTERFACE_CAMERA_ELEMENT_H
#define SO3_OVERLAYS_3454_00_INTERFACE_CAMERA_ELEMENT_H

#include "types.h"

struct Battle244780Object3;
struct Battle244A00Object3;

/**
 * @brief Pass the position, target, roll and scales of the battle camera on to the renderer's camera and the display.
 * Also steps the filter that is switched on while actors are hidden.
 * @param self Battle camera.
 */
void apply_camera_state(Battle244780Object3* self);

/**
 * @brief Create the renderer's camera for a display and give it the battle's viewport, clip planes and field of view.
 * @param self Camera element.
 * @param display Display the camera draws to.
 * @return The object.
 */
s32 construct_camera_element(Battle244A00Object3* self, void* display);

#endif
