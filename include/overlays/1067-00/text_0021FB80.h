#ifndef SO3_OVERLAYS_1067_00_TEXT_0021FB80_H
#define SO3_OVERLAYS_1067_00_TEXT_0021FB80_H

#include "types.h"
struct FieldClass151510;
struct FieldVec4B;
#ifdef __cplusplus
#include "overlays/1067-00/text_002DBC50.h"
#endif
#include "overlays/1067-00/text_0021DB80.h"
#include "overlays/1067-00/text_002607B0.h"

/** Partial resident state with a scalar at offset 0x5FC and flags at offsets 0x6D2-0x6D3. */
typedef struct FieldObject220150
{
    u8 unk00[0x5FC];
    float value;
    u8 unk600[0xD2];
    u8 unk6D2_0_5 : 6;
    u8 unk6D2_6 : 1;
    u8 unk6D2_7 : 1;
    u8 unk6D3_0 : 1;
    u8 unk6D3_1 : 1;
    u8 unk6D3_2 : 1;
    u8 unk6D3_3_7 : 5;
} FieldObject220150;

#ifdef __cplusplus
#include "overlays/1067-00/text_00207AF0.h"

class FieldClass152410;
class LibCamera;
class LibTransform;
class LibTransformOwner;
class LibListObject;
class LibClass1788B0;
#endif

#ifdef __cplusplus
/** One saved key of FieldClass15B890's vector and scalar tracks. */
class FieldClass15B890Key
{
public:
    FieldClass15B890Key()
    {
    }

    FieldVec4B value;
    FieldVec4B first;
    FieldVec4B second;
    float key;
    float scalar;
    u8 unk38[8];
};

/** Partial 0xA0-byte list owner with a scalar track and table D_15B890. */
class FieldClass15B890 : public FieldClass15B950
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Rebuild both tracks from the saved keys, then free the saved keys. */
    void func_002DBC50();

    /** @brief Save both tracks' keys, then release both tracks. */
    void func_002DBDC0();

    /** @brief Clear the scalar track and record array and set the default scale. */
    FieldClass15B890()
    {
        unk90 = 0;
        unk94 = 1.0f;
        unk9e_0 = 0;
        unk98 = 0;
    }

    u8 unk8c[4];
    FieldClass177C70* unk90;
    float unk94;
    FieldClass15B890Key* unk98;
    s16 unk9c;
    u8 unk9e_0 : 1;
    u8 unk9e_1_7 : 7;
    u8 unk9f;

    /** @brief Release the scalar track and record array, then destroy the list. */
    virtual ~FieldClass15B890();

    /** @brief Clear the listed nodes and release both owned tracks. */
    virtual void func_002DDA70();

    /**
     * @brief Build the scalar track and append the listed vectors.
     * @param key Running sort value, advanced by 100 for each node.
     */
    virtual void func_002DD7B0(float* key);

    /**
     * @brief Step the output toward the track position, advancing the track time while the target is in reach.
     * @param output Current position; replaced by the step to take.
     * @param keep_height Zero to ignore the height difference.
     * @return True when a one-shot track finished.
     */
    virtual bool func_002DD5F0(FieldVec4B* output, s32 keep_height);
};
#endif

