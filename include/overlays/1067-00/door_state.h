#ifndef SO3_OVERLAYS_1067_00_DOOR_STATE_H
#define SO3_OVERLAYS_1067_00_DOOR_STATE_H

#include "types.h"
#include "overlays/1067-00/script_field_commands.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Pose a scene node and all its children at the given animation time.
 * @param object State holding the animation and the scene entries.
 * @param node Node to pose.
 * @param time Animation time.
 * @param flag Mode passed to the animation.
 */
void func_0028A030(FieldFadeState289EF0* object, u32 node, float time, s32 flag);

/**
 * @brief Restart the state's fade.
 * @param object State to update.
 */
void func_0028A410(FieldFadeState289EF0* object);

/**
 * @brief Start the state's fade-in.
 * @param object State to update.
 */
void func_0028A6C0(FieldFadeState289EF0* object);
#ifdef __cplusplus
}
#endif

#endif
