#ifndef SO3_OVERLAYS_3454_00_SYSTEM_DISC_ERROR_H
#define SO3_OVERLAYS_3454_00_SYSTEM_DISC_ERROR_H

#include "types.h"

struct Battle1F2D40Object11;
struct Battle1F3440Object;

/**
 * @brief Create the panel and the text of a disc error message. For the first slot also darken the screen.
 * @param self Disc error object.
 * @param error_kind Which message; selects a row of the position table.
 * @param slot Slot to fill, zero or one.
 */
void create_disc_error_panel(Battle1F2D40Object11* self, s32 error_kind, s32 slot);

void* construct_disc_error(Battle1F3440Object* self);

#endif
