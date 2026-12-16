#ifndef SO3_OVERLAYS_1067_00_TEXT_0027D380_H
#define SO3_OVERLAYS_1067_00_TEXT_0027D380_H

#include "types.h"
#include "overlays/1067-00/field_class_155780.h"
#include "overlays/1067-00/field_class_154EF0.h"

#ifdef __cplusplus
/** Partial Field object with vtable D_155810 in main data. */
class FieldClass155810 : public FieldClass152740
{
public:
    /** @brief Set flag bit 4 and clear the owner's actor ID. */
    inline FieldClass155810();

    virtual ~FieldClass155810();

    /** @brief Release one use of the keyed context object, then delete this object. */
    virtual void func_001DD7B0();

    /** @brief Run the base handler, detach the object and delete it. */
    virtual void func_slot20();

    u32 unk270;
};

/** Partial Field object with vtable D_155B40 in main data. */
class FieldClass155B40 : public FieldClass154EF0
{
public:
    /** @brief Use key 0x13 and set offset 0x44 to 30. */
    FieldClass155B40()
    {
        key = 0x13;
        unk44 = 0x1E;
    }

    virtual ~FieldClass155B40();

    /**
     * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 7.
     * @param target Linked image model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief Spawn the queued burst cells around this object's position, then finish once no cell is live. */
    virtual void func_slot20();

    /** @brief Create the grid for this object. */
    virtual void func_slot30();

    /** @brief Update the base, then place the target at this object's position. */
    virtual void update();

    u8 unk28[8];
    FieldVec4A unk30;
    float unk40;
    s32 unk44;
};

/** Partial FieldClass154EF0 with vtable D_155D20 in main data. */
class FieldClass155D20 : public FieldClass154EF0
{
public:
    /** @brief Start with 60 ticks to run. */
    FieldClass155D20()
    {
        key = 8;
        unk40 = 60.0f;
    }

    virtual ~FieldClass155D20();

    /** @brief Place the effect at the field focus, then run the base update and finish when bit 2 is set. */
    virtual void update();

    /**
     * @brief Set up the linked image model: primitive 2, fog on, flags.
     * @param target Linked image model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief While time runs, emit a trail cell near the effect until its timer runs out, then finish once empty. */
    virtual void func_slot20();

    /** @brief Create the grid for this object. */
    virtual void func_slot30();

    u8 unk28[8];
    FieldVec4A unk30;
    float unk40;
};
#endif

#endif
