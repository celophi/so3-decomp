#ifndef SO3_OVERLAYS_3454_00_ENEMIES_MECHAFLY_H
#define SO3_OVERLAYS_3454_00_ENEMIES_MECHAFLY_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

struct Battle334570Object4;
class FieldVec4A;
class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_165B20 in main data. */
class BattleMechaflyActor : public BattleEnemyActor
{
public:
    BattleMechaflyActor();

    virtual ~BattleMechaflyActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    s32 variant;
    BattleObjectRef<BattleGeneralAttack> attack;
    BattleObjectRef<BattleEffect> flame_effect;
    s32 sound_handle;
    float hit_delays[1];
    u8 unk2fbc[0x34];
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
void hit_actors_near_mechafly_point(Battle334570Object4* self, FieldVec4A* center, float radius);

#endif
