#ifndef SO3_OVERLAYS_3454_00_BATTLE_ACTOR_H
#define SO3_OVERLAYS_3454_00_BATTLE_ACTOR_H

#include "types.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer_manager.h"
#include "overlays/3454-00/battle_tint.h"

struct BattleTintTexture;

/** Numbers that get_tactical_skill_state takes. */
enum BattleTacticalSkill
{
    TACTICAL_SKILL_TAUNT = 1,
    TACTICAL_SKILL_SCAN_ENEMY,
    TACTICAL_SKILL_BERSERK,
    TACTICAL_SKILL_COMBAT_TRAINING,
    TACTICAL_SKILL_ANTI_ATTACK_AURA,
    TACTICAL_SKILL_DAMAGE_CONVERSION,
    TACTICAL_SKILL_CURE_CONDITION
};

/** Anti-attack auras as the state of their tactical skill, one bit each. */
enum BattleAuraKind
{
    AURA_STANDARD = 1,
    AURA_TWO_WAY = 2,
    AURA_RING_WAVE = 4,
    AURA_HOMING = 8,
    AURA_WIDE_AREA_HOMING = 16,
    AURA_REGENERATION = 32,
    AURA_STAR_GUARD = 64
};

/** What an actor is doing. */
enum BattleActorState
{
    ACTOR_STATE_STANDING,
    ACTOR_STATE_APPROACH,
    ACTOR_STATE_BACK_DODGE,
    ACTOR_STATE_DODGE,
    ACTOR_STATE_RUN,
    ACTOR_STATE_ATTACK,
    ACTOR_STATE_HURT,
    ACTOR_STATE_PUSHED,
    ACTOR_STATE_DEFEATED,
    ACTOR_STATE_USE_ITEM,
    ACTOR_STATE_ABILITY,
    ACTOR_STATE_CAST,
    ACTOR_STATE_ENEMY_SKILL,
    ACTOR_STATE_SPECIAL_ATTACK
};

/** Motions of a dodge, which start_dodge takes. */
enum BattleDodgeMotion
{
    DODGE_MOTION_BACK = 12,
    DODGE_MOTION_SIDE,
    DODGE_MOTION_OTHER_SIDE
};

/** Who controls an actor. */
enum BattleController
{
    CONTROLLER_FIRST_PLAYER,
    CONTROLLER_SECOND_PLAYER,
    CONTROLLER_COMPUTER
};

class BattleGutsGuard;

class BattlePoisonEffect;

class BattleConfusionEffect;

class BattleParalysisEffect;

#define BATTLE_ACTOR_DISABLE_MASK 0x1F

struct Battle2A1CA0Object2;
struct Battle2A1CA0Object4;
class FieldVec4A;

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
    u8 shape_spheres[0x58];
    s8 unk478;
    u8 unk479[0x7];
    FieldVec4A unk480;
    float unk490;
    float unk494;
    u8 unk498[0x4];
    s32 unk49c;
    s8 unk4a0;
    u8 unk4a1[0x3];
    s32 unk4a4;
    u8 unk4a8[0x50];
    s8 unk4f8;
    u8 unk4f9[0x3];
    s8 unk4fc;
    u8 unk4fd[0x23];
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
    s32 unk534;
    u8 unk538[0x8];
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
    u8 overrides_ranged_hit : 1;
    u8 ranged_hit : 1;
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

    u8 are_feet_down[6];
#ifdef SO3_BATTLE_3253
    u8 were_feet_down[5];
#else
    u8 were_feet_down[6];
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
    s16 unk58a;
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
    s32 knockback_power;
    s32 knockback_resistance;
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
    float hit_timers[11];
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
    float footstep_timers[6];
    float max_reach;
    float min_reach;
    float footstep_effect_size;
    float downed_motion_frame;
    float max_movement_speed;
    float battle_time;
    s32 delayed_damage_head;
    s32 delayed_damage_tail;
#ifdef SO3_BATTLE_3253
    u8 delayed_damage[0xE0];
    u32 unk85c;
    u8 unk860;
    u8 unk861[0x19F];
#else
    u8 delayed_damage[0xA8];
    BattleTintTexture* unk820[1];
    u8 unk824[0x1DC];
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

class BattleActor;

class FieldVec4A;

