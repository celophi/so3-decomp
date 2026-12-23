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

void func_494D80(void* object);

extern u8 D_178C60[];
extern u8 D_1799E0[];

void func_00234930(void* object);

extern FieldContextRef* D_001B64B0;
extern void* D_001B6620;

void func_002CE4F0(FieldContext* context, float value);

void func_4D7EB0(void* object);

void func_00203B90(void* object);

void func_002656C0(void* object);

void func_002CE6C0(void* context, float value);

u32 func_00248B10(void* object, u32 first, u32 second);

void func_001E30E0(void* object, float value, s32 first, s32 second);

void func_121E80(void* owner, void* object);

void func_123020(void* owner, void* object);

void func_42C4B0(void* object);

/** Partial receiver with a float pointer at offset 0x540. */
struct FieldFloatSource540
{
    u8 unk00[0x540];
    float* unk540;
};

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

/** Partial receiver with an optional child pointer at offset 0x5BC. */
struct FieldOptionalChild5BC
{
    u8 unk00[0x5BC];
    void* child;
};

/** Child object whose callback interface begins at offset 0x20. */
struct FieldChildCallbackAt20
{
    u8 unk00[0x20];
    FieldCallbackDispatch10Local callback;
};

/** Partial receiver with a pointer to the two words passed by func_0023F900. */
struct FieldSourcePair540
{
    u8 unk00[0x424];
    u32 unk424;
    u8 unk428[0x118];
    u32* unk540;
};

/** Partial shared state with the flag byte updated by func_00238FA0. */
struct FieldSharedFlag50
{
    u8 unk00[0x50];
    u8 unk50;
};

/** Shared state fields populated by the word-pair callbacks. */
struct FieldSharedPair34
{
    u8 unk00[0x34];
    u32 unk34;
    u32 unk38;
    u32 unk3C;
    u32 unk40;
};

/** Partial receiver with a flag and owner pointer used by func_0023D5F0. */
struct FieldOptionalOwnerC4
{
    u8 unk00[0x64];
    u8 unk64;
    u8 unk65[0x5F];
    void* owner;
};

/** Partial receiver with the table index byte at offset 0xF1. */
struct FieldSlotIndexF1
{
    u8 unk00[0xF1];
    u8 unkf1;
};

/** Partial context containing the float updated by func_00238F60. */
struct FieldContextFloatA0
{
    u8 unk00[0xA0];
    float unkA0;
};

/** Partial receiver with the word cleared by func_00243AE0. */
struct FieldWordState250
{
    u8 unk00[0x250];
    u32 unk250;
};

void func_4967C0(void);

void func_4EABF0(void);

/** Minimal observed prefix containing three independent flags at offset 0x1059. */
struct FieldByteFlags1059
{
    u8 unk00[0x1059];
    u8 unk1059_0 : 1;
    u8 unk1059_1 : 1;
    u8 unk1059_2 : 1;
    u8 unk1059_3_7 : 5;
};

/** Minimal observed prefix containing flag bit one at offset 0x146C. */
struct FieldSetBit146C
{
    u8 unk00[0x146C];
    u8 unk146c_0 : 1;
    u8 unk146c_1 : 1;
    u8 unk146c_2_7 : 6;
};

/** Minimal observed prefix containing flag bit one at offset 0x103C. */
struct FieldSetBit103C
{
    u8 unk00[0x103C];
    u8 unk103c_0 : 1;
    u8 unk103c_1 : 1;
    u8 unk103c_2_7 : 6;
};

/** Partial receiver containing observed word bits and a flag byte. */
struct FieldFlagWord29
{
    u8 unk00[0x1C];
    u32 unk1c;
    u8 unk20[9];
    u8 unk29_0 : 1;
    u8 unk29_1_7 : 7;
};

/** Minimal observed prefix containing the two byte fields copied here. */
struct FieldByteCopyF0
{
    u8 unk00[0x60];
    u8 unk60;
    u8 unk61[0x8F];
    u8 unkf0;
};

/** Minimal observed prefix containing the two byte fields copied here. */
struct FieldByteCopy94
{
    u8 unk00[0x60];
    u8 unk60;
    u8 unk61[0x33];
    u8 unk94;
};

/** Minimal observed prefix containing the word written here. */
struct FieldWordWrite424
{
    u8 unk00[0x424];
    u32 unk424;
};

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00234310);

/** Initialize the receiver, then process it through the shared owner. */
void func_002343C0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_002343F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_002346B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00234930);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00234B10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_002352D0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_002354D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_002356D0);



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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00235940);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00235BD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", test_cylinder_shape__24FieldScriptCylinderShapeFPC10FieldVec4BUcf);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00235EA0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00236340);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00236410);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00236570);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00236620);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_002366D0);

void func_00236740(void* object)
{
}

void func_00236750(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00236760);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", test_conditional_shapes__19FieldEventShapeListFP10FieldActorUi);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00236CB0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00236E10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00237120);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_002373D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00237650);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00237800);

/** Initialize the receiver, then process it through the shared owner. */
void func_002378C0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_002378F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_002379B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00237A70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00237B30);

s32 func_00237BE0(void* object)
{
    return 4;
}

/** @brief Release the listed objects, detach this node and queue it for release. */
void FieldEffectList::release()
{
    release_nodes();
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Destroy the field node and its secondary list. */
FieldEffectList::~FieldEffectList()
{
}

/** @brief Make every listed effect create its model again on its next update. */
void FieldEffectList::reset_objects()
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (list_head() == node)
        {
            break;
        }

        static_cast<FieldEffect*>(node)->restart();
    }
}

/** @brief Retire every listed effect's grid cells. */
void FieldEffectList::clear_objects()
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (list_head() == node)
        {
            break;
        }

        static_cast<FieldEffect*>(node)->clear_cells();
    }
}

/**
 * @brief Release every listed effect: those kept on release only drop their model and grid, the rest are released.
 */
void FieldEffectList::release_objects()
{
    FieldListLinks* node = list_head()->next;

    for (;;)
    {
        if (list_head() == node)
        {
            break;
        }

        FieldEffect* object = static_cast<FieldEffect*>(node);
        node = node->next;

        if (object->keep_on_release)
        {
            object->release_model_and_grid();
        }
        else
        {
            object->release();
        }
    }
}

/**
 * @brief Hide or show every listed effect's image model.
 * @param hidden Nonzero to hide the models.
 */
void FieldEffectList::set_objects_hidden(s32 hidden)
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (list_head() == node)
        {
            break;
        }

        static_cast<FieldEffect*>(node)->set_hidden(hidden);
    }
}

/**
 * @brief Find the next listed object with a key.
 * @param key Key to look for.
 * @param after Object to continue after, or null to search from the start.
 * @return The object found, or null.
 */
FieldEffect* FieldEffectList::find_object(u32 key, FieldEffect* after)
{
    FieldListLinks* node;

    if (after == 0)
    {
        node = list_head();
    }
    else
    {
        node = after;
    }

    for (;;)
    {
        node = node->next;

        if (list_head() == node)
        {
            break;
        }

        if (key == static_cast<FieldEffect*>(node)->key)
        {
            return static_cast<FieldEffect*>(node);
        }
    }

    return 0;
}

/** @brief Update the listed objects while a field object is current and the context isn't paused. */
void FieldEffectList::update()
{
    ResidentContext* context = g_field_context_ref->context;

    if (context->loader->current_object == 0 || context->state_flags.menu_open || context->state_flags.battle_starting)
    {
        return;
    }

    update_nodes();
}

/**
 * @brief Report whether any grid cell is live.
 * @return One when a cell is live, otherwise zero.
 */
