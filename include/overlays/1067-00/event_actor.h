#ifndef SO3_OVERLAYS_1067_00_EVENT_ACTOR_H
#define SO3_OVERLAYS_1067_00_EVENT_ACTOR_H

#include "types.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/keyed_animation.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/1067-00/named_actor.h"

class FieldRisingMessageWindow;
class FieldEventActor;
struct FieldVec4A;
struct FieldVec4B;
struct ResidentCheckedRecord;

/** Finish callback that sets its owner's state from the result, with vtable D_1539B0 in main data. */
class FieldResultStateCallback : public FieldCallback
{
public:
    /**
     * @brief Set the owner's state to 8, 7 or 9 for result 0, 1 or 2.
     * @param arg Result code.
     */
    virtual void on_notify(void* arg);

    FieldEventActor* owner;
};

/** One-shot finish callback that sets its owner's state to 5, then deletes itself, with vtable D_1539C0 in main data. */
class FieldOneShotFinishCallback : public FieldCallback
{
public:
    /**
     * @brief Set the owner's state to 5, then delete this callback.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

    FieldEventActor* owner;
};

/** Partial 0x600-byte named actor with vtable D_1539D0 in main data; func_001FE3A0 builds it. */
class FieldEventActor : public FieldNamedActor
{
public:
    /** @brief Start with the finish callback bound to this actor and no attachment. */
    FieldEventActor()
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
        type_flags |= 0x200;
        actor_flags |= 0x4000000;
    }

    virtual ~FieldEventActor();

    /** @brief Run the event's states: open the entry, show its messages, play the player's motion and let the field go. */
    virtual void update();

    /** @brief Run the base update, then take the attached object's draw bytes. */
    virtual void restore_visibility();

    /**
     * @brief Run the base handler, then find the named entry and take its orientation.
     * @param key Passed to the base handler.
     * @return One when the base handler and the lookup succeed, otherwise zero.
     */
    virtual s32 load_resource(s32 key);

    /**
     * @brief Run the base reset, then drop the named entry and clear state bit 1.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void unload(s32 value);

    /**
     * @brief Run the base handler, then rebind the scene and find the named entry.
     * @param other Passed to the base handler.
     * @return One when the base handler and the lookup succeed, otherwise zero.
     */
    virtual s32 copy_from(void* other);

    /**
     * @brief Test whether the actor can be used.
     * @return True when the base test passes, the actor has a model and attachment, and the named entry exists.
     */
    virtual bool is_active();

    /**
     * @brief Run the grandparent handler, then reload the actor resource.
     * @return Zero when the grandparent handler fails, otherwise one.
     */
    virtual s32 reload();

    /**
     * @brief Run the base handler.
     * @param enable Passed to the base handler.
     * @param update Passed to the base handler.
     */
    virtual void set_visible(u8 enable, s32 update);

    /**
     * @brief Take an optional position, then reset the saved position and the two motion vectors.
     * @param value New position, or null to keep the current one.
     */
    virtual void set_position(const FieldVec4A* value);

    /**
     * @brief Allocate the resource channel.
     * @return Always one.
     */
    virtual s32 allocate_shape_channel();

    /** @brief Create the channel, then bind its resource and scene. */
    virtual void bind_shape_channel();

    /**
     * @brief Run the grandparent handler, then save the position and direction once.
     * @param arg0 Passed to the base handler.
     * @param arg1 Passed to the base handler.
     * @param arg2 Passed to the base handler.
     * @param value Passed to the base handler.
     */
    virtual void bind_source(void* arg0, void* arg1, void* arg2, float value);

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
    bool is_event_flag_set();

    /** @brief Once the event flag is set, turn the named entry from its saved orientation. */
    void turn_named_entry();

    /**
     * @brief Finish the actor's event: hold the field, start its countdown and sound, then pay out its Fol reward or run
     * its reward script, and set its event flag.
     * @param short_wait Nonzero waits 20 ticks before finishing.
     */
    void finish_event(u8 short_wait);

    FieldResultStateCallback finish;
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
    class FieldRisingMessageWindow* unk5e0;
    class FieldNotifyingMessageWindow* unk5e4;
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

/**
 * @brief Set the value and callback the player reports when its animation finishes.
 * @param player Animation player.
 * @param callback Object to notify.
 * @param value Value to report.
 */
static inline void field_set_finish(FieldMotionList* player, FieldCallback* callback, s32 value)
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
