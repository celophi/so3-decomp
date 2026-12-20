#ifndef SO3_OVERLAYS_LIB_PARTICLE_GRID_H
#define SO3_OVERLAYS_LIB_PARTICLE_GRID_H

#include "types.h"
#include "vu0.h"
#include "overlays/lib/grid_cells.h"

class LibGridCellB0;
struct LibColliderList;
struct LibLightPointerList;
class LibGridCell170;
class LibGridCollider;
class LibGridEmitter;
class LibGridGround;

/** A vector whose fourth word can hold a frame index. */
typedef union LibGridFrameVector
{
    unsigned __int128 packed;
    float floats[4];

    struct
    {
        float xyz[3];
        s32 frame_index;
    } components;
} LibGridFrameVector;

/** A vector with float and quadword views. */
typedef union LibGridVector4
{
    float floats[4];
    unsigned __int128 packed;
} LibGridVector4;

/** Behaviour when playback reaches the final frame. */
enum LibGridFrameLoopMode
{
    LIB_GRID_FRAME_WRAP = 0,
    LIB_GRID_FRAME_PING_PONG = 1,
    LIB_GRID_FRAME_HOLD_LAST = 2
};

/** Per-cell frame playback state. */
typedef struct LibGridFrameState
{
    s32 reverse;
    s32 frame_index;
    float remaining_time;
    s32 boundary_count;
} LibGridFrameState;

/** An animated vector, its rate, and the cell's frame playback state. */
typedef struct LibGridFrameMotion
{
    LibGridVector4 value;
    LibGridVector4 rate;
    LibGridFrameState frame;
} LibGridFrameMotion;

/** Common grid element base: a cell's position and second vector, and a scale at 0x3C. */
typedef struct LibGridElement40
{
    /**
     * @brief Get the cell position.
     * @return The position vector.
     */
    const LibGridVector4& position() const
    {
        return unk10;
    }

    void* vtable;
    u8 unk04[0xC];
    LibGridVector4 unk10;
    LibGridVector4 unk20;
    u8 unk30[0xC];
    float unk3C;
} LibGridElement40;

/** 64-byte secondary row element. */
typedef struct LibGridRow40
{
    void* vtable;
    u8 unk04[0xC];
    LibGridVector4 position;
    LibGridVector4 color;
    LibGridFrameVector frame_vector;
} LibGridRow40;

/** Output record containing an updated vector and an optional frame index. */
typedef struct LibGridOutputRecord
{
    u8 unk00[0x20];
    LibGridFrameVector frame_vector;
} LibGridOutputRecord;

/** Leading frame count and end behaviour of a grid frame resource. */
typedef struct LibGridFrameHeader
{
    u8 frame_count;
    u8 unk01[2];
    u8 loop_mode;
} LibGridFrameHeader;

/** 0x50-byte frame record with its duration measured in frames. */
typedef struct LibGridFrameRecord
{
    u8 unk00[0xC];
    float duration_frames;
    u8 unk10[0x40];
} LibGridFrameRecord;
/** Grid receiver the frame-vector updater at 0x48E550 reads: 0x447500's layout over LibGridCellB0 cells. */
typedef struct LibGridB0FrameView
{
    /**
     * @brief Advance active cells' frame vectors and playback state into an output batch.
     * @param capacity Output-entry budget, counted in steps of the grid column count.
     * @param output Output records, with each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to retain the saved xyz components in the first secondary element.
     */
    void func_0048E550(s32 capacity, LibGridOutputRecord* output, s32 preserve_row_vector);

    u8 unk00[0xC];
    s32 cell_count;
    s32 columns;
    LibGridCellB0* cells;
    u32 cell_storage;
    LibGridBitset* active;
    LibGridRow40* rows;
    u32 row_storage;
    float particle_size;
    s32 index;
    float emission_value;
    u8 unk34[0x18];
    u8 emission_kind;
    u8 unk4D[0xA];
    u8 skip_frame_playback;
    u8 unk58[0x48];
    LibGridFrameHeader* frame_header;
    LibGridFrameRecord* frame_records;
} LibGridB0FrameView;
/** Grid receiver the frame-vector updater at 0x447500 reads; the same layout as the field's grid emitters. */
typedef struct LibGrid170FrameView
{
    /**
     * @brief Advance active cells' frame vectors and playback state into an output batch.
     * @param capacity Output-entry budget, counted in steps of the grid column count.
     * @param output Output records, with each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to retain the saved xyz components in the first secondary element.
     */
    void func_00447500(s32 capacity, LibGridOutputRecord* output, s32 preserve_row_vector);

    u8 unk00[0xC];
    s32 cell_count;
    s32 columns;
    LibGridCell170* cells;
    u32 cell_storage;
    LibGridBitset* active;
    LibGridRow40* rows;
    u32 row_storage;
    float particle_size;
    s32 index;
    float emission_value;
    u8 unk34[0x18];
    u8 emission_kind;
    u8 unk4D[0xA];
    u8 skip_frame_playback;
    u8 unk58[0x48];
    LibGridFrameHeader* frame_header;
    LibGridFrameRecord* frame_records;
} LibGrid170FrameView;

