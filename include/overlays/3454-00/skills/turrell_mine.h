#ifndef SO3_OVERLAYS_3454_00_SKILLS_TURRELL_MINE_H
#define SO3_OVERLAYS_3454_00_SKILLS_TURRELL_MINE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleRogerActor;

/** Battle object with vtable D_160280 in main data. */
class BattleTurrellMineSetup : public BattleEffect
{
public:
    virtual ~BattleTurrellMineSetup();

    virtual void update();
};

#endif
