#ifndef SO3_OVERLAYS_1067_00_ATTACHED_ACTOR_H
#define SO3_OVERLAYS_1067_00_ATTACHED_ACTOR_H

#include "types.h"
#include "overlays/1067-00/model_actor.h"

class FieldAttachedActor;
struct FieldVec4A;
struct FieldVec4B;
class LibTransform;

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
class FieldAttachedActor : public FieldProxyActor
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
    FieldAttachedActor()
    {
        type_flags |= 0x1000;
        unk348 = 0.0f;
        unk3a4 = 0;
        unk3c0 = 0;
        unk3c4 = 0;
        unk3a0 = 0;
        unk3b0 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
        unk350_0 = 0;
        unk350_1 = 0;
    }

    virtual ~FieldAttachedActor();

    /** @brief Release through the base, restore the target's saved word and release both attached objects. */
    virtual void release();

    /** @brief Run the base update, keep the attached transform on the followed object and step the value at 0x340. */
    virtual void update();

    /**
     * @brief Run the base handler, detach the light, release the attached transform and flag the light for reattaching.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void unload(s32 value);

    /**
     * @brief Reattach the light when flagged, run the base handler, then refresh the attached transform.
     * @return Zero when the base handler fails, otherwise one.
     */
    virtual s32 reload();

    /**
     * @brief Copy the vector at 0x50 to the target object's vector at 0x220.
     * @param arg Unused.
     */
    virtual void apply_blend_mode(void* arg);

    /** @brief Copy the value at 0x340 into the target's vector at 0x220, then run the base handler. */
    virtual void apply_motion();

    /**
     * @brief Bind a transform through the base, take its position and the target's vector once, then copy the
     *        target's vector into this actor.
     * @param target Transform to follow.
     */
    virtual void bind_transform(LibTransform* target);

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
    FieldObject* unk3a4;
    u8 unk3a8[8];
    FieldVec4A unk3b0;
    void* unk3c0;
    LibTransform* unk3c4;
};

#endif
