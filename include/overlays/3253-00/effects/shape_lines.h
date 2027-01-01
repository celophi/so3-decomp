#ifndef SO3_OVERLAYS_3253_00_EFFECTS_SHAPE_LINES_H
#define SO3_OVERLAYS_3253_00_EFFECTS_SHAPE_LINES_H

#include "types.h"
#include "main/resident_data.h"
#include "overlays/1070-00/debug_lines.h"
#include "overlays/3454-00/battle_data.h"

/** Debug lines around the hit shapes of a battle object, with vtable D_157720 in main data. */
class BattleShapeLines : public LibShapeLines
{
public:
    /**
     * @brief Create the lines for every shape of a resource.
     * @param resource Shape resource.
     */
    BattleShapeLines(FieldShapeResource* resource)
    {
        func_003F9CD0(resource);
        reset_marked_shapes();
    }

    virtual ~BattleShapeLines();

    void reset_marked_shapes();
};

/**
 * @brief Add shape lines to the scene that draws the debug lines.
 * @param lines Lines to add.
 */
static inline void battle_show_shape_lines(BattleShapeLines* lines)
{
    g_battle->app->debug_scene->lines.append_node(lines, -1);
}

/**
 * @brief Show or hide shape lines as the debug option says.
 * @param lines Lines to show or hide, or null.
 */
static inline void battle_update_shape_lines(BattleShapeLines* lines)
{
    if (lines != 0)
    {
        if (g_battle->app->shows_extra_shapes == 0)
        {
            lines->visible = false;
        }
        else
        {
            lines->visible = true;
        }
    }
}

/**
 * @brief Take shape lines out of the scene and destroy them.
 * @param lines Lines to destroy, or null. It becomes null.
 */
static inline void battle_destroy_shape_lines(BattleShapeLines*& lines)
{
    if (lines != 0)
    {
        lib_object_detach_owner(lines);
        lines->release();
        lines = 0;
    }
}

#endif
