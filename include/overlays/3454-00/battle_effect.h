#ifndef SO3_OVERLAYS_3454_00_BATTLE_EFFECT_H
#define SO3_OVERLAYS_3454_00_BATTLE_EFFECT_H

#include "types.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/3454-00/battle_sequencer_manager.h"

class BattleActor;
class BattlePolygonFilter;
class BattleSequencer;
class BattleShapeLines;
class LibClass174AC0;
class LibLight;
class LibParticleEmitter;
class LibTrackRoot;

class FieldVec4A;

/** Values of the attacker that a hit of an effect can replace. */
enum BattleHitOverrideFlag
{
    HIT_OVERRIDES_KNOCKBACK = 0x1,
    HIT_OVERRIDES_SOUND = 0x2,
    HIT_OVERRIDES_KNOCKBACK_POWER = 0x4,
    HIT_OVERRIDES_KNOCKBACK_RESISTANCE = 0x8,
    HIT_OVERRIDES_DOWN_CHANCE = 0x10,
    HIT_IS_SILENT = 0x20
};

/** What ends an effect; the limit that goes with it is end_limit. Any other mode ends the effect at once. */
enum BattleEffectEndMode
{
    EFFECT_ENDS_WHEN_TRANSPARENT = 0,
    EFFECT_ENDS_AFTER_SECONDS = 1,
    EFFECT_ENDS_WITH_MOTION = 3,
    EFFECT_ENDS_AT_MARKER = 4
};

#define EFFECT_CHILD_COUNT 4
#define EFFECT_FILTER_COUNT 4
#define EFFECT_HIT_TIMER_COUNT 11
#define EFFECT_LIGHT_COUNT 4

/** What a hit of an effect uses in place of the values of its attacker. The override flags of the effect tell which ones count. */
struct BattleHitOverride
{
    float knockback_forward;
    float knockback_up;
    s32 sound;
    s32 knockback_power;
    s32 knockback_resistance;
    s32 down_chance;
};

/** Resource and sound bookkeeping shared by the battle effects, with vtable D_16F640 in main data. */
class BattleEffectOwner : public BattleModelSettings
{
public:
    BattleEffectOwner();

    /** @brief Release the resource, the model and the sounds. */
    virtual ~BattleEffectOwner();

    /** @brief Nothing to do here. */
    virtual void on_no_hit();

    virtual void on_hit_actor();

    virtual void on_hit_object();

    virtual void on_hit_ground();

    virtual void on_leave_field();

    virtual void fade_out();

    virtual void link_owner() = 0;

    /**
     * @brief Make room for the sounds of the effect.
     * @param count Number of sounds that can play at once.
     * @return Whether the memory could be reserved.
     */
    s32 allocate_sound_slots(s32 count);

    /**
     * @brief Find a sound entry of the effect that is empty or has stopped.
     * @return Index of the entry, or minus one if all are playing.
     */
    s32 find_free_sound_slot();

    /**
     * @brief Get the scale that makes an effect fit its target.
     * @param scale Receives the scale.
     * @param mode Zero to fit the larger of width and height, one to do the same with a smaller width, two to scale both on their own.
     */
    void get_target_scale(FieldVec4A* scale, s32 mode);

    /**
     * @brief Report whether any emitter of the effect still shows particles.
     * @return One if a particle is alive, zero otherwise.
     */
    u8 has_live_particles();

    /**
     * @brief Set how long an effect cannot hit an actor again.
     * @param actor Actor to protect.
     * @param time Time in ticks.
     */
    void set_effect_hit_timer(void* actor, float time);

    void show_hit_flash(const FieldVec4A* position);

    /** @brief Stop the sequencer and all sounds of an effect. */
    void stop_effect_sounds();

    /** @brief Show or hide the shape lines of an effect as the debug option says. */
    void update_effect_shape_lines();

    /**
     * @brief Tell the effect whom it belongs to and whom it is aimed at.
     * @param new_target Actor it is aimed at, or null.
     * @param new_attacker Actor it belongs to.
     */
    void set_actors(void* new_target, void* new_attacker)
    {
        target = new_target;
        attacker = new_attacker;
        link_owner();
    }

    /**
     * @brief Choose the attack data the effect hits with.
     * @param kind Kind of attack.
     * @param index Index of the attack within its kind.
     */
    void set_attack(s32 kind, s32 index)
    {
        attack_kind = kind;
        attack_index = index;
    }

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

