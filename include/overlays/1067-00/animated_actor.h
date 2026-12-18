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

/** Partial circular-list node keyed by the word at offset 0x54. */
typedef struct FieldKeyedListNode54
{
    /**
     * @brief Find a node whose word at offset 0x54 matches the key, stopping on return to the list head.
     * @param key Value compared with the word at offset 0x54.
     * @return The first matching node, or null if none matches.
     */
    FieldKeyedListNode54* find_by_key(u32 key);

    u8 unk00[8];
    struct FieldKeyedListNode54* next;
    u8 unk0c[0x48];
    u32 unk54;
} FieldKeyedListNode54;

/** Partial receiver supplying three components of a packed resource key. */
typedef struct FieldPackedKeySource
{
    u32 func_00202240() const;

    /**
     * @brief Start the actor's keyed animation from an optional start time, then store the key's parts on the actor.
     * @param start Start time, or null for zero.
     */
    void on_notify(const float* start);

    u8 unk00[8];
    FieldAnimatedActor* unk08;
    u16* unk0c;
    float unk10;
    u32 unk14;
} FieldPackedKeySource;

/** Partial transform receiver with two aligned vectors. */
typedef struct FieldTransform
{
    /**
     * @brief Initialize two aligned vectors and clear related fields.
     */
    void init_vectors();

    u8 unk00[0x1A0];
    unsigned __int128 unk1a0;
    u8 unk1b0[0x10];
    unsigned __int128 unk1c0;
    u8 unk1d0[0x1D4];
    u32 unk3a4;
    u32 unk3a8;
} FieldTransform;

/** Partial state with two adjacent byte flags. */
typedef struct FieldState3BA
{
    /**
     * @brief Set the receiver flag after a successful helper call.
     * @return True if the helper succeeds.
     */
    bool func_00203930();

    u8 unk00[0x3BA];
    u8 unk3ba;
    u8 unk3bb_0 : 1;
    u8 unk3bb_1_7 : 7;
} FieldState3BA;

typedef unsigned __int128 FieldLocalQword;

/** Sentinel-terminated animation key families. */
extern const s16 D_301100[];

extern u8 D_3014A0[];

extern u8 D_3013A0[];

/** FieldCallback part with vtable D_150E90 in main data: adds one pure slot and a word. */
class FieldIdleCallback : public FieldCallback
{
public:
    FieldIdleCallback()
    {
        unk04 = 0;
    }

    /**
     * @brief Report the implementer's value.
     * @return A value whose meaning is not yet known.
     */
    virtual u32 func_002006E0() = 0;

    u32 unk04;
};

/** FieldIdleCallback part with vtable D_150E70 in main data: the actor's packed animation key. */
class FieldMotionKeyCallback : public FieldIdleCallback
{
public:
    /** @brief Start with no actor and no key word. */
    FieldMotionKeyCallback()
    {
        actor = 0;
        unk0c = 0;
    }

    // Overrides whose bodies are still free functions at the slot addresses (func_00202270, func_00202240).
    virtual void on_notify(void* arg);

    virtual u32 func_002006E0();

    FieldAnimatedActor* actor;
    u16* unk0c;
    float unk10;
    u32 unk14;
};

/**
 * Partial FieldActor with four more virtual slots, with vtable D_150EB0
 * in main data. Its constructor sets type bit 0x4 in unk78.
 */
class FieldAnimatedActor : public FieldActor
{
public:
    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Set type bit 0x4. */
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
     * @brief Store the word at offset 0x3B4.
     * @param value Word to store.
     */
    virtual void func_00200110(u32 value);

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
     * @brief Clear the actor's 0x200 and 0x200000 flags, mark its linked object and enable it.
     */
    void enable_linked_object();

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
    motion->unk8c = target;
    motion->unkb4 |= 0x100;

    FieldMotionNode* node = motion->unk7c;

    if (node && motion->unk8c)
    {
        if (node->unk14 && motion->unk8c)
        {
            node->unk28 = lib_animation_find_channel(node->unk14, reinterpret_cast<const void*>(motion->unk8c), 10, 0);
        }
        else
        {
            node->unk28 = 0;
        }
    }
}

/**
 * @brief Test bits of an actor's word at offset 0x204.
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
