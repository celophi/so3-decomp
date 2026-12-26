#ifndef SO3_OVERLAYS_3454_00_ENEMIES_UNHOLY_TERROR_H
#define SO3_OVERLAYS_3454_00_ENEMIES_UNHOLY_TERROR_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

struct Battle335240Object2;
class BattleUnholyTerrorActor;
class BattleEffect;

/** Battle object with vtable D_165C70 in main data. */
class BattleUnholyTerrorActor : public BattleEnemyActor
{
public:
    BattleUnholyTerrorActor();

    virtual ~BattleUnholyTerrorActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_special_attack_1();

    s32 variant;
    BattleObjectRef<BattleEffect> effect;
    float fade_out_start;
    float fade_out_time;
    float fade_in_start;
    float fade_in_time;
    s32 has_reacted;
    u8 unk2fb8[0x8];
};

/**
 * @brief Take a tenth of the HP or MP of the target and give it to the enemy.
 * @param self Enemy.
 * @param kind Zero for HP, one for MP.
 */
void drain_unholy_terror_target(Battle335240Object2* self, s32 kind);

/**
 * @brief Vanish and appear at another place before the hit.
 * @param self Enemy.
 * @param turns_around Zero to appear behind the target, nonzero to stay and turn around.
 */
void teleport_unholy_terror(BattleUnholyTerrorActor* self, s32 turns_around);

#endif