/**
 * @brief Copy another grid's size and settings, reallocating this grid to match.
 * @param object Grid to update.
 * @param other Grid to copy.
 */
void func_0043E220(LibGridEmitter* object, const LibGridEmitter* other);

extern LibGridCollider* g_grid_collider;

extern LibGridGround* g_particle_step_ground;

/**
 * @brief Run a moving point through every collider in a list.
 * @param list Colliders to test.
 * @param previous Position before the step.
 * @param position Position after the step.
 * @param velocity Velocity over the step.
 * @param out_velocity Receives the velocity after the last bounce, or zero.
 * @param out_position Receives the corrected position.
 * @return Whether any collider was hit.
 */
bool lib_collide_moving_point(LibColliderList* list, const LibVector4* previous, const LibVector4* position,
                              const LibVector4* velocity, LibVector4* out_velocity, LibVector4* out_position);

void func_00441BE0(void* object, void* cell, void* row, s32 index, void* extra4, void* extra5, void* extra6, void* extra7, void* extra8);

/** Return the mapped array entry after its 0x30-byte prefix, or null. */
void* func_0043D240(const void* object, s32 index);

/**
 * @brief Store the value at receiver offset 0x28.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0043D770(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x30.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0043D780(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x34.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0043D7C0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x44.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0043D7F0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x3C.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0043D890(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x40.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0043D8B0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x38.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_0043D930(void* object, float value);

/** Return the float member at receiver offset 0x30. */
float func_0043D790(void* object);

/** Return the float member at receiver offset 0x44. */
float func_0043D800(void* object);

/** Return the float member at receiver offset 0x28. */
float func_0043D810(void* object);

/** Return the word at receiver offset 0x48. */
u32 func_0043D830(const void* object);

/** Return the word at receiver offset 0x50. */
u32 func_0043D870(const void* object);

/** Return the word at receiver offset 0x1C. */
u32 func_0043D9C0(const void* object);

/** Return the word at receiver offset 0xC. */
u32 func_0043D9D0(const void* object);

/** Return the word at receiver offset 0x10. */
u32 func_0043D9E0(const void* object);

/** Return the word at receiver offset 0xB8. */
u32 func_00441BB0(const void* object);

/** Return the word at receiver offset 0xBC. */
u32 func_00441BD0(const void* object);

/** Store the word at receiver offset 0x48. */
void func_0043D820(void* object, u32 value);

/** Store the word at receiver offset 0x50. */
void func_0043D860(void* object, u32 value);

/** Store the word at receiver offset 0xB8. */
void func_00441BA0(void* object, u32 value);

/** Store the word at receiver offset 0xBC. */
void func_00441BC0(void* object, u32 value);

/** Store the byte at receiver offset 0x4D. */
void func_0043D7A0(void* object, u8 value);

/** Store the byte at receiver offset 0x56. */
void func_0043D7D0(void* object, u8 value);

/** Store the byte at receiver offset 0x4F. */
void func_0043D840(void* object, u8 value);

/** Store the byte at receiver offset 0x4E. */
void func_0043D850(void* object, u8 value);

/** Store the byte at receiver offset 0x55. */
void func_0043D880(void* object, u8 value);

/** Store the byte at receiver offset 0x54. */
void func_0043D8A0(void* object, u8 value);

/** Return the unsigned byte at receiver offset 0x4D. */
u8 func_0043D7B0(const void* object);

/** Return the unsigned byte at receiver offset 0x56. */
u8 func_0043D7E0(const void* object);

/** Return whether the receiver's word at offset 0x14 is nonzero. */
s32 func_0043DA00(void* receiver);

