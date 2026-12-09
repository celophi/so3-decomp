#ifndef SO3_OVERLAYS_1067_00_TEXT_00273720_H
#define SO3_OVERLAYS_1067_00_TEXT_00273720_H

#include "types.h"
#include "overlays/1067-00/text_001ED7E0.h"
#include "overlays/1067-00/grid_frame.h"
#ifdef __cplusplus
#include "overlays/1067-00/field_class_154D40.h"
#include "overlays/1067-00/field_class_154EF0.h"
#endif

/** Partial source for the receiver's copied float state. */
typedef struct FieldFloatSourceAF0
{
    u8 unk00[0xAF0];
    float unkAF0;
} FieldFloatSourceAF0;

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

/** Partial receiver storing a resource descriptor and records. */
typedef struct FieldResourceOwner273720
{
    u8 unk00[0x2C];
    FieldResourceHeader273720* unk2C;
    FieldResourceRecord273720* unk30;
    u8 unk34;
} FieldResourceOwner273720;

/** Complete 64-byte polymorphic secondary-array element. */
typedef struct FieldObject154E60
{
    void* vtable;
    u8 unk04[0xC];
    FieldVector4 unk10;
    FieldVector4 unk20;
    FieldGridFrameVector unk30;
} FieldObject154E60;
typedef struct FieldBitset154E80 FieldBitset154E80;

#ifdef __cplusplus
/** The two vectors at 0x10 in a FieldClass1550E8 cell. */
struct FieldCellVectors1550E8
{
    FieldVec4A unk10;
    FieldVec4A unk20;
};

/** Complete 128-byte grid element with vtable D_1550E8 in main data; its frame motion state is at 0x30. */
class FieldClass1550E8 : public FieldClass154E70, public FieldCellVectors1550E8, public FieldGridFrameMotion
{
public:
    /** @brief Start with a zero vector and a zero scalar. */
    FieldClass1550E8();

    virtual ~FieldClass1550E8();

    FieldVec4A unk60;
    float unk70;
    float unk74;
    float unk78;
    u8 unk7C;
};

/** 0x30-byte output record of the FieldClass154F30 cell pass. */
struct FieldCellOutput154F30
{
    FieldVec4B unk00;
    FieldVec4B unk10;
    FieldVec4B unk20;
};

/** Image model made by FieldClass1552A0, with a scale after the Lib model. */
class FieldClass155000 : public LibObject1751A0
{
public:
    /** @brief Construct the model with a unit scale. */
    FieldClass155000()
    {
        unkaf0 = 1.0f;
    }

    virtual ~FieldClass155000();

    float unkaf0;
};

/** Partial FieldClass154E20 with vtable D_1552A0 in main data and two extra linked image models. */
class FieldClass1552A0 : public FieldClass154E20
{
public:
    /** @brief Start with one step, an unset position and no extra image models. */
    FieldClass1552A0()
    {
        unk28 = 1;
        unk2c = 1.0f;
        unk30.x = 0.0f;
        unk30.y = 0.0f;
        unk44 = 0.0f;
        unk30.z = 5.0f;
        unk48 = 0.0f;
        unk68_0 = false;
        unk68_1 = false;
        unk60[0] = 0;
        unk60[1] = 0;
        key = 0;
    }

    /** @brief Release both extra image models, then destroy the object. */
    virtual ~FieldClass1552A0();

    /** @brief Create the linked objects once the field has a current object, then run the queued steps after the delay. */
    virtual void update();

    /** @brief Step the effect: move its cells about with random spread and claim grid cells for them. */
    virtual void func_slot20();

    /** @brief Create the grid for this object. */
    virtual void func_slot30();

    /**
     * @brief Create and attach the linked image model and the two extra ones.
     * @return The linked image model.
     */
    virtual LibObject1751A0* func_slot34();

    /**
     * @brief Set up the linked image model: primitive valued by the sign of unk2c, fog on, flags, and FISP image 0.
     * @param target Linked image model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /**
     * @brief Report the fixed value.
     * @return Always 240.
     */
    virtual s32 func_slot24();

    /** @brief Release both extra image models, the linked image model and any unborrowed grid. */
    virtual void func_slot28();

    /**
     * @brief Set or clear bit 0 of the draw flags of every linked image model.
     * @param enabled Nonzero to set the flag.
     */
    virtual void func_slot3c(s32 enabled);

