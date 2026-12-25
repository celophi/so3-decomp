#ifndef SO3_OVERLAYS_3454_00_SKILLS_TURRELL_MINE_H
#define SO3_OVERLAYS_3454_00_SKILLS_TURRELL_MINE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

struct Battle2C3D50Object3;
class Battle2C40C0Object5;
class BattleRogerActor;

/** Battle object with vtable D_160280 in main data. */
class BattleTurrellMineSetup : public BattleEffect
{
public:
    virtual ~BattleTurrellMineSetup();

    virtual void update();
};

/**
 * @brief Stop the ability and let its setup effect finish.
 * @param self Roger.
 */
void stop_turrell_mine(BattleRogerActor* self);

void drop_turrell_mines(Battle2C3D50Object3* self);

/**
 * @brief Update the ability that prepares the mines. The level decides how many there are and how fast they are dropped.
 * @param self Roger.
 */
void update_turrell_mine_skill(Battle2C40C0Object5* self);

#endif
