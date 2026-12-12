#ifndef SO3_OVERLAYS_1067_00_TEXT_0022B490_H
#define SO3_OVERLAYS_1067_00_TEXT_0022B490_H

#include "types.h"
#ifdef __cplusplus
#include "overlays/1067-00/text_001E6C50.h"
#include "overlays/1067-00/text_001ED7E0.h"
#include "overlays/1067-00/field_class_155780.h"
#include "sdk/main/libc_guess_0013A4C0.h"

/** Sound object with vtable D_155690. */
class FieldClass155690 : public FieldClass155750
{
public:
    /** @brief Clear the object at offset 0x50 and the state bits, and set flag bit 1. */
    FieldClass155690()
    {
        unk50 = 0;
        unk69_0 = 0;
        unk69_1 = 0;
        unk1c |= 2;
    }

    virtual ~FieldClass155690();

    /** @brief Update the object's sound. */
    virtual void update();

    /** @brief Clear state bit 3 and the bit at offset 0x69, and set the handle to -3. */
    virtual void func_slot24();

    char unk58[0x10];
    u8 unk68;
    u8 unk69_0 : 1;
    u8 unk69_1 : 1;
    u8 unk69_2_7 : 6;
    u8 unk6a[2];
};

/** FieldClass155690 variant with vtable D_1526E0, allocated from the Lib heap. */
class FieldClass1526E0 : public FieldClass155690
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Set state bit 5. */
    FieldClass1526E0()
    {
        unk4c_5 = 1;
    }

    virtual ~FieldClass1526E0();

    u8 unk6c[4];
};

/** FieldClass152740 variant with vtable D_152710. */
class FieldClass152710 : public FieldClass152740
{
public:
    /** @brief Set flag bit 3. */
    FieldClass152710()
    {
        unk1c |= 8;
    }

    virtual ~FieldClass152710();

    u32 unk270;
    u8 unk274[0xC];
};

/** Timed pad vibration with an optional ramp of the large motor level; vtable D_1526A0. */
class FieldClass1526A0 : public FieldClass1507A0
{
public:
    /** @brief Use list key 4 and clear the motor levels and timers. */
    FieldClass1526A0()
    {
        unk18 = 4;
        reset();
    }

    virtual ~FieldClass1526A0();

    /** @brief Detach the effect and add it to the resident release queue. */
    virtual void func_001DD7B0();

    /** @brief Advance the timers and send the current motor levels to the pad. */
    virtual void update();

    /**
     * @brief Start the vibration.
     * @param small_motor Small motor setting.
     * @param large_motor Large motor level to reach.
     * @param duration Time before the effect ends.
     * @param ramp_duration Time to reach the large motor level, or zero to set it at once.
     */
    void start(u8 small_motor, u8 large_motor, float duration, float ramp_duration);

    /** @brief Clear the motor levels and timers. */
    void reset();

    u8 small_motor;
    u8 large_motor;
    u8 large_motor_start;
    u8 unk1f;
    float duration;
    float elapsed;
    float ramp_duration;
    float ramp_elapsed;
};

/** Command retaining a byte setting, a float and the current context mode. */
class FieldClass152C90 : public FieldClass150440
{
public:
    /**
     * @brief Initialize the actor setting command.
     * @param setting Byte setting to apply.
     * @param value Scalar passed to the actor.
     */
    FieldClass152C90(u8 setting, float value);

    virtual ~FieldClass152C90();

    /**
     * @brief Apply the actor setting when ready.
     * @return One on completion, zero while waiting.
     */
    virtual s32 execute();

    u8 unk1c;
    u8 unk1d[3];
    float unk20;
    u8 unk24_0 : 1;
    u8 unk24_1_7 : 7;
};

/** Queued command copying a 16-byte resource key and one enable bit. */
class FieldClass1526C0 : public FieldClass150440
{
public:
    /**
     * @brief Copy the resource key and initialize the setting.
     * @param enable Setting to apply.
     * @param words Resource key bytes.
     */
    FieldClass1526C0(bool enable, const u32* words)
    {
        unk18 = 0x100EC;
        unk2d_0 = enable;
        memcpy_guess(unk1c, words, sizeof(unk1c));
        unk2c = 0;
    }

    virtual ~FieldClass1526C0();

    /**
     * @brief Apply the resource setting.
     * @return Whether the command completed.
     */
    virtual s32 execute();