class FieldVec4A;
class BattleMagicCharge;

/** @brief What a computer-controlled actor has learned about one action of one opponent. */
struct BattleThreatMemory
{
    float range;
    float hit_time;
    s32 damage;
    float dodge_time;
    u8 failed_dodges;
    u8 heavy_dodge_bonus;
    u8 light_dodge_bonus;
    u8 unk13[0x1];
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

    /**
     * @brief Forget the sequencer and let it end after a delay.
     * @param delay Time in ticks.
     */
    void release_sequencer(s32 delay)
    {
        if (sequencer != 0)
        {
            g_battle->app->sequencers->schedule_release(sequencer, delay);
            sequencer = 0;
        }
    }

    void* path;
    float path_radius;
    float path_angle;
    float path_turn;
    float path_turn_step;
    float path_look_ahead;
    float path_full_look_ahead;
    float path_time_limit;
    float path_time;
    s32 path_result;
    float path_speed;
    float path_climb_speed;
    void* path_velocity;
    u8 unkad4[0xC];
    FieldVec4A last_path_position;
    FieldVec4A path_target;
    FieldVec4A path_start;
    s32 unkb10;
    s32 unkb14;
    float unkb18;
    float unkb1c;
    s32 ground_path;
    s32 unkb24;
    s32 unkb28;
    float unkb2c;
    FieldVec4A unkb30;
    void* unkb40;
    BattleTintTexture tint_textures[8];
    LibCharacterRecord* record;
    BattleActor* target;
    void* item_thief;
    Battle2A1CA0Object2* eyelid_shape;
    s32 face_shape;
    Battle2A1CA0Object4* mouth_shape;
    BattleGutsGuard* guts_guard;
    BattleMagicCharge* cast_effect;
    Battle3BC5C0Object4* stun_effect;
    BattleParalysisEffect* paralysis_effect;
    BattleConfusionEffect* confusion_effect;
    BattlePoisonEffect* poison_effect;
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
    FieldVec4A* reachable_output;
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

    /**
     * @brief Let the aura of an actor with full fury answer a hit.
     *
     * A light hit is stopped and the attacker is struck back by the aura. A heavy hit breaks through and costs the actor
     * fury.
     *
     * @param hit Place of the hit, or null.
     * @param attacker Actor that hit it.
     * @param damage HP damage of the hit.
     * @param mp_damage MP damage of the hit.
     * @param heavy True if the hit breaks the aura.
     * @return 1 if the aura stopped the hit, otherwise 0.
     */
    s32 answer_hit_with_aura(FieldVec4A* hit, BattleActor* attacker, s32 damage, s32 mp_damage, bool heavy);

    /**
     * @brief Take HP and MP from an actor and make it react.
     * @param hp_damage HP damage.
     * @param mp_damage MP damage.
     * @param flags 1 for HP damage, 2 for MP damage.
     * @param velocity Knockback velocity, or null.
     * @param reaction Kind of the reaction, 0 for none.
     * @param hit Place of the hit, or null.
     * @param shows_effect Nonzero to show the hit effect.
     * @param shows_number Nonzero to apply the amounts and show them.
     */
    void apply_damage(s32 hp_damage, s32 mp_damage, s32 flags, FieldVec4A* velocity, s32 reaction, FieldVec4A* hit, s32 shows_effect, u8 shows_number);

    /**
     * @brief Hit an actor with an anti-attack aura.
     * @param target Actor that is hit.
     * @param kind One of BattleAuraKind.
     * @param damage HP damage.
     * @param mp_damage MP damage.
     * @param origin Place to push away from, or null.
     * @param center Middle of the hit mark.
     */
    void hit_with_aura(BattleActor* target, s32 kind, s32 damage, s32 mp_damage, FieldVec4A* origin, const FieldVec4A* center);

    /**
     * @brief Return whether an actor is out of action.
     *
     * Members of the party also count while they are petrified. Without an actor or a record the answer is 1.
     *
     * @return 1 if it is, otherwise 0.
     */
    u8 is_down();

    /**
     * @brief Turn an actor to a direction.
     * @param direction Direction to face.
     * @param ticks Time to turn, 0 to turn at once.
     */
    void turn_to(void* direction, float ticks);

