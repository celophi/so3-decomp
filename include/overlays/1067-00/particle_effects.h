#ifndef SO3_OVERLAYS_1067_00_PARTICLE_EFFECTS_H
#define SO3_OVERLAYS_1067_00_PARTICLE_EFFECTS_H

#include "types.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/1067-00/field_loader.h"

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

/** Partial source for the receiver's copied float state. */
typedef struct FieldFloatSourceAF0
{
    u8 unk00[0xAF0];
    float unkAF0;
} FieldFloatSourceAF0;

/** Partial receiver containing its signed iteration count. */
typedef struct FieldObject1559A0
{
    u32 func_00280620();

    void func_00280630(FieldFloatSourceAF0* actor);

    float func_00280640();

    void func_002826D0();

    float func_002826E0();

    void func_00282700(FieldGridFrameHeader* header, FieldGridFrameRecord* records);

    s32 func_00282750();

    s32 func_00282790();

    void func_00282820(float value);

    float func_00282830();

    u8 func_00282860();

    float func_002828A0();

    u8 unk00[0x28];
    s32 unk28;
} FieldObject1559A0;

/** Partial receiver containing its signed iteration count. */
typedef struct FieldObject155B80
{
    u32 func_002808F0();

    void func_00280900(FieldFloatSourceAF0* actor);

    float func_00280910();

    u8 unk00[0x28];
    s32 unk28;
} FieldObject155B80;

/** Partial receiver containing its signed iteration count. */
typedef struct FieldObject155D90
{
    u32 func_00280BC0();

    void func_00280BD0(FieldFloatSourceAF0* actor);

    float func_00280BE0();

    u8 unk00[0x28];
    s32 unk28;
} FieldObject155D90;

/** Partial receiver containing its signed iteration count. */
typedef struct FieldObject156150
{
    u32 func_00280F70();

    void func_00280F80(FieldFloatSourceAF0* actor);

    float func_00280F90();

    u8 unk00[0x28];
    s32 unk28;
} FieldObject156150;

/** Partial receiver containing its signed iteration count. */
typedef struct FieldObject156400
{
    u32 func_002811D0();

    void func_002811E0(FieldFloatSourceAF0* actor);

    float func_002811F0();

    u8 unk00[0x28];
    s32 unk28;
} FieldObject156400;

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
void func_00282900(FieldObject155C50* object, FieldGridFrameHeader* header, FieldGridFrameRecord* records);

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
void func_00282B00(FieldObject155E60* object, FieldGridFrameHeader* header, FieldGridFrameRecord* records);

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
void func_00282D00(FieldObject156220* object, FieldGridFrameHeader* header, FieldGridFrameRecord* records);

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
void func_00282F00(FieldObject1564D0* object, FieldGridFrameHeader* header, FieldGridFrameRecord* records);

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
void func_00283100(FieldObject156080* object, FieldGridFrameHeader* header, FieldGridFrameRecord* records);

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

/** Partial Field object with vtable D_155810 in main data. */
class FieldClass155810 : public FieldClass152740
{
public:
    /** @brief Set flag bit 4 and clear the owner's actor ID. */
    inline FieldClass155810();

    virtual ~FieldClass155810();

    /** @brief Release one use of the keyed context object, then delete this object. */
    virtual void release();

    /** @brief Run the base handler, detach the object and delete it. */
    virtual void func_slot20();

    u32 unk270;
};

/** Partial Field object with vtable D_155B40 in main data. */
class FieldClass155B40 : public FieldEffect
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

/** Partial FieldEffect with vtable D_155D20 in main data. */
class FieldClass155D20 : public FieldEffect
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

/** Partial FieldGridElement with vtable D_1565E0 in main data; its only virtual is the destructor. */
class FieldClass1565E0 : public FieldGridElement
{
public:
    FieldClass1565E0();

    virtual ~FieldClass1565E0();

    u8 unk04[0x7C];
};

/** Partial 96-byte grid element with vtable D_156620 in main data. */
class FieldClass156620 : public FieldGridElement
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
class FieldClass156610 : public FieldGridElement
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
class FieldClass156600 : public FieldGridElement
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
class FieldClass1565F0 : public FieldGridElement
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
class FieldClass156710 : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldClass156710();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass156710();

    void* row_at(s32 index);

    void* cell_at(s32 row, s32 column);

    FieldGridBitset* func_00283800();

    s32 func_00283810();

    s32 func_00283820();

    u32 func_00283830();

    s32 func_00283840();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldClass156710* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize(s32 rows, s32 columns);

    float func_00286440();

    u8* base14;
    FieldClass156620* unk18;
    FieldGridBitset* unk1C;
    u8* base20;
    FieldGridSubElement* unk24;
};

/** Partial grid of FieldClass156610 cells with vtable D_1567E0 in main data. */
class FieldClass1567E0 : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldClass1567E0();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass1567E0();

    void* row_at(s32 index);

    void* cell_at(s32 row, s32 column);

    FieldGridBitset* func_002836D0();

    s32 func_002836E0();

    s32 func_002836F0();

    u32 func_00283700();

    s32 func_00283710();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldClass1567E0* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize(s32 rows, s32 columns);

    float func_00286430();

    u8* base14;
    FieldClass156610* unk18;
    FieldGridBitset* unk1C;
    u8* base20;
    FieldGridSubElement* unk24;
};