    u8 unk1c[16];
    u8 unk2c;
    u8 unk2d_0 : 1;
    u8 unk2d_1_7 : 7;
};

/** Queued command storing a word for the selected target. */
class FieldClass152770 : public FieldClass150440
{
public:
    /**
     * @brief Store the target word.
     * @param value Word to apply.
     */
    FieldClass152770(u32 value)
    {
        unk18 = 0x100E1;
        unk1c = value;
    }

    virtual ~FieldClass152770();

    /**
     * @brief Apply the stored word.
     * @return Always one.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Queued command storing a float for the selected target. */
class FieldClass152790 : public FieldClass150440
{
public:
    /**
     * @brief Store the target float.
     * @param value Float to apply.
     */
    FieldClass152790(float value)
    {
        unk18 = 0x100E0;
        unk1c = value;
    }

    virtual ~FieldClass152790();

    /**
     * @brief Apply the stored float.
     * @return Always one.
     */
    virtual s32 execute();

    float unk1c;
};

#endif

struct FieldCallback22BEC0;
struct FieldCallback22B8F0;
struct FieldCallback22BC30;
struct FieldCallback22BC90;
struct FieldCallback22BCE0;
struct FieldCallback22BDD0;
struct FieldCallback22BDF0;
struct FieldCallback22C9E0;
struct FieldCallback22CA10;
struct FieldCallback22C7D0;
struct FieldCallback22C860;
struct FieldFlagCallback22D110;
struct FieldCallback22D150;
struct FieldCallback22D180;
struct FieldCallback22D680;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Forward the callback word to the attached entry selector.
 * @param object Callback receiver.
 * @return Always 1.
 */
s32 func_0022B990(struct FieldCallback22B8F0* object);

/**
 * @brief Create the object attached to the callback target.
 * @param object Callback receiver.
 * @return Always 1.
 */
s32 func_0022BE10(struct FieldCallback22B8F0* object);

/**
 * @brief Forward the callback word to the attached selector.
 * @param object Callback receiver.
 * @return Always 1.
 */
s32 func_0022BC30(struct FieldCallback22BC30* object);

/**
 * @brief Copy the callback value into an attached node and update its child if below the limit.
 * @param object Callback receiver.
 * @return Always 1.
 */
s32 func_0022BC90(struct FieldCallback22BC90* object);

/**
 * @brief Forward five callback floats when an attached node exists.
 * @param object Callback receiver.
 * @return Always 1.
 */
s32 func_0022BCE0(struct FieldCallback22BCE0* object);

/**
 * @brief Apply the callback values to the selected resident entry.
 * @param object Callback receiver.
 * @return Always 1.
 */
s32 func_0022BEC0(struct FieldCallback22BEC0* object);

/**
 * @brief Apply a callback word to the selected resident entry.
 * @param object Callback receiver.
 * @return Always 1.
 */
s32 func_0022BF00(struct FieldCallback22BEC0* object);

/**
 * @brief Store the callback value at target offset 0x580.
 * @param object Callback receiver.
 * @return Always 1.
 */
s32 func_0022BDD0(struct FieldCallback22BDD0* object);

/**
 * @brief Store the callback value at target offset 0x57C.
 * @param object Callback receiver.
 * @return Always 1.
 */
s32 func_0022BDF0(struct FieldCallback22BDF0* object);

/**
 * @brief Forward the callback float and duration to the attached state.
 * @param object Callback receiver.
 * @return Always 1.
 */
s32 func_0022C860(struct FieldCallback22C860* object);

/**
 * @brief Apply the selected field state, or set a fallback value when it fails.
 * @param object Callback receiver.
 * @return 1 on success; otherwise 0.
 */
s32 func_0022C7D0(struct FieldCallback22C7D0* object);

/**
 * @brief Set the handle value when target flag 0x100 is set.
 * @param object Callback receiver.
 * @return Zero when set; otherwise 1.
 */
s32 func_0022D110(struct FieldFlagCallback22D110* object);

/**
 * @brief Set the handle value when target flag 0x400 is set.
 * @param object Callback receiver.
 * @return Zero when set; otherwise 1.
 */
s32 func_0022CF90(struct FieldFlagCallback22D110* object);

/**
 * @brief Forward three callback floats to the attached target.
 * @param object Callback receiver.
 * @return Always 1.
 */
s32 func_0022D150(struct FieldCallback22D150* object);

/**
 * @brief Copy a callback byte to an attached child, or set the handle fallback value.
 * @param object Callback receiver.
 * @return 1 when the child exists; otherwise 0.
 */
s32 func_0022D680(struct FieldCallback22D680* object);

/**
 * @brief Forward packed callback options and three floats to an attached node.
 * @param object Callback receiver.
 * @return Always 1.
 */
s32 func_0022CA10(struct FieldCallback22CA10* object);

/**
 * @brief Apply a field-context entry using the callback word.
 * @param object Callback receiver.
 * @return Always 1.
 */
s32 func_0022D180(struct FieldCallback22D180* object);

/**
 * @brief Check the selected field-context entry and set a fallback float if active.
 * @param object Callback receiver.
 * @return Zero when active; otherwise 1.
 */
s32 func_0022D1C0(struct FieldCallback22D180* object);

/**
 * @brief Apply a field-context entry using the callback word in an alternate mode.
 * @param object Callback receiver.
 * @return Always 1.
 */
s32 func_0022D230(struct FieldCallback22D180* object);

/**
 * @brief Store a selected target value, using its current value for -1.
 * @param object Callback receiver.
 * @return Always 1.
 */
s32 func_0022C9E0(struct FieldCallback22C9E0* object);

#ifdef __cplusplus
}
/** Partial FieldClass150440 command with vtable D_1527B0 in main data. */
class FieldClass1527B0 : public FieldClass150440
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass1527B0(u32 value)
    {
        unk18 = 0x100D5;
        unk1c = value;
    }

    virtual ~FieldClass1527B0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Partial FieldClass150440 command with vtable D_1527D0 in main data. */
