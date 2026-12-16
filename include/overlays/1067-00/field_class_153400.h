#ifndef SO3_OVERLAYS_1067_00_FIELD_CLASS_153400_H
#define SO3_OVERLAYS_1067_00_FIELD_CLASS_153400_H

#include "types.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013CD50.h"

#ifdef __cplusplus
class FieldClass1533E0;

/** One 0x20-byte record of a FieldNameGroup24BE00. */
struct FieldNameRecord24BE00
{
    u8 unk00[8];
    u8 unk08;
    u8 unk09;
    u8 unk0a[2];
    s16 name_index;
    u8 unk0E[0x12];
};

/** Record group the current field object keeps at offset 0xA8; its records start at offset 0x30. */
struct FieldNameGroup24BE00
{
    u8 unk00[2];
    s16 count;
    u8 unk04[4];
    const u8* names;
};

/** Named actor base with vtable 0x15AC40. */
class FieldClass15AC40 : public FieldClass153330
{
public:
    /** @brief Set type bit 0x10000 and clear the name. */
    FieldClass15AC40()
    {
        unk4d5 = 0;
        unk78 |= 0x10000;
        memset_guess(unk4c4, 0, sizeof(unk4c4));
    }

    virtual ~FieldClass15AC40();

    /**
     * @brief Find the record whose name matches the actor's name.
     * @param group_ptr Pointer to the record group.
     * @return Matching record, or null when none matches.
     */
    FieldNameRecord24BE00* find_name_record(FieldNameGroup24BE00** group_ptr)
    {
        FieldNameRecord24BE00* entry;
        FieldNameGroup24BE00* group = *group_ptr;
        entry = (FieldNameRecord24BE00*)((u8*)group + 0x30);
        char buffer[17];

        for (s32 index = 0; index < group->count; index++, entry++)
        {
            const char* source = (const char*)(group->names + entry->name_index * 0x14 + 4);
            strncpy_guess(buffer, source, 16);
            buffer[16] = 0;

            if (strcmp(buffer, unk4c4) == 0)
            {
                return entry;
            }
        }

        return 0;
    }

    /**
     * @brief Handle a hit with the given vector.
     * @param position Hit position.
     * @param vector Hit vector.
     */
    virtual void func_0023D390(const FieldVec4A* position, const FieldVec4A* vector);

    u32 unk4c0;
    char unk4c4[17];
    s8 unk4d5;
};

