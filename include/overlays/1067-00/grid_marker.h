#ifndef SO3_OVERLAYS_1067_00_GRID_MARKER_H
#define SO3_OVERLAYS_1067_00_GRID_MARKER_H

#include "types.h"
#include "overlays/1067-00/selection_widgets.h"

struct FieldGridSelector;

/** Underline that follows the selected entry of a FieldGridSelector, with vtable D_1531A0 in main data. */
struct FieldGridUnderline : public LibMarker
{
    /** @brief Construct the marker with no grid and unit vertical scale. */
    FieldGridUnderline();

    virtual ~FieldGridUnderline();

    /** @brief Empty refresh callback. */
    virtual void update_widget();

    /**
     * @brief Set the marker's grid, origin, size and color.
     * @param target Grid to follow, or null to make a new one.
     * @param color Packed marker color.
     * @param x Horizontal origin.
     * @param y Vertical origin.
     * @param width Positive marker width.
     * @param scale Vertical scale.
     * @return Zero for a nonpositive width, otherwise one.
     */
    s32 init_grid_underline(FieldGridSelector* target, u32 color, float x, float y, float width, float scale);

    /**
     * @brief Save the grid layout and move the marker under a grid entry.
     * @param index Entry index; negative leaves the marker alone.
     * @param size Positive entry width.
     * @return One when moved, zero for no grid, a nonpositive size or a negative index.
     */
    s32 move_grid_underline(s16 index, float size);

    /**
     * @brief Place the underline at a position with a width, when it has a grid.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param width Underline width; zero leaves it alone.
     * @return One when placed, otherwise zero.
     */
    s32 place_underline(float x, float y, float width);

    FieldGridSelector* grid;
    float origin_x;
    float origin_y;
    float entry_width;
    float vertical_scale;
};

#endif