#ifdef __cplusplus
extern "C" {

/**
 * @brief Set bit 4 at offset 0x370 and reattach both motion states to the camera.
 * @param owner Field context owner.
 */
void func_00226340(FieldClass152410* owner);

/**
 * @brief Set two bounds and optionally select a named entry.
 * @param object Context receiver.
 * @param name Optional entry name.
 * @param first First bound.
 * @param second Second bound.
 */
void func_00225150(void* object, const char* name, float first, float second);

/**
 * @brief Create or update the attached range object.
 * @param object Context receiver.
 * @param value Range selection.
 * @param duration Transition duration.
 */
void func_00225550(void* object, u32 value, float duration);

#endif

/**
 * @brief Store four floats in an aligned vector.
 * @param vector Vector to update.
 * @param first First component.
 * @param second Second component.
 * @param third Third component.
 * @param fourth Fourth component.
 * @return The supplied vector.
 */
FieldVector2624* func_00221430(FieldVector2624* vector, float first, float second, float third, float fourth);

/**
 * @brief Return the receiver's heading.
 * @param object Field receiver.
 * @return Heading in radians.
 */
float func_002273B0(struct FieldClass151510* object);

/**
 * @brief Apply a vector with the supplied scale.
 * @param object Field receiver.
 * @param vector Vector to apply.
 * @param scale Application scale.
 */
void func_00227740(struct FieldClass151510* object, const struct FieldVec4B* vector, float scale);

/**
 * @brief Invoke the receiver's virtual handler at vtable offset 0x20, passing its word at offset 0x74.
 * @param object Receiver of the virtual call.
 */
void func_00227130(void* object);

/**
 * @brief Apply an aligned vector to the field receiver using the supplied float.
 * @param object Receiver to update.
 * @param vector Aligned vector to copy.
 * @param scale Float used by the update.
 */
void func_002274F0(void* object, const FieldVector2624* vector, float scale);

/**
 * @brief Build a four-float value, pass it through the library helper, and copy it to output.
 * @param unused0 Unused first argument.
 * @param unused1 Unused second argument.
 * @param output Destination for the four floats.
 */
void func_002276F0(void* unused0, void* unused1, float* output);

/**
 * @brief Set two state bits and a float when the receiver allows the update.
 * @param object Receiver with state bytes at offsets 0x6D2 and 0x6D3.
 * @param flag Value stored in bit 7 at offset 0x6D2.
 */
void func_00220150(void* object, s32 flag);

typedef struct FieldObject228E0 FieldObject228E0;
typedef struct FieldObject224E50 FieldObject224E50;

/**
 * @brief Initialize the receiver and poll it until the helper returns nonzero.
 * @param object Receiver to initialize and poll.
 */
void func_002227F0(void* object);

/**
 * @brief Set state from the current resident table record.
 * @param object Receiver whose state byte is updated.
 */
void func_002228E0(FieldObject228E0* object);

typedef struct FieldObject22CC0 FieldObject22CC0;

/**
 * @brief Process the receiver when its field flag is clear and context data is present.
 * @param object Receiver to process.
 * @return Helper result, or zero when the receiver is ineligible.
 */
s32 func_00222CC0(FieldObject22CC0* object);

/**
 * @brief Clear the actor's 0x200 and 0x200000 flags, mark its linked object and enable it.
 * @param actor Actor to update.
 */
void func_00222EF0(FieldClass150EB0* actor);

/**
 * @brief Detach an object and queue it for removal.
 * @param object Object to remove.
 */
void func_00224CE0(void* object);


/**
 * @brief Copy a 17-byte operand record and select the resident receiver.
 * @param object Receiver selected by the resident state.
 * @param source Packed operand record to retain.
 * @param flags Flags retained with the record.
 * @return Always one.
 */
s32 func_00225790(void* object, const void* source, u32 flags);

/**
 * @brief Update the actor heading, optionally interpolating it.
 * @param actor Actor whose orientation to update.
 * @param heading Heading in radians.
 * @param duration Interpolation duration; zero updates immediately.
 */
void func_00227610(struct FieldClass151510* actor, float heading, float duration);

typedef struct FieldObject152410 FieldObject152410;

/**
 * @brief Report the fixed category for this object.
 * @param object Receiver.
 * @return Always 2.
 */
s32 func_00224FC0(FieldObject152410* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00224C30(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00224CD0(void* object);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
/**
 * Partial FieldClass151510 with 13 more virtual slots, with vtable D_152430 in
 * main data. Its constructor sets type bit 0x2 in unk78.
 * Overrides of earlier slots other than slots 9 and 15 are not declared yet.
 */
class FieldClass152430 : public FieldClass151510
{
public:
    /** @brief Initialize the actor fields and its embedded command list. */
    FieldClass152430();

    /** @brief Keep the current position as the previous one and clear the velocity. */
    void begin_motion_frame()
    {
        unk170 = unk20;
        unk190 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    }

    /** @brief Destroy the object. */
    virtual ~FieldClass152430();

    /** @brief Detach the actor and every actor attached to it, then run the base handler. */
    virtual void func_001DD7B0();

    /** @brief Advance the actor. */
    virtual void update();

    /**
     * @brief Load the actor resource through the base, make sure the motion list exists and apply the actor's
     *        'ATRC' resource.
     * @param key Resource key, or -1.
     * @return One on success, zero otherwise.
     */
    virtual s32 func_00204A10(s32 key);

    /**
     * @brief Run the base handler.
     * @param other Other object.
     * @return Status result.
     */
    virtual s32 func_00204480(void* other);

    /** @brief Mark the actor unloaded. */
    virtual void func_00204E40();

    /**
     * @brief Run the base handler, reattach the actor to its parent and rebuild the saved motion tracks.
     * @return One on success, zero when the base handler or the reattachment fails.
     */
    virtual s32 func_00205140();

    /**
     * @brief Test the inherited gate while flag bit 5 at offset 0x8C is clear.
     * @return True when both conditions pass.
     */
    virtual bool func_00204420();

    /**
     * @brief Optionally copy a vector to offset 0x20, then update the vectors at offsets 0x170-0x190.
     * @param value Vector to copy, or null to keep the current one.
     */
    virtual void func_00205710(const FieldVec4A* value);

    /** @brief Apply the motion step, settle on the ground or follow the carrier, then sync the transform. */
    virtual void func_001DE3B0();

    /**
     * @brief Return the default result for slot 19.
     * @return Always zero.
     */
    virtual s32 func_00203990();

    /**
     * @brief Query the scene's ground height under the actor, from 25 units higher while bit 0x100 is set.
     * @return Ground height.
     */
    virtual float func_00227840();

    /** @brief Copy the vector at offset 0x20 to offset 0x170 and set offset 0x190 to (0, 0, 0, 1). */
    virtual void func_001DE3D0();

    /**
     * @brief Default query that reports nothing: clear the result and return zero.
     * @param first Unused.
     * @param second Unused.
     * @param third Unused.
     * @param fourth Unused.
     * @param fifth Unused.
     * @param result Receives zero.
     * @return Always zero.
     */
    virtual s32 func_002039A0(s32 first, s32 second, s32 third, s32 fourth, s32 fifth, s32* result);

    /** @brief Virtual handler slot 23. */
    virtual void func_00227CC0();

    /** @brief Default handler that performs no work. */
    virtual void func_001DE3C0();

    /** @brief Clear bit 0x40 of the flags at 0x204. */
    virtual void func_001FED00();

    /**
     * @brief Default scalar-setting handler.
     * @param setting Setting to ignore.
     * @param value Scalar to ignore.
     */
    virtual void func_002039B0(u8 setting, float value);

    /**
     * @brief Copy the vector at 0x20 to 0x170, set the vectors at 0x180 and 0x190 to (0, 0, 0, 1), clear 0x1F0
     * and flag bit 0, then call slot 30.
     */
    virtual void func_00228DD0();

    /**
     * @brief Virtual handler slot 28.
     * @param flags Flag word; bit 0 and the remaining bits select different updates.
     */
    virtual void func_00226C10(u32 flags);

    /**
     * @brief Test whether the actor is moving.
     * @return True when the vector at offset 0x180 is nonzero.
     */
    virtual bool func_002039C0() const;

    /** @brief Virtual handler slot 30. */
    virtual void func_00203A30();

    /** @brief Jump the field script to the actor's script offset with its event packet, then set flag 0x40. */
    virtual void func_002270D0();

    u8 unk210[0xD0];
    u8 unk2e0;
    s8 unk2e1;
    u8 unk2e2_0 : 1;
    u8 unk2e2_1_7 : 7;
};

/** Actor command list retaining its owning receiver. */
class FieldClass152E50 : public FieldClass152FA0
{
public:
    virtual ~FieldClass152E50();

    /**
     * @brief Test the timer and remaining nodes, ignoring a lone command 0x100AB.
     * @return One when the timer is active or a node other than a lone 0x100AB command remains.
     */
    virtual s32 func_00239880();

    FieldClass152430* unk7c;
};

/** Partial base actor; the native constructor is 0x0024E420. */
class FieldClass1535B0 : public FieldClass152430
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

    /** @brief Initialize the inherited actor and named-object state. */
    FieldClass1535B0();

    virtual ~FieldClass1535B0();

    /** @brief Hand the bound object's word at 0x208 to the target, destroy the bound object, then run the base. */
    virtual void func_001DD7B0();

    /** @brief Per-frame actor update. */
    virtual void update();

    /** @brief Do nothing. */
    virtual void func_00204210();

    /**
     * @brief Report whether the actor can be shown: the scene has a current object with a model and the actor has
     *        its entries and target.
     * @return True when all four are present.
     */
    virtual bool func_00204420();

    /** @brief Step the actor's motion toward its target and apply it. */
    virtual void func_001DE3D0();

    /** @brief Run the base handler, then hand on and destroy the bound object and clear the target. */
    virtual void func_00204E40();

    /**
     * @brief Override of virtual slot 0x30.
     * @return Handler result.
     */
    virtual s32 func_00205140();

    /**
     * @brief Run the base handler with an optional new value at offset 0x88, then refresh the bound target.
     * @param arg New value, or -1 to keep the current one.
     */
    virtual void func_00204EC0(void* arg);

    /**
     * @brief Save the hidden state if asked, then show or hide the bound target.
     * @param enable Nonzero shows the target.
     * @param update Nonzero stores the hidden state in bit 5 at offset 0x8C.
     */
    virtual void func_00204370(u8 enable, s32 update);

    /** @brief Base handler for virtual slot 0x3C. */
    virtual void func_001DE3B0();

    /**
     * @brief Switch to state 3 with a new value, keeping the old state.
     * @param setting New value.
     * @param value Unused.
     */
    virtual void func_002039B0(u8 setting, float value);

    /**
     * @brief Apply flags to the bound target's scene entry.
     * @param flags Flags passed to the shared handler.
     */
    virtual void func_00226C10(u32 flags);

    /**
     * @brief Bind a transform: follow it with a new transform of this actor's own, reset that one, and create the
     *        shape list if there is none.
     * @param target Transform to follow.
     */
    virtual void func_0024D730(LibTransform* target);

    /**
     * @brief Bind a named resident object and copy its transform.
     * @param name Object name.
     * @return One when found, zero otherwise.
     */
    s32 func_0024D1C0(const char* name);

    FieldVec4A unk2f0;
    u8 unk300[0x10];
    LibTransform* unk310;
    void* unk314;
    void* unk318;
    float unk31c;
    char unk320[0x11];
    u8 state;
    u8 previous_state;
    u8 state_value;
    u8 unk334_0 : 1;
    u8 unk334_1 : 1;
    u8 unk334_2 : 1;
    u8 unk334_3_7 : 5;
};

/** Partial object whose vector at 0x220 an actor at its offset 0x310 copies its own vector into. */
struct FieldVectorTarget220
{
    u8 unk00[0x208];
    class LibTransform* parent_transform;
    u8 unk20c[4];
    void* unk210;
    u8 unk214[0xC];
    FieldVec4B unk220;
};

/** 0x3D0-byte actor derived from the native 0x340-byte base. */
class FieldClass155580 : public FieldClass1535B0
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

    /** @brief Set the actor category and clear its transition state. */
    FieldClass155580()
    {
        unk78 |= 0x1000;
        unk348 = 0.0f;
        unk3a4 = 0;
        unk3c0 = 0;
        unk3c4 = 0;
        unk3a0 = 0;
        unk3b0 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        unk350_0 = 0;
        unk350_1 = 0;
    }

    virtual ~FieldClass155580();

    /** @brief Release through the base, restore the target's saved word and release both attached objects. */
    virtual void func_001DD7B0();

    /** @brief Run the base update, keep the attached transform on the followed object and step the value at 0x340. */
    virtual void update();

    /** @brief Run the base handler, detach the light, release the attached transform and flag the light for reattaching. */
    virtual void func_00204E40();

    /**
     * @brief Reattach the light when flagged, run the base handler, then refresh the attached transform.
     * @return Zero when the base handler fails, otherwise one.
     */
    virtual s32 func_00205140();

    /**
     * @brief Copy the vector at 0x50 to the target object's vector at 0x220.
     * @param arg Unused.
     */
    virtual void func_00204EC0(void* arg);

    /** @brief Copy the value at 0x340 into the target's vector at 0x220, then run the base handler. */
    virtual void func_001DE3B0();

    /**
     * @brief Bind a transform through the base, take its position and the target's vector once, then copy the
     *        target's vector into this actor.
     * @param target Transform to follow.
     */
    virtual void func_0024D730(LibTransform* target);

    float unk340;
    float unk344;
    float unk348;
    float unk34c;
    u8 unk350_0 : 1;
    u8 unk350_1 : 1;
    u8 unk350_2_7 : 6;
    u8 unk351[0xF];
    FieldVec4A unk360;
    FieldVec4A unk370;
    float unk380;
    float unk384;
    float unk388;
    u8 unk38c[4];
    float unk390;
    u8 unk394[0xC];
    LibTransform* unk3a0;
    FieldClass150F90* unk3a4;
    u8 unk3a8[8];
    FieldVec4A unk3b0;
    void* unk3c0;
    LibTransform* unk3c4;
};

/** Field input object with eight transient control words. */
class FieldInputState : public FieldListObject
{
public:
    FieldInputState()
    {
    }

    virtual ~FieldInputState();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    virtual void func_001DD7B0();

    /** @brief Update this registered object. */
    virtual void update();

    /**
     * @brief Clear transient button masks.
     * @param unused Unused reset argument.
     */
    void clear(s32 unused);

    u32 button_masks[8];
    s32 axes[4];
};

/** Field context owner with an owned child and an initial position. */
class FieldClass152410 : public FieldListObject
{
public:
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    FieldClass152410();

    /** @brief Destroy the object. */
    virtual ~FieldClass152410();

    /** @brief Detach and delete the child, then detach this object and queue it for release. */
    virtual void func_001DD7B0();

    u8 unk14[0x1C];
    FieldClass1514D0 unk30;
    FieldClass151460 unk250;
    u8 unk2e0[0x20];
    FieldListObject* unk300;
    u8 unk304[8];
    LibCamera* camera;
    LibTransform* transform;
    u8 unk314[0x5C];
    u8 unk370_0_3 : 4;
    u8 unk370_4 : 1;
    u8 unk370_5_7 : 3;
    u8 unk371[0xF];
};

/** 0x300-byte actor whose scalar track is retained at offset 0x144. */
class FieldClass1570D0 : public FieldClass152430
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Set the actor flags and create its scalar track. */
    FieldClass1570D0()
    {
        unk78 |= 0x2000;
        unk204 |= 0x2 | 0x4 | 0x8;
        unk144 = new FieldClass15B890;
        unk2f0 = 0;
        unk2e0 = 1;
    }

    virtual ~FieldClass1570D0();

    /**
     * @brief Report the stored moving flag.
     * @return Flag at offset 0x2F0.
     */
    virtual bool func_002039C0() const;

    /**
     * @brief Start moving along the scalar track.
     * @param setting Unused.
     * @param value Unused.
     */
    virtual void func_002039B0(u8 setting, float value);

    /**
     * @brief Create the scalar track if it is missing and clear the two low flags at offset 0x8C, without loading.
     * @return Always one.
     */
    virtual s32 func_00205140();

    /** @brief Save the position and, while moving, take the scalar track's next step as the velocity. */
    virtual void func_001DE3D0();

    bool unk2f0;
};

