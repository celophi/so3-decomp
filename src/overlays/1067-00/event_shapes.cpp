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
    /**
     * @brief Create a conditional rectangular shape and append it to the script shape list.
     * @return Always one.
     */
    s32 func_001EF760();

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

void release_shape(void* object)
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
static inline bool field_inside_geometry(FieldRectShapeBase* object, const FieldVec4B* input, float tolerance)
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
bool test_rect_bounds(FieldMaskedRectShape* object, const FieldVec4B* input, u32 mask, float direction, float tolerance)
{
    if (test_angular_interval(&object->unk90, mask, input, &object->unk20, direction))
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
static inline void field_initialize_shape(FieldEventShape* object, void* owner, FieldVec4A position, float height, u32 word38, u32 word34, u8 kind)
{
    object->unk18 = owner;
    object->unk20 = position;
    object->unk30 = height;
    object->unk1c = kind;
    object->unk38 = word38;
    object->unk34 = word34;
}

FieldMaskedRectShape::FieldMaskedRectShape(void* owner, FieldVec4A position, FieldVec4A dimensions, FieldVec4A angles, u32 word38, u32 word34, u32 mask,
                                           u8 flags)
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
static inline bool field_shape_accepts_kind(FieldScriptRectShape* object, u8 kind)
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
 * @param input Position and radius to test.
 * @param kind Flag selector.
 * @param tolerance Vertical overlap allowance.
 * @return Whether the flag and geometry tests succeed.
 */
bool FieldScriptRectShape::test_rect_shape(const FieldVec4B* input, u8 kind, float tolerance)
{
    if (field_shape_accepts_kind(this, kind))
    {
        return field_inside_geometry(this, input, tolerance);
    }

    return false;
}

/** @brief Initialize the rectangular shape and its optional script condition. */
FieldScriptRectShape::FieldScriptRectShape(void* owner, FieldVec4A position, FieldVec4A dimensions, u8 flags, u32 word38, u32 word34)
{
    u8 mode = flags;
    field_initialize_shape(this, owner, position, dimensions.z, word38, word34, 2);
    unkb4_0 = 0;
    unk91 = 0;

    if (mode & 0x10)
    {
        mode = (mode & ~0xC) | 3;
        u32 packed;
        find_script_coordinates(g_field_context_ref->context->script, word34, &unka0.x, &unkb0, &packed);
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
FieldMaskedCylinderShape::FieldMaskedCylinderShape(void* owner, FieldVec4A position, FieldVec4A dimensions, u32 word38, u32 word34, u32 mask, u8 flags)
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
static inline bool field_shape_accepts_kind(FieldScriptCylinderShape* object, u8 kind)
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
static inline bool field_inside_cylinder(FieldCylinderShapeBase* object, const FieldVec4B* input, float tolerance)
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
 * @param input Position and radius to test.
 * @param kind Flag selector; values above two are unrestricted.
 * @param tolerance Vertical overlap allowance.
 * @return Whether the flag and geometry tests succeed.
 */
bool FieldScriptCylinderShape::test_cylinder_shape(const FieldVec4B* input, u8 kind, float tolerance)
{
    if (field_shape_accepts_kind(this, kind))
    {
        return field_inside_cylinder(this, input, tolerance);
    }

    return false;
}

/** @brief Initialize the cylinder and its optional script condition. */
FieldScriptCylinderShape::FieldScriptCylinderShape(void* owner, FieldVec4A position, FieldVec4A dimensions, u8 flags, u32 word38, u32 word34)
{
    u8 mode = flags;
    field_initialize_shape(this, owner, position, dimensions.y, word38, word34, 0);
    unk74_0 = 0;
    unk51 = 0;

    if (mode & 0x10)
    {
        mode = (mode & ~0xC) | 3;
        u32 packed;
        find_script_coordinates(g_field_context_ref->context->script, word34, &unk60.x, &unk70, &packed);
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
s32 test_angular_interval(FieldCondition16* condition, u32 mask, const FieldVec4B* position, const FieldVec4B* center,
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
            bits = g_field_context_ref->settings_record->action_button;
            break;
        case 2:
            bits = g_field_context_ref->settings_record->walk_button;
            break;
        case 3:
            bits = g_field_context_ref->settings_record->menu_button;
            break;
        case 4:
            bits = g_field_context_ref->settings_record->cancel_button;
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
static inline bool field_inside_conditional_cylinder(FieldMaskedCylinderShape* object, const FieldVec4B* input, u32 mask, float heading, float tolerance)
{
    if (test_angular_interval(&object->unk50, mask, input, &object->unk20, heading))
    {
        return field_inside_cylinder(object, input, tolerance);
    }

    return false;
}

/**
 * @brief Clear the actor vector at offset 0x1C0.
 * @param actor Actor to clear.
 */
static inline void field_clear_actor_vector(FieldActor* actor)
{
    const FieldVec4A& zero = FieldVec4A(0, 0, 0, 0);
    actor->velocity = zero;
}

/** @brief Test whether traversal has returned to the circular list sentinel. */
/** @brief Test whether traversal has reached the circular list sentinel. */
static inline bool field_at_sentinel(FieldListLinks* head, FieldListLinks* node)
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
 * @param actor Actor supplying position, radius, height and direction.
 * @param mask Selected shape condition bits.
 * @return One when an uncached shape is accepted, otherwise zero.
 */
s32 FieldListLinks::test_conditional_shapes(FieldActor* actor, u32 mask)
{
    FieldListLinks* current = this;

    for (;;)
    {
        current = current->next;

        if (field_at_sentinel(this, current))
        {
            break;
        }

        FieldEventShape* shape = static_cast<FieldEventShape*>(current);

        if (!(shape->unk1c & 1))
        {
            continue;
        }

        FieldVec4B input(actor->position);
        input.w = actor->radius;
        float tolerance = actor->height;
        float heading = actor->get_heading();
        bool hit;
        bool moves;
        FieldVec4B* position;
        void* receiver = shape;

        if (shape->unk1c & 2)
        {
            FieldMaskedRectShape* rectangle = static_cast<FieldMaskedRectShape*>(receiver);
            hit = test_rect_bounds(rectangle, &input, mask, heading, tolerance);
            moves = field_condition_moves(&rectangle->unk90);
            position = &rectangle->unk20;
        }
        else
        {
            FieldMaskedCylinderShape* cylinder = static_cast<FieldMaskedCylinderShape*>(receiver);
            hit = field_inside_conditional_cylinder(cylinder, &input, mask, heading, tolerance);
            moves = field_condition_moves(&cylinder->unk50);
            position = &cylinder->unk20;
        }

        if (!hit)
        {
            continue;
        }

        if (!static_cast<FieldCharacterActor*>(actor)->record_overlapping_shape(shape))
        {
            continue;
        }

        u32 packet;

        if ((shape->unk38 & 0xFF) == 2)
        {
            packet = (actor->object_id << 16) | 0x202;
        }
        else
        {
            packet = (shape->unk38 << 8) | 2;
        }

        FieldScript* context = reinterpret_cast<FieldScript*>(g_field_context_ref->context->script);
        context->select_packet(shape->unk34, packet);

        if (moves)
        {
            input = field_difference(*position, actor->position);
            input.y = 0;
            input.w = 0;
            actor->apply_scaled_vector(&input, 0.25f);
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
bool test_script_shapes(LibUpdateList* list, FieldActor* actor, u8 kind)
{
    FieldEventShape* current = reinterpret_cast<FieldEventShape*>(list);
    bool result = false;

    while (true)
    {
        current = static_cast<FieldEventShape*>(current->next);

        if (reinterpret_cast<FieldEventShape*>(list) == current)
        {
            break;
        }

        if (current->unk1c & 1)
        {
            continue;
        }

        FieldVec4B input(actor->position);
        input.w = actor->radius;
        float tolerance = actor->height;
        void* receiver = current;
        bool inside;

        if (current->unk1c & 2)
        {
            FieldScriptRectShape* rectangle = static_cast<FieldScriptRectShape*>(receiver);

            if ((rectangle->unk90 & 0xE) == 2 && g_field_context_ref->context->script->event_active)
            {
                continue;
            }

            inside = rectangle->test_rect_shape(&input, kind, tolerance);
        }
        else
        {
            FieldScriptCylinderShape* cylinder = static_cast<FieldScriptCylinderShape*>(receiver);

            if ((cylinder->unk50 & 0xE) == 2 && g_field_context_ref->context->script->event_active)
            {
                continue;
            }

            inside = cylinder->test_cylinder_shape(&input, kind, tolerance);
        }

        if (inside && static_cast<FieldCharacterActor*>(actor)->record_overlapping_shape(current))
        {
            reinterpret_cast<FieldScript*>(g_field_context_ref->context->script)->select_packet(
                current->unk34,
                (current->unk38 & 0xFF) == 2 ? (actor->object_id << 16) | 0x201 : (current->unk38 << 8) | 1);
            result = true;
        }
    }

    return result;
}

/** @brief Delete the listed shapes and destroy the inherited list. */
FieldEventShapeList::~FieldEventShapeList()
{
    release_nodes();
}

/** @brief Remove and queue shapes associated with the script's current owner word. */
s32 func_001EF6C0(FieldScriptCursorU32* cursor)
{
    LibUpdateList* list;
    void* owner = (void*)*cursor->current;
    list = (LibUpdateList*)g_field_context_ref->context->event_shapes;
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

        if (owner == ((FieldEventShape*)node)->unk18)
        {
            list->remove_node(node);
            resident_enqueue_object(g_resident_release_queues, node);
        }
    }

    return 1;
}

/**
 * @brief Create a conditional rectangular shape and append it to the script shape list.
 * @return Always one.
 */
s32 FieldScriptCursorU32::func_001EF760()
{
    void* owner = (void*)*current++;
    u32 word34;
    u32 mask;
    u32 word38;
    u8 flags;
    FieldVec4A position;
    position.x = (float)(s32)*current++;
    position.y = (float)(s32)*current++;
    position.z = (float)(s32)*current++;
    position.w = 1.0f;
    FieldVec4A dimensions;
    dimensions.x = (float)(s32)*current++;
    dimensions.y = (float)(s32)*current++;
    dimensions.z = (float)(s32)*current++;
    dimensions.w = (6.2831855f * (float)*current++) / 360.0f;
    FieldVec4A angles;
    angles.x = (6.2831855f * (float)*current++) / 360.0f;
    angles.y = (6.2831855f * (float)*current++) / 360.0f;
    mask = *current & 0xFFFFFF;
    flags = *current++ >> 24;
    word38 = *current++;
    word34 = *current;
    FieldMaskedRectShape* shape = new FieldMaskedRectShape(owner, position, dimensions, angles, word38, word34, mask, flags);
    LibUpdateList* list = (LibUpdateList*)g_field_context_ref->context->event_shapes;
    list->append_node(shape, -1);
    return 1;
}

/**
 * @brief Create a rectangular script shape and append it to the shape list.
 * @param cursor Operand cursor supplying the owner, coordinates, dimensions and condition.
 * @return Always one.
 */
s32 create_rect_script_shape(FieldScriptCursorU32* cursor)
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
    FieldScriptRectShape* shape = new FieldScriptRectShape(owner, position, dimensions, flags, word38, word34);
    LibUpdateList* list = (LibUpdateList*)g_field_context_ref->context->event_shapes;
    list->append_node(shape, -1);
    return 1;
}

/**
 * @brief Create a conditional cylindrical shape and append it to the script shape list.
 * @param cursor Operand cursor supplying owner, coordinates, dimensions and condition.
 * @return Always one.
 */
s32 create_conditional_cylinder_shape(FieldScriptCursorU32* cursor)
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
    FieldMaskedCylinderShape* shape = new FieldMaskedCylinderShape(owner, position, dimensions, word38, word34, mask, flags);
    LibUpdateList* list = (LibUpdateList*)g_field_context_ref->context->event_shapes;
    list->append_node(shape, -1);
    return 1;
}

/**
 * @brief Create a cylindrical script shape and append it to the shape list.
 * @param cursor Operand cursor supplying the owner, coordinates, dimensions and condition.
 * @return Always one.
 */
s32 create_cylinder_script_shape(FieldScriptCursorU32* cursor)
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
    FieldScriptCylinderShape* shape = new FieldScriptCylinderShape(owner, position, dimensions, flags, word38, word34);
    LibUpdateList* list = (LibUpdateList*)g_field_context_ref->context->event_shapes;
    list->append_node(shape, -1);
    return 1;
}

/** @brief Destroy the cylinder and detach its inherited node. */
FieldScriptCylinderShape::~FieldScriptCylinderShape()
{
}

/** @brief Destroy the cylinder and its inherited state. */
FieldMaskedCylinderShape::~FieldMaskedCylinderShape()
{
}

/** @brief Destroy the script-conditioned shape and detach it from its owner. */
FieldScriptRectShape::~FieldScriptRectShape()
{
}

/** @brief Destroy the conditional shape and its inherited state. */
FieldMaskedRectShape::~FieldMaskedRectShape()
{
}
