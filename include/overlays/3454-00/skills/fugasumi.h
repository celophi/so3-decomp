#ifndef SO3_OVERLAYS_3454_00_SKILLS_FUGASUMI_H
#define SO3_OVERLAYS_3454_00_SKILLS_FUGASUMI_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class Battle2CFD50Object3;
class BattleNelActor;

/** Battle object with vtable D_1608D0 in main data. */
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

/**
 * @brief Stop Fugasumi: release its sounds and end the cloud if it can still hit.
 * @param self Nel.
 */
void stop_fugasumi(BattleNelActor* self);

void update_fugasumi_skill(Battle2CFD50Object3* self);

#endif
