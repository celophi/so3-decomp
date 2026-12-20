#ifndef SO3_OVERLAYS_LIB_GRID_SETTINGS_H
#define SO3_OVERLAYS_LIB_GRID_SETTINGS_H

#include "types.h"
#include "overlays/lib/grid_types.h"
#include "overlays/lib/particle_step.h"

/** Return the mapped entry at the indexed 0x120-byte record's offset 0xF0. */
void* func_0047A860(const void* object, s32 index);

/**
 * @brief Store the value at receiver offset 0x28.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047A640(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x30.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047A650(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x34.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047A690(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x44.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047A6C0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x3C.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047A760(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x40.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047A780(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x38.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047A800(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x28.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047ADA0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x30.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047ADB0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x34.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047ADF0(void* object, float value);

/** Return the float member at receiver offset 0x30. */
float func_0047A660(void* object);

/** Return the float member at receiver offset 0x44. */
float func_0047A6D0(void* object);

/** Return the float member at receiver offset 0x28. */
float func_0047A6E0(void* object);

/** Return the float member at receiver offset 0x30. */
float func_0047ADC0(void* object);

/** Return the word at receiver offset 0xB8. */
u32 func_00479FE0(const void* object);

/** Return the word at receiver offset 0xBC. */
u32 func_0047A000(const void* object);

/** Return the word at receiver offset 0xB0. */
u32 func_0047A080(const void* object);

/** Return the word at receiver offset 0xB4. */
u32 func_0047A0A0(const void* object);

/** Return the word at receiver offset 0xB0. */
u32 func_0047A0C0(const void* object);

/** Return the word at receiver offset 0xB4. */
u32 func_0047A0E0(const void* object);

/** Return the word at receiver offset 0x48. */
u32 func_0047A700(const void* object);

/** Return the word at receiver offset 0x50. */
u32 func_0047A740(const void* object);

/** Store the word at receiver offset 0xB8. */
void func_00479FD0(void* object, u32 value);

/** Store the word at receiver offset 0xBC. */
void func_00479FF0(void* object, u32 value);

/** Store the word at receiver offset 0xB0. */
void func_0047A070(void* object, u32 value);

/** Store the word at receiver offset 0xB4. */
void func_0047A090(void* object, u32 value);

/** Store the word at receiver offset 0xB0. */
void func_0047A0B0(void* object, u32 value);

/** Store the word at receiver offset 0xB4. */
void func_0047A0D0(void* object, u32 value);

/** Store the word at receiver offset 0x48. */
void func_0047A6F0(void* object, u32 value);

/** Store the word at receiver offset 0x50. */
void func_0047A730(void* object, u32 value);

/** Store the byte at receiver offset 0x4D. */
void func_0047A670(void* object, u8 value);

/** Store the byte at receiver offset 0x56. */
void func_0047A6A0(void* object, u8 value);

/** Store the byte at receiver offset 0x4F. */
void func_0047A710(void* object, u8 value);

/** Store the byte at receiver offset 0x4E. */
void func_0047A720(void* object, u8 value);

/** Store the byte at receiver offset 0x55. */
void func_0047A750(void* object, u8 value);

/** Store the byte at receiver offset 0x54. */
void func_0047A770(void* object, u8 value);

/** Store the byte at receiver offset 0x4D. */
void func_0047ADD0(void* object, u8 value);

/** Store the byte at receiver offset 0x56. */
void func_0047AE00(void* object, u8 value);

/** Return the unsigned byte at receiver offset 0x4D. */
u8 func_0047A680(const void* object);

/** Return the unsigned byte at receiver offset 0x56. */
u8 func_0047A6B0(const void* object);

/** Return the unsigned byte at receiver offset 0x4D. */
u8 func_0047ADE0(const void* object);

/** Return the unsigned byte at receiver offset 0x56. */
u8 func_0047AE10(const void* object);

/** Return the fixed integer value 1. */
s32 func_00479FC0(void* object);

/** Return the fixed integer value 1. */
s32 func_0047A850(void* object);

/** Return the fixed value 0. */
s32 func_00479840(void* object);

/** Return the fixed value 0. */
s32 func_00479950(void* object);

/** Return the fixed value 0. */
s32 func_004799E0(void* object);

/** Return the fixed value 0. */
s32 func_00479AF0(void* object);

/** Return the fixed value 0. */
s32 func_00479C00(void* object);

/** Return the fixed value 0. */
s32 func_00479DD0(void* object);

/** Return the fixed value 0. */
s32 func_00479E60(void* object);

/** Return the fixed value 0. */
s32 func_0047A0F0(void* object);

/** Return the fixed value 0. */
s32 func_0047A100(void* object);

/** Return the fixed value 0. */
s32 func_0047A110(void* object);

/** Return the fixed value 0. */
s32 func_0047A120(void* object);

void func_00479FB0(void* object);

void func_0047A840(void* object);

/** Store a byte source and word, then set state 0x57 from the source byte. */
void func_0047A790(void* object, const u8* source, u32 value);

/** Clear two pointer fields and set the byte at receiver offset 0x57 from enabled. */
void func_0047A7D0(void* object, s32 enabled);

/** Clear the word at receiver offset 0x2C and copy four aligned values from the source. */
void func_0047A810(void* object, const void* source);

/** Return the mapped entry at the indexed 0x90-byte record's offset 0x60. */
void* func_0047C6D0(const void* object, s32 index);

/** Return the mapped entry after the indexed 0x60-byte record. */
void* func_0047CE70(const void* object, s32 index);

/** Return the mapped entry at the indexed 0x60-byte record's offset 0x30. */
void* func_0047D610(const void* object, s32 index);

