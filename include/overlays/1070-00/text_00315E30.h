#ifndef SO3_OVERLAYS_1070_00_TEXT_00315E30_H
#define SO3_OVERLAYS_1070_00_TEXT_00315E30_H

#include "types.h"

/** Partial receiver containing object slots and their parallel marker bytes. */
typedef struct FieldMarkedObjectSlots
{
    u8 unk00[0x18];
    void* unk18[32];
    u8 unk98[32];
} FieldMarkedObjectSlots;

/** Partial receiver containing a signed halfword at offset 0x14. */
typedef struct FieldSignedHalfAt14
{
    u8 unk00[0x14];
    s16 unk14;
} FieldSignedHalfAt14;

/**
 * @brief Set the state byte and five adjacent floating-point values.
 * @param object Receiver to update.
 * @param first Value written at offset 0x64.
 * @param second Value written at offset 0x68.
 * @param third Value written at offset 0x6C.
 * @param fourth Value written at offset 0x70.
 * @param fifth Value written at offset 0x74.
 */
void func_0031A780(void* object, float first, float second, float third, float fourth, float fifth);

/**
 * @brief Mark the first object slot whose pointer equals the target.
 * @param object Receiver containing object slots and marker bytes.
 * @param target Object pointer to find.
 */
void field_request_object_slot_removal(FieldMarkedObjectSlots* object, void* target);

/**
 * @brief Return the fixed value 4.
 * @param object Receiver or first argument; unused.
 * @return Always 4.
 */
s32 func_00316440(void* object);

/**
 * @brief Check whether the signed halfword at offset 0x14 is zero.
 * @param object Receiver containing the halfword.
 * @return One when zero; otherwise zero.
 */
s32 func_0031AA60(const FieldSignedHalfAt14* object);

#endif
