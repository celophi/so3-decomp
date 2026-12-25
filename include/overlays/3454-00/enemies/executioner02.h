#ifndef SO3_OVERLAYS_3454_00_ENEMIES_EXECUTIONER02_H
#define SO3_OVERLAYS_3454_00_ENEMIES_EXECUTIONER02_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_1677D0 in main data. */
class BattleExecutioner02Actor : public BattleEnemyActor
{
public:
    BattleExecutioner02Actor();

    virtual ~BattleExecutioner02Actor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    s32 variant;
    u8 unk2f94[0xC];
    FieldVec4A aim_position;
    BattleObjectRef<BattleGeneralAttack> attack;
    BattleObjectRef<BattleEffect> marker_effect;
    s32 sound_handles[2];
    u8 unk2fd8[0x8];
};

#endif
