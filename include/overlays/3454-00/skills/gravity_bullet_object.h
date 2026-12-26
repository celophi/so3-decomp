#ifndef SO3_OVERLAYS_3454_00_SKILLS_GRAVITY_BULLET_OBJECT_H
#define SO3_OVERLAYS_3454_00_SKILLS_GRAVITY_BULLET_OBJECT_H

#include "types.h"

class BattleGravityBulletEffect;

/**
 * @brief Show two spreading rings where the gravity bullet starts, turned in the direction of its flight.
 * @param bullet Gravity bullet.
 */
void create_gravity_bullet_rings(BattleGravityBulletEffect* bullet);

#endif
