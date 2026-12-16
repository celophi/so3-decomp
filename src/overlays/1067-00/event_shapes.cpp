#include "include_asm.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/heap_probe.h"
#include "main/resident_data.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "angle.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/event_shapes.h"

struct FieldScriptCursorU32
{
    u8 unk00[0x14];
    float unk14;
    u8 unk18[0x408];
    u32 unk420;
    u8 unk424[0x124];
    u32* current;
};

s32 func_001EE260(void* object)
{
    return 3;
}

void func_001EE270(void* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

/** @brief Subtract position components while preserving the left vector's fourth component. */
static inline FieldVec4A field_difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4A value;
    *(unsigned __int128*)&value = *(const unsigned __int128*)&left;
    value.x -= right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

/** @brief Subtract the position components of vectors with different value representations. */
static inline FieldVec4A field_difference(const FieldVec4B& left, const FieldVec4A& right)
{
    FieldVec4A value;
    *(unsigned __int128*)&value = *(const unsigned __int128*)&left;
    float x = value.x;
    value.x = x - right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

/** @brief Return the xyz length computed by the shared VU helper. */
/** @brief Test vertical overlap and the expanded bounds of a transformed rectangle. */
static inline bool field_inside_geometry(FieldClass150510* object, const FieldVec4B* input, float tolerance)
{
    float center_y = object->unk20.y;
    float y = input->y;

    if (center_y < y - tolerance || center_y - object->unk30 > y)
    {
        return false;
    }

    FieldVec4B transformed;
    transformed = field_difference(*input, object->unk20);
    transformed.w = 1.0f;
    func_00433730(&object->unk50, &transformed, &transformed);
    float diameter = 2.0f * input->w;
    float bound_x = (object->unk40 + diameter) / 2.0f;
    float bound_z = (object->unk44 + diameter) / 2.0f;
    float z;

    if (transformed.x < -bound_x || !(transformed.x < bound_x) ||
        (z = transformed.z) < -bound_z || !(z < bound_z))
    {
        return false;
    }
    else
    {
        return true;
    }
}

/**
 * @brief Test the shape condition and its expanded rectangular bounds.
 * @param object Conditional rectangular shape.
 * @param input Position and radius to test.
 * @param mask Selected condition bits.
 * @param direction Direction used by the angle condition.
 * @param tolerance Vertical overlap allowance.
 * @return Whether the condition and geometry tests succeed.
 */
extern "C" bool func_001EE2A0(FieldClass150590* object, const FieldVec4B* input, u32 mask, float direction, float tolerance)
{
    if (func_001EEDB0(&object->unk90, mask, input, &object->unk20, direction))
    {
        return field_inside_geometry(object, input, tolerance);
    }

    return false;
}

/**
 * @brief Initialize the fields shared by the shape families.
 * @param object Shape to initialize.
 * @param owner Associated owner.
 * @param position Shape position.
 * @param height Vertical extent.
 * @param word38 Word stored at offset 0x38.
 * @param word34 Word stored at offset 0x34.
 * @param kind Shape family mask.
 */
static inline void field_initialize_shape(FieldClass1505B0* object, void* owner, FieldVec4A position, float height, u32 word38, u32 word34, u8 kind)
{
    object->unk18 = owner;
    object->unk20 = position;
    object->unk30 = height;
    object->unk1c = kind;
    object->unk38 = word38;
    object->unk34 = word34;
}

FieldClass150590::FieldClass150590(void* owner, FieldVec4A position, FieldVec4A dimensions, FieldVec4A angles, u32 word38, u32 word34, u32 mask, u8 flags)
{
    field_initialize_shape(this, owner, position, dimensions.z, word38, word34, 3);
    unk40 = dimensions.x;
    unk44 = dimensions.y;
    unk48 = dimensions.w;
    unk90.unk04 = angles.x;
    unk90.unk08 = angles.y;
    unk90.unk00 = mask;
    unk90.unk0c = flags;
    float cosine = lib_cosine(0.5f * unk48);
    FieldVec4B quaternion(0.0f, -lib_sine(0.5f * unk48), 0.0f, cosine);
    lib_normalize_quaternion(&quaternion);
    unk50 = func_004CE930(quaternion);
}

/**
 * @brief Test the flag selected by a shape evaluation kind.
 * @param object Rectangular shape supplying the flags.
 * @param kind Flag selector; values above two are unrestricted.
 * @return Whether the selected flag allows the evaluation.
 */
static inline bool field_shape_accepts_kind(FieldClass150570* object, u8 kind)
{
    switch (kind)
    {
    case 0:
        if (!(object->unk90 & 2))
        {
            return false;
        }

        break;
    case 1:
        if (!(object->unk90 & 4))
        {
            return false;
        }

        break;
    case 2:
        if (!(object->unk90 & 8))
        {
            return false;
        }

        break;
    }

    return true;
}

/**
 * @brief Test the selected shape flag and its expanded rectangular bounds.
 * @param object Rectangular shape.
 * @param input Position and radius to test.
 * @param kind Flag selector.
 * @param tolerance Vertical overlap allowance.
 * @return Whether the flag and geometry tests succeed.
 */
extern "C" bool func_001EE630(FieldClass150570* object, const FieldVec4B* input, u8 kind, float tolerance)
{
    if (field_shape_accepts_kind(object, kind))
    {
        return field_inside_geometry(object, input, tolerance);
    }

    return false;
}

/** @brief Initialize the rectangular shape and its optional script condition. */
FieldClass150570::FieldClass150570(void* owner, FieldVec4A position, FieldVec4A dimensions, u8 flags, u32 word38, u32 word34)
{
    u8 mode = flags;
    field_initialize_shape(this, owner, position, dimensions.z, word38, word34, 2);
    unkb4_0 = 0;
    unk91 = 0;

    if (mode & 0x10)
    {
        mode = (mode & ~0xC) | 3;
        u32 packed;
        func_0020EF90(g_field_context_ref->context->unk38, word34, &unka0.x, &unkb0, &packed);
        unk91 = packed;
        unkb4_0 = (packed & 0xFF000000) != 0;
    }

    unk90 = mode;
    unk40 = dimensions.x;
    unk44 = dimensions.y;
    unk48 = dimensions.w;
    float cosine = lib_cosine(0.5f * unk48);
    FieldVec4B quaternion(0.0f, -lib_sine(0.5f * unk48), 0.0f, cosine);
    lib_normalize_quaternion(&quaternion);
    unk50 = func_004CE930(quaternion);
}

/** @brief Initialize the cylindrical shape and its angular condition. */
FieldClass150550::FieldClass150550(void* owner, FieldVec4A position, FieldVec4A dimensions, u32 word38, u32 word34, u32 mask, u8 flags)
{
    field_initialize_shape(this, owner, position, dimensions.y, word38, word34, 1);
    unk40 = dimensions.x;
    unk50.unk00 = mask;
    unk50.unk0c = flags;
    unk50.unk04 = dimensions.z;
    unk50.unk08 = dimensions.w;
}

/**
 * @brief Test the flag selected by a shape evaluation kind.
 * @param object Cylindrical shape supplying the flags.
 * @param kind Flag selector; values above two are unrestricted.
 * @return Whether the selected flag allows the evaluation.
 */
static inline bool field_shape_accepts_kind(FieldClass150530* object, u8 kind)
{
    switch (kind)
    {
    case 0:
        if (!(object->unk50 & 2))
        {
            return false;
        }

        break;
    case 1:
        if (!(object->unk50 & 4))
        {
            return false;
        }

        break;
    case 2:
        if (!(object->unk50 & 8))
        {
            return false;
        }

        break;
    }

    return true;
}

/** @brief Test vertical overlap and the radius bound against full xyz distance. */
static inline bool field_inside_cylinder(FieldClass1505D0* object, const FieldVec4B* input, float tolerance)
{
    float center_y = object->unk20.y;
    float y = input->y;

    if (center_y < y - tolerance || center_y - object->unk30 > y)
    {
        return false;
    }

    FieldVec4B difference;
    difference = field_difference(object->unk20, *input);

    if (field_length_xyz(difference) < object->unk40 + input->w)
    {
        return true;
    }
    else
    {
        return false;
    }
}

/**
 * @brief Test the selected shape flag, vertical overlap and xyz radius bound.
 * @param object Cylindrical shape.
 * @param input Position and radius to test.
 * @param kind Flag selector; values above two are unrestricted.
 * @param tolerance Vertical overlap allowance.
 * @return Whether the flag and geometry tests succeed.
 */
extern "C" bool func_001EEAE0(FieldClass150530* object, const FieldVec4B* input, u8 kind, float tolerance)
{
    if (field_shape_accepts_kind(object, kind))
    {
        return field_inside_cylinder(object, input, tolerance);
    }

    return false;
}

/** @brief Initialize the cylinder and its optional script condition. */
FieldClass150530::FieldClass150530(void* owner, FieldVec4A position, FieldVec4A dimensions, u8 flags, u32 word38, u32 word34)
{
    u8 mode = flags;
    field_initialize_shape(this, owner, position, dimensions.y, word38, word34, 0);
    unk74_0 = 0;
    unk51 = 0;

    if (mode & 0x10)
    {
        mode = (mode & ~0xC) | 3;
        u32 packed;
        func_0020EF90(g_field_context_ref->context->unk38, word34, &unk60.x, &unk70, &packed);
        unk51 = packed;
        unk74_0 = (packed & 0xFF000000) != 0;
    }

    unk50 = mode;
    unk40 = dimensions.x;
}

/**
 * @brief Test a shape condition's mask selector and its angle range.
 * @param condition Mask selector and angle range.
 * @param mask Selected condition bits.
 * @param position Position used by relative angle conditions.
 * @param center Center used by relative angle conditions.
 * @param direction Direction in radians.
 * @return One when the condition succeeds, otherwise zero.
 */
extern "C" s32 func_001EEDB0(FieldCondition16* condition, u32 mask, const FieldVec4B* position, const FieldVec4B* center,
                             float direction)
{
    u32 bits;

    if ((condition->unk00 & 0xFFFF0000) == 0)
    {
        bits = condition->unk00 & 0xFFFF;
    }
    else
    {
        switch (condition->unk00 >> 16)
        {
        case 1:
            bits = g_field_context_ref->unk04->unk00;
            break;
        case 2:
            bits = g_field_context_ref->unk04->unk02;
            break;
        case 3:
            bits = g_field_context_ref->unk04->unk04;
            break;
        case 4:
            bits = g_field_context_ref->unk04->unk06;
            break;
        }
    }

    if (!(mask & bits))
    {
        return 0;
    }

    if (condition->unk0c & 2)
    {
        float start = direction - condition->unk08 / 2.0f;
        float angle = func_00142148(center->z - position->z, center->x - position->x) - HALF_PI;

        for (;;)
        {
            float delta = direction - angle;

            if (ee_abs(delta) <= PI)
            {
                break;
            }

            if (!(delta <= 0.0f))
            {
                angle += TWO_PI;
            }
            else
            {
                angle -= TWO_PI;
            }
        }

        if (start <= angle && !(start + condition->unk08 <= angle))
        {
            return 1;
        }
    }
    else
    {
        float delta = direction - condition->unk04;

        if (ee_abs(delta) > PI)
        {
            if (delta < 0.0f)
            {
                direction += TWO_PI;
            }
            else
            {
                direction -= TWO_PI;
            }
        }

        float half = condition->unk08 / 2.0f;
        float center = condition->unk04;

        if (center - half <= direction && !(center + half <= direction))
        {
            return 1;
        }
    }

    return 0;
}

/** @brief Test a cylinder condition and its expanded radius bound. */
static inline bool field_inside_conditional_cylinder(FieldClass150550* object, const FieldVec4B* input, u32 mask, float heading, float tolerance)
{
    if (func_001EEDB0(&object->unk50, mask, input, &object->unk20, heading))
    {
        return field_inside_cylinder(object, input, tolerance);
    }

    return false;
}

/**
 * @brief Clear the actor vector at offset 0x1C0.
 * @param actor Actor to clear.
 */
static inline void field_clear_actor_vector(FieldClass152430* actor)
{
    const FieldVec4A& zero = FieldVec4A(0, 0, 0, 0);
    actor->unk1c0 = zero;
}

/** @brief Test whether traversal has returned to the circular list sentinel. */
/** @brief Test whether traversal has reached the circular list sentinel. */
static inline bool field_at_sentinel(FieldClass150060* head, FieldClass150060* node)
{
    if (head == node)
    {
        return true;
    }

    return false;
}

/** @brief Test the flag requesting the shape direction response. */
/** @brief Test the condition flag that enables the direction response. */
static inline bool field_condition_moves(const FieldCondition16* condition)
{
    if (condition->unk0c & 1)
    {
        return true;
    }

    return false;
}

/**
 * @brief Dispatch the first accepted conditional shape and apply its optional direction response.
 * @param head Circular shape-list sentinel.
 * @param actor Actor supplying position, radius, height and direction.
 * @param mask Selected shape condition bits.
 * @return One when an uncached shape is accepted, otherwise zero.
 */
extern "C" s32 func_001EF150(FieldClass150060* head, FieldClass152430* actor, u32 mask)
{
    FieldClass150060* current = head;

    for (;;)
    {
        current = current->unk08;

        if (field_at_sentinel(head, current))
        {
            break;
        }

        FieldClass1505B0* shape = static_cast<FieldClass1505B0*>(current);

        if (!(shape->unk1c & 1))
        {
            continue;
        }

        FieldVec4B input(actor->unk20);
        input.w = actor->unkA0;
        float tolerance = actor->unkA4;
        float heading = func_002273B0(actor);
        bool hit;
        bool moves;
        FieldVec4B* position;
        void* receiver = shape;

        if (shape->unk1c & 2)
        {
            FieldClass150590* rectangle = static_cast<FieldClass150590*>(receiver);
            hit = func_001EE2A0(rectangle, &input, mask, heading, tolerance);
            moves = field_condition_moves(&rectangle->unk90);
            position = &rectangle->unk20;
        }
        else
        {
            FieldClass150550* cylinder = static_cast<FieldClass150550*>(receiver);
            hit = field_inside_conditional_cylinder(cylinder, &input, mask, heading, tolerance);
            moves = field_condition_moves(&cylinder->unk50);
            position = &cylinder->unk20;
        }

        if (!hit)
        {
            continue;
        }

        if (!func_00237420(static_cast<FieldClass152F00*>(actor), shape))
        {
            continue;
        }

        u32 packet;

        if ((shape->unk38 & 0xFF) == 2)
        {
            packet = (actor->unk70 << 16) | 0x202;
        }
        else
        {
            packet = (shape->unk38 << 8) | 2;
        }

        FieldClass151D40* context = reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38);
        context->func_0021DC60(shape->unk34, packet);

        if (moves)
        {
            input = field_difference(*position, actor->unk20);
            input.y = 0;
            input.w = 0;
            func_00227740(actor, &input, 0.25f);
            field_clear_actor_vector(actor);
        }

        return 1;
    }

    return 0;
}

/**
 * @brief Test the listed script shapes and dispatch commands for newly overlapping entries.
 * @param list Circular shape list.
 * @param actor Actor whose position, radius and height supply the query.
 * @param kind Shape flag selector.
 * @return Whether a new overlapping entry dispatched a command.
 */
extern "C" bool func_001EF4A0(LibUpdateList* list, FieldClass152430* actor, u8 kind)
{
    FieldClass1505B0* current = reinterpret_cast<FieldClass1505B0*>(list);
    bool result = false;

    while (true)
    {
        current = static_cast<FieldClass1505B0*>(current->unk08);

        if (reinterpret_cast<FieldClass1505B0*>(list) == current)
        {
            break;
        }

        if (current->unk1c & 1)
        {
            continue;
        }

        FieldVec4B input(actor->unk20);
        input.w = actor->unkA0;
        float tolerance = actor->unkA4;
        void* receiver = current;
        bool inside;

        if (current->unk1c & 2)
        {
            FieldClass150570* rectangle = static_cast<FieldClass150570*>(receiver);

            if ((rectangle->unk90 & 0xE) == 2 && g_field_context_ref->context->unk38->unk4c8_0)
            {
                continue;
            }

            inside = func_001EE630(rectangle, &input, kind, tolerance);
        }
        else
        {
            FieldClass150530* cylinder = static_cast<FieldClass150530*>(receiver);

            if ((cylinder->unk50 & 0xE) == 2 && g_field_context_ref->context->unk38->unk4c8_0)
            {
                continue;
            }

            inside = func_001EEAE0(cylinder, &input, kind, tolerance);
        }

        if (inside && func_00237420(static_cast<FieldClass152F00*>(actor), current))
        {
            reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38)->func_0021DC60(
                current->unk34,
                (current->unk38 & 0xFF) == 2 ? (actor->unk70 << 16) | 0x201 : (current->unk38 << 8) | 1);
            result = true;
        }
    }

    return result;
}