class FieldClass1502E0;
struct FieldState28F8F0;

/**
 * @brief Attach the actor to a parent object.
 * @param actor Actor to attach.
 * @param parent Parent object, or null to detach.
 * @param name Optional attachment point name.
 * @param force Nonzero to reattach to the current parent.
 * @param keep_offset Nonzero to keep the actor's current offset.
 */
extern "C" s32 func_00226CC0(FieldClass152430* actor, FieldFlaggedListObject* parent, const char* name, s32 force,
                             s32 keep_offset);

/**
 * @brief FieldClass152430's slot 0x24 handler (func_00204E40 override), called directly by derived overrides.
 * @param actor Actor to release.
 */
extern "C" void func_00227310(FieldClass152430* actor);

/** Actor sub-object at 0x5A0 that picks a cell for its target from a mode, a row and an expression. */
struct FieldState5A0
{
    struct FieldCellTarget* target;
    float timer;
    u8 mode;
    u8 unk09;
    u8 unk0a;
    u8 stage;
    u8 unk0c;
    u8 unk0d_0 : 1;
    u8 unk0d_1 : 1;
    u8 unk0d_2_7 : 6;
};

/**
 * Partial FieldClass152430 with four more virtual slots, with vtable D_150EB0
 * in main data. Its constructor (func_002036F0, in text_00202240) sets type
 * bit 0x4 in unk78. It is declared here because it derives from
 * FieldClass152430.
 */
