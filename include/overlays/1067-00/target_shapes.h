#ifndef SO3_OVERLAYS_1067_00_TARGET_SHAPES_H
#define SO3_OVERLAYS_1067_00_TARGET_SHAPES_H

#include "types.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/player_actor.h"

class FieldWireframeSet;
class FieldActionPrompt;
class FieldTransformOwner;
struct FieldModelMatrix90;
struct FieldShapeData10;
struct FieldShapeOwner18;
struct FieldVec4A;
struct FieldVec4B;
class LibContainer;
struct LibDrawWidget;
struct LibObject174F20;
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

/** Partial FieldRigidBody: its transform, hidden flag and shape root, as its is_active override reads them. */
typedef struct FieldRigidBodyActiveView
{
    /**
     * @brief FieldRigidBody's is_active: the body is active when it has a transform and shapes and isn't hidden.
     * @return One when active, otherwise zero.
     */
    s32 is_active() const;

    u8 unk00[0x80];
    void* transform;
    u8 unk84[8];
    u8 unk8c_0_4 : 5;
    u8 is_hidden : 1;
    u8 unk8c_6_7 : 2;
    u8 unk8d[0x3BB];
    void* shape_root;
} FieldRigidBodyActiveView;

/** Partial FieldOrientedTransform: the position, rotation and scale of an oriented transform and its dirty flag. */
typedef struct FieldOrientedTransformView
{
    /**
     * @brief Copy the position and mark the transform dirty.
     * @param input New position.
     */
    void copy_translation(const FieldQword* input);

    /**
     * @brief Set the position with a w of one and mark the transform dirty.
     * @param x Position x.
     * @param y Position y.
     * @param z Position z.
     */
    void set_translation(float x, float y, float z);

    /**
     * @brief Set all four rotation components and mark the transform dirty.
     * @param x Rotation x.
     * @param y Rotation y.
     * @param z Rotation z.
     * @param w Rotation w.
     */
    void set_orientation_components(float x, float y, float z, float w);

    /**
     * @brief Copy the rotation and mark the transform dirty.
     * @param input New rotation.
     */
    void copy_orientation(const FieldQword* input);

    /**
     * @brief Convert Euler angles into the rotation and mark the transform dirty.
     * @param input Angles about x, y and z.
     */
    void convert_rotation(const float* input);

    /**
     * @brief Convert Euler angles into the rotation and mark the transform dirty.
     * @param input Angles about x, y and z.
     */
    void set_rotation_vector(const float* input);

    /**
     * @brief Convert three Euler angles into the rotation and mark the transform dirty.
     * @param x Angle about x.
     * @param y Angle about y.
     * @param z Angle about z.
     */
    void set_rotation(float x, float y, float z);

    /**
     * @brief Copy the scale and mark the transform dirty.
     * @param input New scale.
     */
    void copy_scale(const FieldQword* input);

    /**
     * @brief Set the scale's x, y and z and mark the transform dirty.
     * @param x Scale along x.
     * @param y Scale along y.
     * @param z Scale along z.
     */
    void set_scale(float x, float y, float z);

    /**
     * @brief Copy the position without marking the transform dirty.
     * @param input New position.
     */
    void set_translation_vector(const FieldQword* input);

    /**
     * @brief Copy the position without marking the transform dirty.
     * @param input New position.
     */
    void copy_position(const FieldQword* input);

    u8 unk00[0x20];
    FieldVector4 translation;
    FieldVector4 orientation;
    FieldVector4 scale;
    u8 transform_dirty;
} FieldOrientedTransformView;

/** Partial transform with its draw bucket byte at offset 0x60. */
typedef struct FieldByteState60
{
    /**
     * @brief Draw in the main list (bucket zero).
     */
    void set_default_draw_bucket();

    u8 unk00[0x60];
    u8 draw_bucket;
} FieldByteState60;

