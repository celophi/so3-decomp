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
class LibParticleCell;
class LibParticleEmitter;
class LibTrackRoot;

class FieldVec4A;

/** Values of the attacker that a hit of an effect can replace. A ranged hit does not act back on the attacker, such as by the recoil from a guard. */
enum BattleHitOverrideFlag
{
    HIT_OVERRIDES_KNOCKBACK = 0x1,
    HIT_OVERRIDES_SOUND = 0x2,
    HIT_OVERRIDES_KNOCKBACK_POWER = 0x4,
    HIT_OVERRIDES_KNOCKBACK_RESISTANCE = 0x8,
    HIT_OVERRIDES_DOWN_CHANCE = 0x10,
    HIT_IS_RANGED = 0x20
};

/** What ends an effect; the limit that goes with it is end_limit. Any other mode ends the effect at once. */
enum BattleEffectEndMode
{
    EFFECT_ENDS_WHEN_TRANSPARENT = 0,
    EFFECT_ENDS_AFTER_SECONDS = 1,
    EFFECT_ENDS_WITH_MOTION = 3,
    EFFECT_ENDS_AT_MARKER = 4
};

/** Color of the sparks that an effect shows on a hit. It goes together with a BattleHitFlashSize. */
enum BattleHitFlashColor
{
    HIT_FLASH_NONE = 0x0,
    HIT_FLASH_RED = 0x1,
    HIT_FLASH_YELLOW = 0x2,
    HIT_FLASH_GREEN = 0x3,
    HIT_FLASH_CYAN = 0x4,
    HIT_FLASH_BLUE = 0x5,
    HIT_FLASH_PURPLE = 0x6,
    HIT_FLASH_WHITE = 0x7,
    HIT_FLASH_OWN_COLOR = 0x8,
    HIT_FLASH_COLOR_MASK = 0xF
};

/** Size of the sparks that an effect shows on a hit. */
enum BattleHitFlashSize
{
    HIT_FLASH_SMALL = 0x0,
    HIT_FLASH_MEDIUM = 0x10,
    HIT_FLASH_LARGE = 0x20,
    HIT_FLASH_SIZE_MASK = 0xF0
};

/** What an effect hits when it is tested. */
enum BattleHitMode
{
    HIT_NOTHING = 0,
    HIT_FIRST = 1,
    HIT_EVERY_ACTOR = 2
};

/** What a hit test looks for. Without HITS_TARGET_SIDE the actors of the other side are hit, not those of the target's. */
enum BattleHitTarget
{
    HITS_TARGET_SIDE = 0x1,
    HITS_ACTORS = 0x2,
    HITS_OBJECTS = 0x4,
    HITS_GROUND = 0x8,
    HITS_ANYTHING = HITS_TARGET_SIDE | HITS_ACTORS | HITS_OBJECTS | HITS_GROUND,
    HITS_GROUND_SHAPE = 0x80
};

/** Parts of an effect's shape that a hit test can use. */
enum BattleHitShape
{
    FIRST_HIT_SHAPE = 0x4,
    SECOND_HIT_SHAPE = 0x8,
    THIRD_HIT_SHAPE = 0x10,
    FOURTH_HIT_SHAPE = 0x20
};

/** What BattleEffectOwner::find_effect_hit found. */
enum BattleHitResult
{
    HIT_RESULT_NOTHING = -1,
    HIT_RESULT_ACTOR = 0,
    HIT_RESULT_OBJECT = 1,
    HIT_RESULT_GROUND = 2,
    HIT_RESULT_LEFT_FIELD = 3
};

/** How BattleEffectOwner::get_target_scale fits an effect to its target. */
enum BattleTargetScaleMode
{
    SCALE_TO_LARGER_SIDE = 0,
    SCALE_TO_LARGER_SIDE_NARROW = 1,
    SCALE_EACH_SIDE = 2
};

/** Elements of a hit, one bit each, in the order of BattleActor::elemental_responses. */
enum BattleElement
{
    ELEMENT_NONE = 0,
    ELEMENT_EARTH = 0x1,
    ELEMENT_WATER = 0x2,
    ELEMENT_FIRE = 0x4,
    ELEMENT_WIND = 0x8
};

