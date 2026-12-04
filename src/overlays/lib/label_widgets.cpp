#include "overlays/lib/dma_callbacks_inlines.h"
#include "overlays/lib/ripple_vu0.h"
#include "overlays/lib/env_map_vu0.h"
#include "overlays/lib/link_vu0.h"
#include "overlays/lib/uv_scroll_vu0.h"
#include "overlays/lib/color_tint_vu0.h"
#include "include_asm.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/text_widget.h"
#include "angle.h"
#include "vu0.h"
#include "clamp.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/render_buffer.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/image_header.h"
#include "main/resident_data.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transform_inlines.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/dma_queue.h"
#include "overlays/lib/model.h"
#include "overlays/lib/model_packet.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/screen_strip_vu0.h"

/** Corner of a LibClass174790 quad, relative to the widget's position. */
struct LibQuadCorner
{
    float x;
    float y;
};

/** Quad widget that grows in and then settles, with vtable D_174790 in main data. */
class LibClass174790 : public LibWidget
{
public:
    /** @brief Release the drawing storage and the widget base. */
    virtual ~LibClass174790()
    {
    }

    /** @brief Advance the grow-in animation and request a redraw. */
    virtual void func_00413D20();

    /** @brief Write the quad into the drawing packet. */
    virtual void draw();

    /**
     * @brief Set the quad's position, color and shape, and allocate its drawing storage.
     * @param color Packed vertex color.
     * @param mirrored Nonzero to mirror the quad horizontally.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param width Extra width added to the quad.
     * @return One on success, or zero if the storage couldn't be allocated.
     */
    s32 init(u32 color, u32 mirrored, float x, float y, float width);

    LibStorageBlock0C storage;
    u8 unk4c[4];
    LibQuadCorner corners[4];
    u32 color;
    float scale_x;
    float scale_y;
    float speed;
    s32 state;
};

/** Container with a quad frame and a text line that fade in, wait and fade out; vtable D_1746D0 in main data. */
class LibClass1746D0 : public LibContainer
{
public:
    /** @brief Destroy the text, the frame and the container. */
    virtual ~LibClass1746D0();

    /**
     * @brief Run the show, wait and fade-out steps.
     * @param first First update flag.
     * @param second Second update flag.
     * @param third Third update flag.
     */
    virtual void func_00412C40(bool first, bool second, bool third);

    /**
     * @brief Set up the frame and the text and attach them.
     * @param flags Bit 0 puts the frame at the right edge, bit 1 at the bottom.
     * @param color Index into the frame color table.
     * @param slot Text resource slot.
     * @param key Text resource key.
     * @return One on success, otherwise zero.
     */
    s32 init(u32 flags, s32 color, s32 slot, s32 key);

    LibClass174790 frame;
    LibTextWidget text;
    float timer;
    s32 state;
};

/** Packed frame colors that LibClass1746D0::init picks from. */
extern "C" const u32 D_004ED130[];

extern "C" void func_00465A90(void* owner, LibCallbackTransform* object);

#pragma inline_depth(7)

/** @brief Destroy the transform receiver. */
LibCallbackTransform::~LibCallbackTransform()
{
}

/** @brief Run the default transform state hook. */
void LibCallbackTransform::func_0044B100(bool first, bool second, bool third)
{
}

/**
 * @brief Set transform codes and the third coordinate while preserving x and y.
 * @param code Transform code.
 * @param first First byte value.
 * @param z Third coordinate.
 * @param second Word value.
 * @param third Second byte value.
 */
void LibCallbackTransform::set_codes_and_z(s32 code, u32 first, float z, u32 second, u32 third)
{
    if (code != 0)
    {
        z = (float)(code * 16);
        first = 9;
        second = 0xFFFFFE - code * 16;
    }

    unka0 = code;
    unka8 = first;
    unka4 = second;

    if (code >= 13 && code < 21)
    {
        third = 255 - (code - 13);
    }

    unka9 = third;
    float x = translation.x;
    float y = translation.y;
    translation.x = x;
    translation.y = y;
    translation.z = z;
    translation.w = 1.0f;
    geometry_dirty = 1;
}

/**
 * @brief Move the transform in x and y, keeping its z, and mark its geometry for rebuilding.
 * @param x Horizontal position.
 * @param y Vertical position.
 */
void LibCallbackTransform::set_position(float x, float y)
{
    float z = translation.z;
    translation.x = x;
    translation.y = y;
    translation.z = z;
    translation.w = 1.0f;
    geometry_dirty = 1;
}

/** @brief Detach the transform once and mark it released. */
extern "C" void func_0044B1C0(LibCallbackTransform* object)
{
    if (object->unkaf == 0)
    {
        if (object->unk94 != 0)
        {
            func_00465A90(object->unk94, object);
        }

        object->LibTransformOwner::destroy();
        object->unkaf = 1;
    }
}

