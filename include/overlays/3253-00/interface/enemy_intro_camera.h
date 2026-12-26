#ifndef SO3_OVERLAYS_3253_00_INTERFACE_ENEMY_INTRO_CAMERA_H
#define SO3_OVERLAYS_3253_00_INTERFACE_ENEMY_INTRO_CAMERA_H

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
/**
 * @brief Enemy introduction shot that starts high on one side of the enemy and swings around to a low view from the other.
 * @param self Battle camera.
 */
void update_enemy_shot_swing(BattleCamera* self);

/**
 * @brief Enemy introduction shot from very far away that pans sideways past the enemy while the target sways a little.
 * @param self Battle camera.
 */
void update_enemy_shot_far_pan(BattleCamera* self);

/**
 * @brief Enemy introduction shot that drops from high above to a low view of the enemy's front.
 * @param self Battle camera.
 */
void update_enemy_shot_descent(BattleCamera* self);

/**
 * @brief Enemy introduction shot that first shows the enemy from the side, then looks past it at a player.
 * @param self Battle camera.
 */
void update_enemy_shot_face_player(BattleCamera* self);

/**
 * @brief Enemy introduction shot that shows two enemies, one near the camera and one behind it.
 * @param self Battle camera.
 */
void update_enemy_shot_pair(BattleCamera* self);

/**
 * @brief Enemy introduction shot that rises from the enemy's feet to its head.
 * @param self Battle camera.
 */
void update_enemy_shot_rise(BattleCamera* self);

/**
 * @brief Enemy introduction shot that cuts between several close views and ends by zooming out from the head.
 * @param self Battle camera.
 */
void update_enemy_shot_cuts(BattleCamera* self);

/**
 * @brief Enemy introduction shot that moves around the enemy's front from a close view to a wider one.
 * @param self Battle camera.
 */
void update_enemy_shot_turn(BattleCamera* self);

/**
 * @brief Aim at the upper body of the introduced enemy, reset the camera's delays and speeds and work out the distance at which the enemy fits the screen.
 * @param self Battle camera.
 */
void start_enemy_shot(BattleCamera* self);

/**
 * @brief Introduce an enemy: pick a shot by the enemy's id, size and the number of enemies, then run it until it ends.
 * @param self Battle camera.
 */
void update_enemy_shot(BattleCamera* self);

#endif
