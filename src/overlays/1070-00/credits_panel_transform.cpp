#include "include_asm.h"
#include "overlays/1070-00/text_00315E30.h"
#include "overlays/1067-00/window_model.h"
#include "overlays/1067-00/object_slots.h"
#include "overlays/lib/object_registry.h"
#include "overlays/1067-00/credits.h"
#include "main/resident_data.h"
#include "sdk/main/libc_guess_00137290.h"
#include "main/archive.h"
#include "main/decode.h"
#include "main/resource_queue.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/workshop.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_script.h"
#include "overlays/1067-00/shop.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/game_state.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/status_window.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/1067-00/save_data.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/dma_queue.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transitions.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/field_runtime.h"

void func_4EABF0(void);

/** Partial callback interface with a method at offset 0x10. */
class FieldCallbackDispatch10
{
public:
    virtual void slot00();

    virtual void slot04();

    virtual void callback();
};

void func_003169A0(FieldByteState60* object)
{
    object->draw_bucket = 2;
}

/**
 * @brief Send the packet to channel 1 (VIF1) in normal mode.
 * @param channel DMA channel; unused.
 */
void FieldPanelTransform::submit_dma(u32 channel)
{
    dma_pending = 1;
    *D1_QWC = quadwords;
    *D1_MADR = resident_packet_get_address(packet);
    *D_STAT = D_STAT_CIS1;
    *D1_CHCR = DMA_CHCR_START | DMA_CHCR_DIR_FROM_MEMORY;
}

void func_00316A00(void)
{
    func_4EABF0();
}

/** @brief Queue the object's DMA submission. */
void FieldPanelTransform::render()
{
    resident_dma_queue_push(g_vif1_dma_queue, this);
}

/**
 * @brief Rebuild the panel's packet while the panel and its container are shown and the panel is pending.
 * @param matrix View matrix; unused.
 * @param context Packet building context; unused.
 */
void FieldPanelTransform::build_packet(const void* matrix, void* context)
{
    LibPanel* panel = this->panel;

    if (panel == 0)
    {
        return;
    }

    if (!(panel->enabled && panel->visible))
    {
        return;
    }

    u32* direct;
    LibContainer* container = panel->container;

    if (container == 0)
    {
        return;
    }

    if (!(container->visible && container->draws_enabled))
    {
        return;
    }

    panel->draws_itself = !draws_panel;

    if (draws_panel)
    {
        resident_packet_rewind(packet);
        u64* buffer = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));
        buffer[0] = 0;
        u32* vif = reinterpret_cast<u32*>(buffer + 1);
        vif[0] = 0x06008000;
        direct = vif + 1;
        LibPanelDrawArgs args;
        args.position = &container->translation;
        args.rect = panel->transition_state == 0 ? &panel->rect : &panel->transition_rect;
        args.depth = container->depth + panel->depth_offset;
        args.colors = panel->colors;
        args.alpha = container->alpha * panel->draw_alpha / 128.0f;
        args.fill_level = panel->fill_level;
        args.depth_masked = panel->depth_masked;
        args.dim_fill = panel->dim_fill;
        u8* end = lib_panel_write_packet(panel, reinterpret_cast<u8*>(buffer) + 0x10, &args);
        resident_packet_align_cursor(packet, end);
        quadwords = resident_packet_end_unmask_path3(packet);
        *direct = VIF_DIRECTHL(quadwords - 2);
        packet_built = 1;
    }
}

/**
 * @brief Invoke the receiver's callback while its fourth mark byte is clear.
 * @param object Receiver containing the mark bytes and callback vtable.
 */
void func_00316BF0(FieldMarkedObjectSlots* object)
{
    if (*(u32*)((u8*)object + 0x9C) == 0)
    {
        ((FieldCallbackDispatch10*)object)->callback();
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/credits_panel_transform", func_00316C30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/credits_panel_transform", func_00316CF0);

/** @brief Set up the transform with draw flag 0x400 and type 0x6FF9, with no packet and no panel. */
FieldPanelTransform::FieldPanelTransform()
{
    build_pass = 0;
    set_draw_flags(LIB_DRAW_FLAG_0400);
    set_type_id(0x6FF9);
    packet = 0;
    panel = 0;
    draws_panel = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/credits_panel_transform", func_00316E50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/credits_panel_transform", func_00316E60);