    /**
     * @brief Turn an actor toward another one.
     * @param target Actor to face.
     * @param ticks Time to turn, 0 to turn at once.
     */
    void turn_to_actor(BattleActor* target, float ticks);

    /**
     * @brief Take fury from an actor. The rest stays between zero and the maximum.
     * @param amount Fury to take; nothing happens for zero and less.
     */
    void use_fury(float amount);

    /** @brief Set the colors of the tint palettes of an actor to a point between the old and the new tint. */
    void blend_tint();

    /**
     * @brief Calculate the HP and MP damage of a hit.
     *
     * Attack minus defense is scaled by the factors. A random part is added, and luck can raise it for the party.
     *
     * @param target Actor that is hit.
     * @param hp_damage Receives the HP damage, or null.
     * @param mp_damage Receives the MP damage, or null.
     * @param hp_factor HP factor in 1/256, or fixed damage.
     * @param mp_factor MP factor in 1/256, or fixed damage.
     * @param uses_stats Nonzero to use attack and defense, zero to take the factors as damage.
     * @param unused Not used.
     */
    void calculate_damage(BattleActor* target, s32* hp_damage, s32* mp_damage, s32 hp_factor, s32 mp_factor, s32 uses_stats, s32 unused);

    /**
     * @brief Return whether an actor has the fury for an ability.
     * @param ability Ability number.
     * @param cost_out Receives the scaled fury cost, or null.
     * @return Nonzero if it can be paid.
     */
    s32 can_pay_ability_fury(s32 ability, void* cost_out);

    /**
     * @brief Read the HP and MP cost of an ability and test whether an actor can pay both.
     *
     * The costs are zero while the timers for free abilities run. The actor must have more than the cost.
     *
     * @param ability Ability number.
     * @param hp_cost_out Receives the HP cost, or null.
     * @param mp_cost_out Receives the MP cost, or null.
     * @return 1 if both can be paid, otherwise 0.
     */
    s32 can_pay_ability_points(s32 ability, s32* hp_cost_out, s32* mp_cost_out);

    /**
     * @brief Scale a fury cost by an actor's abilities and test it.
     * @param cost Output scaled cost, or null.
     * @param amount Base cost.
     * @param rate Factor for the cost.
     * @return 1 if the actor has enough fury, otherwise 0.
     */
    s32 can_pay_fury(float* cost, float amount, float rate);

    /**
     * @brief Choose the opponent an actor attacks.
     *
     * An actor that lures attacks is picked most of the time. Else it is the nearest, sometimes the one with the least HP,
     * or one that nobody else attacks.
     *
     * @param spread_chance Chance out of 255 to leave out the targets of others.
     * @return Chosen actor, or 0.
     */
    s32 choose_attack_target(u32 spread_chance);

    /**
     * @brief Choose a random reachable place near an actor.
     * @param range Largest distance on each axis beyond 100.
     * @return 1 if one was found, otherwise 0.
     */
    s32 choose_random_destination(float range);

    /** @brief Forget which targets an attack has already hit. */
    void clear_actor_attack_hits();

    void confuse_actor();

    /** @brief Copy the palettes of every texture of an actor's model, and make gray versions for tinting. */
    void create_tint_palettes();

    /**
     * @brief End confusion.
     * @param quiet Nonzero to skip the checks and the sound.
     */
    void cure_confusion(s32 quiet);

    /**
     * @brief End paralysis.
     * @param quiet Nonzero to skip the checks and the sound.
     */
    void cure_paralysis(s32 quiet);

    /** @brief End petrification and fade its tint out. */
    void cure_petrification();

    /**
     * @brief End poison.
     * @param quiet Nonzero to skip the checks and the sound.
     */
    void cure_poison(s32 quiet);

    /** @brief End silence, with a sound if the actor had it. */
    void cure_silence();

    /**
     * @brief Decide whether an attack lands or is avoided.
     *
     * It always lands on a target that cannot act, has no fury or full fury, or is hit from behind. Otherwise hit and
     * agility decide.
     *
     * @param target Actor that is attacked.
     * @param origin Place the attack comes from, or null for the attacker.
     * @return Nonzero if it lands.
     */
    u8 does_attack_land(BattleActor* target, FieldVec4A* origin);

