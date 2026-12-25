#ifndef SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_SOPHIA_H
#define SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_SOPHIA_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleEffect;
class BattleEnemySophiaActor;
class BattleGeneralAttack;

/** Battle object with vtable D_162BB0 in main data. */
class BattleEnemySophiaActor : public BattleEnemyActor
{
public:
    BattleEnemySophiaActor();

    virtual ~BattleEnemySophiaActor();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    virtual void update_skill_5();

    virtual void update_skill_6();

    BattleEffectHandle<BattleEffect> magic_effect;
    BattleEffectHandle<BattleEffect> unk2f9c;
    BattleEffectHandle<BattleEffect> unk2fa8;
    BattleEffectHandle<BattleEffect> unk2fb4;
    BattleEffectHandle<BattleGeneralAttack> swing_attack;
    BattleEffectHandle<BattleEffect> slingshot_charge;
    u8 unk2fd8[0x8];
};

/**
 * @brief Run the heavy attack for the close distance: one attack whose shape follows a node of its model.
 * @param self Enemy that acts.
 */
void update_enemy_sophia_close_heavy_attack(BattleEnemySophiaActor* self);

void update_enemy_sophia_slingshot_attack(BattleEnemySophiaActor* self);

/**
 * @brief Release the sequence of the skill and end the cast effect.
 * @param self Enemy that acts.
 * @param fades Nonzero to let the effect fade, zero to let it finish on its own.
 */
void end_enemy_sophia_cast_effect(BattleEnemySophiaActor* self, u8 fades);

#endif
