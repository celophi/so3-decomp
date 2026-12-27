#include "overlays/1067-00/credits.h"
#include "main/resident_data.h"
#include "main/dma_queue.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/transform_owner_inlines.h"

extern const char g_window_frame_x_cpp_name[];

/** @brief Draw in bucket 2. */
void FieldPanelTransform::set_default_draw_bucket()
{
    draw_bucket = 2;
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

/**
 * @brief Finish the object's packet.
 * @param channel DMA channel; unused.
 */
void FieldPanelTransform::complete_dma(u32 channel)
{
    lib_finish_packet(this);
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

/** @brief Destroy the transform once the panel has let go of it. */
void FieldPanelTransform::update()
{
    if (panel == 0)
    {
        destroy();
    }
}

/**
 * @brief Attach the panel and allocate the transform's packet.
 * @param object Transform to set up.
 * @param panel Owning panel.
 * @return 1 when the packet was allocated, else 0.
 */
s32 attach_panel(FieldPanelTransform* object, LibPanel* panel)
{
    object->panel = panel;
    object->packet = new (60, g_window_frame_x_cpp_name) LibPacketBuffer(0x100);

    if (object->packet == 0)
    {
        return 0;
    }

    if (object->packet == 0)
    {
        debug_report_error(64, g_window_frame_x_cpp_name, 0x57, 0, 0, 0, 0);
        debug_show_errors(0);
    }

    return 1;
}

/** @brief Free the packet buffer. */
FieldPanelTransform::~FieldPanelTransform()
{
    if (packet != 0)
    {
        delete packet;
        packet = 0;
    }
}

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
