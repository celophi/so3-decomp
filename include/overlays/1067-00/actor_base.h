#ifndef SO3_OVERLAYS_1067_00_ACTOR_BASE_H
#define SO3_OVERLAYS_1067_00_ACTOR_BASE_H

#include "types.h"
#include "overlays/1067-00/actor_commands.h"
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

/**
 * @brief Test transform attachments against another shape resource.
 * @param object Attachment list and resource owner.
 * @param other Resource supplying the other shape descriptor.
 * @param point Point transformed in place when an attachment passes the test.
 * @return One when a test passes, otherwise zero.
 */
u8 test_transform_attachments(struct FieldMapShapeChannel* object, struct FieldShapeResource* other, struct FieldVec4A* point);

/** Shape record currently selected by the attribute predicate. */
extern struct FieldShapeRecord* g_shape_test_records;

extern FieldShapeRecord* g_hit_shape_records;

/**
 * Bits of FieldActor::actor_flags. Nothing tests ACTOR_FLAG_NO_REFLECTION: the command that sets it hides the reflection
 * itself, and the reflection comes back the next time the actor steps onto a mirror.
 */
enum FieldActorFlags
{
    ACTOR_FLAG_ALPHA_FADING = 0x1,
    ACTOR_FLAG_FLYING = 0x2,
    ACTOR_FLAG_NO_DUST = 0x4,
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
    ACTOR_FLAG_NO_TURN_IN_PLACE = 0x100000,
    ACTOR_FLAG_EDGE_CLIMBING = 0x200000,
    ACTOR_FLAG_INVINCIBLE = 0x400000,
    ACTOR_FLAG_LEVEL_FACING = 0x800000,
    ACTOR_FLAG_FALL_THROUGH = 0x1000000,
    ACTOR_FLAG_NO_TURN_BACK = 0x2000000,
    ACTOR_FLAG_TALK_LINE_OF_SIGHT = 0x4000000,
    ACTOR_FLAG_IGNORE_GROUND = 0x8000000,
    ACTOR_FLAG_NO_REFLECTION = 0x10000000,
    ACTOR_FLAG_PUSHED_OUT = 0x20000000,
    ACTOR_FLAG_INSTANT_STATE_CHANGE = 0x40000000
};

/** Bits of FieldActor::footprint_flags; the top byte is the footprints' alpha, or zero for the default. */
enum FieldFootprintFlags
{
    FOOTPRINT_FLAG_ENABLED = 0x1
};

/** Values of FieldActor::actor_kind, which picks the shapes that block the actor. */
enum FieldActorKinds
{
    ACTOR_KIND_PLAYER = 0,
    ACTOR_KIND_CHARACTER = 1,
    ACTOR_KIND_ENEMY = 2
};

/** Bits of a shape's masks, which pick who it blocks; shapes start with both. */
enum FieldShapeMasks
{
    SHAPE_MASK_NON_PLAYER = 0x1,
    SHAPE_MASK_PLAYER = 0x2,
    SHAPE_MASK_ALL = 0xFF
};

/** Low byte of a script packet: how the script was started. Returning from an event ends the actors' event. */
enum FieldScriptPacketModes
{
    SCRIPT_PACKET_EVENT = 3,
    SCRIPT_PACKET_TOUCH = 4
};

/** Second byte of a script packet: what the high halfword is the id of. */
enum FieldScriptPacketKinds
{
    SCRIPT_PACKET_OBJECT = 2
};

