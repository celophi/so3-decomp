#ifndef SO3_OVERLAYS_1070_00_TEXT_00284BF0_H
#define SO3_OVERLAYS_1070_00_TEXT_00284BF0_H

#include "types.h"
#include "overlays/1067-00/resource_list.h"

/** Four adjacent floating-point components observed in vector operations. */
typedef struct FieldVector
{
    float x;
    float y;
    float z;
    float w;
} FieldVector;

/** Partial object reached through context field 0xE4; full extent is unknown. */
typedef struct FieldContextE4
{
    u8 unk00[0xB4];
    u8 unkb4[0x8C];
    char unk140[1];
} FieldContextE4;

/** Partial object held in the context-0x38 receiver's indexed slots. */
typedef struct FieldSlotObject
{
    u8 unk00[0xA0];
    s32 unka0;
    float unka4;
    float unka8;
    u8 unkac[0x46];
    s8 unkf2;
    s8 unkf3;
} FieldSlotObject;

/** Partial receiver used by the observed offset-0x78 owners. */
typedef struct FieldReceiver78
{
    s32 unk00;
    u8 unk04[0x130];
    s32 unk134;
    u8 unk138;
} FieldReceiver78;

/** Partial state initialized by the allocation path in func_0028A8E0. */
typedef struct FieldAllocatedState
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[8];
    u8 unk18;
} FieldAllocatedState;

/** Partial object reached through context field 0x38. */
typedef struct FieldContext38
{
    u8 unk00[0x4C4];
    FieldResourceListNode unk4c4;
    u8 unk4d0[0xC8];
    FieldSlotObject* unk598[8];
    void* unk5b8;
    u8 unk5bc[4];
    void* unk5c0;
    void* unk5c4;
    u32 unk5c8;
} FieldContext38;

/** Partial object reached through context field 0x18. */
typedef struct FieldContext18
{
    u8 unk00[0x3A0];
    void* unk3a0;
} FieldContext18;

/** One of the eight 0x20-byte entries initialized in the context-0x58 object. */
typedef struct FieldContext58Entry
{
    u8 unk00[0x16];
    u8 unk16_0 : 1;
    u8 unk16_1 : 1;
    u8 unk16_2 : 1;
    u8 unk16_3_7 : 5;
    u8 unk17[9];
} FieldContext58Entry;

/** Partial object reached through context field 0x58. */
typedef struct FieldContext58
{
    u8 unk00[0x14];
    FieldResourceListNode unk14;
    u8 unk20[0x90];
    FieldContext58Entry unkb0[8];
    s32 unk1b0;
    s32 unk1b4;
    u8 unk1b8[0x14];
    void* unk1cc;
    void* unk1d0;
    float unk1d4;
    float unk1d8;
    float unk1dc;
    float unk1e0;
    u8 unk1e4[8];
    s8 unk1ec;
} FieldContext58;

/** Common prefix used by the observed halfword flag accessors. */
typedef struct FieldObjectFlags
{
    u8 unk00[0x6C];
    u16 unk6c;
    u16 unk6e;
} FieldObjectFlags;

/** Partial state object allocated by the observed callers. */
typedef struct FieldWordState
{
    u8 unk00[0x2C];
    s32 unk2c;
} FieldWordState;

/** Partial embedded byte state; the surrounding object is unresolved. */
typedef struct FieldByteState
{
    u8 unk00[4];
    u8 unk04;
} FieldByteState;

/** Partial link object with an observed receiver pointer at offset 0x18. */
typedef struct FieldLinkedObject
{
    u8 unk00[0x18];
    void* unk18;
} FieldLinkedObject;

/** Partial object whose byte at 0x49 supplies a flag. */
typedef struct FieldFlaggedObject
{
    u8 unk00[0x49];
    u8 unk49;
} FieldFlaggedObject;

/** Partial owner of the object passed to the flag accessor. */
typedef struct FieldFlaggedObjectRef
{
    u8 unk00[0x1C];
    FieldFlaggedObject* unk1c;
} FieldFlaggedObjectRef;

/** Partial target reached through the large embedded object's stored pointer. */
typedef struct FieldLargeTarget
{
    u8 unk00[0x8098];
    s32 unk8098;
    u8 unk809c[0x10];
    s32 unk80ac;
    s32 unk80b0;
    s32 unk80b4;
    u8 unk80b8[0xC];
    float unk80c4;
    float unk80c8;
    u8 unk80cc[8];
    u8 unk80d4;
} FieldLargeTarget;

/** Partial embedded object used by the connected large-state accessors. */
typedef struct FieldLargeSubobject
{
    u8 unk00[0x15E640];
    FieldLargeTarget* unk15e640;
} FieldLargeSubobject;

