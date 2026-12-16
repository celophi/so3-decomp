#ifndef SO3_OVERLAYS_1067_00_GRID_FRAME_H
#define SO3_OVERLAYS_1067_00_GRID_FRAME_H

#include "types.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/field_vector4.h"

#ifdef __cplusplus
struct FieldResourceHeader273720;
struct FieldResourceRecord273720;
struct FieldVec4A;
#else
typedef struct FieldVec4A FieldVec4A;
#endif

/** A vector whose fourth word can hold a frame index. */
typedef union FieldGridFrameVector
{
    FieldQword packed;
    float floats[4];

    struct
    {
        float xyz[3];
        s32 frame_index;
    } components;
} FieldGridFrameVector;

/** Behavior when playback reaches the final frame. */
enum FieldGridFrameLoopMode
{
    FIELD_GRID_FRAME_WRAP = 0,
    FIELD_GRID_FRAME_PING_PONG = 1,
    FIELD_GRID_FRAME_HOLD_LAST = 2
};

/** Per-cell frame playback state. */
typedef struct FieldGridFrameState
{
    s32 reverse;
    s32 frame_index;
    float remaining_time;
    s32 boundary_count;
} FieldGridFrameState;

/** An animated vector, its rate, and the cell's frame playback state. */
typedef struct FieldGridFrameMotion
{
    FieldVector4 value;
    FieldVector4 rate;
    FieldGridFrameState frame;
} FieldGridFrameMotion;

/** Output record containing an updated vector and an optional frame index. */
typedef struct FieldGridOutputRecord
{
    u8 unk00[0x20];
    FieldGridFrameVector frame_vector;
} FieldGridOutputRecord;

/** Leading frame count and end behavior of a grid frame resource. */
typedef struct FieldResourceHeader273720
{
    u8 frame_count;
    u8 unk01[2];
    u8 loop_mode;
} FieldResourceHeader273720;

/** Complete 0x50-byte frame record with its duration measured in frames. */
typedef struct FieldResourceRecord273720
{
    u8 unk00[0xC];
    float duration_frames;
    u8 unk10[0x40];
} FieldResourceRecord273720;

/** Complete 64-byte polymorphic secondary-array element. */
typedef struct FieldObject154E60
{
    void* vtable;
    u8 unk04[0xC];
    FieldVector4 unk10;
    FieldVector4 unk20;
    FieldGridFrameVector unk30;
} FieldObject154E60;
#ifdef __cplusplus

/** The two vectors at 0x10 in a FieldClass1550E8 cell. */
struct FieldCellVectors1550E8
{
    FieldVec4A unk10;
    FieldVec4A unk20;
};
#endif

#endif