s32 FieldEffect::has_set_bits()
{
    if (particle_grid != 0)
    {
        FieldGridBitset* live_cells = particle_grid->get_live_cells();
        s32 words = live_cells->words;
        u64* word = live_cells->bits;

        for (s32 i = 0; i < words; i++, word++)
        {
            if (!*word)
            {
                continue;
            }

            return 1;
        }
    }

    return 0;
}

/** @brief Create the model once a field object is current, then run the prewarm steps if they are pending. */
void FieldEffect::update()
{
    if (!model_created)
    {
        if (!g_field_context_ref->context->loader->current_object)
        {
            return;
        }

        create_model();
        model_created = 1;
    }

    if (prewarm_pending)
    {
        for (s32 i = 0; i < prewarm_step_count(); i++)
        {
            emit_step();

            if (image_model != 0)
            {
                image_model->update();
            }
        }

        prewarm_pending = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00238110);

FieldEffect::~FieldEffect()
{
    release_model_and_grid();
}

/** @brief Start with no model or grid and every state bit clear. */
FieldEffect::FieldEffect()
{
    image_model = 0;
    particle_grid = 0;
    prewarm_pending = 0;
    prewarm = 0;
    model_created = 0;
    released = 0;
    keep_on_release = 0;
}

/** Initialize the shared context's float transition state. */
s32 func_00238390(void)
{
    func_001E30E0(D_001B64B0->context->unk44, 8.0f, 12, 0);
    return 1;
}

/**
 * @brief Script command: open the shop menu for the shop the operand names, and wait a frame.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::open_shop_menu(u32 count)
{
    open_field_menu(g_field_context_ref->context->menu_camera, FIELD_MENU_SHOP, *current, 8.0f);
    delay = 1.0f;
    return 1;
}

void func_00238420(void* receiver)
{
    FieldOptionalChild5BC* object = (FieldOptionalChild5BC*)receiver;

    if (object->child != 0)
    {
        ((FieldChildCallbackAt20*)object->child)->callback.callback();
        object->child = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00238460);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00238670);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_002386E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", __dt__16FieldScriptLabelFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00238840);

/**
 * @brief Script command: show or hide every save point.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::show_save_points(u32 count)
{
    FieldListLinks* head = g_field_context_ref->context->object_manager->list_head();
    FieldListLinks* current = head;

    while (true)
    {
        current = current->next;

        if (head == current)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(current);

        if (object->type_flags & FIELD_TYPE_PROXIMITY_ACTOR)
        {
            object->set_visible((*this->current & 1) != 0, 1);
        }
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_002388F0);

/**
 * @brief Copy the source pair into shared state offsets 0x40 and 0x3C.
 * @param object Receiver whose cursor points to the source pair.
 * @return One after updating the shared state.
 */
s32 func_00238930(const FieldSourcePair540* object)
{
    u32 first = object->unk540[0];
    u32 second = object->unk540[1];
    FieldSharedPair34* state = (FieldSharedPair34*)D_001B64B0->context->unk44;
    state->unk40 = first;
    state->unk3C = second;
    return 1;
}

/**
 * @brief Copy the source pair into shared state offsets 0x38 and 0x34.
 * @param object Receiver whose cursor points to the source pair.
 * @return One after updating the shared state.
 */
s32 func_00238960(const FieldSourcePair540* object)
{
    u32 first = object->unk540[0];
    u32 second = object->unk540[1];
    FieldSharedPair34* state = (FieldSharedPair34*)D_001B64B0->context->unk44;
    state->unk38 = first;
    state->unk34 = second;
    return 1;
}

/**
 * Callback with vtable D_150C30 in main data, kept as the field context's transition_callback: when the timed field
 * transition ends it runs a script packet.
 */
class FieldTransitionPacket : public FieldCallback
{
public:
    static void* operator new(u32 size);

    FieldTransitionPacket()
    {
        offset = 0;
    }

    /**
     * @brief Run the stored packet in the field script.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

    u32 unk04;
    u32 offset;
    u32 packet;
};


/**
 * @brief Script command: set the packet the script runs when the timed field transition ends.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::set_transition_packet(u32 count)
{
    FieldTransitionPacket* callback = new FieldTransitionPacket;

    if (callback == 0)
    {
        return 1;
    }

    u32 packet = *current++;
    callback->offset = *current;
    callback->packet = packet;
    ResidentContext* context = g_field_context_ref->context;
    ::operator delete(context->transition_callback);
    context->transition_callback = 0;
    g_field_context_ref->context->transition_callback = callback;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00238A40);

/**
 * @brief Script command: set the player's walk and run scales, leaving either alone unless positive.
 * @param count Argument count (unused).
 * @return Always 1.
 */
s32 FieldDisplayScript::set_player_move_scales(u32 count)
{
    float walk_scale = *(const float*)current++;
    float run_scale = *(const float*)current;
    FieldPlayerActor* player = g_field_context_ref->context->player;

    if (walk_scale > 0.0f)
    {
        player->walk_scale = walk_scale;
    }

    if (run_scale > 0.0f)
    {
        player->run_scale = run_scale;
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00238B70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00238CB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00238E70);

/**
 * @brief Script command: open a field menu, and wait a frame.
 * @param count Argument count; a third argument replaces the default fade time of 20.
 * @return Always 1.
 */
s32 FieldDisplayScript::open_menu(u32 count)
{
    u32 menu = *current++;
    u32 argument = *current++;
    float fade_duration = 20.0f;

    if (count > 2)
    {
        fade_duration = (float)*(s32*)current;
    }

    open_field_menu(g_field_context_ref->context->menu_camera, menu, argument, fade_duration);
    delay = 1.0f;
    return 1;
}

/**
 * @brief Update the shared field state using the receiver's float value.
 * @param object Receiver containing a pointer to the float at offset 0x540.
 * @return One after the update.
 */
s32 func_00238F30(const void* object)
{
    const FieldFloatSource540* state = (const FieldFloatSource540*)object;
    func_002CE4F0(D_001B64B0->context, *state->unk540);
    return 1;
}

/** Store the receiver's float in shared context and refresh the helper state. */
s32 func_00238F60(void* receiver)
{
    FieldFloatSource540* source = (FieldFloatSource540*)receiver;
    FieldContextFloatA0* context = (FieldContextFloatA0*)D_001B64B0->context;
    context->unkA0 = *source->unk540;
    func_002CE6C0(D_001B64B0->context, 0.0f);
    return 1;
}

/** Copy the source low bit into the shared state flag. */
s32 func_00238FA0(void* receiver)
{
    FieldSourcePair540* source = (FieldSourcePair540*)receiver;
    FieldSharedFlag50* state = (FieldSharedFlag50*)D_001B64B0->context->unk44;
    state->unk50 = (state->unk50 & ~1) | ((source->unk540[0] & 1) != 0);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00238FE0);

/**
 * @brief Script command: vibrate the pad.
 * @param count Argument count; a third argument sets the ramp duration.
 * @return Always one.
 */
s32 FieldDisplayScript::vibrate_pad(u32 count)
{
    bool small_motor = *(u8*)current != 0;
    u8 large_motor = *current++ >> 8;
    float duration = *(s32*)current++;
    float ramp = 0.0f;

    if (count > 2)
    {
        ramp = *current;
    }

    start_vibration(this, small_motor, large_motor, duration, ramp);
    return 1;
}

/**
 * @brief Script command: wait while a screen transition runs.
 * @param has_index Nonzero when the command has an operand: the effect slot, or -1 for the texture transition.
 * @param count Argument count.
 * @return Zero while the transition runs, otherwise one.
 */
s32 FieldDisplayScript::wait_for_transition(u32 count)
{
    s32 index = 0;

    if (count)
    {
        index = *current;
    }

    if (index == -1)
    {
        if (texture_transition)
        {
            delay = 1.0f;
            return 0;
        }
    }
    else
    {
        FieldColorTransition* transition = effects.transitions[index];

        if (!transition)
        {
            return 1;
        }

        if (is_transition_running(transition))
        {
            delay = 1.0f;
            return 0;
        }
    }

    return 1;
}

/**
 * @brief Start a screen transition from the script operands.
 * @param count Argument count; a fifth and sixth argument set the last two transition values.
 * @return Always one.
 */
s32 FieldDisplayScript::start_transition(u32 count)
{
    float y = 0.0f;
    float z = y;
    u32 first = *current++;
    u32 second = *current++;
    float x = *current++;
    u32 word = *current;
    s8 mode = word & 0xFF;
    s32 fifth = (s8)((word >> 8) & 0xFF);
    u32 kind = (word >> 16) & 0xFF;
    u32 sixth = (*current++ >> 24) & 0xFF;

    if (count > 4)
    {
        const float* extra = (const float*)current;

        for (u32 i = 4; i < count; i++)
        {
            switch (i)
            {
            case 4:
                y = *extra++;
                break;

            case 5:
                z = *extra++;
                break;
            }
        }
    }

    start_screen_transition(this, kind, first, second, mode, fifth, sixth, x, y, z);

    if (mode == 3)
    {
        delay = 8.0f;
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00239630);

/**
 * @brief Return from a script call; leaving a mode-3 call refreshes the caller's object and the focus.
 * @param count Number of command operand words.
 * @return The base command's result.
 */
s32 FieldDisplayScript::pop_call_frame(u32 count)
{
    u32 call = active_packet;
    s32 result = (u8)FieldScript::pop_call_frame(count);

    if ((call & 0xFF) == 3 && (u8)active_packet != 3)
    {
        event_call_flags &= ~1;
        FieldActor* object =
            static_cast<FieldActor*>(g_field_context_ref->context->object_manager->find_object_by_id((call >> 16) & 0xFFFF, 2));

        if (object != 0)
        {
            object->end_event();
        }

        g_field_context_ref->context->player->end_event();
    }

    return result;
}

/** Partial callback interface with a two-argument method at vtable offset 0x64. */
class FieldCallbackDispatch64WithValues
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34();

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual void slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void slot58();

    virtual void slot5c();

    virtual void slot60();

    virtual void dispatch(u32 first, u32 second);
};

/** Partial context containing the callback receiver at offset 0x38. */
struct FieldCallbackContext38
{
    u8 unk00[0x38];
    FieldCallbackDispatch64WithValues* callback;
};

/** Values forwarded to the shared callback by func_00239840. */
struct FieldCallbackValues08
{
    u8 unk00[8];
    u32 first;
    u32 second;
};

/**
 * @brief Dispatch two receiver values through the shared field callback.
 * @param object Receiver containing the two values at offsets 0x08 and 0x0C.
 */
void func_00239840(const FieldCallbackValues08* object)
{
    FieldCallbackContext38* context =
        (FieldCallbackContext38*)D_001B64B0->context;
    context->callback->dispatch(object->first, object->second);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", __dt__23FieldScriptChoiceWindowFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00239970);

void func_002399E0(void* object)
{
    FieldSetBit146C* state = (FieldSetBit146C*)object;

    state->unk146c_1 = 1;
}

/**
 * @brief Redraw the display when the script shows no window other than the given one.
 * @param script Script whose windows are checked.
 * @param window Window that may still be shown.
 */
static inline void field_redraw_if_only_window(FieldScript* script, void* window)
{
    for (s32 i = 0; i < 16; i++)
    {
        if (script->windows[i] != window && script->windows[i] != 0)
        {
            return;
        }
    }

    if (script->choice_window != 0 && script->choice_window != window)
    {
        return;
    }

    lib_display_reset_rect_copies(g_display);
}

void FieldScriptChoiceWindow::update_state()
{
    if (!script->has_no_pending_field_work())
    {
        return;
    }

    LibTextLinesContainer::update_state();

    if (!redrawn && list_state == 8)
    {
        redrawn = true;
        field_redraw_if_only_window(script, this);
    }
}

s32 func_00239AD0(void* object)
{
    return 1;
}

void FieldScriptChoiceWindow::build_packet(const void* matrix, void* context)
{
    if (needs_placement)
    {
        float x;
        float y;

        needs_placement = false;
        script->resolve_field_object_display_position(frame.rect.width, frame.rect.height, &x, &y, key);
        set_position(x, y);
    }

    visible = 1;
    LibCallbackTransform::build_packet(matrix, context);
}

void func_00239B90(void)
{
    func_4967C0();
}

void FieldScriptChoiceWindow::on_list_closed(s32 result)
{
    if (closed)
    {
        return;
    }

    closed = true;
    // TODO: The game keeps result on the stack for the whole function, which only reading it through another type
    // reproduces; I don't know what the original did here.
    script->result = reinterpret_cast<u32&>(result);

    if (result == 0)
    {
        if (cancel_choice.offset != 0)
        {
            script->select_packet(cancel_choice.offset, cancel_choice.packet << 8);
        }
    }
    else
    {
        result--;

        if (result >= 0 && choices[result].offset != 0)
        {
            script->select_packet(choices[result].offset, choices[result].packet << 8);
        }
    }

    if (this == script->choice_window)
    {
        script->choice_window = 0;
        destroy();
    }

    field_redraw_if_only_window(script, this);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00239D10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00239E30);

void* func_00239E90(void* object)
{
    func_494D80(object);
    *(void**)object = D_178C60;
    *(u32*)((u8*)object + 0x44) = 0;
    *((u8*)object + 0x3C) = 6;
    return object;
}

void* func_00239ED0(void* object)
{
    func_494D80(object);
    *(void**)object = D_1799E0;
    *(u32*)((u8*)object + 0x44) = 0;
    *((u8*)object + 0x3C) = 5;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00239F10);

/** Script message window flags (FieldScriptMessageWindow::flags); the low byte comes from the show-message command. */
enum
{
    MESSAGE_WINDOW_NO_MOUTH = 0x100,
    MESSAGE_WINDOW_VOICED = 0x400
};

/**
 * @brief Move the speaker's mouth: follow the voice line's progress while one plays, otherwise flap at random while
 *        text is printing.
 */
void FieldScriptMessageWindow::move_mouth()
{
    if (FieldScriptWindow::key < 0 || (flags & MESSAGE_WINDOW_NO_MOUTH))
    {
        return;
    }

    s8 progress = script->get_voice_state(voice_slot);
    float amount = mouth_amount;
    LibSystemSettings* settings = field_system_settings();

    if (((progress <= 0 || progress == 6) && !(flags & MESSAGE_WINDOW_VOICED)) || field_voice_mode(settings) == 2)
    {
        if (FieldScriptWindow::text_printing > 0)
        {
            mouth_timer -= g_frame_ticks;

            if (mouth_timer <= 0.0f)
            {
                mouth_shape = resident_random_range(1, 5);
                mouth_timer = resident_random_range(3, 10);
            }
        }
        else
        {
            mouth_shape = 0;
        }
    }
    else
    {
        if (voice_slot < 0)
        {
            return;
        }

        if (progress < 0)
        {
            return;
        }

        switch (progress)
        {
        case 1 ... 3:
            mouth_shape = progress;
            break;
        case 4:
            mouth_shape = 2;
            break;
        case 5:
            mouth_shape = 4;
            break;
        case 6:
            mouth_shape = 0;
            break;
        case 7:
            amount = 0.5f * mouth_amount;
            break;
        default:
            mouth_shape = 0;
            break;
        }
    }

    script->send_object_face_event(mouth_shape, FieldScriptWindow::key, amount);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023A190);

void func_0023A2D0(FieldConditionalState103C* object)
{
    if (!object->unk103c_2)
    {
        object->unk103c_2 = 1;

        if (object->unkcb != 0 && object->unk100c >= 3)
        {
            object->unkabd = 0;
            object->unk100c = 7;
            object->unk1008 &= ~0x80000;
            object->unk1008 |= 0x80000000;
        }
    }
}

void func_0023A350(void)
{
    func_4967C0();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023A370);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023A6E0);

void func_0023A830(FieldConditionalState103C* object)
{
    object->unk103c_1 = 1;
    ((FieldCallbackDispatch10Local*)((u8*)object + 0x20))->callback();
}

void func_0023A870(void* object)
{
    FieldByteFlags1059* state = (FieldByteFlags1059*)object;

    state->unk1059_2 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023A890);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023AA90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023AC00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023AC50);

/**
 * @brief Script command: wait for an attached message window to reach a text event, or with slot -1 for the special
 *        window to go away.
 * @param count Number of argument words.
 * @return One to continue, or zero to wait a frame.
 */
s32 FieldScript::wait_message_event(u32 count)
{
    s32 event = 0;
    s32 slot = *current;

    if (count > 1)
    {
        current++;
        event = *current;
    }

    if (slot == -1)
    {
        if (event != 0)
        {
            return 1;
        }

        if (choice_window == 0)
        {
            return 1;
        }
    }
    else
    {
        FieldScriptMessageWindow* window = windows[slot];

        if (!window)
        {
            return 1;
        }

        if (window->closed)
        {
            return 1;
        }

        // TODO: The game takes the events' address again in each case; I don't know why the original did that.
        switch (event)
        {
        case 1:
        {
            FieldMessageEvents* events = &window->events;

            if (events->event1)
            {
                events->event1 = false;
                return 1;
            }

            break;
        }
        case 2:
        {
            FieldMessageEvents* events = &window->events;

            if (events->event2)
            {
                events->event2 = false;
                return 1;
            }

            break;
        }
        case 3:
            window->text.waiting = 0;
            window->waiting = 0;
            return 1;
        }
    }

    delay = 1.0f;
    return 0;
}

s32 func_0023B250(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023B260);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023B300);

FieldDisplayClearer::~FieldDisplayClearer()
{
}

/** @brief Clear the area on the display, then detach and delete this object. */
void FieldDisplayClearer::update()
{
    g_display->queue_rect_copy(x, y, width, height);
    lib_object_detach_owner(this);
    release();
}

s32 func_0023BA60(void* object)
{
    return 13;
}

void func_0023BA70(void* object)
{
    FieldSetBit103C* state = (FieldSetBit103C*)object;

    state->unk103c_1 = 1;
}

void func_0023BA90(void* object)
{
    FieldByteFlags1059* state = (FieldByteFlags1059*)object;

    state->unk1059_0 = 1;
}

void func_0023BAB0(void* object)
{
    FieldByteFlags1059* state = (FieldByteFlags1059*)object;

    state->unk1059_1 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023BAD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023BAE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023BAF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023BB00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023BB10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023BB20);

/** Initialize the linked receiver and clear its observed state bit. */
void func_0023BB30(FieldConditionalLinkA0* object)
{
    func_00203B90(object);
    object->unk70 &= ~0x10;
}

/** @brief Reset the base motion, then reselect entry zero. */
void FieldFollowMotion::reset_motion()
{
    FieldTransformMotion::reset_motion();
    select_target(0, 1);
}

/** @brief Return to the saved position and reselect the saved object, if any. */
void FieldFollowMotion::restore_saved_position()
{
    reinterpret_cast<FieldLocalQword&>(current_position) = reinterpret_cast<FieldLocalQword&>(saved_position);
    reinterpret_cast<FieldLocalQword&>(target_position) = reinterpret_cast<FieldLocalQword&>(saved_position);
    s32 next = saved_key;

    if (next >= 0)
    {
        followed_key = next;
        select_target(followed_key, 1);
        motion_flags |= CAMERA_FOLLOWING_TARGET;
    }
}

void func_0023BC60(FieldConditionalVectorState* object)
{
    object->unk90 = object->unk10;

    if (object->unk70 & 0x10)
    {
        object->unka8 = object->unka4;
    }
    else
    {
        object->unka8 = -1;
    }
}

void func_0023BCA0(FieldConditionalLinkA0* object, void* target)
{
    if ((object->unk70 & 0x10) && object->unka0 == target)
    {
        object->unka0 = 0;
    }
}

/**
 * @brief Report whether the motion is busy.
 * @return True while moving along the track, while the height eases, or while the position is short of its target.
 */
bool FieldFollowMotion::is_busy() const
{
    if (FieldTransformMotion::is_busy()) return true;
    if (motion_flags & CAMERA_HEIGHT_EASING) return true;
    return moving;
}

/**
 * @brief Store the followed object and update the following flag; a new object is moved to at once.
 * @param target Object to follow, or null.
 * @param option Passed to move_to_target.
 */
void FieldFollowMotion::set_target(void* target, u32 option)
{
    followed_actor = static_cast<FieldActor*>(target);
    interpolating = 0;

    if (target == 0)
    {
        motion_flags &= ~CAMERA_FOLLOWING_TARGET;
        followed_key = -1;
    }
    else
    {
        motion_flags |= CAMERA_FOLLOWING_TARGET;
        move_to_target(option);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023BDA0);

/**
 * @brief Stop following the object and ease the target height to a value.
 * @param target Height to reach.
 * @param duration Frames the change takes.
 */
void FieldFollowMotion::set_height_target(float target, float duration)
{
    height_rate = target - target_position.y;
    float zero = 0.0f;
    if (duration != zero) height_rate = height_rate / duration;
    height_end = target;
    height_time = duration;
    motion_flags = (motion_flags & ~CAMERA_FOLLOWING_TARGET) | CAMERA_HEIGHT_EASING;
}

/**
 * @brief Add the follower's offset, rotated by the target's orientation, to a position.
 * @param offset Offset to rotate.
 * @param target Followed object.
 * @param position Position to move.
 */
static inline void field_add_target_offset(const void* offset, FieldActor* target, FieldVec4B* position)
{
    LibMatrix44Value matrix;
    FieldVec4B rotated;

    vu0_start_microprogram_720_vf5(&target->rotation);
    matrix_row_vector(matrix, 3).x = 0.0f;
    matrix_row_vector(matrix, 3).y = 0.0f;
    matrix_row_vector(matrix, 3).z = 0.0f;
    matrix_row_vector(matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&matrix);
    lib_transform_vector(&matrix, offset, &rotated);
    *position += rotated;
}

/**
 * @brief Add the follower's offset, rotated by the followed object's orientation, to a position.
 * @param target Followed object.
 * @param position Position to move.
 */
void FieldFollowMotion::add_rotated_offset(FieldActor* target, FieldVec4B* position)
{
    field_add_target_offset(&target_offset, target, position);
}

/**
 * @brief Read the target's position: its transform's translation when it has a model, otherwise its stored position.
 * @param target Followed object.
 * @param position Receives the position.
 */
static inline void field_target_position(FieldActor* target, FieldVec4B* position)
{
    if (target->has_parent())
    {
        LibTransform* transform = static_cast<LibTransform*>(target->transform);

        if (transform)
        {
            if (!transform->matrix_ready)
            {
                transform->update_transform_matrix();
            }

            position->x = transform->base_transform.m[0][3];
            position->y = transform->base_transform.m[1][3];
            position->z = transform->base_transform.m[2][3];
            position->w = 1.0f;
        }
        else
        {
            position->set(target->position);
        }
    }
    else
    {
        position->set(target->position);
    }
}

/**
 * @brief Read the followed object's position.
 * @param target Followed object.
 * @param position Receives the position.
 */
void FieldFollowMotion::get_followed_position(FieldActor* target, FieldVec4B* position)
{
    if (target)
    {
        field_target_position(target, position);
    }
}

/**
 * @brief Target the followed object's position (lowered for characters), or its offset point in camera mode 3.
 * @param snap Nonzero to also jump there at once.
 */
void FieldFollowMotion::move_to_target(u32 snap)
{
    FieldVec4B position;
    FieldActor* target = followed_actor;

    if (target)
    {
        field_target_position(target, &position);
    }

    if ((u8)g_field_context_ref->context->camera->mode == 3)
    {
        field_add_target_offset(&target_offset, followed_actor, &position);
    }
    else if (followed_actor->type_flags & FIELD_TYPE_CHARACTER)
    {
        float height = followed_actor->height;
        position.y -= 0.8f * height;
    }

    // TODO: The game builds this difference and never reads it; it may be left over from a removed distance check.
    FieldVec4B difference;
    difference = reinterpret_cast<const FieldVec4B&>(target_position) - position;
    reinterpret_cast<FieldVec4B&>(target_position) = position;

    if (snap)
    {
        current_position = target_position;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023C230);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023C410);

s32 func_0023C4E0(void* object)
{
    return 3;
}

void func_0023C4F0(void* object)
{
    FieldByteCopyF0* state = (FieldByteCopyF0*)object;

    state->unk60 = state->unkf0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023C500);

void func_0023C5D0(void)
{
    func_4EABF0();
}

/**
 * @brief Clear the context's observed receiver pointer when it matches object.
 * @param object Receiver to compare with the pointer at context offset 0x5B8.
 */
void func_0023C5F0(void* object)
{
    FieldContext38* state = D_001B64B0->context->unk38;

    if (object == state->unk5b8)
    {
        state->unk5b8 = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023C620);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023C790);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023CDB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023D190);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", reset__22FieldTextureTransitionFv);

#pragma push
#pragma inline_depth(6)
/** @brief Clear the attached objects and the buffer. */
FieldTextureTransition::FieldTextureTransition()
{
    type_id = 0x400A;
    draw_bucket_default = 10;
    LibVector4 origin;
    origin.w = 1.0f;
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = g_screen_overlay_depth;
    set_translation_vector(&origin);
    capture_state = 0;
    buffer = 0;

    for (s32 i = 0; i < 16; i++)
    {
        captures[i] = 0;
    }

    capture_draw_bucket = 8;
    FlushCache(0);
}
#pragma pop

bool func_0023D480(const FieldSlotObject* object)
{
    if ((object->unkf3 == 1 || object->unkf3 == 2) && object->unkf2 == 0)
    {
        return true;
    }

    if (!(object->unka4 < object->unka8))
    {
        return false;
    }
    else
    {
        return true;
    }
}

void func_0023D4E0(void)
{
    func_4EABF0();
}

/** GIF A+D packet with the transition's texture, blend, test and depth buffer state. */
struct FieldTransitionStatePacket
{
    GsGifTag tag;
    GsRegisterValue registers[7];
};


/**
 * @brief Add the drawing state packet to the transition's packet: TEXFLUSH, TEXCLUT, TEX1_2, ALPHA_2, TEST_2, TEXA
 * and the display's depth buffer as ZBUF_2.
 */
void FieldColorTransition::add_drawing_state()
{
    FieldTransitionStatePacket* state =
        reinterpret_cast<FieldTransitionStatePacket*>(resident_packet_reserve(packet, 8));

    if (state == 0)
    {
        return;
    }

    state->tag.tag = GIF_TAG_NREG(1) | GIF_TAG_EOP | 7;
    state->tag.registers = 0;
    state->tag.fields.register0 = GIF_REGISTER_AD;
    state->registers[0].data = 1;
    state->registers[0].address = GS_REGISTER_TEXFLUSH;
    state->registers[1].data = 4;
    state->registers[1].address = GS_REGISTER_TEXCLUT;
    state->registers[2].data = 0x61;
    state->registers[2].address = GS_REGISTER_TEX1_2;
    state->registers[3].data = 0x44;
    state->registers[3].address = GS_REGISTER_ALPHA_2;
    state->registers[4].data = 0x5000D;
    state->registers[4].address = GS_REGISTER_TEST_2;
    state->registers[5].data = 0x8000008080ULL;
    state->registers[5].address = GS_REGISTER_TEXA;
    state->registers[6].data = g_display->get_depth_buffer(0);
    state->registers[6].address = GS_REGISTER_ZBUF_2;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(state + 1));
}