    /**
     * @brief End freezing.
     * @param shatter Nonzero to break the ice.
     * @param quiet Nonzero to skip the checks and the sound.
     */
    void end_freeze(s32 shatter, s32 quiet);

    /**
     * @brief End stunning.
     * @param quiet Nonzero to skip the checks and the sound.
     */
    void end_stun(s32 quiet);

    /**
     * @brief Fill the bonus battle gauge, and choose the bonus when it is full.
     * @param amount Amount to add.
     * @param bonus Bonus number, or negative for a random one.
     */
    void fill_bonus_gauge(s32 amount, s32 bonus);

    /**
     * @brief Find a free place for an actor around a center.
     * @param position Output place.
     * @param on_ground Nonzero to put it on the ground.
     * @param mode 2 to also keep away from the other actors.
     * @param center Offset of the center, or 0.
     * @param use_scratchpad Nonzero to run on the scratchpad.
     * @param radius Distance between the tested rings.
     */
    void find_free_place(void* position, s8 on_ground, s32 mode, s32 center, s32 use_scratchpad, float radius);

    /**
     * @brief Find a place an actor can reach near its target.
     * @param position Output place.
     * @param use_scratchpad Nonzero to run on the scratchpad.
     * @return Nonzero if one was found.
     */
    u8 find_reachable_place(void* position, s32 use_scratchpad);

    /**
     * @brief Find a free place in reach of the target, or test the stored destination if there is no target.
     *
     * The places around the target are tried from the actor's side outward.
     *
     */
    void find_reachable_place_now();

    /**
     * @brief Look left and right of a blocked direction for one that is free.
     * @param shape Ground shape of the actor.
     * @param obstacle Shape in the way.
     * @param position Position before the movement.
     * @param movement Blocked movement.
     * @param slide_out Receives the free movement.
     * @param hits Receives the actors that are touched.
     * @return 1 if a free direction was found, otherwise 0.
     */
    s32 find_way_around(s32 shape, s32 obstacle, FieldVec4A* position, FieldVec4A* movement, FieldVec4A* slide_out, s32* hits);

    /** @brief Free the palettes that were made for tinting. */
    void free_tint_palettes();

    /**
     * @brief Try to freeze an actor.
     * @param force Nonzero to skip the resistance.
     */
    void freeze_actor(s32 force);

    /** @brief Disable an actor with the third disable flag. */
    void func_002AA980();

    /**
     * @brief Report whether a player controls the actor.
     * @return True for a player, false for the computer.
     * TODO: My guess is that the other control kind is the computer, because versus battles compare it with that one value only.
     */
    bool func_003AC860();

    /**
     * @brief Return the flags that keep an actor from acting.
     * @return Flags, or 0 if it can act.
     */
    u8 get_actor_disable_flags();

    /**
     * @brief Choose the dying effect for a boss by its enemy kind, or by its radius.
     * @return Number of the effect file, 0 for the largest boss to 3 for the smallest, or 4 for the effect with noise.
     */
    s32 get_dying_effect_kind();

    /**
     * @brief Derive the ability mastery of an enemy from its level.
     * @return Mastery from 1 to 10.
     */
    s32 get_enemy_ability_mastery();

    /**
     * @brief Return the free distance between two actors.
     * @param target Second actor, or null.
     * @return Distance without the radii, or the largest float.
     */
    float get_gap_between_actors(BattleActor* target);

    /**
     * @brief Return whether an actor cannot be hit at the moment.
     * @return Nonzero if it cannot.
     */
    s32 is_actor_invincible();

    /**
     * @brief Return whether a target stands behind an enemy and in the range of a special attack.
     * @param target Target actor.
     * @return Whether it does.
     * TODO: My guess is that this is behind the enemy, because the target lies against its direction.
     */
    bool is_behind_in_reach(BattleActor* target);

    /**
     * @brief Return whether an actor has less than 30 percent of its HP.
     * @return 1 if it has, or without an actor.
     */
    s32 is_hp_low();

    /**
     * @brief List the members of the own side, sorted by their relationship with a character.
     * @param members Receives the actors, up to 11.
     * @return Number of actors.
     */
    s32 list_party_by_relationship(BattleActor** members);

    /**
     * @brief Repeat some sections of the current motion.
     * @param count Times to repeat.
     * @param first Section to start at.
     * @param last Section to end at.
     * @param hold Nonzero to stop at the end.
     */
    void loop_motion_section(s32 count, s32 first, s32 last, s32 hold);

