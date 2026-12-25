#ifndef SO3_OVERLAYS_3454_00_ENEMIES_TUTORIAL_ENEMY_H
#define SO3_OVERLAYS_3454_00_ENEMIES_TUTORIAL_ENEMY_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/enemies/berserker.h"

/** Battle object with vtable D_16AB60 in main data. */
class BattleTutorialEnemyActor : public BattleBerserkerActor
{
public:
    BattleTutorialEnemyActor();

    virtual ~BattleTutorialEnemyActor();

    virtual void update();

    virtual void choose_behavior();
};

#endif
