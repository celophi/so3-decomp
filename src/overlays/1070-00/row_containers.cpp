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

void func_494D80(void* object);

extern u8 D_179D40[];

void func_4EABF0(void);

void func_002EE900(void* object)
{
}

void func_002EE910(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", func_002EE920);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", func_002EE9B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", func_002EEDF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", destroy__23FieldFadingRowContainerFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", func_002EEFE0);

/** @brief Destroy the aggregate and the container. */
LibAggregateContainer::~LibAggregateContainer()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", func_002EF210);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", func_002EF280);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", func_002EF360);

void* func_002EF540(void* object)
{
    func_494D80(object);
    *(void**)object = D_179D40;
    *(u32*)((u8*)object + 0x44) = 0;
    *((u8*)object + 0x3C) = 3;
    return object;
}

/** Container registry: the banners register here. */
struct FieldContainerRegistry
{
    u8 unk00[0x20];
    LibContainer* banners[32];
};

extern FieldContainerRegistry* g_container_registry;

/** Container with a panel that can be fitted around a line of text (a banner); it runs its own alpha fade. */
class FieldTextBanner : public LibContainer
{
public:
    /** @brief Initialize the container and its panel, add the banner to the registry and clear the fade. */
    FieldTextBanner();

    /** @brief Destroy the panel and the container. */
    virtual ~FieldTextBanner();

    /** @brief Remove the banner from the registry and queue it for release. */
    virtual void destroy();

    // TODO: what the banner does once it has faded out is unknown; nothing in this unit defines it.
    /** @brief Called when a fade-out reaches zero alpha. */
    virtual void on_faded_out();

    /**
     * @brief Place the container and create its panel, then store the supplied value.
     * @param value Word to store after panel setup succeeds.
     * @param mode Signed byte passed to the container transform setup.
     * @param transform Third transform setup argument.
     * @param x Container horizontal position.
     * @param y Container vertical position.
     * @param width Panel width.
     * @param height Panel height.
     * @return One on panel setup success, otherwise zero.
     */
    s32 init_banner(u32 value, s8 mode, s32 transform, float x, float y, float width, float height);

    /**
     * @brief Step the running fade by 16 alpha per frame tick and apply the new alpha.
     * @return One while a fade is running, otherwise zero.
     */
    s32 step_fade();

    LibPanel panel;
    u32 unk184;
    float fade_alpha;
    float target_alpha;
    u8 fading_to_target : 1;
    u8 fading_in : 1;
    u8 fading_out : 1;
    u8 unused_bits : 5;
};

/**
 * @brief Step the running fade by 16 alpha per frame tick and apply the new alpha.
 * @return One while a fade is running, otherwise zero.
 */
s32 FieldTextBanner::step_fade()
{
    if (fading_to_target)
    {
        fade_alpha -= 16.0f * g_frame_ticks;

        if (fade_alpha <= target_alpha)
        {
            fade_alpha = target_alpha;
            fading_to_target = 0;

            if (target_alpha == 0.0f)
            {
                visible = 0;
            }
        }

        alpha = fade_alpha;
        geometry_dirty = 1;
        return 1;
    }

    if (fading_in)
    {
        fade_alpha += 16.0f * g_frame_ticks;

        if (!(fade_alpha < 128.0f))
        {
            fade_alpha = 128.0f;
            fading_in = 0;
        }

        alpha = fade_alpha;
        geometry_dirty = 1;
        return 1;
    }

    if (fading_out)
    {
        fade_alpha -= 16.0f * g_frame_ticks;

        if (fade_alpha <= 0.0f)
        {
            fade_alpha = 0.0f;
            on_faded_out();
        }

        alpha = fade_alpha;
        geometry_dirty = 1;
        return 1;
    }

    return 0;
}

/** @brief Remove the banner from the registry and queue it for release. */
void FieldTextBanner::destroy()
{
    FieldContainerRegistry* registry = g_container_registry;

    if (registry != 0)
    {
        for (s32 i = 0; i < 32; i++)
        {
            if (registry->banners[i] == this)
            {
                registry->banners[i] = 0;
                break;
            }
        }
    }

    LibCallbackTransform::destroy();
}

