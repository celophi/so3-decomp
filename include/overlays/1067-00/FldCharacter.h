#ifndef SO3_OVERLAYS_1067_00_FLD_CHARACTER_H
#define SO3_OVERLAYS_1067_00_FLD_CHARACTER_H

#include "types.h"
#include "overlays/1067-00/CharacterCommand.h"
#include "overlays/1067-00/map_object.h"
#include "overlays/1067-00/path_motion.h"

struct FieldShapeResource;
class FieldMapShapeChannel;
class FieldActor;
struct FieldShapeDescriptor;
struct FieldVec4A;
struct FieldVec4B;
class LibScene;
class LibTransform;

#define GRAVITY_CM_PER_S2 980.665f

/**
 * @brief Move a point along with the first animated map shape that touches another shape.
 * @param object Map shapes.
 * @param other Shape that may be touched, usually an actor's.
 * @param point Point to move by the map shape's motion since its last update.
 * @return One when a map shape touches it, otherwise zero.
 */
u8 carry_point_with_map_shape(struct FieldMapShapeChannel* object, struct FieldShapeResource* other, struct FieldVec4A* point);

/** Shape records of the first shape in the current shape test. */
extern struct FieldShapeRecord* g_shape_test_records;

extern FieldShapeRecord* g_hit_shape_records;

/**
 * Bits of FieldActor::actor_flags. Nothing tests ACTOR_FLAG_NO_REFLECTION: the command that sets it hides the reflection
 * itself, and the reflection comes back the next time the actor steps onto a mirror. ACTOR_FLAG_NO_TURN_ANIMATION stops the
 * stepping motion of a turn in place, not the turn. An actor with ACTOR_FLAG_PASS_THROUGH_OBJECTS isn't stopped by others,
 * but still stops them. An actor with ACTOR_FLAG_PROP is a thing, not somebody: it has no breath in cold air and no marker
 * on the map. ACTOR_FLAG_NO_FOOT_EFFECTS takes away a character's footprints, breath and map marker.
 */
enum FieldActorFlags
{
    ACTOR_FLAG_ALPHA_FADING = 0x1,
    ACTOR_FLAG_FLYING = 0x2,
    ACTOR_FLAG_PROP = 0x4,
    ACTOR_FLAG_NO_COLLISION = 0x8,
    ACTOR_FLAG_NO_EVENT_TURN = 0x20,
    ACTOR_FLAG_IN_EVENT = 0x40,
    ACTOR_FLAG_SNAP_TO_GROUND = 0x80,
    ACTOR_FLAG_AIRBORNE = 0x100,
    ACTOR_FLAG_ON_EDGE = 0x200,
    ACTOR_FLAG_COLOR_FADING = 0x400,
    ACTOR_FLAG_RIGID_BODY = 0x800,
    ACTOR_FLAG_HIT_OBJECT = 0x1000,
    ACTOR_FLAG_HIT_MAP = 0x2000,
    ACTOR_FLAG_DEFLECTED = 0x4000,
    ACTOR_FLAG_STEERING = 0x8000,
    ACTOR_FLAG_STOP_TRACK_ON_DEFLECT = 0x10000,
    ACTOR_FLAG_PUSHABLE = 0x20000,
    ACTOR_FLAG_PLAYER_PUSHABLE = 0x40000,
    ACTOR_FLAG_NO_FOOT_EFFECTS = 0x80000,
    ACTOR_FLAG_NO_TURN_ANIMATION = 0x100000,
    ACTOR_FLAG_EDGE_CLIMBING = 0x200000,
    ACTOR_FLAG_PASS_THROUGH_OBJECTS = 0x400000,
    ACTOR_FLAG_LEVEL_FACING = 0x800000,
    ACTOR_FLAG_FALL_THROUGH = 0x1000000,
    ACTOR_FLAG_NO_TURN_BACK = 0x2000000,
    ACTOR_FLAG_TALK_LINE_OF_SIGHT = 0x4000000,
    ACTOR_FLAG_IGNORE_GROUND = 0x8000000,
    ACTOR_FLAG_NO_REFLECTION = 0x10000000,
    ACTOR_FLAG_MOVED_BY_MAP = 0x20000000,
    ACTOR_FLAG_INSTANT_STATE_CHANGE = 0x40000000
};

