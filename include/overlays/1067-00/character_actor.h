#ifndef SO3_OVERLAYS_1067_00_CHARACTER_ACTOR_H
#define SO3_OVERLAYS_1067_00_CHARACTER_ACTOR_H

#include "types.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/event_shapes.h"

#ifdef __cplusplus
class FieldClass152F00;
struct FieldListAC;
struct FieldObject152EB0;
struct FieldObject2320D0;
struct FieldObject232640;
struct FieldObject234B0;
struct FieldObject32710;
struct FieldObject32710Result;
struct FieldState634;
struct FieldState820;
struct FieldStateAD;
struct FieldVec4A;
struct FieldVec4B;
#else
typedef struct FieldClass152F00 FieldClass152F00;
typedef struct FieldListAC FieldListAC;
typedef struct FieldObject152EB0 FieldObject152EB0;
typedef struct FieldObject2320D0 FieldObject2320D0;
typedef struct FieldObject232640 FieldObject232640;
typedef struct FieldObject234B0 FieldObject234B0;
typedef struct FieldObject32710 FieldObject32710;
typedef struct FieldObject32710Result FieldObject32710Result;
typedef struct FieldState634 FieldState634;
typedef struct FieldState820 FieldState820;
typedef struct FieldStateAD FieldStateAD;
typedef struct FieldVec4A FieldVec4A;
typedef struct FieldVec4B FieldVec4B;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Update target flags for marked list entries.
 * @param object List owner.
 * @param value Selects whether to clear or set the flag.
 */
void func_00206200(FieldListAC* object, bool value);
#ifdef __cplusplus
}
#endif

#ifndef __cplusplus

/**
 * @brief Check whether the field state can be initialized.
 * @param object Receiver to check.
 * @return Nonzero when initialization succeeds.
 */
s32 func_00202620(void* object);

/**
 * @brief Update flags for marked list entries.
 * @param object List owner.
 * @param value Boolean value passed through the C ABI.
 */
