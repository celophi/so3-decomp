#ifndef SO3_OVERLAYS_1067_00_ANIMATED_ACTOR_H
#define SO3_OVERLAYS_1067_00_ANIMATED_ACTOR_H

#include "types.h"
#include "overlays/1067-00/FldCharacter.h"
#include "overlays/1067-00/keyed_animation.h"

class FieldAnimatedActor;
class FieldIdleCommandList;
struct FieldVec4A;
struct FieldVec4B;

typedef unsigned __int128 FieldLocalQword;

/** What an actor is doing; the walking states each use their own set of eight motions. */
enum FieldMoveState
{
    MOVE_STATE_WALK = 0,
    MOVE_STATE_RUN = 1,
    MOVE_STATE_WALK_UPHILL = 2,
    MOVE_STATE_RUN_UPHILL = 3,

    /** The idle commands own the animation. */
    MOVE_STATE_SCRIPTED = 0xFF,
    MOVE_STATE_TALKING = 0x10000
};

/** Motion set in the motions of both running states. */
static const u8 MOTION_RUN_BIT = 0x8;

/** Ways out of a motion step. */
enum FieldStepRequest
{
    STEP_REQUEST_STOP = 0x1,
    STEP_REQUEST_START = 0x2,
    STEP_REQUEST_TALK_A = 0x4,
    STEP_REQUEST_TALK_B = 0x8,

    /** No step lists this one, so it takes the step that normally follows. */
    STEP_REQUEST_CONTINUE = 0x4000
};

/** Flags of a FieldMotionStep entry. */
enum FieldMotionStepFlags
{
    /** Cut the current motion short. */
    STEP_STARTS_NOW = 0x1,
    STEP_BLENDS = 0x2,

    /** On a step's own entry: its motion moves the legs. */
    STEP_MOVES = 0x4,

    /** Loop the current motion 4 to 9 times first. */
    STEP_LINGERS = 0x8
};

/** Entry of a motion step: the first is its own motion and what follows it, the rest are ways out by request. */
struct FieldMotionStep
{
    u16 id;
    u16 flags;
    const FieldMotionStep* next;
};

/** Id that ends a step's entries. */
static const u16 MOTION_STEP_END = 0xFFFF;

/** Motions, the high half of an animation key; walking takes 0 to 0x21. */
static const u32 MOTION_ALTERNATE_IDLE = 0x20;
static const u32 MOTION_TALK_START = 0x2A;
static const u32 MOTION_TALK_END = 0x2E;

/** Motions every animated actor loads, ended by BASE_MOTIONS_END. */
extern const s16 g_base_motions[];

static const s16 BASE_MOTIONS_END = -2;

/** Standing still, for an actor with the alternate idle. */
extern const FieldMotionStep g_alternate_idle_step[];

/** Standing still. */
extern const FieldMotionStep g_idle_step[];

/** Callback that knows which animation it stands for. */
class FieldKeyedCallback : public FieldCallback
{
public:
    FieldKeyedCallback()
    {
        step_request = 0;
    }

    /**
     * @brief Report the key of the animation the callback plays.
     * @return Animation key.
     */
    virtual u32 animation_key() = 0;

    u32 step_request;
};

/** Starts an actor's next motion step when the current motion ends. */
class FieldMotionStepCallback : public FieldKeyedCallback
{
public:
    /** @brief Start with no actor and no step. */
    FieldMotionStepCallback()
    {
        actor = 0;
        next_step = 0;
    }

    /**
     * @brief Start the next step's motion and make it the actor's current step.
     * @param arg Frame to start at, or null for the first.
     */
    virtual void on_notify(void* arg);

    /**
     * @brief Get the key of the next step's motion.
     * @return Animation key.
     */
    virtual u32 animation_key();

    /**
     * @brief Choose the step to start.
     * @param owner Actor to animate.
     * @param step Step to start.
     * @param request STEP_REQUEST_ value that led to it.
     * @param blend Time to blend from the current motion.
     * @param state MOVE_STATE_ value.
     */
    void set(FieldAnimatedActor* owner, const FieldMotionStep* step, u32 request, float blend, s32 state)
    {
        actor = owner;
        next_step = step;
        step_request = request;
        blend_time = blend;
        move_state = state;
    }

    FieldAnimatedActor* actor;
    const FieldMotionStep* next_step;
    float blend_time;
    u32 move_state;
};

/** Actor with animations, which walks, runs and talks by going from one motion step to the next. */
class FieldAnimatedActor : public FieldActor
{
public:
    static void operator delete(void* object);

    /** @brief Start with no motion list and set FIELD_TYPE_ANIMATED. */
    FieldAnimatedActor();

    /** @brief Destroy the object. */
    virtual ~FieldAnimatedActor();

    /** @brief Update the actor, its idle commands and its animation. */
    virtual void update();