/**
 * @brief Set the receiver flag and forward its optional adjusted pointer.
 * @param object Receiver containing the flag and helper owner fields.
 */
void func_0023D5F0(FieldOptionalOwnerC4* object)
{
    object->unk64 = 1;
    void* adjusted = object;

    if (object != 0)
    {
        adjusted = (u8*)adjusted + 0x90;
    }

    func_123020(object->owner, adjusted);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023D630);

/** Clear the indexed context slot when it still points to this receiver. */
void func_0023DDC0(void* object)
{
    FieldSlotIndexF1* receiver = (FieldSlotIndexF1*)object;
    FieldContext38* state = D_001B64B0->context->unk38;
    u8 index = receiver->unkf1;

    if (object == state->unk598[index])
    {
        state->unk598[index] = 0;
    }
}

/**
 * @brief Blend the colour for the time so far and advance the transition; once it is over, restart a two-way
 * transition or destroy a finished one.
 */
void FieldColorTransition::update()
{
    if (g_field_context_ref->context->state_flags.battle_starting)
    {
        destroy();
        return;
    }

    color = 0;

    if (duration == 0.0)
    {
        color = end_color;
    }
    else
    {
        for (s32 shift = 0; shift < 32; shift += 8)
        {
            s32 from = (start_color >> shift) & 0xFF;
            s32 to = (end_color >> shift) & 0xFF;
            color |= (s32)(from + elapsed * (to - from) / duration) << shift;
        }
    }

    if (elapsed < duration)
    {
        float step = fixed_step ? 1.0f : g_frame_ticks;

        if (start_delay > 0.0f)
        {
            start_delay -= step;
        }
        else
        {
            elapsed += step;
        }
    }
    else if ((mode == TRANSITION_STRIP || mode == TRANSITION_FAN) && !done)
    {
        done = 1;
        elapsed = 0.0f;
        color = start_color;
    }
    else if ((end_color & 0xFF000000) != 0x80000000)
    {
        destroy();
        return;
    }
}

