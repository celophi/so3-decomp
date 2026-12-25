#ifndef SO3_OVERLAYS_3454_00_ENEMIES_SLIME_H
#define SO3_OVERLAYS_3454_00_ENEMIES_SLIME_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

struct Battle34E280Object7;

/** Battle object with vtable D_1689B0 in main data. */
class BattleSlimeActor : public BattleEnemyActor
{
public:
    BattleSlimeActor();

    virtual ~BattleSlimeActor();

    virtual void update();

    virtual void on_model_created();

    virtual void update_attack();

    virtual void update_skill_1();

    float texture_scroll;
    s32 unk2f94;
    s32 unk2f98;
    s32 variant;
    s32 has_burst;
    u8 unk2fa4[0xC];
};

/**
 * @brief Shoot one ball out of the slime in a level direction, with a tail line.
 * @param self Enemy that acts.
 * @param angle Direction to shoot in.
 * @param action Action that the hit counts for.
 */
void shoot_slime_ball(Battle34E280Object7* self, float angle, s32 action);

#endif