    s32 unk28;
    float unk2c;
    FieldVec4A unk30;
    float unk40;
    float unk44;
    float unk48;
    u8 unk4c[4];
    FieldVec4A unk50;
    LibObject1751A0* unk60[2];
    u8 unk68_0 : 1;
    u8 unk68_1 : 1;
    u8 unk68_2_7 : 6;
};

/** Partial grid of FieldClass1550E8 cells with vtable D_1552E0 in main data. */
class FieldClass1552E0 : public FieldClass154D50
{
public:
    /** @brief Start with no storage. */
    FieldClass1552E0();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass1552E0();

    // FieldClass154D50 slot override; its body is still a free function at the slot address.
    virtual s32 func_00272D60();

    FieldClass1550E8* unk14;
    FieldClass1550E8* unk18;
    FieldBitset154E80* unk1C;
    FieldObject154E60* unk20;
    FieldClass154E60* unk24;
};
/** Partial FieldClass1552E0 with vtable D_155100 in main data. */
class FieldClass155100 : public FieldClass1552E0
{
public:
    /** @brief Clear the count. */
    FieldClass155100()
    {
        unk28 = 0;
    }

    virtual ~FieldClass155100()
    {
    }

    s32 unk28;
};

/** Partial FieldClass155100 with vtable D_1551D0 in main data. */
class FieldClass1551D0 : public FieldClass155100
{
public:
    /** @brief Start with no frame resource. */
    FieldClass1551D0()
    {
        frame_header = 0;
        frame_records = 0;
        skip_frame_playback = 0;
    }

    virtual ~FieldClass1551D0()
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

/** Complete 0xF0-byte FieldClass1551D0 with vtable D_154F30 in main data. */
class FieldClass154F30 : public FieldClass1551D0
{
public:
    /** @brief Start enabled with a 128.0 extent. */
    FieldClass154F30()
    {
        unk04 = 1;
        unk38 = 0.0f;
        unkE0 = 0;
        unkE4 = 128.0f;
    }

    virtual ~FieldClass154F30();

    // FieldClass154D50 slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual void func_002729B0();

    /**
     * @brief Move the live cells by their velocity, copy them into an output batch with the column offsets applied,
     *        grow the vf26/vf27 bounds and retire cells whose time runs out above their height limit.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldCellOutput154F30 records, one per column.
     * @return Entries used.
     */
    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void func_slot1c();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldBitset154E80* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual s32 func_00272D60();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Find the height of the first area holding a point.
     * @param point Point to look up, or null for the default height.
     * @return The area's height, or the default height.
     */
    float height_at(const FieldVec4A* point)
    {
        if (point != 0)
        {
            for (s32 i = 0; i < unkE0; i++)
            {
                if (unk40[i].x <= point->x && unk40[i].y <= point->z && unk40[i].z > point->x && unk40[i].w > point->z)
                {
                    return unkC0[i];
                }
            }
        }

        return unk38;
    }

