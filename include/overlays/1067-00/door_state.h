#ifndef SO3_OVERLAYS_1067_00_DOOR_STATE_H
#define SO3_OVERLAYS_1067_00_DOOR_STATE_H

#include "types.h"
#include "overlays/1067-00/script_field_commands.h"

/**
 * @brief Pose a scene node and all its children at the given animation time.
 * @param object State holding the animation and the scene entries.
 * @param node Node to pose.
 * @param time Animation time.
 * @param flag Mode passed to the animation.
 */
void pose_scene_node(FieldFadeState289EF0* object, u32 node, float time, s32 flag);

/**
 * @brief Restart the state's fade.
 * @param object State to update.
 */
void restart_fade(FieldFadeState289EF0* object);

/**
 * @brief Start the state's fade-in.
 * @param object State to update.
 */
void start_fade_in(FieldFadeState289EF0* object);

#endif
