#ifndef SO3_OVERLAYS_3253_00_SKILLS_ADRAY_H
#define SO3_OVERLAYS_3253_00_SKILLS_ADRAY_H

#include "types.h"
#include "overlays/3454-00/battle_player_actor.h"

/** Battle object with vtable D_15CD10 in main data. The ninth party member has no class of its own yet. */
class BattleAdrayActor : public BattlePlayerActor
{
public:
    BattleAdrayActor()
    {
    }

    virtual ~BattleAdrayActor();

    virtual void update();
};

#endif