class FieldClass1527D0 : public FieldClass150440
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass1527D0(u32 value)
    {
        unk18 = 0x100CE;
        unk1c = value;
    }

    virtual ~FieldClass1527D0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Queued command handing an object to the actor's update list once the list exists. */
class FieldClass1527F0 : public FieldClass150440
{
public:
    /**
     * @brief Hold an object to append to the actor's update list.
     * @param object Object the command appends.
     */
    FieldClass1527F0(FieldListObject* object)
    {
        unk18 = 0x10024;
        this->object = object;
        appended = 0;
    }

    /** @brief Delete the object unless the list took it. */
    virtual ~FieldClass1527F0();

    /**
     * @brief Append the object to the actor's update list.
     * @return One once appended, zero while the actor has no list.
     */
    virtual s32 execute();

    FieldListObject* object;
    u8 appended : 1;
    u8 unk20_1_7 : 7;
};

/** Queued command storing four packed bytes into the actor's sub-objects, selected by a mask. */
class FieldClass152810 : public FieldClass150440
{
public:
    /**
     * @brief Store the packed bytes and the mask that selects them.
     * @param value Four packed bytes, lowest first.
     * @param mask Bits selecting which bytes to apply.
     */
    FieldClass152810(u32 value, u32 mask)
    {
        unk18 = 0x1009F;
        unk1c = value;
        unk20 = mask;
    }

    virtual ~FieldClass152810();

    /**
     * @brief Apply each byte whose mask bit is set and whose target exists.
     * @return Always one.
     */
    virtual s32 execute();

    u32 unk1c;
    u32 unk20;
};

/** Partial FieldClass150440 command with vtable D_152830 in main data. */
class FieldClass152830 : public FieldClass150440
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass152830(u32 value)
    {
        unk18 = 0x1009E;
        unk1c = value;
    }

    virtual ~FieldClass152830();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Queued command restoring the actor's saved transform parts. */
class FieldClass152850 : public FieldClass150440
{
public:
    /**
     * @brief Store the restore mask.
     * @param mask Bits selecting the transform parts to restore.
     */
    FieldClass152850(u32 mask)
    {
        unk18 = 0x100BF;
        unk1c = mask;
    }

    virtual ~FieldClass152850();

    /**
     * @brief Restore the selected transform parts.
     * @return Always one.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Partial FieldClass150440 command with vtable D_152870 in main data. */
class FieldClass152870 : public FieldClass150440
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass152870(u32 value)
    {
        unk18 = 0x100B9;
        unk1c = value;
    }

