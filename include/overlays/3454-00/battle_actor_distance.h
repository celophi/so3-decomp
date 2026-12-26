#ifndef SO3_OVERLAYS_3454_00_BATTLE_ACTOR_DISTANCE_H
#define SO3_OVERLAYS_3454_00_BATTLE_ACTOR_DISTANCE_H

#include "types.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_vu0.h"

/**
 * @brief Horizontal distance between two actors, less both radii.
 * @param self First actor.
 * @param other Second actor.
 * @return Distance, or the largest float without a second actor.
 */
static inline float get_gap(BattleActor* self, BattleActor* other)
{
    if (other == 0)
    {
        return 3.4028235e38f;
    }

    FieldVec4A offset = self->position;
    const FieldVec4A* position = &other->position;
    offset.x -= position->x;
    offset.y = 0.0f;
    offset.z -= position->z;
    float radius = other->radius;
    float own_radius = self->radius;
    return vector_length(&offset) - radius - own_radius;
}

#endif
