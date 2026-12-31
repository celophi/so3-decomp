#ifndef SO3_OVERLAYS_1067_00_TARGET_SHAPES_H
#define SO3_OVERLAYS_1067_00_TARGET_SHAPES_H

#include "types.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/HeroCharacter.h"

class FieldWireframeSet;
class FieldActionPrompt;
class FieldTransformOwner;
struct FieldShapeHeader;
struct FieldShapeDescriptor;
struct FieldVec4A;
struct FieldVec4B;
class LibContainer;
struct LibNumberWidget;
struct LibPanel;
struct LibTextWidget;
struct LibUpdateList;

/** Item codes the action prompt counts and uses up. */
enum FieldPromptItem
{
    FIELD_ITEM_DISINTEGRATION_BOMB = 499,
    FIELD_ITEM_DISINTEGRATION_HAMMER = 500
};

/** Game flags that enable the action prompt's modes. */
enum FieldPromptFlag
{
    FIELD_FLAG_PROMPT_COUNTER = 0x4E9,
    FIELD_FLAG_PROMPT_BOMB = 0x80F,
    FIELD_FLAG_PROMPT_HAMMER = 0x810
};

extern u32 g_active_layer_mask;
extern u8 g_layer_mask_changed;

/**
 * @brief Step to a shape's next sibling.
 * @param owner Current shape.
 * @return The next shape in the array.
 */
FieldShapeDescriptor* shape_owner_next(FieldShapeDescriptor* owner);

/**
 * @brief Test whether a shape is the last of its sibling run.
 * @param record Shape to test.
 * @return 1 for the last sibling, otherwise 0.
 */
s32 shape_owner_is_last(const FieldShapeDescriptor* record);

/**
 * @brief Read a shape's first child.
 * @param record Shape to read.
 * @return The first child, or null.
 */
FieldShapeDescriptor* shape_owner_children(const FieldShapeDescriptor* record);

/**
 * @brief Read the index of a shape's first record.
 * @param record Shape to read.
 * @return The record index, or -1 when the shape has no records.
 */
s16 shape_owner_record_index(const FieldShapeDescriptor* record);

/**
 * @brief Draw in the main list (bucket zero).
 * @param owner Owner to update.
 */
void transform_owner_set_default_draw_bucket(LibTransformOwner* owner);

/**
 * @brief Draw the owner; the base draws nothing.
 * @param owner Owner; unused.
 */
void transform_owner_render(LibTransformOwner* owner);

/**
 * @brief Give the centre for Lib's oriented-box visibility test; the base has none.
 * @param owner Owner; unused.
 * @param output Receives the centre; unused.
 * @return Zero, so the test is skipped.
 */
s32 transform_owner_get_box_cull_center(LibTransformOwner* owner, void* output);

/**
 * @brief Fade the owner as it nears the camera; the base doesn't fade.
 * @param owner Owner; unused.
 * @param value Camera-space depth.
 * @return Whether the depth is negative.
 */
bool transform_owner_set_fade_alpha(LibTransformOwner* owner, float value);

/**
 * @brief Return the bounding sphere Lib culls against; the base has Lib's shared default.
 * @return Bounding sphere.
 */
const LibVector4* transform_owner_get_bounding_sphere();

/**
 * @brief Default matrix handler; does nothing.
 * @param owner Owner; unused.
 */
void transform_owner_build_packet(LibTransformOwner* owner);

/**
 * @brief Make a linked copy of the owner; the base can't be copied.
 * @param owner Owner; unused.
 * @return Null.
 */
LibTransformOwner* transform_owner_clone(LibTransformOwner* owner);

/**
 * @brief Unlink a copy and queue it for release; the base never has copies.
 * @param owner Owner; unused.
 */
void transform_owner_release_clone(LibTransformOwner* owner);

/**
 * @brief Read a transform's matrix as it stands, without updating it.
 * @param transform Transform to read.
 * @return The transform's matrix.
 */
const LibMatrix44Value* transform_get_transform_matrix(const LibTransform* transform);

/** Two vertex indices of one line segment. */
struct FieldIndexPair
{
    FieldIndexPair();

    /**
     * @brief Set both indices.
     * @param first First vertex index.
     * @param second Second vertex index.
     */
    FieldIndexPair(s16 first, s16 second)
    {
        from = first;
        to = second;
    }

    s16 from;
    s16 to;
};