class FieldClass150EB0 : public FieldClass152430
{
public:
    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Destroy the object. */
    virtual ~FieldClass150EB0();

    /** @brief Advance the actor and its lists, then start the pending animation once its resource is loaded. */
    virtual void update();

    /** @brief Mark the actor unloaded, keep its current animation node for the reload and delete its lists. */
    virtual void func_00204E40();

    /**
     * @brief Virtual handler slot 32.
     * @param arg0 First argument whose meaning is not yet known.
     * @param arg1 Second argument whose meaning is not yet known.
     * @param value Float argument whose meaning is not yet known.
     */
    virtual void func_00202CF0(void* arg0, void* arg1, float value);

    /**
     * @brief Update the movement state word; the base actor leaves it unchanged.
     * @param state Movement state word.
     */
    virtual void func_00203500(s32* state);

    /** @brief Reset actor state using its selected resource key. */
    virtual void func_00202580();

    /**
     * @brief Store the word at offset 0x3B4.
     * @param value Word to store.
     */
    virtual void func_00200110(u32 value);

    u8 unk2f0[0x18];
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
    u32 unk3a8;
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

/**
 * Partial FieldClass150EB0 with one more virtual slot, with vtable D_152F00 in
 * main data. Its constructor (func_00238940, in text_0022DC70) sets type bit
 * 0x8 in unk78. It is declared here because it derives from FieldClass152430.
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

    /** @brief Virtual handler slot 2. */
    virtual void func_001DD7B0();