/** Return the floating-point value 1.0f. */
float func_00441520(void* object);

/** Return the fixed integer value 1. */
s32 func_0043D230(void* object);

/** Return the fixed integer value 1. */
s32 func_00441B90(void* object);

/** Return the fixed value 0. */
s32 func_0043D0B0(void* object);

/** Return the fixed value 0. */
s32 func_0043D0C0(void* object);

/** Return the fixed value 0. */
s32 func_0043D950(void* object);

/** Return the fixed value 0. */
s32 func_0043D970(void* object);

void func_0043D220(void* object);

void func_0043D940(void* object);

void func_0043D960(void* object);

void func_00441B80(void* object);

/** Store the byte source and value, then set state 0x57 from the source byte. */
void func_0043D8C0(void* object, const u8* source, u32 value);

/** Clear two pointer fields and set the byte at receiver offset 0x57 from enabled. */
void func_0043D900(void* object, s32 enabled);

/** Clear the word at receiver offset 0x2C and copy four aligned values from the source. */
void func_0043D1F0(void* object, const void* source);

/** Return the 64-byte table entry at row * (count - 1) + column. */
void* func_0043D9A0(void* object, s32 row, s32 column);

/** Return the table address at base + index * 48. */
void* func_0043D980(void* object, s32 index);

/**
 * Root of the grid element classes and the 0x30-byte cell of LibClass173E70, with vtable D_173F48 in main data; its
 * only virtual is the destructor.
 */
class LibGridElement : public LibClass173A28
{
public:
    LibGridElement()
    {
    }

    virtual ~LibGridElement()
    {
    }

    u8 unk04[0xC];
    LibGridVector4 position;
    LibGridVector4 color;
};

/** The 64-byte secondary row element, with vtable D_173F38 in main data. */
class LibGridRowElement : public LibGridElement
{
public:
    LibGridRowElement();

    virtual ~LibGridRowElement();

    LibGridFrameVector unk30;
};

/** The 0x60-byte moving grid cell, with vtable D_174228 in main data: travel holds the distance moved and the age. */
class LibCommonGridCell : public LibGridElement
{
public:
    LibCommonGridCell()
    {
    }

    virtual ~LibCommonGridCell()
    {
    }

    LibGridVector4 velocity;
    LibGridVector4 acceleration;
    LibGridVector4 travel;
};

/** 0x80-byte grid cell whose colour fades (by colour velocity and acceleration), with vtable D_174218 in main data. */
class LibGridFadingCell : public LibCommonGridCell
{
public:
    LibGridFadingCell()
    {
    }

    virtual ~LibGridFadingCell()
    {
    }

    float unk60;
    float unk64;
    u8 unk68[0x18];
};

/** 0xB0-byte grid cell of LibGridB0 with its motion state at 0x80, with vtable D_177168 in main data. */
class LibGridCellB0 : public LibGridFadingCell, public LibGridFrameMotion
{
public:
    LibGridCellB0();

    virtual ~LibGridCellB0();
};

/** 0xF0-byte swirling grid cell (angle, radius and swirl vectors), with vtable D_174208 in main data. */
class LibGridSwirlCell : public LibGridFadingCell
{
public:
    LibGridSwirlCell()
    {
    }

    virtual ~LibGridSwirlCell()
    {
    }

    LibGridVector4 angle;
    LibGridVector4 angle_velocity;
    LibGridVector4 angle_acceleration;
    LibGridVector4 radius;
    LibGridVector4 radius_velocity;
    LibGridVector4 radius_acceleration;
    LibGridVector4 swirl;
};

/** 0x120-byte grid cell of LibGrid120, with vtable D_177158 in main data. */
class LibGridCell120 : public LibGridSwirlCell
{
public:
    LibGridCell120();

    virtual ~LibGridCell120();

    u8 unkF0[0x30];
};

/** 0x140-byte grid cell of LibGrid140, with vtable D_1741F8 in main data. */
class LibGridCell140 : public LibGridSwirlCell
{
public:
    LibGridCell140()
    {
    }

    virtual ~LibGridCell140()
    {
    }

    u8 unkF0[0x50];
};

/** 0x170-byte grid cell of LibGrid170, with vtable D_1741E8 in main data: the element, then its frame motion. */
class LibGridCell170 : public LibGridCell140, public LibGridFrameMotion
{
public:
    LibGridCell170();

