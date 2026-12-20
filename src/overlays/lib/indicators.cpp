#include "include_asm.h"
#include "overlays/lib/movie_player.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/text_widget.h"
#include "main/resident_data.h"
#include "ee.h"
#include "overlays/lib/image_capture.h"
#include "vu0.h"
#include "clamp.h"
#include "angle.h"
#include "main/utility.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/link_vu0.h"
#include "overlays/lib/link_system_vu0.h"
#include "overlays/lib/light_random.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/direction_vu0.h"
#include "overlays/lib/light_glare_inlines.h"
#include "overlays/lib/counted_list_inlines.h"

/**
 * @brief Draw the scroll bar: a grey thumb at the visible part of the list with bevelled edges, over a half-alpha
 *        backing that only writes destination alpha.
 */
void LibListIndicator::draw()
{
    if (!(extent < 100.0f))
    {
        packet_ready = 0;
        return;
    }

    if (packet_ready)
    {
        return;
    }

    LibCallbackTransform& transform = *container;
    FieldRuntime* runtime = g_field_runtime;
    float x = transform.translation.x + rect.x;
    float y = transform.translation.y + rect.y;
    float scale_x = runtime->screen_scale_x;
    float scale_y = runtime->screen_scale_y;
    float offset_x = runtime->screen_offset_x;
    float offset_y = runtime->screen_offset_y;
    s32 right = (s32)(offset_x + scale_x * (x + rect.width));
    float start = (rect.height * position) / 100.0f;
    s32 thumb_top = (s32)(offset_y + scale_y * (2.0f + (y + start)));
    s32 depth = transform.depth + depth_offset;
    float alpha = (draw_alpha * lib_widget_container_alpha(container)) / 128.0f;
    s32 top = (s32)(offset_y + y * scale_y);
    u64* start_packet = reinterpret_cast<u64*>(unk40.dma_address);
    s32 thumb_left = (s32)(offset_x + (2.0f + x) * scale_x);
    s32 bottom = (s32)(offset_y + scale_y * (y + rect.height));
    float end = start + (rect.height * extent) / 100.0f;
    s32 thumb_bottom = (s32)(offset_y + scale_y * ((y + end) - 2.0f));
    s32 thumb_right = (s32)(offset_x + scale_x * ((x + rect.width) - 2.0f));
    s32 left = (s32)(offset_x + x * scale_x);
    s32 half;
    u64 bits;
    packet_tag = start_packet;
    packet = start_packet;
    u64* p = start_packet;
    p[2] = GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST | 1;
    p[3] = 0x5510;
    p[4] = 0x246;
    half = (s32)(0.5f * alpha);
    p[5] = (u64)half << 24 | 0x808080;
    p[6] = lib_pack_xyz(thumb_left, thumb_top, depth);
    p[7] = lib_pack_xyz(thumb_right, thumb_bottom, depth);
    p[8] = GIF_TAG_NREG(7) | GIF_TAG_FLG_REGLIST | 2;
    p[9] = 0x05151510;
    bits = (u32)((s32)alpha << 24);
    p[10] = 0x24A;
    p[11] = bits | 0x808080;
    p[12] = lib_pack_xyz(thumb_left, thumb_bottom, depth);
    p[13] = bits | 0xF0F0F0;
    p[14] = lib_pack_xyz(thumb_left, thumb_top, depth);
    p[15] = bits | 0x808080;
    p[16] = lib_pack_xyz(thumb_right, thumb_top, depth);
    p[17] = 0x24A;
    p[18] = bits | 0x404040;
    p[19] = lib_pack_xyz(thumb_right, thumb_top, depth);
    p[20] = bits | 0x202020;
    p[21] = lib_pack_xyz(thumb_right, thumb_bottom, depth);
    p[22] = bits | 0x404040;
    p[23] = lib_pack_xyz(thumb_left, thumb_bottom, depth);
    p[24] = GIF_TAG_NREG(1) | 1;
    p[25] = GIF_REGISTER_AD;
    p[26] = 0x7000F;
    p[27] = GS_REGISTER_TEST_2;
    p[28] = GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST | 1;
    p[29] = 0x5510;
    p[30] = 0x246;
    p[31] = half << 24;
    p[32] = lib_pack_xyz(left, top, depth);
    p[33] = lib_pack_xyz(right, bottom, depth);
    p[34] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 1;
    p[35] = GIF_REGISTER_AD;
    p[36] = 0x5000F;
    p[37] = GS_REGISTER_TEST_2;
    u64* end_packet = p + 38;
    *packet_tag = DMA_TAG((reinterpret_cast<u32>(end_packet) - reinterpret_cast<u32>(packet_tag) - 16) / 16, DMA_TAG_ID_END, 0);
    packet_ready = 1;
}

