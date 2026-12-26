#ifndef SO3_OVERLAYS_3454_00_BATTLE_ACTOR_H
#define SO3_OVERLAYS_3454_00_BATTLE_ACTOR_H

#include "types.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_tint.h"

struct Battle3A8F80Object10;

struct Battle292CD0Object;
class Battle293FB0Object;
struct Battle2944F0Object;
struct Battle2A1CA0Object2;
struct Battle2A1CA0Object4;
struct Battle2A9B80Object3;
struct Battle3BC5C0Object4;
class BattleSequencer;

/** Battle effect body with two packet buffers, with vtable D_15F5C0 in main data. */
class BattleActorBody : public BattleEffectBody
{
public:
    BattleActorBody();

    /** Return the address of the position. */
    FieldVec4A* get_position()
    {
        return &position;
    }

    /** Return the address of the rotation. */
    FieldVec4A* get_rotation()
    {
        return &rotation;
    }

    /** Return the float at offset 0x520. */
    float get_unk520()
    {
        return radius;
    }

    /** Return the float at offset 0x698. */
    float get_unk698()
    {
        return height;
    }

    virtual ~BattleActorBody();

    /** @brief Advance the object. */
    virtual void update();

    virtual void release_effects();

    void* body_shape;
    FieldShapeResource ground_shape;
    FieldShapeResource unk2a4;
    BattleBodyShape body_spheres;
    BattleBodyShape ground_spheres;
    u8 shape_spheres[0x100];
    float radius;
    u8 collision_flags;
    u8 unk525[0x3];
    s32 shape_data;
    s32 aura_shape;
    u8 is_on_ground;
    u8 is_blocked;
    u8 is_falling;
    u8 is_flying;
#ifdef SO3_BATTLE_3253
    class BattleShapeLines* shape_lines;
    u8 unk538[0x8];
#else
    u8 unk534[0xC];
#endif

    u8 is_looking_at_target : 1;
    u8 unk540_1 : 1;
    u8 can_appear : 1;
    u8 has_appeared : 1;
    u8 are_effects_released : 1;
    u8 has_left_battle : 1;
    u8 resists_status_effects : 1;
    u8 has_skills : 1;

    u8 has_played_escape_voice : 1;
    u8 is_defeat_handled : 1;
    u8 tracks_with_head : 1;
    u8 has_experience_bonus : 1;
    u8 has_aura : 1;
    u8 unk541_5 : 1;
    u8 overrides_knockback : 1;
    u8 overrides_hit_sound : 1;

    u8 overrides_knockback_power : 1;
    u8 overrides_knockback_resistance : 1;
    u8 overrides_down_chance : 1;
    u8 suppresses_hits : 1;
    u8 renews_disable_2 : 1;
    u8 is_changing_equipment : 1;
    u8 renews_disable_4 : 1;
    u8 is_updating_conditions : 1;

    u8 unk543_0 : 1;
    u8 overrides_silent_hit : 1;
    u8 silent_hit : 1;
    u8 skips_push_turn : 1;
    u8 has_attack_connected : 1;
    u8 is_countered : 1;
    u8 has_neck_joint : 1;
    u8 is_strengthened : 1;

    u8 was_strengthened : 1;
    u8 has_petrify_tint : 1;
    u8 has_poison_tint : 1;
    u8 has_freeze_tint : 1;

#ifdef SO3_BATTLE_3253
    u8 slows_in_air;
    u8 is_ready;
    u8 touches_ground;
    u8 ignores_gravity;
    u8 skips_state_update;
    u8 has_vanished;
    u8 unk545_2;
    u8 aligns_to_model;
    u8 is_landing;
    u8 fades_when_blocking_view;
    u8 snaps_to_standing;
    u8 was_restarted;
#else
    u8 slows_in_air : 1;
    u8 is_ready : 1;
    u8 touches_ground : 1;
    u8 ignores_gravity : 1;

    u8 skips_state_update : 1;
    u8 has_vanished : 1;
    u8 unk545_2 : 1;
    u8 aligns_to_model : 1;
    u8 is_landing : 1;
    u8 fades_when_blocking_view : 1;
    u8 snaps_to_standing : 1;
    u8 was_restarted : 1;

    u8 ignores_invincibility : 1;
    u8 has_dodge_invincibility : 1;
    u8 unk546_2 : 1;
    u8 unk546_3 : 1;
    u8 unk546_4 : 1;
    u8 unk546_5 : 1;
    u8 unk546_6 : 1;
    u8 unk546_7 : 1;
#endif

    union
    {
        u8 is_foot_down;
        BattleFlagBits unk547_bits;
    };