/** @brief Detach this transform from its owner when attached. */
extern "C" void func_0044B210(LibCallbackTransform* object)
{
    if (object->unk94 != 0)
    {
        func_00465A90(object->unk94, object);
    }
}

/**
 * @brief Unless the transform is queued for release, work out the three flags from the field runtime's switches and
 *        the transform's own, and pass them to func_0044B100.
 * @param matrix Unused.
 * @param context Unused.
 */
void LibCallbackTransform::build_packet(const void* matrix, void* context)
{
    if (unkaf)
    {
        return;
    }

    FieldRuntime* runtime = g_field_runtime;
    bool third = false;

    if (runtime->unk600 && unkad)
    {
        third = true;
    }

    bool first = runtime->unk5fe != 0;

    if (first)
    {
        first = unkab != 0;
    }

    bool second = runtime->unk5ff != 0;

    if (second)
    {
        second = unkac != 0;
    }

    func_0044B100(first, second, third);
}

/** @brief Initialize transform flags and drawing modes after the base receivers. */
LibCallbackTransform::LibCallbackTransform()
{
    draw_flags |= 0x400;
    unk94 = 0;
    unkaf = 0;
    geometry_dirty = 1;
    unkad = 1;
    unkac = 1;
    unkab = 1;
    unkaa = 2;
}

#define GS_REGISTER_SCISSOR_2 0x41
#define GS_SCISSOR(x0, x1, y0, y1) ((u64)(x0) | ((u64)(x1) << 16) | ((u64)(y0) << 32) | ((u64)(y1) << 48))
#define GIF_TAG_NLOOP(count) ((u64)(count))

/** @brief Write the widget clipping bounds into its drawing packet. */
void ItemCreationClass1746A0::draw()
{
    if (unk3b)
    {
        return;
    }

    u64 scissor;

    if (unk50)
    {
        scissor = GS_SCISSOR(0, g_field_runtime->unk52c, 0, g_field_runtime->unk530);
    }
    else
    {
        s32 x0;
        s32 x1;
        s32 y0;
        s32 y1;
        FieldRuntime* runtime = g_field_runtime;
        const LibVector4* origin = &container->translation;

        float left = origin->x + unk18.unk00;
        float scale_x = runtime->screen_scale_x / 16.0f;
        x0 = left * scale_x;

        if (x0 < 0)
        {
            x0 = 0;
        }

        x1 = scale_x * (left + unk18.unk08);

        if (x1 > runtime->unk52c)
        {
            x1 = runtime->unk52c;
        }

        float top = origin->y + unk18.unk04;
        float scale_y = runtime->screen_scale_y / 16.0f;
        y0 = top * scale_y;

        if (y0 < 0)
        {
            y0 = 0;
        }

        y1 = scale_y * (top + unk18.unk0c);

        if (y1 > runtime->unk530)
        {
            y1 = runtime->unk530;
        }

        scissor = GS_SCISSOR(x0, x1, y0, y1);
    }

    u64* cursor = reinterpret_cast<u64*>(unk40.dma_address);
    packet_tag = cursor;
    packet = cursor;
    cursor[2] = GIF_TAG_NREG(1) | GIF_TAG_EOP | GIF_TAG_NLOOP(1);
    cursor[3] = GIF_REGISTER_AD;
    cursor[4] = scissor;
    cursor[5] = GS_REGISTER_SCISSOR_2;
    cursor += 6;
    *packet_tag = DMA_TAG((reinterpret_cast<u32>(cursor) - reinterpret_cast<u32>(packet_tag) - LIB_DRAW_QWORD_SIZE) / LIB_DRAW_QWORD_SIZE, DMA_TAG_ID_END, 0);
    unk3b = 1;
}

/**
 * @brief Initialize a widget that restores the runtime clipping bounds.
 * @param object Clipping widget.
 * @param code Retained initialization argument; this routine does not use it.
 * @return True when the six-entry drawing storage was allocated.
 */
extern "C" bool lib_scissor_init_reset(ItemCreationClass1746A0* object, s32 code)
{
    object->unk50 = 1;
    object->needs_redraw = 1;
    bool success;

    if (!lib_allocate_drawing_storage(&object->unk40, 6))
    {
        success = false;
    }
    else
    {
        object->unk39 = 1;
        success = true;
    }

    return success;
}

/**
 * @brief Initialize a widget that sets a clipping rectangle.
 * @param object Clipping widget.
 * @param x Rectangle's horizontal position.
 * @param y Rectangle's vertical position.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @return True when the six-entry drawing storage was allocated.
 */
