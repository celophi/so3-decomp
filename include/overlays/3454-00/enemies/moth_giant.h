#ifndef SO3_OVERLAYS_3454_00_ENEMIES_MOTH_GIANT_H
#define SO3_OVERLAYS_3454_00_ENEMIES_MOTH_GIANT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleEffect;
struct Battle32B480Object4;

/** Battle object with vtable D_164FB0 in main data. */
class BattleMothGiantActor : public BattleEnemyActor
{
public:
    BattleMothGiantActor();

    virtual ~BattleMothGiantActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    s32 variant;
    s32 emitter_node;
    s32 emitter_node2;
    s32 skill_emitter_node;
    BattleObjectRef<BattleEffect> skill_effect;
    float hit_delays[0xB];
    u8 unk2fdc[0x4];
};

/**
 * @brief Shoot forward, turned by an angle.
 * @param self Enemy.
 * @param yaw_offset Angle to the side in radians.
 * @param hit_value Value handed to the flight.
 * TODO: My guess is that hit_value is the reach or the speed of the shot.
 */
void shoot_moth_giant_flight(Battle32B480Object4* self, float yaw_offset, float hit_value);

#endif
