#ifndef SO3_OVERLAYS_1067_00_CHARACTER_ACTOR_H
#define SO3_OVERLAYS_1067_00_CHARACTER_ACTOR_H

#include "types.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/event_shapes.h"

class FieldCharacterActor;
class FieldFootPlacement;
class FieldModelEffect;
class FieldMorphFade;
class FieldReflectionObject;
struct FieldLookAtState;
class FieldExtraMatrixTransform;
struct FieldVec4A;
struct FieldVec4B;

/**
 * @brief Show or hide every model part of a reflection.
 * @param object Reflection.
 * @param value Nonzero to show.
 */
void set_reflection_visible(FieldReflectionObject* object, u8 value);

/**
 * @brief Free the helpers setup_actor_helpers creates (feet, eyes, morphs, mouth cells, model effect) and make
 * the look-at helper forget its head and target.
 * @param actor Actor to update.
 * @param mode Unused.
 */
void release_actor_helpers(FieldCharacterActor* actor, s32 mode);

/**
 * @brief Set up an actor's feet, look-at helper, eyes, morph fades, mouth cells and model effect from its models.
 * @param actor Actor to set up.
 */
void setup_actor_helpers(FieldCharacterActor* actor);

/**
 * @brief Get the head of the actor's look-at helper.
 * @param object Actor.
 * @return The head, or null when the actor has no look-at helper.
 */
FieldExtraMatrixTransform* get_look_at_head(FieldCharacterActor* object);

/** How FieldCharacterActor::step_motion moves the actor. */
enum FieldMoveMode
{
    MOVE_MODE_NONE = 0,
    MOVE_MODE_WANDER = 1,
    MOVE_MODE_FOLLOW = 2,
    MOVE_MODE_TRACK = 3,
    MOVE_MODE_CHASE = 4,
    MOVE_MODE_PUSHED = 5,
    MOVE_MODE_KNOCKBACK = 6
};

/** Event shape the actor stands in; active is cleared on every update and set again while the actor is still inside. */
struct FieldShapeContact
{
    struct FieldEventShape* shape;
    u8 active;
};

#define FIELD_MAX_WAGONS 4
#define FIELD_MAX_SHAPE_CONTACTS 8
#define FIELD_MOUTH_MORPH_COUNT 4
#define FIELD_EXPRESSION_MORPH_COUNT 6

/** Wagon that a pack animal pulls; it is part of the animal's model. */
struct FieldTowedWagon
{
    static void* operator new(u32 size);

    static void operator delete(void* object);

    /**
     * @brief Pull the wagon along behind its owner, on the ground unless the owner flies, and point its hitch at it.
     */
    void follow_owner();

    /** @brief Start attached to nothing. */
    FieldTowedWagon()
    {
        hitch = 0;
        body = 0;
        is_initialized = 0;
        fall_speed = 0;
    }

    u8 unk00[0x10];
    FieldVec4A position;
    FieldCharacterActor* owner;
    LibTransform* owner_transform;
    LibTransform* hitch;
    LibTransform* body;
    float length;
    float hitch_offset_y;
    float ground_clearance;
    float fall_speed;
    u8 is_initialized : 1;
};

class LibScene;

/**
 * FieldAnimatedActor that walks by itself (wander, follow, track, push), with feet, a face, a look-at helper, a shadow
 * and wagons, and can be streamed in and out; vtable D_152F00 in main data. Its constructor sets
 * FIELD_TYPE_CHARACTER.
 */
class FieldCharacterActor : public FieldAnimatedActor
{
public:
    static void* operator new(u32 size);

    static void operator delete(void* object);

    /** @brief Initialize the inherited actor and its resource state. */
    FieldCharacterActor();

    /** @brief Destroy the object. */
    virtual ~FieldCharacterActor();

    /** @brief Release the helpers, reflection, alternative models and wagons, then the base. */
    virtual void release();

    /**
     * @brief Test whether the object may act now.
     * @return True when it may.
     */
    virtual bool is_active();

    /**
     * @brief Start the actor and attach its wagons; a streamed one is only marked as not unloaded, since its update
     * loads it.
     * @return False when the base reload fails.
     */
    virtual bool reload();

    /**
     * @brief Set the blend mode, and give the reflection the same mode and colour.
     * @param mode Blend mode.
     */
    virtual void apply_blend_mode(s32 mode);

    /**
     * @brief Take the base ground height, then track the ground ahead of the actor and the slope towards it.
     * @return Ground height.
     */
    virtual float query_ground_height();

    /** @brief Update the actor. */
    virtual void update();

    /** @brief Apply the actor's motion to its model, then have its wagons follow it. */
    virtual void apply_motion();

    /**
     * @brief Start the talk event, remember the rotation and movement mode to go back to, and turn to the player
     * unless ACTOR_FLAG_NO_EVENT_TURN is set.
     */
    virtual void run_event_script();

    /**
     * @brief Move the actor, then make the position the actor's home position.
     * @param value Vector to copy.
     */
    virtual void set_position(const FieldVec4A* value);

