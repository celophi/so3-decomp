#ifndef SO3_OVERLAYS_3253_00_SKILLS_FUGASUMI_H
#define SO3_OVERLAYS_3253_00_SKILLS_FUGASUMI_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleNelActor;

/** Battle object with vtable D_15BEE0 in main data. */
class BattleFugasumiEffect : public BattleEffect
{
public:
    BattleFugasumiEffect()
    {
        state = 0;
    }

    virtual ~BattleFugasumiEffect();

    virtual void update();
};

#endif
