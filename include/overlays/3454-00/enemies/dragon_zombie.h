#ifndef SO3_OVERLAYS_3454_00_ENEMIES_DRAGON_ZOMBIE_H
#define SO3_OVERLAYS_3454_00_ENEMIES_DRAGON_ZOMBIE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class Battle3461A0Object4;
class BattleBreathObject;
class BattleDragonZombieActor;
struct Battle345970Object3;
struct Battle345970Object4;
struct Battle345B10Object3;
struct Battle345B10Object4;
struct Battle345B10Object5;
struct Battle345B10Object6;

/** Battle object with vtable D_167920 in main data. */
class BattleDragonZombieActor : public BattleEnemyActor
{
public:
    BattleDragonZombieActor();

    virtual ~BattleDragonZombieActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_taken(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    s32 variant;
    Battle3461A0Object4* shot_node;
    BattleBreathObject* breath;
    u8 unk2f9c[0x4];
};

/**
 * @brief Attack back in the direction of an attacker.
 * @param self Enemy.
 * @param attacker Actor that hit the enemy.
 */
void splash_dragon_zombie_attacker(Battle345970Object3* self, Battle345970Object4* attacker);

void shoot_dragon_zombie_flight(BattleDragonZombieActor* self, Battle345B10Object3* files, Battle345B10Object4* position, Battle345B10Object5* direction, Battle345B10Object6* rotation, float duration);

#endif
