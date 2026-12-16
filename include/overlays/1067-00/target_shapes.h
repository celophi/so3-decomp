#ifndef SO3_OVERLAYS_1067_00_TARGET_SHAPES_H
#define SO3_OVERLAYS_1067_00_TARGET_SHAPES_H

#include "types.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/player_actor.h"

#ifdef __cplusplus
class FieldClass1504C0;
class FieldClass1504F0;
class FieldClass178A90;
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
#else
typedef struct FieldClass1504C0 FieldClass1504C0;
typedef struct FieldClass1504F0 FieldClass1504F0;
typedef struct FieldClass178A90 FieldClass178A90;
typedef struct FieldModelMatrix90 FieldModelMatrix90;
typedef struct FieldShapeData10 FieldShapeData10;
typedef struct FieldShapeOwner18 FieldShapeOwner18;
typedef struct FieldVec4A FieldVec4A;
typedef struct FieldVec4B FieldVec4B;
typedef struct LibContainer LibContainer;
typedef struct LibDrawWidget LibDrawWidget;
typedef struct LibObject174F20 LibObject174F20;
typedef struct LibPanel LibPanel;
typedef struct LibTextWidget LibTextWidget;
typedef struct LibUpdateList LibUpdateList;
#endif

/** Partial receiver with pointers at offsets 0x80 and 0x448 and a disabling bit 5 at offset 0x8C. */
typedef struct FieldGatedObject448
{
    u8 unk00[0x80];
    void* unk80;
    u8 unk84[8];
    u8 unk8c_0_4 : 5;
    u8 unk8c_5 : 1;
    u8 unk8c_6_7 : 2;
    u8 unk8d[0x3BB];
    void* unk448;
} FieldGatedObject448;

/** Partial receiver with three four-float values and a byte flag. */
typedef struct FieldVectorState50
{
    u8 unk00[0x20];
    FieldVector4 unk20;
    FieldVector4 unk30;
    FieldVector4 unk40;
    u8 transform_dirty;
} FieldVectorState50;

/** Partial receiver with a byte flag at offset 0x60. */
typedef struct FieldByteState60
{
    u8 unk00[0x60];
    u8 unk60;
} FieldByteState60;

/** Partial receiver with four floats at offset 0x20. */
typedef struct FieldFloat4At20
{
    u8 unk00[0x20];
    float unk20[4];
} FieldFloat4At20;

/** Partial resident state with a scalar at offset 0x5FC and flags at offsets 0x6D2-0x6D3. */
typedef struct FieldObject220150
{
    u8 unk00[0x5FC];
    float value;
    u8 unk600[0xD2];
    u8 unk6D2_0_5 : 6;
    u8 unk6D2_6 : 1;
    u8 unk6D2_7 : 1;
    u8 unk6D3_0 : 1;
    u8 unk6D3_1 : 1;
    u8 unk6D3_2 : 1;
    u8 unk6D3_3_7 : 5;
} FieldObject220150;
#ifdef __cplusplus

/**
 * @brief Read the receiver's embedded transformation matrix.
 * @param object Matrix-owning receiver.
 * @return Pointer to the stored matrix; no update is performed.
 */
extern "C" const FieldMatrix44* field_get_transform_matrix(const FieldModelMatrix90* object);

extern "C" u32 D_001B65BC;
extern "C" u8 D_001B65C0;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Advance to the next owner descriptor.
 * @param owner Current descriptor.
 * @return Next descriptor in the array.
 */
FieldShapeOwner18* func_001EB2B0(FieldShapeOwner18* owner);

/**
 * @brief Test bit 5 of the flag byte at offset 0xA.
 * @param record Record to inspect.
 * @return 1 when the bit is set, otherwise 0.
 */
s32 func_001EB2C0(const FieldShapeOwner18* record);

/**
 * @brief Read the leading pointer.
 * @param record Record to inspect.
 * @return The stored pointer.
 */
FieldShapeOwner18* func_001EB2D0(const FieldShapeOwner18* record);

/**
 * @brief Read the signed halfword at offset 0xE.
 * @param record Record to inspect.
 * @return The stored halfword.
 */
s16 func_001EB2E0(const FieldShapeOwner18* record);

/**
 * @brief Test that both pointers at offsets 0x80 and 0x448 are set and bit 5 at offset 0x8C is clear.
 * @param object Receiver to inspect.
 * @return 1 when all conditions hold, otherwise 0.
 */
s32 func_001ECF10(const FieldGatedObject448* object);

