#ifndef SO3_OVERLAYS_1070_00_TEXT_00254730_H
#define SO3_OVERLAYS_1070_00_TEXT_00254730_H

#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1070-00/text_00202FB0.h"

/** Four floating-point components initialized by the array callback. */
typedef struct FieldFloatRecord16
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
} FieldFloatRecord16;

/** Partial receiver whose word flags include a mirrored bit in a flag byte. */
typedef struct FieldMirroredFlags
{
    u8 unk00[0x1D0];
    void* unk1d0;
    u8 unk1d4[8];
    u32 unk1dc;
    u8 unk1e0[0x16];
    u8 unk1f6_0 : 1;
    u8 unk1f6_1 : 1;
    u8 unk1f6_2_7 : 6;
} FieldMirroredFlags;

/** Partial receiver containing two object pointers and resettable state. */
typedef struct FieldPointerReset66
{
    u8 unk00[0x10];
    u32 unk10;
    void* unk14;
    void* unk18;
    u8 unk1c[0x4A];
    u8 unk66_0 : 1;
    u8 unk66_1 : 1;
    u8 unk66_2_7 : 6;
} FieldPointerReset66;

/** Partial receiver with a circular-list sentinel and keyed float state. */
typedef struct FieldKeyedFloatState98
{
    FieldResourceListNode link;
    u8 unk0c[0x7C];
    void* unk88;
    u8 unk8c[8];
    s32 unk94;
    u32 unk98;
    float unk9c;
    float unka0;
    float unka4;
    float unka8;
    float unkac;
    float unkb0;
    u16 unkb4;
    u8 unkb6[2];
    u32 unkb8;
} FieldKeyedFloatState98;

/** Partial circular-list element carrying a packed key at offset 0x54. */
typedef struct FieldKeyedListElement54
{
    FieldResourceListNode link;
    u8 unk0c[0x48];
    u32 unk54;
} FieldKeyedListElement54;

/** Partial list owner with a sentinel link at offset 0x14. */
typedef struct FieldKeyedFlagList14
{
    u8 unk00[0x14];
    FieldResourceListNode unk14;
} FieldKeyedFlagList14;

/** Partial receiver containing a list owner at 0xD8 and a second sentinel at 0xDC. */
typedef struct FieldKeyedFlagOwnerD8
{
    u8 unk00[0xD8];
    FieldKeyedFlagList14* unkd8;
    FieldResourceListNode unkdc;
} FieldKeyedFlagOwnerD8;

/**
 * @brief Forward the receiver's interface at offset 0x20 to the shared helper.
 * @param object Receiver containing the secondary interface.
 */
void func_0025C580(void* object);

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_00255430(void* object);

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_00257130(void* object);

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_0025C360(void* object);

/**
 * @brief Find the first list element with the supplied key and return its word at offset 0x14.
 * @param object Receiver containing the non-null list owner.
 * @param key Key to find.
 * @return The stored word, or zero when the key is absent.
 */
u32 field_context_get_entry_value(const FieldKeyedFlagOwnerD8* object, u32 key);

/**
 * @brief Test whether the receiver's word at offset 0x0C is nonzero.
 * @param object Non-null receiver to inspect.
 * @return True when the observed word is nonzero.
 */
bool func_00261FC0(const void* object);

/**
 * @brief Return the pointer stored at offset 0x88.
 * @param object Receiver containing the pointer.
 * @return The stored pointer.
 */
void* func_00261FD0(const FieldKeyedFloatState98* object);

/**
 * @brief Write the two float outputs when the input does not compare less than or equal to zero.
 * @param object First argument; unused.
 * @param input Non-null input containing a float at offset 0x04.
 * @param zero_output Output for zero; writable when the input is accepted.
 * @param small_output Output for 0.05; writable when the input is accepted.
 * @return False when the input compares less than or equal to zero; true otherwise, including NaN.
 */
bool func_002553D0(void* object, const void* input, float* zero_output, float* small_output);

/**
 * @brief Store the supplied word in the receiver at offset 0x18.
 * @param object Receiver to update.
 * @param value Word bits to store.
 */
void func_002589F0(void* object, u32 value);

/**
 * @brief Store the supplied word in the receiver at offset 0x3B4.
 * @param object Receiver to update.
 * @param value Word bits to store.
 */
void func_00261A00(void* object, u32 value);

/**
 * @brief Set bit zero of the receiver's flag byte at offset 0x34.
 * @param object Receiver to update.
 */
void func_00256140(void* object);

/**
 * @brief Set bit zero of the receiver's flag byte at offset 0x34.
 * @param object Receiver to update.
 */
void func_00256E40(void* object);

/**
 * @brief Store nine in the receiver's byte at offset 0x60.
 * @param object Receiver to update.
 */
void func_002614A0(void* object);

/**
 * @brief Set bit zero of the receiver's flag byte at offset 0x04.
 * @param object Receiver to update.
 */
void func_00261470(void* object);

