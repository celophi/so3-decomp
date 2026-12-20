#ifndef SO3_OVERLAYS_1067_00_EVENT_ACTOR_H
#define SO3_OVERLAYS_1067_00_EVENT_ACTOR_H

#include "types.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/keyed_animation.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/1067-00/named_actor.h"

class FieldRisingMessageWindow;
class FieldTreasureChest;
struct FieldVec4A;
struct FieldVec4B;
struct ResidentCheckedRecord;

/** Callback the chest's message windows report to when they close, with vtable D_1539B0 in main data. */
class FieldChestMessageCallback : public FieldCallback
{
public:
    /**
     * @brief Move the chest on: check the reward after its message, finish when the message was cut short, or close
     *        the lid after the notice.
     * @param arg 0 for a message that closed normally, 1 for one cut short, 2 for the notice window.
     */
    virtual void on_notify(void* arg);

    FieldTreasureChest* owner;
};

/** One-shot callback the player's chest-opening motion reports to, with vtable D_1539C0 in main data. */
class FieldChestMotionCallback : public FieldCallback
{
public:
    /**
     * @brief Tell the chest the player's motion is done, then delete this callback.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

    FieldTreasureChest* owner;
};

/**
 * Treasure chest, with vtable D_1539D0 in main data; the script command add_treasure_chest places it. Opening it lifts the
 * scene entry "COVER", shows its message, then gives its Fol or runs its reward command and sets its opened flag.
 */
class FieldTreasureChest : public FieldNamedActor
{
public:
    /** @brief Start closed, with player collisions off and the message callback bound to this chest. */
    FieldTreasureChest()
    {
        opening = 0;
        lid_shown_open = 0;
        ignore_player = 1;
        script_started = 0;
        player_animates = 0;
        reward_result = 0;
        lid = 0;
        message_window = 0;
        notice_window = 0;
        notice_slot = -1;
        finish.owner = this;
        type_flags |= FIELD_TYPE_TREASURE_CHEST;
        actor_flags |= 0x4000000;
    }

    virtual ~FieldTreasureChest();

    /** @brief Run the opening: lift the lid, show the messages, play the player's motion and let the field go. */
    virtual void update();

    /** @brief Restore the base visibility, bind the shape channel's source again and keep the shape root's draw bytes. */
    virtual void restore_visibility();

    /**
     * @brief Run the base handler, then find the lid and take its closed orientation.
     * @param key Passed to the base handler.
     * @return One when the base handler and the lookup succeed, otherwise zero.
     */
    virtual s32 load_resource(s32 key);

    /**
     * @brief Run the base handler, then drop the lid and forget that it was shown open.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void unload(s32 value);

    /**
     * @brief Run the base handler, then rebind the scene and find the lid.
     * @param other Passed to the base handler.
     * @return One when the base handler and the lookup succeed, otherwise zero.
     */
    virtual s32 copy_from(void* other);

    /**
     * @brief Test whether the actor can be used.
     * @return True when the base test passes, the chest has a model and shape root, and the lid exists.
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
     * @brief Unless in water, start a grid effect for a strong enough hit.
     * @param position Hit position.
     * @param vector Hit vector.
     */
    virtual void on_impact(const FieldVec4A* position, const FieldVec4A* vector);

    /**
     * @brief Test whether the chest has been opened.
     * @return True when the chest is flagged as opened or its opened event flag is set.
     */
    bool is_opened();

    /** @brief Once the chest has been opened, show its lid open. */
    void show_lid_open();

    /**
     * @brief Open the chest: hold the field, start its countdown and sound, then pay out its Fol or run its reward
     * command, and set its opened flag.
     * @param player_opens Nonzero when the player plays the opening motion; the lid then waits 20 ticks.
     */
    void open_chest(u8 player_opens);

    FieldChestMessageCallback finish;
    u32 reward;
    u32 chest_flags;
    u32 script_argument;
    s32 message_key;
    s32 opened_flag;
    float lid_progress;
    float release_timer;
    LibOrientedTransform* lid;
    u8 unk5c8[8];
    FieldVec4B lid_closed_orientation;
    class FieldRisingMessageWindow* message_window;
    class FieldNotifyingMessageWindow* notice_window;
    float open_timer;
    s32 reward_result;
    s32 notice_slot;
    u8 state;
    u8 opening : 1;
    u8 lid_shown_open : 1;
    u8 script_started : 1;
    u8 player_animates : 1;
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
    player->loop_count = value;
    player->callback = callback;
}

/**
 * @brief Store a new Fol amount, limited to 0 through 99999999, when the record checksum is valid, and reseal it.
 * @param record Checked resident record.
 * @param value Fol to store.
 */
static inline void set_checked_fol(ResidentCheckedRecord* record, s32 value)
{
    u16 checksum = record->checksum;

    if (checksum == lib_compute_checksum(record->checksum_seed, record->checksummed, (u8*)&record->checksum - record->checksummed))
    {
        value = clamp_biased(value, 99999999);
        record->encoded_fol = value ^ LIB_RECORD_XOR_WORD;
        record->checksum_seed = resident_next_random_word();
        record->checksum = lib_compute_checksum(record->checksum_seed, record->checksummed, (u8*)&record->checksum - record->checksummed);
    }
}

#endif
