#ifndef SO3_OVERLAYS_1067_00_IDLE_COMMAND_LIST_H
#define SO3_OVERLAYS_1067_00_IDLE_COMMAND_LIST_H

#include "types.h"
#include "overlays/1067-00/animated_actor.h"

class FieldIdleCommandList;

/** Partial class derived from FieldCommandNode, with vtable D_150420 in main data. */
class FieldClass150420 : public FieldCommandNode
{
public:
    /** @brief Set the command word to 0x20000. */
    FieldClass150420()
    {
        unk18 = 0x20000;
    }

    virtual ~FieldClass150420()
    {
    }
};

/** Command node that starts an animation on the list owner's actor, with vtable D_150D30 in main data. */
class FieldStartAnimationCommand : public FieldClass150420
{
public:
    /**
     * @brief Store the animation key and its playback settings.
     * @param key Animation key; a low half of 0xFFFF takes the actor's own key.
     * @param mode Playback mode; -2 plays without flag 4.
     * @param speed Playback speed.
     * @param start Start frame, or the negated end frame to play from zero.
     * @param blend Blend value passed to the player.
     * @param end End frame.
     * @param value Word stored in the list at offset 4.
     */
    FieldStartAnimationCommand(u32 key, s32 mode, float speed, float start, float blend, float end, u32 value)
    {
        unk18 = 0x20001;
        unk24 = mode;
        unk1c = key;
        unk28 = speed;
        unk2c = start;
        unk30 = blend;
        unk34 = end;
        unk20 = value;
    }

    // TODO: func_0028A970 shifts the motion number at the key's store, after the mode, which only building the key
    // inside the constructor gives; I guessed this overload's shape.
    /**
     * @brief Store an animation key built from a motion number and its owner's key, and its playback settings.
     * @param motion Motion number, stored in the key's high half.
     * @param owner Owner's key, stored in the key's low half.
     * @param mode Playback mode; -2 plays without flag 4.
     * @param speed Playback speed.
     * @param start Start frame, or the negated end frame to play from zero.
     * @param blend Blend value passed to the player.
     * @param end End frame.
     * @param value Word stored in the list at offset 4.
     */
    FieldStartAnimationCommand(s32 motion, u32 owner, s32 mode, float speed, float start, float blend, float end, u32 value)
    {
        unk18 = 0x20001;
        unk24 = mode;
        unk1c = (motion << 16) | owner;
        unk28 = speed;
        unk2c = start;
        unk30 = blend;
        unk34 = end;
        unk20 = value;
    }

    virtual ~FieldStartAnimationCommand();

    /**
     * @brief Start the animation once the actor's current one has no callback.
     * @return Zero while the actor is busy, otherwise one.
     */
    virtual s32 execute();

    u32 unk1c;
    u32 unk20;
    s32 unk24;
    float unk28;
    float unk2c;
    float unk30;
    float unk34;
};

/** Partial command list with vtable D_150D50 in main data and a FieldIdleCallback part at offset 0x7C. */
class FieldIdleCommandList : public FieldCommandList, public FieldIdleCallback
{
public:
    /** @brief Clear the flags and the halfword at offset 0x8C. */
    FieldIdleCommandList()
    {
        unk8e_0 = 0;
        unk8e_3 = 0;
        unk8e_1 = 0;
        unk8e_2 = 0;
        unk8e_4 = 0;
        unk8e_5 = 0;
        unk8c = 0;
    }

    /** @brief Delete the listed objects and destroy the command list. */
    virtual ~FieldIdleCommandList();

    /** @brief Run the queued commands. */
    virtual void update_nodes();

    /**
     * @brief Test whether nodes remain.
     * @return One when the list holds nodes.
     */
    virtual s32 is_finished();

    /**
     * @brief Refresh the state, then run the queued commands.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

    /**
     * @brief Read the word at offset 0x88.
     * @return The stored word.
     */
    virtual u32 func_002006E0();

    /**
     * @brief Restart the actor's idle animation.
     */
    void restart_idle_animation();

    /**
     * @brief Apply the command list's pending state to its actor.
     */
    void apply_pending_state();

    FieldAnimatedActor* unk84;
    u32 unk88;
    s16 unk8c;
    u8 unk8e_0 : 1;
    u8 unk8e_1 : 1;
    u8 unk8e_2 : 1;
    u8 unk8e_3 : 1;
    u8 unk8e_4 : 1;
    u8 unk8e_5 : 1;
    u8 unk8e_6_7 : 2;
};

#endif