/** @brief Delete the listed shapes and destroy the inherited list. */
FieldClass1505F0::~FieldClass1505F0()
{
    func_001DD730();
}

/** @brief Remove and queue shapes associated with the script's current owner word. */
extern "C" s32 func_001EF6C0(FieldScriptCursorU32* cursor)
{
    LibUpdateList* list;
    void* owner = (void*)*cursor->current;
    list = (LibUpdateList*)g_field_context_ref->context->unk3c;
    LibListNode* node;
    LibListNode* next = ((LibListNode*)list)->next;

    for (;;)
    {
        node = next;

        if (!next || (LibListNode*)list == next)
        {
            break;
        }

        next = next->next;

        if (owner == ((FieldClass1505B0*)node)->unk18)
        {
            list->remove_node(node);
            resident_enqueue_object(g_resident_release_queues, node);
        }
    }

    return 1;
}

/**
 * @brief Create a conditional rectangular shape and append it to the script shape list.
 * @param cursor Operand cursor supplying owner, coordinates, dimensions, angles and condition.
 * @return Always one.
 */
extern "C" s32 func_001EF760(FieldScriptCursorU32* cursor)
{
    void* owner = (void*)*cursor->current++;
    u32 word34;
    u32 mask;
    u32 word38;
    u8 flags;
    FieldVec4A position;
    position.x = (float)(s32)*cursor->current++;
    position.y = (float)(s32)*cursor->current++;
    position.z = (float)(s32)*cursor->current++;
    position.w = 1.0f;
    FieldVec4A dimensions;
    dimensions.x = (float)(s32)*cursor->current++;
    dimensions.y = (float)(s32)*cursor->current++;
    dimensions.z = (float)(s32)*cursor->current++;
    dimensions.w = (6.2831855f * (float)*cursor->current++) / 360.0f;
    FieldVec4A angles;
    angles.x = (6.2831855f * (float)*cursor->current++) / 360.0f;
    angles.y = (6.2831855f * (float)*cursor->current++) / 360.0f;
    mask = *cursor->current & 0xFFFFFF;
    flags = *cursor->current++ >> 24;
    word38 = *cursor->current++;
    word34 = *cursor->current;
    FieldClass150590* shape = new FieldClass150590(owner, position, dimensions, angles, word38, word34, mask, flags);
    LibUpdateList* list = (LibUpdateList*)g_field_context_ref->context->unk3c;
    list->append_node(shape, -1);
    return 1;
}

