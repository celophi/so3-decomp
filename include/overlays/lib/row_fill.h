#ifndef SO3_OVERLAYS_LIB_ROW_FILL_H
#define SO3_OVERLAYS_LIB_ROW_FILL_H

#include "types.h"
#include "overlays/lib/emission.h"

/** One 16-byte value also accessed as four floats. */
typedef union RowFillVector
{
    float floats[4];
    unsigned __int128 packed;
} RowFillVector;

struct RowFillCell;
struct RowFillElement;

/** Partial view of a grid's emission settings used when filling secondary rows. */
struct RowFillOwner
{
    /**
     * @brief Position a row using optional linear and angular steps.
     * @param cell Cell supplying the initial position and secondary vector.
     * @param row First element of the row.
     * @param index Nonzero to put the particle size in each stepped element's control vector.
     * @param position_step Displacement subtracted per element, or null to copy the cell position.
     * @param angle_pair Initial two angles in radians, or null for linear stepping only.
     * @param axis_radii Initial per-axis radii used with the two angles.
     * @param angle_step Change subtracted from the two angles per element.
     * @param radius_step Change subtracted from the three radii per element.
     */
    void func_0043D270(RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* position_step, const RowFillVector* angle_pair,
                       const RowFillVector* axis_radii, const RowFillVector* angle_step, const RowFillVector* radius_step);

    void func_0047A010(RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* position_step, const RowFillVector* angle_pair,
                       const RowFillVector* axis_radii, const RowFillVector* angle_step, const RowFillVector* radius_step);

    void func_0047A040(RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* source);

    /**
     * @brief Position a row using optional linear and angular steps.
     * @param cell Cell supplying the initial position and secondary vector.
     * @param row First element of the row.
     * @param index Nonzero to put the particle size in each stepped element's control vector.
     * @param position_step Displacement subtracted per element, or null to copy the cell position.
     * @param angle_pair Initial two angles in radians, or null for linear stepping only.
     * @param axis_radii Initial per-axis radii used with the two angles.
     * @param angle_step Change subtracted from the two angles per element.
     * @param radius_step Change subtracted from the three radii per element.
     */
    void func_0047A130(RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* position_step, const RowFillVector* angle_pair,
                       const RowFillVector* axis_radii, const RowFillVector* angle_step, const RowFillVector* radius_step);

    /**
     * @brief Fill a row of elements from a cell, or from an explicit vector.
     * @param cell Cell whose vectors are copied.
     * @param row First element of the row.
     * @param index Unused.
     * @param source Vector copied to each element, or null to use the cell's position.
     */
    void func_0047A540(RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* source);

    /**
     * @brief Position a row using optional linear and angular steps.
     * @param cell Cell supplying the initial position and secondary vector.
     * @param row First element of the row.
     * @param index Nonzero to put the particle size in each stepped element's control vector.
     * @param position_step Displacement subtracted per element, or null to copy the cell position.
     * @param angle_pair Initial two angles in radians, or null for linear stepping only.
     * @param axis_radii Initial per-axis radii used with the two angles.
     * @param angle_step Change subtracted from the two angles per element.
     * @param radius_step Change subtracted from the three radii per element.
     */
    void func_0047A890(RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* position_step, const RowFillVector* angle_pair,
                       const RowFillVector* axis_radii, const RowFillVector* angle_step, const RowFillVector* radius_step);

    /**
     * @brief Fill a row of elements from a cell, or from an explicit vector.
     * @param cell Cell whose vectors are copied.
     * @param row First element of the row.
     * @param index Unused.
     * @param source Vector copied to each element, or null to use the cell's position.
     */
    void func_0047ACA0(RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* source);

