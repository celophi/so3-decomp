#ifndef SO3_OVERLAYS_1067_00_EVENT_ACTOR_H
#define SO3_OVERLAYS_1067_00_EVENT_ACTOR_H

#include "types.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/keyed_animation.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/1067-00/named_actor.h"

#ifdef __cplusplus
class FieldClass1538D0;
class FieldClass1539D0;
struct FieldVec4A;
struct FieldVec4B;
struct ResidentCheckedRecord;
#else
typedef struct FieldClass1538D0 FieldClass1538D0;
typedef struct FieldClass1539D0 FieldClass1539D0;
typedef struct FieldVec4A FieldVec4A;
typedef struct FieldVec4B FieldVec4B;
typedef struct ResidentCheckedRecord ResidentCheckedRecord;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Set, clear and read a game flag, or add or remove items of a type.
 * @param object Script command receiver; unused.
 * @param first Flag number with bit 31 set, or item type.
 * @param second Signed change.
 * @return The flag's state, or the type's inventory count (-1 when an item can't be added).
 */
s32 func_00217320(FieldScriptObject151D40* object, u32 first, u32 second);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** Finish callback that sets its owner's state from the result, with vtable D_1539B0 in main data. */
class FieldClass1539B0 : public FieldClass1DD400
{
public:
    /**
     * @brief Set the owner's state to 8, 7 or 9 for result 0, 1 or 2.
     * @param arg Result code.
     */
    virtual void func_001DDB30(void* arg);

    FieldClass1539D0* owner;
};

/** One-shot finish callback that sets its owner's state to 5, then deletes itself, with vtable D_1539C0 in main data. */
class FieldClass1539C0 : public FieldClass1DD400
{
public:
    /**
     * @brief Set the owner's state to 5, then delete this callback.
     * @param arg Unused.
     */
    virtual void func_001DDB30(void* arg);

    FieldClass1539D0* owner;
};

/** Partial 0x600-byte named actor with vtable D_1539D0 in main data; func_001FE3A0 builds it. */
class FieldClass1539D0 : public FieldClass153400
{
public:
    /** @brief Start with the finish callback bound to this actor and no attachment. */
    FieldClass1539D0()
    {
        unk5f5_0 = 0;
        unk5f5_1 = 0;
        unk4b6_0 = 1;
        unk5f5_2 = 0;
        unk5f5_3 = 0;
        unk5ec = 0;
        unk5c4 = 0;
        unk5e0 = 0;
        unk5e4 = 0;
        unk5f0 = -1;
        finish.owner = this;
        unk78 |= 0x200;
        unk204 |= 0x4000000;
    }

    virtual ~FieldClass1539D0();

    /** @brief Run the event's states: open the entry, show its messages, play the player's motion and let the field go. */
    virtual void update();

    /** @brief Run the base update, then take the attached object's draw bytes. */
    virtual void func_00204210();

    /**
     * @brief Run the base handler, then find the named entry and take its orientation.
     * @param key Passed to the base handler.
     * @return One when the base handler and the lookup succeed, otherwise zero.
     */
    virtual s32 func_00204A10(s32 key);

    /**
     * @brief Run the base reset, then drop the named entry and clear state bit 1.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void func_00204E40(s32 value);

    /**
     * @brief Run the base handler, then rebind the scene and find the named entry.
     * @param other Passed to the base handler.
     * @return One when the base handler and the lookup succeed, otherwise zero.
     */
    virtual s32 func_00204480(void* other);

    /**
     * @brief Test whether the actor can be used.
     * @return True when the base test passes, the actor has a model and attachment, and the named entry exists.
     */
    virtual bool func_00204420();

    /**
     * @brief Run the grandparent handler, then reload the actor resource.
     * @return Zero when the grandparent handler fails, otherwise one.
     */
    virtual s32 func_00205140();

    /**
     * @brief Run the base handler.
     * @param enable Passed to the base handler.
     * @param update Passed to the base handler.
     */
    virtual void func_00204370(u8 enable, s32 update);

    /**
     * @brief Take an optional position, then reset the saved position and the two motion vectors.
     * @param value New position, or null to keep the current one.
     */
    virtual void func_00205710(const FieldVec4A* value);

    /**
     * @brief Allocate the resource channel.
     * @return Always one.
     */
    virtual s32 func_0020BF00();

    /** @brief Create the channel, then bind its resource and scene. */
    virtual void func_0020BE50();

    /**
     * @brief Run the grandparent handler, then save the position and direction once.
     * @param arg0 Passed to the base handler.
     * @param arg1 Passed to the base handler.
     * @param arg2 Passed to the base handler.
     * @param value Passed to the base handler.
     */
    virtual void func_002485B0(void* arg0, void* arg1, void* arg2, float value);

    /**
     * @brief Unless bit 4 at offset 0x4B5 is set, start a grid effect for a strong enough hit.
     * @param position Hit position.
     * @param vector Hit vector.
     */
    virtual void func_0023D390(const FieldVec4A* position, const FieldVec4A* vector);

    /**
     * @brief Test the actor's event flag.
     * @return True when flag 0x10 is set or the event flag at offset 0x5B8 is set.
     */
    bool func_00257060();

    /** @brief Once the event flag is set, turn the named entry from its saved orientation. */
    void func_00257230();

    FieldClass1539B0 finish;
    u32 unk5a8;
    u32 unk5ac;
    u32 unk5b0;
    s32 unk5b4;
    s32 unk5b8;
    float unk5bc;
    float unk5c0;
    LibOrientedTransform* unk5c4;
    u8 unk5c8[8];
    FieldVec4B unk5d0;
    class FieldClass1538D0* unk5e0;
    class FieldClass1537F0* unk5e4;
    float unk5e8;
    s32 unk5ec;
    s32 unk5f0;
    u8 state;
    u8 unk5f5_0 : 1;
    u8 unk5f5_1 : 1;
    u8 unk5f5_2 : 1;
    u8 unk5f5_3 : 1;
    u8 unk5f5_4_7 : 4;
    u8 unk5f6[0xA];
};
#endif

/**
 * @brief Set the value and callback the player reports when its animation finishes.
 * @param player Animation player.
 * @param callback Object to notify.
 * @param value Value to report.
 */
static inline void field_set_finish(FieldClass1502E0* player, FieldClass1DD400* callback, s32 value)
{
    player->unk94 = value;
    player->unk88 = callback;
}

/**
 * @brief Store a new Fol amount, limited to 0 through 99999999, when the record checksum is valid, and reseal it.
 * @param record Checked resident record.
 * @param value Fol to store.
 */
static inline void set_checked_fol(ResidentCheckedRecord* record, s32 value)
{
    u16 checksum = record->checksum;

    if (checksum == lib_compute_checksum(record->checksum_seed, record->unk26, (u8*)&record->checksum - record->unk26))
    {
        value += 40597;
        value = clamp(value, 40597, 100040596);
        value -= 40597;
        record->encoded_fol = value ^ 0x7CE3C7F7;
        record->checksum_seed = resident_next_random_word();
        record->checksum = lib_compute_checksum(record->checksum_seed, record->unk26, (u8*)&record->checksum - record->unk26);
    }
}

#endif
