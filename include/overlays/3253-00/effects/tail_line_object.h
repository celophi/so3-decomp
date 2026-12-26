#ifndef SO3_OVERLAYS_3253_00_EFFECTS_TAIL_LINE_OBJECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_TAIL_LINE_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class Battle3BD940Object;
struct Battle3BDF80Object;
struct Battle3BE670Object;
class BattleCellTailSource;
void* func_003B8CD0(Battle3BD940Object* self);

/**
 * @brief Start to fade a tail line out. The grid deletes it at the end.
 * @param grid Tail line grid.
 * @param index Index of the line.
 */
void fade_tail_line(u8* grid, u32 index);

/**
 * @brief Put all points of a line on its start and blend color and width from front to end.
 * @param self Tail line grid.
 * @param index Index of the line.
 */
void reset_tail_line_points(Battle3BDF80Object* self, s32 index);

/**
 * @brief Add a tail line to the pool. The line is deleted if the pool is full.
 * @param pool Model that draws the lines.
 * @param line Line to add.
 * @return Index of the line.
 */
s32 add_tail_line(Battle3BE670Object* pool, BattleCellTailSource* line);

#endif
