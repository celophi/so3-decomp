#ifndef SO3_OVERLAYS_1067_00_NAMED_ACTOR_H
#define SO3_OVERLAYS_1067_00_NAMED_ACTOR_H

#include "types.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/map_shapes.h"

class FieldLightingTask;
class FieldNamedActor;
struct FieldObject24B490;
struct FieldObject24B4C0;
struct FieldShapeOwner18;
struct FieldVec4A;
struct FieldVec4B;
struct ResidentContextLoader;
struct ResidentContextScript;

/** Partial object receiving a byte flag at offset 0x3C and a signed count at offset 0xFC. */
typedef struct FieldCountTarget
{
    u8 unk00[0x3C];
    u8 unk3c;
    u8 unk3d[0xBF];
    s32 unkfc;
} FieldCountTarget;

/** Partial receiver holding an optional FieldCountTarget at offset 0x34. */
typedef struct FieldCountOwner34
{
    /**
     * @brief Store a count and set the byte flag in the optional target at offset 0x34.
     * @param count Signed count stored at the target's offset 0xFC.
     */
    void func_001EB690(s32 count);

    u8 unk00[0x34];
    FieldCountTarget* unk34;
} FieldCountOwner34;

/** Partial object passed to func_00249880, with a target at offset 0x80 and state flags at offset 0x590. */
typedef struct FieldObject24B6B0
{
    void func_0024B6B0(s32 value);

    void func_00249760(void* target, const void* value);

    /**
     * @brief Process the receiver when it has a target and an active resident entry.
     * @param value Value passed to the field helper.
     */
    void func_00249880(const void* value);

    /**
     * @brief Handle the receiver's target.
     * @param target Target to handle.
     */
    void func_0024B4D0(void* target);

    u8 unk00[0x80];
    void* target;
    u32 unk84;
    s32 value;
    u8 unk8c[0x504];
    u8 unk590_0 : 1;
    u8 unk590_1 : 1;
    u8 unk590_2 : 1;
    u8 unk590_3 : 1;
    u8 unk590_4_7 : 4;
} FieldObject24B6B0;

/** Partial receiver with state bits at 0x4B5-0x4B6 and a mask at 0x4C0. */
typedef struct FieldStateCB100
{
    /**
     * @brief Apply selected state-bit updates and remember the mask.
     * @param mask Bits selecting which state fields to update.
     */
    void func_002CB100(u32 mask);

    u8 unk00[0x4B5];
    u8 unk4b5_0 : 1;
    u8 unk4b5_1 : 1;
    u8 unk4b5_2 : 1;
    u8 unk4b5_3 : 1;
    u8 unk4b5_4 : 1;
    u8 unk4b5_5 : 1;
    u8 unk4b5_6 : 1;
    u8 unk4b5_7 : 1;
    u8 unk4b6_0 : 1;
    u8 unk4b6_1 : 1;
    u8 unk4b6_2 : 1;
    u8 unk4b6_3_7 : 5;
    u8 unk4b7[9];
    u32 mask;
} FieldStateCB100;

/**
 * @brief Test the resident state for a key.
 * @param object Resident state receiver.
 * @param key Key tested after conversion to a halfword.
 * @return Nonzero when the key is set.
 */
s32 func_00217600(ResidentContextScript* object, s32 key);

/**
 * @brief Add one entry when the resident entry owner exists.
 * @param object Calling object; unused here.
 * @param value Value passed to the entry lookup.
 * @param strength Float setting for the new entry.
 */
void func_0024A030(void* object, void* value, float strength);

/**
 * @brief Return the current field context's attached object at offset 8.
 * @param ref Holder of the current field context.
 * @return The pointer held at context offset 8.
 */
ResidentContextLoader* func_0024B4B0(ResidentContextRef* ref);

/**
 * @brief Read the linked pointer at receiver offset 0x7C.
 * @param object Receiver containing the pointer.
 * @return The linked pointer.
 */
void* func_0024B490(const FieldObject24B490* object);

/**
 * @brief Read the pointer at offset 0xDC of a resident context.
 * @param context Context containing the pointer.
 * @return The context pointer at offset 0xDC.
 */
void* func_0024B4A0(const ResidentContextLoader* context);

/**
 * @brief Read the receiver's halfword at offset 0x6C.
 * @param object Receiver containing the halfword.
 * @return The unsigned halfword value.
 */
s32 func_0024B4C0(const FieldObject24B4C0* object);

/**
 * @brief Find the first scene node of type 0x100 at or below a node, depth first.
 * @param object Unused; passed down the search.
 * @param node Node to start from.
 * @return The node found, or null.
 */
void* find_first_model_node(void* object, void* node);