    /**
     * @brief Test whether the object may act now.
     * @return True when it may.
     */
    virtual bool func_00204420();

    /**
     * @brief Run the base handler, then pass the argument on to the attached object at offset 0x548.
     * @param arg Argument passed through.
     */
    virtual void func_00204EC0(void* arg);

    /** @brief Refresh the attachments, then the child objects while the object may act. */
    virtual void func_001DE3B0();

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

    u8 unk3c0[0x10];
    FieldVec4A unk3d0;
    FieldVec4A unk3e0;
    FieldClass1502A0 unk3f0;
    u32 unk468;
    float unk46c;
    float unk470;
    u32 unk474;
    float unk478;
    float unk47c;
    u8 unk480[8];
    float unk488;
    float unk48c;
    float unk490;
    FieldListObject* unk494[4];
    u8 unk4a4;
    u8 unk4a5_0 : 1;
    u8 unk4a5_1 : 1;
    u8 unk4a5_2 : 1;
    u8 unk4a5_3 : 1;
    u8 unk4a5_4 : 1;
    u8 unk4a5_5 : 1;
    u8 unk4a5_6 : 1;
    u8 unk4a5_7 : 1;
    u8 unk4a6[0x4A];
    FieldVec4A unk4f0;
    u8 unk500[0xC];
    u32 unk50c;
    u8 unk510[0x10];
    FieldVec4B unk520;
    FieldVec4B unk530;
    float unk540;
    float unk544;
    FieldListObject* unk548;
    u8 unk54c[8];
    float unk554;
    u8 unk558[0xC];
    float unk564;
    float unk568;
    u8 unk56c[0x18];
    FieldState28F8F0* unk584;
    void* unk588;
    void* unk58c;
    void* unk590[4];
    FieldState5A0* unk5a0;
    void* unk5a4[6];
    s32 unk5bc;
    s32 unk5c0;
    u8 unk5c4;
    u8 unk5c5[2];
    u8 unk5c7;
    u8 unk5c8;
    u8 unk5c9;
    u8 unk5ca;
    u8 unk5cb[2];
    u8 unk5cd_0_1 : 2;
    u8 unk5cd_2 : 1;
    u8 unk5cd_3 : 1;
    u8 unk5cd_4 : 1;
    u8 unk5cd_5_7 : 3;
};