/**
 * @brief Mark the vector state and copy a 16-byte value into its first vector.
 * @param state Receiver to update.
 * @param input Value to copy.
 */
void func_001EDE60(FieldVectorState50* state, const FieldQword* input);

/**
 * @brief Mark the vector state and copy a 16-byte value into its second vector.
 * @param state Receiver to update.
 * @param input Value to copy.
 */
void func_001EDEC0(FieldVectorState50* state, const FieldQword* input);

/**
 * @brief Mark the vector state and copy a 16-byte value into its third vector.
 * @param state Receiver to update.
 * @param input Value to copy.
 */
void func_001EDF80(FieldVectorState50* state, const FieldQword* input);

/**
 * @brief Copy a 16-byte value into the first vector.
 * @param state Receiver to update.
 * @param input Value to copy.
 */
void func_001EE210(FieldVectorState50* state, const FieldQword* input);

/**
 * @brief Copy a 16-byte value into the first vector.
 * @param state Receiver to update.
 * @param input Value to copy.
 */
void func_001EE220(FieldVectorState50* state, const FieldQword* input);

/**
 * @brief Mark the vector state and set its first four-float value with a final component of one.
 * @param state Receiver to update.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 */
void func_001EDE80(FieldVectorState50* state, float x, float y, float z);

/**
 * @brief Mark the vector state and set its second four-float value.
 * @param state Receiver to update.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 * @param w Fourth component.
 */
void func_001EDEA0(FieldVectorState50* state, float x, float y, float z, float w);

/**
 * @brief Mark the vector state and transform an input into its second value.
 * @param state Receiver to update.
 * @param input Four-float input to transform.
 */
void func_001EDEE0(FieldVectorState50* state, const float* input);

/**
 * @brief Mark the vector state and transform an input into its second value.
 * @param state Receiver to update.
 * @param input Four-float input to transform.
 */
void func_001EDF10(FieldVectorState50* state, const float* input);

/**
 * @brief Mark the vector state and transform a three-float input with a final component of one.
 * @param state Receiver to update.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 */
void func_001EDF40(FieldVectorState50* state, float x, float y, float z);

/**
 * @brief Mark the vector state and set the first three components of its third value.
 * @param state Receiver to update.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 */
void func_001EDFA0(FieldVectorState50* state, float x, float y, float z);

/**
 * @brief Clear the byte flag at offset 0x60.
 * @param state Receiver to update.
 */
void func_001EE150(FieldByteState60* state);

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
void* func_001EE1A0();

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

/**
 * @brief Set four floats at offset 0x20, using one as the last component.
 * @param state Receiver to update.
 * @param x First component.
 * @param y Second component.
 * @param z Third component.
 */
void func_001EE230(FieldFloat4At20* state, float x, float y, float z);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/**
 * @brief Check whether the actor may act on the field action button now.
 * @param actor Field actor.
 * @param confirm Nonzero to only check the conditions; zero also needs the button and calls func_001E95B0.
 * @return 1 when allowed (or func_001E95B0's result), otherwise 0. A pending one-shot block is cleared and
 * returns 0.
 */
extern "C" s32 func_00220630(FieldClass152350* actor, s32 confirm);

/** Partial transform receiver with an embedded matrix at offset 0x90. */
struct FieldModelMatrix90
{
    u8 unk00[0x90];
    FieldMatrix44 transform;
};

/** Two vertex indices of one line segment. */
struct FieldIndexPair
{
    FieldIndexPair();

    /**
     * @brief Set both indices.
     * @param from First vertex index.
     * @param to Second vertex index.
     */
    FieldIndexPair(s16 from, s16 to)
    {
        unk00 = from;
        unk02 = to;
    }

    s16 unk00;
    s16 unk02;
};

/** Partial class derived from FieldListObject, with vtable D_150330 in main data. */
class FieldClass150330 : public FieldListObject
{
public:
    /** @brief Clear the words, array pointers and halfwords, and set flag bit 1 at offset 0x3C. */
    FieldClass150330();

    /** @brief Delete the three arrays at offsets 0x24-0x2C, then destroy the object. */
    virtual ~FieldClass150330();

    /** @brief Detach the object and queue it on the resident object queue. */
    virtual void func_001DD7B0();

    /**
     * @brief Append one line segment between two vertices to a packet.
     * @param packet Packet to append to.
     * @param from First vertex.
     * @param to Second vertex.
     * @param color Packed colour, alpha in the top byte.
     */
    void func_001E9690(ResidentPacket* packet, const FieldVec4B* from, const FieldVec4B* to, u32 color);