/** Where BattleAddedAttackShot::set_shot_direction sends a shot, as seen from its target. */
enum BattleShotDirection
{
    SHOT_FLIES_AWAY_LEVEL = 1,
    SHOT_FLIES_TOWARD_MIRRORED = 2,
    SHOT_FLIES_AT_TARGET = 3,
    SHOT_FLIES_AWAY_UPWARD = 4,
    SHOT_FLIES_AWAY_RISING = 5,
    SHOT_FLIES_ANYWHERE = 6
};

#define EFFECT_CHILD_COUNT 4
#define EFFECT_FILTER_COUNT 4
#define EFFECT_HIT_TIMER_COUNT 11
#define EFFECT_LIGHT_COUNT 4
#define OTHER_ATTACK_NUMBER 0x22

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

/** What BattleEffectOwner::find_effect_hit looks for, and where it stores the contact and the actor. */
struct BattleHitQuery
{
    const FieldVec4A* position;
    FieldVec4A* contact;
    BattleActor** actor;
    u8 hits_actors;
    u8 hits_objects;
    u8 hits_ground;
    u8 hits_target_side;
    u8 uses_ground_shape;
    u8 shape_mask;
};

/** Part of every battle effect that tests hits and owns the emitters and sounds, with vtable D_16F640 in main data. */
class BattleEffectOwner : public BattleModelSettings
{
public:
    BattleEffectOwner();

    /** @brief Free the shape file and the emitter list, and stop the sequencer and the sounds. */
    virtual ~BattleEffectOwner();

    /**
     * @brief React to a hit test that touched nothing.
     * @param origin Position the effect was tested at.
     */
    virtual void on_no_hit(const FieldVec4A* origin);

    /**
     * @brief Hit an actor with the effect. The overrides only last for this hit.
     * @param origin Position the hit comes from.
     * @param point Position of the contact.
     * @param actor Actor that was hit.
     */
    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    /**
     * @brief React to an object of the stage that the effect touched: the effect is finished.
     * @param origin Position the hit comes from.
     * @param point Position of the contact.
     */
    virtual void on_hit_object(const FieldVec4A* origin, const FieldVec4A* point);

    /**
     * @brief React to the ground that the effect touched: the effect is finished.
     * @param origin Position the hit comes from.
     * @param point Position of the contact.
     */
    virtual void on_hit_ground(const FieldVec4A* origin, const FieldVec4A* point);

    /**
     * @brief React to an effect that is far outside the field: the effect is finished.
     * @param origin Position the effect was tested at.
     */
    virtual void on_leave_field(const FieldVec4A* origin);

    /** @brief Let the particles of every emitter fade out, unless they already do. */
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
     * @param mode How to fit it.
     */
    void get_target_scale(FieldVec4A* scale, s32 mode);

    /**
     * @brief Report whether any emitter of the effect still shows particles. Emitters whose particles never move or never end don't count.
     * @return One if a particle is alive, zero otherwise.
     */
    u8 has_live_particles();

#ifndef SO3_BATTLE_3253
    /**
     * @brief Set how long an effect cannot hit an actor again.
     * @param actor Actor to protect.
     * @param time Time in ticks.
     */
    void set_effect_hit_timer(void* actor, float time);
#endif

    /**
     * @brief Show a burst of sparks where the effect hit something.
     * @param position Position of the hit.
     */
    void show_hit_flash(const FieldVec4A* position);

    /**
     * @brief Choose the sparks that the effect shows on a hit.
     * @param kind A BattleHitFlashColor and a BattleHitFlashSize together, or HIT_FLASH_NONE.
     * @param color Color for HIT_FLASH_OWN_COLOR, or null to keep it.
     */
    void set_hit_flash(u8 kind, const FieldVec4A* color);

#ifndef SO3_BATTLE_3253
    /** @brief Hit the actors of the target's side that touch a live particle of the emitter hit_emitter_index. */
    void test_particle_hits();
#endif

    /** @brief Test the line that test_effect_line_hit stored: HIT_FIRST stops at the first thing touched, HIT_EVERY_ACTOR hits every actor on it. */
    void trace_effect_line();