    /**
     * @brief Unload the actor, remembering its current animation for the reload.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void unload(s32 value);

    /**
     * @brief Play the walking animation for a velocity and get how far it moves the actor.
     * @param velocity Direction to walk in, with length 1 for walking and 2 for running.
     * @param mode Unused; the player's input passes one.
     * @return Distance the animation covers this frame.
     */
    virtual FieldVec4B move_by_velocity(const FieldVec4B& velocity, s32 mode);

    /**
     * @brief Adjust the movement state for the ground; only the player does.
     * @param state MOVE_STATE_ value to change.
     */
    virtual void update_movement_state(s32* state);

    /**
     * @brief Load the actor's model and set up its animation.
     * @param key Resource key, or -1.
     * @return One on success, otherwise zero.
     */
    virtual s32 load_resource(s32 key);

    /**
     * @brief Copy another object and set up the animation.
     * @param other Object to copy.
     * @return One on success, otherwise zero.
     */
    virtual s32 copy_from(void* other);

    /** @brief Stand still, playing the idle motion. */
    virtual void play_idle_motion();

    /**
     * @brief Set the movement state.
     * @param value MOVE_STATE_ value.
     */
    virtual void set_move_state(u32 value);

    /** @brief Stop moving. */
    virtual void stop_motion();

    /**
     * @brief Reload the actor and load its motions again.
     * @return True on success.
     */
    virtual bool reload()
    {
        if (!FieldActor::reload())
        {
            return false;
        }

        motions_pending = 1;
        next_load_index = 0;
        return true;
    }

    /**
     * @brief Find the step a request leads to from the current one.
     * @param request STEP_REQUEST_ value.
     * @param flags Receives the STEP_ flags of the way there.
     * @param unused Unused.
     * @param use_default Nonzero to take the step that normally follows when the request isn't listed.
     * @return The step, or null when there is none or it's the current one.
     */
    const FieldMotionStep* find_next_step(s32 request, u16* flags, s32 unused, s32 use_default);

    /** @brief Take the player off the edge it hangs on or climbs. */
    void leave_edge();

    /**
     * @brief Load up to four more base motions, and start animating after the last one.
     * @return One once all are loaded, otherwise zero.
     */
    s32 load_next_animations();

    /**
     * @brief Get the key of the idle motion.
     * @return Animation key.
     */
    u32 idle_motion_key() const
    {
        return motion_set | ((uses_alternate_idle ? MOTION_ALTERNATE_IDLE : 0) << 16);
    }

    /**
     * @brief Get the step for standing still.
     * @return Motion step.
     */
    const FieldMotionStep* idle_step() const
    {
        return uses_alternate_idle ? g_alternate_idle_step : g_idle_step;
    }

    FieldMotionStepCallback step_callback;
    u8 idle_start_flags;
    FieldMotionNode saved_motion;
    void* root_motion_bone;
    FieldIdleCommandList* idle_commands;
    const FieldMotionStep* motion_step;
    FieldVec4B root_rotation;
    FieldMotionList* motion_list;
    float speed;
    float coast_speed;
    u32 motion_set;
    s32 default_motion_set;
    u32 move_state;
    u16 saved_motion_flags;
    u8 next_load_index;
    u8 motions_pending : 1;
    u8 base_motions_loaded : 1;
    u8 uses_alternate_idle : 1;
};

/**
 * @brief Set the root bone whose channel says when a motion moves the actor.
 * @param motion Motion list.
 * @param target Bone whose channel says when to move.
 * @param root_motion Whether motions move the actor at all.
 */
static inline void bind_motion_target(FieldMotionList* motion, void* target, bool root_motion = true)
{
    motion->channel_target = target;

    if (root_motion)
    {
        motion->flags |= MOTION_ROOT_MOTION;
    }
    else
    {
        motion->flags &= ~MOTION_ROOT_MOTION;
    }

    FieldMotionNode* node = motion->current;

    if (node && motion->channel_target)
    {
        if (node->animation && motion->channel_target)
        {
            node->channel = lib_animation_find_channel(node->animation, motion->channel_target, LIB_ANIMATION_KIND_SWITCH, 0);
        }
        else
        {
            node->channel = 0;
        }
    }
}

/**
 * @brief Test an actor's actor_flags.
 * @param actor Actor to test.
 * @param mask Bits to test.
 * @return One when any bit in mask is set.
 */
static inline u8 actor_flags_set(FieldAnimatedActor* actor, u32 mask)
{
    return (actor->actor_flags & mask) ? 1 : 0;
}

// TODO: I guessed this helper; copying the vector without it changes the code in every way I tried.
/**
 * @brief Pass a vector through by reference.
 * @param v Vector.
 * @return The same vector.
 */
static inline const FieldVec4A& vector_ref(const FieldVec4A& v)
{
    return v;
}

#endif