/** Wireframe outline of one collision shape record, drawn as line segments; vtable D_150330 in main data. */
class FieldWireframeShape : public FieldListObject
{
public:
    /** @brief Start with no owner, record or vertices, and the shape visible. */
    FieldWireframeShape();

    /** @brief Delete the vertex and edge arrays. */
    virtual ~FieldWireframeShape();

    /** @brief Detach the object and queue it on the resident object queue. */
    virtual void release();

    /**
     * @brief Append one line segment between two vertices to a packet.
     * @param packet Packet to append to.
     * @param from First vertex.
     * @param to Second vertex.
     * @param color Packed colour, alpha in the top byte.
     */
    void append_segment(ResidentPacket* packet, const FieldVec4B* from, const FieldVec4B* to, u32 color);

    /** @brief Move the vertices into world space with the owner's transform and mark them ready; group 0 needs an owner. */
    void transform_vertices();

    /**
     * @brief Set up the shape from its owner and record, build its vertices, and move them to the record's centre.
     * @param owner Owner whose transform places the shape.
     * @param shape_record Shape record; its type selects a box or a sphere and its centre offsets the vertices.
     * @param line_color Packed line colour; the alpha byte is replaced while the shape fades in.
     * @param flag Nonzero to enlarge the shape by 5% and draw a sphere as a box.
     */
    void setup_shape(FieldShapeDescriptor* owner, FieldShapeRecord* shape_record, u32 line_color, s32 flag);

    /**
     * @brief Allocate and build the eight vertices and twelve edges of the box between two corners.
     * @param low Lower corner.
     * @param high Upper corner.
     */
    void build_box(const FieldVec4B* low, const FieldVec4B* high);

    /**
     * @brief Build the vertices and segments of a round shape.
     * @param radius Shape radius.
     */
    void build_round_shape(float radius);

    u32 color;
    FieldShapeDescriptor* shape_owner;
    FieldShapeRecord* record;
    LibTransformOwner* transform;
    FieldVec4B* vertices;
    FieldVec4B* world_vertices;
    FieldIndexPair* edges;
    float opacity;
    FieldShapeName* name;
    s16 vertex_count;
    s16 edge_count;
    u8 vertices_ready : 1;
    u8 visible : 1;
    u8 enlarged : 1;
    s8 group : 3;
    u8 unk3c_6_7 : 2;
};

/**
 * Field prompt for the Disintegration Bomb and Hammer: marks the object in front of the player, shows the item counts
 * and plays the use animation. At most one exists at a time, in g_action_prompt; vtable D_1504F0 in main data.
 */
class FieldActionPrompt : public FieldListObject
{
public:
    /** @brief Construct the object with its state cleared. */
    FieldActionPrompt();

    /** @brief Release the text resource slot and the target outline, and unmark the target. */
    virtual ~FieldActionPrompt();

    /**
     * @brief Report this prompt's default list kind.
     * @return Always 3.
     */
    virtual s32 get_default_list_kind();

    /** @brief Create and attach the interface widgets for the current target. */
    void create_widgets();

    /** @brief Drop the target, release the prompt and make the player skip its next action. */
    void reset_target();

    /**
     * @brief Show a count in the first item count widget, when there is one.
     * @param count Count to show.
     */
    void show_counter(s32 count);

    /** @brief Detach and queue the receiver once, request container detachment, and clear the current instance. */
    virtual void release();

    /** @brief Pick the object the player can act on, mark it, and run the action the player starts on it. */
    virtual void update();

    FieldNamedActor* target;
    LibContainer* container;
    LibPanel* background_panel;
    LibTextWidget* title_text;
    LibPanel* item_panels[2];
    LibTextWidget* item_labels[2];
    LibNumberWidget* item_counts[2];
    s32 text_slot;
    FieldWireframeSet* target_outline;
    float step_timer;
    float start_delay;
    s8 step;
#ifdef SO3_FIELD_1070
    // TODO: the older Field build (1070-00) has one more flag first; nothing it calls shows its use.
    u8 unk4d_0 : 1;
#endif
    u8 widgets_shown : 1;
    u8 released : 1;
    u8 sound_played : 1;
    u8 skip_effect : 1;
    u8 hammer_enabled : 1;
    u8 bomb_enabled : 1;
    u8 counter_mode : 1;
    u8 hidden_for_event : 1;
#ifdef SO3_FIELD_1070
    u8 unk4f;
#else
    u8 unk4e[2];
#endif
};

