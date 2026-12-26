#ifndef SO3_OVERLAYS_3253_00_ENEMIES_MASQUE_H
#define SO3_OVERLAYS_3253_00_ENEMIES_MASQUE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

/** Battle object with vtable D_15E180 in main data. */
class BattleMasqueActor : public BattleEnemyActor
{
public:
    BattleMasqueActor();

    virtual ~BattleMasqueActor();

    virtual void update();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void on_model_created();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    virtual void update_skill_5();

    virtual void update_skill_6();

    virtual void update_special_attack_1();

    virtual void start_skill(s32 value0, s32 value1);

    s32 variant;
    s32 replacement_slot;
    s32 replacement_serial;
    s32 replacement_pool;
    void* replacement;
    void* victim;
    float replacement_time;
    float follow_up_delay;
    float victim_alpha;
    float victim_alpha_step;
    u8 unk2fb8[0x8];
};

#endif