    /** @brief Transform the shape vertices when its shape mode or owner permits it, then mark them ready. */
    void func_001E9A50();

    /**
     * @brief Set up the shape from its owner and record, build its vertices, and move them to the record's centre.
     * @param owner Owner stored at offset 0x18; its object at offset 4 is stored at offset 0x20.
     * @param record Shape record stored at offset 0x1C; its low four flag bits select the shape.
     * @param color Packed colour stored at offset 0x14.
     * @param flag Stored in flag bit 2 at offset 0x3C; enlarges the shape by 5%.
     */
    void func_001EA2E0(FieldShapeOwner18* owner, FieldShapeRecord20* record, u32 color, s32 flag);

    /**
     * @brief Allocate and build the eight vertices and twelve edges of the box between two corners.
     * @param low Lower corner.
     * @param high Upper corner.
     */
    void func_001E9B80(const FieldVec4B* low, const FieldVec4B* high);

    /**
     * @brief Build the vertices and segments of a round shape.
     * @param radius Shape radius.
     */
    void func_001E9EA0(float radius);

    u32 unk14;
    FieldShapeOwner18* unk18;
    FieldShapeRecord20* unk1c;
    LibTransformOwner* unk20;
    FieldVec4B* unk24;
    FieldVec4B* unk28;
    FieldIndexPair* unk2c;
    float unk30;
    FieldShapeState10* unk34;
    s16 unk38;
    s16 unk3a;
    u8 unk3c_0 : 1;
    u8 unk3c_1 : 1;
    u8 unk3c_2 : 1;
    s8 unk3c_3_5 : 3;
    u8 unk3c_6_7 : 2;
};

/**
 * Partial 0x50-byte class derived from FieldListObject, with vtable D_1504F0
 * in main data. At most one exists at a time, in D_001B6428.
 */
class FieldClass1504F0 : public FieldListObject
{
public:
    /** @brief Construct the object with its state cleared. */
    FieldClass1504F0();

    /**
     * @brief Release the Lib slot at offset 0x3C and the object at offset 0x40, reset the target's
     * state flags (resetting its scale first unless flag bit 0 or 1 is set), then destroy the object.
     */
    virtual ~FieldClass1504F0();

    /** @brief Create and attach the interface widgets for the current target. */
    void func_001ED160();

    /** @brief Reset the target's scale and flags, detach the receiver, and mark the resident context. */
    void func_001EB590();

    /** @brief Detach and queue the receiver once, request container detachment, and clear the current instance. */
    virtual void func_001DD7B0();

    /** @brief Pick the object the player can act on, mark it, and run the action the player starts on it. */
    virtual void update();

    FieldClass153400* unk14;
    LibContainer* unk18;
    LibPanel* unk1c;
    LibTextWidget* unk20;
    LibPanel* unk24[2];
    LibTextWidget* unk2c[2];
    LibObject174F20* unk34[2];
    s32 unk3c;
    FieldClass1504C0* unk40;
    float unk44;
    float unk48;
    s8 unk4c;
    u8 unk4d_0 : 1;
    u8 unk4d_1 : 1;
    u8 unk4d_2 : 1;
    u8 unk4d_3 : 1;
    u8 unk4d_4 : 1;
    u8 unk4d_5 : 1;
    u8 unk4d_6 : 1;
    u8 unk4d_7 : 1;
    u8 unk4e[2];
};

/** Partial class derived from FieldListObject, with vtable D_150460 in main data. */
class FieldClass150460 : public FieldListObject
{
public:
    /** @brief Start at the origin; Lib's position transform constructor does this. */
    FieldClass150460();

    virtual ~FieldClass150460()
    {
    }
};

/** Transform base with MAIN vtable D_150350 and aligned vectors at 0x20-0x40. */
class FieldClass150350 : public FieldClass150460
{
public:
    virtual ~FieldClass150350()
    {
    }

    u8 unk14[0xC];
    LibVector4 unk20;
    LibVector4 unk30;
    LibVector4 unk40;
    u8 unk50;
};

/** Field-context transform stage observed in the destructor at 0x22B2F0. */
class FieldClass178A90 : public FieldClass150350
{
public:
    /** @brief Remove this object's mask from the resident flags, then detach it. */
    virtual ~FieldClass178A90()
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
class FieldClass1503A0 : public FieldClass178A90
{
public:
    virtual ~FieldClass1503A0();
};

/** Partial class derived from FieldClass150460, with vtable D_150490 in main data. */
class FieldClass150490 : public FieldClass150460
{
public:
    virtual ~FieldClass150490();

