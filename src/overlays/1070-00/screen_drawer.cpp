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

extern u8 D_173ED0[];

extern void* D_001B6620;

void func_121E80(void* owner, void* object);

void func_43AC90(void* object);

/** Partial initialized object with its table pointer at offset 0x10. */
struct FieldStateTableAt10
{
    u32 unk00;
    u32 unk04;
    u8 unk08;
    u8 unk09;
    u8 unk0a[2];
    u32 unk0c;
    void* table;
};

void func_4EABF0(void);

extern FieldMenuRuntime* g_menu_runtime;

/** @brief Delete the display. */
FieldMenuDisplay::~FieldMenuDisplay()
{
    if (display)
    {
        delete display;
        display = 0;
    }
}

void* func_002B5C80(void* object)
{
    FieldStateTableAt10* state = (FieldStateTableAt10*)object;
    state->table = D_173ED0;
    state->unk00 = 0;
    state->unk04 = 0;
    state->unk08 = 0;
    state->unk09 = 0;
    state->unk0c = 0;
    return object;
}

void func_002B5CB0(FieldFourValueState48* object, s32 first, s32 second, s32 third, s32 fourth)
{
    object->unk44 = 1;
    object->unk48 = first;
    object->unk4c = second;
    object->unk50 = third;
    object->unk54 = fourth;
}

void func_002B5CD0(void)
{
    func_4EABF0();
}

/** @brief Mark the window pending and submit its packet for DMA notification. */
void FieldStatusGauges::render()
{
    dma_pending = 1;

    if (FieldStatusGaugeBuilder::gs_packet != 0)
    {
        resident_packet_submit(FieldStatusGaugeBuilder::gs_packet, static_cast<LibDmaCallbacks*>(this));
    }
}

/**
 * @brief Update the transform while open; when its geometry is dirty, move it in front of its container.
 * @param first Nonzero to update.
 * @param second Nonzero marks the geometry dirty.
 * @param third Unused.
 */
void FieldStatusGauges::update_and_draw(bool first, bool second, bool third)
{
    if (closed)
    {
        return;
    }

    packet_built = 0;

    if (!first)
    {
        return;
    }

    if (second)
    {
        geometry_dirty = 1;
    }

    if (geometry_dirty)
    {
        draw_depth = 0xFFFFFE - (parent_container->unka0 << 4);
        draw_packet(0, draw_depth, 128.0f);
    }

    packet_built = 1;
}

/**
 * @brief Initialize the transform at the origin with its codes and depth.
 * @param code Transform code.
 * @param first First transform value.
 * @param second Second transform value.
 * @param x Unused first coordinate.
 * @param y Unused second coordinate.
 * @param z Third coordinate.
 * @return One.
 */
s32 FieldStatusGauges::init_at_origin(s32 code, u32 first, u32 second, float x, float y, float z)
{
    type_id = 0x6002;
    translation.x = 0.0f;
    translation.y = 0.0f;
    translation.z = 0.0f;
    translation.w = 1.0f;
    set_codes_and_z(code, first, z, second, 0);
    unkb4 = 0;
    unkb8 = 0;
    return 1;
}

/**
 * @brief Mark the receiver active, initialize it, and pass it to the owner.
 * @param object Receiver to initialize and process.
 */
void func_002B5E20(void* object)
{
    ((u8*)object)[0x11C] = 1;
    func_43AC90(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/screen_drawer", __dt__17FieldStatusGaugesFv);

/** @brief Start open, with the packet drawer cleared. */
FieldStatusGauges::FieldStatusGauges()
{
    closed = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/screen_drawer", func_002B5FA0);

/**
 * @brief Rebuild the packet: the contents, clipped to the scissor rectangle when one is set.
 * @param first Draw flag; unused.
 * @param depth Draw depth; unused.
 * @param value Draw value; unused.
 */
void FieldStatusGaugeBuilder::draw_packet(u32 first, u32 depth, float value)
{
    FieldGsPacket* packet = gs_packet;

    if (packet == 0)
    {
        return;
    }

    resident_packet_rewind(packet);
    packet->unk15 = 0;
    resident_packet_set_alpha_2(packet, g_normal_blend_alpha[0]);

    if (scissor_enabled)
    {
        ResidentGsRegisterWrite* write = reinterpret_cast<ResidentGsRegisterWrite*>(resident_packet_reserve(packet, 0));
        write->tag.tag = GIF_TAG_NREG(1) | 1;
        write->tag.registers = 0;
        write->tag.fields.register0 = GIF_REGISTER_AD;
        FieldRuntime* runtime = g_field_runtime;
        // TODO: Only the separate divide gets the 16.0f after the scale load; I don't know why scale_y doesn't
        // need it too.
        float scale_x = runtime->screen_scale_x;
        scale_x /= 16.0f;
        s32 x = scissor_x;
        s32 y = scissor_y;
        s32 x1 = scale_x * (x + scissor_width);
        s32 x0 = scale_x * x;
        float scale_y = runtime->screen_scale_y / 16.0f;
        s32 y0 = scale_y * y;
        s32 y1 = scale_y * (y + scissor_height);
        write->data = (s64)(x0 | (x1 << 16)) | ((s64)y0 << 32) | ((s64)y1 << 48);
        write->address = GS_REGISTER_SCISSOR_2;
        resident_packet_align_cursor(gs_packet, reinterpret_cast<u8*>(write + 1));
    }

    draw_gauges();

    if (scissor_enabled)
    {
        ResidentGsRegisterWrite* write = reinterpret_cast<ResidentGsRegisterWrite*>(resident_packet_reserve(packet, 0));
        write->tag.tag = GIF_TAG_NREG(1) | 1;
        write->tag.registers = 0;
        write->tag.fields.register0 = GIF_REGISTER_AD;
        write->data = ((u64)448 << 48) | (640 << 16);
        write->address = GS_REGISTER_SCISSOR_2;
        resident_packet_align_cursor(gs_packet, reinterpret_cast<u8*>(write + 1));
    }
}

void func_002B6BC0(FieldFloatPair30* object, float first, float second)
{
    object->unk30 = first;
    object->unk34 = second;
}

/**
 * @brief Pick the party member whose gauges are drawn and take the screen bounds from the display.
 * @param id Character id; zero is rejected.
 * @param x Unused.
 * @param y Unused.
 * @return True when the character was accepted.
 */
bool FieldStatusGaugeBuilder::set_gauge_character(u16 id, float x, float y)
{
    if (id == 0)
    {
        return false;
    }

    character_id = id;
    party_records = g_menu_runtime->characters;
    LibDisplay* display = g_display;
    screen_left = GS_COORDINATE_CENTRE - display->display_area.width / 2;
    screen_top = GS_COORDINATE_CENTRE - display->display_area.height / 2;
    screen_right = GS_COORDINATE_CENTRE + display->display_area.width / 2;
    screen_bottom = GS_COORDINATE_CENTRE + display->display_area.height / 2;
    return true;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/screen_drawer", func_002B6C80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/screen_drawer", func_002B6CE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/screen_drawer", func_002B6CF0);