/**
 * @brief Store the value at receiver offset 0x44.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047AE20(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x3C.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047AEC0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x40.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047AEE0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x38.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047AF60(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x28.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047B540(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x30.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047B550(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x34.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047B590(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x44.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047B5C0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x3C.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047B660(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x40.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047B680(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x38.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047B700(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x28.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047BCE0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x30.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047BCF0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x34.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047BD30(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x44.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047BD60(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x3C.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047BE00(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x40.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047BE20(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x38.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047BEA0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x28.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047C470(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x30.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047C480(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x34.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047C4C0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x44.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047C4F0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x3C.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047C590(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x40.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047C5B0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x38.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047C630(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x28.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047CC10(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x30.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047CC20(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x34.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047CC60(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x44.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047CC90(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x3C.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047CD30(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x40.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047CD50(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x38.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047CDD0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x28.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047D3B0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x30.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047D3C0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x34.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047D400(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x44.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047D430(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x3C.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047D4D0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x40.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047D4F0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x38.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047D570(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x28.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047DB50(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x30.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047DB60(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x34.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047DBA0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x44.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047DBD0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x3C.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047DC70(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x40.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047DC90(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x38.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0047DD10(void* object, float value);

/** Return the float member at receiver offset 0x44. */
float func_0047AE30(void* object);

/** Return the float member at receiver offset 0x28. */
float func_0047AE40(void* object);

/** Return the float member at receiver offset 0x30. */
float func_0047B560(void* object);

/** Return the float member at receiver offset 0x44. */
float func_0047B5D0(void* object);

/** Return the float member at receiver offset 0x28. */
float func_0047B5E0(void* object);

/** Return the float member at receiver offset 0x30. */
float func_0047BD00(void* object);

/** Return the float member at receiver offset 0x44. */
float func_0047BD70(void* object);

/** Return the float member at receiver offset 0x28. */
float func_0047BD80(void* object);

/** Return the float member at receiver offset 0x30. */
float func_0047C490(void* object);

/** Return the float member at receiver offset 0x44. */
float func_0047C500(void* object);

/** Return the float member at receiver offset 0x28. */
float func_0047C510(void* object);

/** Return the float member at receiver offset 0x30. */
float func_0047CC30(void* object);

/** Return the float member at receiver offset 0x44. */
float func_0047CCA0(void* object);

/** Return the float member at receiver offset 0x28. */
float func_0047CCB0(void* object);

/** Return the float member at receiver offset 0x30. */
float func_0047D3D0(void* object);

/** Return the float member at receiver offset 0x44. */
float func_0047D440(void* object);

/** Return the float member at receiver offset 0x28. */
float func_0047D450(void* object);

/** Return the float member at receiver offset 0x30. */
float func_0047DB70(void* object);

/** Return the float member at receiver offset 0x44. */
float func_0047DBE0(void* object);

/** Return the float member at receiver offset 0x28. */
float func_0047DBF0(void* object);

/** Return the word at receiver offset 0x48. */
u32 func_0047AE60(const void* object);

/** Return the word at receiver offset 0x50. */
u32 func_0047AEA0(const void* object);

/** Return the word at receiver offset 0x48. */
u32 func_0047B600(const void* object);

/** Return the word at receiver offset 0x50. */
u32 func_0047B640(const void* object);

/** Return the word at receiver offset 0x48. */
u32 func_0047BDA0(const void* object);

/** Return the word at receiver offset 0x50. */
u32 func_0047BDE0(const void* object);

/** Return the word at receiver offset 0x48. */
u32 func_0047C530(const void* object);

/** Return the word at receiver offset 0x50. */
u32 func_0047C570(const void* object);

/** Return the word at receiver offset 0x48. */
u32 func_0047CCD0(const void* object);

/** Return the word at receiver offset 0x50. */
u32 func_0047CD10(const void* object);

/** Return the word at receiver offset 0x48. */
u32 func_0047D470(const void* object);

/** Return the word at receiver offset 0x50. */
u32 func_0047D4B0(const void* object);

/** Return the word at receiver offset 0x48. */
u32 func_0047DC10(const void* object);

/** Return the word at receiver offset 0x50. */
u32 func_0047DC50(const void* object);

/** Return the word at receiver offset 0x1C. */
u32 func_0047DDA0(const void* object);

/** Return the word at receiver offset 0xC. */
u32 func_0047DDB0(const void* object);

/** Return the word at receiver offset 0x10. */
u32 func_0047DDC0(const void* object);

/** Store the word at receiver offset 0x48. */
void func_0047AE50(void* object, u32 value);

/** Store the word at receiver offset 0x50. */
void func_0047AE90(void* object, u32 value);

/** Store the word at receiver offset 0x48. */
void func_0047B5F0(void* object, u32 value);

/** Store the word at receiver offset 0x50. */
void func_0047B630(void* object, u32 value);

/** Store the word at receiver offset 0x48. */
void func_0047BD90(void* object, u32 value);

/** Store the word at receiver offset 0x50. */
void func_0047BDD0(void* object, u32 value);

/** Store the word at receiver offset 0x48. */
void func_0047C520(void* object, u32 value);

/** Store the word at receiver offset 0x50. */
void func_0047C560(void* object, u32 value);

/** Store the word at receiver offset 0x48. */
void func_0047CCC0(void* object, u32 value);

/** Store the word at receiver offset 0x50. */
void func_0047CD00(void* object, u32 value);

/** Store the word at receiver offset 0x48. */
void func_0047D460(void* object, u32 value);

/** Store the word at receiver offset 0x50. */
void func_0047D4A0(void* object, u32 value);

/** Store the word at receiver offset 0x48. */
void func_0047DC00(void* object, u32 value);

