#ifndef SO3_OVERLAYS_3454_00_ENEMIES_NORTON_H
#define SO3_OVERLAYS_3454_00_ENEMIES_NORTON_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class Battle357270Object3;
class Battle357D80Object5;
class BattleEffect;
class BattleGeneralAttack;
class BattleNortonActor;
struct Battle356A40Object3;
struct Battle356E20Object2;
struct Battle357040Object3;
struct Battle357630Object7;

/** Battle object with vtable D_169C10 in main data. */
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

    s32 muzzle_node;
    Battle357D80Object5* breath;
    BattleObjectRef<BattleEffect> muzzle_effect;
    s32 loading_effect_slot;
    s32 loading_effect_serial;
    s32 loading_effect_pool;
    BattleEffect* loading_effect;
    BattleObjectRef<BattleGeneralAttack> attack;
    Battle356E20Object2* trail_effect;
    s32 ammunition;
    s32 weapon;
    s32 beam_sound;
    u8 unk2fd8[0x8];
};

/**
 * @brief Show the muzzle effect of the gun and tint it by the ammunition that is loaded.
 * @param self Enemy that acts.
 * @param duration Time it lasts. A negative number keeps it until it is released.
 */
void create_norton_muzzle_effect(BattleNortonActor* self, float duration);

/**
 * @brief Shoot the shot of attack 6 from the muzzle. The weapon and the loaded ammunition choose it.
 * @param self Enemy that acts.
 */
void shoot_norton_heavy_shot(BattleNortonActor* self);

/**
 * @brief Shoot the bullet of attack 0 from the muzzle. All bullets of one burst share a trail effect.
 * @param self Enemy that acts.
 */
void shoot_norton_bullet(Battle356A40Object3* self);

/**
 * @brief Run attack 6: turn to the target, then shoot one heavy shot.
 * @param self Enemy that acts.
 */
void update_norton_heavy_attack(BattleNortonActor* self);

/**
 * @brief Run attack 0 for most shooters: turn to the target and shoot once in each pass of the motion loop, up to two times.
 * @param self Enemy that acts.
 */
void update_norton_burst_attack(BattleNortonActor* self);

/**
 * @brief Run attack 0 of Norton: turn to the target and shoot at the start of each of three hit windows.
 * @param self Enemy that acts.
 */
void update_norton_triple_attack(Battle357040Object3* self);

/**
 * @brief Load special ammunition: play the motion with its effect and sounds, then switch to it.
 * @param self Enemy that acts.
 * @param kind 0 for the first special ammunition, 1 for the second.
 */
void load_norton_ammunition(Battle357270Object3* self, s32 kind);

/**
 * @brief Run skill 1 of Norton: hold a beam on the characters while the hit window is open. One version of him sweeps it to a side.
 * @param self Enemy that acts.
 * TODO: My guess is that the breath object is a beam here.
 */
void func_00357630(Battle357630Object7* self);

/**
 * @brief Run the special attack of the shooters: make a close attack and play its sound when the hit window opens.
 * @param self Enemy that acts.
 */
void update_norton_close_attack(BattleNortonActor* self);

#endif