/**
 * @brief Create a rectangular script shape and append it to the shape list.
 * @param cursor Operand cursor supplying the owner, coordinates, dimensions and condition.
 * @return Always one.
 */
extern "C" s32 func_001EFA20(FieldScriptCursorU32* cursor)
{
    void* owner = (void*)*cursor->current++;
    FieldVec4A position;
    position.x = (float)(s32)*cursor->current++;
    position.y = (float)(s32)*cursor->current++;
    position.z = (float)(s32)*cursor->current++;
    position.w = 1.0f;
    FieldVec4A dimensions;
    dimensions.x = (float)*cursor->current++;
    dimensions.y = (float)*cursor->current++;
    dimensions.z = (float)*cursor->current++;
    dimensions.w = (3.1415927f * (2.0f * (float)*cursor->current++)) / 360.0f;
    u8 flags = *(u8*)cursor->current++;
    u32 word34;
    u32 word38 = *cursor->current++;
    word34 = *cursor->current;
    FieldClass150570* shape = new FieldClass150570(owner, position, dimensions, flags, word38, word34);
    LibUpdateList* list = (LibUpdateList*)g_field_context_ref->context->unk3c;
    list->append_node(shape, -1);
    return 1;
}

/**
 * @brief Create a conditional cylindrical shape and append it to the script shape list.
 * @param cursor Operand cursor supplying owner, coordinates, dimensions and condition.
 * @return Always one.
 */
