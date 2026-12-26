#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_MOVEMENT_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_CHARACTER_MOVEMENT_H

#include "types.h"

class BattleActor;
class FieldVec4A;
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
 * @brief Move an actor along the path to its destination.
 *
 * The path state becomes 0 while it goes on, 1 on arrival and 2 when there is no way.
 *
 * @param self Actor to move.
 * @param movement Movement of the motion in this frame.
 * @param position_out Receives the destination.
 */
void follow_path(BattleActor* self, FieldVec4A* movement, FieldVec4A* position_out);

/**
 * @brief Set up the path of an actor inside the limits of the stage.
 * @param self Actor to set up.
 */
void set_up_ground_path(Battle29FB00Object* self);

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
 * @brief Keep an actor on the ground, slow its knockback down and advance its turn.
 *
 * A landing plays a sound, raises dust and shakes the camera with the force of the fall.
 *
 * @param self Actor to update.
 */
void update_ground_contact(Battle2A2610Object4* self);

#endif
