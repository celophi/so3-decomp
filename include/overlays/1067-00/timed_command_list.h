#ifndef SO3_OVERLAYS_1067_00_TIMED_COMMAND_LIST_H
#define SO3_OVERLAYS_1067_00_TIMED_COMMAND_LIST_H

#include "types.h"
#include "overlays/1067-00/field_list.h"
#include "overlays/1067-00/object_lists.h"

/** Script opcodes the field code looks for by number. */
enum FieldScriptOpcodes
{
    SCRIPT_OPCODE_START_ENCOUNTER = 0x38,
    SCRIPT_OPCODE_SET_FOOTPRINT_FLAGS = 0xAB
};

/** Codes of queued commands: 0x10000 plus the opcode of the script command that queues them. */
enum FieldCommandCodes
{
    FIELD_COMMAND_DELAY = 0x10011,
    FIELD_COMMAND_REMOVE_ACTOR = 0x10012,
    FIELD_COMMAND_ALPHA_FADE = 0x10013,
    FIELD_COMMAND_WAIT_ALPHA_FADE = 0x10014,
    FIELD_COMMAND_START_TRACK = 0x10018,
    FIELD_COMMAND_APPEND_TRACK_KEYS = 0x1001A,
    FIELD_COMMAND_WAIT_MOVEMENT = 0x1001B,
    FIELD_COMMAND_MOVEMENT_MODE = 0x1001C,
    FIELD_COMMAND_RUN_SCRIPT = 0x1001D,
    FIELD_COMMAND_SET_POSITION = 0x1001E,
    FIELD_COMMAND_SET_MOVE_SPEED = 0x1001F,
    FIELD_COMMAND_TURN = 0x10020,
    FIELD_COMMAND_FACE_OBJECT = 0x10021,
    FIELD_COMMAND_SCALE = 0x10022,
    FIELD_COMMAND_SET_ENEMY_BEHAVIOR = 0x10023,
    FIELD_COMMAND_START_ANIMATION = 0x10024,
    FIELD_COMMAND_SET_ACTOR_FEATURES = 0x10025,
    FIELD_COMMAND_SET_TRACK_REPEAT_MODE = 0x10029,
    FIELD_COMMAND_WAIT_IDLE_COMMANDS = 0x1002A,
    FIELD_COMMAND_PLAY_SOUND = 0x1002B,
    FIELD_COMMAND_STOP_SOUND = 0x1002C,
    FIELD_COMMAND_JUMP = 0x1002D,
    FIELD_COMMAND_SET_TALK_SCRIPT = 0x1002E,
    FIELD_COMMAND_SET_TOUCH_SCRIPT = 0x1002F,
    FIELD_COMMAND_RESTART_IDLE_COMMANDS = 0x10032,
    FIELD_COMMAND_OPEN_NEAREST_DOOR = 0x10033,
    FIELD_COMMAND_WAIT_DOOR = 0x10034,
    FIELD_COMMAND_CLOSE_NEARBY_DOOR = 0x10035,
    FIELD_COMMAND_WAIT_LANDING = 0x10036,
    FIELD_COMMAND_COLOR_FADE = 0x10037,
    FIELD_COMMAND_SET_BREAK_FLAG = 0x1009E,
    FIELD_COMMAND_SET_FACE_PARTS = 0x1009F,
    FIELD_COMMAND_WAIT_COLOR_FADE = 0x100A0,
    FIELD_COMMAND_LOOK_AT = 0x100A1,
    FIELD_COMMAND_SELECT_MOTION_SET = 0x100A4,
    FIELD_COMMAND_BREAK_NAMED_ACTOR = 0x100A5,
    FIELD_COMMAND_HOLD_BODY = 0x100A6,
    FIELD_COMMAND_FADE_LIGHT_INTENSITY = 0x100A9,
    FIELD_COMMAND_AIM_LIGHT = 0x100AA,
    FIELD_COMMAND_SET_FOOTPRINT_FLAGS = 0x10000 | SCRIPT_OPCODE_SET_FOOTPRINT_FLAGS,
    FIELD_COMMAND_SET_FACE_MORPH = 0x100AC,
    FIELD_COMMAND_SET_EYE_MODE = 0x100AF,
    FIELD_COMMAND_CHANGE_SOUND = 0x100B1,
    FIELD_COMMAND_WAIT_THEN_REACT = 0x100B2,
    FIELD_COMMAND_QUEUE_IDLE_ANIMATION = 0x100B3,
    FIELD_COMMAND_SET_BREAK_SCRIPT = 0x100B5,
    FIELD_COMMAND_ATTACH_ACTOR = 0x100B6,
    FIELD_COMMAND_MOVE_GAZE = 0x100B8,
    FIELD_COMMAND_SET_GAZE_CELL = 0x100B9,
    FIELD_COMMAND_SET_WAKE_SCRIPT = 0x100BA,
    FIELD_COMMAND_RESTORE_LIGHT = 0x100BF,
    FIELD_COMMAND_SELECT_MODEL = 0x100CE,
    FIELD_COMMAND_SET_DRAW_LAYERS = 0x100D5,
    FIELD_COMMAND_SET_PHYSICS_DELAY = 0x100E0,
    FIELD_COMMAND_SET_LIGHT_MASK = 0x100E1,
    FIELD_COMMAND_SHOW_SCENE_ENTRY = 0x100EC
};

/**
 * Command queued on a command list: the list runs it each frame until execute reports it finished. Its storage is
 * released through the Lib heap.
 */
class FieldCommandNode : public FieldListObject
{
public:
    /** @brief Start with a zero command code. */
    FieldCommandNode()
    {
        code = 0;
    }

    /**
     * @brief Set the command code.
     * @param code Command code, which remove_commands_with_code matches.
     */
    void set_code(u32 code)
    {
        this->code = code;
    }

    u8 unk14[4];
    u32 code;

    /**
     * @brief Allocate storage from the Lib heap.
     * @param size Requested byte count.
     * @return Allocated storage, or null.
     */
    static void* operator new(u32 size);

    virtual ~FieldCommandNode()
    {
    }

    /** @brief Detach the command node and add it to the resident queue. */
    virtual void release()
    {
        lib_object_detach_owner(this);
        resident_enqueue_object(g_resident_release_queues, this);
    }

    /**
     * @brief Run the command for this frame.
     * @return Nonzero once the command has finished and can be removed.
     */
    virtual s32 execute() = 0;

    /**
     * @brief Release the object's storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);
};

/** List of queued commands run in order, with a delay that holds them back. */
class FieldCommandList : public FieldUpdateList
{
public:
    FieldCommandList()
    {
        delay = 0;
    }

    /** @brief Destroy the command list. */
    virtual ~FieldCommandList();

    /**
     * @brief Report whether the list is waiting out a delay or has commands left.
     * @return One while it is busy, otherwise zero.
     */
    virtual s32 is_busy();

    /** @brief Wait out the delay, then run the queued commands in order, removing each one that finishes. */
    virtual void update_nodes();

    float delay;
};

/**
 * @brief Report whether a list traversal has reached a null link.
 * @param node Traversal link to inspect.
 * @return True when the link is null.
 */
static inline bool null_node(const FieldListLinks* node)
{
    if (node)
    {
        return false;
    }

    return true;
}

#endif
