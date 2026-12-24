#ifndef SO3_OVERLAYS_1067_00_EVENT_SHAPES_H
#define SO3_OVERLAYS_1067_00_EVENT_SHAPES_H

#include "types.h"
#include "overlays/1067-00/actor_base.h"

class FieldScriptCylinderShape;
class FieldScriptRectShape;
class FieldMaskedRectShape;
class FieldEventShape;
class FieldEventShapeList;
#ifdef SO3_FIELD_1070
class FieldCylinderOutline;
class FieldRectOutline;
#endif
struct FieldButtonCondition;
struct FieldVec4A;
struct FieldVec4B;
struct LibUpdateList;

/** Bits of FieldEventShape::shape_kind. */
enum
{
    /** Fires on a button press inside the shape (FieldMaskedRectShape, FieldMaskedCylinderShape). */
    EVENT_SHAPE_CONDITIONAL = 0x1,
    EVENT_SHAPE_RECT = 0x2
};

/** Trigger flags of FieldScriptRectShape and FieldScriptCylinderShape: which actor kinds set the shape off. */
enum
{
    EVENT_TRIGGER_PLAYER = 0x2,
    EVENT_TRIGGER_CHARACTER = 0x4,
    EVENT_TRIGGER_ENEMY = 0x8,
    EVENT_TRIGGER_ACTORS = EVENT_TRIGGER_PLAYER | EVENT_TRIGGER_CHARACTER | EVENT_TRIGGER_ENEMY,
    EVENT_TRIGGER_SCRIPT_POSITION = 0x10
};

/** Bits of FieldButtonCondition::flags. */
enum
{
    /** Push the actor a little toward the shape's centre when it fires. */
    CONDITION_PUSH_BACK = 0x1,
    /** Test the actor's facing against the direction to the shape's centre instead of a fixed angle. */
    CONDITION_FACING_CENTRE = 0x2
};

/** Button condition and facing range of a button-press shape. */
typedef struct FieldButtonCondition
{
    u32 buttons;
    float facing;
    float facing_range;
    u8 flags;
    u8 unk0d[3];
} FieldButtonCondition;

/**
 * @brief Test listed script shapes and dispatch their events.
 * @param list Circular shape list.
 * @param actor Query receiver.
 * @param kind Actor kind of the actor testing the shapes (0 player, 1 character, 2 enemy).
 * @return Whether an event was dispatched.
 */
bool test_script_shapes(struct LibUpdateList* list, struct FieldActor* actor, u8 kind);

/**
 * @brief Test the shape condition and its expanded rectangular bounds.
 * @param object Conditional rectangular shape.
 * @param input Position and radius to test.
 * @param mask Buttons pressed.
 * @param direction Direction used by the angle condition.
 * @param tolerance Vertical overlap allowance.
 * @return Whether both tests succeed.
 */
bool test_rect_bounds(struct FieldMaskedRectShape* object, const struct FieldVec4B* input, u32 mask, float direction, float tolerance);

/**
 * @brief Test a shape condition's buttons and facing range.
 * @param condition Buttons and facing range.
 * @param mask Buttons pressed.
 * @param position Position used by relative angle conditions.
 * @param center Center used by relative angle conditions.
 * @param direction Direction in radians.
 * @return One when the condition succeeds, otherwise zero.
 */
s32 test_angular_interval(FieldButtonCondition* condition, u32 mask, const struct FieldVec4B* position, const struct FieldVec4B* center, float direction);

/**
 * @brief Find the script's coordinate record and copy its position and condition words.
 * @param state Script owner.
 * @param offset Byte offset into the script, rounded down to a word boundary.
 * @param position Receives three coordinates converted from signed integers.
 * @param word Receives the record's first word.
 * @param packed Receives its packed condition flags.
 * @return One when a coordinate record is found, otherwise zero.
 */
s32 find_script_coordinates(FieldDisplayScript* state, u32 offset, float* position, u32* word, u32* packed);

/**
 * Map area that sends a script event when an actor walks into it (or, for the conditional kinds, presses a button in
 * it), with vtable D_1505B0. Shapes live in the field context's event_shapes list.
 */