    u8 unk2ac[0x4];
    FieldVec4A direction;
    FieldVec4A hit_flash_color;
    FieldShapeResource shape;
    s32 shape_data;
    LibParticleEmitter** emitters;
    LibClass174AC0* filters[EFFECT_FILTER_COUNT];
    LibLight* lights[EFFECT_LIGHT_COUNT];
    float hit_timers[EFFECT_HIT_TIMER_COUNT];
    void* target;
    void* attacker;
    void* shape_node;
    BattleSequencer* sequencer;
    s32* sounds;
    s32 sound_count;
    s32 sound_fade_time;
    float hit_interval;
    float unk354;
    s32 attack_kind;
    s32 attack_index;
    float fade_rate;
    float fade_timer;
    float timer;
    u8 state;
    u8 second_step;
    u8 unk36e;
    u8 third_step;
#ifndef SO3_BATTLE_3253
    s32 hit_emitter_index;
    float unk374;
#endif
    BattleHitOverride hit_override;
    s32 power;
#ifndef SO3_BATTLE_3253
    float power_rate;
#endif
    u8 hit_override_flags;
    u8 emitter_count;
    u8 hit_mode;
    u8 hit_flash_kind;
    u8 unk39c;
    u8 is_finished;
    u8 has_started_fading;
    u8 ends_itself;
    u8 has_filters;
    u8 waits_for_particles;
    u8 takes_rotation_direction;
    u8 has_fog;
    u8 owns_shape_data;
    u8 follows_owner_position;
    u8 follows_owner_rotation;
#ifndef SO3_BATTLE_3253
    u8 follows_owner_direction;
#endif
    u8 stops_emitters_at_end;
    u8 is_fading;
    u8 shape_follows_node;
    u8 unk3ab;
    u8 unk3ac;
#ifdef SO3_BATTLE_3253
    u8 unk3ad[0x24];
    BattleShapeLines* shape_lines;
    u8 unk3d5[0x8];
#else
    u8 unk3ad[0x3];
    s32 unk3b0;
    s8 unk3b4;
    s8 unk3b5;
    u8 unk3b6[0x2];
    s32 unk3b8;
    s32 unk3bc;
    s32 unk3c0;
    s32 unk3c4;
    s32 unk3c8;
    float unk3cc;
    s8 unk3d0;
    u8 unk3d1[0xF];
#endif
};

/**
 * Effect that another effect shows at one of its control nodes. The track of the node rises to 1 where the child appears
 * and to 2 when the node is done with it.
 */
struct BattleEffectChild
{
    BattlePolygonFilter* effect;
    LibTransform* node;
    LibTrackRoot* marker_track;
    s32 model_data;
    s32 animation_data;
    s16 slot;
    s16 pool;
    s32 serial;
};

/** Battle effect made of a body and its owner, with vtable D_16F580 in main data. */
class BattleEffect : public BattleEffectBody, public BattleEffectOwner
{
public:
    BattleEffect();

    virtual ~BattleEffect()
    {
    }

    /** @brief Advance the effect and its child effects, test hits, and release the effect when its end is reached. */
    virtual void update();

