#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_MOVEMENT_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_MOVEMENT_H

#include "types.h"

struct Battle29F7F0Object2;
struct Battle29F7F0Object4;
struct Battle29FB00Object;
class Battle2A0720Object4;
class Battle2A0C90Object5;
struct Battle2A1390Object4;
struct Battle2A1520Object5;
struct Battle2A2070Object3;
struct Battle2A2190Object2;
struct Battle2A2220Object5;
struct Battle2A2610Object4;
class BattleActor;
class BattleEnemyActor;
class BattleGiantBatActor;
class FieldVec4A;

/**
 * @brief Advance the reaction of an actor to a hit.
 * @param actor Actor that was hit.
 * @return Nonzero once it is over.
 */
u8 update_hit_reaction(BattleActor* actor);

/**
 * @brief Move an actor along the path to its destination.
 *
 * The path state becomes 0 while it goes on, 1 on arrival and 2 when there is no way.
 *
 * @param self Actor to move.
 * @param movement Movement of the motion in this frame.
 * @param position_out Receives the destination.
 */
void follow_path(Battle29F7F0Object2* self, FieldVec4A* movement, Battle29F7F0Object4* position_out);

/**
 * @brief Start the path to an actor's destination.
 * @param self Actor to move.
 */
void start_path_to_destination(BattleEnemyActor* self);

/**
 * @brief Set up the path of an actor inside the limits of the stage.
 * @param self Actor to set up.
 */
void set_up_ground_path(Battle29FB00Object* self);

/**
 * @brief Choose a random reachable place near an actor.
 * @param self Actor to move.
 * @param range Largest distance on each axis beyond 100.
 * @return 1 if one was found, otherwise 0.
 */
s32 choose_random_destination(BattleActor* self, float range);

/**
 * @brief Turn the head of an actor toward its target or the nearest actor, a little in every frame.
 *
 * The head looks ahead when the target is too near, too far or behind. In two battles everyone looks at the enemy.
 *
 * @param self Actor to update.
 */
void update_head_tracking(BattleActor* self);

/**
 * @brief Play a motion of an actor.
 * @param self Actor to change.
 * @param motion Motion number.
 * @param blend_frames Frames to blend over.
 * @param is_looping True to repeat it.
 * @param keeps_time Nonzero to go on at the frame the old motion had reached.
 */
void set_actor_motion(BattleActor* self, s32 motion, float blend_frames, bool is_looping, s32 keeps_time);

/**
 * @brief Put an actor into another state.
 *
 * This ends what the old state left behind: a cast, its effect, timers and counters. A disabled actor keeps its state
 * until it is free.
 *
 * @param self Actor to change.
 * @param state State to enter.
 */
void battle_actor_set_state(Battle2A0720Object4* self, u8 state);

/**
 * @brief Choose the motion of an actor that stands or moves.
 * @param self Actor to update.
 * @return True if a new step started.
 */
bool update_actor_movement_motion(Battle2A0C90Object5* self);

/**
 * @brief Turn the movement of a motion into the direction an actor faces or walks.
 * @param actor Actor that moves.
 * @param movement Movement to turn.
 * @param unused Not used.
 */
void rotate_movement_to_actor(void* actor, void* movement, void* unused);

/**
 * @brief Look up the joints of an actor's model and create its trails.
 * @param self Actor to set up.
 */
void find_model_joints(Battle2A1390Object4* self);

/**
 * @brief Play the sounds and the dust of an actor's steps, and shake the camera for a heavy one.
 * @param self Actor to update.
 * @param movement Movement of this frame.
 */
void update_actor_footsteps(Battle2A1520Object5* self, void* movement);

/**
 * @brief Let an actor blink, and move its mouth with the voices it plays.
 * @param self Actor to update.
 */
void update_face(BattleActor* self);

/**
 * @brief Look up the blendable face parts of an actor's model.
 * @param self Actor to set up.
 */
void find_face_parts(Battle2A2070Object3* self);

/**
 * @brief Create the aura effect of an actor and keep the shape that touches others.
 * @param self Actor to set up.
 */
void create_actor_aura(Battle2A2190Object2* self);

/**
 * @brief Feed the trails of an attack with the places of their two joints.
 * @param self Actor to update.
 */
void update_trails(Battle2A2220Object5* self);

/**
 * @brief Turn an actor toward another one.
 * @param self Actor to turn.
 * @param target Actor to face.
 * @param ticks Time to turn, 0 to turn at once.
 */
void battle_actor_turn_to_actor(BattleActor* self, BattleActor* target, float ticks);

/**
 * @brief Turn an actor to an angle.
 * @param self Actor to turn.
 * @param angle Angle to face.
 * @param ticks Time to turn, 0 to turn at once.
 */
void turn_actor_to_angle(BattleGiantBatActor* self, float angle, float ticks);

/**
 * @brief Turn an actor to a direction.
 * @param self Actor to turn.
 * @param direction Direction to face.
 * @param ticks Time to turn, 0 to turn at once.
 */
void battle_actor_turn_to(BattleActor* self, void* direction, float ticks);

/**
 * @brief Keep an actor on the ground, slow its knockback down and advance its turn.
 *
 * A landing plays a sound, raises dust and shakes the camera with the force of the fall.
 *
 * @param self Actor to update.
 */
void update_ground_contact(Battle2A2610Object4* self);

#endif
