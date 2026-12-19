#ifndef SO3_OVERLAYS_1067_00_ANIMATED_ACTOR_H
#define SO3_OVERLAYS_1067_00_ANIMATED_ACTOR_H

#include "types.h"
#include "overlays/1067-00/actor_base.h"
#include "overlays/1067-00/keyed_animation.h"

class FieldAnimatedActor;
struct FieldNested634;
struct FieldOuter870;
struct FieldSlot;
struct FieldState570;
struct FieldState704;
struct FieldState794;
struct FieldState79C;
struct FieldVec4A;
struct FieldVec4B;

/** Partial circular-list node with a key, used to search a motion list's nodes by animation key. */
typedef struct FieldKeyedListNode54
{
    /**
     * @brief Find a node whose key matches, stopping on return to the list head.
     * @param key Key to find.
     * @return The first matching node, or null if none matches.
     */
    FieldKeyedListNode54* find_by_key(u32 key);

    u8 unk00[8];
    struct FieldKeyedListNode54* next;
    u8 unk0c[0x48];
    u32 key;
} FieldKeyedListNode54;

/** FieldMotionKeyCallback as its two overrides see it: the actor, the key table, the blend time and the state. */
typedef struct FieldPackedKeySource
{
    /**
     * @brief Pack the key of the animation the callback plays: the state from bit 19, the table's animation id from bit
     *        16 and the actor's motion set below.
     * @return Animation key.
     */
    u32 animation_key() const;

    /**
     * @brief Start the actor's keyed animation from an optional start time, then store the key's parts on the actor.
     * @param start Start time, or null for zero.
     */
    void on_notify(const float* start);

    u8 unk00[8];
    FieldAnimatedActor* actor;
    u16* next_table;
    float blend_time;
    u32 move_state;
} FieldPackedKeySource;

/** FieldAnimatedActor as its stop_motion override sees it: the facing, the velocity and the two speeds. */
typedef struct FieldAnimatedActorStopView
{
    /** @brief Stop the actor through FieldActor, then reset the facing and velocity and zero both speeds. */
    void stop_motion();

    u8 unk00[0x1A0];
    unsigned __int128 facing;
    u8 unk1b0[0x10];
    unsigned __int128 velocity;
    u8 unk1d0[0x1D4];
    u32 speed;
    u32 coast_speed;
} FieldAnimatedActorStopView;

/** FieldAnimatedActor's animation loading state as the out-of-line start sees it. */
typedef struct FieldAnimatedActorStartView
{
    /**
     * @brief Run the base start, then mark the actor started with its reload state cleared.
     * @return False when the base start fails.
     */
    bool start();

    u8 unk00[0x3BA];
    u8 next_load_index;
    u8 motions_pending : 1;
    u8 unk3bb_1_7 : 7;
} FieldAnimatedActorStartView;

typedef unsigned __int128 FieldLocalQword;

/** FieldAnimatedActor::move_state values beyond the walk and run levels. */
enum FieldMoveState
{
    MOVE_STATE_SCRIPTED = 0xFF,
    MOVE_STATE_REACTION = 0x10000
};

/** Bits of FieldAnimatedActor::motion_options. */
enum
{
    /** Move a scripted actor by its animation's root step, turned by the actor's rotation. */
    MOTION_OPTION_ROOT_MOTION = 0x2
};

/** Animation id (motion key bits 16 and up) of the alternate idle, played when uses_alternate_idle is set. */
static const u32 MOTION_ALTERNATE_IDLE = 0x20;

/** -2-terminated animation ids every animated actor loads. */
extern const s16 g_motion_families[];

/** Key table used instead of g_default_key_table when the actor has the alternate idle. */
extern u8 g_alternate_key_table[];

/** Default key table of a walking actor. */
extern u8 g_default_key_table[];

/** FieldCallback part with vtable D_150E90 in main data: adds one pure slot and a word. */
class FieldIdleCallback : public FieldCallback
{
public:
    FieldIdleCallback()
    {
        move_flags = 0;
    }

    /**
     * @brief Report the key of the animation the callback plays.
     * @return Animation key.
     */
    virtual u32 animation_key() = 0;

    u32 move_flags;
};

/**
 * FieldIdleCallback part with vtable D_150E70 in main data: starts the actor's next walking animation, packed from the
 * movement state, the key table's animation id and the motion set.
 */
class FieldMotionKeyCallback : public FieldIdleCallback
{
public:
    /** @brief Start with no actor and no key table. */
    FieldMotionKeyCallback()
    {
        actor = 0;
        next_table = 0;
    }

    // Overrides whose bodies are still free functions at the slot addresses (func_00202270, func_00202240).
    virtual void on_notify(void* arg);