/**
 * Partial FieldClass152430 with vtable D_153330 in main data. Its constructor
 * (in text_0023DC90) sets type bit 0x400 in unk78. Its seven
 * new virtual slots (32-38) are not declared yet.
 */
class FieldClass153330 : public FieldClass152430
{
public:
    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Initialize the actor and set type bit 0x400. */
    FieldClass153330();

    /** @brief Destroy the object. */
    virtual ~FieldClass153330();

    /** @brief Update the node list, then apply gravity and update the children while the body is active. */
    virtual void update();

    /** @brief Run the base handler, free the buffer at offset 0x4B8, clear the attached objects and set bit 0 at 0x8C. */
    virtual void func_00204E40();

    /**
     * @brief Allocate the actor's attachment buffer.
     * @return One on success.
     */
    virtual s32 func_00205140();

    /** @brief Update the motion of the actor. */
    virtual void func_001DE3D0();

    /** @brief Virtual handler slot 0x74. */
    virtual void func_00228DD0();

    /**
     * @brief Virtual handler slot 32.
     * @param arg0 First argument whose meaning is not yet known.
     * @param arg1 Second argument whose meaning is not yet known.
     * @param arg2 Third argument whose meaning is not yet known.
     * @param value Float argument whose meaning is not yet known.
     */
    virtual void func_002485B0(void* arg0, void* arg1, void* arg2, float value);

