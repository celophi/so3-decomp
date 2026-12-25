#ifndef SO3_OVERLAYS_3454_00_EFFECTS_ELASTIC_LINE_OBJECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_ELASTIC_LINE_OBJECT_H

#include "types.h"

struct Battle3ABBD0Object;

/**
 * @brief Emit the elastic lines that are due in this frame. They start around the center, either in random directions or evenly on a circle, and fly outward or inward.
 * @param self Line model that emits.
 */
void emit_elastic_lines(Battle3ABBD0Object* self);

/**
 * @brief Emit elastic lines with the stack on the scratchpad.
 * @param self Line model that emits.
 */
void emit_elastic_lines_on_scratchpad(void* self);

#endif
