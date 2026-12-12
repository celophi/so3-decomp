#ifndef SO3_OVERLAYS_1067_00_TEXT_0023D390_H
#define SO3_OVERLAYS_1067_00_TEXT_0023D390_H

#include "types.h"

/** Partial receiver with a bit flag at byte offset 0x4B5. */
typedef struct FieldFlags4B5
{
    u8 unk00[0x4B5];
    u8 bit0 : 1;
    u8 rest : 7;
} FieldFlags4B5;

/** Partial receiver with a bit flag at byte offset 0x8C. */
typedef struct FieldFlags8C
{
    u8 unk00[0x8C];
    u8 low : 5;
    u8 bit5 : 1;
    u8 high : 2;
} FieldFlags8C;

/** Partial receiver with rows of six signed bytes at offset 0x66. */
typedef struct FieldRows66
{
    u8 unk00[0x66];
    s8 rows[4][6];
} FieldRows66;

/** Partial receiver with eight box corner flags at offset 0x8A, followed by the six face flags. */
typedef struct FieldBoxFlags8A
{
    u8 unk00[0x8A];
    u8 corners[8];
    u8 faces[6];
} FieldBoxFlags8A;

/** Partial receiver with an aligned 128-bit slot at offset 0x20. */
typedef struct FieldVectorSlot20
{
    u8 unk00[0x20];
    unsigned __int128 value;
} FieldVectorSlot20;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Set bit zero of the receiver byte at offset 0x4B5.
 * @param object Receiver containing the flag byte.
 * @param value Value to assign to the bit.
 */
void func_0023D3C0(FieldFlags4B5* object, u8 value);

/**
 * @brief Update bit five of the receiver byte when enabled.
 * @param object Receiver containing the flag byte.
 * @param value Bit is set when this value is zero.
 * @param enable Nonzero to update the bit.
 */
void func_0023D3E0(FieldFlags8C* object, u32 value, u32 enable);

/**
 * @brief Copy a 128-bit value into the receiver when one is supplied.
 * @param object Receiver containing the destination slot.
 * @param value Optional aligned value to copy.
 */
void func_0023D420(FieldVectorSlot20* object, const unsigned __int128* value);

/**
 * @brief Set each corner flag whose three adjoining face flags are all set; clear flags are left as they are.
 * @param box Receiver holding the corner and face flags.
 */
void func_0023D750(FieldBoxFlags8A* box);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0023D390(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0023D3A0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0023D3B0(void* object);

/** Triples of values that func_0023D5D0 looks for in a row. */
extern const s8 D_3025B0[][3];

/**
 * @brief Report whether a row holds at least two values of a reference triple before its first 0xFF.
 * @param object Receiver with the rows.
 * @param set Reference triple index.
 * @param row Row index.
 * @return One when at least two matches are found, otherwise zero.
 */
s32 func_0023D5D0(FieldRows66* object, s32 set, s32 row);

extern const s8 D_302570[][2];

/**
 * @brief Report whether two rows together hold at least four values of a reference pair before their first 0xFF.
 * @param object Receiver with the rows.
 * @param rows Index of the pair of rows to search.
 * @param pair Index of the reference pair.
 * @return True when at least four matches are found.
 */
bool func_0023D680(FieldRows66* object, s32 rows, s32 pair);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
class FieldClass153330;
class FieldVec4A;

/**
 * @brief Transform each of the body's shapes by its matrix and work out the box around all of them: the corners of
 *        each box shape, or the box around each sphere shape.
 * @param body Body owning the shapes.
 * @param min Receives the minimum corner.
 * @param max Receives the maximum corner.
 */
extern "C" void func_0023DB10(FieldClass153330* body, FieldVec4A* min, FieldVec4A* max);
#endif

#endif