class FieldEventShape : public FieldListObject
{
public:
    u8 unk14[4];
    void* owner_key;
    u8 shape_kind;
    u8 unk1d[3];
    FieldVec4B centre;
    float height;
    u32 script_offset;
    u32 event_arg;
    u8 unk3c[4];

    virtual ~FieldEventShape()
    {
    }

    /** @brief Detach the shape and queue it for release. */
    virtual void release();

#ifdef SO3_FIELD_1070
    /** @brief Create the outline the debug options show; a plain shape has none. */
    virtual void create_outline();

    /** @brief Release the outline; a plain shape has none. */
    virtual void release_outline();

    /** @brief Fit the outline to the shape; a plain shape has none. */
    virtual void update_outline();
#endif

    /**
     * @brief Allocate storage through the Lib heap selection routine.
     * @param size Byte count to allocate.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /** @brief Release storage through the Lib heap selection routine. */
    static void operator delete(void* object);
};

/** Rotated box shape: width, depth, rotation angle and the matrix into the box's frame. */
class FieldRectShapeBase : public FieldEventShape
{
public:
#ifdef SO3_FIELD_1070
    /** @brief Start with an outline. */
    FieldRectShapeBase()
    {
        outline = 0;
        create_outline();
    }

    /** @brief Release the outline. */
    virtual ~FieldRectShapeBase()
    {
        release_outline();
    }

    /** @brief Create the outline and add it to the debug display. */
    virtual void create_outline();

    /** @brief Release the outline. */
    virtual void release_outline();

    /** @brief Fit the outline to the box. */
    virtual void update_outline();
#else
    virtual ~FieldRectShapeBase()
    {
    }
#endif

    float width;
    float depth;
    float angle;
    u8 unk4c[4];
    LibMatrix44Value frame_matrix;
#ifdef SO3_FIELD_1070
    FieldRectOutline* outline;
    u8 unk94[0xC];
#endif
};

/** Box that fires on a button press while the actor faces the right way. */
class FieldMaskedRectShape : public FieldRectShapeBase
{
public:
    /**
     * @brief Initialize a rectangular shape and its conditional angle range.
     * @param owner Associated owner.
     * @param position Shape position.
     * @param dimensions Width, depth, height and rotation angle.
     * @param angles Angle center and range in the first two components.
     * @param arg Argument packed into the event the shape sends.
     * @param offset Script offset of the event.
     * @param mask Button bits, or a configured-button selector in the high halfword.
     * @param flags CONDITION_ bits.
     */
    FieldMaskedRectShape(void* owner, FieldVec4A position, FieldVec4A dimensions, FieldVec4A angles, u32 arg, u32 offset, u32 mask, u8 flags);

    virtual ~FieldMaskedRectShape();

    FieldButtonCondition condition;
};

/** Box that fires when an actor of a trigger kind walks in, optionally placed by script coordinates. */
class FieldScriptRectShape : public FieldRectShapeBase
{
public:
    /**
     * @brief Initialize the rectangular shape and its optional script condition.
     * @param owner Associated owner.
     * @param position Shape position.
     * @param dimensions Width, depth, height and rotation angle.
     * @param flags EVENT_TRIGGER_ bits.
     * @param arg Argument packed into the event the shape sends.
     * @param offset Script offset of the event, also where script coordinates are looked up.
     */
    FieldScriptRectShape(void* owner, FieldVec4A position, FieldVec4A dimensions, u8 flags, u32 arg, u32 offset);

    virtual ~FieldScriptRectShape();

    /**
     * @brief Test the selected shape flag and its expanded rectangular bounds.
     * @param input Position and radius to test.
     * @param kind Actor kind (0 player, 1 character, 2 enemy).
     * @param tolerance Vertical overlap allowance.
     * @return Whether the flag and geometry tests succeed.
     */
    bool test_rect_shape(const FieldVec4B* input, u8 kind, float tolerance);

    u8 triggers;
    u8 script_flags;
    FieldVec4A script_position;
    u32 destination_map;
    u8 skip_preload : 1;
    u8 unkb4_1_7 : 7;
};

