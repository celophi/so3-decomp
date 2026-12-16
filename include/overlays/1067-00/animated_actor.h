#ifndef SO3_OVERLAYS_1067_00_ANIMATED_ACTOR_H
#define SO3_OVERLAYS_1067_00_ANIMATED_ACTOR_H

#include "types.h"
#include "overlays/1067-00/actor_base.h"
#include "overlays/1067-00/keyed_animation.h"

#ifdef __cplusplus
class FieldClass150EB0;
struct FieldNested634;
struct FieldOuter870;
struct FieldSlot;
struct FieldState570;
struct FieldState704;
struct FieldState794;
struct FieldState79C;
struct FieldVec4A;
struct FieldVec4B;
#else
typedef struct FieldClass150EB0 FieldClass150EB0;
typedef struct FieldNested634 FieldNested634;
typedef struct FieldOuter870 FieldOuter870;
typedef struct FieldSlot FieldSlot;
typedef struct FieldState570 FieldState570;
typedef struct FieldState704 FieldState704;
typedef struct FieldState794 FieldState794;
typedef struct FieldState79C FieldState79C;
typedef struct FieldVec4A FieldVec4A;
typedef struct FieldVec4B FieldVec4B;
#endif

/** Partial circular-list node keyed by the word at offset 0x54. */
typedef struct FieldKeyedListNode54
{
    u8 unk00[8];
    struct FieldKeyedListNode54* next;
    u8 unk0c[0x48];
    u32 unk54;
} FieldKeyedListNode54;

/** Partial receiver supplying three components of a packed resource key. */
typedef struct FieldPackedKeySource
{
    u8 unk00[8];
    FieldClass150EB0* unk08;
    u16* unk0c;
    float unk10;
    u32 unk14;
} FieldPackedKeySource;

/** Partial transform receiver with two aligned vectors. */
typedef struct FieldTransform
{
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
    u8 unk00[0x3BA];
    u8 unk3ba;
    u8 unk3bb_0 : 1;
    u8 unk3bb_1_7 : 7;
} FieldState3BA;

typedef unsigned __int128 FieldLocalQword;

#ifdef __cplusplus
extern "C" {
#endif

/** Sentinel-terminated animation key families. */
extern const s16 D_301100[];

/**
 * @brief Find a node whose word at offset 0x54 matches the key, stopping on return to the list head.
 * @param list Head of a circular list; its links are assumed nonnull.
 * @param key Value compared with the word at offset 0x54.
 * @return The first matching node, or null if none matches.
 */
FieldKeyedListNode54* func_001E8490(FieldKeyedListNode54* list, u32 key);

/**
 * @brief Combine the receiver and owner components into a packed resource key.
 * @param object Receiver supplying the key components.
 * @return The combined packed key.
 */
u32 func_00202240(const FieldPackedKeySource* object);

/**
 * @brief Initialize two aligned vectors and clear related fields.
 * @param obj Transform receiver.
 */
void func_00202BF0(FieldTransform* obj);

/**
 * @brief Set the receiver flag after a successful helper call.
 * @param obj Receiver to update.
 * @return True if the helper succeeds.
 */
bool func_00203930(FieldState3BA* obj);
#ifdef __cplusplus
}
#endif

extern u8 D_3014A0[];

extern u8 D_3013A0[];
#ifdef __cplusplus

/** FieldClass1DD400 part with vtable D_150E90 in main data: adds one pure slot and a word. */
class FieldClass150E90 : public FieldClass1DD400
{
public:
    FieldClass150E90()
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

/** FieldClass150E90 part with vtable D_150E70 in main data: the actor's packed animation key. */
class FieldClass150E70 : public FieldClass150E90
{
public:
    /** @brief Start with no actor and no key word. */
    FieldClass150E70()
    {
        actor = 0;
        unk0c = 0;
    }

    // Overrides whose bodies are still free functions at the slot addresses (func_00202270, func_00202240).
    virtual void func_001DDB30(void* arg);

    virtual u32 func_002006E0();

    FieldClass150EB0* actor;
    u16* unk0c;
    float unk10;
    u32 unk14;
};

/**
 * Partial FieldClass152430 with four more virtual slots, with vtable D_150EB0
 * in main data. Its constructor sets type bit 0x4 in unk78.
 */
class FieldClass150EB0 : public FieldClass152430
{
public:
    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Set type bit 0x4. */
    FieldClass150EB0();

    /** @brief Destroy the object. */
    virtual ~FieldClass150EB0();

    /** @brief Advance the actor and its lists, then start the pending animation once its resource is loaded. */
    virtual void update();

    /**
     * @brief Mark the actor unloaded, keep its current animation node for the reload and delete its lists.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void func_00204E40(s32 value);

    /**
     * @brief Move the actor by a velocity for this frame.
     * @param velocity Requested velocity.
     * @param mode Movement mode; the player's input passes one.
     * @return The velocity actually applied.
     */
    virtual FieldVec4B func_00202CF0(const FieldVec4B& velocity, s32 mode);

    /**
     * @brief Update the movement state word; the base actor leaves it unchanged.
     * @param state Movement state word.
     */
    virtual void func_00203500(s32* state);

    /**
     * @brief Load the actor resource through the base, then make sure the motion and command lists exist and bind the
     *        motion to 'POS'.
     * @param key Resource key, or -1.
     * @return One on success, zero when the base load fails.
     */
    virtual s32 func_00204A10(s32 key);

    /**
     * @brief Run the list handler, then make sure the motion and command lists exist and bind the motion to 'POS'.
     * @param other Other object.
     * @return One on success, zero when the list handler fails.
     */
    virtual s32 func_00204480(void* other);

    /** @brief Reset actor state using its selected resource key. */
    virtual void func_00202580();

    /**
     * @brief Store the word at offset 0x3B4.
     * @param value Word to store.
     */
    virtual void func_00200110(u32 value);

    /**
     * @brief Run the base start, then mark the actor started with its reload state cleared.
     * @return False when the base start fails.
     */
    bool start()
    {
        if (!FieldClass152430::func_00205140())
        {
            return false;
        }

        unk3bb_0 = 1;
        unk3ba = 0;
        return true;
    }

    FieldClass150E70 unk2f0;
    u8 unk308;
    u8 unk309[7];
    FieldClass150280 unk310;
    u32 unk380;
    FieldClass1502A0* unk384;
    void* unk388;
    u8 unk38c[4];
    FieldVec4B unk390;
    FieldClass1502E0* unk3a0;
    float unk3a4;
    float unk3a8;
    u32 unk3ac;
    s32 unk3b0;
    u32 unk3b4;
    u16 unk3b8;
    u8 unk3ba;
    u8 unk3bb_0 : 1;
    u8 unk3bb_1 : 1;
    u8 unk3bb_2 : 1;
    u8 unk3bb_3_7 : 5;
    u8 unk3bc[4];
};
#endif

/**
 * @brief Point a motion list at its animation target, loop it, and rebind the current node's channel.
 * @param motion Motion list to update.
 * @param target Animation target.
 */
static inline void bind_motion_target(FieldClass1502E0* motion, u32 target)
{
    motion->unk8c = target;
    motion->unkb4 |= 0x100;

    FieldClass150280* node = motion->unk7c;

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
static inline u8 actor_flags_set(FieldClass150EB0* actor, u32 mask)
{
    return (actor->unk204 & mask) ? 1 : 0;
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