/** Store the word at receiver offset 0x50. */
void func_0047DC40(void* object, u32 value);

/** Store the byte at receiver offset 0x4F. */
void func_0047AE70(void* object, u8 value);

/** Store the byte at receiver offset 0x4E. */
void func_0047AE80(void* object, u8 value);

/** Store the byte at receiver offset 0x55. */
void func_0047AEB0(void* object, u8 value);

/** Store the byte at receiver offset 0x54. */
void func_0047AED0(void* object, u8 value);

/** Store the byte at receiver offset 0x4D. */
void func_0047B570(void* object, u8 value);

/** Store the byte at receiver offset 0x56. */
void func_0047B5A0(void* object, u8 value);

/** Store the byte at receiver offset 0x4F. */
void func_0047B610(void* object, u8 value);

/** Store the byte at receiver offset 0x4E. */
void func_0047B620(void* object, u8 value);

/** Store the byte at receiver offset 0x55. */
void func_0047B650(void* object, u8 value);

/** Store the byte at receiver offset 0x54. */
void func_0047B670(void* object, u8 value);

/** Store the byte at receiver offset 0x4D. */
void func_0047BD10(void* object, u8 value);

/** Store the byte at receiver offset 0x56. */
void func_0047BD40(void* object, u8 value);

/** Store the byte at receiver offset 0x4F. */
void func_0047BDB0(void* object, u8 value);

/** Store the byte at receiver offset 0x4E. */
void func_0047BDC0(void* object, u8 value);

/** Store the byte at receiver offset 0x55. */
void func_0047BDF0(void* object, u8 value);

/** Store the byte at receiver offset 0x54. */
void func_0047BE10(void* object, u8 value);

/** Store the byte at receiver offset 0x4D. */
void func_0047C4A0(void* object, u8 value);

/** Store the byte at receiver offset 0x56. */
void func_0047C4D0(void* object, u8 value);

/** Store the byte at receiver offset 0x4F. */
void func_0047C540(void* object, u8 value);

/** Store the byte at receiver offset 0x4E. */
void func_0047C550(void* object, u8 value);

/** Store the byte at receiver offset 0x55. */
void func_0047C580(void* object, u8 value);

/** Store the byte at receiver offset 0x54. */
void func_0047C5A0(void* object, u8 value);

/** Store the byte at receiver offset 0x4D. */
void func_0047CC40(void* object, u8 value);

/** Store the byte at receiver offset 0x56. */
void func_0047CC70(void* object, u8 value);

/** Store the byte at receiver offset 0x4F. */
void func_0047CCE0(void* object, u8 value);

/** Store the byte at receiver offset 0x4E. */
void func_0047CCF0(void* object, u8 value);

/** Store the byte at receiver offset 0x55. */
void func_0047CD20(void* object, u8 value);

/** Store the byte at receiver offset 0x54. */
void func_0047CD40(void* object, u8 value);

/** Store the byte at receiver offset 0x4D. */
void func_0047D3E0(void* object, u8 value);

/** Store the byte at receiver offset 0x56. */
void func_0047D410(void* object, u8 value);

/** Store the byte at receiver offset 0x4F. */
void func_0047D480(void* object, u8 value);

/** Store the byte at receiver offset 0x4E. */
void func_0047D490(void* object, u8 value);

/** Store the byte at receiver offset 0x55. */
void func_0047D4C0(void* object, u8 value);

/** Store the byte at receiver offset 0x54. */
void func_0047D4E0(void* object, u8 value);

/** Store the byte at receiver offset 0x4D. */
void func_0047DB80(void* object, u8 value);

/** Store the byte at receiver offset 0x56. */
void func_0047DBB0(void* object, u8 value);

/** Store the byte at receiver offset 0x4F. */
void func_0047DC20(void* object, u8 value);

/** Store the byte at receiver offset 0x4E. */
void func_0047DC30(void* object, u8 value);

/** Store the byte at receiver offset 0x55. */
void func_0047DC60(void* object, u8 value);

/** Store the byte at receiver offset 0x54. */
void func_0047DC80(void* object, u8 value);

/** Return the unsigned byte at receiver offset 0x4D. */
u8 func_0047B580(const void* object);

/** Return the unsigned byte at receiver offset 0x56. */
u8 func_0047B5B0(const void* object);

/** Return the unsigned byte at receiver offset 0x4D. */
u8 func_0047BD20(const void* object);

/** Return the unsigned byte at receiver offset 0x56. */
u8 func_0047BD50(const void* object);

/** Return the unsigned byte at receiver offset 0x4D. */
u8 func_0047C4B0(const void* object);

/** Return the unsigned byte at receiver offset 0x56. */
u8 func_0047C4E0(const void* object);

/** Return the unsigned byte at receiver offset 0x4D. */
u8 func_0047CC50(const void* object);

/** Return the unsigned byte at receiver offset 0x56. */
u8 func_0047CC80(const void* object);

/** Return the unsigned byte at receiver offset 0x4D. */
u8 func_0047D3F0(const void* object);

/** Return the unsigned byte at receiver offset 0x56. */
u8 func_0047D420(const void* object);

/** Return the unsigned byte at receiver offset 0x4D. */
u8 func_0047DB90(const void* object);

/** Return the unsigned byte at receiver offset 0x56. */
u8 func_0047DBC0(const void* object);

/** Return whether the receiver's word at offset 0x14 is nonzero. */
s32 func_0047DDE0(void* receiver);

/** Return the fixed integer value 1. */
s32 func_0047AFF0(void* object);

/** Return the fixed integer value 1. */
s32 func_0047B790(void* object);

