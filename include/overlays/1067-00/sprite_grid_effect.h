#ifndef SO3_OVERLAYS_1067_00_SPRITE_GRID_EFFECT_H
#define SO3_OVERLAYS_1067_00_SPRITE_GRID_EFFECT_H

#include "types.h"
#include "overlays/1067-00/particle_effects.h"

class FieldClass154F30;
class FieldClass1550E8;
class FieldClass1552E0;
struct FieldVec4A;
struct FieldVec4B;

/** Partial receiver storing a resource descriptor and records. */
typedef struct FieldResourceOwner273720
{
    void func_00275AD0(FieldGridFrameHeader* header, FieldGridFrameRecord* records);

    u8 unk00[0x2C];
    FieldGridFrameHeader* unk2C;
    FieldGridFrameRecord* unk30;
    u8 unk34;
} FieldResourceOwner273720;

/**
 * @brief Report the receiver's fixed classification mask.
 * @param object Receiver to inspect.
 * @return The mask 0x3.
 */
u32 func_002737A0(void* object);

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
 * @brief Leave resource binding unchanged for the default callback.
 * @param object Callback receiver.
 * @param header Resource header supplied by the caller.
 * @param records Resource records supplied by the caller.
 */
void func_00275B50(void* object, FieldGridFrameHeader* header, FieldGridFrameRecord* records);

/**
 * @brief Leave the receiver unchanged for the scalar callback.
 * @param object Callback receiver.
 * @param value Scalar value supplied by the caller.
 */
void func_00275C70(void* object, float value);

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

/** Complete 128-byte grid element with vtable D_1550E8 in main data; its frame motion state is at 0x30. */
class FieldClass1550E8 : public FieldGridElement, public FieldCellVectors1550E8, public FieldGridFrameMotion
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

/** Partial FieldParticleEffect with vtable D_1552A0 in main data and two extra linked image models. */
class FieldClass1552A0 : public FieldParticleEffect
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
class FieldClass1552E0 : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldClass1552E0();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldClass1552E0();

    // FieldGrid slot override; its body is still a free function at the slot address.
    virtual s32 selected_cell();

    void func_00275B20();

    float func_00275B30();

    /**
     * @brief Leave the receiver unchanged for the default scalar callback.
     * @param value Scalar value supplied by the caller.
     */
    void func_00275B40(float value);

    /**
     * @brief Leave the receiver unchanged for the default scalar callback.
     * @param value Scalar value supplied by the caller.
     */
    void func_00275B60(u8 value);

    /**
     * @brief Leave the receiver unchanged for the default scalar callback.
     * @param value Scalar value supplied by the caller.
     */
    void func_00275B70(float value);

    /**
     * @brief Leave the receiver unchanged for the default scalar callback.
     * @param value Scalar value supplied by the caller.
     */
    void func_00275B80(float value);

    s32 func_00275BA0();

    /**
     * @brief Leave the receiver unchanged for the default scalar callback.
     * @param value Scalar value supplied by the caller.
     */
    void func_00275BB0(u8 value);

    /**
     * @brief Leave the receiver unchanged for the default scalar callback.
     * @param value Scalar value supplied by the caller.
     */
    void func_00275BC0(u8 value);

    s32 func_00275BE0();

    /**
     * @brief Leave the receiver unchanged for the default scalar callback.
     * @param value Scalar value supplied by the caller.
     */
    void func_00275BF0(u8 value);

    /**
     * @brief Leave the receiver unchanged for the default scalar callback.
     * @param value Scalar value supplied by the caller.
     */
    void func_00275C00(float value);

    /**
     * @brief Leave the receiver unchanged for the default scalar callback.
     * @param value Scalar value supplied by the caller.
     */
    void func_00275C10(float value);

    /**
     * @brief Leave the receiver unchanged for the default scalar callback.
     * @param value Scalar value supplied by the caller.
     */
    void func_00275C20(u8 value);

    /**
     * @brief Report the default floating-point value.
     * @return Always zero.
     */
    float func_00275C80();

    u8 func_00275CB0();

    /**
     * @brief Leave the receiver unchanged for the default scalar callback.
     * @param value Scalar value supplied by the caller.
     */
    void func_00275CC0(u8 value);

    /**
     * @brief Report the default byte value.
     * @return Always zero.
     */
    u8 func_00275CD0();

    /**
     * @brief Leave the receiver unchanged for the default scalar callback.
     * @param value Scalar value supplied by the caller.
     */
    void func_00275CE0(float value);

    /**
     * @brief Report the default floating-point value.
     * @return Always zero.
     */
    float func_00275CF0();

    FieldClass1550E8* func_00275D70(s32 index);

    FieldObject154E60* func_00275D80(s32 row, s32 column);

    FieldGridBitset* func_00275DA0();

    s32 func_00275DB0();

    s32 func_00275DC0();

    u32 func_00275DD0();

    bool func_00275DE0();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldClass1552E0* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize(s32 rows, s32 columns);

    float func_00276460();

    FieldClass1550E8* unk14;
    FieldClass1550E8* unk18;
    FieldGridBitset* unk1C;
    FieldObject154E60* unk20;
    FieldGridSubElement* unk24;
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
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    FieldGridFrameHeader* frame_header;
    FieldGridFrameRecord* frame_records;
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

    // FieldGrid slot overrides; their bodies are still free functions at the slot addresses.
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

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldGridBitset* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual s32 selected_cell();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 rows, s32 columns);

    void func_002737B0(const FieldFloatSourceAF0* source);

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

#endif