    virtual u32 animation_key();

    FieldAnimatedActor* actor;
    u16* next_table;
    float blend_time;
    u32 move_state;
};

/**
 * FieldActor that plays keyed animations through a motion list and walks with key tables, with vtable D_150EB0 in main
 * data. Its constructor sets FIELD_TYPE_ANIMATED.
 */
class FieldAnimatedActor : public FieldActor
{
public:
    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Start with no motion list and set FIELD_TYPE_ANIMATED. */
    FieldAnimatedActor();

    /** @brief Destroy the object. */
    virtual ~FieldAnimatedActor();

    /** @brief Advance the actor and its lists, then start the pending animation once its resource is loaded. */
    virtual void update();

    /**
     * @brief Mark the actor unloaded, keep its current animation node for the reload and delete its lists.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void unload(s32 value);

    /**
     * @brief Move the actor by a velocity for this frame.
     * @param velocity Requested velocity.
     * @param mode Movement mode; the player's input passes one.
     * @return The velocity actually applied.
     */
    virtual FieldVec4B move_by_velocity(const FieldVec4B& velocity, s32 mode);

    /**
     * @brief Update the movement state word; the base actor leaves it unchanged.
     * @param state Movement state word.
     */
    virtual void update_movement_state(s32* state);

    /**
     * @brief Load the actor resource through the base, then make sure the motion and command lists exist and bind the
     *        motion to 'POS'.
     * @param key Resource key, or -1.
     * @return One on success, zero when the base load fails.
     */
    virtual s32 load_resource(s32 key);

    /**
     * @brief Run the list handler, then make sure the motion and command lists exist and bind the motion to 'POS'.
     * @param other Other object.
     * @return One on success, zero when the list handler fails.
     */
    virtual s32 copy_from(void* other);

    /** @brief Reset actor state using its selected resource key. */
    virtual void play_idle_motion();

    /**
     * @brief Set the movement state.
     * @param value Movement state (MOVE_STATE_SCRIPTED hands the actor to its current animation).
     */
    virtual void set_move_state(u32 value);

    /**
     * @brief Look a key up in the actor's current key table.
     * @param key Key to find.
     * @param value Receives the entry's value.
     * @param unused Unused.
     * @param fallback Nonzero to use the table's first entry when the key is missing.
     * @return The table the entry leads to, or null when it is missing or leads back to the current table.
     */
    void* find_key(s32 key, u16* value, s32 unused, s32 fallback);

    /**
     * @brief Take the player off the edge: clear ACTOR_FLAG_ON_EDGE and ACTOR_FLAG_EDGE_CLIMBING, set bit 1 of the edge
     *        shape's flags and show the models again.
     */
    void leave_edge();

    /**
     * @brief Run the base start, then mark the actor started with its reload state cleared.
     * @return False when the base start fails.
     */
    bool start()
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
     * @brief Load the actor's next batch of up to four animations from the -2-terminated key table, then, once the table
     *        is done, start the kept animation node or the idle animation.
     * @return One once every animation is loaded, zero while some remain or when the actor has no motion list.
     */
    s32 load_next_animations();

    FieldMotionKeyCallback key_callback;
    u8 motion_options;
    u8 unk309[7];
    FieldMotionNode saved_motion;
    u32 root_entry;
    FieldUpdateList* idle_commands;
    void* key_table;
    u8 unk38c[4];
    FieldVec4B root_rotation;
    FieldMotionList* motion_list;
    float speed;
    float coast_speed;
    u32 motion_set;
    s32 shared_motion_set;
    u32 move_state;
    u16 saved_motion_flags;
    u8 next_load_index;
    u8 motions_pending : 1;
    u8 base_motions_loaded : 1;
    u8 uses_alternate_idle : 1;
    u8 unk3bb_3_7 : 5;
    u8 unk3bc[4];
};

/**
 * @brief Point a motion list at its animation target, loop it, and rebind the current node's channel.
 * @param motion Motion list to update.
 * @param target Animation target.
 */
static inline void bind_motion_target(FieldMotionList* motion, u32 target)
{
    motion->channel_key = target;
    motion->flags |= MOTION_FLAG_100;

    FieldMotionNode* node = motion->current;

    if (node && motion->channel_key)
    {
        if (node->animation && motion->channel_key)
        {
            node->channel = lib_animation_find_channel(node->animation, reinterpret_cast<const void*>(motion->channel_key), 10, 0);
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

// TODO: Guessed. The identity is copied into the result through a register, and the temporary still sits below every
// named local; binding it to a reference local or casting it gives one or the other, not both.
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
