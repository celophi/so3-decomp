#ifndef SO3_OVERLAYS_3454_00_INTERFACE_ENEMY_INTRO_CAMERA_H
#define SO3_OVERLAYS_3454_00_INTERFACE_ENEMY_INTRO_CAMERA_H

#include "types.h"

struct Battle244BB0Object3;
struct Battle245030Object4;
struct Battle245610Object2;
struct Battle2458F0Object5;
struct Battle245E50Object4;
struct Battle2462E0Object5;
struct Battle2467F0Object;
struct Battle247670Object3;
struct Battle247A00Object;
struct Battle247B30Object3;

/**
 * @brief Enemy introduction shot that starts high on one side of the enemy and swings around to a low view from the other.
 * @param self Battle camera.
 */
void update_enemy_shot_swing(Battle244BB0Object3* self);

/**
 * @brief Enemy introduction shot from very far away that pans sideways past the enemy while the target sways a little.
 * @param self Battle camera.
 */
void update_enemy_shot_far_pan(Battle245030Object4* self);

/**
 * @brief Enemy introduction shot that drops from high above to a low view of the enemy's front.
 * @param self Battle camera.
 */
void update_enemy_shot_descent(Battle245610Object2* self);

/**
 * @brief Enemy introduction shot that first shows the enemy from the side, then looks past it at a player.
 * @param self Battle camera.
 */
void update_enemy_shot_face_player(Battle2458F0Object5* self);

/**
 * @brief Enemy introduction shot that shows two enemies, one near the camera and one behind it.
 * @param self Battle camera.
 */
void update_enemy_shot_pair(Battle245E50Object4* self);

/**
 * @brief Enemy introduction shot that rises from the enemy's feet to its head.
 * @param self Battle camera.
 */
void update_enemy_shot_rise(Battle2462E0Object5* self);

/**
 * @brief Enemy introduction shot that cuts between several close views and ends by zooming out from the head.
 * @param self Battle camera.
 */
void update_enemy_shot_cuts(Battle2467F0Object* self);

/**
 * @brief Enemy introduction shot that moves around the enemy's front from a close view to a wider one.
 * @param self Battle camera.
 */
void update_enemy_shot_turn(Battle247670Object3* self);

/**
 * @brief Aim at the upper body of the introduced enemy, reset the camera's delays and speeds and work out the distance at which the enemy fits the screen.
 * @param self Battle camera.
 */
void start_enemy_shot(Battle247A00Object* self);

/**
 * @brief Introduce an enemy: pick a shot by the enemy's id, size and the number of enemies, then run it until it ends.
 * @param self Battle camera.
 */
void update_enemy_shot(Battle247B30Object3* self);

#endif