    virtual ~LibGridCell170();
};

/** 0x90-byte grid cell of LibGrid90, with vtable D_177178 in main data. */
class LibGridCell90 : public LibCommonGridCell
{
public:
    LibGridCell90();

    virtual ~LibGridCell90();

    u8 unk60[0x30];
};

/** 0x60-byte grid cell of LibGrid60, with vtable D_177188 in main data. */
class LibGridCell60 : public LibGridElement
{
public:
    LibGridCell60();

    virtual ~LibGridCell60();

    u8 unk30[0x30];
};
/**
 * Root of Lib's particle grids, Lib's copy of the field's grid base. Most slots are filled by the grid classes;
 * only the ones used so far are named.
 */
class LibGridBase
{
    public:
        /** @brief Destroy the grid. */
        virtual ~LibGridBase();

        /**
         * @brief Start a pass over the cells for an image model.
         * @param model Image model the pass builds packets for.
         */
        virtual void func_slot0c(void* model) = 0;

        /**
         * @brief Write the next batch's first stream into a scratchpad buffer.
         * @param count Most entries to write.
         * @param buffer Buffer to fill.
         * @param flag Pass flag.
         */
        virtual void func_slot10(s32 count, void* buffer, u8 flag);

        /**
         * @brief Write the next batch's second stream into a scratchpad buffer.
         * @param count Most entries to write.
         * @param buffer Buffer to fill.
         * @param flag Pass flag.
         */
        virtual void func_slot14(s32 count, void* buffer, u8 flag);

        /**
         * @brief Finish the next batch in a scratchpad buffer.
         * @param count Most entries to write.
         * @param buffer Buffer to fill.
         * @return Entries written; zero once the cells run out.
         */
        virtual s32 fill_batch(s32 count, void* buffer) = 0;

        /**
         * @brief Return a cell.
         * @param index Cell index.
         * @return The cell.
         */
        virtual LibCommonGridCell* func_slot1c(s32 index) = 0;

        /**
         * @brief Return a value for a cell that image models hand back with it.
         * @param index Cell index.
         * @return The value.
         */
        virtual s32 func_slot20(s32 index) = 0;

        virtual u8* func_slot24(s32 index, s32 flag) = 0;

        /** @brief Run after a rebuilt draw buffer has been sent. */
        virtual void after_rebuild() = 0;

        /**
         * @brief Report whether the draw buffers must be rebuilt every frame.
         * @return Nonzero when they must.
         */
        virtual s32 rebuilds_every_frame() = 0;

        virtual LibGridBitset* get_live_cells() = 0;

        /**
         * @brief Report a size the image models scale their packet buffers by.
         * @return The size.
         */
        virtual s32 get_cell_count() = 0;

        /**
         * @brief Report a divisor the image models size their packet buffers with.
         * @return The divisor.
         */
        virtual s32 get_columns() = 0;

        virtual s32 func_slot3c();

        virtual void func_slot40(void* cell, void* records, u8 flag, const LibVector4* velocity, const LibVector4* angles,
                                 const LibVector4* scale, const LibVector4* angle_velocity, const LibVector4* scale_velocity) = 0;

        virtual void func_slot44(void* cell, void* records, u8 flag, const LibVector4* direction) = 0;

        /**
         * @brief Report how far the cells reach past their positions.
         * @return The extra radius.
         */
        virtual float get_particle_size() = 0;

        virtual void set_particle_size(float value) = 0;

        /**
         * @brief Take an image model's new image.
         * @param image Image entry.
         * @param pixels Data after the image entry's header.
         */
        virtual void bind_grid_frame_resource(void* image, void* pixels) = 0;

        /**
         * @brief Called with one when an image model clears its image.
         * @param value One.
         */
        virtual void clear_grid_frame_resource(s32 value) = 0;

        /**
         * @brief Reallocate the grid for a cell count and row width.
         * @param cells Number of cells.
         * @param columns Elements per row.
         */
        virtual void resize(s32 cells, s32 columns) = 0;

        virtual void func_slot5c() = 0;

        virtual u8 func_slot60() = 0;

        virtual void func_slot64() = 0;

        virtual void func_slot68() = 0;

        virtual void func_slot6c() = 0;

        virtual void func_slot70() = 0;

        virtual void func_slot74() = 0;

        virtual void func_slot78() = 0;

        virtual void func_slot7c(void* object) = 0;

