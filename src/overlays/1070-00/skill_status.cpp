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

/** Partial LibWidget panel with vtable D_159FE0 in main data. */
class SkillStatusPanel : public LibWidget
{
public:
    /** @brief Release the widget storage and destroy its base. */
    virtual ~SkillStatusPanel()
    {
    }

    /** @brief Draw the panel rectangle with a two-pixel border, building the packet once. */
    virtual void draw();

    LibStorageBlock0C storage;
};

/** Partial LibTextWidget text widget with vtable D_15A010 in main data. */
class SkillStatusText : public LibTextWidget
{
public:
    /** @brief Destroy the object. */
    virtual ~SkillStatusText();

    /** @brief Build the text packet once while there is text; without text, mark it unbuilt. */
    virtual void draw();
};

/** Fading container with an embedded panel and text widget, with vtable D_159F20 in main data. */
class SkillStatusAttachment : public LibContainer
{
public:
    /** @brief Release the embedded widgets and container. */
    virtual ~SkillStatusAttachment();

    /**
     * @brief Allocate drawing storage and attach the embedded widgets.
     * @return One on success, or zero on failure.
     */
    u8 initialize();

    /** @brief While fading in, raise the alpha to opaque over one second. */
    virtual void update_state();

    u32 resource_source;
    SkillStatusPanel panel;
    u8 unk140[4];
    SkillStatusText text;
    u16 fade_state;
};

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/skill_status", __dt__21SkillStatusAttachmentFv);

static const float OPAQUE_ALPHA = 128.0f;

enum SkillStatusFade
{
    SKILL_STATUS_STILL = 0,
    SKILL_STATUS_FADING_IN = 1
};

/** @brief While fading in, raise the alpha to opaque over one second. */
void SkillStatusAttachment::update_state()
{
    if (fade_state == SKILL_STATUS_FADING_IN)
    {
        alpha += OPAQUE_ALPHA * g_field_runtime->rate;

        if (alpha >= OPAQUE_ALPHA)
        {
            alpha = OPAQUE_ALPHA;
            fade_state = SKILL_STATUS_STILL;
        }

        geometry_dirty = 1;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/skill_status", func_002B8BF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/skill_status", draw__16SkillStatusPanelFv);

/** @brief Build the text packet once while there is text; without text, mark it unbuilt. */
void SkillStatusText::draw()
{
    if (unk100 == 0)
    {
        packet_ready = 0;
        return;
    }

    if (packet_ready == 0)
    {
        resident_heap_do_nothing();
        layout_text();
        draw_records(reinterpret_cast<LibDrawRecord*>(unk70), record_count);
        packet_ready = 1;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/skill_status", func_002B9080);

/** @brief Destroy the object. */
SkillStatusText::~SkillStatusText()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/skill_status", func_002B9150);
