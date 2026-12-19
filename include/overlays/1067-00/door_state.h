#ifndef SO3_OVERLAYS_1067_00_DOOR_STATE_H
#define SO3_OVERLAYS_1067_00_DOOR_STATE_H

#include "types.h"
#include "overlays/1067-00/script_field_commands.h"

/** Door kinds, from the "DoorNormal", "DoorSlide" and "DoorAuto" prefixes of the door node's name. */
enum FieldDoorKind
{
    DOOR_KIND_NORMAL = 0,
    DOOR_KIND_SLIDE = 1,
    DOOR_KIND_AUTO = 2
};

/** Steps of FieldDoorState::state. */
enum FieldDoorStep
{
    DOOR_STATE_CLOSED = 0,
    DOOR_STATE_APPROACH = 1,
    DOOR_STATE_FACE_KNOB = 2,
    DOOR_STATE_REACH = 3,
    DOOR_STATE_OPENING = 4,
    DOOR_STATE_RELEASE = 5,
    DOOR_STATE_OPEN = 6,
    // TODO: No code here sets this step, only a map's door settings can; step_door_state leaves the door as it is.
    DOOR_STATE_IDLE = 7,
    DOOR_STATE_SWING_OPEN = 8,
    DOOR_STATE_SWING_SHUT = 9
};

/**
 * @brief Pose a scene node and all its children at the given animation time.
 * @param object Door holding the animation and the scene entries.
 * @param node Node to pose.
 * @param time Animation time.
 * @param flag Mode passed to the animation.
 */
void pose_scene_node(FieldDoorState* object, u32 node, float time, s32 flag);

/**
 * @brief Play the door's close sound from its node, unless the sound is -1.
 * @param object Door whose sound to play.
 */
void play_close_sound(FieldDoorState* object);

/**
 * @brief Play the door's open sound from its node, unless the sound is -1.
 * @param object Door whose sound to play.
 */
void play_open_sound(FieldDoorState* object);

#endif
