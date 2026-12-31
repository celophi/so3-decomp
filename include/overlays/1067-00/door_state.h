#ifndef SO3_OVERLAYS_1067_00_DOOR_STATE_H
#define SO3_OVERLAYS_1067_00_DOOR_STATE_H

#include "types.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/CharacterManager.h"

class LibTrackRoot;

/**
 * A map object's door, with vtable D_156F60 in main data: its scene node, a knob and a stand point on each side, the
 * open and close sounds, and the state update drives while an actor opens it or a script swings it.
 */
class FieldDoor : public FieldListObject
{
public:
    /** @brief Clear the door's links and flags. */
    FieldDoor()
    {
        door_node = 0;
        front_knob = 0;
        back_knob = 0;
        channel = 0;
        kind = 0;
        geometry_ready = 0;
        key = 0xFFFF;
        state = 0;
        hand = 0;
        swing_speed = 1.0f;
        open_timer = 0.0f;
        frame = 0.0f;
    }

    virtual ~FieldDoor();

    /** @brief Detach the object and add it to the resident release queue. */
    virtual void release();

    /**
     * @brief Step the door: when an actor opens it, face the actor to the knob, play its open motion, wait for the
     * grab, turn the door while the hand follows the knob, then hand the actor back to its idle motion; a script's
     * swing moves the door at its swing speed.
     */
    virtual void update();

    u8 unk14[0xC];
    FieldVec4B center;
    FieldVec4B front_stand_point;
    FieldVec4B back_stand_point;
    FieldVec4B front_face_point;
    FieldVec4B back_face_point;
    LibMatrix44Value door_matrix;
    FieldActor* actor;
    LibAnimation* animation;
    LibEntryManager* entries;
    u32 door_node;
    void* front_knob;
    void* back_knob;
    void* knob;
    u32 hand;
    LibTrackRoot* channel;
    s32 open_sound;
    s32 close_sound;
    float swing_speed;
    float open_timer;
    u16 key;
    s8 kind;
    u8 geometry_ready : 1;
    u8 on_back_side : 1;
    u8 unke7_2_7 : 6;
    float frame;
    char name[0x11];
    s8 state;
};

/** Door kinds, from the "DoorNormal", "DoorSlide" and "DoorAuto" prefixes of the door node's name. */
enum FieldDoorKind
{
    DOOR_KIND_NORMAL = 0,
    DOOR_KIND_SLIDE = 1,
    DOOR_KIND_AUTO = 2
};

/** Steps of FieldDoor::state. */
enum FieldDoorStep
{
    DOOR_STATE_CLOSED = 0,
    DOOR_STATE_APPROACH = 1,
    DOOR_STATE_FACE_KNOB = 2,
    DOOR_STATE_REACH = 3,
    DOOR_STATE_OPENING = 4,
    DOOR_STATE_RELEASE = 5,
    DOOR_STATE_OPEN = 6,
    // TODO: No code here sets this step, only a map's door settings can; update leaves the door as it is.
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
void pose_scene_node(FieldDoor* object, u32 node, float time, s32 flag);

/**
 * @brief Play the door's close sound from its node, unless the sound is -1.
 * @param object Door whose sound to play.
 */
void play_close_sound(FieldDoor* object);

/**
 * @brief Play the door's open sound from its node, unless the sound is -1.
 * @param object Door whose sound to play.
 */
void play_open_sound(FieldDoor* object);

#endif