extern "C" bool lib_scissor_init_rectangle(ItemCreationClass1746A0* object, float x, float y, float width, float height)
{
    object->unk18.unk00 = x;
    object->unk18.unk04 = y;
    object->unk18.unk08 = width;
    object->unk18.unk0c = height;
    object->unk50 = 0;
    object->needs_redraw = 1;
    bool success;

    if (!lib_allocate_drawing_storage(&object->unk40, 6))
    {
        success = false;
    }
    else
    {
        object->unk39 = 1;
        success = true;
    }

    return success;
}

/** @brief Destroy the text, the frame and the container. */
LibClass1746D0::~LibClass1746D0()
{
}

/**
 * @brief Run the show, wait and fade-out steps.
 * @param first First update flag.
 * @param second Second update flag.
 * @param third Third update flag.
 */
void LibClass1746D0::func_00412C40(bool first, bool second, bool third)
{
    switch (state)
    {
    case 0:
        if (frame.state == 1)
        {
            timer = 15.0f;
            state++;
        }

        break;
    case 1:
        timer -= g_field_runtime->rate;

        if (timer <= 0.0f)
        {
            text.unk3d = 1;
            text.draw_alpha = 0.0f;
            text.needs_redraw = 1;
            state++;
        }

        break;
    case 2:
    {
        float alpha = text.draw_alpha;
        alpha += 2.1333334f * field_rate(g_field_runtime);

        if (128.0f <= alpha)
        {
            alpha = 128.0f;
            state++;
        }

        text.draw_alpha = alpha;
        text.needs_redraw = 1;
        break;
    }
    case 3:
        if (frame.state == 2)
        {
            timer = 150.0f;
            state++;
        }

        break;
    case 4:
        timer -= g_field_runtime->rate;

        if (timer <= 0.0f)
        {
            state++;
        }

        break;
    case 5:
    {
        float alpha = unkE0;
        alpha -= 4.266667f * field_rate(g_field_runtime);

        if (alpha <= 0.0f)
        {
            destroy();
        }

        unkE0 = alpha;
        geometry_dirty = 1;
        break;
    }
    }
}

/**
 * @brief Lay out the label: its text 40 units in from the chosen corner (bit 0 of flags: right, bit 1: bottom) and
 *        the frame around it in one of the packed colors.
 * @param flags Corner bits.
 * @param color Index into the frame colors.
 * @param slot Text resource slot.
 * @param key Text key.
 * @return 1 on success, 0 when the text or frame can't be set up.
 */
s32 LibClass1746D0::init(u32 flags, s32 color, s32 slot, s32 key)
{
    lib_container_init(this, 2, 0.0f, 0.0f, 0, 0.0f, 0);

    if (!lib_text_init_resource_rectangle(&text, slot, key, 1, 0.0f, 0.0f, 0.0f, 0.0f))
    {
        return 0;
    }

    text.unk3d = 0;
    LibTextExtent* bounds = lib_text_measure_bounds(&text);
    float text_x = 40.0f;
    float width = text_x + bounds->width;
    float frame_x;
    float text_y;

    if ((flags & 1) == 0)
    {
        frame_x = 0.0f;
    }
    else
    {
        frame_x = g_field_runtime->unk524;
        text_x = frame_x - width;
    }

    if ((flags & 2) == 0)
    {
        text_y = 32.0f;
    }
    else
    {
        text_y = g_field_runtime->unk528 - (40.0f + bounds->height);
    }

    float frame_y = text_y + bounds->height;

    text.unk18.unk00 = text_x;
    text.unk18.unk04 = text_y;
    text.needs_redraw = 1;

    if (!frame.init(D_004ED130[color], flags & 1, frame_x, frame_y, width))
    {
        return 0;
    }

    lib_container_attach_widget(this, &frame);
    lib_container_attach_widget(this, &text);
    state = 0;
    return 1;
}

/** Screen position in GS units. */
struct LibQuadPoint
{
    /** @brief Start at the origin. */
    LibQuadPoint()
    {
        y = 0;
        x = 0;
    }

    s32 x;
    s32 y;
};

/**
 * @brief Read a container's alpha.
 * @param container Container.
 * @return Its alpha.
 */
static inline float lib_quad_container_alpha(const LibContainer* container)
{
    return container->unkE0;
}

/**
 * @brief Pack an XYZ2 value.
 * @param x Screen x.
 * @param y Screen y.
 * @param z Depth.
 * @return XYZ2 register value.
 */
static inline u64 lib_quad_xyz(s32 x, s32 y, s32 z)
{
    return (u64)z << 32 | ((u64)x | (u64)y << 16);
}