/** Partial large state; member relationships come from shared caller receivers. */
typedef struct FieldLargeState
{
    u8 unk00[0xC0];
    FieldLargeSubobject unkc0;
    u8 unk15e704[0x80];
    s16 unk15e784;
    s16 unk15e786;
    u8 unk15e788[4];
    u8 unk15e78c;
    u8 unk15e78d[3];
    void* unk15e790;
} FieldLargeState;

/** Partial owner of the byte-state subobject at offset 0x120. */
typedef struct FieldByteStateOwner
{
    u8 unk00[0x120];
    FieldByteState unk120;
} FieldByteStateOwner;

/** Separate state reached through the observed secondary global receiver. */
typedef struct FieldSecondaryState
{
    u8 unk00[0xF17B];
    u8 unkf17b;
} FieldSecondaryState;

/** Partial receiver reached through context field 0x08 and its 0xDC pointer. */
typedef struct FieldContext08Target
{
    u8 unk00[0x7C];
    void* unk7c;
} FieldContext08Target;

/** Partial object reached through context field 0x08. */
typedef struct FieldContext08
{
    u8 unk00[0xDC];
    FieldContext08Target* unkdc;
} FieldContext08;

/** Partial Field context; the pointed-to object types and full extent are unknown. */
typedef struct FieldContext
{
    u8 unk00[4];
    void* unk04;
    FieldContext08* unk08;
    u8 unk0c[8];
    void* unk14;
    FieldContext18* unk18;
    u8 unk1c[16];
    void* unk2c;
    void* unk30;
    u8 unk34[4];
    FieldContext38* unk38;
    void* unk3c;
    void* unk40;
    void* unk44;
    u8 unk48[4];
    void* unk4c;
    u32 unk50;
    void* unk54;
    FieldContext58* unk58;
    u8 unk5c[0xC];
    void* unk68;
    u8 unk6c[0x38];
    u16 unka4;
    u16 unka6;
    u8 unka8[0x8];
    u16 unkb0;
    u8 unkb2[0x22];
    u32 unkd4;
    u8 unkd8[4];
    u8 unkdc_0 : 1;
    u8 unkdc_1 : 1;
    u8 unkdc_2_7 : 6;
    u8 unkdd;
    u8 unkde_0_2 : 3;
    u8 unkde_3 : 1;
    u8 unkde_4_7 : 4;
    u8 unkdf;
    void* unke0;
    FieldContextE4* unke4;
} FieldContext;

/** Reference to the Field context shared by the observed accessor callers. */
typedef struct FieldContextRef
{
    FieldContext* context;
} FieldContextRef;

/** Partial receiver whose word at 0x78 contains independent flags. */
typedef struct FieldWordFlags
{
    u8 unk00[0x78];
    u32 unk78;
} FieldWordFlags;

/** Partial receiver with a byte flag at offset 0x2F0. */
typedef struct FieldFlag2F0
{
    u8 unk00[0x2F0];
    u8 unk2f0;
} FieldFlag2F0;

/** Partial target with three word fields used by linked value setters. */
typedef struct FieldTargetValues
{
    u8 unk00[0x1FC];
    u32 unk1fc;
    u8 unk200[0x1AC];
    u32 unk3ac;
    u32 unk3b0;
    u8 unk3b4[0x1C8];
    u32 unk57c;
    u32 unk580;
} FieldTargetValues;

/** Partial link containing a target pointer at offset 0x7C. */
typedef struct FieldTargetLink
{
    u8 unk00[0x7C];
    FieldTargetValues* unk7c;
} FieldTargetLink;

/** Partial receiver containing a target link and a word value. */
typedef struct FieldValueSource
{
    u8 unk00[0x10];
    FieldTargetLink* unk10;
    u8 unk14[8];
    u32 unk1c;
} FieldValueSource;

/** Partial target with the word flags tested by the three state callbacks. */
typedef struct FieldFlagTarget204
{
    u8 unk00[0x204];
    u32 flags;
} FieldFlagTarget204;

/** Partial callback handle with a float result and target pointer. */
typedef struct FieldFlagHandle78
{
    u8 unk00[0x78];
    float value;
    FieldFlagTarget204* target;
} FieldFlagHandle78;

/** Partial callback receiver with its handle pointer at offset 0x10. */
typedef struct FieldFlagCallback10
{
    u8 unk00[0x10];
    FieldFlagHandle78* handle;
} FieldFlagCallback10;

/** Partial receiver containing a target link and byte value at offset 0x1C. */
typedef struct FieldByteValueSource10
{
    u8 unk00[0x10];
    FieldTargetLink* unk10;
    u8 unk14[8];
    u8 unk1c;
} FieldByteValueSource10;