    /**
     * @brief Position a row using optional linear and angular steps.
     * @param cell Cell supplying the initial position and secondary vector.
     * @param row First element of the row.
     * @param index Nonzero to put the particle size in each stepped element's control vector.
     * @param position_step Displacement subtracted per element, or null to copy the cell position.
     * @param angle_pair Initial two angles in radians, or null for linear stepping only.
     * @param axis_radii Initial per-axis radii used with the two angles.
     * @param angle_step Change subtracted from the two angles per element.
     * @param radius_step Change subtracted from the three radii per element.
     */
    void func_0047B030(RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* position_step, const RowFillVector* angle_pair,
                       const RowFillVector* axis_radii, const RowFillVector* angle_step, const RowFillVector* radius_step);

    /**
     * @brief Fill a row of elements from a cell, or from an explicit vector.
     * @param cell Cell whose vectors are copied.
     * @param row First element of the row.
     * @param index Unused.
     * @param source Vector copied to each element, or null to use the cell's position.
     */
    void func_0047B440(RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* source);

    /**
     * @brief Position a row using optional linear and angular steps.
     * @param cell Cell supplying the initial position and secondary vector.
     * @param row First element of the row.
     * @param index Nonzero to put the particle size in each stepped element's control vector.
     * @param position_step Displacement subtracted per element, or null to copy the cell position.
     * @param angle_pair Initial two angles in radians, or null for linear stepping only.
     * @param axis_radii Initial per-axis radii used with the two angles.
     * @param angle_step Change subtracted from the two angles per element.
     * @param radius_step Change subtracted from the three radii per element.
     */
    void func_0047B7D0(RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* position_step, const RowFillVector* angle_pair,
                       const RowFillVector* axis_radii, const RowFillVector* angle_step, const RowFillVector* radius_step);

    /**
     * @brief Fill a row of elements from a cell, or from an explicit vector.
     * @param cell Cell whose vectors are copied.
     * @param row First element of the row.
     * @param index Unused.
     * @param source Vector copied to each element, or null to use the cell's position.
     */
    void func_0047BBE0(RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* source);

    /**
     * @brief Position a row using optional linear and angular steps.
     * @param cell Cell supplying the initial position and secondary vector.
     * @param row First element of the row.
     * @param index Nonzero to put the particle size in each stepped element's control vector.
     * @param position_step Displacement subtracted per element, or null to copy the cell position.
     * @param angle_pair Initial two angles in radians, or null for linear stepping only.
     * @param axis_radii Initial per-axis radii used with the two angles.
     * @param angle_step Change subtracted from the two angles per element.
     * @param radius_step Change subtracted from the three radii per element.
     */
    void func_0047BF60(RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* position_step, const RowFillVector* angle_pair,
                       const RowFillVector* axis_radii, const RowFillVector* angle_step, const RowFillVector* radius_step);

    /**
     * @brief Fill a row of elements from a cell, or from an explicit vector.
     * @param cell Cell whose vectors are copied.
     * @param row First element of the row.
     * @param index Unused.
     * @param source Vector copied to each element, or null to use the cell's position.
     */
    void func_0047C370(RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* source);

    /**
     * @brief Position a row using optional linear and angular steps.
     * @param cell Cell supplying the initial position and secondary vector.
     * @param row First element of the row.
     * @param index Nonzero to put the particle size in each stepped element's control vector.
     * @param position_step Displacement subtracted per element, or null to copy the cell position.
     * @param angle_pair Initial two angles in radians, or null for linear stepping only.
     * @param axis_radii Initial per-axis radii used with the two angles.
     * @param angle_step Change subtracted from the two angles per element.
     * @param radius_step Change subtracted from the three radii per element.
     */
    void func_0047C700(RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* position_step, const RowFillVector* angle_pair,
                       const RowFillVector* axis_radii, const RowFillVector* angle_step, const RowFillVector* radius_step);

    /**
     * @brief Fill a row of elements from a cell, or from an explicit vector.
     * @param cell Cell whose vectors are copied.
     * @param row First element of the row.
     * @param index Unused.
     * @param source Vector copied to each element, or null to use the cell's position.
     */
    void func_0047CB10(RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* source);