/** Bits of FieldActor::footprint_flags; the top byte is the footprints' alpha, or zero for the default. */
enum FieldFootprintFlags
{
    FOOTPRINT_FLAG_ENABLED = 0x1
};

/** Values of FieldActor::actor_kind, which picks the shapes that block the actor. The player is a character during events. */
enum FieldActorKinds
{
    ACTOR_KIND_PLAYER = 0,
    ACTOR_KIND_CHARACTER = 1,
    ACTOR_KIND_ENEMY = 2
};

/** Bits of a shape's masks, which pick who it blocks; shapes start with the first two. */
enum FieldShapeMasks
{
    SHAPE_MASK_NON_PLAYER = 0x1,
    SHAPE_MASK_PLAYER = 0x2,
    SHAPE_MASK_CAMERA = 0x80,
    SHAPE_MASK_ALL = 0xFF
};

#define TRACK_WALK_SPEED 138.8889f

/** How start_track_mode makes the actor follow its motion track; a track speed of 1 is TRACK_WALK_SPEED, 5 km/h in cm/s. */
enum FieldTrackUpdateFlags
{
    TRACK_UPDATE_WALK = 0x1,
    TRACK_UPDATE_FACE_MOVE = 0x2,
    TRACK_UPDATE_KEEP_MOTION_STEP = 0x4
};

/** Low byte of a script packet: how the script was started. Returning from an event ends the actors' event. */
enum FieldScriptPacketModes
{
    SCRIPT_PACKET_PLAIN = 1,
    SCRIPT_PACKET_EVENT = 3,
    SCRIPT_PACKET_TOUCH = 4
};

/** Second byte of a script packet: what the high halfword is the id of. */
enum FieldScriptPacketKinds
{
    SCRIPT_PACKET_OBJECT = 2
};

/** The packet that runs a script for an object, started the way a FieldScriptPacketModes value says. */
#define OBJECT_SCRIPT_PACKET(object_id, mode) (((object_id) << 16) | (SCRIPT_PACKET_OBJECT << 8) | (mode))

// TODO: The first 0x34 bytes are a LibShapeTestResult, but deriving from it or holding one turns the game's
// member-by-member copies of a contact into block copies.
/**
 * Shape contact kept by an actor: a 0x60-byte copy of the Lib shape test's last result (the test kind, the shapes,
 * records and transforms that met, the probe), followed by the segment test's clip fractions and the sphere or box
 * test's matrix (its first word only) that the Lib keeps right after it.
 */
struct FieldActorContact
{
    u32 test_kind;
    FieldShapeDescriptor* owner;
    FieldShapeDescriptor* other_owner;
    FieldShapeRecord* record;
    FieldShapeRecord* other_record;
    LibTransform* transform;
    LibTransform* other_transform;
    const void* test_box;
    const void* test_sphere;
    const void* test_ray;
    const void* test_point;
    const void* segment_start;
    const void* segment_end;
    FieldVec4B segment_fractions;
    u32 test_matrix;
};

class FieldObject;

/**
 * Field object that moves: it keeps its motion step, its turn toward a target rotation, its parent attachment and the
 * shape contacts of its last collision test. Its vtable is D_152430 in main data.
 *
 * The velocity is the move it is trying to make, so it stays nonzero while a wall holds the actor back. The facing is the
 * last direction it turned to or moved in, and is zero until something sets it.
 */
class FieldActor : public FieldShapedObject
{
public:
    static void operator delete(void* object);

    /** @brief Initialize the actor fields and its embedded command list. */
    FieldActor();

    /** @brief Keep the current position as the previous one and clear the correction. */
    void begin_motion_frame()
    {
        previous_position = position;
        correction = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    }

    /** @brief Destroy the object. */
    virtual ~FieldActor();

    /** @brief Detach the actor and every actor attached to it, then stop its sounds and queue it for release. */
    virtual void release();

    /** @brief Update the base object and run the queued commands, then advance the turn toward the target rotation. */
    virtual void update();

    /**
     * @brief Load the actor resource through the base, make sure the motion track exists and apply the actor's
     *        'ATRC' resource.
     * @param key Resource key, or -1.
     * @return One on success, zero otherwise.
     */
    virtual s32 load_resource(s32 key);