        virtual s32 func_slot80() = 0;

        virtual void func_slot84() = 0;

        virtual void func_slot88() = 0;

        virtual void func_slot8c(void* object) = 0;

        virtual s32 func_slot90() = 0;

        virtual void func_slot94() = 0;

        virtual void func_slot98() = 0;

        virtual void func_slot9c() = 0;

        virtual void func_slota0(void* value) = 0;

        virtual void func_slota4(void* links) = 0;

        virtual void func_slota8() = 0;

        virtual void func_slotac(void* links) = 0;

        virtual void func_slotb0() = 0;

        virtual void func_slotb4() = 0;

        virtual void func_slotb8(float value) = 0;

        virtual void func_slotbc() = 0;

        /**
         * @brief Report whether the grid is ready for an image model to draw from.
         * @return Nonzero when ready.
         */
        virtual s32 func_slotc0() = 0;

        virtual void func_slotc4() = 0;

        virtual void func_slotc8() = 0;

        virtual void func_slotcc() = 0;

        virtual void func_slotd0() = 0;

        virtual void func_slotd4() = 0;

        u8 track_bounds;
        s32 user_count;
        s32 cell_count;
        s32 columns;
};

struct LibGridParticleOutput20;
struct LibVector4;

/** Settings every Lib particle grid emitter shares; the cell and row arrays' element types vary by grid. */
class LibGridEmitter : public LibGridBase
{
    public:
    /**
     * @brief Copy another grid's size and settings, reallocating this grid to match.
     * @param other Grid to copy.
     */
    void func_00481AC0(const LibGridEmitter* other);

    /**
     * @brief Step the live particles of a grid with 0x60-byte cells (colliders, trails, no color fade) into draw
     *        records.
     * @param capacity Draw records available.
     * @param output Draw records; each live particle fills one row of the grid's columns.
     * @return Draw records used.
     */
    s32 func_0049B2D0(s32 capacity, LibGridParticleOutput20* output);

    /**
     * @brief Step the live particles of a grid with 0x90-byte cells (colliders, trails, no color fade) into draw
     *        records.
     * @param capacity Draw records available.
     * @param output Draw records; each live particle fills one row of the grid's columns.
     * @return Draw records used.
     */
    s32 func_0049B820(s32 capacity, LibGridParticleOutput20* output);

    /**
     * @brief Fill a row of secondary elements from a cell, or from an explicit vector.
     * @param cell Cell whose vectors are copied.
     * @param row First secondary element of the row.
     * @param index Unused.
     * @param source Vector copied to each element, or null to use the cell's position.
     */
    void func_0043D670(LibGridElement40* cell, LibGridRow40* row, s32 index, const LibGridVector4* source);

    /**
     * @brief Step the live particles of a grid with 0x80-byte cells (color fade, colliders, trails) into draw
     *        records.
     * @param capacity Draw records available.
     * @param output Draw records; each live particle fills one row of the grid's columns.
     * @return Draw records used.
     */
    s32 func_0049BD70(s32 capacity, LibGridParticleOutput20* output);

    /**
     * @brief Step the live particles of a grid with 0xB0-byte cells (color fade, colliders, trails) into draw
     *        records.
     * @param capacity Draw records available.
     * @param output Draw records; each live particle fills one row of the grid's columns.
     * @return Draw records used.
     */
    s32 func_0049C3E0(s32 capacity, LibGridParticleOutput20* output);

    /**
     * @brief Step the live particles of a grid with 0xF0-byte cells (swirl, color fade, colliders, trails) into
     *        draw records.
     * @param capacity Draw records available.
     * @param output Draw records; each live particle fills one row of the grid's columns.
     * @return Draw records used.
     */
    s32 func_0049CA60(s32 capacity, LibGridParticleOutput20* output);

    /**
     * @brief Step the live particles of a grid with 0x120-byte cells (swirl, color fade, colliders, trails) into
     *        draw records.
     * @param capacity Draw records available.
     * @param output Draw records; each live particle fills one row of the grid's columns.
     * @return Draw records used.
     */
    s32 func_0049D260(s32 capacity, LibGridParticleOutput20* output);

    /**
     * @brief Fill a row of secondary elements from a cell, or from an explicit vector.
     * @param cell Cell whose vectors are copied.
     * @param row First secondary element of the row.
     * @param index Unused.
     * @param source Vector copied to each element, or null to use the cell's position.
     */
    void func_00444BF0(LibGridElement40* cell, LibGridRow40* row, s32 index, const LibGridVector4* source);

