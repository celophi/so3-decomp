#ifndef SO3_OVERLAYS_1067_00_CHARACTER_ACTOR_H
#define SO3_OVERLAYS_1067_00_CHARACTER_ACTOR_H

#include "types.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/event_shapes.h"

class FieldCharacterActor;
class FieldFootPlacement;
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
 * @brief Free the helpers setup_actor_helpers creates (feet, eye blend, morphs, face state, map effect) and clear
 * the look-at helper's two counters.
 * @param actor Actor to update.
 * @param mode Release mode; the actor's own release passes zero.
 */
void release_actor_helpers(FieldCharacterActor* actor, s32 mode);

/**
 * @brief Set up an actor's feet, look-at helper, blend state, morph fades, face state and map effect from its models.
 * @param object Actor to set up.
 */
void setup_actor_helpers(void* object);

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

/** Shape the actor currently overlaps, with its still-touching flag. */
struct FieldShapeContact
{
    struct FieldEventShape* shape;
    u8 active;
    u8 unk05[3];
};

/** Lib-heap record in one of FieldCharacterActor's four dangling slots: a scene entry that swings under gravity. */
struct FieldDanglingSlot
{
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /**
     * @brief Swing a dangling slot's entry transform under gravity towards the ground, keeping it at its rest length
     * from the transform, then turn the entry to point along the result.
     */
    void swing_under_gravity();

    /** @brief Start with no entry, no child and the flag clear. */
    FieldDanglingSlot()
    {
        entry = 0;
        child = 0;
        is_initialized = 0;
        fall_speed = 0;
    }

    u8 unk00[0x10];
    FieldVec4A tip;
    FieldCharacterActor* owner;
    LibTransform* transform;
    LibTransform* entry;
    LibTransform* child;
    float rest_length;
    float rest_height;
    float ground_clearance;
    float fall_speed;
    u8 is_initialized : 1;
    u8 unk40_1_7 : 7;
    u8 unk41[0xF];
};

class LibScene;

/**
 * FieldAnimatedActor that walks by itself (wander, follow, track, push), with feet, a face, a look-at helper, a shadow
 * and dangling slots, and can be streamed in and out; vtable D_152F00 in main data. Its constructor sets
 * FIELD_TYPE_CHARACTER.
 */
class FieldCharacterActor : public FieldAnimatedActor
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Initialize the inherited actor and its resource state. */
    FieldCharacterActor();

    /** @brief Destroy the object. */
    virtual ~FieldCharacterActor();

    /** @brief Clear the parent link, release the motion state, child and resources, free the slots, then release the base. */
    virtual void release();

    /**
     * @brief Test whether the object may act now.
     * @return True when it may.
     */
    virtual bool is_active();

    /**
     * @brief Start the actor: unless it is held, run the base start, mark it started and set up its motion;
     * a held actor only clears its first two state bits.
     * @return Zero when the base start fails, otherwise one.
     */
    virtual s32 reload();

    /**
     * @brief Run the base handler, then give the shadow the actor's colour and pass the argument on to it.
     * @param arg Argument passed through.
     */
    virtual void apply_blend_mode(void* arg);

    /**
     * @brief Take the base ground height, then track the ground ahead of the actor and the slope towards it.
     * @return Ground height.
     */
    virtual float query_ground_height();

    /** @brief Update the actor. */
    virtual void update();

    /** @brief Refresh the attachments, then the child objects while the object may act. */
    virtual void apply_motion();

    /**
     * @brief Run FieldActor's handler, then take the actor's ground position and pending pose, and unless flag
     * 0x20 is set, turn towards the focus actor over a quarter second.
     */
    virtual void run_event_script();

    /**
     * @brief Run FieldActor's handler, then make the position the actor's home position.
     * @param value Vector to copy.
     */
    virtual void set_position(const FieldVec4A* value);

    /**
     * @brief Reload the actor's resource, then reset its state flags.
     * @return Zero when the resource could not be loaded, otherwise one.
     */
    virtual s32 reload_after_hold();

    /**
     * @brief Load the 'CHAR' model of every alternative model node, then make sure the actor's own model has a flagged
     * node, refresh the actor and parent its transform to the field root's.
     * @param key Load key passed through to the base load.
     * @return 1 on success, 0 when the actor is not ready or the node can't be allocated.
     */
    virtual s32 load_resource(s32 key);

    /**
     * @brief Run FieldAnimatedActor's copy and, when it succeeds, set up the actor's helpers.
     * @param other Actor to copy.
     * @return 1 when set up; otherwise 0.
     */
    virtual s32 copy_from(void* other);

    /**
     * @brief Show or hide the actor, then its shadow's marked entries.
     * @param enable Nonzero to show the actor.
     * @param update Nonzero to store the setting on the actor.
     */
    virtual void set_visible(u8 enable, s32 update);

#ifndef SO3_FIELD_1070
    /** @brief Clear the actor command queue, and pick the track back up when the actor moves along one. */
    virtual void clear_commands();