#pragma push
#pragma inline_depth(6)
/**
 * @brief Start the transition.
 * @param from_color Start colour.
 * @param to_color End colour; an alpha of 0x80 keeps the transition on screen once it is over.
 * @param duration Time the transition runs for.
 * @param mode TRANSITION_* shape.
 * @param blend Blend mode index (0 to 2 pick ALPHA_2 entries 2, 7 and 1).
 * @param angle Strip rotation, or the fan centre's horizontal offset.
 * @param offset_y The fan centre's vertical offset.
 * @return Always 1.
 */
s32 FieldColorTransition::start(u32 from_color, u32 to_color, float duration, s8 mode, u32 blend, float angle, float offset_y)
{
    color = from_color;
    this->duration = duration;
    this->mode = mode;
    this->angle = angle;
    this->offset_y = offset_y;
    done = 0;
    elapsed = 0.0f;
    depth = g_screen_overlay_depth - 0x3F;
    draw_bucket_default = 9;
    elapsed = 0.0f;
    blend_mode = blend;
    color = from_color;
    start_color = from_color;
    end_color = to_color;

    if (this->mode == TRANSITION_STRIP)
    {
        this->duration /= 2.0f;
        float corner_angle = 2.3561945f + this->angle;

        for (s32 i = 0; i < 4; i++)
        {
            corners[i].x = (s32)(1.5f * (0.75f * rect.width) * lib_cosine(corner_angle));
            corners[i].y = (s32)(1.5f * (0.75f * rect.height) * -lib_sine(corner_angle));
            corner_angle += 1.5707964f;
        }
    }

    start_delay = 5.0f;
    return 1;
}
#pragma pop

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023E220);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023E2B0);

