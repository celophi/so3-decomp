#ifndef SO3_OVERLAYS_3454_00_BATTLE_PLAYER_ACTOR_H
#define SO3_OVERLAYS_3454_00_BATTLE_PLAYER_ACTOR_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_object_ref.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_plan.h"

class BattleActor;
struct LibCharacterEquipment;
struct BattleDataFile;

/** What a player does with the two attack buttons; a long press uses the ability of a slot. */
enum BattleAttackButton
{
    ATTACK_BUTTON_LIGHT = 1,
    ATTACK_BUTTON_HEAVY = 2,
    ATTACK_BUTTON_LIGHT_LONG = 4,
    ATTACK_BUTTON_HEAVY_LONG = 8,
    ATTACK_BUTTON_LIGHT_HELD = 0x10,
    ATTACK_BUTTON_HEAVY_HELD = 0x20
};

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

    virtual LibCharacterEquipment* get_equipment();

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

    /** @brief Set how a character plans from its tactic and its skill in attacking and defending. */
    void apply_ally_tactics();

    /**
     * @brief Apply the next effect of the item in use to every target.
     *
     * A target that is down is skipped only when it is an enemy.
     *
     */
    void apply_next_item_effect();

    /**
     * @brief Check whether the player pressed a button that continues a chain.
     * @param skill Next skill; negative to fail without a sound.
     * @param step Step of the skill.
     * @param buttons Buttons that count; 0 to pick them.
     * @return Nonzero if the chain goes on.
     */
    s32 check_chain_input(s32 skill, s32 step, u32 buttons);

    /**
     * @brief Find out whether a character should change its distance to reach the height of its target.
     * @param target Target actor, or null.
     * @return DISTANCE_ value; farther if the fitting attack has the longer reach.
     */
    s32 compare_attack_range(BattleActor* target);

    /** @brief Create the lines of light around a character that starts an ability, and play their sound. */
    void create_skill_start_effect();

    /**
     * @brief Find the slot an ability is set in.
     * @param ability Ability number.
     * @return Slot, or -1 if the ability is not set.
     */
    s32 find_ability_slot(s32 ability);

    /**
     * @brief Find an opponent for a character that the computer controls.
     *
     * It takes the nearest one, or the target of the controlled character when the strategy asks for it.
     *
     * @param keeps_target Nonzero to keep the last target while it is near, and to store the new one.
     * @return Opponent, or null.
     */
    BattleActor* find_ally_target(s32 keeps_target);

    /** @brief Called after the actor's model was swapped; nothing to do for this actor. */
    void func_00263EB0();

    /** @brief Called before the actor's model is swapped; nothing to do for this actor. */
    void func_00263EC0();

    /**
     * @brief Return whether an item keeps an actor from attacking.
     * @return True while the timer runs.
     */
    bool is_attack_banned();

    /** @brief Empty hook that is called after an attack with an extra effect has hit. */
    void func_0029D440();

    /** @brief Play one of a character's four voices for an action that lures the enemies. */
    void func_002AD1C0();

    /**
     * @brief Return whether an ability of the character has something placed on the field.
     * @return Nonzero if it has.
     */
    u8 func_002B10E0() const;

    /**
     * @brief Always answer 0; no actor has another answer.
     * @return Always 0.
     */
    s32 func_002B1110();

    /**
     * @brief Return the ability a character uses.
     * @return Ability number.
     */
    u8 get_player_active_ability() const;

    /**
     * @brief Return how many attacks a character has chained.
     * @return Number of attacks.
     */
    u8 get_player_chain_count() const;

    /**
     * @brief Return the special effects of a character's running chain.
     * @return One bit for each effect.
     */
    u32 get_player_chain_flags() const;

    /**
     * @brief Return the first flags of the item a character uses.
     * @return Flags of the item.
     */
    u32 get_player_used_item_flags() const;

    /**
     * @brief Return the second flags of the item a character uses.
     * @return Flags of the item.
     */
    u32 get_player_used_item_flags2() const;

    /**
     * @brief Return whether a character's ability is running.
     * @return Nonzero if it is.
     */
    u8 is_player_ability_active() const;

    /**
     * @brief Decide what a party member the player doesn't control does next.
     *
     * Follows the attacks of the other side and plans a guard, a dodge or a counterattack for the most important one that can still
     * hit. Without such an attack it plans an attack, a move or a spell, or a retreat to recover.
     */
    void plan_ally_action();

    /**
     * @brief Plan the attack spell whose damage comes closest to the HP a target has left.
     * @param target Opponent, or null.
     * @return 1 if one was planned.
     */
    s32 plan_attack_spell(BattleActor* target);

    /**
     * @brief Plan a spell that heals, cures or revives a member of the own side.
     * @return 1 if one was planned.
     */
    s32 plan_healing_spell();

    /**
     * @brief Plan a spell that strengthens the own side or weakens an opponent.
     *
     * The spells against opponents are used only when their average level is higher.
     *
     * @return 1 if one was planned.
     */
    s32 plan_support_spell();

    s32 pay_skill_step_fury(s32 skill, s32 step, s32 can_extend);

    /**
     * @brief Store the item a character is about to use, with its effects and flags.
     * @param item_id Allocation number of the item.
     * @return 1 if it was stored, 0 if another item is still working.
     */
    s32 prepare_item_use(s16 item_id);

    /**
     * @brief Remember which support spell would help after a hit that did little damage.
     * @param target Actor that was hit.
     * @param unused Unused.
     * @param unused2 Unused.
     * @param hp_damage HP damage.
     * @param mp_damage MP damage.
     * @param is_guarded Nonzero if the target guarded the hit.
     */
    void record_player_damage_dealt(BattleActor* target, s32 unused, s32 unused2, s32 hp_damage, s32 mp_damage, s32 is_guarded);

    /**
     * @brief Remember what an attacker did to a character, for the plans it makes later.
     *
     * It adjusts how likely a dodge is against this attack, and notes which support spells would help.
     *
     * @param attacker Attacker, or null.
     * @param unused Unused.
     * @param unused2 Unused.
     * @param hp_damage HP damage.
     * @param mp_damage MP damage.
     * @param attack_kind 0 if magic hit, and another number for attacks and skills.
     */
    void record_player_damage_taken(BattleActor* attacker, s32 unused, s32 unused2, s32 hp_damage, s32 mp_damage, s32 attack_kind);

    /** @brief Clear everything a character has planned and learned. */
    void reset_ally_plan();

    /** @brief Let the effect of a rushing character fade out. */
    void release_dash_effect();

    /**
     * @brief Give a character its equipment and read the abilities of its slots.
     * @param equipment Equipment of the character.
     */
    void set_player_equipment(LibCharacterEquipment* equipment);

    /**
     * @brief Start what a character that the computer controls has planned.
     * @return 1 if there was a plan to handle.
     */
    s32 start_ally_plan();

    /**
     * @brief Start an ability or attack that connects before the target has the full fury its aura needs.
     * @param attack_kind BATTLE_ATTACK_ value.
     * @param target Opponent.
     * @param target_fury Fury of the target.
     * @return 1 if something started.
     */
    s32 start_fast_attack(s32 attack_kind, BattleActor* target, float target_fury);

    /**
     * @brief Start an ability or attack on a target.
     *
     * It chooses an ability at random when the HP or MP allow it, and the first attack in reach otherwise.
     *
     * @param attack_kind BATTLE_ATTACK_ value.
     * @param target Opponent.
     * @param must_be_fast Whether it has to connect before the attack of the target.
     * @return 1 if something started.
     */
    s32 start_planned_attack(s32 attack_kind, BattleActor* target, bool must_be_fast);

    /** @brief Throw a character into the air at random, with a chance of about two percent. */
    void try_random_stumble();

    /**
     * @brief Update an attack in which the character rushes forward in one pose.
     *
     * The button for an ability can cancel it.
     *
     * @param end_frame Frame to go on at after the rush.
     */
    void update_dash_attack(float end_frame);

    /**
     * @brief Update an attack in which the character rushes forward with a repeated motion.
     *
     * The button for an ability can cancel it.
     *
     * @param run_frame Frame at which the rush starts.
     * @param end_frame Frame to go on at after the rush.
     */
    void update_dash_attack_loop(float run_frame, float end_frame);

    /**
     * @brief Set the running rate from how far the stick is pushed.
     *
     * The rate is at least 0.6, and 1 from 0.95 on.
     *
     */
    void update_run_input_rate();

    /**
     * @brief Update the state in which a character taunts the enemies.
     *
     * The first step turns to the nearest actor and starts the timer that draws the enemies. The state ends with the motion.
     *
     * TODO: My guess is that this is a taunt, because the enemies prefer the character while the timer runs.
     */
    void update_taunt();

    /**
     * @brief Let the accessories that protected an actor from a hit break by chance.
     * @param by_effect Nonzero if an effect hit it.
     * @param always Nonzero to skip the chance.
     */
    void wear_protective_accessories(s32 by_effect, u8 always);

    /** @brief Called after the actor's model was swapped; nothing to do for this actor. */
    void func_0026A8F0();

    /** @brief Called before the actor's model is swapped; nothing to do for this actor. */
    void func_0026A970();

    /** @brief Empty hook that is called after an attack with an extra effect has hit. */
    void func_002A2CB0();

    /** @brief Play one of a character's four voices for an action that lures the enemies. */
    void func_002B21C0();

    /**
     * @brief Return whether an ability of the character has something placed on the field.
     * @return Nonzero if it has.
     */
    u8 func_002B6360() const;

    /**
     * @brief Always answer 0; no actor has another answer.
     * @return Always 0.
     */
    s32 func_002B6380();

    /**
     * @brief Report whether the player controls an actor.
     * @return Whether the player controls it.
     */
    u8 is_actor_player_controlled() const;

    /**
     * @brief Report whether the player controlled an actor before.
     * @return Whether the player controlled it.
     */
    u8 was_actor_player_controlled() const;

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
    BattleActor* item_targets[11];
    s32 used_item_flags;
    s32 used_item_flags2;
    s32 chain_flags;