    /**
     * @brief Position a row using optional linear and angular steps.
     * @param cell Cell supplying the initial position and secondary vector.
     * @param row First element of the row.
     * @param index Nonzero to put the particle size in each stepped element's control vector.
     * @param position_step Displacement subtracted per element, or null to copy the cell position.
     * @param angle_pair Initial two angles in radians, or null for linear stepping only.
     * @param axis_radii Initial per-axis radii used with the two angles.
     * @param angle_step Change subtracted from the two angles per element.
     * @param radius_step Change subtracted from the three radii per element.
     */
    void func_0047CEA0(RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* position_step, const RowFillVector* angle_pair,
                       const RowFillVector* axis_radii, const RowFillVector* angle_step, const RowFillVector* radius_step);

    /**
     * @brief Fill a row of elements from a cell, or from an explicit vector.
     * @param cell Cell whose vectors are copied.
     * @param row First element of the row.
     * @param index Unused.
     * @param source Vector copied to each element, or null to use the cell's position.
     */
    void func_0047D2B0(RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* source);

    /**
     * @brief Position a row using optional linear and angular steps.
     * @param cell Cell supplying the initial position and secondary vector.
     * @param row First element of the row.
     * @param index Nonzero to put the particle size in each stepped element's control vector.
     * @param position_step Displacement subtracted per element, or null to copy the cell position.
     * @param angle_pair Initial two angles in radians, or null for linear stepping only.
     * @param axis_radii Initial per-axis radii used with the two angles.
     * @param angle_step Change subtracted from the two angles per element.
     * @param radius_step Change subtracted from the three radii per element.
     */
    void func_0047D640(RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* position_step, const RowFillVector* angle_pair,
                       const RowFillVector* axis_radii, const RowFillVector* angle_step, const RowFillVector* radius_step);

    /**
     * @brief Fill a row of elements from a cell, or from an explicit vector.
     * @param cell Cell whose vectors are copied.
     * @param row First element of the row.
     * @param index Unused.
     * @param source Vector copied to each element, or null to use the cell's position.
     */
    void func_0047DA50(RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* source);

    /**
     * @brief Position a row using optional linear and angular steps.
     * @param cell Cell supplying the initial position and secondary vector.
     * @param row First element of the row.
     * @param index Nonzero to put the particle size in each stepped element's control vector.
     * @param position_step Displacement subtracted per element, or null to copy the cell position.
     * @param angle_pair Initial two angles in radians, or null for linear stepping only.
     * @param axis_radii Initial per-axis radii used with the two angles.
     * @param angle_step Change subtracted from the two angles per element.
     * @param radius_step Change subtracted from the three radii per element.
     */
    void position_row(RowFillCell* cell, RowFillElement* row, s32 index, const RowFillVector* position_step, const RowFillVector* angle_pair,
                      const RowFillVector* axis_radii, const RowFillVector* angle_step, const RowFillVector* radius_step);

    u8 unk00[0x10];
    s32 columns;
    u8 unk14[0x14];
    float particle_size;
    u8 unk2c[0x10];
    float secondary_emission_interval;
    u8 unk40[0xD];
    u8 trail_color_mode;
    u8 unk4e[2];
    LibParticleEmitter* secondary_emitter;
};

/** Partial view of a grid cell: its position and secondary vector. */
struct RowFillCell
{
    /**
     * @brief Get the cell position.
     * @return The position vector.
     */
    const RowFillVector& position() const
    {
        return unk10;
    }

    u8 unk00[0x10];
    RowFillVector unk10;
    RowFillVector color;
    u8 unk30[0xC];
    float secondary_emission_timer;
};

/** Partial view of a 64-byte secondary row element. */
struct RowFillElement
{
    u8 unk00[0x10];
    RowFillVector position;
    RowFillVector color;
    RowFillVector frame_vector;
};

#endif
