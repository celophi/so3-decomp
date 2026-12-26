#ifndef SO3_OVERLAYS_3253_00_INTERFACE_CAMERA_MODES_H
#define SO3_OVERLAYS_3253_00_INTERFACE_CAMERA_MODES_H

#include "types.h"

struct Battle24A5B0Object;
struct Battle251B00Object;
struct Battle24AD50Object3;
struct Battle24B3A0Object2;
struct Battle24B930Object2;
struct Battle24BFB0Object2;
struct Battle24C1D0Object;
struct Battle24CBA0Object;
struct Battle24CE20Object3;
struct Battle24D4E0Object2;
struct Battle24D7A0Object;
struct Battle24D940Object2;
struct Battle24DBF0Object3;
struct Battle24E280Object2;
struct Battle24EB80Object;
struct Battle24F580Object2;

/**
 * @brief Run the camera's current mode, then move the camera towards the goals the mode has set.
 * @param self Battle camera.
 */
void update_camera_mode(Battle24A5B0Object* self);

/**
 * @brief Let the second controller switch a free camera on and off and fly it around.
 * The directional buttons and two shoulder buttons move the point the camera looks at, or the camera itself while Start is held.
 * @param self Battle camera.
 */
void move_free_camera(Battle251B00Object* self);

/**
 * @brief Battle introduction that starts low behind the enemies and sweeps back to an overview of them.
 * @param self Battle camera.
 */
void update_intro_sweep(Battle24AD50Object3* self);

/**
 * @brief Battle introduction that starts far away and flies in to the enemies. Used for encounter kind 1.
 * @param self Battle camera.
 */
void update_intro_fly_in(Battle24B3A0Object2* self);

/**
 * @brief Battle introduction that starts behind the enemies and backs away in a straight line until all of them are visible.
 * Used for encounter kind 3. A versus battle would frame both sides.
 * @param self Battle camera.
 */
void update_intro_pull_back(Battle24B930Object2* self);

/**
 * @brief Run the battle introduction, then make all actors visible and hand over to the normal camera.
 * @param self Battle camera.
 */
void update_intro_camera(Battle24BFB0Object2* self);

/**
 * @brief Show one actor from close by, using the shot chosen for the victory pose or the level up.
 * @param self Battle camera.
 */
void update_closeup_camera(Battle24C1D0Object* self);

/**
 * @brief Look straight down at a fallen party member and rise slowly while rolling.
 * @param self Battle camera.
 */
void update_defeat_camera(Battle24CBA0Object* self);

/**
 * @brief Keep all actors of the chosen side on the screen, as versus battles do.
 * @param self Battle camera.
 */
void update_group_camera(Battle24CE20Object3* self);

/**
 * @brief Look at the followed actor from close by, as when the battle menu is open.
 * @param self Battle camera.
 */
void update_near_camera(Battle24D4E0Object2* self);

/**
 * @brief Follow the actor from far away at a fixed angle, as when nothing happens or the party escapes.
 * @param self Battle camera.
 */
void update_far_camera(Battle24D7A0Object* self);

/**
 * @brief Watch the followed actor from high up while swinging slowly from side to side. Used by a long skill and a spell.
 * @param self Battle camera.
 */
void update_swinging_camera(Battle24D940Object2* self);

/**
 * @brief Follow the controlled actor and look ahead in the direction it moves.
 * Distance and pitch depend on the player's camera settings.
 * @param self Battle camera.
 */
void update_follow_camera(Battle24DBF0Object3* self);

/**
 * @brief Show the followed actor and its target, turning sideways to the line between them.
 * @param self Battle camera.
 */
void update_target_camera(Battle24E280Object2* self);

/**
 * @brief Keep the acting actor, its target and the focus position on the screen during a skill or a spell.
 * @param self Battle camera.
 */
void update_action_camera(Battle24EB80Object* self);

void* construct_battle_camera(Battle24F580Object2* self, void* display);

#endif