#ifndef SO3_BATTLE_3253
    u8 unkd3c[0x4];
#endif
    FieldVec4A fixed_position;
    BattleActor* selected_target;
    s32 motion_file;
    LibCharacterEquipment* equipment;
    BattleDataFile* ability_files[6];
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
    BattleThreatMemory threats[36][11];
    u8 seen_states[11];
    u8 unk2d13[0x1];
    float state_times[11];
    float action_times[36];
    float planned_speed;
    float action_time;
    float hold_time;
    s32 damage_by_attacker[11];
    s32 hit_streak;
    s32 chained_attack_count;
#ifndef SO3_BATTLE_3253
    s32 largest_hp_damage;
#endif
#ifndef SO3_BATTLE_3253
    s32 largest_mp_damage;
#endif
    u8 is_walking_to_evade;
    u8 is_planned_speed_known;
    u8 is_plan_running;
    u8 unk2e1b;
    u8 is_recovering_fury;
#ifndef SO3_BATTLE_3253
    u8 plan_mode;
#endif
    u8 is_evading;
    u8 follow_up;
    u8 is_following_up;
    s8 unk2e21;
    u8 has_attack_hit;
    u8 continues_chain;
    u8 is_chain_decided;
#ifndef SO3_BATTLE_3253
    u8 has_given_up_recovery;
#endif
#ifndef SO3_BATTLE_3253
    u8 unk2e26[0x2];
#endif
    float check_timers[BATTLE_CHECK_COUNT];
    float sight_range;
#ifndef SO3_BATTLE_3253
    float plan_mode_time;
#endif
    u8 plan;
    u8 plan_action;
    u8 unk2e46[0x2];
    BattleActor* plan_target;
#ifndef SO3_BATTLE_3253
    BattleActor* spell_target;
#endif
    u8 active_plan;
    u8 active_plan_action;
    u8 unk2e52[0x2];
    BattleActor* active_plan_target;
    BattleActor* nearest_opponent;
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
    s16 fast_attack_chance;
    s16 attack_chance;
    u8 needs_healing;
    u8 wants_attack_boost;
    u8 wants_defense_boost;
    u8 wants_all_boost;
    u8 wants_magic_guard;
    u8 unk2e9b[0x1];
    BattleActor* slow_target;
    BattleActor* silence_target;
    BattleActor* defense_down_target;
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
