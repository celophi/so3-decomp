#ifndef SO3_OVERLAYS_3454_00_ENEMIES_EARTH_PLUTO_H
#define SO3_OVERLAYS_3454_00_ENEMIES_EARTH_PLUTO_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleBreathObject;
struct Battle35EDF0Object3;

/** Battle object with vtable D_16A620 in main data. */
class BattleEarthPlutoActor : public BattleEnemyActor
{
public:
    BattleEarthPlutoActor();

    virtual ~BattleEarthPlutoActor();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_approach();

    virtual void update_skill_1();

    virtual void update_skill_2();

    BattleBreathObject* breath;
    BattleBreathObject* hit_breath;
    Battle35EDF0Object3* ground_attack;
    u8 unk2f9c[0x4];
};

/**
 * @brief Make the attack in front of the enemy that spreads in three hit windows.
 * @param enemy Address of the enemy.
 */
void create_earth_pluto_ground_attack(s32 enemy);

#endif