#pragma push
#pragma inline_depth(6)
/** @brief Clear the timers and mode, cover the whole screen and allocate the packet. */
inline void FieldColorTransition::reset()
{
    color = 0;
    elapsed = 0.0f;
    mode = 0;
    draw_bucket_default = 9;
    s32 half_width = g_display->display_area.width / 2;
    s32 half_height = g_display->display_area.height / 2;
    rect.y = 0;
    rect.x = 0;
    rect.width = half_width + half_width;
    rect.height = half_height + half_height;
    depth = g_screen_overlay_depth - 0x3F;
    allocate_packet();
}
#pragma pop

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", __ct__20FieldColorTransitionFv);

/** One 64-pixel strip of a screen capture, allocated from the field heap; vtable 0x152560. */
class FieldScreenStrip : public LibImageCapture
{
public:
    /** @brief Set the capture's type. */
    FieldScreenStrip()
    {
        type_id = 0x400D;
    }

    /**
     * @brief Allocate storage from the field heap.
     * @param size Size in bytes.
     * @return Storage.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    virtual ~FieldScreenStrip();

    u8 unk210[0x10];
};


/** @brief Destroy the capture. */
FieldScreenStrip::~FieldScreenStrip()
{
}

void func_0023E5D0(void* object)
{
    FieldByteCopy94* state = (FieldByteCopy94*)object;

    state->unk60 = state->unk94;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023E5E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023E610);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023E620);

