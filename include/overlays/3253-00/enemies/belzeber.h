#ifndef SO3_OVERLAYS_3253_00_ENEMIES_BELZEBER_H
#define SO3_OVERLAYS_3253_00_ENEMIES_BELZEBER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

struct Battle32E520Object6;
class BattleEffect;

/** Battle object with vtable D_15F690 in main data. */
class BattleBelzeberActor : public BattleEnemyActor
{
public:
    BattleBelzeberActor();

    virtual ~BattleBelzeberActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    s32 variant;
    BattleObjectRef<BattleEffect> effect;
    u8 unk2fa4[0xC];
};

/**
 * @brief Take a tenth of the HP or MP of every opponent and give it to the enemy.
 * @param self Enemy.
 * @param kind Zero for HP, one for MP.
 */
void drain_all_opponents(Battle32E520Object6* self, s32 kind);

#endif