/** The field's copy of LibPositionTransform, with vtable D_150460 in main data. */
class FieldPositionTransform : public FieldListObject
{
public:
    /** @brief Start at the origin; Lib's position transform constructor does this. */
    FieldPositionTransform();

    virtual ~FieldPositionTransform();

    /**
     * @brief Set the position with a w of one.
     * @param x Position x.
     * @param y Position y.
     * @param z Position z.
     */
    virtual void set_translation(float x, float y, float z);

    /**
     * @brief Copy the position.
     * @param value New position.
     */
    virtual void set_translation_vector(const FieldQword* value);

    /**
     * @brief Copy the position.
     * @param value New position.
     */
    virtual void copy_translation(const FieldQword* value);

    u8 unk14[0xC];
    FieldVector4 translation;
};

inline FieldPositionTransform::~FieldPositionTransform()
{
}

/** The field's copy of LibOrientedTransform (position, rotation and scale), with vtable D_150350 in main data. */
class FieldOrientedTransform : public FieldPositionTransform
{
public:
    virtual ~FieldOrientedTransform();

    /**
     * @brief Set the position with a w of one and mark the transform dirty.
     * @param x Position x.
     * @param y Position y.
     * @param z Position z.
     */
    virtual void set_translation(float x, float y, float z);

    /**
     * @brief Copy the position and mark the transform dirty.
     * @param value New position.
     */
    virtual void set_translation_vector(const FieldQword* value);

    /**
     * @brief Copy the position and mark the transform dirty.
     * @param value New position.
     */
    virtual void copy_translation(const FieldQword* value);

    /**
     * @brief Convert three Euler angles into the rotation and mark the transform dirty.
     * @param x Angle about x.
     * @param y Angle about y.
     * @param z Angle about z.
     */
    virtual void set_rotation(float x, float y, float z);

    /**
     * @brief Convert Euler angles into the rotation and mark the transform dirty.
     * @param angles Angles about x, y and z.
     */
    virtual void set_rotation_vector(const float* angles);

    /**
     * @brief Convert Euler angles into the rotation and mark the transform dirty.
     * @param angles Angles about x, y and z.
     */
    virtual void convert_rotation(const float* angles);

    /**
     * @brief Copy the rotation and mark the transform dirty.
     * @param value New rotation.
     */
    virtual void set_orientation(const FieldQword* value);

    /**
     * @brief Copy the rotation and mark the transform dirty.
     * @param value New rotation.
     */
    virtual void copy_orientation(const FieldQword* value);

    /**
     * @brief Set all four rotation components and mark the transform dirty.
     * @param x Rotation x.
     * @param y Rotation y.
     * @param z Rotation z.
     * @param w Rotation w.
     */
    virtual void set_orientation_components(float x, float y, float z, float w);

    /**
     * @brief Set the scale's x, y and z and mark the transform dirty.
     * @param x Scale along x.
     * @param y Scale along y.
     * @param z Scale along z.
     */
    virtual void set_scale(float x, float y, float z);

    /**
     * @brief Copy the scale and mark the transform dirty.
     * @param value New scale.
     */
    virtual void set_scale_vector(const FieldQword* value);

    /**
     * @brief Copy the scale and mark the transform dirty.
     * @param value New scale.
     */
    virtual void copy_scale(const FieldQword* value);

    FieldVector4 orientation;
    FieldVector4 scale;
    u8 transform_dirty;
};

inline FieldOrientedTransform::~FieldOrientedTransform()
{
}

/** The field's copy of LibTransformOwner, seen through its inline destructor. */
class FieldTransformOwner : public FieldOrientedTransform
{
public:
    /** @brief Remove this object's mask from the resident flags, then detach it. */
    virtual ~FieldTransformOwner()
    {
        u32 mask = ~unk8c;
        u32 previous = g_active_layer_mask;
        unk8c &= mask;
        g_active_layer_mask &= mask;

        if (previous != g_active_layer_mask)
        {
            g_layer_mask_changed = 1;
        }
    }

    u8 unk60[0x2C];
    u32 unk8c;
};

/**
 * The field's copy of LibSecondPassTransform, seen only through its destructor; its vtable D_1503A0 in main data is
 * the one the map also gives LibSecondPassTransform.
 */
class FieldSecondPassTransform : public FieldTransformOwner
{
public:
    virtual ~FieldSecondPassTransform();
};

/** Position transform that draws through GS register writes, with vtable D_150490 in main data. */
class FieldGsRegisterTransform : public FieldPositionTransform
{
public:
    virtual ~FieldGsRegisterTransform();

