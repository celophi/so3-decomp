#ifndef SO3_OVERLAYS_1067_00_FIELD_OBJECT_H
#define SO3_OVERLAYS_1067_00_FIELD_OBJECT_H

#include "types.h"
#include "overlays/1067-00/character_resources.h"

class FieldObject;
struct FieldVec4A;
class LibScene;
class LibTransform;
class LibColorModel;

/** Bits of FieldObject::type_flags; each derived class sets its own. */
enum
{
    FIELD_TYPE_SHAPED = 0x1,
    FIELD_TYPE_ACTOR = 0x2,
    FIELD_TYPE_ANIMATED = 0x4,
    FIELD_TYPE_CHARACTER = 0x8,
    FIELD_TYPE_PLAYER = 0x10,
    FIELD_TYPE_ENEMY = 0x20,
    FIELD_TYPE_REFLECTION = 0x40,
    FIELD_TYPE_MAP_OBJECT = 0x80,
    FIELD_TYPE_PROXY = 0x100,
    FIELD_TYPE_TREASURE_CHEST = 0x200,
    FIELD_TYPE_RIGID_BODY = 0x400,
    FIELD_TYPE_NAMED_ACTOR = 0x800,
    FIELD_TYPE_LIGHT_ACTOR = 0x1000,
    FIELD_TYPE_TRACK = 0x2000,
    FIELD_TYPE_PIECE_FRAGMENT = 0x8000,
    FIELD_TYPE_NAMED_ACTOR_BASE = 0x10000,
    FIELD_TYPE_ITEM_DROP = 0x20000,
    FIELD_TYPE_PROXIMITY_ACTOR = 0x40000
};

/** Passed to apply_blend_mode in place of a blend mode. */
enum
{
    BLEND_MODE_KEEP = -1
};

/**
 * @brief Create the object's scene if it has none.
 * @param object FieldObject to give a scene.
 * @return 1 when the object has a scene, 0 when it cannot be allocated.
 */
u32 create_object_scene(void* object);

/**
 * @brief Set the start delay of the object's link lists and collision shapes, recording in physics_frozen whether it
 * is negative, which stops them for good.
 * @param object FieldObject with the scene.
 * @param delay Ticks before the physics starts, or negative to keep it stopped.
 */
void set_physics_delay(void* object, float delay);

/**
 * @brief Append an object to the ring buffer at offset 0x20 unless it is full.
 * @param queue Receiver owning the ring buffer.
 * @param object Object to append, or null.
 * @return 1 when the object was appended or is null, 0 when the buffer is full.
 */
s32 append_to_ring(void* queue, void* object);

extern FieldObject* g_building_object;

/** Request that runs a field object's link lists ahead by a number of ticks once the object is shown, so they settle. */
class FieldLinkFastForwardRequest : public FieldListObject
{
public:
    virtual ~FieldLinkFastForwardRequest();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /**
     * @brief Start the object's link lists and run them ahead by the stored ticks at 30 or 60 frames a second, then
     * release the request; while the object's activation delay isn't negative yet, wait.
     */
    virtual void update();

    s32 object_id;
    float ticks;
    u32 flags;
};

#ifdef SO3_FIELD_1070
/** Debug label that prints a field object's position beside it on the screen. */
class FieldObjectLabel : public FieldListObject
{
public:
    /** @brief Start without an object, as the second kind of label. */
    FieldObjectLabel()
    {
        object = 0;
        unk18 = 1;
    }

    virtual ~FieldObjectLabel()
    {
    }

    /**
     * @brief Report the label's list kind.
     * @return Fourteen.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the label and queue it for release. */
    virtual void release();

    /** @brief Print the object's position beside it when the debug options show this kind of label. */
    virtual void update();

    FieldObject* object;
    u8 unk18;
    u8 unk19[3];
    LibColorModel* model;
};
#endif

/**
 * Base of the field object classes: a placed object with its scene and root transform; vtable D_150F90 in main data.
 * Derived classes set a bit in type_flags (FIELD_TYPE_SHAPED for FieldShapedObject, FIELD_TYPE_ACTOR for FieldActor,
 * FIELD_TYPE_RIGID_BODY for FieldRigidBody, FIELD_TYPE_ITEM_DROP for FieldItemDrop).
 */
class FieldObject : public FieldListObject
{
public:
    /** @brief Set the default vectors, clear the scene pointers and flags, and set no resource and a 3.0 delay. */
    FieldObject();

    /** @brief Destroy the object. */
    virtual ~FieldObject();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object, stop its sounds and queue it on the release rings. */
    virtual void release();

    /** @brief Queue a reload once the object is unloaded, then count the activation delay down. */
    virtual void update();

    /** @brief Re-apply the stored is_hidden and models_hidden settings to a loaded scene. */
    virtual void restore_visibility();

    /**
     * @brief Load the 'CHAR' resource selected by its key into the object's scene.
     * @param key Resource key, or -1 for no resource.
     * @return One on success, zero when resource setup fails.
     */
    virtual s32 load_resource(s32 key);

