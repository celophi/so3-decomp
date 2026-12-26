#ifndef SO3_OVERLAYS_3253_00_ENEMIES_SKELETON_WARRIOR_H
#define SO3_OVERLAYS_3253_00_ENEMIES_SKELETON_WARRIOR_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

/** Battle object with vtable D_1621D0 in main data. */
class BattleSkeletonWarriorActor : public BattleEnemyActor
{
public:
    BattleSkeletonWarriorActor();

    virtual ~BattleSkeletonWarriorActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 new_state, u8 previous_state);

    virtual void update_special_attack_1();

    s32 variant;
    u8 unk2f94[0xC];
};

#endif
