#include "include_asm.h"
#include "overlays/1070-00/text_00234310.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/grid_emitter.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/script_windows.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/camera_context.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/lib/widget_aggregate_inlines.h"
#include "overlays/lib/message_window_inlines.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/lib/string_label_inlines.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/event_shapes.h"
#include "overlays/lib/save_data.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "angle.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/screen_transitions.h"
#include "ee.h"
#include "overlays/lib/image_capture.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transitions.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/status_damage.h"
#include "main/utility.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/character.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model.h"
#include "main/sound.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/script_inventor_commands.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/field_script.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/movie_player.h"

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

void func_00234930(void* object);

extern void* D_001B6620;

void func_4D7EB0(void* object);

void func_121E80(void* owner, void* object);

/** Partial receiver with an optional child pointer at offset 0x90. */
struct FieldOptionalChild90
{
    u8 unk00[0x90];
    void* unk90;
};

/** Partial callback interface with a method at vtable offset 0x10. */
class FieldCallbackDispatch10Local
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void callback();
};

/** Partial receiver with an optional callback object at offset 0x44. */
struct FieldOptionalCallback44
{
    u8 unk00[0x44];
    void* callback;
};

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_00234310);

/** Initialize the receiver, then process it through the shared owner. */
void func_002343C0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_002343F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_002346B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_00234930);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_00234B10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_002352D0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_002354D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_002356D0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_00235940);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_00235BD0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_00235EA0);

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

void func_002362D0(void* receiver)
{
    FieldOptionalChild90* object = (FieldOptionalChild90*)receiver;

    if (object->unk90 != 0)
    {
        func_00234930(object->unk90);
    }
}

void func_00236300(void* receiver)
{
    FieldOptionalChild90* object = (FieldOptionalChild90*)receiver;

    if (object->unk90 != 0)
    {
        ((FieldCallbackDispatch10Local*)object->unk90)->callback();
        object->unk90 = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_00236340);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_00236410);

void func_002364C0(FieldOptionalColor44* object)
{
    FieldColorState30* state = object->unk44;

    if (state != 0)
    {
        state->unk34 = (state->unk30->unk1c & 1) != 0 ? 0xFF008000 : 0xFF0040E0;
    }
}

void func_00236500(void* receiver)
{
    FieldOptionalCallback44* object = (FieldOptionalCallback44*)receiver;

    if (object->callback != 0)
    {
        ((FieldCallbackDispatch10Local*)object->callback)->callback();
        object->callback = 0;
    }
}

/** Initialize the receiver, then process it through the shared owner. */
void func_00236540(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_00236570);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_00236620);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_002366D0);

void func_00236740(void* object)
{
}

void func_00236750(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_00236760);

void func_002367C0(void* object)
{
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

/** @brief Test a cylinder condition and its expanded radius bound. */
static inline bool field_inside_conditional_cylinder(FieldMaskedCylinderShape* object, const FieldVec4B* input, u32 mask, float heading, float tolerance)
{
    if (test_angular_interval(&object->condition, mask, input, &object->centre, heading))
    {
        return field_inside_cylinder(object, input, tolerance);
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

/** @brief Test whether traversal has reached the circular list sentinel. */
static inline bool field_at_sentinel(FieldListLinks* head, FieldListLinks* node)
{
    if (head == node)
    {
        return true;
    }

    return false;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", test_conditional_shapes__19FieldEventShapeListFP10FieldActorUi);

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
                (current->event_arg & 0xFF) == 2 ? (actor->object_id << 16) | 0x201 : (current->event_arg << 8) | 1);
            result = true;
        }
    }

    return result;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_00236CB0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_00236E10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_00237120);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_002373D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_00237650);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_00237800);

/** Initialize the receiver, then process it through the shared owner. */
void func_002378C0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_002378F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_002379B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/event_shapes", func_00237A70);