    virtual ~FieldClass152870();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Partial FieldClass150440 command with vtable D_152890 in main data. */
class FieldClass152890 : public FieldClass150440
{
public:
    /**
     * @brief Store the four scalars and the converted fifth operand.
     * @param first First scalar.
     * @param second Second scalar.
     * @param third Third scalar.
     * @param fourth Fourth scalar.
     * @param fifth Fifth operand, converted from an unsigned word.
     */
    FieldClass152890(float first, float second, float third, float fourth, float fifth)
    {
        unk18 = 0x100B8;
        unk1c = first;
        unk20 = second;
        unk24 = third;
        unk28 = fourth;
        unk2c = fifth;
    }

    virtual ~FieldClass152890();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
};

/** Queued command attaching the actor to a keyed object, optionally by name. */
class FieldClass1528B0 : public FieldClass150440
{
public:
    /**
     * @brief Store the key and copy the name, or clear it.
     * @param key Key word.
     * @param source Name bytes, or null to clear the name.
     */
    FieldClass1528B0(u32 key, const char* source)
    {
        unk18 = 0x100B6;
        unk1c = key;

        if (source == 0)
        {
            memset_guess(name, 0, sizeof(name));
        }
        else
        {
            memcpy_guess(name, source, sizeof(name));
        }
    }

    virtual ~FieldClass1528B0();

    /**
     * @brief Look up the keyed object and attach the actor to it.
     * @return Always one.
     */
    virtual s32 execute();

    u32 unk1c;
    char name[0x11];
    u8 unk31[3];
};

/** Partial FieldClass150440 command with vtable D_1528D0 in main data. */
class FieldClass1528D0 : public FieldClass150440
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass1528D0(u32 value)
    {
        unk18 = 0x100BA;
        unk1c = value;
    }

    virtual ~FieldClass1528D0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Partial FieldClass150440 command with vtable D_1528F0 in main data. */
class FieldClass1528F0 : public FieldClass150440
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass1528F0(u32 value)
    {
        unk18 = 0x100B5;
        unk1c = value;
    }

    virtual ~FieldClass1528F0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Partial FieldClass150440 command with vtable D_152910 in main data. */
class FieldClass152910 : public FieldClass150440
{
public:
    FieldClass152910()
    {
        unk18 = 0x100B3;
    }

    virtual ~FieldClass152910();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();
};

/** Queued command waiting for the actor to stop, then starting its reaction. */
class FieldClass152930 : public FieldClass150440
{
public:
    /** @brief Set the command kind. */
    FieldClass152930()
    {
        unk18 = 0x100B2;
    }

    virtual ~FieldClass152930();

    /**
     * @brief Wait until the actor stops turning, then start its reaction.
     * @return Zero while waiting or when the reaction does not start, otherwise one.
     */
    virtual s32 execute();
};

/** Partial FieldClass150440 command with vtable D_152950 in main data. */
class FieldClass152950 : public FieldClass150440
{
public:
    /**
     * @brief Store the four operand words.
     * @param first First word.
     * @param second Second word.
     * @param third Third word.
     * @param fourth Fourth word.
     */
    FieldClass152950(u32 first, u32 second, u32 third, u32 fourth)
    {
        unk18 = 0x100B1;
        unk1c = first;
        unk20 = second;
        unk24 = third;
        unk28 = fourth;
    }

    virtual ~FieldClass152950();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
    u32 unk20;
    u32 unk24;
    u32 unk28;
};

/** Partial FieldClass150440 command with vtable D_152970 in main data. */
class FieldClass152970 : public FieldClass150440
{
public:
    /**
     * @brief Store the two operand words.
     * @param first First word.
     * @param second Second word.
     */
    FieldClass152970(u32 first, u32 second)
    {
        unk18 = 0x1002C;
        unk1c = first;
        unk20 = second;
    }

    virtual ~FieldClass152970();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
    u32 unk20;
};

/** Partial FieldClass150440 command with vtable D_152990 in main data. */
class FieldClass152990 : public FieldClass150440
{
public:
    /**
     * @brief Store the five operand words and copy the name, or clear it.
     * @param first First word.
     * @param second Second word.
     * @param third Third word.
     * @param fourth Fourth word.
     * @param fifth Fifth word.
     * @param source Name bytes, or null to clear the name.
     */
    FieldClass152990(u32 first, u32 second, u32 third, u32 fourth, u32 fifth, const char* source)
    {
        unk18 = 0x1002B;
        unk1c = first;
        unk20 = second;
        unk24 = third;
        unk28 = fourth;
        unk2c = fifth;

        if (source)
        {
            memcpy_guess(name, source, 16);
            name[16] = 0;
        }
        else
        {
            memset_guess(name, 0, sizeof(name));
        }
    }