/** @brief Initialize the container and its panel, add the banner to the registry and clear the fade. */
FieldTextBanner::FieldTextBanner()
{
    type_id = 0x400E;
    FieldContainerRegistry* registry = g_container_registry;

    if (registry != 0)
    {
        for (s32 i = 0; i < 32; i++)
        {
            if (registry->banners[i] == 0)
            {
                registry->banners[i] = this;
                break;
            }
        }
    }

    fading_to_target = 0;
    fading_in = 0;
    fading_out = 0;
    target_alpha = 0;
}

/**
 * @brief Place the container and create its panel, then store the supplied value.
 * @param value Word to store after panel setup succeeds.
 * @param mode Signed byte passed to the container transform setup.
 * @param transform Third transform setup argument.
 * @param x Container horizontal position.
 * @param y Container vertical position.
 * @param width Panel width.
 * @param height Panel height.
 * @return One on panel setup success, otherwise zero.
 */
s32 FieldTextBanner::init_banner(u32 value, s8 mode, s32 transform, float x, float y, float width, float height)
{
    lib_container_init(this, mode, x, y, 9, 0.0f, transform);
    type_id = 0x400E;

    if (lib_panel_init_rectangle(&panel, 0, 0.0f, 0.0f, width, height, 88.0f) == 0)
    {
        return 0;
    }

    panel.enabled = 1;
    lib_container_attach_widget(this, &panel);
    unk184 = value;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", func_002EF980);

void func_002EFA60(void* object)
{
}

s32 func_002EFA70(const FieldResourceSlots* object, s32 index, FieldResourceStateValues* output)
{
    if ((object->unk12ac & 0x1) == 0)
    {
        return 0;
    }

    u64 first = object->unk10a8[index].unk00;
    u64 second = object->unk10a8[index].unk08;
    output->unk04 = (first >> 14) & 0x3F;
    output->unk05 = (first >> 20) & 0x3F;
    output->unk06 = (first >> 26) & 0xF;
    output->unk07 = (first >> 30) & 0xF;
    output->unk00 = first & 0x3FFF;
    output->unk02 = (second >> 37) & 0x3FFF;
    return 1;
}

s32 func_002EFAF0(FieldResourceSlots* object, void* resource, void* target)
{
    for (s32 index = 0; index < 16; index++)
    {
        if (object->unk10a8[index].unk10 == 0)
        {
            object->unk10a8[index].unk10 = resource;
            object->unk10a8[index].unk14 = target;
            return index;
        }
    }

    return -1;
}

/** Partial receiver with a one-bit flag at offset 0x12AC. */
struct FieldFlagAt12AC
{
    u8 pad00[0x12AC];
    u8 unk12ac_0 : 1;
    u8 unk12ac_1_7 : 7;
};

/**
 * @brief Set the receiver flag at offset 0x12AC and notify func_4EABF0.
 * @param object Receiver whose flag is updated.
 */
void func_002EFB40(FieldFlagAt12AC* object)
{
    object->unk12ac_0 = 1;
    func_4EABF0();
}

/** @brief Queue the prepared packets, with the completion callback on the last one. */
void FieldImageUploadBatch::render()
{
    dma_pending = 1;

    for (s32 index = 0; index < packet_count; index++)
    {
        FieldCallback* completion = index == packet_count - 1 ? static_cast<FieldCallback*>(this) : 0;
        g_packet_queue->enqueue(LIB_PACKET_SEND_CHAIN, 0, reinterpret_cast<const void*>(packet_addresses[index]), 0, completion);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", func_002EFC20);

void func_002F0080(void* object)
{
}

void func_002F0090(void* object)
{
}

float func_002F00A0(void* object)
{
    return 0.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", func_002F00B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", func_002F0160);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", func_002F01E0);

s32 func_002F02C0(void* object)
{
    return 5;
}

void func_002F02D0(void* object)
{
    ((u8*)object)[0x60] = 9;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", func_002F02E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", func_002F02F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", func_002F0300);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", func_002F0320);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", func_002F0350);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", func_002F0370);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", func_002F0380);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", func_002F0390);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", func_002F03A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/row_containers", func_002F03B0);