    /**
     * @brief Default handler that performs no work.
     * @param position Hit position the overrides use.
     * @param vector Vector whose length the overrides use.
     */
    virtual void func_0023D390(const FieldVec4A* position, const FieldVec4A* vector);

    /**
     * @brief Default handler that performs no work.
     * @param position Position passed by the caller.
     * @param vector Vector passed by the caller.
     * @param id ID passed by the caller.
     */
    virtual void func_0023D3A0(const FieldVec4A* position, const FieldVec4A* vector, u32 id);

    /** @brief Default handler that performs no work. */
    virtual void func_0023D3B0();

    /** @brief Virtual handler slot 36. */
    virtual void func_00247940();

    /**
     * @brief Virtual handler slot 37.
     * @param flag Value whose meaning is not yet known; func_001DD860 passes 1.
     */
    virtual void func_0023DE90(s32 flag);

    /**
     * @brief Set bit 0 of the flag byte at offset 0x4B5.
     * @param value New bit value.
     */
    virtual void func_0023D3C0(u8 value);

    FieldVec4A unk2f0;
    u8 unk300[0x30];
    FieldVec4A unk330;
    FieldVec4A unk340;
    u8 unk350[0x80];
    FieldClass1502A0 unk3d0;
    void* unk448;
    u8 unk44c[0x18];
    float unk464;
    u8 unk468[0x18];
    FieldVec4A unk480;
    FieldVec4A unk490;
    u8 unk4a0[4];
    float unk4a4;
    float unk4a8;
    float unk4ac;
    u8 unk4b0[5];
    u8 unk4b5_0 : 1;
    u8 unk4b5_1 : 1;
    u8 unk4b5_2 : 1;
    u8 unk4b5_3 : 1;
    u8 unk4b5_4 : 1;
    u8 unk4b5_5 : 1;
    u8 unk4b5_6 : 1;
    u8 unk4b5_7 : 1;
    u8 unk4b6;
    u8 unk4b7;
    u8* unk4b8;
};

/**
 * Partial 0x6A0-byte FieldClass152F00 with vtable D_152FE0 in main data. Its
 * constructor sets type bit 0x20. Overrides and new virtual slots are not
 * declared yet.
 */
