#include "include_asm.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/heap_probe.h"
#include "main/resident_data.h"
#include "overlays/lib/save_data.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "angle.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/event_shapes.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/target_shapes.h"

/**
 * @brief Report this prompt's default list kind.
 * @return Always 3.
 */
s32 FieldActionPrompt::get_default_list_kind()
{
    return 3;
}

/**
 * @brief Detach the shape and queue it for release.
 */
void FieldEventShape::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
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

/** @brief Test vertical overlap and the expanded bounds of a transformed rectangle. */
static inline bool field_inside_geometry(FieldRectShapeBase* object, const FieldVec4B* input, float tolerance)
{
    float center_y = object->centre.y;
    float y = input->y;

    if (center_y < y - tolerance || center_y - object->height > y)
    {
        return false;
    }

    FieldVec4B transformed;
    transformed = field_difference(*input, object->centre);
    transformed.w = 1.0f;
    lib_transform_vector(&object->frame_matrix, &transformed, &transformed);
    float diameter = 2.0f * input->w;
    float bound_x = (object->width + diameter) / 2.0f;
    float bound_z = (object->depth + diameter) / 2.0f;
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
 * @param mask Buttons pressed.
 * @param direction Direction used by the angle condition.
 * @param tolerance Vertical overlap allowance.
 * @return Whether the condition and geometry tests succeed.
 */
bool test_rect_bounds(FieldMaskedRectShape* object, const FieldVec4B* input, u32 mask, float direction, float tolerance)
{
    if (test_angular_interval(&object->condition, mask, input, &object->centre, direction))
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
 * @param arg Argument packed into the event the shape sends.
 * @param offset Script offset of the event.
 * @param kind Shape family mask.
 */
static inline void field_initialize_shape(FieldEventShape* object, void* owner, FieldVec4A position, float height, u32 arg, u32 offset, u8 kind)
{
    object->owner_key = owner;
    object->centre = position;
    object->height = height;
    object->shape_kind = kind;
    object->event_arg = arg;
    object->script_offset = offset;
}

FieldMaskedRectShape::FieldMaskedRectShape(void* owner, FieldVec4A position, FieldVec4A dimensions, FieldVec4A angles, u32 arg, u32 offset, u32 mask,
                                           u8 flags)
{
    field_initialize_shape(this, owner, position, dimensions.z, arg, offset, EVENT_SHAPE_RECT | EVENT_SHAPE_CONDITIONAL);
    width = dimensions.x;
    depth = dimensions.y;
    angle = dimensions.w;
    condition.facing = angles.x;
    condition.facing_range = angles.y;
    condition.buttons = mask;
    condition.flags = flags;
    float cosine = lib_cosine(0.5f * angle);
    FieldVec4B quaternion(0.0f, -lib_sine(0.5f * angle), 0.0f, cosine);
    lib_normalize_quaternion(&quaternion);
    frame_matrix = lib_quaternion_to_matrix(quaternion);
}

/**
 * @brief Test the flag selected by a shape evaluation kind.
 * @param object Rectangular shape supplying the flags.
 * @param kind Actor kind (0 player, 1 character, 2 enemy); other kinds are always accepted.
 * @return Whether the selected flag allows the evaluation.
 */
static inline bool field_shape_accepts_kind(FieldScriptRectShape* object, u8 kind)
{
    switch (kind)
    {
    case 0:
        if (!(object->triggers & EVENT_TRIGGER_PLAYER))
        {
            return false;
        }

        break;
    case 1:
        if (!(object->triggers & EVENT_TRIGGER_CHARACTER))
        {
            return false;
        }

        break;
    case 2:
        if (!(object->triggers & EVENT_TRIGGER_ENEMY))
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
 * @param kind Actor kind (0 player, 1 character, 2 enemy).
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
FieldScriptRectShape::FieldScriptRectShape(void* owner, FieldVec4A position, FieldVec4A dimensions, u8 flags, u32 arg, u32 offset)
{
    u8 mode = flags;
    field_initialize_shape(this, owner, position, dimensions.z, arg, offset, EVENT_SHAPE_RECT);
    skip_preload = 0;
    script_flags = 0;

    if (mode & EVENT_TRIGGER_SCRIPT_POSITION)
    {
        mode = (mode & ~(EVENT_TRIGGER_CHARACTER | EVENT_TRIGGER_ENEMY)) | EVENT_TRIGGER_ONCE | EVENT_TRIGGER_PLAYER;
        u32 packed;
        find_script_coordinates(g_field_context_ref->context->script, offset, &script_position.x, &destination_map, &packed);
        script_flags = packed;
        skip_preload = (packed & 0xFF000000) != 0;
    }

    triggers = mode;
    width = dimensions.x;
    depth = dimensions.y;
    angle = dimensions.w;
    float cosine = lib_cosine(0.5f * angle);
    FieldVec4B quaternion(0.0f, -lib_sine(0.5f * angle), 0.0f, cosine);
    lib_normalize_quaternion(&quaternion);
    frame_matrix = lib_quaternion_to_matrix(quaternion);
}

/** @brief Initialize the cylindrical shape and its angular condition. */
FieldMaskedCylinderShape::FieldMaskedCylinderShape(void* owner, FieldVec4A position, FieldVec4A dimensions, u32 arg, u32 offset, u32 mask, u8 flags)
{
    field_initialize_shape(this, owner, position, dimensions.y, arg, offset, EVENT_SHAPE_CONDITIONAL);
    radius = dimensions.x;
    condition.buttons = mask;
    condition.flags = flags;
    condition.facing = dimensions.z;
    condition.facing_range = dimensions.w;
}

/**
 * @brief Test the flag selected by a shape evaluation kind.
 * @param object Cylindrical shape supplying the flags.
 * @param kind Actor kind (0 player, 1 character, 2 enemy); other kinds are always accepted.
 * @return Whether the selected flag allows the evaluation.
 */
static inline bool field_shape_accepts_kind(FieldScriptCylinderShape* object, u8 kind)
{
    switch (kind)
    {
    case 0:
        if (!(object->triggers & EVENT_TRIGGER_PLAYER))
        {
            return false;
        }

        break;
    case 1:
        if (!(object->triggers & EVENT_TRIGGER_CHARACTER))
        {
            return false;
        }

        break;
    case 2:
        if (!(object->triggers & EVENT_TRIGGER_ENEMY))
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
    float center_y = object->centre.y;
    float y = input->y;

    if (center_y < y - tolerance || center_y - object->height > y)
    {
        return false;
    }

    FieldVec4B difference;
    difference = field_difference(object->centre, *input);

    if (field_length_xyz(difference) < object->radius + input->w)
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
 * @param kind Actor kind (0 player, 1 character, 2 enemy); other kinds are always accepted.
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
FieldScriptCylinderShape::FieldScriptCylinderShape(void* owner, FieldVec4A position, FieldVec4A dimensions, u8 flags, u32 arg, u32 offset)
{
    u8 mode = flags;
    field_initialize_shape(this, owner, position, dimensions.y, arg, offset, 0);
    skip_preload = 0;
    script_flags = 0;

    if (mode & EVENT_TRIGGER_SCRIPT_POSITION)
    {
        mode = (mode & ~(EVENT_TRIGGER_CHARACTER | EVENT_TRIGGER_ENEMY)) | EVENT_TRIGGER_ONCE | EVENT_TRIGGER_PLAYER;
        u32 packed;
        find_script_coordinates(g_field_context_ref->context->script, offset, &script_position.x, &destination_map, &packed);
        script_flags = packed;
        skip_preload = (packed & 0xFF000000) != 0;
    }

    triggers = mode;
    radius = dimensions.x;
}

/**
 * @brief Test a shape condition's buttons and facing range.
 *
 * The condition's low halfword holds button bits; a nonzero high halfword instead selects the configured action (1),
 * walk (2), menu (3) or cancel (4) button.
 * @param condition Buttons and facing range.
 * @param mask Buttons pressed.
 * @param position Position used by relative angle conditions.
 * @param center Center used by relative angle conditions.
 * @param direction Direction in radians.
 * @return One when the condition succeeds, otherwise zero.
 */
s32 test_angular_interval(FieldButtonCondition* condition, u32 mask, const FieldVec4B* position, const FieldVec4B* center,
                             float direction)
{
    u32 bits;

    if ((condition->buttons & 0xFFFF0000) == 0)
    {
        bits = condition->buttons & 0xFFFF;
    }
    else
    {
        switch (condition->buttons >> 16)
        {
        case 1:
            bits = g_field_context_ref->settings_record->confirm_buttons;
            break;
        case 2:
            bits = g_field_context_ref->settings_record->cancel_buttons;
            break;
        case 3:
            bits = g_field_context_ref->settings_record->alternate_buttons;
            break;
        case 4:
            bits = g_field_context_ref->settings_record->extra_buttons;
            break;
        }
    }

    if (!(mask & bits))
    {
        return 0;
    }

    if (condition->flags & CONDITION_FACING_CENTRE)
    {
        float start = direction - condition->facing_range / 2.0f;
        float angle = atan2f(center->z - position->z, center->x - position->x) - HALF_PI;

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

        if (start <= angle && !(start + condition->facing_range <= angle))
        {
            return 1;
        }
    }
    else
    {
        float delta = direction - condition->facing;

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

        float half = condition->facing_range / 2.0f;
        float center = condition->facing;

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
    if (test_angular_interval(&object->condition, mask, input, &object->centre, heading))
    {
        return field_inside_cylinder(object, input, tolerance);
    }

    return false;
}

/**
 * @brief Stop the actor.
 * @param actor Actor to stop.
 */
static inline void field_clear_actor_vector(FieldActor* actor)
{
    const FieldVec4A& zero = FieldVec4A(0, 0, 0, 0);
    actor->velocity = zero;
}

/** @brief Test whether traversal has reached the circular list sentinel. */
static inline bool field_at_sentinel(FieldListLinks* head, FieldListLinks* node)
{
    if (head == node)
    {
        return true;
    }

    return false;
}

/** @brief Test whether the condition pushes the actor toward the shape's centre. */
static inline bool field_condition_moves(const FieldButtonCondition* condition)
{
    if (condition->flags & CONDITION_PUSH_BACK)
    {
        return true;
    }

    return false;
}

/**
 * @brief Send the event of the first button-press shape the actor is in, facing and pressing the right button for,
 *        and push the actor toward its centre when the shape asks for it.
 * @param actor Actor supplying position, radius, height and direction.
 * @param mask Buttons pressed.
 * @return One when a shape the actor wasn't already in fired, otherwise zero.
 */
s32 FieldEventShapeList::test_conditional_shapes(FieldActor* actor, u32 mask)
{
    FieldListLinks* current = list_head();

    for (;;)
    {
        current = current->next;

        if (field_at_sentinel(list_head(), current))
        {
            break;
        }

        FieldEventShape* shape = static_cast<FieldEventShape*>(current);

        if (!(shape->shape_kind & EVENT_SHAPE_CONDITIONAL))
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

        if (shape->shape_kind & EVENT_SHAPE_RECT)
        {
            FieldMaskedRectShape* rectangle = static_cast<FieldMaskedRectShape*>(receiver);
            hit = test_rect_bounds(rectangle, &input, mask, heading, tolerance);
            moves = field_condition_moves(&rectangle->condition);
            position = &rectangle->centre;
        }
        else
        {
            FieldMaskedCylinderShape* cylinder = static_cast<FieldMaskedCylinderShape*>(receiver);
            hit = field_inside_conditional_cylinder(cylinder, &input, mask, heading, tolerance);
            moves = field_condition_moves(&cylinder->condition);
            position = &cylinder->centre;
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

        if ((shape->event_arg & 0xFF) == 2)
        {
            packet = (actor->object_id << 16) | 0x202;
        }
        else
        {
            packet = (shape->event_arg << 8) | 2;
        }

        FieldScript* context = g_field_context_ref->context->script;
        context->select_packet(shape->script_offset, packet);

        if (moves)
        {
            input = field_difference(*position, actor->position);
            input.y = 0;
            input.w = 0;
            actor->face_direction(&input, 0.25f);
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
 * @param kind Actor kind of the actor testing the shapes (0 player, 1 character, 2 enemy).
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

        if (current->shape_kind & EVENT_SHAPE_CONDITIONAL)
        {
            continue;
        }

        FieldVec4B input(actor->position);
        input.w = actor->radius;
        float tolerance = actor->height;
        void* receiver = current;
        bool inside;

        if (current->shape_kind & EVENT_SHAPE_RECT)
        {
            FieldScriptRectShape* rectangle = static_cast<FieldScriptRectShape*>(receiver);

            if ((rectangle->triggers & EVENT_TRIGGER_ACTORS) == EVENT_TRIGGER_PLAYER && g_field_context_ref->context->script->event_active)
            {
                continue;
            }

            inside = rectangle->test_rect_shape(&input, kind, tolerance);
        }
        else
        {
            FieldScriptCylinderShape* cylinder = static_cast<FieldScriptCylinderShape*>(receiver);

            if ((cylinder->triggers & EVENT_TRIGGER_ACTORS) == EVENT_TRIGGER_PLAYER && g_field_context_ref->context->script->event_active)
            {
                continue;
            }

            inside = cylinder->test_cylinder_shape(&input, kind, tolerance);
        }

        if (inside && static_cast<FieldCharacterActor*>(actor)->record_overlapping_shape(current))
        {
            g_field_context_ref->context->script->select_packet(
                current->script_offset,
                (current->event_arg & 0xFF) == SCRIPT_PACKET_OBJECT ? OBJECT_SCRIPT_PACKET(actor->object_id, SCRIPT_PACKET_PLAIN) : (current->event_arg << 8) | SCRIPT_PACKET_PLAIN);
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

/**
 * @brief Script command: remove and release the event shapes added with the owner key in the next script word.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::remove_owner_shapes(u32 count)
{
    LibUpdateList* list;
    void* owner = (void*)*current;
    list = g_field_context_ref->context->event_shapes;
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

        if (owner == ((FieldEventShape*)node)->owner_key)
        {
            list->remove_node(node);
            resident_enqueue_object(g_resident_release_queues, node);
        }
    }

    return 1;
}

/**
 * @brief Create a conditional rectangular shape and append it to the script shape list.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::create_conditional_rect_shape(u32 count)
{
    void* owner = (void*)*current++;
    u32 offset;
    u32 mask;
    u32 arg;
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
    arg = *current++;
    offset = *current;
    FieldMaskedRectShape* shape = new FieldMaskedRectShape(owner, position, dimensions, angles, arg, offset, mask, flags);
    LibUpdateList* list = g_field_context_ref->context->event_shapes;
    list->append_node(shape, -1);
    return 1;
}

/**
 * @brief Create a rectangular script shape and append it to the shape list.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::create_rect_script_shape(u32 count)
{
    void* owner = (void*)*current++;
    FieldVec4A position;
    position.x = (float)(s32)*current++;
    position.y = (float)(s32)*current++;
    position.z = (float)(s32)*current++;
    position.w = 1.0f;
    FieldVec4A dimensions;
    dimensions.x = (float)*current++;
    dimensions.y = (float)*current++;
    dimensions.z = (float)*current++;
    dimensions.w = (3.1415927f * (2.0f * (float)*current++)) / 360.0f;
    u8 flags = *(u8*)current++;
    u32 offset;
    u32 arg = *current++;
    offset = *current;
    FieldScriptRectShape* shape = new FieldScriptRectShape(owner, position, dimensions, flags, arg, offset);
    LibUpdateList* list = g_field_context_ref->context->event_shapes;
    list->append_node(shape, -1);
    return 1;
}

/**
 * @brief Create a conditional cylindrical shape and append it to the script shape list.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::create_conditional_cylinder_shape(u32 count)
{
    void* owner = (void*)*current++;
    u32 offset;
    u32 mask;
    u32 arg;
    u8 flags;
    FieldVec4A position;
    position.x = (float)(s32)*current++;
    position.y = (float)(s32)*current++;
    position.z = (float)(s32)*current++;
    position.w = 1.0f;
    FieldVec4A dimensions;
    dimensions.x = (float)(s32)*current++;
    dimensions.y = (float)(s32)*current++;
    dimensions.z = (6.2831855f * (float)*current++) / 360.0f;
    dimensions.w = (6.2831855f * (float)*current++) / 360.0f;
    mask = *current & 0xFFFFFF;
    flags = *current++ >> 24;
    arg = *current++;
    offset = *current;
    FieldMaskedCylinderShape* shape = new FieldMaskedCylinderShape(owner, position, dimensions, arg, offset, mask, flags);
    LibUpdateList* list = g_field_context_ref->context->event_shapes;
    list->append_node(shape, -1);
    return 1;
}

/**
 * @brief Create a cylindrical script shape and append it to the shape list.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::create_cylinder_script_shape(u32 count)
{
    void* owner = (void*)*current++;
    FieldVec4A position;
    position.x = (float)(s32)*current++;
    position.y = (float)(s32)*current++;
    position.z = (float)(s32)*current++;
    position.w = 1.0f;
    FieldVec4A dimensions;
    dimensions.x = (float)(s32)*current++;
    dimensions.y = (float)(s32)*current++;
    u8 flags = *(u8*)current++;
    u32 offset;
    u32 arg = *current++;
    offset = *current;
    FieldScriptCylinderShape* shape = new FieldScriptCylinderShape(owner, position, dimensions, flags, arg, offset);
    LibUpdateList* list = g_field_context_ref->context->event_shapes;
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