/** Partial receiver containing a target link and two float values. */
typedef struct FieldTwoFloatValueSource
{
    u8 unk00[0x10];
    FieldTargetLink* unk10;
    u8 unk14[8];
    float unk1c;
    float unk20;
} FieldTwoFloatValueSource;

/** Partial receiver with a word and a pointer to a source word. */
typedef struct FieldWordSource540
{
    u8 unk00[0x18];
    u32 unk18;
    s32 count1c;
    u32 values20[0x100];
    u32 unk420;
    u32 unk424;
    u8 unk428[0x114];
    u8 unk53c[4];
    const u32* unk540;
} FieldWordSource540;

/** Partial receiver that converts the unsigned source word at 0x540 into its float at 0x14. */
typedef struct FieldUnsignedFloatSource540
{
    u8 unk00[0x14];
    float unk14;
    u8 unk18[0x528];
    const u32* unk540;
} FieldUnsignedFloatSource540;

/** Partial target with a floating-point field at offset 0x78. */
typedef struct FieldFloatTarget78
{
    u8 unk00[0x78];
    float unk78;
} FieldFloatTarget78;

/** Partial receiver with a target pointer and floating-point value. */
typedef struct FieldFloatSource10
{
    u8 unk00[0x10];
    FieldFloatTarget78* unk10;
    u8 unk14[8];
    float unk1c;
} FieldFloatSource10;

/** Partial word array beginning at offset 0x24. */
typedef struct FieldIndexedWords24
{
    u8 unk00[0x24];
    u32 words[1];
} FieldIndexedWords24;

/** Partial receiver with a word-array pointer at offset 0x10. */
typedef struct FieldIndexedSource10
{
    u8 unk00[0x10];
    FieldIndexedWords24* unk10;
} FieldIndexedSource10;

/** Reference to a receiver with an indexed word array. */
typedef struct FieldIndexedRef
{
    FieldIndexedSource10* source;
} FieldIndexedRef;

/**
 * @brief Store the helper result in the receiver's word at offset 0x424.
 * @param object Receiver containing the output word.
 * @return One after the helper call.
 */
s32 func_0028E900(void* object);

/**
 * @brief Pass four receiver words and the shared context to the helper.
 * @param object Receiver containing the words at offsets 0x1C through 0x28.
 * @return One after the helper call.
 */
s32 func_00290520(const void* object);

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_00286230(void* object);

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_0028FA00(void* object);

/**
 * @brief Copy the word at source offset 0x210, then call the shared helper.
 * @param destination Receiver whose word is updated.
 * @param source Receiver supplying the word.
 */
void func_00286210(void* destination, const void* source);

/**
 * @brief Copy the pointed-to word into the receiver and return zero.
 * @param object Receiver to update.
 * @return Always zero.
 */
s32 func_0028F860(FieldWordSource540* object);

/**
 * @brief Read two stream words into the receiver's reverse-indexed buffer.
 * @param object Receiver containing the count, output buffer, and stream pointer.
 */
s32 func_0028F630(FieldWordSource540* object);

/**
 * @brief Copy the linked source word when enabled and report whether it was skipped.
 * @param object Receiver containing the enable word and source pointer.
 * @return Zero when the word was copied, otherwise one.
 */
s32 func_0028F880(FieldWordSource540* object);

/**
 * @brief Convert the pointed-to unsigned word to float and store it at offset 0x14.
 * @param object Receiver containing the source pointer and destination field.
 * @return Always one.
 */
s32 func_0028F980(FieldUnsignedFloatSource540* object);

/**
 * @brief Apply three source float values to the linked target.
 * @param object Receiver containing the target link and three values.
 * @return Always 1.
 */
s32 func_00291530(const void* object);

/**
 * @brief Copy a floating-point value into the linked target.
 * @param object Receiver containing the target and value.
 * @return Always 1.
 */
s32 func_00292690(const FieldFloatSource10* object);

/**
 * @brief Set the receiver byte flag at offset 0x2F0.
 * @param object Receiver to update.
 */
void func_0028E440(FieldFlag2F0* object);

/**
 * @brief Return the byte stored at offset 0x2F0.
 * @param object Receiver containing the byte.
 * @return The stored byte value.
 */
u8 func_0028E520(const FieldFlag2F0* object);

/**
 * @brief Copy the receiver's word into the linked target at offset 0x580.
 * @param object Receiver containing the link and word.
 * @return Always 1.
 */
s32 func_00290450(const FieldValueSource* object);

