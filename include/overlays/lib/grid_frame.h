#ifndef SO3_OVERLAYS_LIB_GRID_FRAME_H
#define SO3_OVERLAYS_LIB_GRID_FRAME_H

#include "types.h"

/** A vector whose fourth word can hold a frame index. */
typedef union GridFrameVector
{
    unsigned __int128 packed;
    float floats[4];

    struct
    {
        float xyz[3];
        s32 frame_index;
    } components;
} GridFrameVector;

/** Per-cell frame playback state. */
typedef struct GridFrameState
{
    s32 reverse;
    s32 frame_index;
    float remaining_time;
    s32 boundary_count;
} GridFrameState;

/** An animated vector, its rate, and the cell's frame playback state. */
typedef struct GridFrameMotion
{
    GridFrameVector value;
    GridFrameVector rate;
    GridFrameState frame;
} GridFrameMotion;

typedef struct GridRowElement
{
    u8 unk00[0x30];
    GridFrameVector frame_vector;
} GridRowElement;

/** Output record containing an updated vector and an optional frame index. */
typedef struct GridOutputRecord
{
    u8 unk00[0x20];
    GridFrameVector frame_vector;
} GridOutputRecord;

typedef struct GridBitset
{
    u8 unk00[0x8];
    u64* bits;
} GridBitset;

typedef struct GridFrameHeader
{
    u8 frame_count;
    u8 unk01[2];
    u8 loop_mode;
} GridFrameHeader;

/** A 0x50-byte frame record with its duration measured in frames. */
typedef struct GridFrameRecord
{
    u8 unk00[0xC];
    float duration_frames;
    u8 unk10[0x40];
} GridFrameRecord;

/**
 * @brief Clear an active cell bit.
 * @param object Bit set owning the storage.
 * @param index Unsigned cell index.
 */
static inline void grid_clear_cell_bit(GridBitset* object, u32 index)
{
    u32 word_index = index >> 6;
    u64 keep_mask = ~((u64)1 << (index & 63));
    object->bits[word_index] &= keep_mask;
}

typedef struct GridCell00481B90
{
    u8 unk00[0x30];
    GridFrameMotion motion;
} GridCell00481B90;

typedef struct GridOwner00481B90
{
    /**
     * @brief Advance active cells' frame vectors and playback state into an output batch.
     * @param capacity Output-entry budget, counted in steps of the grid column count.
     * @param output Output records, with each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to retain the saved xyz components in the first row element.
     */
    void func_00481B90(s32 capacity, GridOutputRecord* output, s32 preserve_row_vector);

    u8 unk00[0xC];
    s32 cell_count;
    s32 columns;
    GridCell00481B90* cells;
    u8 unk18[4];
    GridBitset* active;
    GridRowElement* rows;
    u8 unk24[8];
    s32 index;
    float emission_value;
    u8 unk34[0x18];
    u8 emission_kind;
    u8 unk4d[0xA];
    u8 skip_frame_playback;
    u8 unk58[0x48];
    GridFrameHeader* frame_header;
    GridFrameRecord* frame_records;
} GridOwner00481B90;

/**
 * @brief Get a 0x60-byte cell's motion state at offset 0x30.
 * @param cell Cell to read.
 * @return The motion state, or null when the cell address is null.
 */
static inline GridFrameMotion* grid_cell_motion_00481B90(GridCell00481B90* cell)
{
    GridFrameMotion* motion = (GridFrameMotion*)cell;

    if (cell != 0)
    {
        motion = &cell->motion;
    }

    return motion;
}

typedef struct GridCell00488110
{
    u8 unk00[0x60];
    GridFrameMotion motion;
} GridCell00488110;

typedef struct GridOwner00488110
{
    /**
     * @brief Advance active cells' frame vectors and playback state into an output batch.
     * @param capacity Output-entry budget, counted in steps of the grid column count.
     * @param output Output records, with each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to retain the saved xyz components in the first row element.
     */
    void func_00488110(s32 capacity, GridOutputRecord* output, s32 preserve_row_vector);

    u8 unk00[0xC];
    s32 cell_count;
    s32 columns;
    GridCell00488110* cells;
    u8 unk18[4];
    GridBitset* active;
    GridRowElement* rows;
    u8 unk24[8];
    s32 index;
    float emission_value;
    u8 unk34[0x18];
    u8 emission_kind;
    u8 unk4d[0xA];
    u8 skip_frame_playback;
    u8 unk58[0x48];
    GridFrameHeader* frame_header;
    GridFrameRecord* frame_records;
} GridOwner00488110;

/**
 * @brief Get a 0x90-byte cell's motion state at offset 0x60.
 * @param cell Cell to read.
 * @return The motion state, or null when the cell address is null.
 */
static inline GridFrameMotion* grid_cell_motion_00488110(GridCell00488110* cell)
{
    GridFrameMotion* motion = (GridFrameMotion*)cell;

    if (cell != 0)
    {
        motion = &cell->motion;
    }

    return motion;
}

typedef struct GridCell00494BB0
{
    u8 unk00[0xF0];
    GridFrameMotion motion;
} GridCell00494BB0;

