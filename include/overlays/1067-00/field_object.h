#ifndef SO3_OVERLAYS_1067_00_FIELD_OBJECT_H
#define SO3_OVERLAYS_1067_00_FIELD_OBJECT_H

#include "types.h"
#include "overlays/1067-00/character_resources.h"

class FieldObject;
struct FieldVec4A;
struct ResidentContextSounds;
struct ResidentHeap;

    u32 func_00204DC0(void* object);

/**
 * @brief Store a float on the scene entries of kinds 0x17-0x1A and 0x1E, recording in bit 7 at 0x8C whether it is
 * negative.
 * @param object FieldObject receiver with the scene.
 * @param value Float to apply.
 */
void func_002040E0(void* object, float value);

/**
 * @brief Append an object to the ring buffer at offset 0x20 unless it is full.
 * @param queue Receiver owning the ring buffer.
 * @param object Object to append, or null.
 * @return 1 when the object was appended or is null, 0 when the buffer is full.
 */
s32 append_to_ring(void* queue, void* object);


extern FieldObject* D_001B6434;

/** Queued field object storing a channel index, float value and flags. */
class FieldClass150F50 : public FieldListObject
{
public:
    virtual ~FieldClass150F50();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /**
     * @brief Advance the keyed object's kind-0x17 scene entries by the stored time at 30 or 60 frames a second, then
     * detach and destroy this object; a non-negative float at 0x90 leaves it in place.
     */
    virtual void update();

    s32 unk14;
    float unk18;
    u32 unk1c;
};

/**
 * Partial base of the field object classes, with vtable D_150F90 in main data.
 * Derived classes set a type bit in unk78 (0x1 FieldShapedObject, 0x2
 * FieldActor, 0x400 FieldRigidBody, 0x20000 FieldItemDrop).
 */
class FieldObject : public FieldListObject
{
public:
    /** @brief Set the default vectors, clear the table pointers and flags, and set unk74 to -1 and unk90 to 3.0. */
    FieldObject();

    /** @brief Destroy the object. */
    virtual ~FieldObject();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Virtual handler slot 2. */
    virtual void release();

    /** @brief Virtual handler slot 3. */
    virtual void update();

    /** @brief Virtual handler slot 5. */
    virtual void restore_visibility();

    /**
     * @brief Load the actor resource selected by its key.
     * @param key Resource key, or -1 for the sentinel path.
     * @return One on success, zero when resource setup fails.
     */
    virtual s32 load_resource(s32 key);

    /**
     * @brief Virtual handler slot 7.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void unload(s32 value);

    /**
     * @brief Test or update the actor using another object.
     * @param other Other object.
     * @return Status result.
     */
    virtual s32 copy_from(void* other);

    /**
     * @brief Test the table pointer, bit 0 at offset 0x8C and the float at offset 0x90.
     * @return True when the table at offset 0x7C is set, bit 0 at offset 0x8C is clear and the float is not positive.
     */
    virtual bool is_active();

    /**
     * @brief Virtual handler slot 10.
     * @return A value whose meaning is not yet known.
     */
    virtual s32 reload();

    /**
     * @brief Virtual handler slot 11.
     * @param arg Argument whose meaning is not yet known.
     */
    virtual void apply_blend_mode(void* arg);

    /**
     * @brief Update the table at offset 0x7C and, when enabling, run slot 14; optionally store the setting in bit 5 at offset 0x8C.
     * @param enable Nonzero to enable.
     * @param update Nonzero to store !enable in bit 5 at offset 0x8C.
     */
    virtual void set_visible(u8 enable, s32 update);

    /** @brief Default handler that performs no work. */
    virtual void apply_motion();

    /**
     * @brief Store !enable in bit 6 at offset 0x8C, then update the matching table entries.
     * @param enable Nonzero to enable.
     */
    virtual void set_models_visible(u8 enable);

    /**
     * @brief Copy a 16-byte vector to offset 0x20.
     * @param value Vector to copy.
     */
    virtual void set_position(const FieldVec4A* value);

    /**
     * @brief Set the object's unk50 w to one, then run its slot 0x34 handler with no argument.
     */
    void func_0021FE90();

    /**
     * @brief Turn on the light flag of every type-0x100 model in the object's entry table that isn't already set up.
     */
    void enable_model_lights();

    /**
     * @brief Store a byte at offset 0x83C of every kind-0x120 renderable entry of the object.
     * @param value Byte to store.
     */
    void func_00203EB0(u8 value);

    /**
     * @brief Store a flag at offset 0x83E of every kind-0x120 renderable entry of the object.
     * @param enabled Flag to store.
     */
    void func_00203F30(u8 enabled);

    /**
     * @brief Set the light mask of every renderable entry of the object.
     * @param value Light mask.
     */
    void set_light_mask(u32 value);

    /**
     * @brief Build an object's scene objects, either straight into the main renderer or through a temporary one.
     *
     * With a temporary renderer the build runs in the resident heap when the field heap has less than 256 KB free, and
     * the built objects are moved into the main renderer afterwards. Kind-0x120 entries then get mode 2.
     * @param separate True to build through a temporary renderer.
     * @param flag Build flag.
     * @return 1 on success, 0 when the renderer or the build fails.
     */
    s32 build_scene_objects(bool separate, s32 flag);

    /**
     * @brief Push the object's position, rotation and scale to its bound transform.
     */
    void push_transform();

    /**
     * @brief Set type bits in unk78.
     * @param bits Bits to set.
     */
    void set_type_bits(u32 bits)
    {
        type_flags |= bits;
    }

    /**
     * @brief Move to a position, flagging the move when it differs from the current one.
     * @param position New position.
     */
    void set_scale(const FieldVec4A& position)
    {
        if (reinterpret_cast<const u64*>(&scale)[0] != reinterpret_cast<const u64*>(&position)[0] ||
            reinterpret_cast<const u64*>(&scale)[1] != reinterpret_cast<const u64*>(&position)[1])
        {
            scale_changed = 1;
        }

        scale = position;
    }

    /**
     * @brief Test bits of the word at offset 0x70.
     * @param mask Bits to test.
     * @return True when any bit in mask is set.
     */
    bool has_id_flags(u32 mask)
    {
        if (object_id & mask)
        {
            return true;
        }

        return false;
    }

    u8 unk14[0xC];
    FieldVec4A position;
    FieldVec4A rotation;
    FieldVec4A scale;
    FieldVec4A color;
    FieldVec4A initial_color;
    s32 object_id;
    s32 resource_key;
    u32 type_flags;
    void* scene;
    void* transform;
    FieldObject* copy_source;
    u32 blend_mode;
    u8 is_unloaded : 1;
    u8 unload_pending : 1;
    u8 is_copy : 1;
    u8 color_changed : 1;
    u8 scale_changed : 1;
    u8 is_hidden : 1;
    u8 models_hidden : 1;
    u8 emitters_reversed : 1;
    u8 transform_locked : 1;
    u8 keep_unloaded : 1;
    u8 unk8d_2_7 : 6;
    u8 unk8e[2];
    float activation_delay;
};

/** Partial scene entry metadata: the entry kind. */
struct LibEntryMetadata
{
    u8 unk00[0xF];
    u8 kind;
};

#endif
