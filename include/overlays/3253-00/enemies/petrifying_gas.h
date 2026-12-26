#ifndef SO3_OVERLAYS_3253_00_ENEMIES_PETRIFYING_GAS_H
#define SO3_OVERLAYS_3253_00_ENEMIES_PETRIFYING_GAS_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

struct Battle315DD0Object3;

/**
 * @brief Create the next cloud of the gas 250 in front of the mouth.
 * @param self The gas.
 */
void add_petrifying_gas_cloud(Battle315DD0Object3* self);

/**
 * @brief Set the gas up with no clouds and all timers at zero.
 * @param memory Memory of the new object.
 * @return The object.
 */
s32 construct_petrifying_gas(void* memory);

#endif