    virtual ~FieldClass152990();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
    u32 unk20;
    s32 unk24;
    u32 unk28;
    u32 unk2c;
    char name[17];
};

/** Partial FieldClass150440 command with vtable D_1529B0 in main data. */
class FieldClass1529B0 : public FieldClass150440
{
public:
    /**
     * @brief Store the rate, mode and target.
     * @param rate Rate.
     * @param mode Mode.
     * @param target Target, stored as a float.
     */
    FieldClass1529B0(float rate, s32 mode, s32 target)
    {
        unk18 = 0x100AF;
        this->rate = rate;
        this->mode = mode;
        this->target = target;
    }

    virtual ~FieldClass1529B0();

    /**
     * @brief Set the owning actor's blend mode and rates when it has a blend state.
     * @return Always one.
     */
    virtual s32 execute();

    float rate;
    s32 mode;
    float target;
};

/** Partial FieldClass150440 command with vtable D_1529D0 in main data. */
class FieldClass1529D0 : public FieldClass150440
{
public:
    /**
     * @brief Store the word and the two scalars.
     * @param value Word.
     * @param first First scalar.
     * @param second Second scalar.
     */
    FieldClass1529D0(u32 value, float first, float second)
    {
        unk18 = 0x100AC;
        unk1c = value;
        unk20 = first;
        unk24 = second;
    }

    virtual ~FieldClass1529D0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
    float unk20;
    float unk24;
};

/** Partial FieldClass150440 command with vtable D_1529F0 in main data. */
class FieldClass1529F0 : public FieldClass150440
{
public:
    /**
     * @brief Store the word and the vector.
     * @param value Word.
     * @param vector Vector to copy.
     */
    FieldClass1529F0(u32 value, const FieldVec4A& vector)
    {
        unk18 = 0x100AA;
        unk1c = value;
        unk20 = vector;
    }

    virtual ~FieldClass1529F0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
    FieldVec4A unk20;
};

/** Partial FieldClass150440 command with vtable D_152A10 in main data. */
class FieldClass152A10 : public FieldClass150440
{
public:
    /**
     * @brief Store the two scalars.
     * @param first First scalar.
     * @param second Second scalar.
     */
    FieldClass152A10(float first, float second)
    {
        unk18 = 0x100A9;
        unk1c = first;
        unk20 = second;
    }

    virtual ~FieldClass152A10();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    float unk1c;
    float unk20;
};

/** Queued command setting an actor flag and, when clearing it, pushing the actor along a direction. */
class FieldClass152A30 : public FieldClass150440
{
public:
    inline FieldClass152A30(bool flag, float amount, const FieldVec4A& direction);

    virtual ~FieldClass152A30();

    /**
     * @brief Apply the flag and the push.
     * @return Always one.
     */
    virtual s32 execute();

    float amount;
    FieldVec4A direction;
    u8 flag : 1;
    u8 unk30_1_7 : 7;
};

/** Queued command resetting an actor's motion state. */
class FieldClass152A50 : public FieldClass150440
{
public:
    /**
     * @brief Store the flags.
     * @param flags Flag word.
     */
    FieldClass152A50(u32 flags)
    {
        unk18 = 0x100A5;
        this->flags = flags;
    }

    virtual ~FieldClass152A50();

    /**
     * @brief Reset the motion through slot 37 when bit 1 is set, otherwise through func_0024A750.
     * @return Always one.
     */
    virtual s32 execute();

    u32 flags;
};

/** Partial FieldClass150440 command with vtable D_152A70 in main data. */
class FieldClass152A70 : public FieldClass150440
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass152A70(u32 value)
    {
        unk18 = 0x100A4;
        unk1c = value;
    }

    virtual ~FieldClass152A70();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Partial FieldClass150440 command with vtable D_152A90 in main data. */
class FieldClass152A90 : public FieldClass150440
{
public:
    /**
     * @brief Store the word, the duration and the two scalars.
     * @param value Word.
     * @param duration Duration.
     * @param first First scalar.
     * @param second Second scalar.
     */
    FieldClass152A90(u32 value, float duration, float first, float second)
    {
        unk18 = 0x100A1;
        unk1c = value;
        unk20 = duration;
        unk24 = first;
        unk28 = second;
    }

