#ifndef SO3_OVERLAYS_LIB_HEIGHT_GRID_H
#define SO3_OVERLAYS_LIB_HEIGHT_GRID_H

#include "overlays/lib/transform.h"

#define LIB_HEIGHT_GRID_HOLE 0x7FFF

/** Grid of 16-bit heights over a rectangle in a transform's local space. */
struct LibHeightGrid
{
    s32 cell_width;
    s32 cell_depth;
    s32 stride;
    s32 rows;
    s32 min_x;
    s32 min_z;
    s32 max_x;
    s32 max_z;
    s16 heights[1];
};

/** Transform carrying a height grid, with vtable D_175530 in main data. */
class LibHeightGridTransform : public LibTransform
{
public:
    /** @brief Start as a type-5 transform without a grid. */
    LibHeightGridTransform()
    {
        type_id = 5;
        grid = 0;
        grid_is_borrowed = 0;
    }

    /** @brief Free the grid unless it is borrowed. */
    virtual ~LibHeightGridTransform()
    {
        if (!grid_is_borrowed)
        {
            delete grid;
        }
    }

    LibMatrix44Value world_to_local;
    LibHeightGrid* grid;
    u8 grid_is_borrowed;
    u8 out_of_range;
};

/**
 * @brief Sample the grid's height under a world position, filling holes from neighbouring corners.
 * @param object Grid transform.
 * @param position World position.
 * @return World height at the position, or the transform's height when the position is off the grid or on a hole.
 */
float lib_height_grid_sample(LibHeightGridTransform* object, const LibVector4* position);

#endif