/** Return the fixed integer value 1. */
s32 func_0047BF30(void* object);

/** Return the fixed integer value 1. */
s32 func_0047C6C0(void* object);

/** Return the fixed integer value 1. */
s32 func_0047CE60(void* object);

/** Return the fixed integer value 1. */
s32 func_0047D600(void* object);

/** Return the fixed integer value 31. */
s32 func_0047DDD0(void* object);

/** Return the fixed value 0. */
s32 func_0047AF80(void* object);

/** Return the fixed value 0. */
s32 func_0047AFA0(void* object);

/** Return the fixed value 0. */
s32 func_0047B720(void* object);

/** Return the fixed value 0. */
s32 func_0047B740(void* object);

/** Return the fixed value 0. */
s32 func_0047BEC0(void* object);

/** Return the fixed value 0. */
s32 func_0047BEE0(void* object);

/** Return the fixed value 0. */
s32 func_0047C650(void* object);

/** Return the fixed value 0. */
s32 func_0047C670(void* object);

/** Return the fixed value 0. */
s32 func_0047CDF0(void* object);

/** Return the fixed value 0. */
s32 func_0047CE10(void* object);

/** Return the fixed value 0. */
s32 func_0047D590(void* object);

/** Return the fixed value 0. */
s32 func_0047D5B0(void* object);

/** Return the fixed value 0. */
s32 func_0047DD30(void* object);

/** Return the fixed value 0. */
s32 func_0047DD50(void* object);

void func_0047AF70(void* object);

void func_0047AF90(void* object);

void func_0047AFE0(void* object);

void func_0047B710(void* object);

void func_0047B730(void* object);

void func_0047B780(void* object);

void func_0047BEB0(void* object);

void func_0047BED0(void* object);

void func_0047BF20(void* object);

void func_0047C640(void* object);

void func_0047C660(void* object);

void func_0047C6B0(void* object);

void func_0047CDE0(void* object);

void func_0047CE00(void* object);

void func_0047CE50(void* object);

void func_0047D580(void* object);

void func_0047D5A0(void* object);

void func_0047D5F0(void* object);

void func_0047DD20(void* object);

void func_0047DD40(void* object);

/** Store a byte source and word, then set state 0x57 from the source byte. */
void func_0047AEF0(void* object, const u8* source, u32 value);

/** Store a byte source and word, then set state 0x57 from the source byte. */
void func_0047B690(void* object, const u8* source, u32 value);

/** Store a byte source and word, then set state 0x57 from the source byte. */
void func_0047BE30(void* object, const u8* source, u32 value);

/** Store a byte source and word, then set state 0x57 from the source byte. */
void func_0047C5C0(void* object, const u8* source, u32 value);

/** Store a byte source and word, then set state 0x57 from the source byte. */
void func_0047CD60(void* object, const u8* source, u32 value);

/** Store a byte source and word, then set state 0x57 from the source byte. */
void func_0047D500(void* object, const u8* source, u32 value);

/** Store a byte source and word, then set state 0x57 from the source byte. */
void func_0047DCA0(void* object, const u8* source, u32 value);

/** Clear two pointer fields and set the byte at receiver offset 0x57 from enabled. */
void func_0047AF30(void* object, s32 enabled);

/** Clear two pointer fields and set the byte at receiver offset 0x57 from enabled. */
void func_0047B6D0(void* object, s32 enabled);

/** Clear two pointer fields and set the byte at receiver offset 0x57 from enabled. */
void func_0047BE70(void* object, s32 enabled);

/** Clear two pointer fields and set the byte at receiver offset 0x57 from enabled. */
void func_0047C600(void* object, s32 enabled);

/** Clear two pointer fields and set the byte at receiver offset 0x57 from enabled. */
void func_0047CDA0(void* object, s32 enabled);

/** Clear two pointer fields and set the byte at receiver offset 0x57 from enabled. */
void func_0047D540(void* object, s32 enabled);

/** Clear two pointer fields and set the byte at receiver offset 0x57 from enabled. */
void func_0047DCE0(void* object, s32 enabled);

/** Clear the word at receiver offset 0x2C and copy four aligned values from the source. */
void func_0047AFB0(void* object, const void* source);

/** Clear the word at receiver offset 0x2C and copy four aligned values from the source. */
void func_0047B750(void* object, const void* source);

/** Clear the word at receiver offset 0x2C and copy four aligned values from the source. */
void func_0047BEF0(void* object, const void* source);

/** Clear the word at receiver offset 0x2C and copy four aligned values from the source. */
void func_0047C680(void* object, const void* source);

/** Clear the word at receiver offset 0x2C and copy four aligned values from the source. */
void func_0047CE20(void* object, const void* source);

/** Clear the word at receiver offset 0x2C and copy four aligned values from the source. */
void func_0047D5C0(void* object, const void* source);

/** Return the 64-byte table entry at row * (count - 1) + column. */
void* func_0047DD80(void* object, s32 row, s32 column);

/** Return the table address at base + index * 320. */
void* func_0047DD60(void* object, s32 index);

/** Partial grid emitter with vtable D_175DE0 in main data; slot 0x18 is still pure here. */
class LibClass175DE0 : public LibGridB0
{
public:
    /** @brief Start emitting with unit scale, one particle per emission and no emitters. */
    LibClass175DE0()
    {
        trail_spacing = 1.0f;
        trail_scale = 0;
        primary_emitter = 0;
        emission_kind = 0;
        trail_color_mode = 0;
        primary_emission_count = 1;
        secondary_emitter = 0;
        secondary_emission_count = 1;
        trail_mode = 0;
        skip_frame_playback = 0;
        track_bounds = 1;
    }