#endif

    /** @brief Play the actor's idle motion, then go back to its default (or alternate idle) key table and movement state 0. */
    virtual void play_idle_motion();

    /**
     * @brief Set the colour of each renderable entry's first kind 6 link to white or black, following the lit flag.
     *
     * Runs only while the refresh flag is set and clears it once the colour is white.
     */
    void apply_lit_colour();

    /**
     * @brief Fill the actor's dangling slots from the scene entries whose name starts with "JOINT", each with its first
     * child whose name starts with "GRAVITY".
     * @param create Nonzero to allocate each slot; zero to refill the existing ones, stopping at the first empty one.
     */
    void fill_slots_from_scene(s32 create);

    /**
     * @brief Make a model the actor's current scene and bind its transform entries.
     *
     * The motion list replays its current node on the new model, drops its nodes and rebinds its target.
     * @param model Model to switch to.
     * @param flag Nonzero when the model's node is being released.
     */
    void set_current_model(LibScene* model, s32 flag);

    /**
     * @brief Switch the actor to MOVE_MODE_PUSHED, unless it is in an event, and set its scaled push vector.
     * @param direction Push direction.
     */
    void start_push(const FieldVec4B* direction);

    /**
     * @brief Pass a mouth shape to the actor's face cells, or to its four mouth morphs when it has none.
     * @param mouth_shape Mouth shape, or zero for closed; nonzero also sets blink_timer to 5.
     * @param weight Weight from 0 to 1 for the morph numbered by the shape.
     */
    void send_face_event(u8 mouth_shape, float weight);

    /**
     * @brief Switch the actor to MOVE_MODE_TRACK, remembering the mode it leaves, and reset its key table unless
     *        TRACK_UPDATE_KEEP_KEY_TABLE is set.
     * @param flags TRACK_UPDATE_ bits, stored as update_mode.
     * @param value Lean scale.
     */
    virtual void start_track_mode(u8 flags, float value);

    /**
     * @brief End the actor's event: go back to the movement mode it had before the event, turn back to its pre-event
     *        rotation unless told not to, and hold the face for 15 ticks.
     */
    virtual void end_event();

    /**
     * @brief Set the movement state; MOVE_STATE_SCRIPTED also clears the eye blend's morph weight and value.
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
     * @return Zero when there is no current object to test against, otherwise one.
     */
    s32 steer_towards(const FieldVec4A* target, bool reset, FieldVec4B* out, const FieldVec4A* direction);

    /**
     * @brief Record a newly overlapping shape.
     * @param shape Shape to record.
     * @return One for a new entry, otherwise zero.
     */
    s32 record_overlapping_shape(FieldEventShape* shape);

    /**
     * @brief Drop recorded shapes that were removed or disabled, then run the context's shape list for the actor and its
     * slot-19 handler.
     * @param kind Shape evaluation kind; zero also allows the actor's own handler.
     * @return Bit 0 when a shape dispatched a command, bit 1 when the actor's handler fired.
     */
    u8 update_overlapping_shapes(u8 kind);

    /**
     * @brief Run the actor's base update unless the field is paused or the actor is busy.
     * @return True while the actor reports itself busy, otherwise false.
     */
    bool update_unless_paused();

    /**
     * @brief Stream a streamed actor: within range of the camera, load its resources and queue a reload request; once
     * it has been out of range for a while, request an unload. Fades it in and out with alpha fade commands.
     */
    void pre_update();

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
    FieldVec4A formation_rotation;
    FieldUpdateList alternate_models;
    u32 follow_target_id;
    float follow_min_distance;
    float follow_max_distance;
    float event_face_timer;
    float blink_timer;
    float face_hold_timer;
    float lean_scale;
    float lean;
    float load_range_scale;
    float wander_drop;
    float wander_ground_offset;
    FieldDanglingSlot* dangling_slots[4];
    s8 slot_count;
    u8 rebuild_slots : 1;
    u8 ignores_load_range : 1;
    u8 in_base_update : 1;
    u8 is_lit : 1;
    u8 light_refresh : 1;
    u8 stays_grounded : 1;
    u8 unk4a5_6 : 1;
    u8 unk4a5_7 : 1;
    u8 unk4a6[2];
    FieldShapeContact shape_contacts[8];
    u8 unk4e8[8];
    FieldVec4A wander_center;
    FieldVec4B wander_target;
    FieldVec4A applied_velocity;
    FieldVec4B push_velocity;
    FieldVec4B home_position;
    float move_speed;
    float idle_time;
    FieldReflectionObject* reflection;
    float unk54c;
    float unk550;
    float ground_height;
    float ground_ahead;
    float previous_ground_ahead;
    float previous_slope;
    float slope;
    float landing_timer;
    float fade_in_timer;
    float steer_heading;
    float steer_offset;
    u32 head_entry;
    FieldFootPlacement* left_foot;
    FieldFootPlacement* right_foot;
    FieldFaceBlendState* eye_blend;
    FieldLookAtState* look_at;
    void* map_effect;
    FieldMorphFade* mouth_morphs[4];
    FieldFaceCells* face;
    FieldMorphFade* expression_morphs[6];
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
    u8 update_mode;
    u8 follows_track : 1;
    u8 steer_blocked : 1;
    u8 is_streamed : 1;
    u8 load_requested : 1;
    u8 load_finished : 1;
    u8 fades_in : 1;
    u8 unk5cd_6_7 : 2;
};

/** Map effect a field map runs once per frame, with vtable D_152ED0 in main data. */
class FieldMapEffect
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