typedef struct GridOwner00494BB0
{
    /**
     * @brief Advance active cells' frame vectors and playback state into an output batch.
     * @param capacity Output-entry budget, counted in steps of the grid column count.
     * @param output Output records, with each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to retain the saved xyz components in the first row element.
     */
    void func_00494BB0(s32 capacity, GridOutputRecord* output, s32 preserve_row_vector);

    u8 unk00[0xC];
    s32 cell_count;
    s32 columns;
    GridCell00494BB0* cells;
    u8 unk18[4];
    GridBitset* active;
    GridRowElement* rows;
    u8 unk24[8];
    s32 index;
    float emission_value;
    u8 unk34[0x18];
    u8 emission_kind;
    u8 unk4d[0xA];
    u8 skip_frame_playback;
    u8 unk58[0x48];
    GridFrameHeader* frame_header;
    GridFrameRecord* frame_records;
} GridOwner00494BB0;

/**
 * @brief Get a 0x120-byte cell's motion state at offset 0xF0.
 * @param cell Cell to read.
 * @return The motion state, or null when the cell address is null.
 */
static inline GridFrameMotion* grid_cell_motion_00494BB0(GridCell00494BB0* cell)
{
    GridFrameMotion* motion = (GridFrameMotion*)cell;

    if (cell != 0)
    {
        motion = &cell->motion;
    }

    return motion;
}

/** The 0x140-byte cell element func_00497DA0 indexes; its motion state is read just past it. */
typedef struct GridCell00497DA0
{
    u8 unk00[0x140];
} GridCell00497DA0;

typedef struct GridOwner00497DA0
{
    /**
     * @brief Advance active cells' frame vectors and playback state into an output batch.
     * @param capacity Output-entry budget, counted in steps of the grid column count.
     * @param output Output records, with each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to retain the saved xyz components in the first row element.
     */
    void func_00497DA0(s32 capacity, GridOutputRecord* output, s32 preserve_row_vector);

    u8 unk00[0xC];
    s32 cell_count;
    s32 columns;
    GridCell00497DA0* cells;
    u8 unk18[4];
    GridBitset* active;
    GridRowElement* rows;
    u8 unk24[8];
    s32 index;
    float emission_value;
    u8 unk34[0x18];
    u8 emission_kind;
    u8 unk4d[0xA];
    u8 skip_frame_playback;
    u8 unk58[0x48];
    GridFrameHeader* frame_header;
    GridFrameRecord* frame_records;
} GridOwner00497DA0;

/**
 * @brief Get the motion state that follows a 0x140-byte cell element.
 *
 * TODO: The game steps the cells 0x140 bytes apart (LibGridCell140) but reads the motion state at offset 0x140, past the
 * element, where a 0x170-byte LibGridCell170 keeps it; I don't know why the array is typed as the base.
 * @param cell Cell to read.
 * @return The motion state, or null when the cell address is null.
 */
static inline GridFrameMotion* grid_cell_motion_00497DA0(GridCell00497DA0* cell)
{
    GridFrameMotion* motion = (GridFrameMotion*)cell;

    if (cell != 0)
    {
        motion = (GridFrameMotion*)(cell + 1);
    }

    return motion;
}

/** The 0xF0-byte cell element func_004918F0 indexes; its motion state is read just past it. */
typedef struct GridCell004918F0
{
    u8 unk00[0xF0];
} GridCell004918F0;

typedef struct GridOwner004918F0
{
    /**
     * @brief Advance active cells' frame vectors and playback state into an output batch.
     * @param capacity Output-entry budget, counted in steps of the grid column count.
     * @param output Output records, with each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to retain the saved xyz components in the first row element.
     */
    void func_004918F0(s32 capacity, GridOutputRecord* output, s32 preserve_row_vector);

    u8 unk00[0xC];
    s32 cell_count;
    s32 columns;
    GridCell004918F0* cells;
    u8 unk18[4];
    GridBitset* active;
    GridRowElement* rows;
    u8 unk24[8];
    s32 index;
    float emission_value;
    u8 unk34[0x18];
    u8 emission_kind;
    u8 unk4d[0xA];
    u8 skip_frame_playback;
    u8 unk58[0x48];
    GridFrameHeader* frame_header;
    GridFrameRecord* frame_records;
} GridOwner004918F0;

/**
 * @brief Get the motion state that follows a 0xF0-byte cell element.
 *
 * TODO: The game steps the cells 0xF0 bytes apart (LibGridSwirlCell) but reads the motion state at offset 0xF0, past the
 * element, where a 0x120-byte LibGridCell120 keeps it; I don't know why the array is typed as the base.
 * @param cell Cell to read.
 * @return The motion state, or null when the cell address is null.
 */
static inline GridFrameMotion* grid_cell_motion_004918F0(GridCell004918F0* cell)
{
    GridFrameMotion* motion = (GridFrameMotion*)cell;

    if (cell != 0)
    {
        motion = (GridFrameMotion*)(cell + 1);
    }

    return motion;
}

