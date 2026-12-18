#ifndef SO3_OVERLAYS_1067_00_EVENT_SHAPES_H
#define SO3_OVERLAYS_1067_00_EVENT_SHAPES_H

#include "types.h"
#include "overlays/1067-00/actor_base.h"

class FieldScriptCylinderShape;
class FieldScriptRectShape;
class FieldMaskedRectShape;
class FieldEventShape;
class FieldEventShapeList;
class FieldCharacterActor;
struct FieldCondition16;
struct FieldScriptCursorU32;
struct FieldVec4A;
struct FieldVec4B;
struct LibUpdateList;
struct ResidentContextScript;

/** Mask selection and angular interval used by shape evaluators. */
typedef struct FieldCondition16
{
    u32 unk00;
    float unk04;
    float unk08;
    u8 unk0c;
    u8 unk0d[3];
} FieldCondition16;

/**
 * @brief Test listed script shapes and dispatch their events.
 * @param list Circular shape list.
 * @param actor Query receiver.
 * @param kind Shape flag selector.
 * @return Whether an event was dispatched.
 */
bool test_script_shapes(struct LibUpdateList* list, struct FieldActor* actor, u8 kind);

s32 func_001EF6C0(FieldScriptCursorU32* cursor);

/**
 * @brief Create a rectangular script shape and append it to the script shape list.
 * @param cursor Operand cursor supplying the shape parameters.
 * @return Always one.
 */
s32 create_rect_script_shape(FieldScriptCursorU32* cursor);

/**
 * @brief Create a conditional cylindrical shape and append it to the script shape list.
 * @param cursor Operand cursor supplying the shape parameters.
 * @return Always one.
 */
s32 create_conditional_cylinder_shape(FieldScriptCursorU32* cursor);

/**
 * @brief Create a cylindrical script shape and append it to the shape list.
 * @param cursor Operand cursor supplying the shape parameters.
 * @return Always one.
 */
s32 create_cylinder_script_shape(FieldScriptCursorU32* cursor);

/**
 * @brief Test the shape condition and its expanded rectangular bounds.
 * @param object Conditional rectangular shape.
 * @param input Position and radius to test.
 * @param mask Selected condition bits.
 * @param direction Direction used by the angle condition.
 * @param tolerance Vertical overlap allowance.
 * @return Whether both tests succeed.
 */
bool test_rect_bounds(struct FieldMaskedRectShape* object, const struct FieldVec4B* input, u32 mask, float direction, float tolerance);

/**
 * @brief Test a selected mask and angular interval.
 * @param condition Mask selector and angle range.
 * @param mask Selected condition bits.
 * @param position Position used by relative angle conditions.
 * @param center Center used by relative angle conditions.
 * @param direction Direction in radians.
 * @return One when the condition succeeds, otherwise zero.
 */
s32 test_angular_interval(FieldCondition16* condition, u32 mask, const struct FieldVec4B* position, const struct FieldVec4B* center, float direction);

/**
 * @brief Return three for this receiver.
 * @param object Receiver of the call.
 * @return Three.
 */
s32 func_001EE260(void* object);

/**
 * @brief Clean up the receiver and add it to the resident queue.
 * @param object Receiver to clean up and queue.
 */
void release_shape(void* object);

/**
 * @brief Find the script's coordinate record and copy its position and condition words.
 * @param state Script owner.
 * @param offset Byte offset into the script, rounded down to a word boundary.
 * @param position Receives three coordinates converted from signed integers.
 * @param word Receives the record's first word.
 * @param packed Receives its packed condition flags.
 * @return One when a coordinate record is found, otherwise zero.
 */
s32 find_script_coordinates(struct ResidentContextScript* state, u32 offset, float* position, u32* word, u32* packed);

/** Partial 0x40-byte field object with vtable D_1505B0, derived from the node base. */
class FieldEventShape : public FieldListObject
{
public:
    u8 unk14[4];
    void* unk18;
    u8 unk1c;
    u8 unk1d[3];
    FieldVec4B unk20;
    float unk30;
    u32 unk34;
    u32 unk38;
    u8 unk3c[4];

    virtual ~FieldEventShape()
    {
    }

    /**
     * @brief Allocate storage through the Lib heap selection routine.
     * @param size Byte count to allocate.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /** @brief Release storage through the Lib heap selection routine. */
    static void operator delete(void* object);
};

/** Partial rectangular shape base with dimensions and a rotation matrix. */
class FieldRectShapeBase : public FieldEventShape
{
public:
    virtual ~FieldRectShapeBase()
    {
    }