/**
 * @brief Clear bit zero of the receiver's flag byte at offset 0x20.
 * @param object Receiver to update.
 */
void func_00258A00(void* object);

/**
 * @brief Set bit one of the receiver's flag byte at offset 0x39.
 * @param object Receiver to update.
 */
void func_00258330(void* object);

/**
 * @brief Set bit zero of the receiver's flag byte at offset 0x04.
 * @param object Receiver to update.
 */
void func_00258310(void* object);

/**
 * @brief Set bit zero of the receiver's flag byte at offset 0x20.
 * @param object Receiver to update.
 */
void func_002590D0(void* object);

/**
 * @brief Clear flag bit zero and the six observed word slots in the receiver.
 * @param object Receiver to reset.
 */
void func_00259220(void* object);

/**
 * @brief Consume the update flag and advance the byte index past flagged records.
 * @param object Non-null writable receiver with readable records through its advancement limit.
 */
void func_002563A0(void* object);

/**
 * @brief Consume an update and advance the 28-byte record queue past flagged entries.
 * @param object Record queue to update.
 */
void func_002556A0(FieldRecordQueue* object);

/**
 * @brief Clear all four floating-point components of an array record.
 * @param object Record to initialize.
 * @return The initialized record.
 */
FieldFloatRecord16* func_0025BB50(FieldFloatRecord16* object);

/**
 * @brief Store the word flags and mirror bit one into the flag byte.
 * @param object Receiver to update.
 * @param value Word flags to store.
 */
void func_0025BB70(FieldMirroredFlags* object, u32 value);

/**
 * @brief Clear two object pointers, flag bit one, and the leading state word.
 * @param object Receiver to reset.
 */
void func_00262060(FieldPointerReset66* object);

/**
 * @brief Follow relative record offsets to a tag and test its word discriminator.
 * @param source Non-null starting record.
 * @return One if the first record tagged 0x53414648 has word 0x18 equal to eight, otherwise zero.
 */
s32 func_00262000(const void* source);

/**
 * @brief Store the data pointer and flags, clear bit zero, and mirror flag bit one.
 * @param object Receiver to update.
 * @param data Data allocation pointer to store.
 * @param flags Word flags to store.
 */
void func_0025BBA0(FieldMirroredFlags* object, void* data, u32 flags);

/**
 * @brief Set the packed key and float state, and merge the supplied flags.
 * @param object Receiver to update.
 * @param key Packed key to store.
 * @param flags Halfword flags combined with the preserved high byte.
 * @param first Value for offset 0x9C.
 * @param second Value for offset 0xA0.
 * @param third Value for offset 0xA8.
 * @param fourth Value for offset 0xB0.
 * @param fifth Value for offset 0xA4.
 */
void func_00263B20(FieldKeyedFloatState98* object, u32 key, u16 flags, float first, float second, float third, float fourth, float fifth);

/**
 * @brief Find a circular-list element with the requested packed key.
 * @param object Receiver containing the circular-list sentinel.
 * @param key Packed key to find.
 * @return The matching element, or null after returning to the sentinel.
 */
FieldKeyedListElement54* func_00263230(FieldKeyedFloatState98* object, u32 key);

/**
 * @brief Read bit zero from the first list element with the supplied word key.
 * @param object Receiver containing the keyed list owner.
 * @param key Word key to find.
 * @return The matching element's bit zero, or zero when no element matches.
 */
s32 field_context_test_entry_flag(const FieldKeyedFlagOwnerD8* object, u32 key);

/**
 * @brief Test whether a matching signed key has a state byte from one through five.
 * @param object Receiver containing the circular-list sentinel at offset 0xDC.
 * @param key Signed key to compare with the elements' signed halfwords.
 * @return One if any matching element has a state in range, otherwise zero.
 */
s32 func_0025A040(const FieldKeyedFlagOwnerD8* object, s32 key);

/**
 * @brief Reset the keyed list element and store the supplied signed value as a float.
 * @param object Receiver containing the keyed list.
 * @param key Key to find.
 * @param value Signed value forwarded to the matching element.
 */
void field_context_apply_entry_value(FieldKeyedFlagOwnerD8* object, u32 key, s32 value);

/**
 * @brief Return the fixed value 16.
 * @param object Receiver or first argument; unused.
 * @return Always 16.
 */
s32 func_00255410(void* object);

/**
 * @brief Return the fixed value 4.
 * @param object Receiver or first argument; unused.
 * @return Always 4.
 */
s32 func_00255420(void* object);

/**
 * @brief Return the fixed value 9.
 * @param object Receiver or first argument; unused.
 * @return Always 9.
 */
s32 func_00257120(void* object);

/**
 * @brief Return the fixed value 4.
 * @param object Receiver or first argument; unused.
 * @return Always 4.
 */
s32 func_0025C390(void* object);

/**
 * @brief Return the fixed value 3.
 * @param object Receiver or first argument; unused.
 * @return Always 3.
 */
s32 func_00261490(void* object);

#endif
