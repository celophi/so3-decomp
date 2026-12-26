#ifndef SO3_OVERLAYS_3253_00_ENEMIES_MACHINE03_H
#define SO3_OVERLAYS_3253_00_ENEMIES_MACHINE03_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_enemy_actor.h"

struct Battle3580E0Object3;
class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_163CA0 in main data. */
class BattleMachine03Actor : public BattleEnemyActor
{
public:
    BattleMachine03Actor();

    virtual ~BattleMachine03Actor();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    /**
     * @brief Handle a state change: let the effect or the attack of the old action fade.
     * @param new_state State it enters.
     * @param previous_state State it leaves.
     */
    void handle_machine03_state_change(s32 new_state, u8 previous_state);

    /** @brief Shoot one bullet from the muzzle. */
    void shoot_machine03_bullet();

    BattleObjectRef<BattleEffect> effect;
    BattleObjectRef<BattleGeneralAttack> attack;
};

/**
 * @brief Make a shock wave on the ground below a joint that also hits the characters.
 * @param self Enemy that acts.
 * @param joint Joint of the machine.
 */
void create_machine03_shock_wave(Battle3580E0Object3* self, s32 joint);

#endif
