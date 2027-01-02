#ifndef SO3_OVERLAYS_3454_00_BATTLE_ACTOR_PATH_H
#define SO3_OVERLAYS_3454_00_BATTLE_ACTOR_PATH_H

#include "types.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_vu0.h"
#ifdef SO3_BATTLE_3253
#include "overlays/3253-00/characters/character_movement.h"
#else
#include "overlays/3454-00/characters/character_movement.h"
#endif

/**
 * @brief Point an actor's path straight at its end.
 * @param self Actor.
 */
static inline void aim_path(BattleActor* self)
{
    FieldVec4A direction;
    vu0_difference_xyz(&direction, &self->path_target, &self->path_start);
    self->path_turn = 0.0f;
    self->path_angle = atan2f(direction.z, direction.x);
}

/**
 * @brief Let an actor walk along its path.
 * @param self Actor.
 */
static inline void start_moving(BattleActor* self)
{
    aim_path(self);
    self->path_look_ahead = self->path_full_look_ahead;
    self->path_time = 0;
    self->path_radius = self->radius - 4.0f;
    self->path_state = 0;
    battle_actor_set_state((Battle2A0720Object4*)self, ACTOR_STATE_APPROACH);
}

#endif
