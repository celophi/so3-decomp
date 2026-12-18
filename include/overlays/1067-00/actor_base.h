#ifndef SO3_OVERLAYS_1067_00_ACTOR_BASE_H
#define SO3_OVERLAYS_1067_00_ACTOR_BASE_H

#include "types.h"
#include "overlays/1067-00/actor_commands.h"
#include "overlays/1067-00/map_object.h"
#include "overlays/1067-00/path_motion.h"

struct FieldClass1515D0;
class FieldMapShapeChannel;
class FieldActor;
struct FieldShapeOwner18;
struct FieldVec4A;
struct FieldVec4B;
class LibTransform;

/**
 * @brief Test transform attachments against another shape resource.
 * @param object Attachment list and resource owner.
 * @param other Resource supplying the other shape descriptor.
 * @param point Point transformed in place when an attachment passes the test.
 * @return One when a test passes, otherwise zero.
 */
u8 test_transform_attachments(struct FieldMapShapeChannel* object, struct FieldClass1515D0* other, struct FieldVec4A* point);

/** Shape record currently selected by the attribute predicate. */
extern struct FieldShapeRecord20* D_001B656C;

/**
 * @brief Build a four-float value, pass it through the library helper, and copy it to output.
 * @param unused0 Unused first argument.
 * @param unused1 Unused second argument.
 * @param output Destination for the four floats.
 * @param unused2 Unused float argument.
 */
void func_002276F0(void* unused0, const void* unused1, float* output, float unused2);

extern FieldShapeRecord20* D_001B6438;

/**
 * Partial FieldShapedObject with 13 more virtual slots, with vtable D_152430 in
 * main data. Its constructor sets type bit 0x2 in unk78.
 * Overrides of earlier slots other than slots 9 and 15 are not declared yet.
 */
/**
 * Shape contact kept by an actor: a copy of the Lib shape test result's members, then a vector and a word of its
 * own.
 */
struct FieldShapeContact60
{
    u32 unk00;
    FieldShapeOwner18* owner;
    void* unk08;
    FieldShapeRecord20* record;
    void* unk10;
    struct LibTransformOwner* unk14;
    struct LibTransformOwner* unk18;
    const void* unk1c;
    const void* unk20;
    const void* unk24;
    const void* unk28;
    const void* unk2c;
    const void* unk30;
    FieldVec4B unk40;
    u32 unk50;
};

class FieldObject;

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
    /** @brief Advance the actor. */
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
     * @param value Release mode; the release ring passes zero, and only then are the tracks saved.
     */
    virtual void unload(s32 value);

    /**
     * @brief Run the base handler, reattach the actor to its parent and rebuild the saved motion tracks.
     * @return One on success, zero when the base handler or the reattachment fails.
     */
    virtual s32 reload();

    /**
     * @brief Test the inherited gate while flag bit 5 at offset 0x8C is clear.
     * @return True when both conditions pass.
     */
    virtual bool is_active();

    /**
     * @brief Optionally copy a vector to offset 0x20, then update the vectors at offsets 0x170-0x190.
     * @param value Vector to copy, or null to keep the current one.
     */
    virtual void set_position(const FieldVec4A* value);

    /** @brief Apply the motion step, settle on the ground or follow the carrier, then sync the transform. */
    virtual void apply_motion();

    /**
     * @brief Return the default result for slot 19.
     * @return Always zero.
     */
    virtual s32 run_contact_handler();

    /**
     * @brief Query the scene's ground height under the actor, from 25 units higher while bit 0x100 is set.
     * @return Ground height.
     */
    virtual float query_ground_height();

    /** @brief Copy the vector at offset 0x20 to offset 0x170 and set offset 0x190 to (0, 0, 0, 1). */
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
    virtual s32 query_move(FieldShapeChannel* channel, FieldClass1515D0* other, const FieldVec4A* position,
                              const FieldVec4A* offset, FieldVec4A* out, FieldActor** target);

    /** @brief Virtual handler slot 23. */
    virtual void resolve_collisions();

    /** @brief Default handler that performs no work. */
    virtual void step_physics();

    /** @brief Clear bit 0x40 of the flags at 0x204. */
    virtual void clear_event_flag();

    /**
     * @brief Default scalar-setting handler.
     * @param setting Setting to ignore.
     * @param value Scalar to ignore.
     */
    virtual void set_motion_state(u8 setting, float value);

    /**
     * @brief Copy the vector at 0x20 to 0x170, set the vectors at 0x180 and 0x190 to (0, 0, 0, 1), clear 0x1F0
     * and flag bit 0, then call slot 30.
     */
    virtual void stop_motion();

    /**
     * @brief Virtual handler slot 28.
     * @param flags Flag word; bit 0 and the remaining bits select different updates.
     */
    virtual void set_draw_layers(u32 flags);

    /**
     * @brief Test whether the actor is moving.
     * @return True when the vector at offset 0x180 is nonzero.
     */
    virtual bool is_moving() const;

    /** @brief Virtual handler slot 30. */
    virtual void clear_commands();

    /** @brief Jump the field script to the actor's script offset with its event packet, then set flag 0x40. */
    virtual void run_event_script();

    /**
     * @brief Restore the actor's saved transform parts selected by the mask.
     * @param mask Bits selecting the parts to restore.
     */
    void restore_saved_transform(u8 mask);

    /**
     * @brief Attach the actor to a parent object.
     * @param parent Parent object, or null to detach.
     * @param name Optional attachment point name.
     * @param force Nonzero to reattach to the current parent.
     * @param keep_offset Nonzero to keep the actor's current offset.
     */
    s32 attach_to_parent(FieldObject* parent, const char* name, s32 force, s32 keep_offset);

    /**
     * @brief Pass the actor's display offset and a packet word built from its key to the field display.
     */
    void submit_display_offset();

    /**
     * @brief Return the receiver's heading.
     * @return Heading in radians, from its rotation applied to the x axis.
     */
    float get_heading();

    /**
     * @brief Apply a vector with the supplied scale.
     * @param object Field receiver.
     * @param vector Vector to apply.
     * @param scale Application scale.
     */
    void apply_scaled_vector(const FieldVec4B* vector, float duration);

    /**
     * @brief Test whether an object is stored at offset 0x148.
     * @return True when the pointer at offset 0x148 is set.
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
     * @brief Test bits of the word at offset 0x204.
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
    void* parent;
    LibTransform* saved_parent_transform;
    char parent_entry_name[0x20];
    FieldVec4A previous_position;
    FieldVec4A displacement;
    FieldVec4A correction;
    FieldVec4A facing;
    FieldVec4A event_rotation;
    FieldVec4A velocity;
    FieldVec4A turn_target;
    FieldVec4A turn_start;
    float turn_duration;
    float turn_time;
    float turn_duration_scale;
    u32 talk_script;
    u32 touch_script;
    u32 actor_flags;
    u32 tint_flags;
    float fall_speed;
    float forward_speed;
    float move_heading;
    u8 unk218[8];
    FieldShapeContact60 ground_contact;
    u8 wall_contact[0x60];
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
