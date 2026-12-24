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

extern void* D_001B6620;

void func_121E80(void* owner, void* object);

void func_002B5200(void* object, u16 value);

void func_4F4740(void* object, u32 value, u32 flags);

extern void* g_quaternion_curve_track_pool;

/** Partial callback interface with a method at offset 0x58. */
class FieldCallbackDispatch58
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

    virtual void callback(u32 first, u32 second);
};

FieldDisplayModeRequest::~FieldDisplayModeRequest()
{
}

s32 func_002B5150(void* object)
{
    return 9;
}

void func_002B5160(void* object)
{
    func_121E80(D_001B6620, object);
}

/** Receiver fields passed to func_002B5200. */
struct FieldCallbackInput5180
{
    u8 unk00[0x14];
    void* state;
    u16 value;
};

/**
 * @brief Update the receiver's state and invoke its callback.
 * @param object Receiver providing the state and callback fields.
 */
void func_002B5180(FieldCallbackInput5180* object)
{
    func_002B5200(object->state, object->value);
    ((FieldCallbackDispatch58*)object)->slot10();
}

/**
 * @brief Apply a shared update when its optional state is present.
 * @param object Receiver retained by the callback signature.
 * @param value Value forwarded to the shared update.
 * @return One when the shared state exists, otherwise zero.
 */
s32 func_002B51C0(void* object, u32 value)
{
    if (g_quaternion_curve_track_pool == 0) {
        return 0;
    }

    func_4F4740(g_quaternion_curve_track_pool, value, 0);
    return 1;
}

extern FieldMenuRuntime* g_menu_runtime;

/**
 * @brief Enter or leave the display mode: mode 0 starts it and opens the menu runtime; mode 1 releases the display and
 * the screen text, reloads the field resources and points the runtime back at the script's character names.
 * @param object FieldMenuDisplay owner.
 * @param mode 0 to start, 1 to finish.
 */
void set_display_mode(void* object, u16 mode)
{
    FieldMenuDisplay* owner = static_cast<FieldMenuDisplay*>(object);

    switch (mode)
    {
    case 0:
        owner->mode_done = owner->enter_menu_display();

        if (owner->mode_done)
        {
            owner->menu_display_ready = 1;
        }

        g_menu_runtime->owner->fit_display();
        break;
    case 1:
        if (owner->display)
        {
            delete owner->display;
            owner->display = 0;
        }

        if (g_screen_text)
        {
            delete g_screen_text;
            g_screen_text = 0;
        }

        void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->resident_heap);
        rebuild_field_display(g_field_context_ref->context, 0, 0x7F000000);
        resident_exchange_allocation_heap(heap);
        owner->mode_done = 1;

        if (g_field_context_ref->context->script)
        {
            g_field_runtime->character_names = g_field_context_ref->context->script;
        }

        break;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_screen", func_002B5340);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_screen", enter_menu_display__16FieldMenuDisplayFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_screen", func_002B5A80);
