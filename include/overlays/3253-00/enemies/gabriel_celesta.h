#ifndef SO3_OVERLAYS_3253_00_ENEMIES_GABRIEL_CELESTA_H
#define SO3_OVERLAYS_3253_00_ENEMIES_GABRIEL_CELESTA_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

struct Battle319840Object13;
class BattleScreenFade;
class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_15DD50 in main data. */
class BattleGabrielCelestaActor : public BattleEnemyActor
{
public:
    BattleGabrielCelestaActor();

    virtual ~BattleGabrielCelestaActor();

    virtual void update();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    u8 unk2f90[0x4];
    BattleObjectRef<BattleGeneralAttack> attack;
    BattleObjectRef<BattleEffect> skill_effect;
    s32 has_caught_actor;
    BattleScreenFade* screen_fade;
    s16 screen_fade_slot;
    s16 screen_fade_pool;
    Battle319840Object13* caught_actor;
    s32 first_sound_nodes[3];
    s32 second_sound_nodes[3];
    BattleSequencer* skill_sequencer;
};

#endif