    virtual ~LibClass175DE0()
    {
    }

    virtual void func_slot0C();

    virtual void func_slot20();

    virtual void after_rebuild();

    virtual s32 rebuilds_every_frame();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual float get_particle_size();

    virtual void set_particle_size(float value);

    virtual void bind_grid_frame_resource(void* header, void* records);

    virtual void clear_grid_frame_resource(s32 skip_playback);

    virtual void func_slot5C(u8 mode);

    virtual void func_slot60();

    virtual void func_slot64(float value);

    virtual void func_slot68(u8 value);

    virtual void func_slot6C();

    virtual void func_slot70(float value);

    virtual void func_slot74();

    virtual void func_slot78(float value);

    virtual void func_slot7C(u32 value);

    virtual void func_slot80();

    virtual void func_slot84(u8 value);

    virtual void func_slot88(u8 flags);

    virtual void func_slot8C(u32 value);

    virtual void func_slot90();

    virtual void func_slot94(u8 value);

    virtual void func_slot98(float value);

    virtual void func_slot9C(float value);

    virtual void func_slotA0(u8 flags);

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB8();

    virtual void func_slotBC();

    float particle_size;
    s32 index;
    float emission_value;
    float trail_alpha_step;
    float trail_spacing;
    float secondary_emission_interval;
    float secondary_emission_scale;
    s32 trail_scale;
    LibParticleEmitter* primary_emitter;
    u8 emission_kind;
    u8 trail_color_mode;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibParticleEmitter* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 trail_mode;
    u8 skip_frame_playback;
    u8 unk58[0x58];

    /**
     * @brief Set how the grid emits and the value that goes with it.
     * @param kind Emission kind.
     * @param value Emission value.
     */
    void set_emission(u8 kind, float value)
    {
        emission_kind = kind;
        emission_value = value;
    }
};

/** Partial grid with vtable D_175760 in main data. */
class LibClass175760 : public LibClass175DE0
{
public:
    /** @brief Start without either buffer. */
    LibClass175760()
    {
        lights = 0;
        colliders = 0;
    }

    virtual ~LibClass175760()
    {
    }

    virtual void fill_batch();

    LibLightPointerList* lights;
    LibColliderList* colliders;
    u8 unkb8[8];
};

/** Partial grid with vtable D_175D10 in main data. */
class LibClass175D10 : public LibClass175DE0
{
public:
    LibClass175D10()
    {
    }

    virtual ~LibClass175D10()
    {
    }

    virtual void fill_batch();
};

/** Partial grid emitter with vtable D_176050 in main data; slot 0x18 is still pure here. */
class LibClass176050 : public LibClass177410
{
public:
    /** @brief Start emitting with unit scale, one particle per emission and no emitters. */
    LibClass176050()
    {
        trail_spacing = 1.0f;
        trail_scale = 0;
        primary_emitter = 0;
        emission_kind = 0;
        trail_color_mode = 0;
        primary_emission_count = 1;
        secondary_emitter = 0;
        secondary_emission_count = 1;
        trail_mode = 0;
        skip_frame_playback = 0;
        track_bounds = 1;
    }

    virtual ~LibClass176050()
    {
    }

    virtual void func_slot0C();

    virtual void func_slot20();

    virtual void after_rebuild();

    virtual s32 rebuilds_every_frame();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual float get_particle_size();

    virtual void set_particle_size(float value);

    virtual void bind_grid_frame_resource(void* header, void* records);

    virtual void clear_grid_frame_resource(s32 skip_playback);

    virtual void func_slot5C(u8 mode);

    virtual void func_slot60();

    virtual void func_slot64(float value);

    virtual void func_slot68(u8 value);

    virtual void func_slot6C();

    virtual void func_slot70(float value);

    virtual void func_slot74();

    virtual void func_slot78(float value);

    virtual void func_slot7C(u32 value);

    virtual void func_slot80();

    virtual void func_slot84(u8 value);

    virtual void func_slot88(u8 flags);

    virtual void func_slot8C(u32 value);

    virtual void func_slot90();

    virtual void func_slot94(u8 value);

    virtual void func_slot98(float value);

    virtual void func_slot9C(float value);

    virtual void func_slotA0(u8 flags);

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB8();

    virtual void func_slotBC();

    float particle_size;
    s32 index;
    float emission_value;
    float trail_alpha_step;
    float trail_spacing;
    float secondary_emission_interval;
    float secondary_emission_scale;
    s32 trail_scale;
    LibParticleEmitter* primary_emitter;
    u8 emission_kind;
    u8 trail_color_mode;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibParticleEmitter* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 trail_mode;
    u8 skip_frame_playback;
    u8 unk58[0x58];

    /**
     * @brief Set how the grid emits and the value that goes with it.
     * @param kind Emission kind.
     * @param value Emission value.
     */
    void set_emission(u8 kind, float value)
    {
        emission_kind = kind;
        emission_value = value;
    }
};

/** Partial grid with vtable D_175900 in main data. */
class LibKind4Particles80 : public LibClass176050
{
public:
    /** @brief Start without either buffer. */
    LibKind4Particles80()
    {
        lights = 0;
        colliders = 0;
    }

    virtual ~LibKind4Particles80()
    {
    }

    virtual void fill_batch();

    LibLightPointerList* lights;
    LibColliderList* colliders;
    u8 unkb8[8];
};

/** Partial grid with vtable D_175F80 in main data. */
class LibClass175F80 : public LibClass176050
{
public:
    LibClass175F80()
    {
    }

    virtual ~LibClass175F80()
    {
    }

    virtual void fill_batch();
};

