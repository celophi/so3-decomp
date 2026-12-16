#ifndef SO3_OVERLAYS_1067_00_PARTICLE_EFFECTS_H
#define SO3_OVERLAYS_1067_00_PARTICLE_EFFECTS_H

#include "types.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/1067-00/field_loader.h"

#ifdef __cplusplus
class FieldClass156640;
class FieldClass156710;
class FieldClass1567E0;
class FieldClass1568B0;
class FieldClass156980;
class FieldClass156A50;
struct FieldFloatSourceAF0;
struct FieldObject155C50;
struct FieldObject155E60;
struct FieldObject156080;
struct FieldObject156220;
struct FieldObject1564D0;
struct FieldVec4A;
struct FieldVec4B;
#else
typedef struct FieldClass156640 FieldClass156640;
typedef struct FieldClass156710 FieldClass156710;
typedef struct FieldClass1567E0 FieldClass1567E0;
typedef struct FieldClass1568B0 FieldClass1568B0;
typedef struct FieldClass156980 FieldClass156980;
typedef struct FieldClass156A50 FieldClass156A50;
typedef struct FieldObject155C50 FieldObject155C50;
typedef struct FieldObject155E60 FieldObject155E60;
typedef struct FieldObject156080 FieldObject156080;
typedef struct FieldObject156220 FieldObject156220;
typedef struct FieldObject1564D0 FieldObject1564D0;
typedef struct FieldVec4A FieldVec4A;
typedef struct FieldVec4B FieldVec4B;
#endif

/** Partial source for the receiver's copied float state. */
typedef struct FieldFloatSourceAF0
{
    u8 unk00[0xAF0];
    float unkAF0;
} FieldFloatSourceAF0;

/** Partial receiver containing its signed iteration count. */
typedef struct FieldObject1559A0
{
    u8 unk00[0x28];
    s32 unk28;
} FieldObject1559A0;

/** Partial receiver containing its signed iteration count. */
typedef struct FieldObject155B80
{
    u8 unk00[0x28];
    s32 unk28;
} FieldObject155B80;

/** Partial receiver containing its signed iteration count. */
typedef struct FieldObject155D90
{
    u8 unk00[0x28];
    s32 unk28;
} FieldObject155D90;

/** Partial receiver containing its signed iteration count. */
typedef struct FieldObject156150
{
    u8 unk00[0x28];
    s32 unk28;
} FieldObject156150;

/** Partial receiver containing its signed iteration count. */
typedef struct FieldObject156400
{
    u8 unk00[0x28];
    s32 unk28;
} FieldObject156400;
#ifdef __cplusplus

extern "C" {

/**
 * @brief Return the ground height nearest a point's height, falling back to the lowest one.
 * @param loader Loader holding the current field object.
 * @param position Point to test.
 * @return The nearest height, the point's own height when none is reported, or zero without a current object.
 */
float func_00259040(FieldClass153CD0* loader, const FieldVec4A* position);
}

#endif
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Release the attached object and clear the reference count.
 * @param object Holder of the attached object.
 */
