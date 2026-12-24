#include "include_asm.h"
#include "overlays/1070-00/text_002E55F0.h"
#include "overlays/1070-00/text_002649B0.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1067-00/list_window.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/1067-00/text_transform.h"
#include "vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/script_object.h"
#include "main/resident_data.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/camera_context.h"
#include "main/sound.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_windows.h"
#include "overlays/lib/color_fade.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/cequip/cequip.h"
#include "overlays/cstatus/text.h"
#include "overlays/cskill/text.h"
#include "overlays/citem/citem.h"
#include "overlays/cconfig/config_controller.h"
#include "overlays/cmc/cmc.h"
#include "overlays/ctactics/ctactics.h"
#include "overlays/cshop/cshop.h"
#include "overlays/citemcreation/item_creation_state.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/text_marker.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/model_entries.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/tooltip_frame.h"
#include "gs.h"
#include "overlays/1067-00/status_damage.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "overlays/lib/depth_of_field.h"
#include "main/sound_set.h"
#include "main/utility.h"
#include "overlays/1067-00/row_containers.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/1067-00/music_loader.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/field_sounds.h"
#include "sdk/main/libkernl_00121940.h"

s32 func_002F03C0(void* object)
{
    return 4;
}

/**
 * @brief Point a resource widget at an image and frame and request a refresh.
 * @param widget Resource widget.
 * @param source Image source.
 * @param format Drawing format to copy.
 * @param frame Animation frame.
 */
static inline void set_widget_image(LibImageWidget* widget, void* source, const LibImageFormat* format,
                                    u32 frame)
{
    widget->source = source;
    widget->format.texture_base = format->texture_base;
    widget->format.clut_base = format->clut_base;
    widget->format.buffer_width = format->buffer_width;
    widget->format.pixel_format = format->pixel_format;
    widget->format.width_log2 = format->width_log2;
    widget->format.height_log2 = format->height_log2;
    widget->start_frame = frame;
    widget->reload_pending = 1;
    widget->needs_redraw = 1;
}

extern u8 D_30EC50[];

/**
 * @brief Point every widget that wants it at the table entry's image.
 * @param arg Packed image table; nothing changes while the object is inactive or the table has no data.
 */
void FieldStatusPanel::on_notify(void* arg)
{
    LibImageFormat format;

    if (!active)
    {
        return;
    }

    if (!static_cast<FieldImageUploadBatch*>(arg)->unpack_entry(entry_index, &format))
    {
        return;
    }

    for (s32 i = 0; i < STATUS_NOTICE_COUNT; i++)
    {
        if (widgets[i]->enabled)
        {
            set_widget_image(widgets[i], D_30EC50, &format, i);
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/status_damage", deactivate_and_release__FP16FieldStatusPanel);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/status_damage", func_002F0590);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/status_damage", func_002F17F0);

/** @brief Clear the attached resources, detach the object and delete it. */
void FieldStatusPanel::release()
{
    release_status_widgets();
    lib_object_detach_owner(this);
    delete this;
}

/** @brief Destroy the object. */
FieldStatusPanel::~FieldStatusPanel()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/status_damage", func_002F1A50);

void func_002F2080(FieldByteFlags70* object)
{
    object->unk70_2 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/status_damage", func_002F20A0);
