#ifndef SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_FAYT_H
#define SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_FAYT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class Battle3095F0Object;
class Battle30A880Object3;
class BattleEnemyFaytActor;
class Battle30B4D0Object2;
class BattleEnemyFaytActor;
class BattleEffect;
class BattleEnemyFaytActor;
class BattleEnemyFaytActor;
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

    /** @brief Lift everybody the attack has hit into the air. */
    void launch_enemy_fayt_hit_actors();

    /**
     * @brief Remember that an attack did damage and whether it hit the target. The far light attack also collects
     *        everybody it hurt.
     * @param hit_actor Actor that was hit.
     * @param attack_kind Kind of the attack, 1 for actions and skills.
     * @param attack_index Action number of the attack.
     * @param damage HP damage.
     * @param mp_damage MP damage.
     * @param is_guarded Whether the actor guarded.
     */
    void record_enemy_fayt_hit(s32 hit_actor, s32 attack_kind, s32 attack_index, s32 damage, s32 mp_damage, s32 is_guarded);

    /**
     * @brief Stop a skill: release the sequence and let the effect fade.
     * @param last_fade_frame The effect only fades up to this frame. Zero to fade it at any time and show the sword again.
     */
    void stop_enemy_fayt_skill(float last_fade_frame);

    /**
     * @brief Run the heavy attack for the close distance. After a hit he may go on with another attack when the fury
     *        lasts.
     * @return Whether another action was started.
     */
    u8 update_enemy_fayt_close_heavy_attack();

    /**
     * @brief Run the hop to the side.
     * @return 1 when the hop is over, 0 while it lasts.
     */
    s32 update_enemy_fayt_dodge();

    /**
     * @brief Run the heavy attack for the middle distance: jump at the target. It can lead to the close heavy attack.
     * @return Whether another action was started.
     */
    u8 update_enemy_fayt_jump_attack();

    /**
     * @brief Run the close or the far light attack. After a hit he may go on with another attack.
     * @return Whether another action was started.
     */
    u8 update_enemy_fayt_light_attack();

    /**
     * @brief Choose the motion while he moves. Before the jump attack he uses a dash of his own and cannot be hit.
     * @return What the common function returns, or false during the dash.
     */
    bool update_enemy_fayt_movement_motion();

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
 * @brief Create the attack for one blow of Blade of Fury.
 * @param self Enemy that acts.
 * @param stage Number of the blow, 0 to 2.
 */
void create_enemy_fayt_blade_attack(BattleEnemyFaytActor* self, s32 stage);

/**
 * @brief Run the attack in the air that follows a launched target.
 * @param self Enemy that acts.
 * @return Nonzero when another action was started.
 */
s32 update_enemy_fayt_aerial_attack(Battle30A880Object3* self);

/**
 * @brief Run the light attack for the middle distance: slide at the target. After a hit he may go on with another
 *        attack.
 * @param self Enemy that acts.
 * @return Whether another action was started.
 */
u8 update_enemy_fayt_slide_attack(Battle30B4D0Object2* self);

#endif