    /**
     * @brief Add the object's GS register writes to a packet; this class adds none.
     * @param packet Packet to append to.
     */
    virtual void add_gs_registers(ResidentPacket* packet);
};

/** Wireframe outlines of an actor's collision shapes, one FieldWireframeShape each; vtable D_1504C0 in main data. */
class FieldWireframeSet : public FieldGsRegisterTransform
{
public:
    /** @brief Start with no shapes, no owner and the state flags clear. */
    FieldWireframeSet()
    {
        reinterpret_cast<FieldVec4B&>(cull_sphere) = FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
        root_shape = 0;
        visible = 0;
        show_group1 = 0;
        show_group2 = 0;
        show_group0 = 0;
        enlarge_shapes = 0;
    }

    /** @brief Detach and release every shape. */
    virtual ~FieldWireframeSet();

    /** @brief Detach the object and queue it on the resident object queue. */
    virtual void release();

    /** @brief Count a frame, then transform the shapes while bound to an owner and visible. */
    virtual void update();

    /**
     * @brief Create and attach shapes from successive records until the record's terminal flag is set.
     * @param owner Shape owner.
     * @param record First shape record.
     */
    void create_shapes_until_terminal(FieldShapeDescriptor* owner, FieldShapeRecord* record);

    /**
     * @brief Create and attach shapes from the owner's indexed record array.
     * @param owner Shape owner containing the record index.
     * @param data Shape state and record arrays.
     */
    void create_indexed_shapes(FieldShapeDescriptor* owner, FieldShapeHeader* data);

    /**
     * @brief Create shapes for an owner array and its nested child arrays.
     * @param owner First owner descriptor.
     * @param data Shape records and state entries.
     */
    void create_nested_shapes(FieldShapeDescriptor* owner, FieldShapeHeader* data);

    /**
     * @brief Bind shape data, create the owner's indexed shapes and process its children.
     * @param owner Owner descriptor.
     * @param data Shape records and state entries.
     */
    void bind_shape_data(FieldShapeDescriptor* owner, FieldShapeHeader* data);

    /**
     * @brief Allocate a shape, append it to the list and bind its owner's state and record.
     * @param owner Shape owner and state index.
     * @param record Shape record to bind.
     */
    void append_shape(FieldShapeDescriptor* owner, FieldShapeRecord* record)
    {
        FieldWireframeShape* shape = new(0) FieldWireframeShape;
        shapes.append_node(shape, LibUpdateList::DEFAULT_NODE_KIND);
        shape->name = &shape_data->entries[owner->entry_index].name;
        shape->setup_shape(owner, record, 0x8040FF40, enlarge_shapes);
    }

    /** @brief Cull the shown shapes against the cull sphere and transform the visible ones. */
    void transform_shapes();

    /**
     * @brief While bound and visible, append the shapes' line segments wrapped in alpha and primitive register
     *        writes.
     * @param packet Packet to append to.
     */
    virtual void add_gs_registers(ResidentPacket* packet);

    /**
     * @brief Fade in each visible, transformed shape of a shown group and append its line segments.
     * @param packet Packet to append to.
     */
    void draw_shapes(ResidentPacket* packet);

    FieldShapeDescriptor* root_shape;
    FieldShapeHeader* shape_data;
    LibUpdateList shapes;
    FieldVec4A cull_sphere;
    s32 frame_count;
    u8 cull_enabled : 1;
    u8 visible : 1;
    u8 show_group0 : 1;
    u8 show_group1 : 1;
    u8 show_group2 : 1;
    u8 enlarge_shapes : 1;
    u8 unkc4_6_7 : 2;
};

/**
 * @brief Read which of some buttons were just pressed.
 * @param mask Buttons to read.
 * @return The pressed buttons in the mask.
 */
static inline u32 pressed_buttons(u32 mask)
{
    return g_field_context_ref->context->input->pressed[0] & mask;
}

/**
 * @brief Test the owner array's terminal flag.
 * @param owner Current owner record.
 * @return Whether the record terminates its array.
 */
static inline bool field_owner_is_last(const FieldShapeDescriptor* owner)
{
    if (owner->flags & 0x20)
    {
        return true;
    }

    return false;
}

/**
 * @brief Show a number in a widget.
 * @param widget Number widget.
 * @param value Number to show.
 */
static inline void show_number(LibNumberWidget* widget, u32 value)
{
    widget->numeric_value = value;
    widget->needs_redraw = 1;
}

#endif