    /**
     * @brief Emit entries through the grid's primary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void func_004A08F0(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale);

    /**
     * @brief Copy another grid's size and settings, reallocating this grid to match.
     * @param other Grid to copy.
     */
    void func_00484D80(const LibGridEmitter* other);

    /**
     * @brief Emit entries through the grid's secondary linked emitter, if it has one.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set; its fourth component receives the grid's unk3C.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void func_004A0A70(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale);

    /**
     * @brief Emit entries through the grid's primary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void func_004A0C80(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale);

    /**
     * @brief Emit entries through the grid's secondary linked emitter, if it has one.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set; its fourth component receives the grid's unk3C.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void func_004A0E00(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale);

    /**
     * @brief Emit entries through the grid's primary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void func_004A0FD0(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale);

    /**
     * @brief Emit entries through the grid's secondary linked emitter, if it has one.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set; its fourth component receives the grid's unk3C.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void func_004A1150(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale);

    /**
     * @brief Emit entries through the grid's primary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void func_004A1320(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale);

    /**
     * @brief Emit entries through the grid's secondary linked emitter, if it has one.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set; its fourth component receives the grid's unk3C.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void func_004A14A0(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale);

    /**
     * @brief Emit entries through the grid's primary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void func_004A1670(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale);

    /**
     * @brief Emit entries through the grid's secondary linked emitter, if it has one.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set; its fourth component receives the grid's unk3C.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void func_004A17F0(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale);

    /**
     * @brief Emit entries through the grid's primary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void func_004A19C0(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale);

    /**
     * @brief Emit entries through the grid's secondary linked emitter, if it has one.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set; its fourth component receives the grid's unk3C.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void func_004A1B40(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale);

    /**
     * @brief Emit entries through the grid's primary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void func_004A1D10(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale);

    /**
     * @brief Emit entries through the grid's secondary linked emitter, if it has one.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set; its fourth component receives the grid's unk3C.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void func_004A1E90(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale);

    void func_00441B30(LibGridElement40* cell, LibGridRow40* row, s32 index, const LibGridVector4* source);

    /**
     * @brief Clear the cell word at offset 0x1C, then reset the cell through func_00441C10.
     * @param state Cell.
     * @param row Row passed on.
     */
    void func_00441C10(LibGridElement40* cell, LibGridRow40* row, s32 index, const LibGridVector4* source);

    /**
     * @brief Emit entries through the grid's primary linked emitter.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void func_004471B0(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale);

    /**
     * @brief Emit entries through the grid's secondary linked emitter, if it has one.
     * @param position Position transformed when the position flag is set.
     * @param first_offset First offset, transformed when its flag is set; its fourth component receives the grid's unk3C.
     * @param second_offset Second offset, transformed when its flag is set.
     * @param color_scale Color multiplier used when its flag is set.
     */
    void func_00447330(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale);

    /**
     * @brief Copy another grid's size and settings, reallocating this grid to match.
     * @param other Grid to copy.
     */
    void func_00488040(const LibGridEmitter* other);

    /**
     * @brief Copy another grid's size and settings, reallocating this grid to match.
     * @param other Grid to copy.
     */
    void func_0048B300(const LibGridEmitter* other);

    /**
     * @brief Copy another grid's size and settings, reallocating this grid to match.
     * @param other Grid to copy.
     */
    void func_0048E480(const LibGridEmitter* other);

    /**
     * @brief Copy another grid's size and settings, reallocating this grid to match.
     * @param other Grid to copy.
     */
    void func_00491820(const LibGridEmitter* other);

    /**
     * @brief Copy another grid's size and settings, reallocating this grid to match.
     * @param other Grid to copy.
     */
    void func_00494AE0(const LibGridEmitter* other);

        void* cells;
        void* cell_storage;
        LibGridBitset* active;
        LibGridRow40* rows;
        void* row_storage;
        float particle_size;
        s32 index;
        float emission_value;
        float trail_alpha_step;
        float trail_spacing;
        float secondary_emission_interval;
        float secondary_emission_scale;
        float trail_scale;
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
        u8 unk58[8];
        LibGridVector4 unk60;
        LibGridVector4 unk70;
        LibGridVector4 unk80;
        LibGridVector4 unk90;
        LibGridFrameHeader* frame_header;
        LibGridFrameRecord* frame_records;
};

