#ifndef SO3_OVERLAYS_3454_00_ENEMIES_WILL_O_WISP_H
#define SO3_OVERLAYS_3454_00_ENEMIES_WILL_O_WISP_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleGeneralAttack;
class BattleModelEffect;

/** Battle object with vtable D_164870 in main data. */
class BattleWillOWispActor : public BattleEnemyActor
{
public:
    BattleWillOWispActor();

    virtual ~BattleWillOWispActor();

    virtual void update();

    virtual void on_model_created();

    virtual void update_appearance();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    s32 variant;
    BattleObjectRef<BattleModelEffect> body_effect;
    BattleObjectRef<BattleModelEffect> burst_effect;
    BattleObjectRef<BattleGeneralAttack> attack;
    void* color_tracks;
    s32 unk2fc8[3];
    void* body_node;
    s32 body_emitter_node;
    s32 effect_emitter_node;
    s32 effect_emitter_node2;
    float color_time;
    float unk2fe8;
    s32 sound_handles[2];
    u8 unk2ff4[0xC];
};

#endif
