#ifndef SO3_OVERLAYS_3454_00_ENEMIES_SOOTIE_H
#define SO3_OVERLAYS_3454_00_ENEMIES_SOOTIE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleGeneralAttack;

/** Battle object with vtable D_1664E0 in main data. */
class BattleSootieActor : public BattleEnemyActor
{
public:
    BattleSootieActor();

    virtual ~BattleSootieActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void start_skill(s32 value0, s32 value1);

    s32 variant;
    BattleObjectRef<BattleGeneralAttack> self_destruct_attack;
    BattleObjectRef<BattleGeneralAttack> attack;
    s32 sound_handle;
    u8 unk2fb8[0x8];
};

#endif