/**
 * @brief Place a list indicator, set its scroll extent and position, and allocate its drawing storage.
 * @param object List indicator.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param height Bar height.
 * @param extent Size of one scroll step, as a share of the bar.
 * @param position Scroll position.
 * @return One on success, or zero when storage initialization fails.
 */
s32 lib_list_indicator_init(LibListIndicator* object, float x, float y, float height, float extent, float position)
{
    object->rect.x = x;
    object->rect.y = y;
    object->rect.width = 14.0f;
    object->rect.height = height;
    object->extent = extent;
    object->position = position;

    if (!lib_allocate_drawing_storage(&object->unk40, 38))
    {
        return 0;
    }

    object->depth_offset = 6;
    object->active = 1;
    return 1;
}

/** @brief Draw the indicator: a half-alpha box whose corners pulse in grey, a quarter turn apart. */
void LibSelectionBox::draw()
{
    if (packet_ready)
    {
        return;
    }

    LibCallbackTransform& transform = *container;
    FieldRuntime* runtime = g_field_runtime;
    float alpha = (0.5f * (draw_alpha * lib_widget_container_alpha(container))) / 128.0f;
    float x = transform.translation.x + rect.x;
    float y = transform.translation.y + rect.y;
    s32 left = (s32)(runtime->screen_offset_x + x * runtime->screen_scale_x);
    s32 top = (s32)(runtime->screen_offset_y + y * runtime->screen_scale_y);
    s32 right = (s32)(runtime->screen_offset_x + runtime->screen_scale_x * (x + rect.width));
    s32 bottom = (s32)(runtime->screen_offset_y + runtime->screen_scale_y * (y + rect.height));
    s32 depth = transform.depth + depth_offset;
    s32 i;
    u32 colors[4];
    u32* color;
    u64 alpha_bits = (u32)alpha << 24;
    float phase = this->phase;

    for (i = 0, color = colors; i < 4; i++)
    {
        s64 level = (s32)(80.0f + 80.0f * lib_cosine_degree9((3.1415927f * phase) / 180.0f));
        *color++ = alpha_bits | (level << 16 | (level | level << 8));
        phase += 90.0f;
    }

    u64* start = reinterpret_cast<u64*>(unk40.dma_address);
    packet_tag = start;
    packet = start;
    start[2] = GIF_TAG_NREG(1) | 1;
    start[3] = GIF_REGISTER_AD;
    start[4] = 0x48;
    start[5] = GS_REGISTER_ALPHA_2;
    start[6] = GIF_TAG_NREG(10) | GIF_TAG_FLG_REGLIST | 1;
    start[7] = 0x00000000F515151510ULL;
    start[8] = 0x24C;
    start[9] = colors[0];
    start[10] = (u64)depth << 32 | ((u64)left | (u64)top << 16);
    start[11] = colors[3];
    start[12] = (u64)depth << 32 | ((u64)right | (u64)top << 16);
    start[13] = colors[1];
    start[14] = (u64)depth << 32 | ((u64)left | (u64)bottom << 16);
    start[15] = colors[2];
    start[16] = (u64)depth << 32 | ((u64)right | (u64)bottom << 16);
    start[17] = 0;
    start[18] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 1;
    start[19] = GIF_REGISTER_AD;
    start[20] = 0x44;
    start[21] = GS_REGISTER_ALPHA_2;
    u64* end = start + 22;
    *packet_tag = DMA_TAG((reinterpret_cast<u32>(end) - reinterpret_cast<u32>(packet_tag) - 16) / 16, DMA_TAG_ID_END, 0);
    packet_ready = 1;
}

/** @brief Advance the pulse by the runtime rate and mark the box for redraw. */
void LibSelectionBox::update_widget()
{
    phase += g_field_runtime->rate;
    needs_redraw = 1;
}

/**
 * @brief Place a selection box, restart its pulse and allocate its drawing storage.
 * @param object Selection box.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @return One on success, or zero when storage initialization fails.
 */
s32 lib_selection_box_init(LibSelectionBox* object, float x, float y, float width, float height)
{
    object->rect.x = x;
    object->rect.y = y;
    object->rect.width = width;
    object->rect.height = height;

    if (!lib_allocate_drawing_storage(&object->unk40, 22))
    {
        return 0;
    }

    object->phase = 0.0f;
    object->depth_offset = 2;
    object->active = 1;
    return 1;
}
