#ifndef SO3_OVERLAYS_3454_00_ENEMIES_GIANT_VIPER_H
#define SO3_OVERLAYS_3454_00_ENEMIES_GIANT_VIPER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

class LibTransform;

class BattleBreathObject;
class BattleGeneralAttack;

/** Battle object with vtable D_164B10 in main data. */
class BattleGiantViperActor : public BattleEnemyActor
{
public:
    BattleGiantViperActor();

    virtual ~BattleGiantViperActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    s32 variant;
    BattleBreathObject* breath;
    LibTransform* attack_node;
    s32 breath_node;
    BattleObjectRef<BattleGeneralAttack> attack;
    BattleSequencer* skill_sequencer;
    s32 sound_handle;
    u8 unk2fb8[0x8];
};

#endif
