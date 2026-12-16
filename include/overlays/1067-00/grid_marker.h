#ifndef SO3_OVERLAYS_1067_00_GRID_MARKER_H
#define SO3_OVERLAYS_1067_00_GRID_MARKER_H

#include "types.h"
#include "overlays/1067-00/selection_widgets.h"

#ifdef __cplusplus
struct FieldObject23BE00;
struct FieldObject23CEB0;
#else
typedef struct FieldObject23BE00 FieldObject23BE00;
typedef struct FieldObject23CEB0 FieldObject23CEB0;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Set the display target, stored float values, and packed color.
 * @param object Display receiver to update.
 * @param target Grid target, or null to allocate one.
 * @param color Packed color passed to the field helper.
 * @param first First float stored in the receiver.
 * @param second Second float stored in the receiver.
 * @param third Positive third float used by the field helper.
 * @param fourth Fourth float stored in the receiver.
 * @return Zero for a nonpositive third float, otherwise one.
 */
s32 func_0023BB20(FieldObject23BE00* object, FieldObject23CEB0* target, u32 color, float first, float second, float third, float fourth);

/**
 * @brief Position the display using its grid target, signed index, and supplied size.
 * @param object Display receiver holding the grid target and position values.
 * @param index Signed cell index; negative values leave the display unchanged.
 * @param size Positive size stored in the display and used for its position.
 * @return One when updated; zero for no target, a nonpositive size, or a negative index.
 */
s32 func_0023B9B0(FieldObject23BE00* object, s16 index, float size);
#ifdef __cplusplus
}
#endif

/** Partial field grid storage used by the position operations. */
struct FieldObject23CEB0
{
    u8 unk00[0xAE];
    u8 unkAE;
    u8 unkAF[0x11];
    float unkC0;
    float unkC4;
    u8 unkC8[0x1D];
    u8 unkE5;
    u8 unkE6[0xA];
    u8 width;
    u8 height;
    u8 unkF2;
    u8 unkF3;
    float unkF4;
    float unkF8;
    float unkFC;
    float unk100;
    float unk104;
    float unk108;
    u8 unk10C[4];
    s16 unk110;
    s16 count;
    s16 unk114;
    s16 unk116;
    u8 unk118;
    u8 unk119;
};
#ifdef __cplusplus
/** Grid selection marker with resident table 0x1531A0. */
struct FieldObject23BE00 : public ItemCreationClass172870
{
    /** @brief Construct the marker with no grid and unit vertical scale. */
    FieldObject23BE00();

    virtual ~FieldObject23BE00();

    /** @brief Empty refresh callback. */
    virtual void func_00413D20();

    /**
     * @brief Configure the marker rectangle and the grid it follows.
     * @param x Horizontal marker origin.
     * @param y Vertical marker origin.
     * @param width Positive marker width.
     * @param scale Vertical marker scale.
     * @param target Existing grid, or null to allocate a default grid.
     * @param color Packed marker color.
     * @return Zero for nonpositive width, otherwise one.
     */
    s32 func_0023BB20(float x, float y, float width, float scale,
                     FieldObject23CEA0* target, u32 color);

    /**
     * @brief Position the marker at a grid entry.
     * @param size Positive width of the selected entry.
     * @param index Nonnegative grid entry index.
     * @return One after updating, or zero for no grid or invalid dimensions/index.
     */
    s32 func_0023B9B0(float size, s16 index);

    FieldObject23CEA0* grid;
    float origin_x;
    float origin_y;
    float entry_width;
    float vertical_scale;
};
#endif

#endif
