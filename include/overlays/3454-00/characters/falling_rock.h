#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_FALLING_ROCK_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_FALLING_ROCK_H

#include "types.h"

struct Battle2667D0Object;
class FieldVec4A;

/**
 * @brief Launch a falling rock with a random turn and spin.
 * @param self Falling rock.
 * @param position Start position.
 * @param velocity Start velocity.
 */
void launch_falling_rock(Battle2667D0Object* self, const FieldVec4A* position, const FieldVec4A* velocity);

#endif
