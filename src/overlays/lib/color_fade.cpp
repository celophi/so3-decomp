#include "angle.h"
#include "include_asm.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/look_at_transform_inlines.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/camera_vu0.h"
#include "overlays/lib/light_vu0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/height_grid.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/tooltip_frame.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/dma_callbacks_inlines.h"
#include "overlays/lib/display_manager_inlines.h"
#include "overlays/lib/camera_context_inlines.h"
#include "main/debug.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "vu0.h"
#include "ee.h"
#include "main/resident_data.h"

/** @brief Draw in bucket 10. */
void LibColorFade::set_default_draw_bucket()
{
    draw_bucket = 10;
}

/**
 * @brief Return the list a colour fade goes in.
 * @return List kind 3.
 */
s32 LibColorFade::get_default_list_kind()
{
    return 3;
}

/**
 * @brief Finish the fade's drawing packet.
 * @param value Notification word.
 */
void LibColorFade::on_packet_complete(u32 value)
{
    lib_finish_packet(this);
}

/** @brief Mark the fade pending and submit its packet. */
void LibColorFade::render()
{
    dma_pending = 1;
    resident_packet_submit(packet, static_cast<LibDmaCallbacks*>(this));
}

/**
 * @brief Build the packet: one sprite over the rectangle, scaled to the display.
 * @param matrix Matrix supplied by the caller; unused.
 * @param context Opaque caller context; unused.
 */
void LibColorFade::build_packet(const void* matrix, void* context)
{
    float scale_x;
    float scale_y;

    resident_packet_rewind(packet);
    packet->is_blended = 1;
    resident_packet_set_alpha_2(packet, g_normal_blend_alpha[0]);
    g_display->get_area_scale(&scale_x, &scale_y);
    resident_packet_add_rectangle(packet, rect.x, rect.y, (s32)(rect.width * scale_x) + 1, (s32)(rect.height * scale_y) + 1, depth, color);
    packet_built = 1;
}

/** @brief Blend the colour for the time so far; once the fade is over, destroy it. */
void LibColorFade::update()
{
    s32 shift;

    color = 0;

    for (shift = 0; shift < 32; shift += 8)
    {
        s32 from = (start_color >> shift) & 0xFF;
        s32 to = (end_color >> shift) & 0xFF;
        color |= (s32)(from + elapsed * (to - from) / duration) << shift;
    }

    elapsed += g_frame_ticks;

    if (elapsed >= duration)
    {
        destroy();
        return;
    }
}

/** @brief Release the packet. */
LibColorFade::~LibColorFade()
{
    delete packet;
}

/** @brief Clear the colour and time, take the default area and depth, and allocate the packet. */
void LibColorFade::reset()
{
    color = 0;
    elapsed = 0.0f;
    rect = D_0050CD40;
    depth = g_screen_overlay_depth;
    packet = new (0) LibPacketBuffer(16);
}