    /**
     * @brief Create the effect's model and find its emitters, filters and lights by name.
     * @param model_data Model file.
     * @param animation_data Animation file, or zero.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero to free the shape file with the effect.
     * @return Whether loading worked.
     */
    virtual u8 load(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

    /** @brief Fade out the model, the filters and the lights and stop the emitters. The effect is finished once nothing is visible. */
    virtual void fade_out();

    virtual void link_owner();

    /**
     * @brief Set up a child effect that is shown at one of the effect's control nodes.
     * @param index Number of the child, which is also the number of its node.
     * @param model_data Model file of the child.
     * @param animation_data Animation file of the child.
     */
    void attach_child(s32 index, s32 model_data, s32 animation_data);

    /**
     * @brief Start a sequence that belongs to the effect.
     * @param data Sequence data.
     * @param stays_in_place Zero to play from the effect, nonzero to play from the place where the effect is now.
     */
    void start_sequencer(void* data, s32 stays_in_place);

#ifndef SO3_BATTLE_3253
    /** @brief Let the child effects fade out where they are and release the effect. */
    void release_with_children();
#endif

    /** @brief Let the weapon of the combo fly away the first time this is called. */
    void fade_out_dream_combo();

    /** @brief Find the joints of the rabbit in its new model. */
    void find_gremlin_rabbit_joints();

    /**
     * @brief Hit an actor and show the impact.
     * @param origin Position the hit comes from.
     * @param point Position of the contact.
     * @param hit_actor Actor that was hit.
     */
    void hit_actor_with_dream_combo(void* origin, void* point, void* hit_actor);

    /**
     * @brief Hit an actor with the whirlwind. The hit has no origin.
     * @param origin Unused.
     * @param contact_point Point of contact.
     * @param actor Actor that was hit.
     */
    void hit_actor_with_fujin(s32 origin, void* contact_point, void* actor);

    /**
     * @brief Hit an actor with the power of the bullet.
     * @param origin Position the hit comes from.
     * @param point Position of the contact.
     * @param hit_actor Actor that was hit.
     */
    void hit_actor_with_gravity_bullet(void* origin, void* point, void* hit_actor);

    /**
     * @brief Start the item effect on an actor and let it end after 0.8 seconds.
     * @param model_data Model file.
     * @param actor Actor that receives the effect.
     * @return One if the effect started, zero otherwise.
     */
    s32 start_timed_item_effect(void* model_data, void* actor);

    BattleEffectChild children[EFFECT_CHILD_COUNT];
    float hit_start_time;
    float hit_end_time;
    u8 loops_motion;
    u8 animates_shape;
    u8 has_child_effects;
    u8 unk45b[0x5];
};

/** Battle effect made of a single model and its owner, with vtable D_16F5E0 in main data. */
class BattleModelEffect : public BattleModelObject, public BattleEffectOwner
{
public:
    virtual ~BattleModelEffect()
    {
    }

    /** @brief Advance the effect, test hits, and release the effect when its end is reached. */
    virtual void update();

    /**
     * @brief Create the effect's model and find its emitters, filters and lights by name.
     * @param model_data Model file.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero to free the shape file with the effect.
     * @return Whether loading worked.
     */
    virtual u8 load(void* model_data, s32 shape_data, s32 owns_shape_data);

    /** @brief Fade out the model, the filters and the lights and stop the emitters. The effect is finished once nothing is visible. */
    virtual void fade_out();

    virtual void link_owner();

    /**
     * @brief Start a sequence that belongs to the effect.
     * @param data Sequence data.
     * @param stays_in_place Zero to play from the effect, nonzero to play from the place where the effect is now.
     */
    void start_sequencer(void* data, s32 stays_in_place);
};

/** Scene with vtable D_16D440 in main data. */
class BattleGutsGuardScene : public LibScene
{
public:
    virtual ~BattleGutsGuardScene()
    {
    }

    virtual void* create_object(u8 kind);
};

/** Who an added attack comes from, whom it hits, and how hard. */
struct BattleAddedAttackSettings
{
    BattleActor* attacker;
    BattleActor* target;
    const FieldVec4A* position;
    s32 hp_damage;
    s32 mp_damage;
};

class FieldVec4A;

/** Battle object with vtable D_15EDC0 in main data. */
class BattleAddedAttackShot : public BattleModelEffect
{
public:
    BattleAddedAttackShot()
    {
#ifndef SO3_BATTLE_3253
        unk23c = 0x22;
#endif
    }

    virtual ~BattleAddedAttackShot()
    {
    }

    /**
     * @brief Find an actor of one side near a point and remember it together with the place of the hit.
     * @param point Position to test.
     * @param side Side of the actors to test.
     * @param distance Greatest distance.
     * @return One if there is such an actor.
     */
    u8 find_shot_hit(void* point, u8 side, float distance);

    /**
     * @brief Set the flight direction from where the target is.
     *
     * The modes are: 1 away on the level, 2 toward it but rising or falling the other way, 3 straight at it, 4 away
     * and up, 5 away in a high arc, 6 random and up.
     *
     * @param mode Mode, 1 to 6. Others mean straight away from the target.
     * @param position Position of the shot, or null for the effect's own.
     */
    void set_shot_direction(u32 mode, const FieldVec4A* position);

    u8 unk220[0x10];
    BattleActor* hit_actor;
    s32 hp_damage;
    s32 mp_damage;
    s32 unk23c;
};

#endif