/** Partial FieldPositionTransform: the position of a position transform. */
typedef struct FieldPositionTransformView
{
    /**
     * @brief Set the position with a w of one.
     * @param x Position x.
     * @param y Position y.
     * @param z Position z.
     */
    void set_translation(float x, float y, float z);

    u8 unk00[0x20];
    float translation[4];
} FieldPositionTransformView;

extern u32 D_001B65BC;
extern u8 D_001B65C0;

/**
 * @brief Step to a shape's next sibling.
 * @param owner Current shape.
 * @return The next shape in the array.
 */
FieldShapeOwner18* shape_owner_next(FieldShapeOwner18* owner);

/**
 * @brief Test whether a shape is the last of its sibling run.
 * @param record Shape to test.
 * @return 1 for the last sibling, otherwise 0.
 */
s32 shape_owner_is_last(const FieldShapeOwner18* record);

/**
 * @brief Read a shape's first child.
 * @param record Shape to read.
 * @return The first child, or null.
 */
FieldShapeOwner18* shape_owner_children(const FieldShapeOwner18* record);

/**
 * @brief Read the index of a shape's first record.
 * @param record Shape to read.
 * @return The record index, or -1 when the shape has no records.
 */
s16 shape_owner_record_index(const FieldShapeOwner18* record);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_001EE160(void* object);

/**
 * @brief Return zero for this receiver.
 * @param object Receiver of the call.
 * @return Zero.
 */
s32 func_001EE170(void* object);

/**
 * @brief Test whether a value is negative.
 * @param object Receiver of the call.
 * @param value Value to test.
 * @return True when value is negative, otherwise false.
 */
bool func_001EE180(void* object, float value);

/**
 * @brief Return the address of g_default_bounding_sphere.
 * @return Address of the data.
 */
void* get_default_bounding_sphere();

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_001EE1B0(void* object);

/**
 * @brief Return zero for this receiver.
 * @param object Receiver of the call.
 * @return Zero.
 */
s32 func_001EE1C0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_001EE1D0(void* object);

struct FieldMatrix44;

/** Partial transform receiver with an embedded matrix at offset 0x90. */
struct FieldModelMatrix90
{
    /**
     * @brief Read the receiver's embedded transformation matrix.
     * @return Pointer to the stored matrix; no update is performed.
     */
    const FieldMatrix44* field_get_transform_matrix() const;

    u8 unk00[0x90];
    FieldMatrix44 transform;
};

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
    void setup_shape(FieldShapeOwner18* owner, FieldShapeRecord20* shape_record, u32 line_color, s32 flag);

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
    FieldShapeOwner18* shape_owner;
    FieldShapeRecord20* record;
    LibTransformOwner* transform;
    FieldVec4B* vertices;
    FieldVec4B* world_vertices;
    FieldIndexPair* edges;
    float opacity;
    FieldShapeState10* shape_state;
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
 * and plays the use animation. At most one exists at a time, in D_001B6428; vtable D_1504F0 in main data.
 */
class FieldActionPrompt : public FieldListObject
{
public:
    /** @brief Construct the object with its state cleared. */
    FieldActionPrompt();

    /** @brief Release the text resource slot and the target outline, and unmark the target. */
    virtual ~FieldActionPrompt();

    /** @brief Create and attach the interface widgets for the current target. */
    void create_widgets();

    /** @brief Drop the target, release the prompt and make the player skip its next action. */
    void reset_target();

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
    LibObject174F20* item_counts[2];
    s32 text_slot;
    FieldWireframeSet* target_outline;
    float step_timer;
    float start_delay;
    s8 step;
    u8 widgets_shown : 1;
    u8 released : 1;
    u8 sound_played : 1;
    u8 skip_effect : 1;
    u8 hammer_enabled : 1;
    u8 bomb_enabled : 1;
    u8 counter_mode : 1;
    u8 hidden_for_event : 1;
    u8 unk4e[2];
};