/** Partial grid emitter with vtable D_175B70 in main data; slot 0x18 is still pure here. */
class LibClass175B70 : public LibClass1775B0
{
public:
    /** @brief Start emitting with unit scale, one particle per emission and no emitters. */
    LibClass175B70()
    {
        trail_spacing = 1.0f;
        trail_scale = 0;
        primary_emitter = 0;
        emission_kind = 0;
        trail_color_mode = 0;
        primary_emission_count = 1;
        secondary_emitter = 0;
        secondary_emission_count = 1;
        trail_mode = 0;
        skip_frame_playback = 0;
        track_bounds = 1;
    }

    virtual ~LibClass175B70()
    {
    }

    virtual void func_slot0C();

    virtual void func_slot20();

    virtual void after_rebuild();

    virtual s32 rebuilds_every_frame();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual float get_particle_size();

    virtual void set_particle_size(float value);

    virtual void bind_grid_frame_resource(void* header, void* records);

    virtual void clear_grid_frame_resource(s32 skip_playback);

    virtual void func_slot5C(u8 mode);

    virtual void func_slot60();

    virtual void func_slot64(float value);

    virtual void func_slot68(u8 value);

    virtual void func_slot6C();

    virtual void func_slot70(float value);

    virtual void func_slot74();

    virtual void func_slot78(float value);

    virtual void func_slot7C(u32 value);

    virtual void func_slot80();

    virtual void func_slot84(u8 value);

    virtual void func_slot88(u8 flags);

    virtual void func_slot8C(u32 value);

    virtual void func_slot90();

    virtual void func_slot94(u8 value);

    virtual void func_slot98(float value);

    virtual void func_slot9C(float value);

    virtual void func_slotA0(u8 flags);

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB8();

    virtual void func_slotBC();

    float particle_size;
    s32 index;
    float emission_value;
    float trail_alpha_step;
    float trail_spacing;
    float secondary_emission_interval;
    float secondary_emission_scale;
    s32 trail_scale;
    LibParticleEmitter* primary_emitter;
    u8 emission_kind;
    u8 trail_color_mode;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibParticleEmitter* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 trail_mode;
    u8 skip_frame_playback;
    u8 unk58[0x58];

    /**
     * @brief Set how the grid emits and the value that goes with it.
     * @param kind Emission kind.
     * @param value Emission value.
     */
    void set_emission(u8 kind, float value)
    {
        emission_kind = kind;
        emission_value = value;
    }
};

/** Partial grid with vtable D_175AA0 in main data. */
class LibClass175AA0 : public LibClass175B70
{
public:
    LibClass175AA0()
    {
    }

    virtual ~LibClass175AA0()
    {
    }

    virtual void fill_batch();
};

/** Partial grid emitter with vtable D_1762C0 in main data; slot 0x18 is still pure here. */
class LibClass1762C0 : public LibGrid90
{
public:
    /** @brief Start emitting with unit scale, one particle per emission and no emitters. */
    LibClass1762C0()
    {
        trail_spacing = 1.0f;
        trail_scale = 0;
        primary_emitter = 0;
        emission_kind = 0;
        trail_color_mode = 0;
        primary_emission_count = 1;
        secondary_emitter = 0;
        secondary_emission_count = 1;
        trail_mode = 0;
        skip_frame_playback = 0;
        track_bounds = 1;
    }

    virtual ~LibClass1762C0()
    {
    }

    virtual void func_slot0C();

    virtual void func_slot20();

    virtual void after_rebuild();

    virtual s32 rebuilds_every_frame();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual float get_particle_size();

    virtual void set_particle_size(float value);

    virtual void bind_grid_frame_resource(void* header, void* records);

    virtual void clear_grid_frame_resource(s32 skip_playback);

    virtual void func_slot5C(u8 mode);

    virtual void func_slot60();

    virtual void func_slot64(float value);

    virtual void func_slot68(u8 value);

    virtual void func_slot6C();

    virtual void func_slot70(float value);

    virtual void func_slot74();

    virtual void func_slot78(float value);

    virtual void func_slot7C(u32 value);

    virtual void func_slot80();

    virtual void func_slot84(u8 value);

    virtual void func_slot88(u8 flags);

    virtual void func_slot8C(u32 value);

    virtual void func_slot90();

    virtual void func_slot94(u8 value);

    virtual void func_slot98(float value);

    virtual void func_slot9C(float value);

    virtual void func_slotA0(u8 flags);

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB8();

    virtual void func_slotBC();

    float particle_size;
    s32 index;
    float emission_value;
    float trail_alpha_step;
    float trail_spacing;
    float secondary_emission_interval;
    float secondary_emission_scale;
    s32 trail_scale;
    LibParticleEmitter* primary_emitter;
    u8 emission_kind;
    u8 trail_color_mode;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibParticleEmitter* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 trail_mode;
    u8 skip_frame_playback;
    u8 unk58[0x58];

    /**
     * @brief Set how the grid emits and the value that goes with it.
     * @param kind Emission kind.
     * @param value Emission value.
     */
    void set_emission(u8 kind, float value)
    {
        emission_kind = kind;
        emission_value = value;
    }
};

/** Partial grid with vtable D_1761F0 in main data. */
class LibClass1761F0 : public LibClass1762C0
{
public:
    LibClass1761F0()
    {
    }

    virtual ~LibClass1761F0()
    {
    }

    virtual void fill_batch();
};

/** Partial grid emitter with vtable D_176530 in main data; slot 0x18 is still pure here. */
class LibClass176530 : public LibClass177270
{
public:
    /** @brief Start emitting with unit scale, one particle per emission and no emitters. */
    LibClass176530()
    {
        trail_spacing = 1.0f;
        trail_scale = 0;
        primary_emitter = 0;
        emission_kind = 0;
        trail_color_mode = 0;
        primary_emission_count = 1;
        secondary_emitter = 0;
        secondary_emission_count = 1;
        trail_mode = 0;
        skip_frame_playback = 0;
        track_bounds = 1;
    }