/** Partial grid of FieldClass156600 cells with vtable D_1568B0 in main data. */
class FieldClass1568B0 : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldClass1568B0();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass1568B0();

    void* row_at(s32 index);

    void* cell_at(s32 row, s32 column);

    FieldGridBitset* func_002835B0();

    s32 func_002835C0();

    s32 func_002835D0();

    u32 func_002835E0();

    s32 func_002835F0();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldClass1568B0* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize(s32 rows, s32 columns);

    float func_00286420();

    u8* base14;
    FieldClass156600* unk18;
    FieldGridBitset* unk1C;
    u8* base20;
    FieldGridSubElement* unk24;
};

/** Partial grid of FieldClass1565F0 cells with vtable D_156980 in main data. */
class FieldClass156980 : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldClass156980();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass156980();

    void* row_at(s32 index);

    void* cell_at(s32 row, s32 column);

    FieldGridBitset* func_00283480();

    s32 func_00283490();

    s32 func_002834A0();

    u32 func_002834B0();

    s32 func_002834C0();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldClass156980* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize(s32 rows, s32 columns);

    float func_00286410();

    u8* base14;
    FieldClass1565F0* unk18;
    FieldGridBitset* unk1C;
    u8* base20;
    FieldGridSubElement* unk24;
};

/** Partial grid of FieldClass1565E0 cells with vtable D_156A50 in main data. */
class FieldClass156A50 : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldClass156A50();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass156A50();

    void* row_at(s32 index);

    void* cell_at(s32 row, s32 column);

    FieldGridBitset* func_00283350();

    s32 func_00283360();

    s32 func_00283370();

    u32 func_00283380();

    s32 func_00283390();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldClass156A50* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize(s32 rows, s32 columns);

    float func_00286400();

    u8* base14;
    FieldClass1565E0* unk18;
    FieldGridBitset* unk1C;
    u8* base20;
    FieldGridSubElement* unk24;
};

/** Partial 128-byte grid element with vtable D_156630 in main data. */
class FieldClass156630 : public FieldGridElement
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
class FieldClass156640 : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldClass156640();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass156640();

    void* row_at(s32 index);

    void* cell_at(s32 row, s32 column);

    FieldGridBitset* func_00283920();

    s32 func_00283930();

    s32 func_00283940();

    u32 func_00283950();

    s32 func_00283960();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldClass156640* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize(s32 rows, s32 columns);

    float func_00286450();

    u8* base14;
    FieldClass156630* unk18;
    FieldGridBitset* unk1C;
    u8* base20;
    FieldGridSubElement* unk24;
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
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    FieldGridFrameHeader* frame_header;
    FieldGridFrameRecord* frame_records;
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

    // FieldGrid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldGridBitset* func_slot30();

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

    // FieldGrid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldGridBitset* func_slot30();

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
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    FieldGridFrameHeader* frame_header;
    FieldGridFrameRecord* frame_records;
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
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    FieldGridFrameHeader* frame_header;
    FieldGridFrameRecord* frame_records;
    u8 skip_frame_playback;
};

/** Partial FieldClass1564D0 with vtable D_156400 in main data. */
class FieldClass156400 : public FieldClass1564D0
{
public:
    virtual ~FieldClass156400();

    // FieldGrid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldGridBitset* func_slot30();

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

    // FieldGrid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldGridBitset* func_slot30();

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

    // FieldGrid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldGridBitset* func_slot30();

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

/** Partial FieldParticleEffect object with vtable D_156C40 in main data. */
class FieldClass156C40 : public FieldParticleEffect
{
public:
    /** @brief Use key 3 and clear the word at 0x28. */
    FieldClass156C40()
    {
        key = 3;
        unk28 = 0;
    }

    virtual ~FieldClass156C40()
    {
    }

    /** @brief Run the base update, then slot 0x20 while bit 2 is set. */
    virtual void update();

    /**
     * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 2.
     * @param target Linked image model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief Do nothing. */
    virtual void func_slot20();

    /** @brief Create the grid for this object. */
    virtual void func_slot30();

    u32 unk28;
};

/** The field's spark burst effect (vtable D_155F70 in main data); g_spark_effect holds the one instance. */
class FieldSparkEffect : public FieldClass156C40
{
public:
    /** @brief Clear g_spark_effect if it refers to this object, then destroy the object. */
    virtual ~FieldSparkEffect();

    /** @brief Run the FieldClass156C40 update. */
    virtual void update();

    /**
     * @brief Claim up to 32 particle cells around a position, one per unit of the vector's length, and launch each with a
     *        random reddish colour, size and upward velocity that grows with the length.
     * @param position Centre of the burst.
     * @param vector Vector whose length sets the cell count and launch speed.
     */
    void burst(const FieldVec4A* position, const FieldVec4A* vector);
};

extern FieldSparkEffect* g_spark_effect;

#endif
