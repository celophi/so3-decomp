#ifndef SO3_OVERLAYS_1067_00_GRID_MARKER_H
#define SO3_OVERLAYS_1067_00_GRID_MARKER_H

#include "types.h"
#include "overlays/1067-00/selection_widgets.h"

struct FieldGridUnderline;
struct FieldGridSelectorView;

/**
 * @brief Set the marker's grid, origin, size and color.
 * @param object Marker to configure.
 * @param target Grid to follow, or null to make a new one.
 * @param color Packed marker color.
 * @param x Horizontal origin.
 * @param y Vertical origin.
 * @param width Positive marker width.
 * @param scale Vertical scale.
 * @return Zero for a nonpositive width, otherwise one.
 */
s32 init_grid_underline(FieldGridUnderline* object, FieldGridSelectorView* target, u32 color, float x, float y, float width, float scale);

/**
 * @brief Save the grid layout and move the marker under a grid entry.
 * @param object Marker holding the grid.
 * @param index Entry index; negative leaves the marker alone.
 * @param size Positive entry width.
 * @return One when moved, zero for no grid, a nonpositive size or a negative index.
 */
s32 move_grid_underline(FieldGridUnderline* object, s16 index, float size);

/** Partial layout of FieldGridSelector as the grid position helpers see it. */
struct FieldGridSelectorView
{
    u8 unk00[0xAE];
    u8 unkAE;
    u8 unkAF[0x11];
    float cursor_x;
    float cursor_y;
    u8 unkC8[0x1D];
    u8 unkE5;
    u8 unkE6[0xA];
    u8 width;
    u8 height;
    u8 layout;
    u8 move_result;
    float origin_x;
    float origin_y;
    float x_spacing;
    float y_spacing;
    float offset_x;
    float offset_y;
    u8 unk10C[4];
    s16 row_count;
    s16 index;
    s16 selected;
    s16 max_scroll;
    u8 unk118;
    u8 wrap;
};

/** Underline that follows the selected entry of a FieldGridSelector, with vtable D_1531A0 in main data. */
struct FieldGridUnderline : public ItemCreationClass172870
{
    /** @brief Construct the marker with no grid and unit vertical scale. */
    FieldGridUnderline();

    virtual ~FieldGridUnderline();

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
    s32 init_grid_underline(float x, float y, float width, float scale, FieldGridSelector* target, u32 color);

    /**
     * @brief Position the marker at a grid entry.
     * @param size Positive width of the selected entry.
     * @param index Nonnegative grid entry index.
     * @return One after updating, or zero for no grid or invalid dimensions/index.
     */
    s32 move_grid_underline(float size, s16 index);

    FieldGridSelector* grid;
    float origin_x;
    float origin_y;
    float entry_width;
    float vertical_scale;
};

#endif