    float unk38;
    u8 unk3C[4];
    FieldVec4A unk40[8];
    float unkC0[8];
    u8 unkE0;
    float unkE4;
};
#else
typedef struct FieldClass154F30 FieldClass154F30;
typedef struct FieldClass1550E8 FieldClass1550E8;
typedef struct FieldClass1552E0 FieldClass1552E0;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Report the receiver's fixed classification mask.
 * @param object Receiver to inspect.
 * @return The mask 0x3.
 */
u32 func_002737A0(void* object);

/**
 * @brief Clear the receiver's count and copy its float state from the source.
 * @param object Receiver to update.
 * @param source Source containing the float state.
 */
void func_002737B0(FieldClass154F30* object, const FieldFloatSourceAF0* source);

/**
 * @brief Report the fixed float value for this receiver.
 * @param object Receiver to inspect.
 * @return Always 2500.0f.
 */
float func_002737C0(void* object);

/**
 * @brief Report that this receiver supports the callback condition.
 * @param object Receiver to inspect.
 * @return Always true.
 */
bool func_002737E0(void* object);

/**
 * @brief Leave the callback's buffer unchanged.
 * @param object Callback receiver.
 * @param count Number of entries supplied by the caller.
 * @param buffer Scratch buffer supplied by the caller.
 * @param flag Callback option flag.
 */
void func_00273F20(void* object, s32 count, void* buffer, bool flag);

/**
 * @brief Bind a resource header and records and update the mode byte.
 * @param object Receiver storing the resource pointers.
 * @param header Resource header whose first byte selects the mode.
 * @param records Resource records stored for later indexed access.
 * @return No value.
 */
void func_00275AD0(FieldResourceOwner273720* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records);

/**
 * @brief Leave the receiver unchanged after processing.
 * @param object Callback receiver.
 */
void func_00275B20(FieldClass1552E0* object);

/**
 * @brief Return the default floating-point limit.
 * @param object Callback receiver.
 * @return Always 100.0f.
 */
float func_00275B30(FieldClass1552E0* object);

/**
 * @brief Leave resource binding unchanged for the default callback.
 * @param object Callback receiver.
 * @param header Resource header supplied by the caller.
 * @param records Resource records supplied by the caller.
 */
void func_00275B50(void* object, FieldResourceHeader273720* header, FieldResourceRecord273720* records);

/**
 * @brief Report the default count for callback slot 0x80.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00275BA0(FieldClass1552E0* object);

/**
 * @brief Report the default count for callback slot 0x90.
 * @param object Callback receiver.
 * @return Zero entries.
 */
s32 func_00275BE0(FieldClass1552E0* object);

/**
 * @brief Leave the receiver unchanged for the scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275C70(void* object, float value);

/**
 * @brief Report the default mode value.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_00275CB0(FieldClass1552E0* object);

/**
 * @brief Get an indexed element from the primary array.
 * @param object Object owning the array.
 * @param index Index of the element.
 * @return Address of the indexed element.
 */
FieldClass1550E8* func_00275D70(FieldClass1552E0* object, s32 index);

/**
 * @brief Get an indexed element from the secondary array.
 * @param object Object owning the secondary array.
 * @param row Signed row index.
 * @param column Signed column index.
 * @return Address of the indexed secondary element.
 */
FieldObject154E60* func_00275D80(FieldClass1552E0* object, s32 row, s32 column);

/**
 * @brief Get the associated bitset object.
 * @param object Object to query.
 * @return Stored bitset object pointer.
 */
FieldBitset154E80* func_00275DA0(FieldClass1552E0* object);

/**
 * @brief Get the first configured dimension.
 * @param object Object to query.
 * @return Signed dimension stored at offset 0xC.
 */
s32 func_00275DB0(FieldClass1552E0* object);

/**
 * @brief Get the second configured dimension.
 * @param object Object to query.
 * @return Signed dimension stored at offset 0x10.
 */
s32 func_00275DC0(FieldClass1552E0* object);

/**
 * @brief Report the supported operation flags for this object kind.
 * @param object Object to query.
 * @return Always 0x20.
 */
u32 func_00275DD0(FieldClass1552E0* object);

/**
 * @brief Test whether the primary element array is present.
 * @param object Object to query.
 * @return True when the array exists, otherwise false.
 */
bool func_00275DE0(FieldClass1552E0* object);

/**
 * @brief Report the default floating-point value for this object kind.
 * @param object Object to query.
 * @return Always 1.0.
 */
float func_00276460(FieldClass1552E0* object);

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275B40(FieldClass1552E0* object, float value);

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275B60(FieldClass1552E0* object, u8 value);

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275B70(FieldClass1552E0* object, float value);

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275B80(FieldClass1552E0* object, float value);

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275BB0(FieldClass1552E0* object, u8 value);

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275BC0(FieldClass1552E0* object, u8 value);

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275BF0(FieldClass1552E0* object, u8 value);

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275C00(FieldClass1552E0* object, float value);

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275C10(FieldClass1552E0* object, float value);

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275C20(FieldClass1552E0* object, u8 value);

/**
 * @brief Report the default floating-point value.
 * @param object Callback receiver.
 * @return Always zero.
 */
float func_00275C80(FieldClass1552E0* object);

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275CC0(FieldClass1552E0* object, u8 value);

/**
 * @brief Report the default byte value.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_00275CD0(FieldClass1552E0* object);

/**
 * @brief Leave the receiver unchanged for the default scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275CE0(FieldClass1552E0* object, float value);

/**
 * @brief Report the default floating-point value.
 * @param object Callback receiver.
 * @return Always zero.
 */
float func_00275CF0(FieldClass1552E0* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00275B10(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00275B90(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00275BD0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00275C30(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00275C40(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00275C50(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00275C60(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00275C90(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00275CA0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00275D00(void* object);

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param object Grid to resize.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void func_00275E30(FieldClass1552E0* object, s32 rows, s32 columns);

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param object Grid to resize.
 * @param other Grid whose size is copied.
 */
void func_00275DF0(FieldClass1552E0* object, const FieldClass1552E0* other);

#ifdef __cplusplus
}
#endif

#endif