    /**
     * @brief Load a streamed actor's model once its resources are in memory, and start loading its motions.
     * @return Zero when the resource could not be loaded, otherwise one.
     */
    virtual s32 reload_after_hold();

    /**
     * @brief Load the actor's own model and its alternative ones, set up its helpers and attach it to the field root.
     * @param key Resource key of its own model.
     * @return 1 on success, 0 when the base load fails or there is no memory for its own model's node.
     */
    virtual s32 load_resource(s32 key);

    /**
     * @brief Run FieldAnimatedActor's copy and, when it succeeds, set up the actor's helpers.
     * @param other Actor to copy.
     * @return 1 when set up; otherwise 0.
     */
    virtual s32 copy_from(void* other);

    /**
     * @brief Show or hide the actor, then its reflection.
     * @param enable Nonzero to show the actor.
     * @param update Nonzero to store the setting on the actor.
     */
    virtual void set_visible(u8 enable, s32 update);

#ifndef SO3_FIELD_1070
    /** @brief Clear the actor command queue, and pick the track back up when the actor moves along one. */
    virtual void clear_commands();
#endif

    /** @brief Stand still, from the first motion step on. */
    virtual void play_idle_motion();

    /** @brief Tint every model part black while the actor is unlit, and white once when it is lit again. */
    void apply_lit_colour();

    /**
     * @brief Find the wagons in the actor's model: each hitch is named "JOINT" and has the wagon, "GRAVITY", as a child.
     * @param create Nonzero to create the wagons; zero to attach the existing ones to a new copy of the model.
     */
    void bind_wagons(s32 create);

    /**
     * @brief Switch the actor to another model and go on with the same motion.
     * @param model Model to switch to.
     * @param is_own_model Whether it's the actor's own; an alternative model skips the motions loaded for the own one.
     */
    void set_current_model(LibScene* model, s32 is_own_model);

    /**
     * @brief Switch the actor to MOVE_MODE_PUSHED, unless it is in an event, and set its scaled push vector.
     * @param direction Push direction.
     */
    void start_push(const FieldVec4B* direction);

    /**
     * @brief Pass a mouth shape to the actor's mouth cells, or to its four mouth morphs when it has none.
     * @param mouth_shape Mouth shape, or zero for closed; nonzero also marks the actor as talking for 5 ticks.
     * @param weight Weight from 0 to 1 for the morph numbered by the shape.
     */
    void set_mouth_shape(u8 mouth_shape, float weight);

    /**
     * @brief Switch the actor to MOVE_MODE_TRACK, remembering the mode it leaves, and stand still unless
     *        TRACK_UPDATE_KEEP_MOTION_STEP is set.
     * @param flags TRACK_UPDATE_ bits, kept while the track runs.
     * @param lean_scale How far the character leans into turns.
     */
    virtual void start_track_mode(u8 flags, float lean_scale);

    /**
     * @brief End the actor's event: go back to the movement mode it had before the event, turn back to its pre-event
     *        rotation unless told not to, and give it 15 ticks to turn.
     */
    virtual void end_event();

    /**
     * @brief Set the movement state; MOVE_STATE_SCRIPTED also opens the eyes.
     * @param state Movement state.
     */
    void set_character_move_state(s32 state);

    /**
     * @brief Per-frame step run after the actor's timers: update both feet, then play a step sound for each foot that
     *        has just touched down.
     * @return Whether a step sound was queued.
     */
    bool update_footsteps();

    /**
     * @brief Test whether a streamed actor has been loaded.
     * @return True once its load was requested and has finished.
     */
    bool has_loaded() const
    {
        return load_requested ? load_finished : 0;
    }

    /**
     * @brief Test whether the actor counts as present: it isn't streamed, or its load was requested.
     * @return True when the actor isn't streamed or its load was requested.
     */
    bool is_resident() const
    {
        if (!is_streamed)
        {
            return true;
        }

        if (load_requested)
        {
            return true;
        }

        return false;
    }

    /**
     * @brief Steer the actor towards a target, turning away from walls in front of it.
     * @param target Target position.
     * @param reset Nonzero clears the steering state and the output.
     * @param out Receives the velocity.
     * @param direction Direction to use instead of the one towards the target, or null.
     * @return Zero when the actor or the map has no shapes to test, otherwise one.
     */
    s32 steer_towards(const FieldVec4A* target, bool reset, FieldVec4B* out, const FieldVec4A* direction);

    /**
     * @brief Record a newly overlapping shape.
     * @param shape Shape to record.
     * @return One for a new entry, otherwise zero.
     */
    s32 record_overlapping_shape(FieldEventShape* shape);

    /**
     * @brief Start the events of the shapes the actor stands in, and forget the shapes it has left.
     * @param kind FieldActorKinds value; the player also gets the events a button press starts.
     * @return Bit 0 when a shape started its event, bit 1 when a button press did.
     */
    u8 update_overlapping_shapes(u8 kind);