extern "C" s32 func_001EFC80(FieldScriptCursorU32* cursor)
{
    void* owner = (void*)*cursor->current++;
    u32 word34;
    u32 mask;
    u32 word38;
    u8 flags;
    FieldVec4A position;
    position.x = (float)(s32)*cursor->current++;
    position.y = (float)(s32)*cursor->current++;
    position.z = (float)(s32)*cursor->current++;
    position.w = 1.0f;
    FieldVec4A dimensions;
    dimensions.x = (float)(s32)*cursor->current++;
    dimensions.y = (float)(s32)*cursor->current++;
    dimensions.z = (6.2831855f * (float)*cursor->current++) / 360.0f;
    dimensions.w = (6.2831855f * (float)*cursor->current++) / 360.0f;
    mask = *cursor->current & 0xFFFFFF;
    flags = *cursor->current++ >> 24;
    word38 = *cursor->current++;
    word34 = *cursor->current;
    FieldClass150550* shape = new FieldClass150550(owner, position, dimensions, word38, word34, mask, flags);
    LibUpdateList* list = (LibUpdateList*)g_field_context_ref->context->unk3c;
    list->append_node(shape, -1);
    return 1;
}

/**
 * @brief Create a cylindrical script shape and append it to the shape list.
 * @param cursor Operand cursor supplying the owner, coordinates, dimensions and condition.
 * @return Always one.
 */