void func_00206200(void* object, u8 value);
#endif
#ifdef __cplusplus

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
#endif
#ifdef __cplusplus
extern "C" {
#endif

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
#ifdef __cplusplus
void func_00232100(FieldObject2320D0* object, bool enable, s32 update);
#endif
#ifndef __cplusplus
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
 * @brief Clear the active bit, restore the prior state byte, and update the receiver when allowed.
 * @param object Receiver holding the flags and aligned vector.
 */
void func_002334B0(FieldObject234B0* object);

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

/**
 * @brief Return the attached object's target when one is present.
 * @param object Receiver holding the optional attachment at 0x588.
 * @return Attached target pointer, or null when there is no attachment.
 */
FieldObject32710Result* func_00232710(FieldObject32710* object);

/**
 * @brief Load the 'CHAR' model of every alternative model node, then make sure the actor's own model has a flagged
 * node, refresh the actor and parent its transform to the field root's.
 * @param object Actor to update.
 * @param key Load key passed through to the base load.
 * @return 1 on success, 0 when the actor is not ready or the node can't be allocated.
 */
s32 func_002351F0(void* object, s32 key);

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

/**
 * @brief Bind the look-at helper to an actor and find the actor's head and spine entries.
 * @param look Look-at helper.
 * @param actor Actor whose entries to find; falls back to the neck when there is no spine entry.
 */
void func_0028F690(FieldLookAt588* look, FieldClass150EB0* actor);

/**
 * @brief Construct the blend state for an actor.
 * @param blend Storage for the 0x80-byte state.
 * @param actor Owning actor.
 * @return The constructed state.
 */
FieldState28F8F0* func_0028FFD0(FieldState28F8F0* blend, FieldClass150EB0* actor);

/**
 * @brief Turn the actor's head (and spine) toward the look-at target, adding any nod or shake gesture.
 * @param look Look-at helper to update.
 */
void func_0028E890(FieldLookAt588* look);

/**
 * @brief Advance the blend state by a frame: move both coordinate pairs and apply them, pass the stored value to the
 * child, run the blink weight and pick the eye cell.
 * @param blend Blend state to update.
 */
void func_0028F970(FieldState28F8F0* blend);

/**
 * @brief Store the cell the face state's mode, row, expression and blink stage select into its target.
 * @param face Face state to update; does nothing without a target.
 */
void func_002900A0(struct FieldState5A0* face);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** Shape the actor currently overlaps, with its still-touching flag. */
struct FieldShapeContact
{
    struct FieldClass1505B0* shape;
    u8 active;
    u8 unk05[3];
};

/** Lib-heap record in one of FieldClass152F00's four slots at unk494. */
struct FieldClass152F00Slot
{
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

    /** @brief Start with no entry, no child and the flag clear. */
    FieldClass152F00Slot()
    {
        entry = 0;
        child = 0;
        unk40_0 = 0;
        unk3c = 0;
    }

    u8 unk00[0x10];
    FieldVec4A unk10;
    FieldClass152F00* owner;
    void* transform;
    void* entry;
    void* child;
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    u8 unk40_0 : 1;
    u8 unk40_1_7 : 7;
    u8 unk41[0xF];
};

/**
 * Partial FieldClass150EB0 with one more virtual slot, with vtable D_152F00 in
 * main data. Its constructor (func_00238940) sets type bit 0x8 in unk78.
 */
class FieldClass152F00 : public FieldClass150EB0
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

    /** @brief Initialize the inherited actor and its resource state. */
    FieldClass152F00();

    /** @brief Destroy the object. */
    virtual ~FieldClass152F00();

    /** @brief Clear the parent link, release the motion state, child and resources, free the slots, then release the base. */
    virtual void func_001DD7B0();

    /**
     * @brief Test whether the object may act now.
     * @return True when it may.
     */
    virtual bool func_00204420();

    /**
     * @brief Start the actor: unless it is held, run the base start, mark it started and set up its motion;
     * a held actor only clears its first two state bits.
     * @return Zero when the base start fails, otherwise one.
     */
    virtual s32 func_00205140();

    /**
     * @brief Run the base handler, then pass the argument on to the attached object at offset 0x548.
     * @param arg Argument passed through.
     */
    virtual void func_00204EC0(void* arg);

    /**
     * @brief Take the base ground height, then track the ground ahead of the actor and the slope towards it.
     * @return Ground height.
     */
    virtual float func_00227840();

    /** @brief Update the actor. */
    virtual void update();

    /** @brief Refresh the attachments, then the child objects while the object may act. */
    virtual void func_001DE3B0();

    /**
     * @brief Run FieldClass152430's handler, then take the actor's ground position and pending pose, and unless flag
     * 0x20 is set, turn towards the focus actor over a quarter second.
     */
    virtual void func_002270D0();

    /**
     * @brief Run FieldClass152430's handler, then copy the vector to offset 0x530.
     * @param value Vector to copy.
     */
    virtual void func_00205710(const FieldVec4A* value);

    /**
     * @brief Reload the actor's resource, then reset its state flags.
     * @return Zero when the resource could not be loaded, otherwise one.
     */
    virtual s32 func_002378E0();

    FieldVec4A unk3c0;
    FieldVec4A unk3d0;
    FieldVec4A unk3e0;
    FieldClass1502A0 unk3f0;
    u32 unk468;
    float unk46c;
    float unk470;
    float unk474;
    float unk478;
    float unk47c;
    float unk480;
    float unk484;
    float unk488;
    float unk48c;
    float unk490;
    FieldClass152F00Slot* unk494[4];
    s8 slot_count;
    u8 unk4a5_0 : 1;
    u8 unk4a5_1 : 1;
    u8 unk4a5_2 : 1;
    u8 unk4a5_3 : 1;
    u8 unk4a5_4 : 1;
    u8 unk4a5_5 : 1;
    u8 unk4a5_6 : 1;
    u8 unk4a5_7 : 1;
    u8 unk4a6[2];
    FieldShapeContact unk4a8[8];
    u8 unk4e8[8];
    FieldVec4A unk4f0;
    FieldVec4B unk500;
    FieldVec4A unk510;
    FieldVec4B unk520;
    FieldVec4B unk530;
    float unk540;
    float unk544;
    FieldListObject* unk548;
    float unk54c;
    float unk550;
    float unk554;
    float unk558;
    float unk55c;
    float unk560;
    float unk564;
    float unk568;
    float unk56c;
    float unk570;
    float unk574;
    u32 unk578;
    void* unk57c;
    void* unk580;
    FieldState28F8F0* unk584;
    void* unk588;
    void* unk58c;
    void* unk590[4];
    FieldState5A0* unk5a0;
    void* unk5a4[6];
    float unk5bc;
    s32 unk5c0;
    u8 unk5c4;
    u8 unk5c5;
    u8 unk5c6;
    u8 unk5c7;
    u8 unk5c8;
    u8 unk5c9;
    u8 unk5ca;
    u8 unk5cb;
    u8 unk5cc;
    u8 unk5cd_0 : 1;
    u8 unk5cd_1 : 1;
    u8 unk5cd_2 : 1;
    u8 unk5cd_3 : 1;
    u8 unk5cd_4 : 1;
    u8 unk5cd_5 : 1;
    u8 unk5cd_6_7 : 2;
};

/** Map effect a field map runs once per frame, with vtable D_152ED0 in main data. */
class FieldMapEffect
{
public:
    /** @brief Advance the effect by a frame; the base effect does nothing. */
    virtual void update();
};
#endif

/**
 * @brief Dot product of two vectors' xyz parts.
 * @param left First vector.
 * @param right Second vector.
 * @return Dot product.
 */
static inline float dot_xyz(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4A dot;
    vu0_dot_xyz(&dot, &left, &right);
    return dot.x;
}

/**
 * @brief Replace a point with the track curve's point just before its end, when the track has a curve.
 * @param track Track to read.
 * @param point Receives the point.
 */
static inline void track_end_point(FieldClass15B950* track, FieldVec4B& point)
{
    if (track->unk78)
    {
        point = track->unk78->func_slot80(track->unk80 - 0.01f);
    }
}

#endif