/** The field's copy of LibPositionTransform, with vtable D_150460 in main data. */
class FieldPositionTransform : public FieldListObject
{
public:
    /** @brief Start at the origin; Lib's position transform constructor does this. */
    FieldPositionTransform();

    virtual ~FieldPositionTransform()
    {
    }
};

/** The field's copy of LibOrientedTransform (position, rotation and scale), with vtable D_150350 in main data. */
class FieldOrientedTransform : public FieldPositionTransform
{
public:
    virtual ~FieldOrientedTransform()
    {
    }

    u8 unk14[0xC];
    LibVector4 translation;
    LibVector4 orientation;
    LibVector4 scale;
    u8 transform_dirty;
};

/** The field's copy of LibTransformOwner, seen through its inline destructor. */
class FieldTransformOwner : public FieldOrientedTransform
{
public:
    /** @brief Remove this object's mask from the resident flags, then detach it. */
    virtual ~FieldTransformOwner()
    {
        u32 mask = ~unk8c;
        u32 previous = D_001B65BC;
        unk8c &= mask;
        D_001B65BC &= mask;

        if (previous != D_001B65BC)
        {
            D_001B65C0 = 1;
        }
    }

    u8 unk60[0x2C];
    u32 unk8c;
};

/** Field transform with MAIN vtable D_1503A0 and global storage release. */
class FieldClass1503A0 : public FieldTransformOwner
{
public:
    virtual ~FieldClass1503A0();
};

/** Position transform that draws through GS register writes, with vtable D_150490 in main data. */
class FieldClass150490 : public FieldPositionTransform
{
public:
    virtual ~FieldClass150490();

    /**
     * @brief Add the object's GS register writes to a packet; this class adds none.
     * @param packet Packet to append to.
     */
    virtual void add_gs_registers(ResidentPacket* packet);
};

/** Wireframe outlines of an actor's collision shapes, one FieldWireframeShape each; vtable D_1504C0 in main data. */
class FieldWireframeSet : public FieldClass150490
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
    void create_shapes_until_terminal(FieldShapeOwner18* owner, FieldShapeRecord20* record);

    /**
     * @brief Create and attach shapes from the owner's indexed record array.
     * @param owner Shape owner containing the record index.
     * @param data Shape state and record arrays.
     */
    void create_indexed_shapes(FieldShapeOwner18* owner, FieldShapeData10* data);

    /**
     * @brief Create shapes for an owner array and its nested child arrays.
     * @param owner First owner descriptor.
     * @param data Shape records and state entries.
     */
    void create_nested_shapes(FieldShapeOwner18* owner, FieldShapeData10* data);

    /**
     * @brief Bind shape data, create the owner's indexed shapes and process its children.
     * @param owner Owner descriptor.
     * @param data Shape records and state entries.
     */
    void bind_shape_data(FieldShapeOwner18* owner, FieldShapeData10* data);

    /**
     * @brief Allocate a shape, append it to the list and bind its owner's state and record.
     * @param owner Shape owner and state index.
     * @param record Shape record to bind.
     */
    void append_shape(FieldShapeOwner18* owner, FieldShapeRecord20* record)
    {
        FieldWireframeShape* shape = new(0) FieldWireframeShape;
        shapes.append_node(shape, LibUpdateList::DEFAULT_NODE_KIND);
        shape->shape_state = &shape_data->entries[owner->entry_index].state;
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

    u8 unk14[0x1C];
    FieldShapeOwner18* root_shape;
    FieldShapeData10* shape_data;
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
    return reinterpret_cast<FieldInputState*>(g_field_context_ref->context->input)->button_masks[4] & mask;
}

/**
 * @brief Test the owner array's terminal flag.
 * @param owner Current owner record.
 * @return Whether the record terminates its array.
 */
static inline bool field_owner_is_last(const FieldShapeOwner18* owner)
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
static inline void show_number(LibObject174F20* widget, u32 value)
{
    widget->numeric_value = value;
    widget->needs_redraw = 1;
}

#endif
