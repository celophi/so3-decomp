#ifndef SO3_OVERLAYS_1067_00_IDLE_COMMAND_LIST_H
#define SO3_OVERLAYS_1067_00_IDLE_COMMAND_LIST_H

#include "types.h"
#include "overlays/1067-00/AnimationCharacter.h"

class FieldIdleCommandList;

/** Options of start_queued_commands. */
enum FieldIdleCommandStartFlags
{
    IDLE_START_KEEP_MOTION = 0x1,
    IDLE_START_ROOT_MOTION = 0x2,
    IDLE_START_NOTIFY_LIST = 0x4,
    IDLE_START_ROOT_ROTATION = 0x8,
    IDLE_START_ROOT_TRANSLATION = 0x10
};

/** Base of the commands an actor's idle command list plays, with code 0x20000 and vtable D_150420 in main data. */
class FieldIdleCommand : public FieldCommandNode
{
public:
    /** @brief Set the command word to 0x20000. */
    FieldIdleCommand()
    {
        code = 0x20000;
    }

    virtual ~FieldIdleCommand()
    {
    }
};

/** Command node that starts an animation on the list owner's actor, with vtable D_150D30 in main data. */
class FieldStartAnimationCommand : public FieldIdleCommand
{
public:
    /**
     * @brief Store the animation key and its playback settings.
     * @param anim_key Animation key; a low half of 0xFFFF takes the actor's motion set.
     * @param loops Loop count the finished animation reports to the list; MOTION_LOOPS_HOLD_END plays it once.
     * @param play_speed Playback speed.
     * @param first_frame Start frame; a negative value plays from zero and blends over that many frames.
     * @param last_frame Last frame, or -1 to play to the end.
     * @param blend Time to blend from the previous animation.
     * @param request STEP_REQUEST_ value the list reports while the animation plays.
     */
    FieldStartAnimationCommand(u32 anim_key, s32 loops, float play_speed, float first_frame, float last_frame, float blend,
                               u32 request)
    {
        code = 0x20001;
        loop_count = loops;
        key = anim_key;
        speed = play_speed;
        start_frame = first_frame;
        end_frame = last_frame;
        blend_time = blend;
        step_request = request;
    }

    // TODO: FieldDoor::update shifts the motion number at the key's store, after the mode, which only building the key
    // inside the constructor gives; I guessed this overload's shape.
    /**
     * @brief Store an animation key built from a motion number and a motion set, and its playback settings.
     * @param motion Motion number, stored in the key's high half.
     * @param motion_set Motion set, stored in the key's low half.
     * @param loops Loop count the finished animation reports to the list; MOTION_LOOPS_HOLD_END plays it once.
     * @param play_speed Playback speed.
     * @param first_frame Start frame; a negative value plays from zero and blends over that many frames.
     * @param last_frame Last frame, or -1 to play to the end.
     * @param blend Time to blend from the previous animation.
     * @param request STEP_REQUEST_ value the list reports while the animation plays.
     */
    FieldStartAnimationCommand(s32 motion, u32 motion_set, s32 loops, float play_speed, float first_frame,
                               float last_frame, float blend, u32 request)
    {
        code = 0x20001;
        loop_count = loops;
        key = (motion << 16) | motion_set;
        speed = play_speed;
        start_frame = first_frame;
        end_frame = last_frame;
        blend_time = blend;
        step_request = request;
    }

    virtual ~FieldStartAnimationCommand();

    /**
     * @brief Start the animation once the actor's current one has no callback; an animation that can't be found ends
     * the list's commands instead.
     * @return Zero while the actor is busy, otherwise one.
     */
    virtual s32 execute();

    u32 key;
    u32 step_request;
    s32 loop_count;
    float speed;
    float start_frame;
    float end_frame;
    float blend_time;
};

/**
 * An actor's idle_commands: animation commands played in turn while the actor is MOVE_STATE_SCRIPTED, then the actor
 * goes back to its idle animation. Vtable D_150D50 in main data, with a FieldKeyedCallback part at offset 0x7C.
 */
class FieldIdleCommandList : public FieldCommandList, public FieldKeyedCallback
{
public:
    /** @brief Start stopped, with no wait frames. */
    FieldIdleCommandList()
    {
        restart_idle = 0;
        running = 0;
        use_root_rotation = 0;
        use_root_translation = 0;
        root_rotation_pending = 0;
        root_translation_pending = 0;
        wait_frames = 0;
    }

    /** @brief Delete the listed objects and destroy the command list. */
    virtual ~FieldIdleCommandList();

    /** @brief Run the queued commands. */
    virtual void update_nodes();

    /**
     * @brief Test whether nodes remain.
     * @return One when the list holds nodes.
     */
    virtual s32 is_busy();

    /**
     * @brief Refresh the state, then run the queued commands.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

    /**
     * @brief Report the key of the animation the last start-animation command played.
     * @return Animation key.
     */
    virtual u32 animation_key();

    /**
     * @brief Restart the actor's idle animation.
     */
    void restart_idle_animation();

    /**
     * @brief Take over the current animation's root rotation: combine it, turned a quarter turn about y, with the
     * actor's rotation and face that way.
     */
    void apply_root_rotation();

    FieldAnimatedActor* actor;
    u32 current_key;
    s16 wait_frames;
    u8 restart_idle : 1;
    u8 use_root_rotation : 1;
    u8 use_root_translation : 1;
    u8 running : 1;
    u8 root_rotation_pending : 1;
    u8 root_translation_pending : 1;
    u8 unk8e_6_7 : 2;
};

#endif