s32 func_0023E800(void)
{
    void* object = D_001B64B0->context->unke0;

    if (object != 0)
    {
        void* target = *(void**)((u8*)object + 0x78);

        if (target != 0)
        {
            func_42C4B0(target);
        }
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023E840);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023EA50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023EB50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023EC10);

/**
 * @brief Find an item type's category record by its one-based item type.
 * @param state Game state.
 * @param item_type One-based item type.
 * @return Record, or null when the item type is out of range.
 */
static inline ItemCreationCategoryRecord* script_item_type_record(LibGameState* state, u16 item_type)
{
    u8 valid = item_type > 0 && item_type < 751;

    if (valid)
    {
        return &state->item_types[item_type - 1];
    }

    return 0;
}

/**
 * @brief Store the catalog price of the item type in the next script word as the script result.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::store_item_price(u32 count)
{
    ItemCreationCategoryRecord* record = script_item_type_record(g_game_state, *current);

    if (record)
    {
        result = lib_item_catalog_price(record);
    }
    else
    {
        result = 0;
    }

    return 1;
}

s32 func_0023ED60(void* object)
{
    FieldWordWrite424* state = (FieldWordWrite424*)object;

    state->unk424 = 0;
    return 1;
}

/**
 * @brief Store the number of characters in the party as the script result.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::store_party_size(u32 count)
{
    s32 total = 0;
    LibCharacterRecord* record = (LibCharacterRecord*)resident_find_entry(resident_get_entry_table(resident_get_system()), 2);

    for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, record++)
    {
        if (record->stat_limit_type == 0 && record->character_id != 0)
        {
            total++;
        }
    }

    result = total;
    return 1;
}

/**
 * @brief Store an equipped item after validating the equipment checksum.
 * @param equipment Character equipment record.
 * @param slot Slot index, from zero through the slot limit.
 * @param item_id Item ID.
 * @return item_id, or zero for an invalid checksum or slot.
 */
static inline s32 script_set_equipment_item_id(LibCharacterEquipment* equipment, s32 slot, s16 item_id)
{
    if (equipment->equipment_checksum != (equipment->checksum_salt ^ ((equipment->encoded_equipment_ids[1] + equipment->encoded_equipment_ids[2]) ^
                                                                      (equipment->encoded_equipment_ids[3] + equipment->encoded_equipment_ids[0]))))
    {
        return 0;
    }

    if (slot < 0)
    {
        return 0;
    }

    if (slot > (equipment->encoded_slot_limit ^ 0x7E93))
    {
        return 0;
    }

    equipment->encoded_equipment_ids[slot] = item_id ^ 0x7E93;
    equipment->equipment_checksum = equipment->checksum_salt ^ ((equipment->encoded_equipment_ids[1] + equipment->encoded_equipment_ids[2]) ^
                                                                (equipment->encoded_equipment_ids[3] + equipment->encoded_equipment_ids[0]));
    return item_id;
}

/**
 * @brief Find an item allocation by its one-based ID.
 * @param state Game state.
 * @param identifier Allocation ID.
 * @return Allocation, or null when the ID is out of range.
 */
static inline ItemCreationAllocationRecord* script_allocation(LibGameState* state, s16 identifier)
{
    u8 valid = identifier > 0 && identifier < LIB_ALLOCATION_COUNT + 1;

    if (valid)
    {
        return &reinterpret_cast<ItemCreationAllocationRecord*>(state)[identifier - 1];
    }

    return 0;
}

/**
 * @brief Read an equipped item after validating the equipment checksum.
 * @param equipment Character equipment record.
 * @param slot Slot index, from zero through the slot limit.
 * @return Item ID, or zero for an invalid checksum or slot.
 */
static inline s16 script_equipment_item_id(const LibCharacterEquipment* equipment, s32 slot)
{
    if (equipment->equipment_checksum != (equipment->checksum_salt ^ ((equipment->encoded_equipment_ids[1] + equipment->encoded_equipment_ids[2]) ^
                                                                      (equipment->encoded_equipment_ids[3] + equipment->encoded_equipment_ids[0]))))
    {
        return 0;
    }

    if (slot < 0)
    {
        return 0;
    }

    if (slot > (equipment->encoded_slot_limit ^ 0x7E93))
    {
        return 0;
    }

    return equipment->encoded_equipment_ids[slot] ^ 0x7E93;
}

/**
 * @brief Decode how many item slots a character's equipment record has.
 * @param equipment Equipment record.
 * @return The slot count.
 */
