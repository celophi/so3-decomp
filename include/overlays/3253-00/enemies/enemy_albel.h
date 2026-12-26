#ifndef SO3_OVERLAYS_3253_00_ENEMIES_ENEMY_ALBEL_H
#define SO3_OVERLAYS_3253_00_ENEMIES_ENEMY_ALBEL_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleDashEffect;
class BattleEnemyAlbelActor;
class BattleGeneralAttack;

/** Battle object with vtable D_165710 in main data. */
class BattleEnemyAlbelActor : public BattleEnemyActor
{
public:
    virtual ~BattleEnemyAlbelActor();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    FieldVec4A last_position;
    u8 repeat_count;
    u8 side_step_motion;
    u8 has_hit_target;
    u8 has_hit;
    BattleEffectHandle<BattleDashEffect> dash_effect;
    BattleEffectHandle<BattleGeneralAttack> attack;
    u8 unk2fcc[0x4];
};

/**
 * @brief Create the effect that surrounds Albel during his dash skill.
 * @param self Albel who dashes.
 */
void create_enemy_albel_dash_effect(BattleEnemyAlbelActor* self);

/**
 * @brief Run the side step that starts attack 6. Albel cannot be hit while it lasts.
 * @param self Albel who steps.
 * @return One when it is over, otherwise zero.
 */
s32 update_enemy_albel_side_step(BattleEnemyAlbelActor* self);

/**
 * @brief Run attack 7: rush at the target in up to eight zigzag moves until he hits it.
 * @param self Albel who attacks.
 * @return One when it is over, otherwise zero.
 */
u8 update_enemy_albel_zigzag_attack(BattleEnemyAlbelActor* self);

/**
 * @brief Run attack 6: if the target attacks him, Albel steps to its side and strikes at once.
 * @param self Albel who attacks.
 * @return One while the side step runs, otherwise zero.
 */
u8 update_enemy_albel_counter_attack(BattleEnemyAlbelActor* self);

/**
 * @brief Run attack 1: strike, and strike again if the first one hit and the fury is enough.
 * @param self Albel who attacks.
 * @return One when it is over, otherwise zero.
 */
u8 update_enemy_albel_double_attack(BattleEnemyAlbelActor* self);

/**
 * @brief Run attack 0: go on with one strike after another as long as they hit. The chance to go on falls with each strike.
 * @param self Enemy that acts.
 * @return One when it is over, otherwise zero.
 */
u8 update_enemy_albel_repeat_attack(BattleEnemyAlbelActor* self);

#endif
