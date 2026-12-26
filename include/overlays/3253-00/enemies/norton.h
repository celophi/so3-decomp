#ifndef SO3_OVERLAYS_3253_00_ENEMIES_NORTON_H
#define SO3_OVERLAYS_3253_00_ENEMIES_NORTON_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleBreathObject;
class BattleEffect;
class BattleGeneralAttack;
class BattleNortonActor;


/** Battle object with vtable D_163B60 in main data. */
class BattleNortonActor : public BattleEnemyActor
{
public:
    BattleNortonActor();

    virtual ~BattleNortonActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    /**
     * @brief Show the muzzle effect of the gun and tint it by the ammunition that is loaded.
     * @param duration Time it lasts. A negative number keeps it until it is released.
     */
    void create_norton_muzzle_effect(float duration);

    /**
     * @brief Load special ammunition: play the motion with its effect and sounds, then switch to it.
     * @param kind 0 for the first special ammunition, 1 for the second.
     */
    void load_norton_ammunition(s32 kind);

    /** @brief Shoot the bullet of attack 0 from the muzzle. */
    void shoot_norton_bullet();

    /** @brief Shoot the shot of attack 6 from the muzzle. The weapon and the loaded ammunition choose it. */
    void shoot_norton_heavy_shot();

    /** @brief Run attack 0 for most shooters: turn to the target and shoot once in each pass of the motion loop, up to two times. */
    void update_norton_burst_attack();

    /** @brief Run the special attack of the shooters: make a close attack and play its sound when the hit window opens. */
    void update_norton_close_attack();

    /** @brief Run attack 6: turn to the target, then shoot one heavy shot. */
    void update_norton_heavy_attack();

    /** @brief Run skill 1 of Norton: shoot in random directions with the breath object while the hit window is open. */
    void update_norton_random_shot();

    s32 muzzle_node;
    BattleBreathObject* breath;
    BattleObjectRef<BattleEffect> muzzle_effect;
    BattleObjectRef<BattleEffect> loading_effect;
    BattleObjectRef<BattleGeneralAttack> attack;
    s32 ammunition;
    s32 weapon;
    s32 beam_sound;
    u8 unk2fe4[0xC];
};

#endif
