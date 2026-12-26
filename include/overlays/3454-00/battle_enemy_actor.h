#ifndef SO3_OVERLAYS_3454_00_BATTLE_ENEMY_ACTOR_H
#define SO3_OVERLAYS_3454_00_BATTLE_ENEMY_ACTOR_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"

/** Battle object with vtable D_15F780 in main data. */
class BattleEnemyActor : public BattleActor
{
public:
    BattleEnemyActor();

    virtual ~BattleEnemyActor()
    {
    }

    virtual void update();

    virtual void start_next_state();

    virtual void func_slot30(void* value0);

    virtual void func_slot34(s32 value0, BattleActor* value1, const FieldVec4A* value2);

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_taken(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void record_action_time(BattleActor* value0, s32 value1, s32 value2);

    virtual s32 choose_added_attack();

    virtual s32 choose_counter_attack();

    virtual void update_conditions();

    virtual void update_movement_motion();

    virtual u8 update_launch();

    virtual void clear_attack_hits();

    virtual void before_model_change();

    virtual void after_model_change();

    virtual s32 get_ability_mastery(s32 value0);

    virtual s32 get_ability_level(s32 value0);

    virtual s32 get_tactical_skill_state(s32 value0);

    virtual s32 func_slot74();

    virtual void add_ability_use(s32 value0);

    virtual s32 func_slot7C();

    virtual void start_downed();

    virtual float set_action(s32 value0);

    virtual s32 start_dodge(s32 value0, void* value1);

    virtual s32 drop_item();

    virtual s32 get_drop_item(s32 value0);

    virtual s32 get_drop_chance(s32 value0);

    virtual s32 get_money();

    virtual s32 is_reward_withheld();

    virtual s32 get_equipment();

    virtual s32 get_used_item_flags();

    virtual s32 get_used_item_flags2();

    virtual s32 is_player_controlled();

    virtual s32 was_player_controlled();

    virtual s32 has_tactical_skill();

    virtual s32 get_chain_flags();

    virtual s32 get_active_ability();

    virtual s32 func_slotC0();

    virtual s32 is_ability_active();

#ifndef SO3_BATTLE_3253
    virtual s32 get_chain_bonus();
#endif

#ifndef SO3_BATTLE_3253
    virtual s32 get_chain_count();
#endif

#ifndef SO3_BATTLE_3253
    virtual void reset_chain();
#endif

    virtual void refresh_equipment();

    virtual void update_approach();

    virtual void update_attack();

    virtual void update_hurt();

    virtual void update_pushed();

    virtual void update_defeated();

    virtual void update_cast();

    virtual void update_disabled();

    virtual void update_skill();

    virtual void update_special_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    virtual void update_skill_5();

    virtual void update_skill_6();

    virtual void update_skill_7();

    virtual void update_skill_8();

    virtual void update_special_attack_1();

    virtual void update_special_attack_2();

    virtual void update_special_attack_3();

    // TODO: The parameter list is inferred from the callers.
    virtual void begin_attack();

    // TODO: The parameter list is inferred from the callers.
    virtual void begin_skill(s32 value0);

    // TODO: The parameter list is inferred from the callers.
    virtual void begin_special_attack();

    virtual void choose_behavior();

    virtual void start_random_attack();

    virtual void start_cast();

    virtual void start_skill(s32 value0, s32 value1);

    virtual void start_special_in_reach();

    BattleIndexedData effect_records;
    s32 encoding_key;
    s32 behavior_timers[16];
    float behavior_time;
    float behavior_duration;
    s32 encoded_money;
    u8 behavior_settings;
    u8 unkd19[0x3];
    u16 unkd1c;
    u8 unkd1e[0x1DA];
    s32 encoded_drop_items[3];
    s32 drop_item_key;
    s32 forced_attack;
    u8 special_attack_chance;
    u8 aura_kind;
    u8 target_choice_chance;
    u8 unkf0f;
    u8 drop_chance_key;
    s8 behavior_kind;
    s8 dropped_item_count;
    u8 unkf13;
    u8 enters_by_falling;
    u8 has_dropped_in;
    u8 withholds_reward;
    u8 uses_plain_defeat;
    u8 uses_special_attack;
    u8 unkf19[0x3];
    void* dying_process;
    s32 unkf20;
    s32 unkf24;
    s32 unkf28;
    s32 unkf2c;
    u8 unkf30;
    u8 unkf31;
    u8 unkf32;
    u8 unkf33[0x1EE9];
    s32 unk2e1c;
    s32 unk2e20;
    s32 unk2e24;
    s32 unk2e28;
    s32 unk2e2c;
    u8 unk2e30[0x18];
    float action_times[36];
    float planned_speed;
    float action_time;
    s32 damage_by_attacker[11];
    s32 behavior_index;
    u8 is_walking_to_evade;
    u8 is_planned_speed_known;
    u8 is_plan_running;
    u8 is_plan_ready;
    u8 is_evading;
    u8 prefers_side_dodge;
    u8 is_following_up;
    u8 is_waiting;
    u8 uses_spells;
    u8 plan;
    u8 plan_action;
    u8 unk2f1b[0x1];
    void* plan_target;
    u8 active_plan;
    u8 active_plan_action;
    u8 unk2f22[0x2];
    s32 active_plan_target;
    u8 unk2f28[0x8];
    FieldVec4A last_position;
    float approach_check_timer;
    float attack_check_timer;
    float support_check_timer;
    float wait_check_timer;
    float unk2f50;
    float time_since_hit;
    float idle_time;
    s32 hit_streak;
    s32 planned_ability;
    s16 hesitation_chance;
    s16 heavy_dodge_chance;
    s16 light_dodge_chance;
    s16 guard_skill_chance;
    s16 approach_chance;
    s16 follow_up_chance;
    s16 second_follow_up_chance;
    s16 attack_chance;
    s16 wait_chance;
    u8 unk2f76[0x2];
    float sight_range;
    s16 heavy_attack_chance;
    s16 forced_heavy_chance;
    s16 heavy_first_chance;
    s16 support_spell_chance;
    u8 unk2f84[0xC];
};

#endif