class LibTransform;
struct LibGridParticleOutput20;

/** Grid emitter with two more words at 0xB0 that its settings copy carries over. */
class LibGridEmitterB0 : public LibGridEmitter
{
    public:
    /**
     * @brief Copy another grid's size, emission settings, frame data and the two words at 0xB0: the settings copy of
     *        LibKind4Particles80 (vtable slot 0xB4, also inherited by LibSceneKind4Particles80).
     * @param other Grid to copy.
     */
    void func_0049DA60(const LibGridEmitterB0* other);

    /**
     * @brief Step the live particles of a grid with 0x80-byte cells (force field, colliders, trails) into draw records.
     * @param capacity Draw records available.
     * @param output Draw records; each live particle fills one row of the grid's columns.
     * @return Draw records used.
     */
    s32 func_0049DB40(s32 capacity, LibGridParticleOutput20* output);

    /**
     * @brief Start a grid's emission pass: reset its cursor, copy the source's transposed transform, update its colliders
     *        and force, and load the force, frame time and color limit into VU0.
     * @param source Transform the grid emits from.
     */
    void func_0049E270(LibTransform* source);

    /**
     * @brief Copy another grid's size, emission settings, frame data and the two words at 0xB0: the settings copy of
     *        LibClass175760 (vtable slot 0xB4, also inherited by LibClass175690).
     * @param other Grid to copy.
     */
    void func_0049E360(const LibGridEmitterB0* other);

    /**
     * @brief Step the live particles of a grid with 0xB0-byte cells (force field, colliders, trails) into draw records.
     * @param capacity Draw records available.
     * @param output Draw records; each live particle fills one row of the grid's columns.
     * @return Draw records used.
     */
    s32 func_0049E440(s32 capacity, LibGridParticleOutput20* output);

    /**
     * @brief Start a grid's emission pass: reset its cursor, copy the source's transposed transform, update its colliders
     *        and force, and load the force, frame time and color limit into VU0.
     * @param source Transform the grid emits from.
     */
    void func_0049EB80(LibTransform* source);

        LibLightPointerList* lights;
        LibColliderList* colliders;
};
/** Collider the grids' kind-6 particles test against: the first virtual reports a hit. */
class LibGridCollider
{
public:
    /**
     * @brief Test a particle.
     * @param transform Grid's transform.
     * @param position Particle position.
     * @param color Particle color.
     * @param travel Particle travel vector.
     * @param limit Grid's limit value.
     * @return Whether the particle hit.
     */
    virtual bool collide(const LibVector4* transform, const void* position, const void* color, const void* travel,
                         float limit) = 0;
};

/** Ground the particle scripts measure heights against: the first virtual gives the height under a point. */
class LibGridGround
{
public:
    /**
     * @brief Measure the ground height under a point.
     * @param point Point, in the grid's space.
     * @param unused Always null here.
     * @return Ground height.
     */
    virtual float height(const LibVector4* point, void* unused) = 0;
};

/** Draw record a particle step writes per grid column. */
struct LibGridParticleOutput20
{
    LibGridVector4 position;
    LibGridVector4 color;
    LibGridVector4 unk20;
};

/** A scripted particle: the element part of a grid cell as the particle scripts use it. */
struct LibGridParticleCell
{
    u8 unk00[0x10];
    LibGridVector4 position;
    LibGridVector4 color;
    LibGridVector4 velocity;
    LibGridVector4 acceleration;
    LibGridVector4 travel;
    LibGridVector4 color_velocity;
    LibGridVector4 color_acceleration;
    LibGridVector4 angle;
    LibGridVector4 angle_velocity;
    LibGridVector4 angle_acceleration;
    LibGridVector4 radius;
    LibGridVector4 radius_velocity;
    LibGridVector4 radius_acceleration;
    LibGridVector4 swirl;
    LibGridVector4 unkf0;
    LibGridVector4 unk100;
    LibGridVector4 unk110;
    LibGridVector4 unk120;
    u8 script_pc;
    u8 flags;
    u8 color_mode;
    u8 wait_mode;
    float wait_value;
};

/**
 * @brief Zero a grid vector through a cleared local.
 * @param output Vector to clear.
 */