static inline s32 script_slot_limit(const LibCharacterEquipment* equipment)
{
    return equipment->encoded_slot_limit ^ 0x7E93;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", equip_item__11FieldScriptFUi);

/** Build and store the receiver's word from its source pair. */
s32 func_0023F900(void* receiver)
{
    FieldSourcePair540* object = (FieldSourcePair540*)receiver;
    u32 first = object->unk540[0];
    u32 second = object->unk540[1];
    object->unk424 = func_00248B10(receiver, first, second);
    return 1;
}

s32 func_0023F940(void* object)
{
    FieldWordWrite424* state = (FieldWordWrite424*)object;

    state->unk424 = 1;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_0023F950);

/**
 * @brief Recover or check the party with the next script word's bits and, when a second word follows, its amount.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::recover_party_command(u32 count)
{
    float value = 0.0f;
    u32 word = *current++;

    if (count > 1)
    {
        value = (s32)*current;
    }

    recover_party(this, word, value);
    return 1;
}

/**
 * @brief Undo save_party: move each saved character back into its party slot, re-equip the party characters without
 * one, restore the settings byte unk21 and revive the party.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::restore_party(u32 count)
{
    if (!party_saved)
    {
        return 1;
    }

    for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++)
    {
        if (this->variables[32 + i] && swap_party_slot(i, this->variables[32 + i]))
        {
            refresh_field_character_state();
        }
    }

    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(table, 2);
    LibCharacterEquipment* equipment = (LibCharacterEquipment*)resident_find_entry(table, 3);

    for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++)
    {
        if (records[i].stat_limit_type == 0 && records[i].character_id != 0 && variables[32 + i] == 0)
        {
            lib_init_character(&records[i], &equipment[i], 0);
        }
    }

    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(table, LIB_ENTRY_SYSTEM_SETTINGS);
    settings->unk21 = unk59c;
    revive_party();
    party_saved = 0;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_002422E0);

#pragma push
#pragma optimization_level 4
/**
 * @brief Swap the party slot's record and equipment with the character's, searching the party first and then the
 * stored reserve.
 * @param slot Party slot to fill.
 * @param character_id Character to move into the slot, 1 to 10.
 * @return 1 when the records were swapped, 0 when the ID is out of range, already in the slot or not found.
 */
s32 FieldScript::swap_party_slot(s32 slot, s32 character_id)
{
    if (character_id <= 0 || character_id > 10)
    {
        return 0;
    }

    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(table, 2);
    LibCharacterEquipment* equipment = (LibCharacterEquipment*)resident_find_entry(table, 3);

    if (records[slot].stat_limit_type == 0 && records[slot].character_id == character_id)
    {
        return 0;
    }

    for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++)
    {
        if (records[i].stat_limit_type == 0 && records[i].character_id == character_id)
        {
            resident_heap_do_nothing();
            memcpy((void*)(EE_SCRATCHPAD + 0xC4), &records[slot], sizeof(LibCharacterRecord));
            memcpy((void*)(EE_SCRATCHPAD + 0x188), &equipment[slot], sizeof(LibCharacterEquipment));
            memcpy(&records[slot], &records[i], sizeof(LibCharacterRecord));
            memcpy(&equipment[slot], &equipment[i], sizeof(LibCharacterEquipment));
            memcpy(&records[i], (void*)(EE_SCRATCHPAD + 0xC4), sizeof(LibCharacterRecord));
            memcpy(&equipment[i], (void*)(EE_SCRATCHPAD + 0x188), sizeof(LibCharacterEquipment));
            return 1;
        }
    }

    FieldRuntimeValues* reserve = (FieldRuntimeValues*)resident_find_entry(table, 4);
    LibCharacterRecord* saved_records = reserve->reserve_records;

    for (s32 i = 0; i < 10; i++)
    {
        if (saved_records[i].stat_limit_type == 0 && saved_records[i].character_id == character_id)
        {
            resident_heap_do_nothing();
            memcpy((void*)(EE_SCRATCHPAD + 0xC4), &records[slot], sizeof(LibCharacterRecord));
            memcpy((void*)(EE_SCRATCHPAD + 0x188), &equipment[slot], sizeof(LibCharacterEquipment));
            memcpy(&records[slot], &saved_records[i], sizeof(LibCharacterRecord));
            // TODO: reserve->reserve_equipment[i] adds the base before the index; only the byte offset adds it after.
            memcpy(&equipment[slot], &((LibCharacterEquipment*)((u8*)reserve + FIELD_RESERVE_EQUIPMENT_OFFSET))[i],
                         sizeof(LibCharacterEquipment));
            memcpy(&saved_records[i], (void*)(EE_SCRATCHPAD + 0xC4), sizeof(LibCharacterRecord));
            memcpy(&((LibCharacterEquipment*)((u8*)reserve + FIELD_RESERVE_EQUIPMENT_OFFSET))[i], (void*)(EE_SCRATCHPAD + 0x188),
                         sizeof(LibCharacterEquipment));
            return 1;
        }
    }

    return 0;
}
#pragma pop

/**
 * @brief Move the character in the second script word into the party slot in the first, refreshing the character
 *        state when they swapped.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::swap_party_character(u32 count)
{
    s32 first = *current++;

    if (swap_party_slot(first, *current))
    {
        refresh_field_character_state();
    }

    return 1;
}

/**
 * @brief Read a character's flags after validating the flags/experience checksum.
 * @param record Character record.
 * @return Decoded flags, or five for an invalid checksum.
 */
static inline s32 character_flags(LibCharacterRecord* record)
{
    if (record->flags_experience_checksum != (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        return 5;
    }

    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Clear the status flags of every regular party character that has one, and give it at least 1 HP and 1 MP.
 */
void FieldScript::revive_party()
{
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(resident_get_entry_table(resident_get_system()), 2);

    for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++)
    {
        LibCharacterRecord* record = &records[i];

        if (record->stat_limit_type != 0 || record->character_id == 0)
        {
            continue;
        }

        if (!(character_flags(record) & 7))
        {
            continue;
        }

        remove_character_flags(&records[i], 7);

        if (character_hp(record) <= 0)
        {
            lower_hp(record, 1);
        }

        if (character_mp(record) <= 0)
        {
            lower_mp(record, 1);
        }
    }
}
#pragma pop

/**
 * @brief Take the character out of the party: reset its stored inventor copies, store it in the first free inventor
 * slot, then, if no active character is left in the first three slots, move character 1 (or the first other active
 * one) into slot 0 and refresh the character state.
 * @param character_id Character to remove.
 */
void FieldScript::remove_from_party(s32 character_id)
{
    if (!character_id)
    {
        return;
    }

    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(table, 2);
    LibCharacterEquipment* equipment = (LibCharacterEquipment*)resident_find_entry(table, 3);

    for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++)
    {
        if (records[i].stat_limit_type == 0 && records[i].character_id == character_id)
        {
            revive_party();
            FieldRuntimeValues* reserve = (FieldRuntimeValues*)resident_find_entry(table, 4);
            s32 free_index = -1;
            LibCharacterRecord* saved_records = reserve->reserve_records;
            LibCharacterEquipment* saved_equipment = (LibCharacterEquipment*)((u8*)reserve + FIELD_RESERVE_EQUIPMENT_OFFSET);

            for (s32 j = 0; j < 10; j++)
            {
                if (saved_records[j].character_id == character_id && saved_records[j].stat_limit_type == 0)
                {
                    lib_init_character(&saved_records[j], &saved_equipment[j], 0);
                }

                if (free_index == -1 && saved_records[j].character_id == 0)
                {
                    free_index = j;
                }
            }

            if (free_index == -1)
            {
                return;
            }

            memcpy(&saved_records[free_index], &records[i], sizeof(LibCharacterRecord));
            memcpy(&saved_equipment[free_index], &equipment[i], sizeof(LibCharacterEquipment));
            lib_init_character(&records[i], &equipment[i], 0);
            break;
        }
    }

    for (s32 i = 0; i < 3; i++)
    {
        if (records[i].stat_limit_type == 0 && records[i].character_id != 0)
        {
            return;
        }
    }

    s32 replacement = 0;
    bool found = false;

    for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++)
    {
        if (records[i].stat_limit_type == 0 && records[i].character_id != 0)
        {
            if (records[i].character_id == 1)
            {
                memcpy(records, &records[i], sizeof(LibCharacterRecord));
                memcpy(equipment, &equipment[i], sizeof(LibCharacterEquipment));
                lib_init_character(&records[i], &equipment[i], 0);
                found = true;
                break;
            }

            if (!replacement)
            {
                replacement = i;
            }
        }
    }

    if (!found)
    {
        memcpy(records, &records[replacement], sizeof(LibCharacterRecord));
        memcpy(equipment, &equipment[replacement], sizeof(LibCharacterEquipment));
        lib_init_character(&records[replacement], &equipment[replacement], 0);
    }

    refresh_field_character_state();
}

