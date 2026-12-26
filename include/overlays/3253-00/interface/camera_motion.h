#ifndef SO3_OVERLAYS_3253_00_INTERFACE_CAMERA_MOTION_H
#define SO3_OVERLAYS_3253_00_INTERFACE_CAMERA_MOTION_H

#include "types.h"

struct Battle248220Object2;
struct Battle2484F0Object;
struct Battle2485E0Object;
struct Battle2485E0Object2;
struct Battle2488C0Object;
struct Battle248AA0Object;
struct Battle249180Object;
struct Battle2492C0Object6;
struct Battle249480Object2;
struct Battle249480Object3;
class Battle249560Object;
struct Battle249620Object;
struct Battle249640Object;
struct Battle2497F0Object2;
struct Battle249820Object2;
struct Battle249AD0Object;
struct Battle249C70Object3;
struct Battle24A140Object;
class BattleActor;
struct BattleCamera;

/**
 * @brief Show a dying boss: first together with the player, then past a player's shoulder, then from the front while turning.
 * @param self Battle camera.
 */
void update_boss_dying_camera(Battle248220Object2* self);

/**
 * @brief Turn the camera's yaw towards its goal, slowly at first when the goal is far away.
 * @param self Battle camera.
 */
void turn_camera_to_goal(Battle2484F0Object* self);

/**
 * @brief Place the camera's goal so that a near actor and a far actor sit at given places on the screen.
 * @param self Battle camera.
 * @param near Actor close to the camera.
 * @param far Actor further away.
 * @param width Part of the screen width the near actor fills.
 * @param near_side Sideways place of the near actor, 0 for the middle.
 * @param far_side Sideways place of the far actor, 0 for the middle.
 * @param near_height Part of the near actor's height the camera sits at.
 * @param far_height Part of the far actor's height the camera looks at.
 */
void frame_two_actors(Battle2485E0Object* self, Battle2485E0Object2* near, Battle2485E0Object2* far, float width, float near_side, float far_side, float near_height, float far_height);

/**
 * @brief Place the camera's goal around an actor at the current yaw, far enough away to fit the actor's height.
 * @param self Battle camera.
 * @param actor Actor to look at.
 * @param preset Entry of the pitch and distance tables.
 */
void place_camera_around_actor(Battle2488C0Object* self, BattleActor* actor, s32 preset);

/**
 * @brief Place the camera's goal so that both actors of a boss defeat shot fit on the screen.
 * @param self Battle camera.
 * @param tilt_offset Pitch added to the computed one, in degrees.
 * @param margin Extra width kept around the actors; 1 adds 45 percent.
 */
void frame_closeup_actors(Battle248AA0Object* self, float tilt_offset, float margin);

/**
 * @brief Collect the players a boss defeat shot can show, starting with the one that ended the battle.
 * @param self Battle camera.
 */
void collect_closeup_players(Battle249180Object* self);

/**
 * @brief Switch the battle camera to another mode and load the mode's delays and speeds.
 * Versus battles, the player's camera setting and an escape can change or block the request.
 * @param self Battle camera.
 */
void set_camera_mode(Battle2492C0Object6* self, s32 value, s32 value2);

/**
 * @brief Shake the battle camera, unless a longer shake is running.
 * @param self Battle camera.
 */
void start_battle_camera_shake(BattleCamera* self, Battle249480Object2* object, Battle249480Object3* object2, float amount, float amount2);

/**
 * @brief Shake the battle camera from the place of a node.
 * @param self Battle camera.
 */
void start_battle_camera_shake_at(void* self, void* object, Battle249560Object* object2, float amount, float amount2);

/**
 * @brief Let the camera follow an actor.
 * @param self Battle camera.
 * @param actor Actor to follow; null keeps the current one.
 */
void set_camera_actor(Battle249620Object* self, s32 actor);

/**
 * @brief Let the camera follow an actor if it is the controlled one, or a standing one during an escape.
 * @param self Battle camera.
 */
void follow_actor_with_camera(Battle249640Object* self, BattleActor* object);

/**
 * @brief Choose what the action camera shows and turn it sideways to the line between the actor and its subject.
 * @param self Battle camera.
 * @param uses_focus_position Nonzero to aim at the focus position, 0 to aim at the actor's target.
 * @param framed_objects Bit 0 keeps the target on the screen, bit 1 the focus position.
 * @param added_distance Distance added to the computed one.
 */
void set_camera_framing(BattleCamera* self, s32 uses_focus_position, s32 framed_objects, float added_distance);

/**
 * @brief Give the action camera a place to keep on the screen.
 * @param self Battle camera.
 * @param position Center of the place; null keeps the current one.
 * @param shape 1 for an upright cylinder, otherwise a sphere.
 * @param radius Radius of the place.
 * @param height Height of the cylinder.
 */
void set_camera_focus(BattleCamera* self, Battle2497F0Object2* position, s8 shape, float radius, float height);

/**
 * @brief Measure the area the standing actors cover: its center, width, depth, top and bottom.
 * @param self Battle camera.
 * @param side 0 for all actors, 1 for the players or 2 for the enemies.
 * @param yaw Degrees to turn the positions by before measuring.
 * @param pivot_x X of the point to turn around.
 * @param pivot_z Z of the point to turn around.
 */
void measure_fighter_bounds(Battle249820Object2* self, s32 side, float yaw, float pivot_x, float pivot_z);

/**
 * @brief Move the camera's distance scale and its roll towards their goals.
 * @param self Battle camera.
 */
void move_camera_scale_and_roll(Battle249AD0Object* self);

/**
 * @brief Move the camera's position and target towards their goals, limited by the current speed.
 * @param self Battle camera.
 */
void move_camera_to_goal(Battle249C70Object3* self);

/**
 * @brief Move the camera's goal around or over parts of the stage that block the view of the followed actor.
 * @param self Battle camera.
 */
void avoid_camera_obstacles(Battle24A140Object* self);

#endif