    /** @brief Run trace_effect_line with the stack on the scratchpad. */
    void trace_effect_line_on_scratchpad();

    /**
     * @brief Test a line for hits and tell the effect what it touched.
     * @param position Current position of the effect.
     * @param start Start of the line.
     * @param end End of the line.
     * @param target_flags BattleHitTarget bits.
     * @param radius Radius around the line.
     */
    void test_effect_line_hit(const FieldVec4A* position, const FieldVec4A* start, const FieldVec4A* end, u8 target_flags, float radius);

    /** @brief Find the first thing that the shape touches for the query that find_effect_hit stored, and store what it was. */
    void search_effect_hit();

    /** @brief Run search_effect_hit with the stack on the scratchpad. */
    void search_effect_hit_on_scratchpad();

    /**
     * @brief Find the first thing that the effect's shape touches.
     * @param query What to test, and where to store what was hit.
     * @return A BattleHitResult.
     */
    s32 find_effect_hit(const BattleHitQuery* query);

    /** @brief Run the test that test_effect_hit stored: HIT_FIRST stops at the first thing touched, HIT_EVERY_ACTOR hits every actor whose timer ran out. */
    void apply_effect_hits();

    /** @brief Run apply_effect_hits with the stack on the scratchpad. */
    void apply_effect_hits_on_scratchpad();

    /**
     * @brief Test the effect's shape for hits and tell the effect what it touched.
     * @param position Current position of the effect.
     * @param target_flags BattleHitTarget bits.
     * @param shape_mask Shapes to test, one bit each.
     */
    void test_effect_hit(const FieldVec4A* position, u8 target_flags, u8 shape_mask);

    /**
     * @brief Get the position of one of the effect's emitters.
     * @param position Receives the position.
     * @param index Emitter.
     * @return Whether the emitter exists.
     */
    u8 get_emitter_position(FieldVec4A* position, u8 index);

    /**
     * @brief Get one of the effect's emitters.
     * @param index Emitter.
     * @return The emitter, or null.
     */
    LibParticleEmitter* get_effect_emitter(u8 index);

    /** @brief Stop the effect's emitters. Particles that are alive stay. */
    void stop_effect_emitters();

    /** @brief Stop the sequencer and all sounds of an effect. */
    void stop_effect_sounds();

#ifdef SO3_BATTLE_3253
    /** @brief Show or hide the shape lines of an effect as the debug option says. */
    void update_effect_shape_lines();
#endif

    /**
     * @brief Tell the effect whom it belongs to and whom it is aimed at.
     * @param new_target Actor it is aimed at, or null.
     * @param new_attacker Actor it belongs to.
     */
    void set_actors(BattleActor* new_target, BattleActor* new_attacker)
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

    FieldVec4A direction;
    FieldVec4A hit_flash_color;
    FieldShapeResource shape;
    s32 shape_data;
    LibParticleEmitter** emitters;
    LibClass174AC0* filters[EFFECT_FILTER_COUNT];
    LibLight* lights[EFFECT_LIGHT_COUNT];
    float hit_timers[EFFECT_HIT_TIMER_COUNT];
    BattleActor* target;
    BattleActor* attacker;
    LibTransform* shape_node;
    BattleSequencer* sequencer;
    s32* sounds;
    s32 sound_count;
    s32 sound_fade_time;
    float hit_interval;
    float hit_reach;
    s32 attack_kind;
    s32 attack_index;
    float fade_rate;
    float fade_timer;
    float timer;
    u8 state;
    u8 second_step;
    u8 extra_step;
    u8 third_step;
#ifndef SO3_BATTLE_3253
    s32 hit_emitter_index;
    float particle_hit_distance;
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
    u8 hits_near_only;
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
    u8 runs_on_scratchpad;
    u8 hit_has_no_origin;
    const FieldVec4A* tested_position;
    u8 tested_targets;
    u8 tested_shapes;
    const BattleHitQuery* hit_query;
    s32 hit_result;
    const FieldVec4A* line_position;
    const FieldVec4A* line_start;
    const FieldVec4A* line_end;
    float line_radius;
    u8 line_targets;
#ifdef SO3_BATTLE_3253
    BattleShapeLines* shape_lines;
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

/** Effect of an attack that an item factor adds to a hit, with vtable D_15EDC0 in main data. */
class BattleAddedAttackShot : public BattleModelEffect
{
public:
    BattleAddedAttackShot()
    {
#ifndef SO3_BATTLE_3253
        source_attack_number = OTHER_ATTACK_NUMBER;
#endif
    }