    /**
     * @brief Copy another object's scene and shape channel.
     * @param other FieldShapedObject to copy.
     * @return One on success, zero if either copy fails.
     */
    virtual s32 copy_from(void* other);

    /**
     * @brief Restore the saved parent transform, unload the base object, save the motion track's keys and free the owned
     *        shape resource.
     * @param mode Release mode; the release ring passes zero, and only then are the keys saved.
     */
    virtual void unload(s32 mode);

    /**
     * @brief Load the base object again, reattach the actor to its parent and restore the motion track's keys.
     * @return False when loading or reattaching fails.
     */
    virtual bool reload();

    /**
     * @brief Test whether the actor is loaded, past its activation delay and not hidden.
     * @return True when it is.
     */
    virtual bool is_active();

    /**
     * @brief Copy the position, drop it to the ground unless the actor flies or is on an edge, then
     *        reset the previous position and the motion.
     * @param new_position New position, or null to keep the current one.
     */
    virtual void set_position(const FieldVec4A* new_position);

    /** @brief Apply the motion step, settle on the ground or follow the carrier, then sync the transform. */
    virtual void apply_motion();

    /**
     * @brief Run the event a button press starts where the actor stands. Only the player has any.
     * @return Always zero.
     */
    virtual s32 run_button_event()
    {
        return 0;
    }

    /**
     * @brief Query the scene's ground height under the actor, from 25 units lower (the y axis points down) while it is airborne.
     * @return Ground height.
     */
    virtual float query_ground_height();

    /** @brief Keep the current position as the previous one and reset the correction. */
    virtual void step_motion();

    /**
     * @brief Default move query: report no free move and no actor touched.
     * @param channel Unused.
     * @param other Unused.
     * @param position Unused.
     * @param offset Unused.
     * @param out Unused.
     * @param target Receives null.
     * @return Always zero.
     */
    virtual s32 query_move(FieldShapeChannel* channel, FieldShapeResource* other, const FieldVec4A* position,
                           const FieldVec4A* offset, FieldVec4A* out, FieldActor** target)
    {
        *target = 0;
        return 0;
    }

    /** @brief Test this frame's motion against the field and the other actors, and keep the part of it that is free. */
    virtual void resolve_collisions();

    /** @brief Default handler that performs no work. */
    virtual void step_physics();

    /** @brief End the actor's event: clear ACTOR_FLAG_IN_EVENT. */
    virtual void end_event();

    /**
     * @brief Start following the motion track. This class can't, so it does nothing.
     * @param flags TRACK_UPDATE_ bits.
     * @param lean_scale How far a character leans into turns.
     */
    virtual void start_track_mode(u8 flags, float lean_scale)
    {
    }

    /** @brief Keep the current position, clear the displacement, correction, turn and alpha fade, then the commands. */
    virtual void stop_motion();

    /**
     * @brief Put the actor's scene entry and its descendants in a draw layer.
     * @param flags Bit 0 clears the layer; otherwise the lowest set bit above it selects layer 1 to 31.
     */
    virtual void set_draw_layers(u32 flags);

    /**
     * @brief Test whether the actor is moving.
     * @return True when the displacement is nonzero.
     */
    virtual bool is_moving() const
    {
        return displacement.x != 0.0f || displacement.y != 0.0f || displacement.z != 0.0f;
    }

    // The older Field build (1070-00) has no command clearing.
#ifndef SO3_FIELD_1070
    /** @brief Release the queued commands and clear their delay. */
    virtual void clear_commands()
    {
        commands.release_nodes();
        commands.delay = 0;
    }
#endif

    /** @brief Run the actor's talk script, then set ACTOR_FLAG_IN_EVENT. */
    virtual void run_event_script();

    /**
     * @brief Attach the actor to a parent, or detach it, keeping its position, rotation and scale.
     * @param parent New parent, or null to detach.
     * @param name Name of the parent's entry to attach to, or null or empty for its own transform.
     * @param force Nonzero to attach again to the same parent, without converting the placement to the parent's space.
     * @param follow_position Nonzero to follow the parent's position each frame instead of attaching the transform.
     * @return 1 when done, 0 when the actor has no transform or the parent has no such entry.
     */
    s32 attach_to_parent(FieldObject* parent, const char* name, s32 force, s32 follow_position);

