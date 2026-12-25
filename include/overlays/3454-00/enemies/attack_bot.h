#ifndef SO3_OVERLAYS_3454_00_ENEMIES_ATTACK_BOT_H
#define SO3_OVERLAYS_3454_00_ENEMIES_ATTACK_BOT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

struct Battle333280Object4;
struct Battle333280Object5;
class Battle3343C0Object;
class BattleEffect;

/** Battle object with vtable D_1659D0 in main data. */
class BattleAttackBotActor : public BattleEnemyActor
{
public:
    BattleAttackBotActor();

    virtual ~BattleAttackBotActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    s32 variant;
    BattleObjectRef<BattleEffect> right_flame;
    BattleObjectRef<BattleEffect> left_flame;
    s32 sound_handle;
    Battle3343C0Object* colored_node;
    float color_time;
    u8 hit_delays[0x30];
};

/**
 * @brief Hit every opponent near a point.
 *
 * Each one can be hit again only after a delay.
 *
 * @param self Enemy.
 * @param center Center of the area.
 * @param radius Radius of the area.
 */
void hit_actors_near_attack_bot_point(Battle333280Object4* self, Battle333280Object5* center, float radius);

/**
 * @brief Keep both flames at their joints.
 * @param self Enemy.
 * @param can_hit Nonzero to let the flames hit.
 */
void update_attack_bot_flames(BattleAttackBotActor* self, s32 can_hit);

#endif