    float unk40;
    float unk44;
    float unk48;
    u8 unk4c[4];
    LibMatrix44Value unk50;
};

/** Partial rectangular shape with an additional mask and angle condition. */
class FieldMaskedRectShape : public FieldRectShapeBase
{
public:
    /**
     * @brief Initialize a rectangular shape and its conditional angle range.
     * @param owner Associated owner.
     * @param position Shape position.
     * @param dimensions Width, depth, height and rotation angle.
     * @param angles Angle center and range in the first two components.
     * @param word38 Word stored at offset 0x38.
     * @param word34 Word stored at offset 0x34.
     * @param mask Condition mask.
     * @param flags Condition flags.
     */
    FieldMaskedRectShape(void* owner, FieldVec4A position, FieldVec4A dimensions, FieldVec4A angles, u32 word38, u32 word34, u32 mask, u8 flags);

    virtual ~FieldMaskedRectShape();

    FieldCondition16 unk90;
};

/** Rectangular shape with an optional script-derived position and condition. */
class FieldScriptRectShape : public FieldRectShapeBase
{
public:
    /**
     * @brief Initialize the rectangular shape and its optional script condition.
     * @param owner Associated owner.
     * @param position Shape position.
     * @param dimensions Width, depth, height and rotation angle.
     * @param flags Shape and script condition flags.
     * @param word38 Word stored at offset 0x38.
     * @param word34 Word stored at offset 0x34, also used as the script offset.
     */
    FieldScriptRectShape(void* owner, FieldVec4A position, FieldVec4A dimensions, u8 flags, u32 word38, u32 word34);

    virtual ~FieldScriptRectShape();

    /**
     * @brief Test the selected shape flag and its expanded rectangular bounds.
     * @param input Position and radius to test.
     * @param kind Flag selector.
     * @param tolerance Vertical overlap allowance.
     * @return Whether the flag and geometry tests succeed.
     */
    bool test_rect_shape(const FieldVec4B* input, u8 kind, float tolerance);

    u8 unk90;
    u8 unk91;
    FieldVec4A unka0;
    u32 unkb0;
    u8 unkb4_0 : 1;
    u8 unkb4_1_7 : 7;
};

/** Cylindrical shape base with its radius at offset 0x40. */
class FieldCylinderShapeBase : public FieldEventShape
{
public:
    virtual ~FieldCylinderShapeBase()
    {
    }

    float unk40;
};

/** Cylindrical shape with an optional script-derived position and condition. */
class FieldScriptCylinderShape : public FieldCylinderShapeBase
{
public:
    /**
     * @brief Initialize the cylinder and its optional script condition.
     * @param owner Associated owner.
     * @param position Shape position.
     * @param dimensions Radius and height in the first two components.
     * @param flags Shape options; bit 4 requests coordinates from the script.
     * @param word38 Word stored at offset 0x38.
     * @param word34 Word stored at offset 0x34, also used as the script byte offset.
     */
    FieldScriptCylinderShape(void* owner, FieldVec4A position, FieldVec4A dimensions, u8 flags, u32 word38, u32 word34);

    virtual ~FieldScriptCylinderShape();

    /**
     * @brief Test the selected shape flag, vertical overlap and xyz radius bound.
     * @param input Position and radius to test.
     * @param kind Flag selector.
     * @param tolerance Vertical overlap allowance.
     * @return Whether the flag and geometry tests succeed.
     */
    bool test_cylinder_shape(const FieldVec4B* input, u8 kind, float tolerance);

    u8 unk50;
    u8 unk51;
    FieldVec4A unk60;
    u32 unk70;
    u8 unk74_0 : 1;
    u8 unk74_1_7 : 7;
};

/** Cylindrical shape with a selected mask and angular interval. */
class FieldMaskedCylinderShape : public FieldCylinderShapeBase
{
public:
    /**
     * @brief Initialize the cylinder and its conditional angle range.
     * @param owner Associated owner.
     * @param position Shape position.
     * @param dimensions Radius, height, angle center and angle width.
     * @param word38 Word stored at offset 0x38.
     * @param word34 Word stored at offset 0x34.
     * @param mask Condition mask.
     * @param flags Condition flags.
     */
    FieldMaskedCylinderShape(void* owner, FieldVec4A position, FieldVec4A dimensions, u32 word38, u32 word34, u32 mask, u8 flags);

    virtual ~FieldMaskedCylinderShape();

    FieldCondition16 unk50;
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