/**
 * @brief Copy the receiver's word into the linked target at offset 0x57C.
 * @param object Receiver containing the link and word.
 * @return Always 1.
 */
s32 func_00290470(const FieldValueSource* object);

/**
 * @brief Initialize the linked target and report success.
 * @param object Receiver containing the target link.
 * @return Always 1.
 */
s32 func_00290490(const FieldValueSource* object);

/**
 * @brief Update the linked target value, using its default when the source is -1.
 * @param object Receiver containing the target link and requested value.
 * @return Always 1.
 */
s32 func_00290D70(const FieldValueSource* object);

/** Set the callback value when target flag 0x400 is present. */
s32 func_00291370(FieldFlagCallback10* object);

/** Set the callback value when target flag 0x100 is present. */
s32 func_002914F0(FieldFlagCallback10* object);

/**
 * @brief Set the flag at offset 0x591 and the float at offset 0x14 to one.
 * @param object Receiver to update.
 * @return Always 0.
 */
s32 func_0028F9C0(void* object);

/**
 * @brief Copy the receiver's word into the linked target at offset 0x1FC.
 * @param object Receiver containing the link and word.
 * @return Always 1.
 */
s32 func_00291890(const FieldValueSource* object);

/** Set the callback value when target flag 0x1 is present. */
s32 func_00292480(FieldFlagCallback10* object);

/**
 * @brief Set all four vector components to one value.
 * @param vector Destination vector.
 * @param value Component value.
 * @return The destination vector.
 */
FieldVector* func_00286060(FieldVector* vector, float value);

/**
 * @brief Set the selected bits in the flag word at offset 0x78.
 * @param object Object containing the flag word.
 * @param mask Bits to set.
 */
void func_00286050(FieldWordFlags* object, u32 mask);

/**
 * @brief Return the fixed value 3.
 * @param object Receiver or first argument; unused.
 * @return Always 3.
 */
s32 func_0028F9F0(void* object);

/**
 * @brief Configure the linked target's float transition.
 * @param object Source containing a target link, value, and duration.
 * @return Always 1.
 */
s32 func_00290C60(const FieldTwoFloatValueSource* object);

/**
 * @brief Forward the source word to the linked target's state helper.
 * @param object Source containing the linked target and word value.
 * @return Always 1.
 */
s32 func_00290010(const FieldValueSource* object);

/**
 * @brief Forward the source word to the linked target's state helper.
 * @param object Source containing the linked target and word value.
 * @return Always 1.
 */
s32 func_002902B0(const FieldValueSource* object);

/**
 * @brief Forward the source float to the linked target's state helper.
 * @param object Source containing the linked target and float value.
 * @return Always 1.
 */
s32 func_0028FFA0(const FieldTwoFloatValueSource* object);

/**
 * @brief Forward the linked target and source word to its helper.
 * @param object Receiver containing the target link and word value.
 * @return Always 1.
 */
/**
 * @brief Forward the context target and two receiver values to its helper.
 * @param object Receiver containing the nested value and second helper word.
 * @return One after the helper call.
 */
s32 func_00291560(void* object);

/**
 * @brief Forward the context target and two receiver values to its helper.
 * @param object Receiver containing the nested value and second helper word.
 * @return One after the helper call.
 */
s32 func_00291610(void* object);

s32 func_0028FF70(const FieldValueSource* object);

/**
 * @brief Forward the linked target and source byte to its helper.
 * @param object Receiver containing the target link and byte value.
 * @return Always 1.
 */
s32 func_002902E0(const FieldByteValueSource10* object);

/**
 * @brief Forward the source float to the linked target's state helper.
 * @param object Source containing the linked target and float value.
 * @return Always 1.
 */
s32 func_00292070(const FieldTwoFloatValueSource* object);

/**
 * @brief Test whether the shared context's nested state word is nonzero.
 * @param object Receiver or first argument; unused.
 * @return Nonzero when the word at context-0x38 offset 0x5C8 is set.
 */
s32 func_0028E3C0(void* object);

/**
 * @brief Copy the source word's low halfword into shared context state.
 * @param object Source containing the word pointer at offset 0x540.
 * @return Always 1.
 */
s32 func_00233D50(const FieldWordSource540* object);

/**
 * @brief Copy the source word's low halfword into shared context offset 0xA4.
 * @param object Source containing the word pointer at offset 0x540.
 * @return Always 1.
 */
s32 func_00233D70(const FieldWordSource540* object);

/**
 * @brief Copy the source word's low halfword into shared context offset 0xA6.
 * @param object Source containing the word pointer at offset 0x540.
 * @return Always 1.
 */
s32 func_00233EA0(const FieldWordSource540* object);

#endif