    u8 are_feet_down[0x5];
    u8 was_foot_down;
#ifdef SO3_BATTLE_3253
    u8 were_feet_down[0x4];
#else
    u8 were_feet_down[0x5];
#endif
    u8 controller;
    u8 has_step_motions;
    u8 defeat_resistance;
    u8 debuff_resistance;
    u8 status_resistance;
    u8 battle_slot;
    u8 is_enemy;
    u8 enemy_kind;
    u8 voice_id;
    u8 step_motion;
    u8 movement_step;
    u8 state;
    u8 next_state;
    u8 previous_state;
    u8 action;
    u8 previous_action;
    u8 cast_ability;
    u8 target_spread_chance;
    u8 unk565[0x1];
    u8 path_state;
    u8 unk567[0x1];
    u8 attack_elements;
    u8 cast_delay;
    u8 base_cast_delay;
    u8 down_time;
    u8 knockback_kind;
    u8 reaction_step;
    u8 blink_step;
    u8 blink_count;
    u8 action_step;
    u8 action_counter2;
    u8 action_counter3;
    u8 action_counter4;
    u8 elemental_responses[0x4];
    u8 life_step;
    u8 unk579[0x3];
    s8 weight;
    s8 gauge_bonus;
    s8 echo_count;
#ifndef SO3_BATTLE_3253
    u8 unk57f[0x1];
#endif
    u16 survive_chance;
    s16 appearance_delay;
    s16 voice_set;
    s16 cast_slot;
    s16 blocking_actor_count;
    u8 unk58a[0x2];
    s16 attack_hit_sound;
    s16 regeneration_count;
    s16 attack_boost;
    u16 footstep_sound;
    s16 aura_break_fury_loss;
    s16 aura_break_fury_damage;
    s16 defeat_fury_bonus;
    s16 fury_cost_bonus;
    u16 fury_cost_rate;
    u16 attack_rate;
    u16 fury_recovery_rate;
    u16 mp_recovery_percent;
    s16 hp_damage_avoid_chance;
    s16 mp_damage_avoid_chance;
    s16 stun_resistance;
    s16 critical_bonus;
    s32 blink_timer;
    s32 last_hp_damage;
    s32 last_mp_damage;
    s32 unk5b8;
    s32 hit_sound;
    void* knockback_power;
    void* knockback_resistance;
    s32 down_chance;
    s32 disable_flags;
    s32 attack_bonus;
    s32 defense_bonus;
    s32 agility_bonus;
    s32 hit_bonus;
    s32 intelligence_factors;
    s32 stamina_bonus;
    s32 luck_bonus;
    s32 item_effect_flags;
    s32 factor_flags;
    s32 factor_flags2;
    s32 factor_flags3;
    s32 factor_flags4;
    s32 hit_counts;
    s32 unk604;
    s32 unk608;
    s32 unk60c;
    s32 unk610;
    s32 unk614;
    u8 unk618[0x14];
    float hit_timers;
    s32 unk630;
    s32 unk634;
    s32 unk638;
    s32 unk63c;
    float unk640;
    u8 unk644[0x14];
    float eyelid_weight;
    float motion_speed;
    float run_input_rate;
    float walk_speed;
    float reaction_motion_speed;
    float slow_rate;
    float equipment_speed_rate;
    float movement_speed;
    float action_timer;
    float action_value;
    float action_value2;
    float action_value3;
    float turn_ticks;
    float turn_elapsed;
    float head_yaw_limit;
    float head_pitch_limit;
    float height;
    float stand_blend_frames;
    float default_stand_blend_frames;
    float default_flight_height;
    float flight_height;
    float escape_delay;
    float stun_timer;
    float brief_invincibility_timer;
    float invincibility_timer;
    float aura_timer;
    float miss_effect_timer;
    float attack_recovery_timer;
    float fury_recovery_delay;
    float paralysis_timer;
    float confusion_timer;
    float freeze_timer;
    float silence_timer;
    float down_invincibility_timer;
#ifndef SO3_BATTLE_3253
    float dodge_invincibility_cooldown;
#endif
    float confusion_damage_timer;
    float poison_damage_timer;
    float approach_timer;
    float approach_time;
    float tint_duration;
    float tint_time;
    float attack_boost_timer;
    float defense_boost_timer;
    float all_boost_timer;
    float magic_guard_timer;
    float defense_down_timer;
    float slow_timer;
    float anger_timer;
    float unk718;
    float regeneration_timer;
    float hesitation_timer;
    float free_mp_cost_timer;
    float free_hp_cost_timer;
    float doom_timer;
    float attack_ban_timer;
    float knockback_forward;
    float knockback_up;
    float down_timer;
    float footstep_timer;
    float footstep_timers[5];
    float max_reach;
    float min_reach;
    float footstep_effect_size;
    float downed_motion_frame;
    float max_movement_speed;
    float battle_time;
    s32 delayed_damage_head;
    s32 delayed_damage_tail;
#ifdef SO3_BATTLE_3253
    u8 delayed_damage[0x284];
#else
    u8 delayed_damage[0x288];
#endif
    FieldVec4A turn_target_rotation;
    FieldVec4A turn_start_rotation;
    FieldVec4A previous_position;
    FieldVec4A destination;
    FieldVec4A path_movement;
    FieldVec4A last_movement;
    FieldVec4A previous_movement;
    FieldVec4A look_direction;
    FieldVec4A model_direction;
    FieldVec4A dodge_velocity;