static inline void lib_grid_clear_vector(LibGridVector4* output)
{
    LibVector4 zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    zero.w = 0.0f;
    const LibVector4* value = &zero;
    output->packed = *(unsigned __int128*)value;
}

// TODO: Only here for the collide call's colour argument. Written as &cell->color the argument moves are
// issued in the wrong order.
/**
 * @brief Get a scripted particle's colour vector.
 * @param cell Particle.
 * @return The particle's colour.
 */
static inline LibGridVector4* lib_grid_particle_color(LibGridParticleCell* cell)
{
    return &cell->color;
}

/** Saves every VU0 register while it lives and loads them back when it goes, with vtable D_173BA0 in main data. */
class LibVu0StateGuard
{
public:
    unsigned __int128 registers[31];

    /** @brief Save vf1-vf31. */
    LibVu0StateGuard()
    {
        vu0_save_registers(registers);
    }

    /** @brief Load vf1-vf31 back. */
    virtual ~LibVu0StateGuard();
};

/** Partial grid with vtable D_173E70 in main data. */
class LibClass173E70 : public LibClass173A40
{
    public:
        /** @brief Start with no storage. */
        LibClass173E70();

        /** @brief Release the cells, the bit set and the secondary elements. */
        virtual ~LibClass173E70();

        /**
         * @brief Report the cell features the emitters may fill in.
         * @return The mask 0x1.
         */
        virtual u32 feature_mask();

        /**
         * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
         * @param rows Cell count.
         * @param columns Secondary elements per cell plus one.
         */
        virtual void resize(s32 rows, s32 columns);

        /**
         * @brief Copy another grid's size and resize this grid to match.
         * @param source Grid to copy.
         */
        virtual void copy_settings(const LibClass173A40* source);

        virtual void func_slot1C();

        virtual void func_slot24();

        virtual LibGridBitset* get_live_cells();

        virtual s32 get_cell_count();

        virtual s32 get_columns();

        virtual void func_slotC0();

        LibGridElement* cells;
        LibGridElement* cell_storage;
        LibGridBitset* active;
        LibGridRowElement* rows;
        LibGridRowElement* row_storage;
};

/** Partial grid with vtable D_173DA0 in main data. */
class LibClass173DA0 : public LibClass173E70
{
    public:
        /** @brief Start emitting with unit scale, one particle per emission and no emitters. */
        LibClass173DA0()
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

        virtual ~LibClass173DA0()
        {
        }

        /**
         * @brief Copy another grid's size and emission settings.
         * @param source Grid to copy.
         */
        virtual void copy_settings(const LibClass173A40* source);

        // TODO: The game's slots 0x10 and 0x14 are func_0043E2F0 and func_0043EA10, which take an output budget, an
        // output array and a flag; the base declares them without parameters, so they're free functions for now.
        virtual void func_slot10();

        virtual void func_slot14();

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
        u32 index;
        float emission_value;
        float trail_alpha_step;
        float trail_spacing;
        float secondary_emission_interval;
        float secondary_emission_scale;
        u32 trail_scale;
        LibParticleEmitter* primary_emitter;
        u8 emission_kind;
        u8 trail_color_mode;
        u8 primary_emission_flags;
        u8 primary_emission_count;
        u32 secondary_emitter;
        u8 secondary_emission_flags;
        u8 secondary_emission_count;
        u8 trail_mode;
        u8 skip_frame_playback;
        u8 unk58[8];
        LibVector4 transform_rows[4];
        u32 frame_header;
        u32 frame_records;
        u8 unka8[8];
};

/** LibScriptedParticles grid with vtable D_173F80 in main data; only its destructor is in C so far. */
class LibSceneScriptedParticles : public LibScriptedParticles
{
    public:
        LibSceneScriptedParticles()
        {
        }

        virtual ~LibSceneScriptedParticles();
};

struct LibHistoryOutput30;

/** Partial grid with vtable D_173CD0 in main data. */
class LibClass173CD0 : public LibClass173DA0
{
public:
    LibClass173CD0()
    {
    }

    virtual ~LibClass173CD0();

    virtual void fill_batch();

    /**
     * @brief Copy the active cells' two vectors into an output batch, growing the vf26/vf27 bounds by each position.
     * @param capacity Output-entry budget, counted in steps of the grid column count.
     * @param output Output records.
     * @return Entries used.
     */
    s32 func_0043D0D0(s32 capacity, LibHistoryOutput30* output);
};

#endif