    void paralyze_actor(bool force);

    /**
     * @brief Take the HP, MP and fury cost of an ability and count its use.
     * @param ability Ability number.
     */
    void pay_ability_costs(s32 ability);

    /**
     * @brief Play the voice of an actor that attacks.
     * @param strength Strength of the attack.
     */
    void play_attack_voice(s32 strength);

    /**
     * @brief Play a voice from loaded data for an actor that can speak.
     * @param data Voice data.
     * @return Sound handle, or -1.
     */
    s32 play_battle_end_voice(s32 data);

    /**
     * @brief Play a voice from loaded data for a caster that is up.
     * @param data Voice data.
     * @return Sound handle, or -1.
     */
    s32 play_cast_voice(s32 data);

    /**
     * @brief Play the voice of an actor that takes damage.
     * @param damage HP damage.
     */
    void play_damage_voice(s32 damage);

    /**
     * @brief Let a character say its line about a friend who was defeated, if it has one.
     * @param defeated Defeated character.
     * @return 1 if a voice was played, otherwise 0.
     */
    s32 play_defeat_reply_voice(BattleActor* defeated);

    /**
     * @brief Play a voice from loaded data for an actor in the battle, even a defeated one.
     * @param data Voice data.
     * @return Sound handle, or -1.
     */
    s32 play_dying_voice(s32 data);

    /**
     * @brief Play a line of the queue at the end of the battle.
     * @param data Voice data.
     * @return Sound handle, or -1.
     */
    s32 play_end_queue_line(void* data);

    /** @brief Play the voice of a character that escapes. */
    void play_escape_voice();

    /** @brief Let a character react to a defeated friend with a line that fits everyone. */
    void play_general_reply_voice();

    /**
     * @brief Play what one character says to another.
     * @param listener Character spoken to.
     */
    void play_line_to_actor(BattleActor* listener);

    /**
     * @brief Play a line of the queue at the start of the battle.
     * @param data Voice data.
     * @return Sound handle, or -1.
     */
    s32 play_start_queue_line(void* data);

    /**
     * @brief Play the voice an actor's voice set has for an event.
     * @param event Event number.
     * @param allows_character_lines Nonzero to let the lines of its character be used as well.
     */
    void play_voice_set_line(s32 event, s32 allows_character_lines);

    void poison_actor(s32 force);

    void recover_fury();

    /**
     * @brief Set the action an actor performs and the reach that belongs to it.
     * @param action Action number; values from 0x24 are ignored.
     */
    void set_actor_action(u8 action);

    /**
     * @brief Play a motion of an actor.
     * @param motion Motion number.
     * @param blend_frames Frames to blend over.
     * @param is_looping True to repeat it.
     * @param keeps_time Nonzero to go on at the frame the old motion had reached.
     */
    void set_actor_motion(s32 motion, float blend_frames, bool is_looping, s32 keeps_time);

    /** @brief Fit the speed of the fall motion to the time until the actor lands. */
    void set_fall_motion_speed();

    /**
     * @brief Try to silence an actor for some time.
     *
     * It never works in a versus battle.
     *
     * @param force Nonzero to skip the resistance.
     * @param duration_rate Factor for the duration.
     */
    void silence_actor(s32 force, float duration_rate);

    /**
     * @brief Disable an actor and spin it around.
     * @param turns Turns to make.
     * @param speed Speed of the spin.
     */
    void spin_actor(float turns, float speed);

    /** @brief Put a party member that enters the battle defeated on the ground, and let the actor appear. */
    void start_actor_downed();

    void start_added_attack(BattleActor* target, const FieldVec4A* position, s32 hit_kind, s32 action, s32 hp_damage, s32 mp_damage);

    /**
     * @brief Start to cast a spell on a target, unless attacks are banned.
     * @param target Target actor.
     * @param ability Ability number of the spell.
     */
    void start_cast_on_target(BattleActor* target, s32 ability);

    /**
     * @brief Start to tint the model of an actor for a condition, or to remove a tint.
     *
     * A stronger condition that still lasts keeps its tint.
     *
     * @param tint 0 for petrified, 1 for frozen, 2 for poisoned, 3 and more to end one.
     * @param duration Time the change takes.
     * TODO: My guess is that the three tints belong to these conditions, from the character flags that are tested.
     */
    void start_condition_tint(u8 tint, float duration);

