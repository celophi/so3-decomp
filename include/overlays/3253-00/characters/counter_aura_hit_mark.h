#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_COUNTER_AURA_HIT_MARK_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_COUNTER_AURA_HIT_MARK_H

#include "types.h"

class FieldVec4A;

/**
 * @brief Show sparks in the color of an element at a position.
 * @param self Object that was hit; unused.
 * @param element Element bit; other values give yellow sparks.
 * @param position Where to show the sparks.
 * TODO: My guess is that the bits are elements, as each one has a color of its own.
 */
void create_element_hit_mark(void* self, s32 element, const FieldVec4A* position);

#endif