extern "C" s32 func_001EFEC0(FieldScriptCursorU32* cursor)
{
    void* owner = (void*)*cursor->current++;
    FieldVec4A position;
    position.x = (float)(s32)*cursor->current++;
    position.y = (float)(s32)*cursor->current++;
    position.z = (float)(s32)*cursor->current++;
    position.w = 1.0f;
    FieldVec4A dimensions;
    dimensions.x = (float)(s32)*cursor->current++;
    dimensions.y = (float)(s32)*cursor->current++;
    u8 flags = *(u8*)cursor->current++;
    u32 word34;
    u32 word38 = *cursor->current++;
    word34 = *cursor->current;
    FieldClass150530* shape = new FieldClass150530(owner, position, dimensions, flags, word38, word34);
    LibUpdateList* list = (LibUpdateList*)g_field_context_ref->context->unk3c;
    list->append_node(shape, -1);
    return 1;
}

/** @brief Destroy the cylinder and detach its inherited node. */
FieldClass150530::~FieldClass150530()
{
}

/** @brief Destroy the cylinder and its inherited state. */
FieldClass150550::~FieldClass150550()
{
}

/** @brief Destroy the script-conditioned shape and detach it from its owner. */
FieldClass150570::~FieldClass150570()
{
}

/** @brief Destroy the conditional shape and its inherited state. */
FieldClass150590::~FieldClass150590()
{
}