    virtual ~FieldClass152A90();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
    float unk20;
    float unk24;
    float unk28;
};

/** Partial FieldClass150440 command with vtable D_152AB0 in main data. */
class FieldClass152AB0 : public FieldClass150440
{
public:
    /**
     * @brief Store the word, the flag and the scalar.
     * @param value Word.
     * @param scalar Scalar.
     * @param flag Flag byte.
     */
    FieldClass152AB0(u32 value, float scalar, bool flag)
    {
        unk18 = 0x10025;
        unk1c = value;
        unk24 = flag;
        unk20 = scalar;
    }

    virtual ~FieldClass152AB0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
    float unk20;
    bool unk24;
};

/** Partial FieldClass150440 command with vtable D_152AD0 in main data. */
class FieldClass152AD0 : public FieldClass150440
{
public:
    FieldClass152AD0()
    {
        unk18 = 0x100A0;
    }

    virtual ~FieldClass152AD0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();
};

/** Partial FieldClass150440 command with vtable D_152AF0 in main data. */
class FieldClass152AF0 : public FieldClass150440
{
public:
    /**
     * @brief Move from one vector to another over a duration.
     * @param from Start vector.
     * @param to End vector.
     * @param duration Duration.
     */
    FieldClass152AF0(const FieldVec4A& from, const FieldVec4A& to, float duration)
    {
        set_code(0x10037);
        start.set(from);
        end.set(to);
        delta = end - start;
        this->duration = duration;
        elapsed = 0.0f;
    }

    virtual ~FieldClass152AF0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    FieldVec4B start;
    FieldVec4B end;
    FieldVec4B delta;
    float duration;
    float elapsed;
};

/** Partial FieldClass150440 command with vtable D_152B10 in main data. */
class FieldClass152B10 : public FieldClass150440
{
public:
    FieldClass152B10()
    {
        unk18 = 0x10036;
    }

    virtual ~FieldClass152B10();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();
};

/** Partial FieldClass150440 command with vtable D_152B30 in main data. */
class FieldClass152B30 : public FieldClass150440
{
public:
    /**
     * @brief Store the angle and the two scalars.
     * @param angle Angle in radians.
     * @param first First scalar.
     * @param second Second scalar.
     */
    FieldClass152B30(float angle, float first, float second)
    {
        unk18 = 0x1002D;
        unk1c = angle;
        unk20 = first;
        unk24 = second;
    }

    virtual ~FieldClass152B30();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    float unk1c;
    float unk20;
    float unk24;
};

/** Partial FieldClass150440 command with vtable D_152B50 in main data. */
class FieldClass152B50 : public FieldClass150440
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass152B50(u32 value)
    {
        unk18 = 0x10035;
        unk1c = value;
    }

    virtual ~FieldClass152B50();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Partial FieldClass150440 command with vtable D_152B70 in main data. */
class FieldClass152B70 : public FieldClass150440
{
public:
    FieldClass152B70()
    {
        unk18 = 0x10034;
    }

    virtual ~FieldClass152B70();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();
};

/** Partial FieldClass150440 command with vtable D_152B90 in main data. */
class FieldClass152B90 : public FieldClass150440
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass152B90(u32 value)
    {
        unk18 = 0x10033;
        unk1c = value;
    }

    virtual ~FieldClass152B90();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Partial FieldClass150440 command with vtable D_152BB0 in main data. */
class FieldClass152BB0 : public FieldClass150440
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass152BB0(u32 value)
    {
        unk18 = 0x1002F;
        unk1c = value;
    }

    virtual ~FieldClass152BB0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Partial FieldClass150440 command with vtable D_152BD0 in main data. */
class FieldClass152BD0 : public FieldClass150440
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass152BD0(u32 value)
    {
        unk18 = 0x1002E;
        unk1c = value;
    }

    virtual ~FieldClass152BD0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Partial FieldClass150440 command with vtable D_152BF0 in main data. */
class FieldClass152BF0 : public FieldClass150440
{
public:
    FieldClass152BF0()
    {
        unk18 = 0x10032;
    }

    virtual ~FieldClass152BF0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();
};

/** Partial FieldClass150440 command with vtable D_152C10 in main data. */
class FieldClass152C10 : public FieldClass150440
{
public:
    FieldClass152C10()
    {
        unk18 = 0x1002A;
    }