class FieldClass152FE0 : public FieldClass152F00
{
public:
    /** @brief Clear the vectors and state, and set type bit 0x20. */
    FieldClass152FE0()
    {
        unk69d = 0;
        unk684 = 0;
        unk688 = 0.0f;
        unk680 = 3.4028235e38f;
        unk2e0 = 2;
        unk650.set(FieldVec4A(0.0f));
        unk660.set(FieldVec4A(0.0f));
        unk670.set(FieldVec4A(0.0f));
        unk690 = -1;
        unk694 = -1;
        unk69c = 0;
        unk69f_0 = 0;
        unk69f_1 = 0;
        unk69f_2 = 0;
        set_type_bits(0x20);
    }

    /** @brief Destroy the object. */
    virtual ~FieldClass152FE0();

    FieldClass1502A0 unk5d0;
    u8 unk648[8];
    FieldVec4B unk650;
    FieldVec4B unk660;
    FieldVec4B unk670;
    float unk680;
    u32 unk684;
    float unk688;
    float unk68c;
    s32 unk690;
    s32 unk694;
    s32 unk698;
    u8 unk69c;
    u8 unk69d;
    u8 unk69e;
    u8 unk69f_0 : 1;
    u8 unk69f_1 : 1;
    u8 unk69f_2 : 1;
    u8 unk69f_3_7 : 5;
};

class FieldClass152350;

/** Callback at vtable D_152340, embedded in FieldClass152350 at offset 0x5D0. */
class FieldClass152340 : public FieldClass1DD400
{
public:
    /**
     * @brief Play the owner's stored motion at the given speed, then copy the motion index to the owner.
     * @param arg Pointer to the playback speed.
     */
    virtual void func_001DDB30(void* arg);

    FieldClass152350* owner;
    u16 unk08;
    s16 unk0a;
    u8 unk0c_0 : 1;
    u8 unk0c_1_7 : 7;
};

/**
 * Partial FieldClass152F00 with vtable D_152350 in main data. Its constructor
 * (func_00224A00) sets type bit 0x10 in unk78. New virtual slots are not
 * declared yet.
 */
class FieldClass152350 : public FieldClass152F00
{
public:
    static void* operator new(u32 size);

    FieldClass152350();

    virtual ~FieldClass152350();

    /** @brief Destroy the two attached models and the owned effect object, then run the base handler. */
    virtual void func_001DD7B0();

    /**
     * @brief Test whether the object may act now: the base test passes and the field has a current object.
     * @return True when it may.
     */
    virtual bool func_00204420();

    /**
     * @brief Raise the movement state to 2 (from 0) or 3 once the speed reaches 0.3, unless the actor is held.
     * @param state Movement state word.
     */
    virtual void func_00203500(s32* state);

    /**
     * @brief Apply the enable state to the scene, re-arming the actor's effect when enabled; the two attached
     * models stay hidden either way.
     * @param enable Whether the actor's scene is enabled.
     */
    virtual void func_002042A0(u8 enable);

    /**
     * @brief Run the base handler, then give both attached models the actor's blend mode and color modulation.
     * @param arg Argument passed to the base handler.
     */
    virtual void func_00204EC0(void* arg);

    /**
     * @brief Arm the effect for five seconds unless it is locked.
     * @param flag Flag stored with the armed effect.
     */
    void func_00220150(u8 flag)
    {
        if (!unk6d3_2)
        {
            unk6d2_6 = 1;
            unk6d2_7 = flag;
            unk5fc = 5.0f;
        }
    }

    FieldClass152340 unk5d0;
    u8 unk5e0[0x10];
    LibClass1788B0* unk5f0[2];
    LibListObject* unk5f8;
    float unk5fc;
    u8 unk600[0x30];
    float unk630;
    float unk634;
    float unk638;
    u8 unk63c[0x94];
    s16 unk6d0;
    u8 unk6d2_0_3 : 4;
    u8 unk6d2_4 : 1;
    u8 unk6d2_5 : 1;
    u8 unk6d2_6 : 1;
    u8 unk6d2_7 : 1;
    u8 unk6d3_0_1 : 2;
    u8 unk6d3_2 : 1;
    u8 unk6d3_3_7 : 5;
    u8 unk6d4[0xC];
};
#endif

#ifdef __cplusplus
extern "C"
{
    u32 func_002263B0(FieldClass152410* object);
}
#endif

#endif
