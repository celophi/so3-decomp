#ifndef SO3_OVERLAYS_1067_00_TEXT_0022DC70_H
#define SO3_OVERLAYS_1067_00_TEXT_0022DC70_H

#include "types.h"
struct FieldClass152430;
struct FieldClass1505B0;

#ifdef __cplusplus
#include "overlays/1067-00/field_list.h"

class FieldClass150EB0;

/**
 * @brief Start the actor's selected reaction when it has one.
 * @param actor Actor to update.
 * @return One when the reaction started, otherwise zero.
 */
extern "C" s32 func_00232890(FieldClass150EB0* actor);

class FieldClass152F00;
struct FieldVec4B;

/**
 * @brief Pass an event to the actor's face state, or to its four slot objects when it has none.
 * @param actor Actor to update.
 * @param event Event value; nonzero also sets the actor's timer at 0x478 to 5.
 * @param value Value scaled by 100 for the slot numbered by the event.
 */
extern "C" void func_00233710(FieldClass152F00* actor, u8 event, float value);

/**
 * @brief Switch the actor to mode 5 and set its scaled push vector.
 * @param actor Actor to push.
 * @param direction Push direction.
 */
extern "C" void func_00232A60(FieldClass152F00* actor, const FieldVec4B* direction);

/**
 * @brief Release the actor's attached resources.
 * @param actor Actor to update.
 */
extern "C" void func_00232450(FieldClass152F00* actor);

/**
 * @brief Load one of the actor's alternative models from its 'CHAR' resource and add its node to the actor's list.
 * @param actor Actor to update.
 * @param key Resource key.
 */
extern "C" void func_00232520(FieldClass152F00* actor, u32 key);

/**
 * @brief Set the colour of each renderable entry's first kind 6 link to white or black, following the lit flag.
 *
 * Runs only while the refresh flag is set and clears it once the colour is white.
 * @param actor Object whose renderable entries are updated.
 */
extern "C" void func_00231B90(FieldClass152F00* actor);

/**
 * @brief Run the actor's base update unless the field is paused or the actor is busy.
 * @param actor Actor to update.
 * @return True while the actor reports itself busy, otherwise false.
 */
extern "C" bool func_002377D0(FieldClass152F00* actor);

/**
 * @brief Release the actor's held motion state.
 * @param actor Actor to update.
 * @param mode Release mode; the actor's own release passes zero.
 */
extern "C" void func_00238700(FieldClass152F00* actor, s32 mode);

class FieldClass152FE0;

/**
 * @brief Store three supplied floats and replace the actor's point list.
 * @param actor Actor receiving the points.
 * @param first Value for the float at 0x680.
 * @param second Value for the float at 0x688.
 * @param third Value for the float at 0x68C.
 * @param count Number of three-word integer points.
 * @param points Integer points converted to vectors.
 */
extern "C" void func_00239A30(FieldClass152FE0* actor, float first, float second, float third, s32 count,
                              const u32* points);

/**
 * @brief Copy the actor's position and store three supplied floats.
 * @param actor Actor containing the vector and float fields.
 * @param first Value for the float at 0x680.
 * @param second Value for the float at 0x688.
 * @param third Value for the float at 0x68C.
 */
extern "C" void func_00239B60(FieldClass152FE0* actor, float first, float second, float third);

/**
 * @brief Set or clear bit 0 of the actor byte at 0x69F.
 * @param actor Actor containing the flag byte.
 * @param enabled Nonzero to set the bit; zero to clear it.
 */
extern "C" void func_00239A10(FieldClass152FE0* actor, u32 enabled);

/** Counted command list with a timer. */
class FieldClass152FA0 : public FieldClass1502A0
{
public:
    FieldClass152FA0()
    {
        unk78 = 0;
    }

    /** @brief Destroy the command list. */
    virtual ~FieldClass152FA0();

    /**
     * @brief Test the timer and remaining node count.
     * @return One when the timer is active or nodes remain.
     */
    virtual s32 func_00239880();

    /** @brief Wait out the delay, then run the queued commands in order, removing each one that finishes. */
    virtual void update_nodes();

    float unk78;
};

