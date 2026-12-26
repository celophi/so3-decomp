#ifndef SO3_OVERLAYS_3454_00_ENEMIES_PETRIFYING_GAS_H
#define SO3_OVERLAYS_3454_00_ENEMIES_PETRIFYING_GAS_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_emitters.h"

struct Battle315DD0Object3;

class Battle315670Object10;
struct Battle315670Object6;

/** Cloud of gas that petrifies the actors in it, with vtable D_1636C0 in main data. */
class BattlePetrifyingGas : public BattlePooledEffect
{
public:
    virtual ~BattlePetrifyingGas();

    /** Update the gas once per frame: grow, hold and fade its four clouds and hit the actors inside them, each one */
    virtual void update();

    /** Create the particles the gas puts at random places in its clouds. */
    virtual s32 create();

    u8 unk28[0x40];
    float unk68[11];
    Battle315670Object10* unk94;
    Battle315670Object6* unk98;
    s32 unk9c;
};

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
