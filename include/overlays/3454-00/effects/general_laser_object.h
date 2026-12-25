#ifndef SO3_OVERLAYS_3454_00_EFFECTS_GENERAL_LASER_OBJECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_GENERAL_LASER_OBJECT_H

#include "types.h"

struct Battle3C6640Object;
struct Battle3C6770Object9;
struct Battle3C7DA0Object;
class BattleGeneralLaser;

void* func_003C6640(Battle3C6640Object* self);

/**
 * @brief Show a shock wave in the color of the element where the laser meets the ground, and hit the enemies near it.
 * @param self Laser.
 * @param point Place on the ground.
 */
void explode_laser_on_ground(BattleGeneralLaser* self, Battle3C6770Object9* point);

void* func_003C7DA0(Battle3C7DA0Object* self);

#endif
