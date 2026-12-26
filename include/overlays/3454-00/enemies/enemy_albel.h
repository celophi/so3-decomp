#ifndef SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_ALBEL_H
#define SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_ALBEL_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_object_ref.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleEnemyAlbelActor;
class BattleEffect;
class BattleEnemyAlbelActor;
class BattleGeneralAttack;
class BattleDashEffect;
/** Battle object with vtable D_16B910 in main data. */
class BattleEnemyAlbelActor : public BattleEnemyActor
{
public:
    BattleEnemyAlbelActor();

    virtual ~BattleEnemyAlbelActor();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    virtual void update_skill_5();

    /**
     * @brief Run attack 6: if the target attacks him, Albel steps to its side and strikes at once.
     * @return One while the side step runs, otherwise zero.
     */
    u8 update_enemy_albel_counter_attack();

    /**
     * @brief Run attack 1: strike, and strike again if the first one hit and the fury is enough.
     * @return One when it is over, otherwise zero.
     */
    u8 update_enemy_albel_double_attack();

    /**
     * @brief Create the effect that surrounds Albel during his dash skill.
     */
    // TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
    void create_enemy_albel_dash_effect();

    /**
     * @brief Run the side step that starts attack 6. Albel cannot be hit while it lasts.
     * @return One when it is over, otherwise zero.
     */
    s32 update_enemy_albel_side_step();

    /**
     * @brief Run attack 7: rush at the target in up to eight zigzag moves until it is hit.
     * @return One when it is over, otherwise zero.
     */
    u8 update_enemy_albel_zigzag_attack();

    /**
     * @brief Run attack 0: go on with one strike after another as long as they hit. The chance to go on falls with each strike.
     * @return One when it is over, otherwise zero.
     */
    u8 update_enemy_albel_repeat_attack();

    BattleEffectHandle<BattleGeneralAttack> skill_attack;
    BattleEffectHandle<BattleEffect> unk2f9c;
    BattleEffectHandle<BattleEffect> unk2fa8;
    BattleEffectHandle<BattleEffect> unk2fb4;
    BattleEffectHandle<BattleDashEffect> dash_effect;
    BattleEffectHandle<BattleGeneralAttack> attack;
    u8 unk2fd8[0x8];
    FieldVec4A unk2fe0;
    s32 last_hit_actor;
    u8 repeat_count;
    u8 side_step_motion;
    u8 has_hit_target;
    u8 has_hit;
    u8 unk2ff8[0x8];
};

#endif
