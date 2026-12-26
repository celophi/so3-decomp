#ifndef SO3_OVERLAYS_3454_00_BATTLE_PLAYER_ACTOR_H
#define SO3_OVERLAYS_3454_00_BATTLE_PLAYER_ACTOR_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_object_ref.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"

/** Battle object with vtable D_15F660 in main data. */
class BattlePlayerActor : public BattleActor
{
public:
    BattlePlayerActor();

    virtual ~BattlePlayerActor();

    virtual void update();

    virtual void release_effects();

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

    virtual void update_ability();

    virtual void update_cast();

    virtual void update_back_dodge();

    virtual void update_dodge();

    virtual void update_disabled();

    virtual void begin_attack();

    virtual void begin_ability();

    virtual void handle_action_buttons();

    virtual void on_equipment_changed();

    virtual void reset_plan_on_state_change(u8 value0, u8 value1);

    float unkcc0;
    s32 unkcc4;
    float item_effect_timer;
    float equipment_stun_timer;
    u8 can_cancel;
    u8 ability_active;
    u8 player_controlled;
    u8 was_controlled;
    u8 is_long_slot_ability;
    u8 is_victory_pose_held;
    u8 uses_long_slot;
    u8 cancel_buttons;
    u8 is_cancel_window_open;
    u8 is_chain_window_open;
    u8 has_placed_object;
    u8 is_control_known;
    u8 expected_cancel_buttons;
    u8 expected_chain_buttons;
#ifndef SO3_BATTLE_3253
    u8 encoded_chain_bonus_copy;
#endif
    u8 ability;
    u8 ability_slot;
    u8 used_ability_slot;
    u8 disabled_menu_commands;
    u8 buttons;
    u8 previous_buttons;
    u8 dodge_motion;
#ifndef SO3_BATTLE_3253
    u8 encoded_chain_bonus;
#endif
#ifndef SO3_BATTLE_3253
    u8 chain_count;
#endif
    s8 is_first_button_far;
    s8 is_second_button_far;
    s8 item_target_count;
    s8 item_effect_index;
    u8 weapon_variant;
    s8 hp_cost_bonus;
    s8 mp_cost_bonus;
#ifndef SO3_BATTLE_3253
    u8 unkcef[0x1];
#endif
    s16 used_item_id;
    u16 item_effects[9];
    s32 item_targets[11];
    s32 used_item_flags;
    s32 used_item_flags2;
    s32 chain_flags;
#ifndef SO3_BATTLE_3253
    u8 unkd3c[0x4];
#endif
    FieldVec4A fixed_position;
    void* selected_target;
    s32 motion_file;
    LibCharacterEquipment* equipment;
    s32 ability_files[6];
#ifndef SO3_BATTLE_3253
    s32 ability_file_allocations[6];
#endif
    s32 slot_abilities[6];
    BattleIndexedData ability_data[6];
    s32 ready_slot;
#ifndef SO3_BATTLE_3253
    s32 attack_slot;
#endif
    s32 ready_action;
    BattleEffectHandle<void> dash_effect;
    u8 input_history[0x20];
    s32 input_index;
    s32 input_count;
    s32 secret_command_flags;
    u8 unke18[0x1F28];
    float unk2d40[36];
    float planned_speed;
    float action_time;
    float hold_time;
    s32 damage_by_attacker[11];
    s32 hit_streak;
    s32 unk2e0c;
#ifndef SO3_BATTLE_3253
    s32 largest_hp_damage;
#endif
#ifndef SO3_BATTLE_3253
    s32 largest_mp_damage;
#endif
    u8 is_walking_to_evade;
    u8 is_planned_speed_known;
    u8 is_plan_running;
    u8 unk2e1b[0x1];
    u8 is_recovering_fury;
#ifndef SO3_BATTLE_3253
    u8 plan_mode;
#endif
    u8 is_evading;
    u8 prefers_side_dodge;
    u8 is_following_up;
    u8 unk2e21[0x1];
    u8 unk2e22;
    u8 continues_chain;
    u8 is_chain_decided;
#ifndef SO3_BATTLE_3253
    u8 has_given_up_recovery;
#endif
#ifndef SO3_BATTLE_3253
    u8 unk2e26[0x2];
#endif
    float approach_check_timer;
    float attack_check_timer;
    float support_check_timer;
    u8 unk2e34[0x4];
    float reaction_check_timer;
    float sight_range;
#ifndef SO3_BATTLE_3253
    float plan_mode_time;
#endif
    u8 plan;
    u8 plan_action;
    u8 unk2e46[0x2];
    void* plan_target;
#ifndef SO3_BATTLE_3253
    s32 spell_target;
#endif
    u8 active_plan;
    u8 active_plan_action;
    u8 unk2e52[0x2];
    s32 active_plan_target;
    BattlePlayerActor* nearest_opponent;
    u8 unk2e5c[0x4];
    FieldVec4A last_position;
    float idle_time;
    float unk2e74;
    float time_since_hit;
    float ability_cooldown;
    s32 planned_ability;
    float planned_ability_range;
    u8 reacts_to_light_attacks;
    u8 reacts_to_heavy_attacks;
    u8 dodges;
    u8 strikes_back;
    u8 follows_up;
    u8 attacks;
    s16 light_dodge_chance;
    s16 heavy_dodge_chance;
    s16 approach_chance;
    s16 attack_chance;
    u8 needs_healing;
    u8 wants_attack_boost;
    u8 wants_defense_boost;
    u8 wants_all_boost;
    u8 wants_magic_guard;
    u8 unk2e9b[0x1];
    void* slow_target;
    void* silence_target;
    void* defense_down_target;
    u8 strategy;
    u8 attack_skill_level;
    u8 defense_skill_level;
    u8 unk2eab[0x1];
    s16 hold_chance;
    s16 react_chance;
    u8 fury_policy;
    u8 avoids_abilities;
    u8 saves_hp;
    u8 follows_player_target;
    u8 uses_healing_spells;
    u8 uses_support_spells;
    u8 uses_attack_spells;
    u8 avoids_spells;
    u8 needs_other_distance;
    u8 unk2eb9[0x7];
};

#endif