    virtual ~FieldClass152C10();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();
};

/** Partial FieldClass150440 command with vtable D_152C30 in main data. */
class FieldClass152C30 : public FieldClass150440
{
public:
    /**
     * @brief Store the operand word.
     * @param value Word to store.
     */
    FieldClass152C30(u32 value)
    {
        unk18 = 0x10024;
        unk1c = value;
    }

    virtual ~FieldClass152C30();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
};

/** Partial FieldClass150440 command with vtable D_152C50 in main data. */
class FieldClass152C50 : public FieldClass150440
{
public:
    /**
     * @brief Store the operand byte.
     * @param value Byte to store.
     */
    FieldClass152C50(u8 value)
    {
        unk18 = 0x10029;
        unk1c = value;
    }

    virtual ~FieldClass152C50();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u8 unk1c;
};

/** Partial FieldClass150440 command with vtable D_152CB0 in main data. */
class FieldClass152CB0 : public FieldClass150440
{
public:
    /**
     * @brief Store the word, the three scalars and the optional point list.
     * @param value Word.
     * @param first First scalar.
     * @param second Second scalar.
     * @param third Third scalar.
     * @param point_count Number of three-word points in the list.
     * @param points Point list, or null.
     */
    FieldClass152CB0(u32 value, float first, float second, float third, u32 point_count, u32* points)
    {
        unk18 = 0x10023;
        unk1c = value;
        unk20 = first;
        unk24 = second;
        unk28 = third;
        unk2c = point_count;
        unk30 = points;
    }

    virtual ~FieldClass152CB0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    u32 unk1c;
    float unk20;
    float unk24;
    float unk28;
    u32 unk2c;
    u32* unk30;
};

/** Partial FieldClass150440 command with vtable D_152CD0 in main data. */
class FieldClass152CD0 : public FieldClass150440
{
public:
    /**
     * @brief Store the position as a point and the duration.
     * @param x Position x.
     * @param y Position y.
     * @param z Position z.
     * @param duration Duration.
     */
    FieldClass152CD0(float x, float y, float z, float duration)
    {
        unk18 = 0x10022;
        unk20.x = x;
        unk20.y = y;
        unk20.z = z;
        unk20.w = 1.0f;
        unk40 = duration;
        unk44 = 0;
    }

    virtual ~FieldClass152CD0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    FieldVec4A unk20;
    FieldVec4B unk30;
    float unk40;
    float unk44;
};

/** Partial FieldClass150440 command with vtable D_152CF0 in main data. */
class FieldClass152CF0 : public FieldClass150440
{
public:
    /**
     * @brief Store the word, the duration and the vector.
     * @param value Word.
     * @param duration Duration.
     * @param vector Vector to copy.
     */
    FieldClass152CF0(s32 value, float duration, const FieldVec4A& vector)
    {
        unk18 = 0x10021;
        unk1c = value;
        unk20 = duration;
        unk30 = vector;
    }

    virtual ~FieldClass152CF0();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    s32 unk1c;
    float unk20;
    FieldVec4A unk30;
};

/** Queued command turning the actor towards a heading or a direction. */
class FieldClass152D10 : public FieldClass150440
{
public:
    /**
     * @brief Turn towards a heading.
     * @param heading Heading in radians.
     * @param duration Turn duration.
     */
    FieldClass152D10(float heading, float duration)
    {
        unk18 = 0x10020;
        this->heading = heading;
        this->duration = duration;
        use_direction = 0;
    }

    /**
     * @brief Turn towards a direction.
     * @param direction Direction to copy.
     * @param duration Turn duration.
     */
    FieldClass152D10(const FieldVec4A& direction, float duration)
    {
        unk18 = 0x10020;
        this->direction.set(direction);
        this->duration = duration;
        use_direction = 1;
    }

    virtual ~FieldClass152D10();

    /**
     * @brief Start the turn and clear the actor's vector at offset 0x1A0.
     * @return Always one.
     */
    virtual s32 execute();

    float heading;
    float duration;
    u8 unk24[0xC];
    FieldVec4B direction;
    u8 use_direction : 1;
    u8 unk40_1_7 : 7;
};

/** Partial FieldClass150440 command with vtable D_152D30 in main data. */
class FieldClass152D30 : public FieldClass150440
{
public:
    /**
     * @brief Store the duration.
     * @param duration Duration.
     */
    FieldClass152D30(float duration)
    {
        unk18 = 0x1001F;
        unk1c = duration;
    }