    /**
     * @brief Test whether the actor may run its own update; one that can't act yet gets only the base update.
     * @return True when it may; false while the field is paused or the actor can't act.
     */
    bool update_unless_paused();

    /**
     * @brief Stream a streamed actor: within range of the camera, load its resources and queue a reload request; once
     * it has been out of range for a while, request an unload. Fades it in and out with alpha fade commands.
     */
    void pre_update();

    /**
     * @brief Start waiting once the actor reaches its wander target, or after a second of getting nowhere.
     * @param distance Distance left to the target.
     * @param speed Distance the actor moved this frame.
     */
    void update_wander_wait(float distance, float speed);

    /**
     * @brief Pick a random distance to either side of the wander centre.
     * @return Distance from minus the wander radius up to the radius.
     */
    float random_wander_offset();

    /** @brief Pick a random place in the wander area to go to. */
    void pick_wander_target();

    /** @brief Move the transform back to the actor after testing another place with it. */
    void restore_transform();

    /**
     * @brief Make a move the actor's facing and velocity.
     * @param move Move to face along.
     */
    void face_along(const FieldVec4B& move);

    /** @brief Go back to the movement mode the actor had before it was pushed. */
    void end_push();

    /** @brief Advance the eyes, the expression and the mouth by a frame. */
    void update_face();

    /**
     * @brief Work out the actor's move for this frame from its movement mode, then update its face and attached objects.
     */
    virtual void step_motion();

    /**
     * @brief Run the base unload, then let go of the actor's shape models, held request and motion state.
     * @param mode Release mode; zero also forgets that a streamed actor's resources finished loading.
     */
    void unload(s32 mode);

    FieldVec4A previous_displacement;
    FieldVec4A smoothed_velocity;
    FieldVec4A formation_offset;
    FieldUpdateList alternative_models;
    u32 follow_target_id;
    float follow_min_distance;
    float follow_home_range;
    float turn_back_timer;
    float talk_timer;
    float mouth_hold_timer;
    float lean_scale;
    float lean;
    float load_range_scale;
    float wander_height;
    float wander_ground_offset;
    FieldTowedWagon* wagons[FIELD_MAX_WAGONS];
    s8 wagon_count;
    u8 rebuild_wagons : 1;
    u8 ignores_load_range : 1;
    u8 placed_on_ground : 1;
    u8 is_lit : 1;
    u8 light_refresh : 1;
    u8 skips_track_end : 1;
    FieldShapeContact shape_contacts[FIELD_MAX_SHAPE_CONTACTS];
    FieldVec4A wander_center;
    FieldVec4B wander_target;
    FieldVec4A applied_velocity;
    FieldVec4B push_velocity;
    FieldVec4B home_position;
    float move_speed;
    float breath_timer;
    FieldReflectionObject* reflection;
    float unk54c;
    float unk550;
    float ground_height;
    float ground_ahead;
    float previous_ground_ahead;
    float previous_slope;
    float slope;
    float footstep_delay;
    float unload_timer;
    float steer_heading;
    float steer_offset;
    void* door_entry;
    FieldFootPlacement* left_foot;
    FieldFootPlacement* right_foot;
    FieldActorEyes* eyes;
    FieldLookAtState* look_at;
    FieldModelEffect* model_effect;
    FieldMorphFade* mouth_morphs[FIELD_MOUTH_MORPH_COUNT];
    FieldMouthCells* mouth_cells;
    FieldMorphFade* expression_morphs[FIELD_EXPRESSION_MORPH_COUNT];
    float pushed_distance;
    s32 step_sound;
    u8 move_mode;
    u8 paused_move_mode;
    u8 move_mode_before_event;
    u8 pushed_move_mode;
    u8 step_sound_kind;
    u8 step_ground_kind;
    u8 step_sound_bank;
    u8 steer_hold;
    u8 track_update_flags;
    u8 track_finished : 1;
    u8 steer_blocked : 1;
    u8 is_streamed : 1;
    u8 load_requested : 1;
    u8 load_finished : 1;
    u8 fades_in : 1;
};

/** Effect that animates the surface of an actor's model, with vtable D_152ED0 in main data. */
class FieldModelEffect
{
public:
    /** @brief Advance the effect by a frame; the base effect does nothing. */
    virtual void update();
};

/**
 * @brief Dot product of two vectors' xyz parts.
 * @param left First vector.
 * @param right Second vector.
 * @return Dot product.
 */
static inline float dot_xyz(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4A dot;
    vu0_dot_xyz(&dot, &left, &right);
    return dot.x;
}

/**
 * @brief Replace a point with the track curve's point just before its end, when the track has a curve.
 * @param track Track to read.
 * @param point Receives the point.
 */
static inline void track_end_point(FieldMotionTrack* track, FieldVec4B& point)
{
    if (track->track)
    {
        point = track->track->evaluate(track->end_time - 0.01f);
    }
}

#endif
