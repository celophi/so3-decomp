#ifndef SO3_OVERLAYS_1067_00_GRID_FRAME_H
#define SO3_OVERLAYS_1067_00_GRID_FRAME_H

#include "types.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/field_vector4.h"

struct FieldGridFrameHeader;
struct FieldGridFrameRecord;
struct FieldVec4A;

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

/** 0x30-byte output record of a particle cell pass: position, colour and size (y and z are the width and height). */
struct FieldParticleOutput
{
    FieldVec4B position;
    FieldVec4B colour;
    FieldVec4B size;
};

/** Output record containing an updated vector and an optional frame index. */
typedef struct FieldGridOutputRecord
{
    u8 unk00[0x20];
    FieldGridFrameVector frame_vector;
} FieldGridOutputRecord;

/** Leading frame count and end behavior of a grid frame resource. */
typedef struct FieldGridFrameHeader
{
    u8 frame_count;
    u8 unk01[2];
    u8 loop_mode;
} FieldGridFrameHeader;

/** Complete 0x50-byte frame record with its duration measured in frames. */
typedef struct FieldGridFrameRecord
{
    u8 unk00[0xC];
    float duration_frames;
    u8 unk10[0x40];
} FieldGridFrameRecord;

/** Plain layout of FieldGridSubElement, for the effects that walk the secondary elements as raw storage. */
typedef struct FieldGridSubElementData
{
    void* vtable;
    u8 unk04[0xC];
    FieldVector4 position;
    FieldVector4 color;
    FieldGridFrameVector frame_vector;
} FieldGridSubElementData;

/** Position and colour that the particle cells keep after their FieldGridElement base. */
struct FieldCellPositionColor
{
    FieldVec4A position;
    FieldVec4A color;
};

#endif
