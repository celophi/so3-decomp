#ifndef SO3_OVERLAYS_3454_00_ENEMIES_CHAMELEON_H
#define SO3_OVERLAYS_3454_00_ENEMIES_CHAMELEON_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleBreathObject;
class BattleGeneralAttack;

/** Battle object with vtable D_168860 in main data. */
class BattleChameleonActor : public BattleEnemyActor
{
public:
    BattleChameleonActor();

    virtual ~BattleChameleonActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    virtual void update_special_attack_1();

    s32 variant;
    BattleBreathObject* breath;
    float opacity;
    float target_opacity;
    float hidden_time;
    BattleObjectRef<BattleGeneralAttack> attack;
    u8 wants_idle_skill;
    u8 unk2fb5[0x3];
    float idle_skill_delay;
    u8 unk2fbc[0x4];
};

#endif