    /**
     * @brief Return the height.
     * @return Current value.
     */
    float get_height() const
    {
        return height;
    }

    /**
     * @brief Return the status resistance.
     * @return Current value.
     */
    u8 get_status_resistance() const
    {
        return status_resistance;
    }

    /**
     * @brief Return the radius.
     * @return Current value.
     */
    float get_radius() const
    {
        return radius;
    }
};

/** Battle effect body with 0xCD0 bytes of character state, with vtable D_15F8D0 in main data. */
class BattleActor : public BattleActorBody
{
public:
    BattleActor();

    virtual ~BattleActor();

    /** @brief Advance the object. */
    virtual void update();

    virtual void on_model_created();

    virtual void set_motion(s32 value0, float value1, s32 value2, s32 value3);

    virtual void release_effects();

    virtual void start_next_state();

    virtual void update_appearance();

    virtual void func_slot30(void* value0) = 0;

    virtual void func_slot34(s32 value0, BattleActor* value1, const FieldVec4A* value2);

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_taken(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void record_action_time(BattleActor* value0, s32 value1, s32 value2);

    virtual s32 choose_added_attack() = 0;

    virtual s32 choose_counter_attack() = 0;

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

    void* path;
    float path_radius;
    float path_angle;
    float unkaac;
    float unkab0;
    float unkab4;
    float unkab8;
    float unkabc;
    float unkac0;
    s32 unkac4;
    float unkac8;
    float unkacc;
    void* unkad0;
    u8 unkad4[0xC];
    FieldVec4A last_path_position;
    FieldVec4A path_target;
    FieldVec4A path_start;
    s32 unkb10;
    u8 unkb14[0xC];
    s32 ground_path;
    u8 unkb24[0x20];
    BattleTintTexture tint_textures[8];
    LibCharacterRecord* record;
    BattleActor* target;
    void* item_thief;
    Battle2A1CA0Object2* eyelid_shape;
    s32 face_shape;
    Battle2A1CA0Object4* mouth_shape;
    Battle3A8F80Object10* aura_effect;
    s32 cast_effect;
    Battle3BC5C0Object4* stun_effect;
    Battle2944F0Object* paralysis_effect;
    Battle293FB0Object* confusion_effect;
    Battle292CD0Object* poison_effect;
    void* freeze_effect;
    BattleSequencer* sequencer;
    void* trail;
    u8 unkbc0[0xC];
    s32 blocking_actors;
    u8 unkbd0[0x28];
#ifdef SO3_BATTLE_3253
    BattleActionData* action_data[36];
    class LibDebugLine* debug_lines[4];
    u8 unkc98;
    u8 unkc99;
    u8 unkc9a;
    u8 unkc9b;
#else
    BattleActionData* action_data[36];
#endif
    s32 voice_handles[2];
    u8 voice_index;
    u8 unkc91[0x3];
    void* place_output;
    Battle2A9B80Object3* reachable_output;
    void* tested_movement;
    void* place_center;
    s32 contact_result;
    float place_radius;
    u8 only_tests_movement;
    u8 is_reachable;
    u8 places_on_ground;
    u8 unkcaf[0x1];
    s32 place_mode;
#ifdef SO3_BATTLE_3253
    u8 unkcb4[0x8];
#else
    u8 unkcb4[0xC];
#endif

    /**
     * @brief Return the target.
     * @return Current value.
     */
    BattleActor* get_target() const
    {
        return target;
    }

    /**
     * @brief Return the record.
     * @return Current value.
     */
    LibCharacterRecord* get_record()
    {
        return record;
    }
};

class LibTransform;
struct BattleIndexedData;

/** First 0x24 bytes of BattleTriFunnelState: its data ahead of the vtable pointer. */
struct BattleTriFunnelStateData
{
#ifdef SO3_BATTLE_3253
    u8 departure_point[0x10];
    BattleIndexedData* record;
    LibTransform* weapon_node;
    float attack_timer;
    float duration;
#else
    u8 unk00[0x18];
    float attack_timer;
    u8 unk1c[0x4];
#endif
    u8 is_ending;
    u8 unk21[0x3];
};

/** Extra base of a few battle effects, with vtable D_15FA80 in main data. */
class BattleTriFunnelState : public BattleTriFunnelStateData
{
public:
    BattleTriFunnelState()
    {
        attack_timer = 0;
        is_ending = 0;
    }

    virtual ~BattleTriFunnelState()
    {
    }
};

#endif
