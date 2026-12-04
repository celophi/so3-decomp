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
#include "main/debug.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "vu0.h"
#include "ee.h"
#include "main/resident_data.h"

/** Number of A+D register writes that fill an object after its GIF tag. */
#define LIB_AD_WRITE_COUNT(type) ((sizeof(type) - sizeof(GsGifTag)) / sizeof(unsigned __int128))

/**
 * @brief Body of set_scale, which initialize also inlines.
 * @param unk3C77 Stored at 0x3C77.
 * @param scale_x Horizontal scale.
 * @param scale_y Vertical scale.
 * @param unk3C70 Stored at 0x3C70.
 */
inline void LibCameraContext::apply_scale(u8 unk3C77, float scale_x, float scale_y, s16 unk3C70)
{
    display_area.scale_x = scale_x;
    display_area.scale_y = scale_y;
    display_area.scaled = !(scale_x == 1.0f && scale_y == 1.0f);
    display_area.unk17 = unk3C77;
    unk3E65 = 0;
    unk3E66 = 0;
    unk3E68 = 0;
    display_area.unk10 = unk3C70;

    if (display_area.scaled)
    {
        lib_start_register_list(&buffers[1].environment.gif_tag, LIB_AD_WRITE_COUNT(LibDrawEnvironment));
    }

    resize_display_area();
}

// TODO: The camera's destructor inlines its base's, which text_0046AE20 and other modules keep out of line, so the
// base destructor is only inline in this unit.
inline LibLookAtTransform::~LibLookAtTransform()
{
}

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
    packet->unk15 = 1;
    resident_packet_set_alpha_2(packet, D_004ED330[0]);
    g_display->get_area_scale(&scale_x, &scale_y);
    resident_packet_add_rectangle(packet, rect.x, rect.y, (s32)(rect.width * scale_x) + 1, (s32)(rect.height * scale_y) + 1, depth, color);
    unk63 = 1;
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
    depth = D_001B6694;
    packet = new (0) LibPacketBuffer(16);
}