// TODO: The first 0x34 bytes are a LibShapeTestResult, but deriving from it or holding one turns the game's
// member-by-member copies of a contact into block copies.
/**
 * Shape contact kept by an actor: a 0x60-byte copy of the Lib shape test's last result (the test kind, the shapes,
 * records and transforms that met, the probe), followed by the segment test's clip fractions and the sphere or box
 * test's matrix that the Lib keeps right after it.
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
    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Initialize the actor fields and its embedded command list. */
    FieldActor();

    /** @brief Keep the current position as the previous one and clear the velocity. */
    void begin_motion_frame()
    {
        previous_position = position;
        correction = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    }

    /** @brief Destroy the object. */
    virtual ~FieldActor();

    /** @brief Detach the actor and every actor attached to it, then run the base handler. */
    virtual void release();

    /** @brief Update the base actor and its node list, then advance the turn toward the target rotation. */
    virtual void update();

    /**
     * @brief Load the actor resource through the base, make sure the motion list exists and apply the actor's
     *        'ATRC' resource.
     * @param key Resource key, or -1.
     * @return One on success, zero otherwise.
     */
    virtual s32 load_resource(s32 key);

    /**
     * @brief Run the base handler.
     * @param other Other object.
     * @return Status result.
     */
    virtual s32 copy_from(void* other);

    /**
     * @brief Restore the saved parent transform, run the base handler, save the motion tracks and free the owned buffer.
     * @param mode Release mode; the release ring passes zero, and only then are the tracks saved.
     */
    virtual void unload(s32 mode);

    /**
     * @brief Run the base handler, reattach the actor to its parent and rebuild the saved motion tracks.
     * @return One on success, zero when the base handler or the reattachment fails.
     */
    virtual s32 reload();

    /**
     * @brief Test the inherited gate while the actor is not hidden.
     * @return True when both conditions pass.
     */
    virtual bool is_active();

    /**
     * @brief Copy the position, drop it to the ground unless held, then reset the previous position and the motion.
     * @param new_position New position, or null to keep the current one.
     */
    virtual void set_position(const FieldVec4A* new_position);

    /** @brief Apply the motion step, settle on the ground or follow the carrier, then sync the transform. */
    virtual void apply_motion();

    /**
     * @brief Default contact handler.
     * @return Always zero.
     */
    virtual s32 run_contact_handler();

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
                              const FieldVec4A* offset, FieldVec4A* out, FieldActor** target);

    /** @brief Test this frame's motion against the field and the other actors, and keep the part of it that is free. */
    virtual void resolve_collisions();

    /** @brief Default handler that performs no work. */
    virtual void step_physics();

    /** @brief End the actor's event: clear ACTOR_FLAG_IN_EVENT. */
    virtual void end_event();

    /**
     * @brief Default scalar-setting handler.
     * @param setting Setting to ignore.
     * @param value Scalar to ignore.
     */
    virtual void set_motion_state(u8 setting, float value);

    /** @brief Keep the current position, clear the displacement, correction, turn and alpha fade, then the commands. */
    virtual void stop_motion();

    /**
     * @brief Put the actor's scene entry and its descendants in a draw layer.
     * @param flags Bit 0 clears the layer; otherwise the lowest set bit above it selects layer 1 to 32.
     */
    virtual void set_draw_layers(u32 flags);

    /**
     * @brief Test whether the actor is moving.
     * @return True when the displacement is nonzero.
     */
    virtual bool is_moving() const;

    // The older Field build (1070-00) has no command clearing.
#ifndef SO3_FIELD_1070
    /** @brief Release the queued commands and clear their delay. */
    virtual void clear_commands();
#endif

    /** @brief Run the actor's talk script, then set the in-event flag. */
    virtual void run_event_script();

    /**
     * @brief Restore the actor's saved transform parts selected by the mask.
     * @param mask Bits selecting the parts to restore.
     */
    void restore_saved_transform(u8 mask);

    /**
     * @brief Attach the actor to a parent, or detach it, keeping its position, rotation and scale.
     * @param parent New parent, or null to detach.
     * @param name Name of the parent's entry to attach to, or null or empty for its own transform.
     * @param force Nonzero to attach again to the same parent, without converting the placement to the parent's space.
     * @param store_only Nonzero to store the parent only, leaving the transform alone.
     * @return 1 when done, 0 when the actor has no transform or the parent has no such entry.
     */
    s32 attach_to_parent(FieldObject* parent, const char* name, s32 force, s32 store_only);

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
     * @param flags Bit 0 clears the layer; otherwise the lowest set bit above it selects layer 1 to 32.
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
     * @return Non-zero while the turn time is set.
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
    FieldVec4A event_rotation;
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
    u8 unk218[8];
    FieldActorContact map_contact;
    FieldActorContact stuck_contact;
    u8 actor_kind;
    s8 owns_shape_resource;
    u8 parent_stored_only : 1;
    u8 unk2e2_1_7 : 7;
};

/**
 * @brief Test the actor's motion flags.
 * @param actor Actor to test.
 * @param mask Flag bits.
 * @return One when any of the bits is set.
 */
static inline u8 field_motion_flag(const FieldActor* actor, u32 mask)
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
