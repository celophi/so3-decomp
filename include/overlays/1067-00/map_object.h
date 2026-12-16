#ifndef SO3_OVERLAYS_1067_00_MAP_OBJECT_H
#define SO3_OVERLAYS_1067_00_MAP_OBJECT_H

#include "types.h"
#include "overlays/lib/shape.h"
#include "overlays/1067-00/field_object.h"

#ifdef __cplusplus
struct FieldClass1515D0;
class FieldClass153570;
class FieldClass154D20;
#else
typedef struct FieldClass1515D0 FieldClass1515D0;
typedef struct FieldClass153570 FieldClass153570;
typedef struct FieldClass154D20 FieldClass154D20;
#endif

#ifdef __cplusplus

extern "C" void func_0024C6E0(FieldClass153570* channel);

/** Partial FieldClass1515D0 with four more virtual slots, with vtable D_154D20 in main data. */
class FieldClass154D20 : public FieldClass1515D0
{
public:
    virtual ~FieldClass154D20();

    /** @brief Virtual handler slot 1. */
    virtual void func_0020BDA0();

    /**
     * @brief Copy the source channel.
     * @param other Source channel.
     */
    virtual void func_0020BD00(FieldClass154D20* other);

    /**
     * @brief Return the FieldClass1515D0 part to use.
     * @return This object.
     */
    virtual FieldClass1515D0* func_001DDCD0();

    /**
     * @brief Bind the channel context.
     * @param context Context pointer.
     */
    virtual void func_0020BCF0(void* context);
};

/**
 * Partial FieldClass150F90 with three more virtual slots, with vtable D_151510
 * in main data. Its constructor (func_0020BF70) sets type bit 0x1 in unk78.
 * Overrides of earlier slots are not declared yet.
 */
class FieldClass151510 : public FieldClass150F90
{
public:
    /** @brief Clear the optional channel and set the default scalar values. */
    FieldClass151510();

    /** @brief Delete the optional channel and destroy the inherited actor. */
    virtual ~FieldClass151510();

    /** @brief Update the actor. */
    virtual void update();

    /** @brief Update the actor state. */
    virtual void func_00204210();

    /**
     * @brief Load the actor resource selected by its key.
     * @param key Resource key, or -1.
     * @return One on success, zero otherwise.
     */
    virtual s32 func_00204A10(s32 key);

    /**
     * @brief Reset the attached channel.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void func_00204E40(s32 value);

    /**
     * @brief Test or update the actor using another object.
     * @param other Other object.
     * @return Status result.
     */
    virtual s32 func_00204480(void* other);

    /** @brief Run the actor handler. */
    virtual void func_0020BE50();

    /**
     * @brief Allocate the optional channel.
     * @return Always one.
     */
    virtual s32 func_0020BF00();

    /**
     * @brief Store the resource and its 128-byte aligned payload pointer.
     * @param resource Resource address.
     */
    virtual void func_0020BF50(void* resource);

    float unkA0;
    float unkA4;
    FieldClass154D20* unkA8;
    void* unkAC;
    void* unkB0;
    u8 unkB4[0xC];
};
#endif

#endif