/** Record group the current field object keeps at offset 0xA8; its records start at offset 0x30. */
struct FieldNameGroup24BE00
{
    u8 unk00[2];
    s16 count;
    u8 unk04[4];
    const u8* names;
};

/** Named actor base with vtable 0x15AC40. */
class FieldNamedActorBase : public FieldRigidBody
{
public:
    /** @brief Set type bit 0x10000 and clear the name. */
    FieldNamedActorBase()
    {
        unk4d5 = 0;
        type_flags |= 0x10000;
        memset_guess(unk4c4, 0, sizeof(unk4c4));
    }

    virtual ~FieldNamedActorBase();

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

    void func_002CB1D0(const FieldVec4A* position, float strength);

    u32 unk4c0;
    char unk4c4[17];
    s8 unk4d5;
};

/** Named actor with vtable 0x153400 and an update-list helper at offset 0x588. */
class FieldNamedActor : public FieldNamedActorBase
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
    FieldNamedActor();

    /** @brief Release the named resource state and inherited actor. */
    virtual ~FieldNamedActor();

    /** @brief Run the base update, then the actor's blink, countdown, motion and attachment state. */
    virtual void update();

    /** @brief When active, run the base motion update, or with state bit 0 or 1 set, aim offset 0x190 back at the origin. */
    virtual void step_motion();

    /** @brief Run the base handler while state bits 0 and 1 are clear. */
    virtual void resolve_collisions();

    /** @brief Run the base handler while state bits 0 and 1 are clear. */
    virtual void step_physics();

    /** @brief Run the base handler, then clear the motion state. */
    virtual void stop_motion();

    /**
     * @brief Unless state bit 2 at offset 0x591 is set, take the source's position and direction; run the base
     * handler and refresh the shape, then save the position and direction once.
     * @param arg0 Source object.
     * @param arg1 Passed to the base handler.
     * @param arg2 Passed to the base handler.
     * @param value Passed to the base handler.
     */
    virtual void bind_source(void* arg0, void* arg1, void* arg2, float value);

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
    virtual s32 reload();

    /**
     * @brief Run the base reset, then clear the motion flag and state and detach the update-list helper.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void unload(s32 value);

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
    void set_model_draw_flag(void* target);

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
        unk4e0 = color;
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
    void set_model_hidden(void* target, s32 restore, bool saved);

    /**
     * @brief Bind a named resident object and its settings.
     * @param name Object name.
     * @param first First scalar setting.
     * @param mask Setting mask.
     * @param duration Duration setting.
     * @return One when found, zero otherwise.
     */
    s32 bind_resident_object(const char* name, float first, u32 mask, float duration);

    /** @brief Replace the update-list helper with a fresh one and clear state bit 4. */
    void clear_update_helper();

    /** @brief Unless flag 0x400 is set, replace the update-list helper with a fresh one and set state bit 4. */
    void replace_update_helper();

    void func_0024A470(float duration);

    /**
     * @brief Set state bits 0 and 1, enter mode 4 and start the 70-frame motion.
     */
    void start_motion_mode4();

    /**
     * @brief Run slot 0x9C with flag 0x80 cleared, unless enabled is set and the actor's item at offset 0x584 is held.
     * @param enabled Bit 0 allows flag 0x80 to stay.
     */
    void func_0024B6F0(u8 enabled);

    /**
     * @brief Get the actor's bounding sphere in world space.
     * @return Sphere centre, with the radius in w.
     */
    FieldVec4B func_0024BFE0();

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
    FieldLightingTask* unk588;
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

/** Update-list helper that FieldNamedActor keeps at offset 0x588, with vtable 0x1533E0. */
class FieldLightingTask : public FieldListObject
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
    FieldLightingTask()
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
    void attach(FieldNamedActor* owner, u8 flag, void* target, u8* state)
    {
        unk1c = owner;
        unk24_0 = flag;
        unk18 = target;
        unk20 = state;
    }

    virtual ~FieldLightingTask();

    /**
     * @brief Report the list kind used when registration requests the default.
     * @return Two.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach and queue the object for release. */
    virtual void release();

    /** @brief Run the pending check once, clear the owner's link and release the object. */
    virtual void update();

    /**
     * @brief Mark or unmark a model entry and its children, following state bit 0.
     * @param target Scene entry handle to start from.
     */
    void func_00249290(void* target);

    u32 unk14;
    void* unk18;
    FieldNamedActor* unk1c;
    u8* unk20;
    u8 unk24_0 : 1;
    u8 unk24_1 : 1;
    u8 unk24_2 : 1;
    u8 unk24_3_7 : 5;
};

#endif
