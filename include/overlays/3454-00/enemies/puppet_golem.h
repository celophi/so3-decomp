#ifndef SO3_OVERLAYS_3454_00_ENEMIES_PUPPET_GOLEM_H
#define SO3_OVERLAYS_3454_00_ENEMIES_PUPPET_GOLEM_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_166E10 in main data. */
class BattlePuppetGolemActor : public BattleEnemyActor
{
public:
    BattlePuppetGolemActor();

    virtual ~BattlePuppetGolemActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_skill_1();

    virtual void begin_skill(s32 value0);

    s32 variant;
    BattleObjectRef<BattleGeneralAttack> attack;
    BattleObjectRef<BattleEffect> unk2fa4;
    u8 unk2fb4[0xC];
    FieldVec4A attack_position;
    u8 unk2fd0[0x10];
};

/**
 * @brief Look for an actor near the enemy.
 * @param self Enemy.
 * @param search_kind Zero for one of its own side that it touches, one for an opponent within 300 units.
 * @return The actor, or zero if there is none.
 */
s32 find_actor_near_puppet_golem(BattlePuppetGolemActor* self, s32 search_kind);

#endif
