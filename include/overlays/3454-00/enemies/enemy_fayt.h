#ifndef SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_FAYT_H
#define SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_FAYT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class Battle3095F0Object;
class Battle30A880Object3;
class Battle30ABD0Object2;
class Battle30B000Object;
class Battle30B4D0Object2;
class Battle30B840Object;
class BattleEffect;
class BattleEnemyFaytActor;
struct Battle309750Object4;

/** Battle object with vtable D_162D00 in main data. */
class BattleEnemyFaytActor : public BattleEnemyActor
{
public:
    BattleEnemyFaytActor();

    virtual ~BattleEnemyFaytActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void update_movement_motion();

    virtual void clear_attack_hits();

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    BattleEffectHandle<BattleEffect> skill_effect;
    BattleEffectHandle<BattleEffect> unk2f9c;
    BattleEffectHandle<BattleEffect> unk2fa8;
    BattleEffectHandle<BattleEffect> unk2fb4;
    // TODO: The length is what fits before the next member; no loop bound proves it.
    s32 hit_actors[11];
    Battle3095F0Object* sword_node;
    u8 dodge_motion;
    u8 has_hit_target;
    u8 has_hit;
    u8 is_launch_attack;
    u8 unk2ff4[0xC];
};

/**
 * @brief Run the hop to the side.
 * @param self Enemy that acts.
 * @return 1 when the hop is over, 0 while it lasts.
 */
s32 update_enemy_fayt_dodge(BattleEnemyFaytActor* self);

/**
 * @brief Stop a skill: release the sequence and let the effect fade.
 * @param self Enemy that acts.
 * @param last_fade_frame The effect only fades up to this frame. Zero to fade it at any time and show the sword again.
 */
void stop_enemy_fayt_skill(BattleEnemyFaytActor* self, float last_fade_frame);

/**
 * @brief Create the attack for one blow of Blade of Fury.
 * @param self Enemy that acts.
 * @param stage Number of the blow, 0 to 2.
 */
void create_enemy_fayt_blade_attack(Battle309750Object4* self, s32 stage);

/**
 * @brief Run the attack in the air that follows a launched target.
 * @param self Enemy that acts.
 * @return Nonzero when another action was started.
 */
s32 update_enemy_fayt_aerial_attack(Battle30A880Object3* self);

/**
 * @brief Run the heavy attack for the middle distance: jump at the target. It can lead to the close heavy attack.
 * @param self Enemy that acts.
 * @return Whether another action was started.
 */
u8 update_enemy_fayt_jump_attack(Battle30ABD0Object2* self);

/**
 * @brief Run the heavy attack for the close distance. After a hit he may go on with another attack when the fury
 *        lasts.
 * @param self Enemy that acts.
 * @return Whether another action was started.
 */
u8 update_enemy_fayt_close_heavy_attack(Battle30B000Object* self);

/**
 * @brief Lift everybody the attack has hit into the air.
 * @param self Enemy that acts.
 */
void launch_enemy_fayt_hit_actors(BattleEnemyFaytActor* self);

/**
 * @brief Run the light attack for the middle distance: slide at the target. After a hit he may go on with another
 *        attack.
 * @param self Enemy that acts.
 * @return Whether another action was started.
 */
u8 update_enemy_fayt_slide_attack(Battle30B4D0Object2* self);

/**
 * @brief Run the close or the far light attack. After a hit he may go on with another attack.
 * @param self Enemy that acts.
 * @return Whether another action was started.
 */
u8 update_enemy_fayt_light_attack(Battle30B840Object* self);

#endif
