#ifndef SO3_OVERLAYS_3454_00_BATTLE_ENEMY_ACTOR_H
#define SO3_OVERLAYS_3454_00_BATTLE_ENEMY_ACTOR_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"

struct Battle27B1F0Object3;
struct Battle27B1F0Object5;
struct Battle27BD10Object3;
struct Battle27BD10Object6;
struct Battle27BF90Object6;
struct Battle27BF90Object7;
struct Battle27BF90Object8;
struct Battle27BF90Object9;
struct Battle27C2A0Object7;
class BattleActor;
class FieldVec4A;
class BattleBossDyingProcess;

/** @brief One of the actions a behavior of an enemy can choose. */
struct BattleBehaviorChoice
{
    u8 chance;
    u8 action;
    u16 value;
};

/** @brief Behavior of an enemy: when it applies, how long it lasts and what the enemy then chooses from. */
struct BattleBehavior
{
    u8 condition;
    u8 unk01;
    u16 duration;
    u16 threshold;
    BattleBehaviorChoice choices[6];
};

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

    /** @brief Change the chances of an enemy for the chosen difficulty. */
    void apply_enemy_difficulty();

    /**
     * @brief Create a model effect for an enemy that hits its target.
     *
     * The hit window takes its frames, interval and sound from the current action of the enemy.
     *
     * @param files Indices of the model, motion and data in the records of the enemy.
     * @param hit_kind Kind of the hit window, or 0 for none.
     * @param position Position, or null.
     * @param rotation Rotation, or null.
     * @param parent Model it hangs on, or 0.
     * @param handle Receives the slot, serial number, list and address of the effect, or null.
     * @param unused Unused.
     * @return Effect, or null if it could not be created.
     */
    void* enemy_create_attack(Battle27BF90Object6* files, s32 hit_kind, Battle27BF90Object7* position, Battle27BF90Object8* rotation, s32 parent, Battle27BF90Object9* handle, float unused);

    /**
     * @brief Play a voice sound of an actor that is up, if voices are on.
     * @param sound Sound number.
     * @return Sound handle, or -1.
     */
    s32 enemy_play_voice(s32 sound);

    /**
     * @brief Test the hits of the current action until its motion ends, then start the next state.
     * @return 1 while the motion runs, 0 once it has ended.
     */
    s32 enemy_update_action();

    /**
     * @brief Return whether an enemy is able to cast a skill now.
     * @return Nonzero if it is.
     */
    s32 can_enemy_cast();

    void* create_enemy_effect(s32 record, FieldVec4A* position, FieldVec4A* rotation, FieldVec4A* scale, s32 parent, Battle27C2A0Object7* handle);

    /**
     * @brief Create a model effect for an enemy and place it.
     * @param records Records of the effect.
     * @param position Position, or null.
     * @param rotation Rotation, or null.
     * @param parent Model it hangs on, or 0.
     * @param handle Receives the effect slot and the effect, or null.
     * @param duration Time it lasts; zero and less pick other modes.
     * @return Effect, or null if it could not be created.
     */
    void* create_enemy_model_effect(Battle27BD10Object3* records, FieldVec4A* position, FieldVec4A* rotation, s32 parent, Battle27BD10Object6* handle, float duration);

    /**
     * @brief Try to add an item of an enemy to the items the party gets after the battle.
     *
     * A battle gives up to six items and an enemy up to two.
     *
     * @param retry_count How often to try again.
     * @param shows_effect Nonzero to show the item falling from the enemy.
     * @param uses_chance Nonzero to roll the chance of the item.
     * @return 1 if an item was added.
     */
    s32 drop_enemy_item(s32 retry_count, s32 shows_effect, s32 uses_chance);

    /**
     * @brief Find a part of an enemy's model by its two numbers.
     * @param group First number.
     * @param index Second number.
     * @return Part, or null.
     */
    void* find_model_part(s32 group, s32 index);

    /** @brief Enemies do not count the uses of their abilities. */
    void func_00292840();

    /**
     * @brief Enemies have no abilities set in slots.
     * @return Always 0.
     */
    s32 func_00292850();

    /** @brief Enemies do not record the damage they deal. */
    void func_00298740();

    /**
     * @brief Enemies have no slots for a long button press.
     * @return Always 0.
     */
    s32 func_00298750();

    /** @brief Enemies have no effect that follows an ability. */
    void func_002B1140();

    /**
     * @brief Enemies never add an extra attack to a hit.
     * @return Always 0.
     */
    s32 func_002B1150();

    /**
     * @brief Enemies never answer a hit with an extra attack.
     * @return Always 0.
     */
    s32 func_002B1160();

    /**
     * @brief Return the state of a tactical skill. Enemies only have skill 5, the aura.
     * @param number Number of the skill, starting at 1.
     * @return Kind of the aura for skill 5, 0 for the others.
     */
    u8 get_enemy_tactical_skill_state(s32 number);

    /**
     * @brief Return whether an enemy gives no experience and money.
     * @return Nonzero if it gives none.
     */
    u8 is_enemy_reward_withheld() const;

    /**
     * @brief Play the voice of a defeated actor, and let its friends react.
     * @param dry_run Nonzero to only look the voice up.
     * @return Sound handle, or -1.
     */
    s32 play_defeat_voice(s32 dry_run);

    /**
     * @brief Remember the shortest time the current action needed, and end the plan.
     * @param unused Unused.
     * @param records_time Nonzero to remember the time.
     */
    void record_enemy_action_time(u32 unused, s32 records_time);

    /**
     * @brief Reset the parts of the enemy's plan that end when its state changes.
     * @param new_state State it enters.
     * @param previous_state State it leaves.
     */
    void reset_enemy_plan_on_state_change(u8 new_state, u8 previous_state);

    /**
     * @brief Shoot a projectile from an enemy.
     * @param record Effect record of the projectile.
     * @param settings Settings of the projectile.
     * @param position Place to start from.
     * @param rotation Direction to fly in.
     * @param hit_kind Kind of the hit.
     * @param handle Receives the effect slot and the projectile, or null.
     * @return Projectile, or 0 if it could not be created.
     */
    s32 shoot_enemy_projectile(s32 record, Battle27B1F0Object3* settings, void* position, FieldVec4A* rotation, u8 hit_kind, Battle27B1F0Object5* handle);

    /**
     * @brief Start a sequence at an actor.
     * @param data Sequence data.
     * @return The sequencer, or null if it could not start.
     */
    BattleSequencer* start_actor_sequencer(void* data);

    /**
     * @brief Start to cast a spell on a random character, if the enemy can pay for it.
     * @param ability Ability number of the spell.
     */
    void start_enemy_cast(s32 ability);

    /**
     * @brief Start a random special attack on the first character within its range and angle.
     * @return 1 if an attack started.
     * TODO: My guess is that this is for attackers behind the enemy, because the direction is turned around before the test.
     */
    s32 start_enemy_special_in_reach();

    /** @brief Let an enemy that stands still fly again. */
    void start_flying();

    /** @brief Let a flying enemy that stands still come down. */
    void start_landing();

    /**
     * @brief Enter the state an enemy was walking up for.
     *
     * When an attack ends without a hit it is counted for the trophies.
     *
     */
    void start_next_enemy_state();

    /** @brief Start the path to an actor's destination. */
    void start_path_to_destination();

    /**
     * @brief Start a random special attack that reaches a target.
     * @param target Opponent.
     * @return 1 if an attack started.
     */
    s32 start_planned_special_attack(BattleActor* target);

    /** @brief Wait a few frames for a new actor to be set up, then fade it in. */
    void update_actor_appearance();

    /** @brief Update the defeat of an enemy: play its motion, then fade and flatten the model until it is gone. */
    void update_plain_defeat();

    /** @brief Enemies do not count the uses of their abilities. */
    void func_00299120();

    /**
     * @brief Enemies have no abilities set in slots.
     * @return Always 0.
     */
    s32 func_00299130();

    /** @brief Enemies do not record the damage they deal. */
    void func_0029E6A0();

    /** @brief Enemies have no effect that follows an ability. */
    void func_002B63B0();

    /**
     * @brief Enemies never add an extra attack to a hit.
     * @return Always 0.
     */
    s32 func_002B63C0();

    /**
     * @brief Enemies never answer a hit with an extra attack.
     * @return Always 0.
     */
    s32 func_002B63D0();

    BattleIndexedData effect_records;
    s32 encoding_key;
    s32 behavior_timers[16];
    float behavior_time;
    float behavior_duration;
    s32 encoded_money;
    BattleBehavior behaviors[16];
    s32 encoded_drop_items[2];
    u8 encoded_drop_chances[2];
    u8 unkf02[0x2];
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
    BattleBossDyingProcess* dying_process;
    BattleThreatMemory threats[36][11];
    s8 seen_states[11];
    u8 unk2e1b[0x1];
    float state_times[11];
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
    BattleActor* plan_target;
    u8 active_plan;
    u8 active_plan_action;
    u8 unk2f22[0x2];
    BattleActor* active_plan_target;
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