    /**
     * @brief Add the object's GS register writes to a packet; this class adds none.
     * @param packet Packet to append to.
     */
    virtual void func_001EAC90(ResidentPacket* packet);
};

/**
 * Partial class derived from FieldClass150490, with vtable D_1504C0 in main
 * data. Owns a list of FieldListObject objects at offset 0x38.
 */
class FieldClass1504C0 : public FieldClass150490
{
public:
    /** @brief Start with no shapes, no owner and the state flags clear. */
    FieldClass1504C0()
    {
        reinterpret_cast<FieldVec4B&>(unkb0) = FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
        unk30 = 0;
        unkc4_1 = 0;
        unkc4_3 = 0;
        unkc4_4 = 0;
        unkc4_2 = 0;
        unkc4_5 = 0;
    }

    /** @brief Detach and delete every object in the list at offset 0x38, then destroy the object. */
    virtual ~FieldClass1504C0();

    /** @brief Detach the object and queue it on the resident object queue. */
    virtual void func_001DD7B0();

    /** @brief Advance the counter at offset 0xC0, then call func_001EA730 when the pointer at offset 0x30 and flag bit 1 at offset 0xC4 are set. */
    virtual void update();

    /**
     * @brief Create and attach shapes from successive records until the record's terminal flag is set.
     * @param owner Shape owner.
     * @param record First shape record.
     */
    void func_001EAE60(FieldShapeOwner18* owner, FieldShapeRecord20* record);

    /**
     * @brief Create and attach shapes from the owner's indexed record array.
     * @param owner Shape owner containing the record index.
     * @param data Shape state and record arrays.
     */
    void func_001EAF60(FieldShapeOwner18* owner, FieldShapeData10* data);

    /**
     * @brief Create shapes for an owner array and its nested child arrays.
     * @param owner First owner descriptor.
     * @param data Shape records and state entries.
     */
    void func_001EB070(FieldShapeOwner18* owner, FieldShapeData10* data);

    /**
     * @brief Bind shape data, create the owner's indexed shapes and process its children.
     * @param owner Owner descriptor.
     * @param data Shape records and state entries.
     */
    void func_001EB2F0(FieldShapeOwner18* owner, FieldShapeData10* data);

    /**
     * @brief Allocate a shape, append it to the list and bind its owner's state and record.
     * @param owner Shape owner and state index.
     * @param record Shape record to bind.
     */
    void append_shape(FieldShapeOwner18* owner, FieldShapeRecord20* record)
    {
        FieldClass150330* shape = new(0) FieldClass150330;
        unk38.append_node(shape, LibUpdateList::DEFAULT_NODE_KIND);
        shape->unk34 = &unk34->unk08[owner->unk0c].unk04;
        shape->func_001EA2E0(owner, record, 0x8040FF40, unkc4_5);
    }

    /** @brief Update the object; update calls it after advancing the counter when the gating flags are set. */
    void func_001EA730();

    /**
     * @brief When the pointer at offset 0x30 and flag bit 1 at offset 0xC4 are set, set the packet's byte at
     * offset 0x15 and wrap func_001EAA10's output in GS register writes.
     * @param packet Packet to append to.
     */
    virtual void func_001EAC90(ResidentPacket* packet);

    /**
     * @brief Append the object's own GS data to a packet.
     * @param packet Packet to append to.
     */
    void func_001EAA10(ResidentPacket* packet);

    u8 unk14[0x1C];
    FieldShapeOwner18* unk30;
    FieldShapeData10* unk34;
    LibUpdateList unk38;
    FieldVec4A unkb0;
    s32 unkc0;
    u8 unkc4_0 : 1;
    u8 unkc4_1 : 1;
    u8 unkc4_2 : 1;
    u8 unkc4_3 : 1;
    u8 unkc4_4 : 1;
    u8 unkc4_5 : 1;
    u8 unkc4_6_7 : 2;
};
#endif

/**
 * @brief Read which of some buttons were just pressed.
 * @param mask Buttons to read.
 * @return The pressed buttons in the mask.
 */
static inline u32 pressed_buttons(u32 mask)
{
    return reinterpret_cast<FieldInputState*>(g_field_context_ref->context->input)->button_masks[4] & mask;
}

/** @brief Cull eligible shapes against the reference sphere and update visible vertices. */

/**
 * @brief Test the owner array's terminal flag.
 * @param owner Current owner record.
 * @return Whether the record terminates its array.
 */
static inline bool field_owner_is_last(const FieldShapeOwner18* owner)
{
    if (owner->unk0a & 0x20)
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
