#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_ACTOR_PATH_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_ACTOR_PATH_H

#include "types.h"

struct Battle2716B0Object2;
struct Battle271FE0Object;
struct Battle272160Object;

/**
 * @brief Take one step toward the destination and turn aside for obstacles.
 *
 * The result is 0 while it moves, 1 at the destination, 2 when it is stuck and 3 when the time is up.
 *
 * @param self Path of the actor.
 */
void step_path(Battle2716B0Object2* self);

/**
 * @brief Run the path step with its stack in the scratchpad.
 * @param self Path of the actor.
 */
void step_path_on_scratchpad(void* self);

/**
 * @brief Move an actor along its path for one frame.
 * @param self Path of the actor.
 * @param velocity Receives the velocity.
 * @param speed Speed over the ground per second.
 * @param climb_speed Vertical speed per second.
 * @return 0 while it moves, 1 at the destination, 2 when it is stuck, 3 when the time is up.
 */
s32 follow_path_points(Battle271FE0Object* self, void* velocity, float speed, float climb_speed);

/**
 * @brief Move actors back that have left the stage or fallen through the ground.
 * @param self Character manager.
 */
void keep_actors_on_stage(Battle272160Object* self);

#endif