/** The 0x80-byte cell element func_0048B3D0 indexes; its motion state is read just past it. */
typedef struct GridCell0048B3D0
{
    u8 unk00[0x80];
} GridCell0048B3D0;

typedef struct GridOwner0048B3D0
{
    /**
     * @brief Advance active cells' frame vectors and playback state into an output batch.
     * @param capacity Output-entry budget, counted in steps of the grid column count.
     * @param output Output records, with each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to retain the saved xyz components in the first row element.
     */
    void func_0048B3D0(s32 capacity, GridOutputRecord* output, s32 preserve_row_vector);

    u8 unk00[0xC];
    s32 cell_count;
    s32 columns;
    GridCell0048B3D0* cells;
    u8 unk18[4];
    GridBitset* active;
    GridRowElement* rows;
    u8 unk24[8];
    s32 index;
    float emission_value;
    u8 unk34[0x18];
    u8 emission_kind;
    u8 unk4d[0xA];
    u8 skip_frame_playback;
    u8 unk58[0x48];
    GridFrameHeader* frame_header;
    GridFrameRecord* frame_records;
} GridOwner0048B3D0;

/**
 * @brief Get the motion state that follows a 0x80-byte cell element.
 *
 * TODO: The game steps the cells 0x80 bytes apart (LibGridFadingCell) but reads the motion state at offset 0x80, past the
 * element, where a 0xB0-byte LibGridCellB0 keeps it; I don't know why the array is typed as the base.
 * @param cell Cell to read.
 * @return The motion state, or null when the cell address is null.
 */
static inline GridFrameMotion* grid_cell_motion_0048B3D0(GridCell0048B3D0* cell)
{
    GridFrameMotion* motion = (GridFrameMotion*)cell;

    if (cell != 0)
    {
        motion = (GridFrameMotion*)(cell + 1);
    }

    return motion;
}

/** The 0x30-byte cell element func_0043E2F0 indexes; its motion state is read just past it. */
typedef struct GridCell0043E2F0
{
    u8 unk00[0x30];
} GridCell0043E2F0;

typedef struct GridOwner0043E2F0
{
    /**
     * @brief Advance active cells' frame vectors and playback state into an output batch.
     * @param capacity Output-entry budget, counted in steps of the grid column count.
     * @param output Output records, with each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to retain the saved xyz components in the first row element.
     */
    void func_0043E2F0(s32 capacity, GridOutputRecord* output, s32 preserve_row_vector);

    u8 unk00[0xC];
    s32 cell_count;
    s32 columns;
    GridCell0043E2F0* cells;
    u8 unk18[4];
    GridBitset* active;
    GridRowElement* rows;
    u8 unk24[8];
    s32 index;
    float emission_value;
    u8 unk34[0x18];
    u8 emission_kind;
    u8 unk4d[0xA];
    u8 skip_frame_playback;
    u8 unk58[0x48];
    GridFrameHeader* frame_header;
    GridFrameRecord* frame_records;
} GridOwner0043E2F0;

/**
 * @brief Get the motion state that follows a 0x30-byte cell element.
 *
 * TODO: The game steps the cells 0x30 bytes apart (LibClass173E70 allocates LibGridElement cells) but reads the motion
 * state at offset 0x30, past the element, as for a 0x60-byte cell; I don't know which class that is.
 * @param cell Cell to read.
 * @return The motion state, or null when the cell address is null.
 */
static inline GridFrameMotion* grid_cell_motion_0043E2F0(GridCell0043E2F0* cell)
{
    GridFrameMotion* motion = (GridFrameMotion*)cell;

    if (cell != 0)
    {
        motion = (GridFrameMotion*)(cell + 1);
    }

    return motion;
}

/** Element inside a GridCell00441660 that keeps a copy of the cell's boundary count. */
typedef struct GridCellElement00441660
{
    u8 unk00[0xC];
    s32 boundary_count;
} GridCellElement00441660;

/** 0x170-byte grid cell with its motion state at 0x140. */
typedef struct GridCell00441660
{
    u8 unk00[0x10];
    GridCellElement00441660 element;
    u8 unk20[0x111];
    u8 flags;
    u8 unk132[0xE];
    GridFrameMotion motion;
} GridCell00441660;

typedef struct GridOwner00441660
{
    /**
     * @brief Advance active cells' frame vectors and playback state into an output batch; a cell with flag 2 set keeps its
     *        frame time, and each cell keeps a copy of its boundary count.
     * @param capacity Output-entry budget, counted in steps of the grid column count.
     * @param output Output records, with each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to retain the saved xyz components in the first row element.
     */
    void update_grid_frame_vectors(s32 capacity, GridOutputRecord* output, s32 preserve_row_vector);

    u8 unk00[0xC];
    s32 cell_count;
    s32 columns;
    GridCell00441660* cells;
    u8 unk18[4];
    GridBitset* active;
    GridRowElement* rows;
    u8 unk24[8];
    s32 index;
    u8 unk30[0x70];
    GridFrameHeader* frame_header;
    GridFrameRecord* frame_records;
} GridOwner00441660;

#endif