/**
 * @brief Take the character in the next script word (1 to 10) out of the party and of the inventor list.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::remove_character_from_party(u32 count)
{
    s32 character_id = *current;

    if (character_id <= 0 || character_id > 10)
    {
        return 1;
    }

    remove_from_party(character_id);
    script_set_inventor_contract(party_inventor_id(character_id), LIB_INVENTOR_NOT_MET);
    return 1;
}

/**
 * @brief Add the character to the first free party slot, restoring its stored reserve record when there is one or
 * setting it up fresh otherwise, then refresh the character state if the first three slots changed.
 * @param character_id Character to add.
 */
void FieldScript::add_to_party(s32 character_id)
{
    LibCharacterRecord* records;
    s32 free_index;
    FieldRuntimeValues* reserve;
    s32 i;
    s32* previous;
    ResidentEntryTable* table;
    LibCharacterEquipment* equipment;
    s32 party[3];
    LibCharacterRecord* saved_records;
    bool changed;

    table = resident_get_entry_table(resident_get_system());
    records = (LibCharacterRecord*)resident_find_entry(table, 2);
    free_index = -1;

    for (s32 index = 0; index < LIB_CHARACTER_RECORD_COUNT; index++)
    {
        if (records[index].stat_limit_type == 0 && records[index].character_id == character_id)
        {
            return;
        }

        if (free_index == -1 && records[index].character_id == 0)
        {
            free_index = index;
        }
    }

    if (free_index == -1)
    {
        return;
    }

    equipment = (LibCharacterEquipment*)resident_find_entry(table, 3);
    previous = party;
    party[0] = records[0].character_id;
    party[1] = records[1].character_id;
    party[2] = records[2].character_id;
    reserve = (FieldRuntimeValues*)resident_find_entry(table, 4);
    saved_records = reserve->reserve_records;

    for (i = 0; i < 10; i++)
    {
        if (saved_records[i].character_id == character_id && saved_records[i].stat_limit_type == 0)
        {
            LibCharacterRecord* record = &saved_records[i];
            memcpy(&records[free_index], record, sizeof(LibCharacterRecord));
            LibCharacterEquipment* saved_equipment = &((LibCharacterEquipment*)((u8*)reserve + FIELD_RESERVE_EQUIPMENT_OFFSET))[i];
            memcpy(&equipment[free_index], saved_equipment, sizeof(LibCharacterEquipment));
            lib_init_character(record, saved_equipment, 0);
            break;
        }
    }

    if (records[free_index].character_id != character_id)
    {
        lib_init_character(&records[free_index], &equipment[free_index], character_id);
    }

    changed = false;

    for (i = 0; i < 3; i++)
    {
        if (*previous != records[i].character_id && records[i].character_id != 0)
        {
            changed = true;
        }

        previous++;
    }

    if (changed)
    {
        refresh_field_character_state();
    }
}

/**
 * @brief Add the character in the next script word (1 to 10) to the party and make them a party member inventor.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::add_character_to_party(u32 count)
{
    s32 character_id = *current;

    if (character_id <= 0 || character_id > 10)
    {
        return 1;
    }

    add_to_party(character_id);
    script_set_inventor_contract(party_inventor_id(character_id), LIB_INVENTOR_PARTY_MEMBER);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00243270);

/**
 * @brief Store whether the character in the next script word is in the party as the script result.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::is_character_in_party(u32 count)
{
    s32 character_id = *current;
    LibCharacterRecord* record = (LibCharacterRecord*)resident_find_entry(resident_get_entry_table(resident_get_system()), 2);

    result = 0;

    for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, record++)
    {
        if (record->stat_limit_type == 0 && character_id == record->character_id)
        {
            result = 1;
            break;
        }
    }

    return 1;
}

/**
 * @brief Add a signed amount to a settings grid cell and store the new value as the script result.
 *
 * The next word holds the column in its low byte and the row in the byte above; the word after it holds the amount as
 * a float.
 * @param count Number of command operand words.
 * @return One, or zero when the settings are missing.
 */
s32 FieldScript::add_relationship_value(u32 count)
{
    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS);

    if (!settings)
    {
        delay = 1.0f;
        return 0;
    }

    u8 column = *current;
    u32 word = *current++;
    u8 row = word >> 8;
    s32 amount = (s8)*(float*)current;

    lib_set_relationship(settings, row, column, lib_get_relationship(settings, row, column) + amount);
    result = lib_get_relationship(settings, row, column);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00243550);

/** Initialize the receiver, then process it through the shared owner. */
void func_002435F0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

s32 func_00243620(void* object)
{
    return 9;
}

void func_00243630(void* object, u32 value)
{
    FieldFlagWord29* state = (FieldFlagWord29*)object;

    state->unk29_0 = 1;
    state->unk1c = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00243650);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00243870);

/** Reset the receiver's word, initialize it, then process it through the shared owner. */
void func_00243AE0(void* object)
{
    FieldWordState250* state = (FieldWordState250*)object;
    func_002656C0(object);
    state->unk250 = 0;
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00243B20);

s32 func_00243B30(void* object)
{
    return 1;
}

s32 func_00243B40(void* object)
{
    return 1;
}

s32 func_00243B50(void* object)
{
    return 1;
}

s32 func_00243B60(void* object)
{
    return 1;
}

s32 func_00243B70(void* object)
{
    return 1;
}

s32 func_00243B80(void* object)
{
    return 1;
}

s32 func_00243B90(void* object)
{
    return 1;
}

s32 func_00243BA0(void* object)
{
    return 1;
}

/** @brief Destroy the object. */
FieldChangeRequest::~FieldChangeRequest()
{
}

/** Initialize the receiver, then process it through the shared owner. */
void func_00243C40(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", func_00243C70);

bool remove_context_loaders();

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00234310", __ct__18FieldChangeRequestFii);

/**
 * @brief Switch the event camera with the next script word when its low nibble is 0 or 1, otherwise store whether
 * the event mode is on as the script result.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 FieldScript::event_camera_command(u32 count)
{
    s32 word = *current;

    if ((word & 0xF) < 2)
    {
        set_event_camera(word);
    }
    else
    {
        result = event_active;
    }

    return 1;
}

void func_00244220(FieldFlagState4C0* object, u32 value)
{
    object->unk4c0_0 = (value & 1) != 0;
}

s32 func_00244240(void* object)
{
    return 1;
}

s32 func_00244250(void* object)
{
    return 1;
}

s32 func_00244260(void* object)
{
    return 1;
}

s32 func_00244270(void* object)
{
    return 1;
}

s32 func_00244280(void* object)
{
    return 1;
}

s32 func_00244290(void* object)
{
    return 1;
}

s32 func_002442A0(void* object)
{
    return 1;
}

s32 func_002442B0(void* object)
{
    return 1;
}

s32 func_002442C0(void* object)
{
    return 1;
}

s32 func_002442D0(void* object)
{
    return 1;
}

s32 func_002442E0(void* object)
{
    return 1;
}

s32 func_002442F0(void* object)
{
    return 1;
}

s32 func_00244300(void* object)
{
    return 1;
}