    /**
     * @brief Put a scene entry's model and every descendant's model in a draw layer.
     * @param layer_bits Layer selection the layer came from; only passed down.
     * @param layer Draw layer; zero clears the display manager.
     * @param index Entry index.
     * @param entries Scene entries.
     */
    void set_entry_draw_layer(u32 layer_bits, u8 layer, s32 index, LibScene* entries);

    /**
     * @brief Put a scene entry's model and every descendant's model in the draw layer that a flag word selects.
     * @param flags Bit 0 clears the layer; otherwise the lowest set bit above it selects layer 1 to 31.
     * @param index Entry index.
     * @param entries Scene entries.
     */
    void set_entry_draw_layers(u32 flags, s32 index, LibScene* entries);

    /** @brief Load the actor's current resource again. */
    void reload_resource();

    /** @brief Run the actor's touch script. */
    void run_touch_script();

    /**
     * @brief Return the receiver's heading.
     * @return Heading in radians, from its rotation applied to the x axis.
     */
    float get_heading();

    /**
     * @brief Set the actor's rotation, aim its facing along the rotated z axis, and optionally interpolate the turn.
     * @param new_rotation New rotation.
     * @param duration Turn duration; zero turns immediately.
     */
    void set_rotation_and_facing(const FieldVec4A* new_rotation, float duration);

    /**
     * @brief Turn the actor to a heading, optionally interpolating it.
     * @param heading Heading in radians.
     * @param duration Turn duration; zero turns immediately.
     */
    void set_heading(float heading, float duration);

    /**
     * @brief Build the rotation that faces a direction.
     * @param direction Direction to face.
     * @param rotation Receives the rotation quaternion.
     * @param z_angle Roll around the direction.
     */
    void rotation_facing_direction(const FieldVec4B* direction, FieldVec4B* rotation, float z_angle);

    /**
     * @brief Turn the actor to face a direction, optionally interpolating it.
     * @param direction Direction to face; w is the roll around it.
     * @param duration Turn duration; zero turns immediately.
     */
    void face_direction(const FieldVec4B* direction, float duration);

    /**
     * @brief Test whether the actor has a parent.
     * @return True when the parent is set.
     */
    bool has_parent() const
    {
        if (parent)
        {
            return true;
        }

        return false;
    }

    /**
     * @brief Test bits of the actor flags.
     * @param mask Bits to test.
     * @return True when any bit in mask is set.
     */
    bool has_actor_flags(u32 mask) const
    {
        if (actor_flags & mask)
        {
            return true;
        }

        return false;
    }

    /**
     * @brief Check whether the actor is still turning.
     * @return Nonzero while the turn duration is set.
     */
    u8 is_turning() const
    {
        return turn_duration != 0.0f;
    }

    u8 unkc0[4];
    FieldActorCommandList commands;
    FieldMotionTrack* motion_track;
    FieldObject* parent;
    LibTransform* saved_parent_transform;
    char parent_entry_name[0x20];
    FieldVec4A previous_position;
    FieldVec4A displacement;
    FieldVec4A correction;
    FieldVec4A facing;
    FieldVec4A rotation_before_event;
    FieldVec4A velocity;
    FieldVec4B turn_target;
    FieldVec4B turn_start;
    float turn_duration;
    float turn_time;
    float turn_duration_scale;
    u32 talk_script;
    u32 touch_script;
    u32 actor_flags;
    u32 footprint_flags;
    float fall_speed;
    float forward_speed;
    float launch_angle;
    FieldActorContact map_contact;
    FieldActorContact stuck_contact;
    u8 actor_kind;
    s8 owns_shape_resource;
    u8 follows_parent_position : 1;
    u8 unk2e2_1_7 : 7;
};

/**
 * @brief Test an actor's actor_flags.
 * @param actor Actor to test.
 * @param mask ACTOR_FLAG_ bits to test.
 * @return One when any of the bits is set.
 */
static inline u8 actor_flags_set(const FieldActor* actor, u32 mask)
{
    return (actor->actor_flags & mask) ? 1 : 0;
}

/**
 * @brief Read the frame's tick count.
 * @return Ticks elapsed this frame.
 */
static inline float field_ticks()
{
    return g_frame_ticks;
}

#endif