    virtual ~FieldClass152D30();

    /**
     * @brief Run the command.
     * @return Nonzero once the command has finished.
     */
    virtual s32 execute();

    float unk1c;
};

/** Queued command setting the actor's vector through slot 0x44. */
class FieldClass152D50 : public FieldClass150440
{
public:
    /**
     * @brief Store the three components as a vector.
     * @param x First component.
     * @param y Second component.
     * @param z Third component.
     */
    FieldClass152D50(float x, float y, float z)
    {
        unk18 = 0x1001E;
        value.x = x;
        value.y = y;
        value.z = z;
    }

    virtual ~FieldClass152D50();

    /**
     * @brief Pass the vector to the actor; FieldClass152F00 actors also get the value 10.
     * @return Always one.
     */
    virtual s32 execute();

    FieldVec4A value;
};

/** Queued command selecting a script event for the actor. */
class FieldClass152D70 : public FieldClass150440
{
public:
    /**
     * @brief Store the offset.
     * @param offset Offset word.
     */
    FieldClass152D70(u32 offset)
    {
        unk18 = 0x1001D;
        this->offset = offset;
    }

    virtual ~FieldClass152D70();

    /**
     * @brief Pass the script offset and the actor's event word to the field script.
     * @return Always one.
     */
    virtual s32 execute();

    u32 offset;
};

/** Queued command switching the actor's movement mode and its parameters. */
class FieldClass152D90 : public FieldClass150440
{
public:
    /**
     * @brief Select a mode without parameters.
     * @param mode Mode.
     */
    FieldClass152D90(s32 mode)
    {
        unk18 = 0x1001C;
        this->mode = mode;
    }

    /**
     * @brief Select mode one and its parameters.
     * @param mode Mode.
     * @param scalar Mode-one scalar.
     * @param x Vector x.
     * @param y Vector y.
     * @param z Vector z.
     * @param w Vector w.
     * @param first First optional scalar.
     * @param second Second optional scalar.
     */
    FieldClass152D90(s32 mode, float scalar, float x, float y, float z, float w, float first, float second)
    {
        unk18 = 0x1001C;
        this->mode = mode;
        unk44 = scalar;
        // TODO: The game keeps a copy of the assignment's result, which only FieldVec4B's operator= returns; unk20 is probably a FieldVec4B.
        reinterpret_cast<FieldVec4B&>(unk20) = FieldVec4A(x, y, z, w);
        unk54 = first;
        unk58 = second;
    }

    /**
     * @brief Select mode two and its parameters.
     * @param mode Mode.
     * @param scalar Scalar passed to func_00231E30.
     * @param word Mode-two word.
     * @param first First mode-two scalar.
     * @param second Second mode-two scalar.
     * @param vector Mode-two vector.
     */
    FieldClass152D90(s32 mode, float scalar, u32 word, float first, float second, const FieldVec4A& vector)
    {
        unk18 = 0x1001C;
        this->mode = mode;
        unk44 = scalar;
        unk48 = word;
        unk4c = first;
        unk50 = second;
        unk30 = vector;
    }

    virtual ~FieldClass152D90();

    /**
     * @brief Store the mode and copy the parameters that mode uses.
     * @return Always one.
     */
    virtual s32 execute();

    FieldVec4A unk20;
    FieldVec4A unk30;
    s32 mode;
    float unk44;
    u32 unk48;
    float unk4c;
    float unk50;
    float unk54;
    float unk58;
};

/** Queued command waiting until the actor's selected movement states have ended. */
class FieldClass152DB0 : public FieldClass150440
{
public:
    /**
     * @brief Store the flags and clear the started bit.
     * @param flags Flag word.
     */
    FieldClass152DB0(u32 flags)
    {
        unk18 = 0x1001B;
        this->flags = flags;
        unk20_0 = 0;
    }

    virtual ~FieldClass152DB0();

    /**
     * @brief Test the states selected by the flags.
     * @return Zero while the actor is still busy, otherwise one.
     */
    virtual s32 execute();

    u32 flags;
    u8 unk20_0 : 1;
    u8 started_with_0x40 : 1;
    u8 unk20_2_7 : 6;
};

#endif

#endif
