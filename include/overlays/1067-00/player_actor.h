#ifndef SO3_OVERLAYS_1067_00_PLAYER_ACTOR_H
#define SO3_OVERLAYS_1067_00_PLAYER_ACTOR_H

#include "types.h"
#include "overlays/1067-00/character_actor.h"

#ifdef __cplusplus
class FieldClass152350;
struct FieldObject22CC0;
struct FieldOwner24E860;
struct FieldVec4A;
struct FieldVec4B;
class LibClass1788B0;
class LibListObject;
class LibTransform;
#else
typedef struct FieldClass152350 FieldClass152350;
typedef struct FieldObject22CC0 FieldObject22CC0;
typedef struct FieldOwner24E860 FieldOwner24E860;
typedef struct FieldVec4A FieldVec4A;
typedef struct FieldVec4B FieldVec4B;
typedef struct LibClass1788B0 LibClass1788B0;
typedef struct LibListObject LibListObject;
typedef struct LibTransform LibTransform;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize the receiver and poll it until the helper returns nonzero.
 * @param object Receiver to initialize and poll.
 */
void func_002227F0(void* object);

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
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00224C30(void* object);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {

    /**
     * @brief Handle the player's action button.
     * @param player Player actor.
     */
    void func_00221CE0(FieldClass152350* player);
}

#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Test the first flag of the target's state object.
 * @param owner Target receiver.
 * @return One when the state object exists and its first flag is set.
 */
s32 func_0024E830(FieldOwner24E860* owner);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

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

    /** @brief Start with no attached models or effect, the scale at one and the state bits clear. */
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
     * @brief Move the actor by a velocity for this frame, climbing while flag 0x200 is set.
     * @param velocity Requested velocity.
     * @param mode Movement mode; the player's input passes one.
     * @return The velocity actually applied.
     */
    virtual FieldVec4B func_00202CF0(const FieldVec4B& velocity, s32 mode);

    /**
     * @brief Count down the timers, run the field update and the move, turn the camera from the shoulder buttons and
     * blink the actor while it is invulnerable.
     */
    virtual void update();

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
    u32 unk5e0;
    float unk5e4;
    float unk5e8;
    LibTransform* unk5ec;
    LibClass1788B0* unk5f0[2];
    LibListObject* unk5f8;
    float unk5fc;
    u32 unk600;
    float unk604;
    float unk608;
    u8 unk60c[4];
    FieldVec4A unk610;
    FieldVec4A unk620;
    float unk630;
    float unk634;
    float unk638;
    float unk63c;
    float unk640;
    u8 unk644[0xC];
    FieldShapeContact60 unk650;
    float unk6b0;
    u8 unk6b4[0xC];
    FieldVec4A unk6c0;
    s16 unk6d0;
    u8 unk6d2_0 : 1;
    u8 unk6d2_1 : 1;
    u8 unk6d2_2 : 1;
    u8 unk6d2_3 : 1;
    u8 unk6d2_4 : 1;
    u8 unk6d2_5 : 1;
    u8 unk6d2_6 : 1;
    u8 unk6d2_7 : 1;
    u8 unk6d3_0 : 1;
    u8 unk6d3_1 : 1;
    u8 unk6d3_2 : 1;
    u8 unk6d3_3_7 : 5;
    u8 unk6d4[0xC];
};
#endif

#endif