class FieldResourceLoaderList;
class FieldListObject;
extern "C" {

/**
 * @brief Poll other loaders in reverse snapshot order until one reports released buffers.
 * @param owner Resource-loader list whose registered nodes are inspected.
 * @param excluded Loader whose buffers must be retained.
 * @return One when a loader reports released buffers, otherwise zero.
 */
u8 field_reclaim_loader_buffers(FieldResourceLoaderList* owner, FieldListObject* excluded);

/**
 * @brief Allow snapshot entry zero to load and request cancellation from later entries.
 * @param owner Resource-loader list to update; null or unregistered snapshot entries are skipped.
 */
void field_update_resource_loaders(FieldResourceLoaderList* owner);

/**
 * @brief Report the resource-loader list's node category.
 * @param owner List receiver; unused.
 * @return Always 12.
 */
s32 field_resource_loader_list_kind(const FieldResourceLoaderList* owner);

/**
 * @brief Request removal of registered loaders with the selected load kind.
 * @param list Loader list.
 * @param load_kind Load kind's low byte, or -1 to include every loader.
 */
void field_request_loader_removal(FieldResourceLoaderList* list, s16 load_kind);
#endif

/**
 * @brief Record a newly overlapping shape.
 * @param actor Field receiver.
 * @param shape Shape to record.
 * @return One for a new entry, otherwise zero.
 */
s32 func_00237420(struct FieldClass152F00* actor, struct FieldClass1505B0* shape);

/**
 * @brief Drop recorded shapes that were removed or disabled, then run the context's shape list for the actor and its
 * slot-19 handler.
 * @param actor Field receiver.
 * @param kind Shape evaluation kind; zero also allows the actor's own handler.
 * @return Bit 0 when a shape dispatched a command, bit 1 when the actor's handler fired.
 */
u8 func_002374D0(struct FieldClass152F00* actor, u8 kind);

/**
 * @brief Per-frame step run before the actor's slot and timer updates.
 * @param actor Actor to update.
 */
void func_00237B30(struct FieldClass152F00* actor);

/**
 * @brief Per-frame step run after the actor's timers: update both feet, then play a step sound for each foot that
 *        has just touched down.
 * @param actor Actor to update.
 * @return Whether a step sound was queued.
 */
bool func_00233950(struct FieldClass152F00* actor);

/**
 * @brief Remove every command with a code from a command list and release it.
 * @param sentinel Command list sentinel.
 * @param code Command code to remove.
 */
void func_00239720(struct FieldClass150060* sentinel, u32 code);

/**
 * @brief Make one of the actor's model nodes current: the one with the key, or with key -1 the last flagged one.
 * @param actor Actor to update.
 * @param key Node key, or -1.
 */
void func_00232360(struct FieldClass152F00* actor, u32 key);

/**
 * @brief Queue the actor's 0x2E animation on its command list, then switch the list to mode 2, pick the actor's idle
 * table and mark its player.
 * @param actor Actor to update.
 */
void func_00232730(FieldClass150EB0* actor);

typedef struct FieldObject22DD50 FieldObject22DD50;

/**
 * @brief Pass this object's float to its attached object.
 * @param object Receiver holding the float and attachment.
 * @return Always 1.
 */
s32 func_0022DD50(FieldObject22DD50* object);

typedef struct FieldObject2320D0 FieldObject2320D0;

typedef struct FieldObject31E30 FieldObject31E30;

/**
 * @brief Store a float on the receiver and its attached object when present.
 * @param object Receiver containing the float and optional attachment.
 * @param value Float to store.
 */
void func_00231E30(FieldObject31E30* object, float value);

typedef struct FieldObject232090 FieldObject232090;

/**
 * @brief Clamp a signed byte to 4, store it, and set the adjacent active bit.
 * @param object Receiver holding the byte and flag.
 * @param value Signed byte to store.
 */
void func_00232090(FieldObject232090* object, s8 value);

typedef struct FieldObject233470 FieldObject233470;

/**
 * @brief Forward the Boolean value to an attached list when present.
 * @param object Receiver holding the optional list pointer.
 * @param value Boolean value to forward.
 */
#ifdef __cplusplus
void func_002320D0(FieldObject2320D0* object, bool value);
#else
/* Boolean value passed through the C ABI. */
void func_002320D0(FieldObject2320D0* object, u8 value);
#endif

/**
 * @brief Update the receiver and forward the setting to its attached list.
 * @param object Receiver with an optional list.
 * @param enable Boolean setting to apply.
 * @param update Nonzero to store the setting on the receiver.
 */
#ifdef __cplusplus
void func_00232100(FieldObject2320D0* object, bool enable, s32 update);
#else
/* Boolean setting passed through the C ABI. */
void func_00232100(FieldObject2320D0* object, u8 enable, s32 update);
#endif

/**
 * @brief Initialize the field state when its check succeeds.
 * @param object Receiver to initialize.
 * @return 1 when initialized; otherwise 0.
 */
s32 func_00232A10(void* object);

/**
 * @brief Initialize the receiver's field state.
 * @param object Receiver to initialize.
 */
void func_00234110(void* object);

/**
 * @brief Store three floats when state bit 8 is clear, then set that bit.
 * @param object Receiver holding the state bit and float fields.
 * @param first Value for the float at 0x214.
 * @param second Value for the float at 0x20C.
 * @param third Value for the float at 0x210.
 */
void func_00233470(FieldObject233470* object, float first, float second, float third);

typedef struct FieldObject234B0 FieldObject234B0;

/**
 * @brief Clear the active bit, restore the prior state byte, and update the receiver when allowed.
 * @param object Receiver holding the flags and aligned vector.
 */
void func_002334B0(FieldObject234B0* object);

typedef struct FieldObject232640 FieldObject232640;

/**
 * @brief Select the field table from the receiver's mode and clear its state when bit 2 is absent.
 * @param object Receiver holding the table and mode bit.
 * @param flags Bits controlling whether to update it.
 */
void func_00232640(FieldObject232640* object, u8 flags);

/**
 * @brief Enter state 3, store the supplied flags and float, and update the field table when bit 2 is clear.
 * @param object Receiver holding the state, flags, float, and table.
 * @param flags New flag byte.
 * @param value New float value.
 */
void func_00232690(FieldObject232640* object, u8 flags, float value);

/**
 * @brief Reset the attached field state and select the table for the receiver's mode.
 * @param object Receiver to reset.
 */
void func_00233660(FieldObject232640* object);

/**
 * @brief Store a state word, then clear attached fields when it is 255.
 * @param object Receiver holding the state and optional attachment.
 * @param state State word to store.
 */
void func_002336B0(FieldObject232640* object, s32 state);

typedef struct FieldObject32710 FieldObject32710;
typedef struct FieldObject32710Result FieldObject32710Result;

/**
 * @brief Return the attached object's target when one is present.
 * @param object Receiver holding the optional attachment at 0x588.
 * @return Attached target pointer, or null when there is no attachment.
 */
FieldObject32710Result* func_00232710(FieldObject32710* object);

/**
 * @brief Run the field update and report whether it succeeds.
 * @param object Receiver to update.
 * @param key Load key passed through to the base load.
 * @return 1 when the update succeeds; otherwise 0.
 */
s32 func_00239B80(void* object, s32 key);

/**
 * @brief Load the 'CHAR' model of every alternative model node, then make sure the actor's own model has a flagged
 * node, refresh the actor and parent its transform to the field root's.
 * @param object Actor to update.
 * @param key Load key passed through to the base load.
 * @return 1 on success, 0 when the actor is not ready or the node can't be allocated.
 */
s32 func_002351F0(void* object, s32 key);

/**
 * @brief Release the object stored at offset 0x548 through its virtual handler at vtable offset 0x10, then clear the field.
 * @param object Receiver owning the stored object.
 */
void func_00233620(void* object);

/**
 * @brief Create and register the object stored at offset 0x548 when the current state permits it.
 * @param object Receiver owning the stored object.
 */
void func_00234000(void* object);

/**
 * @brief Submit a newly allocated request for the actor when its state bits permit, then update those bits.
 * @param actor Actor whose state bits are checked and updated.
 * @param flag Nonzero to give the request a pseudo-random bit.
 */
void func_002379A0(FieldClass152F00* actor, s32 flag);

typedef struct FieldObject152EB0 FieldObject152EB0;

/**
 * @brief Report the fixed category for this object.
 * @param object Receiver.
 * @return Always 9.
 */
s32 func_00231110(FieldObject152EB0* object);

/**
 * @brief Detach this object and add it to the resident object queue.
 * @param object Object to detach and queue.
 */
void func_00231120(FieldObject152EB0* object);

typedef struct FieldObject1530A0 FieldObject1530A0;

/**
 * @brief Detach this object and add it to the resident object queue.
 * @param object Object to detach and queue.
 */
void func_0023A6E0(FieldObject1530A0* object);

#ifdef __cplusplus
}

