#include "include_asm.h"
#include "overlays/1070-00/text_002B4F20.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/boot/title_menu.h"
#include "overlays/1067-00/ray_sphere_vu0.h"
#include "overlays/1067-00/segment_closest_vu0.h"
#include "overlays/1067-00/tangent_vu0.h"
#include "overlays/1067-00/hp_mp_gauge.h"
#include "overlays/1067-00/arc_effect.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/target_shapes.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/camera_context.h"
#include "main/utility.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/corner_boxes.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/lib/counted_list.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/plane_intersect_vu0.h"
#include "overlays/1067-00/project_triangle_vu0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/1067-00/point_velocity_vu0.h"
#include "overlays/1067-00/triangle_plane_vu0.h"
#include "ee.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/model_entries.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/rigid_step_vu0.h"
#include "overlays/1067-00/triangle_overlap_vu0.h"
#include "overlays/1067-00/segment_midpoint_vu0.h"
#include "overlays/1067-00/contact_impulse_vu0.h"
#include "overlays/1067-00/rigid_integrate_vu0.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/dust_effect.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/1067-00/menu_screen.h"
#include "main/main.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/render_channels.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/lib.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/camera.h"
#include "gs.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/skill_status.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "main/heap.h"
#include "overlays/lib/tooltip_frame.h"
#include "overlays/1067-00/screen_drawer.h"
#include "overlays/1067-00/screen_transitions.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/experience_table.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/buffer_slots.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/1067-00/menu_manager.h"

extern u8 D_335C88[];

extern u8 D_335C90[];

extern FieldContextRef* D_001B64B0;

extern void* D_001B6620;

void func_121E80(void* owner, void* object);

void func_139C10(void* context, const void* table, ...);

void func_002BB300(void* context, u32 first, u32 second, void* object);

/** Partial receiver with a value at 0x18 and result word at 0x1C. */
struct FieldLookupState18
{
    u8 unk00[0x18];
    void* value;
    u32 result;
};

void func_4EABF0(void);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug", func_002BAC00);

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002BAC90(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

s16 func_002BACC0(void* object)
{
    return *(s16*)((u8*)object + 0x14);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug", func_002BACD0);

/**
 * @brief Pass the shared context field and constants to the receiver helper.
 * @param object Receiver passed as the helper's final argument.
 */
void func_002BAE90(void* object)
{
    func_002BB300(D_001B64B0->context->unke4, 1, 3, object);
}

void func_002BAEC0(void* object, void* context)
{
    FieldLookupState18* state = (FieldLookupState18*)object;
    func_139C10(context, D_335C88, state->value, &state->result);
}

struct FieldLookupState24
{
    u8 unk00[0x18];
    void* first;
    void* second;
    void* third;
};

/**
 * @brief Look up a field using three values stored on the receiver.
 * @param object Receiver holding the lookup values at offsets 0x18 through 0x20.
 * @param context Context passed to the lookup helper.
 */
void func_002BAEF0(FieldLookupState24* object, void* context)
{
    func_139C10(context, D_335C90, object->first, object->second, object->third);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug", func_002BAF30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug", func_002BAFB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug", func_002BB090);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug", func_002BB0E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug", func_002BB270);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug", func_002BB300);

void func_002BB490(void)
{
    func_4EABF0();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug", func_002BB4B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug", func_002BB500);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug", func_002BB6A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug", func_002BDA30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug", func_002BE640);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug", func_002BE6B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug", func_002BE790);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug", func_002BE8F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug", func_002BEDA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug", func_002BEE40);

s32 func_002BEEE0(void* object)
{
    return 2;
}

void func_002BEEF0(void* object)
{
    ((u8*)object)[0x60] = 10;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/debug", func_002BEF00);