void func_00280AF0(FieldHeldObject20* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 3.
 */
u32 func_00280620(FieldObject1559A0* object);

/**
 * @brief Reset the signed iteration count.
 * @param object Callback receiver.
 * @param actor Actor supplied by the dispatcher.
 */
void func_00280630(FieldObject1559A0* object, FieldFloatSourceAF0* actor);

/**
 * @brief Return the floating-point limit.
 * @param object Callback receiver.
 * @return Always 2500.0f.
 */
float func_00280640(FieldObject1559A0* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 3.
 */
u32 func_002808F0(FieldObject155B80* object);

/**
 * @brief Reset the signed iteration count.
 * @param object Callback receiver.
 * @param actor Actor supplied by the dispatcher.
 */
void func_00280900(FieldObject155B80* object, FieldFloatSourceAF0* actor);

/**
 * @brief Return the floating-point limit.
 * @param object Callback receiver.
 * @return Always 2500.0f.
 */
float func_00280910(FieldObject155B80* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 3.
 */
u32 func_00280BC0(FieldObject155D90* object);

/**
 * @brief Reset the signed iteration count.
 * @param object Callback receiver.
 * @param actor Actor supplied by the dispatcher.
 */
void func_00280BD0(FieldObject155D90* object, FieldFloatSourceAF0* actor);

/**
 * @brief Return the floating-point limit.
 * @param object Callback receiver.
 * @return Always 2500.0f.
 */
float func_00280BE0(FieldObject155D90* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 3.
 */
u32 func_00280F70(FieldObject156150* object);

/**
 * @brief Reset the signed iteration count.
 * @param object Callback receiver.
 * @param actor Actor supplied by the dispatcher.
 */
void func_00280F80(FieldObject156150* object, FieldFloatSourceAF0* actor);

/**
 * @brief Return the floating-point limit.
 * @param object Callback receiver.
 * @return Always 2500.0f.
 */
float func_00280F90(FieldObject156150* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 3.
 */
u32 func_002811D0(FieldObject156400* object);

/**
 * @brief Reset the signed iteration count.
 * @param object Callback receiver.
 * @param actor Actor supplied by the dispatcher.
 */
void func_002811E0(FieldObject156400* object, FieldFloatSourceAF0* actor);

/**
 * @brief Return the floating-point limit.
 * @param object Callback receiver.
 * @return Always 2500.0f.
 */
float func_002811F0(FieldObject156400* object);

/**
 * @brief Leave the receiver unchanged after processing.
 * @param object Callback receiver.
 */
void func_002826D0(FieldObject1559A0* object);

/**
 * @brief Return the floating-point limit.
 * @param object Callback receiver.
 * @return Always 100.0f.
 */
float func_002826E0(FieldObject1559A0* object);

/**
 * @brief Leave resource binding unchanged.
 * @param object Callback receiver.
 * @param header Resource descriptor supplied by the caller.
 * @param records Resource records supplied by the caller.
 */
void func_00282700(FieldObject1559A0* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records);

/**
 * @brief Report the default count for callback slot 0x80.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282750(FieldObject1559A0* object);

/**
 * @brief Report the default count for callback slot 0x90.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282790(FieldObject1559A0* object);

/**
 * @brief Leave the receiver unchanged for the scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00282820(FieldObject1559A0* object, float value);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_00282830(FieldObject1559A0* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_002828A0(FieldObject1559A0* object);

/**
 * @brief Report the default mode value.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_00282860(FieldObject1559A0* object);

/**
 * @brief Leave the receiver unchanged after processing.
 * @param object Callback receiver.
 */
void func_002828D0(FieldObject155C50* object);

/**
 * @brief Return the default floating-point limit.
 * @param object Callback receiver.
 * @return Always 100.0f.
 */
float func_002828E0(FieldObject155C50* object);

/**
 * @brief Leave resource binding unchanged.
 * @param object Callback receiver.
 * @param header Resource descriptor supplied by the caller.
 * @param records Resource records supplied by the caller.
 */
void func_00282900(FieldObject155C50* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records);

/**
 * @brief Report the default count for callback slot 0x80.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282950(FieldObject155C50* object);

/**
 * @brief Report the default count for callback slot 0x90.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282990(FieldObject155C50* object);

/**
 * @brief Leave the receiver unchanged for the scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00282A20(FieldObject155C50* object, float value);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_00282A30(FieldObject155C50* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_00282AA0(FieldObject155C50* object);

/**
 * @brief Report the default mode value.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_00282A60(FieldObject155C50* object);

/**
 * @brief Leave the receiver unchanged after processing.
 * @param object Callback receiver.
 */
void func_00282AD0(FieldObject155E60* object);

/**
 * @brief Return the default floating-point limit.
 * @param object Callback receiver.
 * @return Always 100.0f.
 */
float func_00282AE0(FieldObject155E60* object);

/**
 * @brief Leave resource binding unchanged.
 * @param object Callback receiver.
 * @param header Resource descriptor supplied by the caller.
 * @param records Resource records supplied by the caller.
 */
void func_00282B00(FieldObject155E60* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records);

/**
 * @brief Report the default count for callback slot 0x80.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282B50(FieldObject155E60* object);

/**
 * @brief Report the default count for callback slot 0x90.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282B90(FieldObject155E60* object);

/**
 * @brief Leave the receiver unchanged for the scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00282C20(FieldObject155E60* object, float value);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_00282C30(FieldObject155E60* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_00282CA0(FieldObject155E60* object);

/**
 * @brief Report the default mode value.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_00282C60(FieldObject155E60* object);

/**
 * @brief Leave the receiver unchanged after processing.
 * @param object Callback receiver.
 */
void func_00282CD0(FieldObject156220* object);

/**
 * @brief Return the default floating-point limit.
 * @param object Callback receiver.
 * @return Always 100.0f.
 */
float func_00282CE0(FieldObject156220* object);

/**
 * @brief Leave resource binding unchanged.
 * @param object Callback receiver.
 * @param header Resource descriptor supplied by the caller.
 * @param records Resource records supplied by the caller.
 */
void func_00282D00(FieldObject156220* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records);

/**
 * @brief Report the default count for callback slot 0x80.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282D50(FieldObject156220* object);

/**
 * @brief Report the default count for callback slot 0x90.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282D90(FieldObject156220* object);

/**
 * @brief Leave the receiver unchanged for the scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00282E20(FieldObject156220* object, float value);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_00282E30(FieldObject156220* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_00282EA0(FieldObject156220* object);

/**
 * @brief Report the default mode value.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_00282E60(FieldObject156220* object);

/**
 * @brief Leave the receiver unchanged after processing.
 * @param object Callback receiver.
 */
void func_00282ED0(FieldObject1564D0* object);

/**
 * @brief Return the default floating-point limit.
 * @param object Callback receiver.
 * @return Always 100.0f.
 */
float func_00282EE0(FieldObject1564D0* object);

/**
 * @brief Leave resource binding unchanged.
 * @param object Callback receiver.
 * @param header Resource descriptor supplied by the caller.
 * @param records Resource records supplied by the caller.
 */
void func_00282F00(FieldObject1564D0* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records);

/**
 * @brief Report the default count for callback slot 0x80.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282F50(FieldObject1564D0* object);

/**
 * @brief Report the default count for callback slot 0x90.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00282F90(FieldObject1564D0* object);

/**
 * @brief Leave the receiver unchanged for the scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00283020(FieldObject1564D0* object, float value);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_00283030(FieldObject1564D0* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_002830A0(FieldObject1564D0* object);

/**
 * @brief Report the default mode value.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_00283060(FieldObject1564D0* object);

/**
 * @brief Leave the receiver unchanged after processing.
 * @param object Callback receiver.
 */
void func_002830D0(FieldObject156080* object);

/**
 * @brief Return the default floating-point limit.
 * @param object Callback receiver.
 * @return Always 100.0f.
 */
float func_002830E0(FieldObject156080* object);

/**
 * @brief Leave resource binding unchanged.
 * @param object Callback receiver.
 * @param header Resource descriptor supplied by the caller.
 * @param records Resource records supplied by the caller.
 */
void func_00283100(FieldObject156080* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records);

/**
 * @brief Report the default count for callback slot 0x80.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00283150(FieldObject156080* object);

/**
 * @brief Report the default count for callback slot 0x90.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00283190(FieldObject156080* object);

/**
 * @brief Leave the receiver unchanged for the scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00283220(FieldObject156080* object, float value);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_00283230(FieldObject156080* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_002832A0(FieldObject156080* object);

/**
 * @brief Report the default mode value.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_00283260(FieldObject156080* object);

/**
 * @brief Get the address of an element in the 128-byte-stride array.
 * @param object Receiver holding the array base.
 * @param index Element index.
 * @return Address of the indexed element.
 */
void* func_00283320(FieldClass156A50* object, s32 index);

/**
 * @brief Get an address in the receiver's 64-byte-stride grid.
 * @param object Receiver holding the grid width and base.
 * @param row Row index.
 * @param column Column index.
 * @return Address selected by the row and column.
 */
void* func_00283330(FieldClass156A50* object, s32 row, s32 column);

/**
 * @brief Get the associated bitset object.
 * @param object Callback receiver.
 * @return Stored bitset object pointer.
 */
FieldBitset154E80* func_00283350(FieldClass156A50* object);

/**
 * @brief Get the first configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0xC.
 */
s32 func_00283360(FieldClass156A50* object);

/**
 * @brief Get the second configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0x10.
 */
s32 func_00283370(FieldClass156A50* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 0x20.
 */
u32 func_00283380(FieldClass156A50* object);

/**
 * @brief Report whether the receiver has an array at offset 0x14.
 * @param object Receiver holding the optional array.
 * @return One when the array exists, otherwise zero.
 */
s32 func_00283390(FieldClass156A50* object);

/**
 * @brief Get the address of an element in the 80-byte-stride array.
 * @param object Receiver holding the array base.
 * @param index Element index.
 * @return Address of the indexed element.
 */
void* func_00283440(FieldClass156980* object, s32 index);

/**
 * @brief Get an address in the receiver's 64-byte-stride grid.
 * @param object Receiver holding the grid width and base.
 * @param row Row index.
 * @param column Column index.
 * @return Address selected by the row and column.
 */
void* func_00283460(FieldClass156980* object, s32 row, s32 column);

/**
 * @brief Get the associated bitset object.
 * @param object Callback receiver.
 * @return Stored bitset object pointer.
 */
FieldBitset154E80* func_00283480(FieldClass156980* object);

/**
 * @brief Get the first configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0xC.
 */
s32 func_00283490(FieldClass156980* object);

/**
 * @brief Get the second configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0x10.
 */
s32 func_002834A0(FieldClass156980* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 1.
 */
u32 func_002834B0(FieldClass156980* object);

/**
 * @brief Report whether the receiver has an array at offset 0x14.
 * @param object Receiver holding the optional array.
 * @return One when the array exists, otherwise zero.
 */
s32 func_002834C0(FieldClass156980* object);

/**
 * @brief Get the address of an element in the 112-byte-stride array.
 * @param object Receiver holding the array base.
 * @param index Element index.
 * @return Address of the indexed element.
 */
void* func_00283570(FieldClass1568B0* object, s32 index);

/**
 * @brief Get an address in the receiver's 64-byte-stride grid.
 * @param object Receiver holding the grid width and base.
 * @param row Row index.
 * @param column Column index.
 * @return Address selected by the row and column.
 */
void* func_00283590(FieldClass1568B0* object, s32 row, s32 column);

/**
 * @brief Get the associated bitset object.
 * @param object Callback receiver.
 * @return Stored bitset object pointer.
 */
FieldBitset154E80* func_002835B0(FieldClass1568B0* object);

/**
 * @brief Get the first configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0xC.
 */
s32 func_002835C0(FieldClass1568B0* object);

/**
 * @brief Get the second configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0x10.
 */
s32 func_002835D0(FieldClass1568B0* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 0x20.
 */
u32 func_002835E0(FieldClass1568B0* object);

/**
 * @brief Report whether the receiver has an array at offset 0x14.
 * @param object Receiver holding the optional array.
 * @return One when the array exists, otherwise zero.
 */
s32 func_002835F0(FieldClass1568B0* object);

/**
 * @brief Get the address of an element in the 128-byte-stride array.
 * @param object Receiver holding the array base.
 * @param index Element index.
 * @return Address of the indexed element.
 */
void* func_002836A0(FieldClass1567E0* object, s32 index);

/**
 * @brief Get an address in the receiver's 64-byte-stride grid.
 * @param object Receiver holding the grid width and base.
 * @param row Row index.
 * @param column Column index.
 * @return Address selected by the row and column.
 */
void* func_002836B0(FieldClass1567E0* object, s32 row, s32 column);

/**
 * @brief Get the associated bitset object.
 * @param object Callback receiver.
 * @return Stored bitset object pointer.
 */
FieldBitset154E80* func_002836D0(FieldClass1567E0* object);

/**
 * @brief Get the first configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0xC.
 */
s32 func_002836E0(FieldClass1567E0* object);

/**
 * @brief Get the second configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0x10.
 */
s32 func_002836F0(FieldClass1567E0* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 0x20.
 */
u32 func_00283700(FieldClass1567E0* object);

/**
 * @brief Report whether the receiver has an array at offset 0x14.
 * @param object Receiver holding the optional array.
 * @return One when the array exists, otherwise zero.
 */
s32 func_00283710(FieldClass1567E0* object);

/**
 * @brief Get the address of an element in the 96-byte-stride array.
 * @param object Receiver holding the array base.
 * @param index Element index.
 * @return Address of the indexed element.
 */
void* func_002837C0(FieldClass156710* object, s32 index);

/**
 * @brief Get an address in the receiver's 64-byte-stride grid.
 * @param object Receiver holding the grid width and base.
 * @param row Row index.
 * @param column Column index.
 * @return Address selected by the row and column.
 */
void* func_002837E0(FieldClass156710* object, s32 row, s32 column);

/**
 * @brief Get the associated bitset object.
 * @param object Callback receiver.
 * @return Stored bitset object pointer.
 */
FieldBitset154E80* func_00283800(FieldClass156710* object);

/**
 * @brief Get the first configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0xC.
 */
s32 func_00283810(FieldClass156710* object);

/**
 * @brief Get the second configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0x10.
 */
s32 func_00283820(FieldClass156710* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 1.
 */
u32 func_00283830(FieldClass156710* object);

/**
 * @brief Report whether the receiver has an array at offset 0x14.
 * @param object Receiver holding the optional array.
 * @return One when the array exists, otherwise zero.
 */
s32 func_00283840(FieldClass156710* object);

/**
 * @brief Get the address of an element in the 128-byte-stride array.
 * @param object Receiver holding the array base.
 * @param index Element index.
 * @return Address of the indexed element.
 */
void* func_002838F0(FieldClass156640* object, s32 index);

/**
 * @brief Get an address in the receiver's 64-byte-stride grid.
 * @param object Receiver holding the grid width and base.
 * @param row Row index.
 * @param column Column index.
 * @return Address selected by the row and column.
 */
void* func_00283900(FieldClass156640* object, s32 row, s32 column);

/**
 * @brief Get the associated bitset object.
 * @param object Callback receiver.
 * @return Stored bitset object pointer.
 */
FieldBitset154E80* func_00283920(FieldClass156640* object);

/**
 * @brief Get the first configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0xC.
 */
s32 func_00283930(FieldClass156640* object);

/**
 * @brief Get the second configured dimension.
 * @param object Callback receiver.
 * @return Signed dimension stored at offset 0x10.
 */
s32 func_00283940(FieldClass156640* object);

/**
 * @brief Report the supported operation flags.
 * @param object Callback receiver.
 * @return Always 0x20.
 */
u32 func_00283950(FieldClass156640* object);

/**
 * @brief Report whether the receiver has an array at offset 0x14.
 * @param object Receiver holding the optional array.
 * @return One when the array exists, otherwise zero.
 */
s32 func_00283960(FieldClass156640* object);

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_002839B0(FieldClass156640* object, s32 rows, s32 columns);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 1.0f.
 */
float func_00286400(FieldClass156A50* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 1.0f.
 */
float func_00286410(FieldClass156980* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 1.0f.
 */
float func_00286420(FieldClass1568B0* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 1.0f.
 */
float func_00286430(FieldClass1567E0* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 1.0f.
 */
float func_00286440(FieldClass156710* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 1.0f.
 */
float func_00286450(FieldClass156640* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0027F3D0(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver or first argument; unused.
 * @return Always 1.
 */
s32 func_00280660(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver or first argument; unused.
 * @return Always 1.
 */
s32 func_00280930(void* object);

/**
 * @brief Return the fixed value 4.
 * @param object Receiver or first argument; unused.
 * @return Always 4.
 */
s32 func_00280AE0(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver or first argument; unused.
 * @return Always 1.
 */
s32 func_00280C00(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver or first argument; unused.
 * @return Always 1.
 */
s32 func_00280FB0(void* object);

/**
 * @brief Return the fixed value 1.
 * @param object Receiver or first argument; unused.
 * @return Always 1.
 */
s32 func_00281210(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002826C0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002826F0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282710(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282720(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282730(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282740(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282760(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282770(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282780(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002827A0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002827B0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002827C0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002827D0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002827E0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002827F0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282800(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282810(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282840(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282850(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282870(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282880(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282890(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002828B0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002828C0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002828F0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282910(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282920(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282930(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282940(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282960(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282970(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282980(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002829A0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002829B0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002829C0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002829D0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002829E0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002829F0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282A00(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282A10(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282A40(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282A50(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282A70(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282A80(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282A90(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282AB0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282AC0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282AF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282B10(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282B20(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282B30(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282B40(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282B60(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282B70(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282B80(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282BA0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282BB0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282BC0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282BD0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282BE0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282BF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282C00(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282C10(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282C40(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282C50(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282C70(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282C80(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282C90(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282CB0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282CC0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282CF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282D10(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282D20(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282D30(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282D40(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282D60(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282D70(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282D80(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282DA0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282DB0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282DC0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282DD0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282DE0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282DF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282E00(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282E10(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282E40(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282E50(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282E70(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282E80(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282E90(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282EB0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282EC0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282EF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282F10(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282F20(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282F30(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282F40(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282F60(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282F70(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282F80(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282FA0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282FB0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282FC0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282FD0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00282FE0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00282FF0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283000(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00283010(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283040(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283050(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283070(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00283080(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283090(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002830B0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002830C0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002830F0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283110(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283120(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283130(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283140(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283160(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283170(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283180(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002831A0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002831B0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002831C0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002831D0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002831E0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002831F0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283200(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00283210(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283240(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283250(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283270(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00283280(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00283290(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002832B0(void* object);

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_002840B0(FieldClass156710* object, s32 rows, s32 columns);

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_002847F0(FieldClass1567E0* object, s32 rows, s32 columns);

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_00284EE0(FieldClass1568B0* object, s32 rows, s32 columns);

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_002855F0(FieldClass156980* object, s32 rows, s32 columns);

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_00285D10(FieldClass156A50* object, s32 rows, s32 columns);

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00283970(FieldClass156640* object, const FieldClass156640* other);

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00283850(FieldClass156710* object, const FieldClass156710* other);

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00283720(FieldClass1567E0* object, const FieldClass1567E0* other);

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00283600(FieldClass1568B0* object, const FieldClass1568B0* other);

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_002834D0(FieldClass156980* object, const FieldClass156980* other);

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_002833A0(FieldClass156A50* object, const FieldClass156A50* other);
#ifdef __cplusplus
}
#endif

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

/** 0x30-byte output record of a particle cell pass. */
struct FieldParticleOutput
{
    FieldVec4B unk00;
    FieldVec4B unk10;
    FieldVec4B unk20;
};

/** Partial FieldClass154E70 with vtable D_1565E0 in main data; its only virtual is the destructor. */
class FieldClass1565E0 : public FieldClass154E70
{
public:
    FieldClass1565E0();

    virtual ~FieldClass1565E0();

    u8 unk04[0x7C];
};

/** Partial 96-byte grid element with vtable D_156620 in main data. */
class FieldClass156620 : public FieldClass154E70
{
public:
    /** @brief Start with a random delay from 60 to 120 and cleared state. */
    FieldClass156620();

    virtual ~FieldClass156620();

    u8 unk04[0x2C];
    float unk30;
    u8 unk34[4];
    s32 unk38;
    u8 unk3C[0x14];
    u8 unk50;
    u8 unk51[0xF];
};

/** Partial 128-byte grid element with vtable D_156610 in main data. */
class FieldClass156610 : public FieldClass154E70
{
public:
    /** @brief Start with a unit scale. */
    FieldClass156610();

    virtual ~FieldClass156610();

    u8 unk04[0x5C];
    float unk60;
    u8 unk64[0x1C];
};

/** Partial 112-byte grid element with vtable D_156600 in main data. */
class FieldClass156600 : public FieldClass154E70
{
public:
    /** @brief Start with a cleared word and a unit scale. */
    FieldClass156600();

    virtual ~FieldClass156600();

    u8 unk04[0x5C];
    s32 unk60;
    float unk64;
    u8 unk68[8];
};

/** Partial 80-byte grid element with vtable D_1565F0 in main data. */
class FieldClass1565F0 : public FieldClass154E70
{
public:
    /** @brief Start with a 64.0 extent and the first flag set. */
    FieldClass1565F0();

    virtual ~FieldClass1565F0();

    u8 unk04[0x3C];
    float unk40;
    u8 unk44_0 : 1;
    u8 unk44_1_7 : 7;
    u8 unk45[0xB];
};

/** Partial grid of FieldClass156620 cells with vtable D_156710 in main data. */
class FieldClass156710 : public FieldClass154D50
{
public:
    /** @brief Start with no storage. */
    FieldClass156710();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass156710();

    u8* base14;
    FieldClass156620* unk18;
    FieldBitset154E80* unk1C;
    u8* base20;
    FieldClass154E60* unk24;
};

/** Partial grid of FieldClass156610 cells with vtable D_1567E0 in main data. */
class FieldClass1567E0 : public FieldClass154D50
{
public:
    /** @brief Start with no storage. */
    FieldClass1567E0();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass1567E0();

    u8* base14;
    FieldClass156610* unk18;
    FieldBitset154E80* unk1C;
    u8* base20;
    FieldClass154E60* unk24;
};

/** Partial grid of FieldClass156600 cells with vtable D_1568B0 in main data. */
class FieldClass1568B0 : public FieldClass154D50
{
public:
    /** @brief Start with no storage. */
    FieldClass1568B0();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass1568B0();

    u8* base14;
    FieldClass156600* unk18;
    FieldBitset154E80* unk1C;
    u8* base20;
    FieldClass154E60* unk24;
};

/** Partial grid of FieldClass1565F0 cells with vtable D_156980 in main data. */
class FieldClass156980 : public FieldClass154D50
{
public:
    /** @brief Start with no storage. */
    FieldClass156980();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass156980();

    u8* base14;
    FieldClass1565F0* unk18;
    FieldBitset154E80* unk1C;
    u8* base20;
    FieldClass154E60* unk24;
};

/** Partial grid of FieldClass1565E0 cells with vtable D_156A50 in main data. */
class FieldClass156A50 : public FieldClass154D50
{
public:
    /** @brief Start with no storage. */
    FieldClass156A50();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass156A50();

    u8* base14;
    FieldClass1565E0* unk18;
    FieldBitset154E80* unk1C;
    u8* base20;
    FieldClass154E60* unk24;
};

/** Partial 128-byte grid element with vtable D_156630 in main data. */
class FieldClass156630 : public FieldClass154E70
{
public:
    /** @brief Start with a unit scale and no flags. */
    FieldClass156630();

    virtual ~FieldClass156630();

    u8 unk04[0x5C];
    float unk60;
    s32 unk64;
    u8 unk68[0x18];
};

/** Partial grid of FieldClass156630 cells with vtable D_156640 in main data. */
class FieldClass156640 : public FieldClass154D50
{
public:
    /** @brief Start with no storage. */
    FieldClass156640();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass156640();

    u8* base14;
    FieldClass156630* unk18;
    FieldBitset154E80* unk1C;
    u8* base20;
    FieldClass154E60* unk24;
};

/** Partial FieldClass156A50 with vtable D_1559A0 in main data. */
class FieldClass1559A0 : public FieldClass156A50
{
public:
    /** @brief Clear the iteration count. */
    FieldClass1559A0()
    {
        unk28 = 0;
    }

    virtual ~FieldClass1559A0()
    {
    }

    s32 unk28;
};

/** Partial FieldClass156980 with vtable D_155C50 in main data. */
class FieldClass155C50 : public FieldClass156980
{
public:
    /** @brief Clear the iteration count. */
    FieldClass155C50()
    {
        unk28 = 0;
    }

    virtual ~FieldClass155C50()
    {
    }

    s32 unk28;
};

/** Partial FieldClass1568B0 with vtable D_155E60 in main data. */
class FieldClass155E60 : public FieldClass1568B0
{
public:
    /** @brief Clear the iteration count. */
    FieldClass155E60()
    {
        unk28 = 0;
    }

    virtual ~FieldClass155E60()
    {
    }

    s32 unk28;
};

/** Partial FieldClass156640 with vtable D_156080 in main data. */
class FieldClass156080 : public FieldClass156640
{
public:
    /** @brief Clear the iteration count. */
    FieldClass156080()
    {
        unk28 = 0;
    }

    virtual ~FieldClass156080()
    {
    }

    s32 unk28;
};

/** Partial FieldClass1567E0 with vtable D_156220 in main data. */
class FieldClass156220 : public FieldClass1567E0
{
public:
    /** @brief Clear the iteration count. */
    FieldClass156220()
    {
        unk28 = 0;
    }

    virtual ~FieldClass156220()
    {
    }

    s32 unk28;
};

/** Partial FieldClass156710 with vtable D_1564D0 in main data. */
class FieldClass1564D0 : public FieldClass156710
{
public:
    /** @brief Clear the iteration count. */
    FieldClass1564D0()
    {
        unk28 = 0;
    }

    virtual ~FieldClass1564D0()
    {
    }

    s32 unk28;
};

/** Partial FieldClass1559A0 with vtable D_155A70 in main data. */
class FieldClass155A70 : public FieldClass1559A0
{
public:
    /** @brief Clear the two words and the flag. */
    FieldClass155A70()
    {
        frame_header = 0;
        frame_records = 0;
        skip_frame_playback = 0;
    }

    virtual ~FieldClass155A70()
    {
    }

    /**
     * @brief Advance the active cells' frame vectors and playback state into an output batch.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldGridOutputRecord records, each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
     */
    virtual void func_002729A0(s32 capacity, void* output, s32 preserve_row_vector);

    FieldResourceHeader273720* frame_header;
    FieldResourceRecord273720* frame_records;
    u8 skip_frame_playback;
};

/** Partial FieldClass155C50 with vtable D_155B80 in main data. */
class FieldClass155B80 : public FieldClass155C50
{
public:
    /** @brief Clear state bit 0. */
    FieldClass155B80()
    {
        unk2c_0 = 0;
    }

    virtual ~FieldClass155B80();

    // FieldClass154D50 slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldBitset154E80* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 rows, s32 columns);

    u8 unk2c_0 : 1;
    u8 unk2c_1_7 : 7;
    u8 unk2d[3];
};

/** Partial FieldClass155E60 with vtable D_155D90 in main data. */
class FieldClass155D90 : public FieldClass155E60
{
public:
    virtual ~FieldClass155D90();

    // FieldClass154D50 slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldBitset154E80* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 rows, s32 columns);
};

/** Partial FieldClass156080 with vtable D_155FB0 in main data. */
class FieldClass155FB0 : public FieldClass156080
{
public:
    /** @brief Clear the two words and the flag. */
    FieldClass155FB0()
    {
        frame_header = 0;
        frame_records = 0;
        skip_frame_playback = 0;
    }

    virtual ~FieldClass155FB0()
    {
    }

    /**
     * @brief Advance the active cells' frame vectors and playback state into an output batch.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldGridOutputRecord records, each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
     */
    virtual void func_002729A0(s32 capacity, void* output, s32 preserve_row_vector);

    FieldResourceHeader273720* frame_header;
    FieldResourceRecord273720* frame_records;
    u8 skip_frame_playback;
};

/** Partial FieldClass156220 with vtable D_1562F0 in main data. */
class FieldClass1562F0 : public FieldClass156220
{
public:
    /** @brief Clear the two words and the flag. */
    FieldClass1562F0()
    {
        frame_header = 0;
        frame_records = 0;
        skip_frame_playback = 0;
    }

    virtual ~FieldClass1562F0()
    {
    }

    /**
     * @brief Advance the active cells' frame vectors and playback state into an output batch.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldGridOutputRecord records, each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
     */
    virtual void func_002729A0(s32 capacity, void* output, s32 preserve_row_vector);

    FieldResourceHeader273720* frame_header;
    FieldResourceRecord273720* frame_records;
    u8 skip_frame_playback;
};

/** Partial FieldClass1564D0 with vtable D_156400 in main data. */
class FieldClass156400 : public FieldClass1564D0
{
public:
    virtual ~FieldClass156400();

    // FieldClass154D50 slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldBitset154E80* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 rows, s32 columns);
};

/** Partial FieldClass155A70 with vtable D_1558D0 in main data. */
class FieldClass1558D0 : public FieldClass155A70
{
public:
    virtual ~FieldClass1558D0();

    // FieldClass154D50 slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldBitset154E80* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 rows, s32 columns);
};

/** Partial FieldClass1562F0 with vtable D_156150 in main data. */
class FieldClass156150 : public FieldClass1562F0
{
public:
    virtual ~FieldClass156150();

    // FieldClass154D50 slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldBitset154E80* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 rows, s32 columns);
};
#endif

/** 0x80-byte particle cell: position, colour, size, floor height and velocity. */
struct FieldParticleCell
{
    u8 unk00[0x10];
    FieldVec4B position;
    FieldVec4A colour;
    FieldGridFrameMotion motion;
    float size;
    float floor;
    u8 unk68[8];
    FieldVec4B velocity;
};

#endif
