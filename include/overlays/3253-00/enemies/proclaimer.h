#ifndef SO3_OVERLAYS_3253_00_ENEMIES_PROCLAIMER_H
#define SO3_OVERLAYS_3253_00_ENEMIES_PROCLAIMER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

struct Battle364E70Object7;
class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_165040 in main data. */
class BattleProclaimerActor : public BattleEnemyActor
{
public:
    BattleProclaimerActor();

    virtual ~BattleProclaimerActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_4();

    s32 variant;
    u8 unk2f94[0xC];
    u8 unk2fa0[0x50];
    BattleObjectRef<BattleGeneralAttack> attack;
    BattleObjectRef<BattleEffect> effect;
    BattleObjectRef<BattleEffect> ground_effect;
    float hit_delays[11];
    u8 unk304c[0x4];
};

/**
 * @brief Hit every character within a radius of the effect, each one again only after 30 ticks.
 * @param self Enemy that acts.
 * @param hit_kind Kind of the hit.
 * @param action Action that the hit counts for.
 * @param radius Radius of the area.
 */
void hit_actors_near_proclaimer_effect(Battle364E70Object7* self, s32 hit_kind, s32 action, float radius);

#endif
