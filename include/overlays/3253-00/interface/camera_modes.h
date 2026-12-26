#ifndef SO3_OVERLAYS_3253_00_INTERFACE_CAMERA_MODES_H
#define SO3_OVERLAYS_3253_00_INTERFACE_CAMERA_MODES_H

#include "types.h"
#include "overlays/3454-00/battle_camera.h"

class BattleCamera;
class BattleCamera;
class BattleCamera;
class BattleCamera;
class BattleCamera;
class BattleCamera;
class BattleCamera;
class BattleCamera;
class BattleCamera;
class BattleCamera;
class BattleCamera;
class BattleCamera;
class BattleCamera;
class BattleCamera;

/**
 * @brief Run the camera's current mode, then move the camera towards the goals the mode has set.
 * @param self Battle camera.
 */
void update_camera_mode(BattleCamera* self);

/**
 * @brief Let the second controller switch a free camera on and off and fly it around.
 * The directional buttons and two shoulder buttons move the point the camera looks at, or the camera itself while Start is held.
 * @param self Battle camera.
 */
void move_free_camera(BattleCamera* self);

/**
 * @brief Battle introduction that starts low behind the enemies and sweeps back to an overview of them.
 * @param self Battle camera.
 */
void update_intro_sweep(BattleCamera* self);

/**
 * @brief Battle introduction that starts far away and flies in to the enemies. Used for encounter kind 1.
 * @param self Battle camera.
 */
void update_intro_fly_in(BattleCamera* self);

/**
 * @brief Battle introduction that starts behind the enemies and backs away in a straight line until all of them are visible.
 * Used for encounter kind 3. A versus battle would frame both sides.
 * @param self Battle camera.
 */
void update_intro_pull_back(BattleCamera* self);

/**
 * @brief Run the battle introduction, then make all actors visible and hand over to the normal camera.
 * @param self Battle camera.
 */
void update_intro_camera(BattleCamera* self);

/**
 * @brief Show one actor from close by, using the shot chosen for the victory pose or the level up.
 * @param self Battle camera.
 */
void update_closeup_camera(BattleCamera* self);

/**
 * @brief Look straight down at a fallen party member and rise slowly while rolling.
 * @param self Battle camera.
 */
void update_defeat_camera(BattleCamera* self);

/**
 * @brief Keep all actors of the chosen side on the screen, as versus battles do.
 * @param self Battle camera.
 */
void update_group_camera(BattleCamera* self);

/**
 * @brief Look at the followed actor from close by, as when the battle menu is open.
 * @param self Battle camera.
 */
void update_near_camera(BattleCamera* self);

/**
 * @brief Follow the actor from far away at a fixed angle, as when nothing happens or the party escapes.
 * @param self Battle camera.
 */
void update_far_camera(BattleCamera* self);

/**
 * @brief Watch the followed actor from high up while swinging slowly from side to side. Used by a long skill and a spell.
 * @param self Battle camera.
 */
void update_swinging_camera(BattleCamera* self);

/**
 * @brief Follow the controlled actor and look ahead in the direction it moves.
 * Distance and pitch depend on the player's camera settings.
 * @param self Battle camera.
 */
void update_follow_camera(BattleCamera* self);

/**
 * @brief Show the followed actor and its target, turning sideways to the line between them.
 * @param self Battle camera.
 */
void update_target_camera(BattleCamera* self);

/**
 * @brief Keep the acting actor, its target and the focus position on the screen during a skill or a spell.
 * @param self Battle camera.
 */
void update_action_camera(BattleCamera* self);

#endif