    /**
     * @brief Destroy the scene and mark the object as unloaded.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void unload(s32 value);

    /**
     * @brief Copy another object's scene into this one.
     * @param other FieldObject to copy.
     * @return One on success, zero on failure.
     */
    virtual s32 copy_from(void* other);

    /**
     * @brief Test whether the object is loaded and its activation delay has run out.
     * @return True when the object has a scene, isn't unloaded and its activation delay isn't positive.
     */
    virtual bool is_active();

    /**
     * @brief Load the object again, from its copy source or its resource key, and re-apply its settings.
     * @return False when the object isn't ready to reload yet.
     */
    virtual bool reload();

    /**
     * @brief Store a blend mode and apply it and the object's colour to its scene's renderable entries.
     * @param mode Blend mode, or BLEND_MODE_KEEP to keep the stored one.
     */
    virtual void apply_blend_mode(s32 mode);

    /**
     * @brief Show or hide the scene and, when showing, re-apply models_hidden; optionally store the setting.
     * @param enable Nonzero to show.
     * @param update Nonzero to store !enable in is_hidden.
     */
    virtual void set_visible(u8 enable, s32 update);

    /** @brief Default handler that performs no work. */
    virtual void apply_motion();

    /**
     * @brief Store !enable in models_hidden, then show or hide the scene's models.
     * @param enable Nonzero to show.
     */
    virtual void set_models_visible(u8 enable);

    /**
     * @brief Move the object.
     * @param value New position.
     */
    virtual void set_position(const FieldVec4A* value);

    /**
     * @brief Make the object opaque again: set its colour's alpha to one and reapply its blend mode.
     */
    void restore_opacity();

    /**
     * @brief Turn on the light flag of every type-0x100 model in the object's entry table that isn't already set up.
     */
    void enable_model_lights();

    /**
     * @brief Make every kind-1 entry of the scene whose state byte is zero draw in bucket 7, or stop it.
     * @param enabled True to set LIB_DRAW_BUCKET_7, false to clear it.
     */
    void force_model_draw_bucket(bool enabled);

    /**
     * @brief Set the default draw bucket of every shadow model in the object's scene.
     * @param bucket Draw bucket.
     */
    void set_shadow_draw_bucket(u8 bucket);

    /**
     * @brief Set whether the object's shadow models also write their shadow into frame alpha, and rebuild them.
     * @param enabled Whether the shadows write frame alpha.
     */
    void set_shadow_alpha_write(u8 enabled);

    /**
     * @brief Set the light mask of every renderable entry of the object.
     * @param value Light mask.
     */
    void set_light_mask(u32 value);

    /**
     * @brief Build an object's scene objects, either straight into the main renderer or through a temporary one.
     *
     * With a temporary renderer the build runs in the resident heap when the field heap has less than 256 KB free, and
     * the built objects are moved into the main renderer afterwards. Shadow models then get mode 2.
     * @param separate True to build through a temporary renderer.
     * @param flag Build flag.
     * @return 1 on success, 0 when the renderer or the build fails.
     */
    s32 build_scene_objects(bool separate, s32 flag);

#ifdef SO3_FIELD_1070
    /**
     * @brief Set the scene's fog, bind the object to the scene's 'Root' transform and give the object its debug label.
     * @return One on success, zero when the scene has no such transform.
     */
    s32 bind_scene_transform();
#endif

    /**
     * @brief Push the object's position, rotation and scale to its bound transform.
     */
    void push_transform();

    /**
     * @brief Set type bits.
     * @param bits FIELD_TYPE_ bits to set.
     */
    void set_type_bits(u32 bits)
    {
        type_flags |= bits;
    }

    /**
     * @brief Set the scale, flagging the change when it differs from the current one.
     * @param value New scale.
     */
    void set_scale(const FieldVec4A& value)
    {
        if (reinterpret_cast<const u64*>(&scale)[0] != reinterpret_cast<const u64*>(&value)[0] ||
            reinterpret_cast<const u64*>(&scale)[1] != reinterpret_cast<const u64*>(&value)[1])
        {
            scale_changed = 1;
        }

        scale = value;
    }

    /**
     * @brief Test bits of the object id.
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

    /**
     * @brief Set the object's colour.
     * @param value New colour.
     */
    void set_color(const FieldVec4B& value)
    {
        // TODO: The game copies this as a FieldVec4B, but my constructor needs color to be a FieldVec4A.
        reinterpret_cast<FieldVec4B&>(color) = value;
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
    LibScene* scene;
    LibTransform* transform;
    FieldObject* copy_source;
    u32 blend_mode;
    u8 is_unloaded : 1;
    u8 unload_pending : 1;
    u8 is_copy : 1;
    u8 is_loaded : 1;
    u8 scale_changed : 1;
    u8 is_hidden : 1;
    u8 models_hidden : 1;
    u8 physics_frozen : 1;
    u8 transform_locked : 1;
    u8 keep_unloaded : 1;
    u8 unk8d_2_7 : 6;
    u8 unk8e[2];
#ifdef SO3_FIELD_1070
    FieldObjectLabel* unk90;
#endif
    float activation_delay;
};

#endif