/** Vertical cylinder shape with its radius. */
class FieldCylinderShapeBase : public FieldEventShape
{
public:
#ifdef SO3_FIELD_1070
    /** @brief Start with an outline. */
    FieldCylinderShapeBase()
    {
        outline = 0;
        create_outline();
    }

    /** @brief Release the outline. */
    virtual ~FieldCylinderShapeBase()
    {
        release_outline();
    }

    /** @brief Create the outline and add it to the debug display. */
    virtual void create_outline();

    /** @brief Release the outline. */
    virtual void release_outline();

    /** @brief Pick the outline's colour. */
    virtual void update_outline();
#else
    virtual ~FieldCylinderShapeBase()
    {
    }
#endif

    float radius;
#ifdef SO3_FIELD_1070
    FieldCylinderOutline* outline;
#endif
};

/** Cylinder that fires when an actor of a trigger kind walks in, optionally placed by script coordinates. */
class FieldScriptCylinderShape : public FieldCylinderShapeBase
{
public:
    /**
     * @brief Initialize the cylinder and its optional script condition.
     * @param owner Associated owner.
     * @param position Shape position.
     * @param dimensions Radius and height in the first two components.
     * @param flags EVENT_TRIGGER_ bits.
     * @param arg Argument packed into the event the shape sends.
     * @param offset Script offset of the event, also where script coordinates are looked up.
     */
    FieldScriptCylinderShape(void* owner, FieldVec4A position, FieldVec4A dimensions, u8 flags, u32 arg, u32 offset);

    virtual ~FieldScriptCylinderShape();

    /**
     * @brief Test the selected shape flag, vertical overlap and xyz radius bound.
     * @param input Position and radius to test.
     * @param kind Actor kind (0 player, 1 character, 2 enemy).
     * @param tolerance Vertical overlap allowance.
     * @return Whether the flag and geometry tests succeed.
     */
    bool test_cylinder_shape(const FieldVec4B* input, u8 kind, float tolerance);

    u8 triggers;
    u8 script_flags;
    FieldVec4A script_position;
    u32 destination_map;
    u8 skip_preload : 1;
    u8 unk74_1_7 : 7;
};

/** Cylinder that fires on a button press while the actor faces the right way. */
class FieldMaskedCylinderShape : public FieldCylinderShapeBase
{
public:
    /**
     * @brief Initialize the cylinder and its conditional angle range.
     * @param owner Associated owner.
     * @param position Shape position.
     * @param dimensions Radius, height, angle center and angle width.
     * @param arg Argument packed into the event the shape sends.
     * @param offset Script offset of the event.
     * @param mask Button bits, or a configured-button selector in the high halfword.
     * @param flags CONDITION_ bits.
     */
    FieldMaskedCylinderShape(void* owner, FieldVec4A position, FieldVec4A dimensions, u32 arg, u32 offset, u32 mask, u8 flags);

    virtual ~FieldMaskedCylinderShape();

    FieldButtonCondition condition;
};

/** 0x7C-byte shape list whose destructor releases the inherited entries. */
class FieldEventShapeList : public FieldUpdateList
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    FieldEventShapeList()
    {
    }

    /** @brief Release every listed shape and the inherited list state. */
    virtual ~FieldEventShapeList();

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /**
     * @brief Send the event of the first button-press shape the actor is in, facing and pressing the right button
     *        for, and push the actor toward its centre when the shape asks for it.
     * @param actor Actor supplying position, radius, height and direction.
     * @param mask Buttons pressed.
     * @return One when a shape the actor wasn't already in fired, otherwise zero.
     */
    s32 test_conditional_shapes(FieldActor* actor, u32 mask);

#ifdef SO3_FIELD_1070
    /** @brief Create and fit the outline of every listed shape. */
    void func_002366D0();

    /** @brief Release the outline of every listed shape. */
    void func_00236760();
#endif

    u8 unk78[4];
};

/** @brief Return the xyz length computed by the shared VU helper. */
static inline float field_length_xyz(const FieldVec4B& value)
{
    FieldVec4A result;
    vu0_length_xyz(&result, &value);
    return result.x;
}

#endif