    virtual ~BattleAddedAttackShot()
    {
    }

    /**
     * @brief Load the model of the effect from the common battle file.
     * @param model A BattleItemAttackModel.
     * @return Whether it could be loaded.
     */
    bool load_shot_model(s32 model);

    /**
     * @brief Move the effect and the place its sounds come from.
     * @param place New position.
     */
    void place_effect(const FieldVec4A* place);

    /**
     * @brief Get one of the emitters of the effect.
     * @param index Emitter.
     * @return The emitter, or null.
     */
    LibParticleEmitter* get_shot_emitter(s32 index) const;

    /**
     * @brief Draw the particle of a shot no longer.
     * @param cell Particle of the shot, which is forgotten.
     * @param index Number of the particle.
     */
    void remove_shot_cell(LibParticleCell*& cell, u32 index);

    /**
     * @brief Fade the particle of a shot and remove it at the end.
     * @param cell Particle of the shot, which is forgotten at the end.
     * @param index Number of the particle.
     * @param speed Opacity lost per frame.
     * @param is_gone Receives whether the particle is gone.
     */
    void fade_shot_cell(LibParticleCell*& cell, u32 index, float speed, bool& is_gone);

    /**
     * @brief Hit an actor with a shot. Each hit does up to a sixteenth more than the damage of the effect.
     * @param actor Actor that is hit.
     * @param origin Position the hit comes from.
     * @param place Place of the hit.
     * @param element A BattleElement.
     */
    void hit_actor_with_shot(BattleActor* actor, FieldVec4A* origin, FieldVec4A* place, s32 element);

    /**
     * @brief Hit the actor that was found last and play the sound of the hit at it.
     * @param origin Position the hit comes from.
     * @param element A BattleElement.
     * @param sound Sound number.
     */
    void hit_found_actor(FieldVec4A* origin, s32 element, s32 sound);

    /**
     * @brief Make room for the sounds of the effect.
     * @param count Number of sounds that can play at once.
     */
    void make_sound_slots(s32 count);

    /** @brief Stop the sequencer and the sounds of the effect and free its sound list. */
    void stop_shot_sounds();

    /**
     * @brief Play a sound from the effect, unless all of its sounds are still playing.
     * @param sound Sound number.
     * @param pitch Pitch offset.
     */
    void play_shot_sound(s32 sound, s32 pitch);

    /**
     * @brief Find an actor of one side near a point and remember it together with the place of the hit.
     * @param point Position to test.
     * @param side Side of the actors to test.
     * @param distance Greatest distance.
     * @return One if there is such an actor.
     */
    u8 find_shot_hit(FieldVec4A* point, u8 side, float distance);

    /**
     * @brief Get the place on the surface of an actor that faces a point, at half its height.
     * @param actor The actor.
     * @param output Receives the place.
     * @param point The point.
     */
    void get_near_side_of_actor(const BattleActor* actor, FieldVec4A* output, const FieldVec4A* point);

    /**
     * @brief Turn the flight direction toward the target, unless the target is down.
     * @param turn_speed Greatest turn per frame, in radians.
     * @param shot_position Position of the shot, or null for the effect's own.
     * @param shot_direction Current direction, or null for the effect's own.
     */
    void turn_shot_toward_target(float turn_speed, const FieldVec4A* shot_position, const FieldVec4A* shot_direction);

    /**
     * @brief Set the flight direction from where the target is.
     * @param mode A BattleShotDirection.
     * @param shot_position Position of the shot, or null for the effect's own.
     */
    void set_shot_direction(u32 mode, const FieldVec4A* shot_position);

    FieldVec4A hit_place;
    BattleActor* hit_actor;
    s32 hp_damage;
    s32 mp_damage;
    s32 source_attack_number;
};

#endif