    virtual ~LibClass176530()
    {
    }

    virtual void func_slot0C();

    virtual void func_slot20();

    virtual void after_rebuild();

    virtual s32 rebuilds_every_frame();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual float get_particle_size();

    virtual void set_particle_size(float value);

    virtual void bind_grid_frame_resource(void* header, void* records);

    virtual void clear_grid_frame_resource(s32 skip_playback);

    virtual void func_slot5C(u8 mode);

    virtual void func_slot60();

    virtual void func_slot64(float value);

    virtual void func_slot68(u8 value);

    virtual void func_slot6C();

    virtual void func_slot70(float value);

    virtual void func_slot74();

    virtual void func_slot78(float value);

    virtual void func_slot7C(u32 value);

    virtual void func_slot80();

    virtual void func_slot84(u8 value);

    virtual void func_slot88(u8 flags);

    virtual void func_slot8C(u32 value);

    virtual void func_slot90();

    virtual void func_slot94(u8 value);

    virtual void func_slot98(float value);

    virtual void func_slot9C(float value);

    virtual void func_slotA0(u8 flags);

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB8();

    virtual void func_slotBC();

    float particle_size;
    s32 index;
    float emission_value;
    float trail_alpha_step;
    float trail_spacing;
    float secondary_emission_interval;
    float secondary_emission_scale;
    s32 trail_scale;
    LibParticleEmitter* primary_emitter;
    u8 emission_kind;
    u8 trail_color_mode;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibParticleEmitter* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 trail_mode;
    u8 skip_frame_playback;
    u8 unk58[0x58];

    /**
     * @brief Set how the grid emits and the value that goes with it.
     * @param kind Emission kind.
     * @param value Emission value.
     */
    void set_emission(u8 kind, float value)
    {
        emission_kind = kind;
        emission_value = value;
    }
};

/** Partial grid with vtable D_176460 in main data. */
class LibClass176460 : public LibClass176530
{
public:
    LibClass176460()
    {
    }

    virtual ~LibClass176460()
    {
    }

    virtual void fill_batch();
};

/** Partial grid emitter with vtable D_176940 in main data; slot 0x18 is still pure here. */
class LibClass176940 : public LibGrid60
{
public:
    /** @brief Start emitting with unit scale, one particle per emission and no emitters. */
    LibClass176940()
    {
        trail_spacing = 1.0f;
        trail_scale = 0;
        primary_emitter = 0;
        emission_kind = 0;
        trail_color_mode = 0;
        primary_emission_count = 1;
        secondary_emitter = 0;
        secondary_emission_count = 1;
        trail_mode = 0;
        skip_frame_playback = 0;
        track_bounds = 1;
    }

    virtual ~LibClass176940()
    {
    }

    virtual void func_slot0C();

    virtual void func_slot20();

    virtual void after_rebuild();

    virtual s32 rebuilds_every_frame();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual float get_particle_size();

    virtual void set_particle_size(float value);

    virtual void bind_grid_frame_resource(void* header, void* records);

    virtual void clear_grid_frame_resource(s32 skip_playback);

    virtual void func_slot5C(u8 mode);

    virtual void func_slot60();

    virtual void func_slot64(float value);

    virtual void func_slot68(u8 value);

    virtual void func_slot6C();

    virtual void func_slot70(float value);

    virtual void func_slot74();

    virtual void func_slot78(float value);

    virtual void func_slot7C(u32 value);

    virtual void func_slot80();

    virtual void func_slot84(u8 value);

    virtual void func_slot88(u8 flags);

    virtual void func_slot8C(u32 value);

    virtual void func_slot90();

    virtual void func_slot94(u8 value);

    virtual void func_slot98(float value);

    virtual void func_slot9C(float value);

    virtual void func_slotA0(u8 flags);

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB8();

    virtual void func_slotBC();

    float particle_size;
    s32 index;
    float emission_value;
    float trail_alpha_step;
    float trail_spacing;
    float secondary_emission_interval;
    float secondary_emission_scale;
    s32 trail_scale;
    LibParticleEmitter* primary_emitter;
    u8 emission_kind;
    u8 trail_color_mode;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibParticleEmitter* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 trail_mode;
    u8 skip_frame_playback;
    u8 unk58[0x58];

    /**
     * @brief Set how the grid emits and the value that goes with it.
     * @param kind Emission kind.
     * @param value Emission value.
     */
    void set_emission(u8 kind, float value)
    {
        emission_kind = kind;
        emission_value = value;
    }
};

/** Partial grid with vtable D_1766D0 in main data. */
class LibClass1766D0 : public LibClass176940
{
public:
    LibClass1766D0()
    {
    }

    virtual ~LibClass1766D0()
    {
    }

    virtual void fill_batch();
};

/** Partial grid with vtable D_176870 in main data. */
class LibClass176870 : public LibClass176940
{
public:
    LibClass176870()
    {
    }

    virtual ~LibClass176870()
    {
    }

    virtual void fill_batch();
};

/** Partial grid with vtable D_176AE0 in main data. */
class LibClass176AE0 : public LibClass173DA0
{
public:
    LibClass176AE0()
    {
    }

    virtual ~LibClass176AE0()
    {
    }

    virtual void fill_batch();
};

/** Partial grid with vtable D_176C80 in main data. */
class LibClass176C80 : public LibClass173DA0
{
public:
    LibClass176C80()
    {
    }