/**
 * Partial 28-byte resource request, with vtable D_1530C0 in main data. Its
 * vtable pointer follows its data at offset 0x18.
 */
class FieldResourceRequest
{
public:
    /** @brief Clear request state without releasing storage or changing the capacity. */
    void reset_request()
    {
        file_key = -1;
        buffer_base = 0;
        request_address = 0;
        unk16_0 = 0;
        unk16_1 = 1;
        unk08_0 = 0;
        unk16_2 = 0;
        slot_index = 0;
        kind = 0;
    }

    /** @brief Reset request state with buffer ownership enabled. */
    FieldResourceRequest()
    {
        reset_request();
    }

    u32 byte_capacity;
    u32 buffer_base;
    u8 unk08_0 : 1;
    u8 unk08_1_7 : 7;
    u8 unk09[3];
    s32 file_key;
    u32 request_address;
    u8 slot_index;
    u8 kind;
    u8 unk16_0 : 1;
    u8 unk16_1 : 1;
    u8 unk16_2 : 1;
    u8 unk16_3_7 : 5;
    u8 unk17;

    /** @brief Release the buffer through its virtual handler, then reset the request. */
    void release()
    {
        release_buffer();
        reset_request();
    }

    /**
     * @brief Return the buffer address, aligned to 128 bytes unless bit 0
     *        at offset 8 or bit 2 at offset 0x16 is set.
     * @return The raw or aligned buffer address.
     */
    u32 buffer_address() const
    {
        if (unk08_0 || unk16_2)
        {
            return buffer_base;
        }

        return (buffer_base + 0x7F) & ~0x7F;
    }

    /**
     * @brief Set the record's byte capacity, rounded up to a 2048-byte block.
     * @param capacity Requested capacity in bytes.
     */
    void set_capacity(u32 capacity)
    {
        byte_capacity = (capacity + 0x7FF) & ~0x7FF;
    }

    /**
     * @brief Free the buffer when this request owns it.
     * @return One if the buffer was freed, otherwise zero.
     */
    virtual s32 release_buffer();
};

/** Map effect a field map runs once per frame, with vtable D_152ED0 in main data. */
class FieldMapEffect
{
public:
    /** @brief Advance the effect by a frame; the base effect does nothing. */
    virtual void update();
};
#endif

#endif