/** Named actor with vtable 0x153400 and an update-list helper at offset 0x588. */
class FieldClass153400 : public FieldClass15AC40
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

    /** @brief Initialize the actor and its named resource state. */
    FieldClass153400();

    /** @brief Release the named resource state and inherited actor. */
    virtual ~FieldClass153400();

    /** @brief Run the base update, then the actor's blink, countdown, motion and attachment state. */
    virtual void update();

    /** @brief When active, run the base motion update, or with state bit 0 or 1 set, aim offset 0x190 back at the origin. */
    virtual void func_001DE3D0();

    /** @brief Run the base handler while state bits 0 and 1 are clear. */
    virtual void func_00227CC0();

    /** @brief Run the base handler while state bits 0 and 1 are clear. */
    virtual void func_001DE3C0();

    /** @brief Run the base handler, then clear the motion state. */
    virtual void func_00228DD0();

    /**
     * @brief Unless state bit 2 at offset 0x591 is set, take the source's position and direction; run the base
     * handler and refresh the shape, then save the position and direction once.
     * @param arg0 Source object.
     * @param arg1 Passed to the base handler.
     * @param arg2 Passed to the base handler.
     * @param value Passed to the base handler.
     */
    virtual void func_002485B0(void* arg0, void* arg1, void* arg2, float value);

    /**
     * @brief Unless bit 4 at offset 0x4B5 is set, start a context effect for a long enough vector, then run the base handler.
     * @param position Hit position, passed to the base handler.
     * @param vector Hit vector.
     */
    virtual void func_0023D390(const FieldVec4A* position, const FieldVec4A* vector);

    /**
     * @brief Play the hit sound for a vector at a position, unless the sound is already playing.
     * @param position Sound position.
     * @param vector Hit vector; its length picks the sound parameters.
     * @param id Sound ID.
     */
    virtual void func_0023D3A0(const FieldVec4A* position, const FieldVec4A* vector, u32 id);

    /**
     * @brief While the current field object is fading in, bind the named scene entry, reset the motion and run the
     * base handler.
     * @return Zero when there is no current object or it is not fading in, otherwise one.
     */
    virtual s32 func_00205140();

    /**
     * @brief Run the base reset, then clear the motion flag and state and detach the update-list helper.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void func_00204E40(s32 value);

    /** @brief With bit 2 at offset 0x4B5 set, release the attached objects, or run the base handler when none. */
    virtual void func_00247940();

    /**
     * @brief Reset the actor's flags, motion and attachments, or with flag 0x80 only re-check its held item.
     * @param flag Nonzero first clears the command list at offset 0xC4.
     */
    virtual void func_0023DE90(s32 flag);

    /**
     * @brief Set or clear draw flag 0 on a model entry and its children, following state bit 0 at offset 0x591.
     * @param target Scene entry handle to start from.
     */
    void func_00249600(void* target);

    /**
     * @brief Restart the motion from the current position.
     * @param duration Motion duration.
     * @param scale Scale the motion ends at.
     * @param target Target value at offset 0x568.
     */
    void restart_motion(float duration, const FieldVec4A& scale, s32 target)
    {
        unk590_2 = 1;
        unk560 = 0.0f;
        unk564 = duration;
        unk4e0 = unk50;
        unk4f0 = scale;
        unk568 = target;
    }

    /**
     * @brief Return the position vector at offset 0x460; unk464 is its y component.
     * @return The position.
     */
    FieldVec4A* get_position()
    {
        return reinterpret_cast<FieldVec4A*>(unk44c + 0x14);
    }

    /** @brief Unless flag 0x400 is set, start a grid effect at the position; with flag 0x200, use up one counted item. */
    void func_00249960();

    /**
     * @brief Restart the motion from the current position.
     * @param duration Motion duration.
     * @param scale Scale the motion ends at.
     * @param target Target value at offset 0x568.
     */
    void func_0024A3C0(float duration, const FieldVec4A& scale, s32 target);

    /**
     * @brief Hide or restore draw flag 1 on a model entry and its children.
     * @param target Scene entry handle to start from.
     * @param restore Nonzero restores the flag saved in state bit 5; zero saves the first model's flag and clears it.
     * @param saved Whether the flag was saved already.
     */
    void func_00249B90(void* target, s32 restore, bool saved);

    /**
     * @brief Bind a named resident object and its settings.
     * @param name Object name.
     * @param first First scalar setting.
     * @param mask Setting mask.
     * @param duration Duration setting.
     * @return One when found, zero otherwise.
     */
    s32 func_0024BE00(const char* name, float first, u32 mask, float duration);

    /** @brief Replace the update-list helper with a fresh one and clear state bit 4. */
    void func_00249D40();

    /** @brief Unless flag 0x400 is set, replace the update-list helper with a fresh one and set state bit 4. */
    void func_00249E90();

    FieldVec4B unk4e0;
    FieldVec4A unk4f0;
    void* unk500[0x18];
    float unk560;
    float unk564;
    s32 unk568;
    float unk56c;
    float unk570;
    float unk574;
    float unk578;
    u32 unk57c;
    u32 unk580;
    s32 unk584;
    FieldClass1533E0* unk588;
    u8 unk58c;
    u8 unk58d;
    s8 unk58e;
    s8 unk58f;
    u8 unk590_0 : 1;
    u8 unk590_1 : 1;
    u8 unk590_2 : 1;
    u8 unk590_3 : 1;
    u8 unk590_4 : 1;
    u8 unk590_5 : 1;
    u8 unk590_6 : 1;
    u8 unk590_7 : 1;
    u8 unk591_0 : 1;
    u8 unk591_1 : 1;
    u8 unk591_2 : 1;
    u8 unk591_3_7 : 5;
    u8 unk592;
};

/** Update-list helper that FieldClass153400 keeps at offset 0x588, with vtable 0x1533E0. */
class FieldClass1533E0 : public FieldListObject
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

    /** @brief Clear state bits 1 and 2. */
    FieldClass1533E0()
    {
        unk24_1 = 0;
        unk24_2 = 0;
    }

    /**
     * @brief Bind the helper to its owner.
     * @param owner Owning actor.
     * @param flag Value for state bit 0.
     * @param target Object handed to the pending check.
     * @param state Owner state byte.
     */
    void attach(FieldClass153400* owner, u8 flag, void* target, u8* state)
    {
        unk1c = owner;
        unk24_0 = flag;
        unk18 = target;
        unk20 = state;
    }

    virtual ~FieldClass1533E0();

    /**
     * @brief Report the list kind used when registration requests the default.
     * @return Two.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach and queue the object for release. */
    virtual void func_001DD7B0();

    /** @brief Run the pending check once, clear the owner's link and release the object. */
    virtual void update();

    /**
     * @brief Mark or unmark a model entry and its children, following state bit 0.
     * @param target Scene entry handle to start from.
     */
    void func_00249290(void* target);

    u32 unk14;
    void* unk18;
    FieldClass153400* unk1c;
    u8* unk20;
    u8 unk24_0 : 1;
    u8 unk24_1 : 1;
    u8 unk24_2 : 1;
    u8 unk24_3_7 : 5;
};

/**
 * @brief Set state bits 0 and 1, enter mode 4 and start the 70-frame motion.
 * @param actor Actor to update.
 */
extern "C" void func_0024A8C0(FieldClass153400* actor);

/**
 * @brief Get the actor's bounding sphere in world space.
 * @param actor Actor to measure.
 * @return Sphere centre, with the radius in w.
 */
extern "C" FieldVec4B func_0024BFE0(FieldClass153400* actor);
#endif

#endif