/** @brief Write the quad into the drawing packet; with no color, just mark it for drawing again. */
void LibClass174790::draw()
{
    if (color == 0)
    {
        unk3b = 0;
        return;
    }

    if (!unk3b)
    {
        LibQuadPoint points[4];
        float left;
        float top;
        float width_scale;
        float height_scale;
        float screen_scale_x;
        float screen_scale_y;
        float screen_offset_x;
        float screen_offset_y;
        LibContainer* owner = container;
        LibCallbackTransform& transform = *owner;
        FieldRuntime* runtime = g_field_runtime;
        width_scale = scale_x;
        left = transform.translation.x + unk18.unk00;
        screen_scale_x = runtime->screen_scale_x;
        screen_offset_x = runtime->screen_offset_x;
        top = transform.translation.y + unk18.unk04;
        height_scale = scale_y;
        screen_scale_y = runtime->screen_scale_y;
        screen_offset_y = runtime->screen_offset_y;

        LibQuadPoint* point = points;

        for (s32 i = 0; i < 4; i++)
        {
            point[i].x = (s32)(screen_offset_x + screen_scale_x * (left + corners[i].x * width_scale));
            point[i].y = (s32)(screen_offset_y + screen_scale_y * (top + corners[i].y * height_scale));
        }

        u32 tint = color;
        s32 depth = container->unka4;
        float alpha = (draw_alpha * lib_quad_container_alpha(container)) / 128.0f;
        u64* cursor = reinterpret_cast<u64*>(storage.dma_address);
        packet = packet_tag = cursor;
        cursor[0] = 0x70000006;
        cursor[2] = GIF_TAG_NREG(10) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
        cursor[3] = 0x000000F515151510;
        cursor[4] = 0x24C;
        u64 bright = (u32)((s32)alpha << 24 | tint);
        cursor[5] = bright;
        cursor[6] = lib_quad_xyz(points[0].x, points[0].y, depth);
        u64 faint = (u32)((s32)(0.1f * alpha) << 24 | tint);
        cursor[7] = faint;
        cursor[8] = lib_quad_xyz(points[1].x, points[1].y, depth);
        cursor[9] = bright;
        cursor[10] = lib_quad_xyz(points[2].x, points[2].y, depth);
        cursor[11] = faint;
        cursor[12] = lib_quad_xyz(points[3].x, points[3].y, depth);
        cursor[13] = 0;
        unk3b = 1;
    }
}

/** @brief Advance the grow-in animation and request a redraw. */
void LibClass174790::func_00413D20()
{
    switch (state)
    {
    case 0:
    {
        float alpha = draw_alpha;
        alpha += 6.0f;

        if (!(alpha < 128.0f))
        {
            alpha = 128.0f;
        }

        draw_alpha = alpha;
        float scale = scale_x;
        scale += speed;
        scale_x = scale;

        if (!(scale < 1.0f))
        {
            state++;
        }

        break;
    }
    case 1:
    {
        float velocity = speed;
        velocity += -0.0075f;

        if (velocity < -0.0075f)
        {
            velocity = -0.0075f;
        }

        speed = velocity;
        float scale = scale_x;
        scale += velocity;

        if (scale < 1.0f)
        {
            scale = 1.0f;
        }

        scale_x = scale;
        float stretch = scale_y;
        stretch -= 0.02f;

        if (stretch <= 1.0f)
        {
            stretch = 1.0f;
            state++;
        }

        scale_y = stretch;
        break;
    }
    }

    needs_redraw = 1;
}

/**
 * @brief Set the quad's position, color and shape, and allocate its drawing storage.
 * @param color Packed vertex color.
 * @param mirrored Nonzero to mirror the quad horizontally.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Extra width added to the quad.
 * @return One on success, or zero if the storage couldn't be allocated.
 */
s32 LibClass174790::init(u32 color, u32 mirrored, float x, float y, float width)
{
    unk18.unk00 = x;
    unk18.unk04 = y;
    this->color = color;

    if (!lib_allocate_drawing_storage(&storage, 14))
    {
        return 0;
    }

    float left = 0.0f;
    float middle = 64.0f + width;
    float right = 80.0f + width;

    if (mirrored)
    {
        left = -left;
        middle = -middle;
        right = -right;
    }

    corners[0].x = left;
    corners[1].x = middle;
    corners[2].x = left;
    corners[3].x = right;
    corners[0].y = -12.0f;
    corners[1].y = -12.0f;
    corners[2].y = 8.0f;
    corners[3].y = 8.0f;
    draw_alpha = 0.0f;
    scale_x = 0.0f;
    scale_y = 2.24f;
    speed = 0.07f;
    state = 0;
    unk39 = 1;
    return 1;
}

// TODO: The resource widget's destructor inlines its base's, which other modules keep out of line, so the base
// destructor is only inline in this unit.
inline ItemCreationClass175110::~ItemCreationClass175110()
{
}
