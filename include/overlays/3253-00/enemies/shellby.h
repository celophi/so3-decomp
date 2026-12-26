#ifndef SO3_OVERLAYS_3253_00_ENEMIES_SHELLBY_H
#define SO3_OVERLAYS_3253_00_ENEMIES_SHELLBY_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleBreathObject;
class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_163A20 in main data. */
class BattleShellbyActor : public BattleEnemyActor
{
public:
    BattleShellbyActor();

    virtual ~BattleShellbyActor();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    BattleBreathObject* breath;
    BattleObjectRef<BattleEffect> effect;
    BattleObjectRef<BattleGeneralAttack> attack;
    u8 unk2fb4[0xC];
};

#endif