    virtual ~LibClass176C80()
    {
    }

    virtual void fill_batch();
};

/** Partial grid emitter with vtable D_176EF0 in main data; slot 0x18 is still pure here. */
class LibClass176EF0 : public LibGrid120
{
public:
    /** @brief Start emitting with unit scale, one particle per emission and no emitters. */
    LibClass176EF0()
    {
        trail_spacing = 1.0f;
        trail_scale = 0;
        primary_emitter = 0;
        emission_kind = 0;
        trail_color_mode = 0;
        primary_emission_count = 1;
        secondary_emitter = 0;
        secondary_emission_count = 1;
        trail_mode = 0;
        skip_frame_playback = 0;
        track_bounds = 1;
    }

    virtual ~LibClass176EF0()
    {
    }

    virtual void func_slot0C();

    virtual void func_slot20();

    virtual void after_rebuild();

    virtual s32 rebuilds_every_frame();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual float get_particle_size();

    virtual void set_particle_size(float value);

    virtual void bind_grid_frame_resource(void* header, void* records);

    virtual void clear_grid_frame_resource(s32 skip_playback);

    virtual void func_slot5C(u8 mode);

    virtual void func_slot60();

    virtual void func_slot64(float value);

    virtual void func_slot68(u8 value);

    virtual void func_slot6C();

    virtual void func_slot70(float value);

    virtual void func_slot74();

    virtual void func_slot78(float value);

    virtual void func_slot7C(u32 value);

    virtual void func_slot80();

    virtual void func_slot84(u8 value);

    virtual void func_slot88(u8 flags);

    virtual void func_slot8C(u32 value);

    virtual void func_slot90();

    virtual void func_slot94(u8 value);

    virtual void func_slot98(float value);

    virtual void func_slot9C(float value);

    virtual void func_slotA0(u8 flags);

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB8();

    virtual void func_slotBC();

    float particle_size;
    s32 index;
    float emission_value;
    float trail_alpha_step;
    float trail_spacing;
    float secondary_emission_interval;
    float secondary_emission_scale;
    s32 trail_scale;
    LibParticleEmitter* primary_emitter;
    u8 emission_kind;
    u8 trail_color_mode;
    u8 primary_emission_flags;
    u8 primary_emission_count;
    LibParticleEmitter* secondary_emitter;
    u8 secondary_emission_flags;
    u8 secondary_emission_count;
    u8 trail_mode;
    u8 skip_frame_playback;
    u8 unk58[0x58];

    /**
     * @brief Set how the grid emits and the value that goes with it.
     * @param kind Emission kind.
     * @param value Emission value.
     */
    void set_emission(u8 kind, float value)
    {
        emission_kind = kind;
        emission_value = value;
    }
};

/** Partial grid with vtable D_176E20 in main data. */
class LibClass176E20 : public LibClass176EF0
{
public:
    LibClass176E20()
    {
    }

    virtual ~LibClass176E20()
    {
    }

    virtual void fill_batch();
};

/** Partial grid with vtable D_1755C0 in main data. */
class LibClass1755C0 : public LibScriptedParticles140
{
public:
    LibClass1755C0()
    {
    }

    virtual ~LibClass1755C0();

};

/** Partial grid with vtable D_175690 in main data. */
class LibClass175690 : public LibClass175760
{
public:
    LibClass175690()
    {
    }

    virtual ~LibClass175690();
};

/** Partial grid with vtable D_175830 in main data. */
class LibSceneKind4Particles80 : public LibKind4Particles80
{
public:
    LibSceneKind4Particles80()
    {
    }

    virtual ~LibSceneKind4Particles80();
};

/** Partial grid with vtable D_1759D0 in main data. */
class LibClass1759D0 : public LibClass175AA0
{
public:
    LibClass1759D0()
    {
    }

    virtual ~LibClass1759D0();
};

/** Partial grid with vtable D_175C40 in main data. */
class LibClass175C40 : public LibClass175D10
{
public:
    LibClass175C40()
    {
    }

    virtual ~LibClass175C40();
};

/** Partial grid with vtable D_175EB0 in main data. */
class LibClass175EB0 : public LibClass175F80
{
public:
    LibClass175EB0()
    {
    }

    virtual ~LibClass175EB0();
};

/** Partial grid with vtable D_176120 in main data. */
class LibClass176120 : public LibClass1761F0
{
public:
    LibClass176120()
    {
    }

    virtual ~LibClass176120();
};

/** Partial grid with vtable D_176390 in main data. */
class LibClass176390 : public LibClass176460
{
public:
    LibClass176390()
    {
    }

    virtual ~LibClass176390();
};

/** Partial grid with vtable D_176600 in main data. */
class LibClass176600 : public LibClass1766D0
{
public:
    LibClass176600()
    {
    }

    virtual ~LibClass176600();
};

/** Partial grid with vtable D_1767A0 in main data. */
class LibClass1767A0 : public LibClass176870
{
public:
    LibClass1767A0()
    {
    }

    virtual ~LibClass1767A0();
};

/** Partial grid with vtable D_176A10 in main data. */
class LibClass176A10 : public LibClass176AE0
{
public:
    LibClass176A10()
    {
    }

    virtual ~LibClass176A10();
};

/** Partial grid with vtable D_176BB0 in main data. */
class LibClass176BB0 : public LibClass176C80
{
public:
    LibClass176BB0()
    {
    }

    virtual ~LibClass176BB0();
};

/** Partial grid with vtable D_176D50 in main data. */
class LibClass176D50 : public LibClass176E20
{
public:
    LibClass176D50()
    {
    }

    virtual ~LibClass176D50();
};

#endif
