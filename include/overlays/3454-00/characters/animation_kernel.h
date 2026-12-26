#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_ANIMATION_KERNEL_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_ANIMATION_KERNEL_H

#include "types.h"

class BattleBodyPart;
struct Battle2AFB00Object10;
class FieldVec4A;
struct Battle2B0020Object2;
class BattleBodyPart;

/**
 * @brief Advance a motion by one frame and read how it moves the actor.
 *
 * Sections can stop or repeat. A looping motion wraps to its start, any other one is marked as finished at its end.
 *
 * @param self Motion to update.
 * @param movement_out Receives the movement, or null.
 * @param turn_out Receives the rotation, or null.
 * @param speed Speed factor.
 */
void update_battle_motion(Battle2AFB00Object10* self, FieldVec4A* movement_out, FieldVec4A* turn_out, float speed);

void* destroy_motion(Battle2B0020Object2* self, s16 flags);

void* construct_motion(BattleBodyPart* self);

#endif