    /**
     * @brief Start the counterattack that the factors of an actor give when it is hit.
     *
     * The weaker one returns a quarter of the damage, the stronger one all of it.
     *
     * @param attacker Actor to strike back at.
     * @param hp_damage HP damage of the hit.
     * @param mp_damage MP damage of the hit.
     */
    void start_counter_attack(BattleActor* attacker, s32 hp_damage, s32 mp_damage);

    /**
     * @brief Give an actor the lasting effect of an item.
     *
     * These are resistances and boosts, abilities without cost, a countdown to defeat, or a ban on attacks.
     *
     * @param factor Factor of the item.
     */
    void start_item_effect(s32 factor);

    /** @brief Store the direction the actor's model faces. */
    void store_model_direction();

    /**
     * @brief Try to stun an actor.
     * @param force True to skip the resistance.
     * @param scripted True if a script asks for it.
     */
    void stun_actor(bool force, bool scripted);

    /**
     * @brief Test a movement of an actor against the ground and the other actors.
     * @param movement Movement to test.
     * @param only_tests Nonzero to test only, 0 to also correct the movement.
     * @param uses_scratchpad Nonzero to run on the scratchpad.
     * @return 0 if the way is free, 1 for an actor in the way, 2 for the ground.
     */
    s32 test_movement(void* movement, s8 only_tests, s32 uses_scratchpad);

    /**
     * @brief Try to defeat an actor at once with the dark circle spell.
     *
     * The chance depends on the mastery of the spell, on the levels and on the intelligence of both actors.
     *
     * @param attacker Actor that cast the spell.
     * @return 1 if the target was defeated, otherwise 0.
     */
    u8 try_dark_circle_defeat(BattleActor* attacker);

    /**
     * @brief Try to defeat an actor at once.
     * @param force Nonzero to skip the resistance.
     * @param rate Factor for the experience.
     * @return Nonzero if the actor lost all HP.
     */
    s32 try_instant_defeat(s32 force, float rate);

    /**
     * @brief Give an actor without HP or MP the chance to stay in the battle.
     *
     * An accessory that revives is used up for it. Otherwise luck, fury and the equipment decide, and 1 HP and MP are
     * left.
     *
     * @return 1 if it survived, otherwise 0.
     */
    s32 try_survive_defeat();

    /**
     * @brief Let an actor leave the battle: turn it around, wait, and fade it out.
     * @return Nonzero once it is gone.
     */
    u8 update_escape();

    /** @brief Let an actor blink, and move its mouth with the voices it plays. */
    void update_face();

    /**
     * @brief Turn the head of an actor toward its target or the nearest actor, a little in every frame.
     *
     * The head looks ahead when the target is too near, too far or behind. In two battles everyone looks at the enemy.
     *
     */
    void update_head_tracking();

    /**
     * @brief Advance the reaction of an actor to a hit.
     * @return Nonzero once it is over.
     */
    u8 update_hit_reaction();

    /**
     * @brief Test the hits of the current action until its motion ends, then start the next state.
     * @return 1 while the motion runs, 0 once it has ended.
     */
    s32 update_player_action();

    /**
     * @brief Compare how much room there is on both sides of an actor.
     * @param side_direction Receives the direction of the chosen side, or null.
     * @param angle Angle between the facing direction and each side.
     * @return One for the right side, zero for the left one.
     */
    s32 choose_zigzag_side(FieldVec4A* side_direction, float angle);

    /**
     * @brief Give no value for an actor.
     * @return Always 0.
     *
     * TODO: My guess is that it is a virtual method, because nothing in the overlay calls it directly.
     */
    s32 func_002A2DF0();

    /** @brief Disable an actor with the third disable flag. */
    void func_002AFE70();
};

class LibTransform;
struct BattleIndexedData;

/** First 0x24 bytes of BattleTriFunnelState: its data ahead of the vtable pointer. */
struct BattleTriFunnelStateData
{
    u8 departure_point[0x10];
    BattleIndexedData* record;
    LibTransform* weapon_node;
    float attack_timer;
    float duration;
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
