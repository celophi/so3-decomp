#include "include_asm.h"
#include "overlays/lib/movie_player.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/light_glare.h"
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

/** Partial marker rectangle, drawing storage, flags, and packed colors. */
struct LibMarkerState
{
    u8 unk00[0x18];
    float x;
    float y;
    float width;
    float height;
    u8 unk28[0x11];
    u8 active;
    u8 unk3a[2];
    u8 redraw;
    u8 unk3d[3];
    LibStorageBlock0C storage;
    u8 unk4c[4];
    u32 color;
    u32 dark_color;
};

/** @brief Detach and destroy the image capture, if there is one. */
inline void LibClass1728A0::release_capture()
{
    if (capture)
    {
        lib_object_detach_owner(capture);
        capture->destroy();
        capture = 0;
    }
}

/**
 * @brief Set the marker color to a packed RGB color brightened by 1.8, and mark the marker for redraw.
 * @param object Marker widget.
 * @param color Packed RGB color; each channel is clamped to 255 after brightening.
 */
void func_00420D20(ItemCreationClass172870* object, u32 color)
{
    LibMarkerState* state = reinterpret_cast<LibMarkerState*>(object);
    float red = (color & 0xFF) * 1.8f;
    float green;
    float blue;

    if (red > 255.0f)
    {
        red = 255.0f;
    }

    green = ((color >> 8) & 0xFF) * 1.8f;

    if (green > 255.0f)
    {
        green = 255.0f;
    }

    blue = ((color >> 16) & 0xFF) * 1.8f;

    if (blue > 255.0f)
    {
        blue = 255.0f;
    }

    state->color = ((u32)blue << 16) | ((u32)green << 8) | (u32)red;
    state->redraw = 1;
}

/**
 * @brief Get a container's transform part.
 * @param container Container.
 * @return The container as a transform.
 */
static inline LibCallbackTransform& lib_container_transform(LibContainer& container)
{
    return container;
}

/** @brief Draw the marker: a rectangle in its color over a shadow rectangle offset by the runtime's shift. */
void ItemCreationClass172870::draw()
{
    if (unk3b)
    {
        return;
    }

    LibContainer* owner = container;
    float left = owner->translation.x + unk18.unk00;
    float top = owner->translation.y + unk18.unk04;
    float alpha = (draw_alpha * lib_widget_container_alpha(owner)) / 128.0f;
    // TODO: The registers only come out right with these declared before a const runtime; with a plain
    // FieldRuntime* declared first the runtime and the transform swap registers.
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    u32 shade;
    u32 color;
    const FieldRuntime* runtime = g_field_runtime;
    x0 = (s32)(runtime->screen_offset_x + left * runtime->screen_scale_x);
    y0 = (s32)(runtime->screen_offset_y + top * runtime->screen_scale_y);
    x1 = (s32)(runtime->screen_offset_x + runtime->screen_scale_x * (left + unk18.unk08));
    y1 = (s32)(runtime->screen_offset_y + runtime->screen_scale_y * (top + unk18.unk0c));
    LibCallbackTransform& transform = lib_container_transform(*owner);
    shade = (u32)alpha << 24;
    color = unk50;
    u32 shadow;

    if (0 == color)
    {
        shadow = 0;
    }
    else
    {
        shadow = shade | unk54;
    }

    s32 depth = transform.unka4;
    s32 shift = runtime->unk544;
    u64* cursor = reinterpret_cast<u64*>(unk40.dma_address);
    packet = packet_tag = cursor;
    cursor[2] = GIF_TAG_NREG(8) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
    cursor[3] = 0xF5515510;
    cursor[4] = 0x246;
    cursor[5] = shadow;
    cursor[6] = lib_pack_xyz(x0 + shift, y0 + shift, depth + 4);
    cursor[7] = lib_pack_xyz(x1 + shift, y1 + shift, depth + 4);
    cursor[8] = color | shade;
    cursor[9] = lib_pack_xyz(x0, y0, depth + 5);
    cursor[10] = lib_pack_xyz(x1, y1, depth + 5);
    cursor[11] = 0;
    cursor += 12;
    *packet_tag = DMA_TAG((reinterpret_cast<u32>(cursor) - reinterpret_cast<u32>(packet_tag) - 16) / 16, DMA_TAG_ID_END, 0);
    unk3b = 1;
}

/**
 * @brief Allocate marker drawing storage and initialize its rectangle and colors.
 * @param object Marker widget.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @return One on success, or zero if storage cannot be allocated.
 */
s32 lib_marker_init_rectangle(ItemCreationClass172870* object, float x, float y, float width, float height)
{
    LibMarkerState* state = reinterpret_cast<LibMarkerState*>(object);
    u32 shade;
    float intensity;
    state->x = x;
    state->y = y;
    state->width = width;
    state->height = height;

    if (!lib_allocate_drawing_storage(&state->storage, 12))
    {
        return 0;
    }

    intensity = 0.9f;
    shade = (u32)(256.0f * intensity);
    state->color = (shade << 16) | (shade << 8) | shade;
    state->redraw = 1;
    state->dark_color = 0x020202;
    state->active = 1;
    return 1;
}

/** @brief Destroy the list receiver and its embedded sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}
