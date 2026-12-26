#ifndef SO3_OVERLAYS_3253_00_ENEMIES_ROBINWIND_H
#define SO3_OVERLAYS_3253_00_ENEMIES_ROBINWIND_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleGeneralAttack;
class BattleRobinwindActor;
struct Battle323900Object7;

/** Battle object with vtable D_15E680 in main data. */
class BattleRobinwindActor : public BattleEnemyActor
{
public:
    BattleRobinwindActor();

    virtual ~BattleRobinwindActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    s32 variant;
    BattleObjectRef<BattleGeneralAttack> ground_attack;
    BattleObjectRef<BattleGeneralAttack> forward_attack;
    u8 unk2fb4[0xC];
    FieldVec4A aim_position;
    s32 sound_handle;
    u8 is_forward_attack_running;
    u8 unk2fd5[0xB];
};

/**
 * @brief Shoot at the aimed place, with a trail.
 * @param self Enemy.
 * @param files Record numbers of the model and the shape.
 * @param unused Unused.
 * @param duration Life time in ticks.
 */
void shoot_robinwind_flight(BattleRobinwindActor* self, Battle323900Object7* files, float unused, float duration);

#endif
