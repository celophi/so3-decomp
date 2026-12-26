#ifndef SO3_OVERLAYS_3253_00_SKILLS_TURRELL_MINE_H
#define SO3_OVERLAYS_3253_00_SKILLS_TURRELL_MINE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleRogerActor;

/** Battle object with vtable D_15B8B0 in main data. */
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

/**
 * @brief Drop the mines one after the other while Roger moves, and end the ability three seconds after the last one.
 * @param self Roger.
 */
void drop_turrell_mines(BattleRogerActor* self);

/**
 * @brief Update the ability that prepares the mines. The level decides how many there are and how fast they are dropped.
 * @param self Roger.
 */
void update_turrell_mine_skill(BattleRogerActor* self);

#endif
