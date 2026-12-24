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
#include "overlays/1070-00/debug_build.h"

extern const char D_3364E8[];

void func_462CF0(void);

/** Partial target with two observed float fields and an update byte. */
typedef struct FieldFloatPairTarget24
{
    u8 unk00[0x24];
    float unk24;
    float unk28;
    u8 unk2c[0x14];
    u8 unk40;
} FieldFloatPairTarget24;

/** Partial receiver with an optional mutable target at offset 0x30. */
typedef struct FieldFloatPairOwner30
{
    u8 unk00[0x30];
    FieldFloatPairTarget24* unk30;
} FieldFloatPairOwner30;

void func_002ED110(const void* object, float first, float second)
{
    const FieldFloatPairOwner30* state = (const FieldFloatPairOwner30*)object;
    FieldFloatPairTarget24* target = state->unk30;

    if (target != 0)
    {
        target->unk24 = first;
        target->unk28 = second;
        target->unk40 = 1;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/resource_widgets", func_002ED140);

/** @brief Destroy the panel. */
FieldBevelPanel::~FieldBevelPanel()
{
}

/**
 * @brief Start the panel empty in a container.
 * @param parent Container the panel draws in.
 * @param with_bevel Nonzero to draw the bevel edges.
 */
FieldBevelPanel::FieldBevelPanel(LibContainer* parent, u8 with_bevel)
{
    height = 0;
    width = 0;
    y = 0;
    x = 0;
    // TODO: The container is cleared before it is set; maybe the first five words were a cleared block of their own.
    container = 0;
    container = parent;
    fill = 0;
    light_level = 0;
    dark_level = 0;
    edge_colors.values[0] = 0;
    edge_colors.values[1] = 0;
    edge_colors.values[2] = 0;
    edge_colors.values[3] = 0;
    bevelled = with_bevel;
    edge_alpha = 40.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/resource_widgets", func_002ED960);

void func_002EDBA0(void* object)
{
    ((u8*)object)[0x40] = 1;
}

/**
 * @brief Set the resource record and optionally its texture layout, then request a refresh.
 * @param object Resource drawing widget.
 * @param record Resource record to store.
 * @param format Texture layout to copy, or null to keep the current one.
 */
static inline void set_resource_record(LibImageWidget* object, FieldResourceRecord* record,
                                      const LibImageFormat* format)
{
    object->source = record;

    if (format != 0)
    {
        object->format.texture_base = format->texture_base;
        object->format.clut_base = format->clut_base;
        object->format.buffer_width = format->buffer_width;
        object->format.pixel_format = format->pixel_format;
        object->format.width_log2 = format->width_log2;
        object->format.height_log2 = format->height_log2;
    }

    object->start_frame = 0;
    object->reload_pending = 1;
    object->needs_redraw = 1;
}

/**
 * @brief Replace the image, record and slot that are given, then flag the image as changed.
 * @param image Image allocation, or null to keep the current one.
 * @param record Resource record, or null to keep the current one.
 * @param slot Allocation slot, or zero to keep the current one.
 */
void FieldImageResourceWidget::replace_image(void* image, FieldResourceRecord* record, u32 slot)
{
    if (image != 0)
    {
        image_buffer = image;
    }

    if (record != 0)
    {
        resource_record = record;
    }

    if (slot != 0)
    {
        image_slot = slot;
    }

    if (image_buffer != 0 && record != 0)
    {
        set_resource_record(this, resource_record, &loaded_format);
    }

    image_changed = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/resource_widgets", func_002EDC60);

void func_002EE2B0(void* object)
{
    *(u8*)((u8*)object + 0x40) = 1;
    func_462CF0();
}

void func_002EE2D0(FieldResetStateCC* object)
{
    object->unkcc = 0;
    object->unkd0 = 0;
    object->unk108 = 0;
    object->unk10c = 0;
    object->unk10e = 0;
    object->unk110 = 0;
    object->unk111 = 0;
    object->unk112 = 0;
    object->unk113 = 0;
    object->unk114 = 0;
}

/**
 * @brief Initialize the resource drawing storage, record and position.
 * @param x Horizontal coordinate.
 * @param y Vertical coordinate.
 * @param record Resource record to display.
 * @return One on success, or zero if the drawing storage cannot be initialized.
 */
s32 FieldImageResourceWidget::init_image_display(float x, float y, FieldResourceRecord* record)
{
    rect.x = x;
    rect.y = y;

    if (lib_allocate_drawing_storage(&unk40, 56) == 0)
    {
        func_115C20(35, D_3364E8, 0xff98, 0, 0, 0, 0);
        return 0;
    }

    display_chunk = 0;
    resource_record = record;
    source = record;
    format.texture_base = loaded_format.texture_base;
    format.clut_base = loaded_format.clut_base;
    format.buffer_width = loaded_format.buffer_width;
    format.pixel_format = loaded_format.pixel_format;
    format.width_log2 = loaded_format.width_log2;
    format.height_log2 = loaded_format.height_log2;
    reload_pending = 1;
    depth_offset = 6;
    active = 1;

    if (image_buffer == 0 && record == 0)
    {
        packet_ready = 0;
    }
    else
    {
        set_resource_record(this, resource_record, &loaded_format);
        packet_ready = 1;
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/resource_widgets", func_002EE450);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/resource_widgets", func_002EE4C0);
