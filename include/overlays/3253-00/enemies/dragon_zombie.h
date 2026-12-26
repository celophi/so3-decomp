#ifndef SO3_OVERLAYS_3253_00_ENEMIES_DRAGON_ZOMBIE_H
#define SO3_OVERLAYS_3253_00_ENEMIES_DRAGON_ZOMBIE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class Battle3461A0Object4;
class BattleBreathObject;
class BattleDragonZombieActor;
struct Battle345B10Object3;
class FieldVec4A;
struct Battle345B10Object5;
struct Battle345B10Object6;

/** Battle object with vtable D_161A00 in main data. */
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

    /**
     * @brief Shoot a flying attack.
     * @param files Record numbers of the model and the shape.
     * @param position Start of the flight.
     * @param direction Direction of the flight.
     * @param rotation Rotation.
     * @param duration Life time in ticks.
     */
    void shoot_dragon_zombie_flight(Battle345B10Object3* files, FieldVec4A* position, Battle345B10Object5* direction, Battle345B10Object6* rotation, float duration);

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
void splash_dragon_zombie_attacker(BattleEnemyActor* self, BattleActor* attacker);

#endif
