#include "overlays/lib/dma_callbacks_inlines.h"
#include "overlays/lib/ripple_vu0.h"
#include "overlays/lib/env_map_vu0.h"
#include "overlays/lib/link_vu0.h"
#include "overlays/lib/uv_scroll_vu0.h"
#include "overlays/lib/color_tint_vu0.h"
#include "include_asm.h"
#include "overlays/lib/text_0045AD10.h"
#include "angle.h"
#include "vu0.h"
#include "clamp.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/render_buffer.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/text_003F90C0.h"
#include "overlays/lib/text_003E68C0.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/text_0044ABE0.h"
#include "overlays/lib/image_header.h"
#include "overlays/lib/text_004BD360.h"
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
#include "overlays/lib/text_004DD440.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/screen_strip_vu0.h"

class LibCameraContext;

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

/** Hardware address register of DMA channel 1 (VIF1). Proposed for ee.h next to D1_QWC. */
#define D1_MADR ((volatile u32*)0x10009010)

extern "C" u64 D_001B6560;



extern "C" void func_004A8F10(void* object);

/** Partial indexed-resource fields at CC and D0. */
typedef struct LibIndexedResourceState
{
    u8 pad00[0xCC];
    s32 current;
    s32 selected;
} LibIndexedResourceState;

extern "C" s32 func_00464EF0(FieldRuntime* runtime, s32 index);

extern "C" s32 func_00467800(ItemCreationClass175110* object, s32 resource, void* source, const LibImageFormat* format, u32 first, u8 second, float x,
                             float y);

extern "C" void func_00465A90(void* owner, LibCallbackTransform* object);

extern "C" ResidentDmaQueue* g_vif1_dma_queue;
extern "C" ResidentDmaQueue* D_001B6604;

extern "C" void func_00454E90(LibDrawBuffer* buffer);

extern "C" void func_004D5A50(LibDrawBuffer* buffer, u32* commands);

/**
 * @brief Destroy the current captures and create new ones, registering each with the renderer.
 * @param count Captures to create.
 */
void LibClass1745F0::set_capture_count(s32 count)
{
    capture_count = count;
    release_captures();

    for (s32 i = 0; i < count; i++)
    {
        captures[i] = new (0) LibImageCapture;

        if (captures[i])
        {
            ((LibUpdateList*)g_renderer)->append_node(captures[i], -1);
        }
    }

    recreated = 1;
}

/** @brief Destroy the captures, then queue the object for release. */
void LibClass1745F0::destroy()
{
    release_captures();
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Destroy the captures, then the list object. */
LibClass1745F0::~LibClass1745F0()
{
    release_captures();
}

/**
 * @brief Set up the capture positions and one capture.
 * @param display Display the captures read from.
 * @param unk78 Object whose transform the update reads.
 */
LibClass1745F0::LibClass1745F0(LibCameraContext* display, void* unk78)
{
    positions[0] = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    positions[1] = FieldVec4A(160.0f, 0.0f, 0.0f, 1.0f);
    positions[2] = FieldVec4A(-160.0f, 0.0f, 0.0f, 1.0f);
    positions[3] = FieldVec4A(80.0f, 0.0f, 0.0f, 1.0f);
    positions[4] = FieldVec4A(-80.0f, 0.0f, 0.0f, 1.0f);
    this->display = display;
    this->unk78 = unk78;
    unk88 = 1;
    recreated = 1;
    focus_acceleration = 10.0f;

    for (s32 i = 0; i < LIB_CLASS_1745F0_CAPTURE_COUNT; i++)
    {
        captures[i] = 0;

        for (s32 j = 0; j < LIB_CLASS_1745F0_STRIP_WORDS; j++)
        {
            strips[i][j] = 0;
        }
    }

    set_capture_count(1);
}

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

LibClass1747C0::~LibClass1747C0()
{
}

/** @brief Draw in bucket 8. */
void LibClass1747C0::set_default_draw_bucket()
{
    draw_bucket = 8;
}

/** @brief Do nothing. */
void LibClass1747C0::render()
{
}

extern "C" float D_00508230[];

/**
 * @brief Return the shared bounding sphere every object of this class uses.
 * @return Bounding sphere.
 */
const LibVector4* LibClass1747C0::get_bounding_sphere()
{
    return reinterpret_cast<const LibVector4*>(&D_00508230[4]);
}

/**
 * @brief Expire every cached copy of texture 1.
 * @param matrix Unused.
 * @param context Unused.
 */
void LibClass1747C0::build_packet(const void* matrix, void* context)
{
    g_texture_cache->expire_texture(1);
}

/**
 * @brief Send the packet's pending data on VIF1 in normal mode.
 * @param channel DMA channel; unused.
 */
void LibClass174840::submit_dma(u32 channel)
{
    dma_pending = 1;
    *D1_QWC = qwc;
    *D1_MADR = resident_packet_get_address(packet);
    *D_STAT = D_STAT_CIS1;
    *D1_CHCR = DMA_CHCR_START | DMA_CHCR_DIR_FROM_MEMORY;
}

/**
 * @brief Finish the packet once its transfer is done.
 * @param channel DMA channel; unused.
 */
void LibClass174840::complete_dma(u32 channel)
{
    lib_finish_packet(this);
}

/** @brief Queue the receiver's DMA callback interface. */
extern "C" s32 func_0044C110(LibCallbackTransform* object)
{
    LibDmaCallbacks* submission = static_cast<LibDmaCallbacks*>(object);
    return resident_dma_queue_push(g_vif1_dma_queue, reinterpret_cast<DmaSubmission*>(submission));
}

extern "C" float D_001B6554;
extern "C" float D_001B6558;

/**
 * @brief Copy the current frame into a texture: draw it into a reserved area in vertical strips, then restore the
 *        first drawing context.
 * @param matrix Camera whose screen offset shifts the copy, or null.
 * @param context Opaque caller context; unused.
 */
void LibClass174840::build_packet(const void* matrix, void* context)
{
    const LibCamera* camera = static_cast<const LibCamera*>(matrix);
    D_001B655C = unk9d;

    if (!unk9c)
    {
        unk63 = 0;
        return;
    }

    resident_packet_rewind(packet);
    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));
    cursor[0] = 0;
    u32* words = reinterpret_cast<u32*>(&cursor[1]);
    words[0] = 0x06008000;
    u32* tag = words + 1;
    owner = static_cast<LibRenderer*>(g_renderer);
    LibDisplayArea* area = &static_cast<LibCameraContext*>(unk94)->display_area;
    LibTextureRequest request;

    switch (unk9d)
    {
    case 0:
        request.size = area->width * ((area->height + 63) & ~63) * 2;
        request.width = area->width;
        request.height = area->height;
        break;
    case 1:
        request.size = 0x80000;
        request.width = 0x200;
        request.height = 0x200;
        break;
    case 2:
        request.size = 0x80000;
        request.width = 0x200;
        request.height = 0x100;
        break;
    }

    s32 psm = unk9d == 2 ? 0 : 2;

    request.psm = psm;
    request.width_log2 = unk9d == 0 ? 10 : 9;

    D_001B6554 = unk9d == 0 ? 1.0f / 1024.0f : 1.0f / area->width;

    D_00508210[0].x = 2045.0f / area->width;
    D_00508210[0].y = 2045.0f / area->height;
    D_00508220[0].x = 0.5f;
    D_00508220[0].y = 0.5f;

    switch (unk9d)
    {
    case 0:
    {
        D_00508210[0].x = (4090.0f * ((float)area->width / 2048.0f)) / (float)area->width;
        D_00508210[0].y = (4090.0f * ((float)area->height / 2048.0f)) / (float)area->height;
        D_00508220[0].x = 0.5f * (area->width / 1024.0f);
        D_00508220[0].y = 0.5f * (area->height / 1024.0f);
        D_001B6558 = 1.0f / 1024.0f;
        request.height_log2 = 10;
        break;
    }
    case 1:
        D_001B6558 = 1.0f / area->height;
        request.height_log2 = 9;
        break;
    case 2:
        D_001B6558 = 1.0f / area->height;
        request.height_log2 = 8;
        break;
    }

    g_texture_cache->release_area_end(request.size);
    g_texture_cache->stamp = 2;
    u32 address = g_texture_cache->find_texture(&request, LIB_TEXTURE_TAG_LATF, 1, 0, 0, 1, 0);

    if (address == 1)
    {
        g_texture_cache->release_unstamped();
        address = g_texture_cache->find_texture(&request, LIB_TEXTURE_TAG_LATF, 1, 0, 0, 1, 0);

        if (address < 2)
        {
            g_texture_cache->stamp = 0;
            unk63 = 0;
            return;
        }
    }

    g_texture_cache->stamp = 0;
    D_001B6560 = g_texture_cache->entries[g_texture_cache->slot_entries[0]].tex0;
    cursor[2] = GIF_TAG_NREG(1) | 10;
    cursor[3] = 0;
    reinterpret_cast<GsGifTag*>(&cursor[2])->fields.register0 = GIF_REGISTER_AD;
    cursor[4] = 0;
    cursor[5] = GS_REGISTER_TEXFLUSH;
    cursor[6] = (u32)(psm << 24 | (address >> 11 | ((u32)request.width >> 6) << 16));
    cursor[7] = GS_REGISTER_FRAME_1;
    cursor[8] = (u64)1 << 32 | 0x32000000;
    cursor[9] = GS_REGISTER_ZBUF_1;
    s32 offset_x = 0;
    s32 offset_y = 0;

    if (camera != 0)
    {
        offset_x = -16.0f * camera->unk3e0;
        offset_y = -16.0f * camera->unk3e4;
    }

    cursor[10] = (s64)(((GS_COORDINATE_CENTRE - (area->width >> 1)) << 4) + offset_x) |
                 ((((s64)GS_COORDINATE_CENTRE - (s64)(area->height >> 1)) << 4) + (s64)offset_y) << 32;
    cursor[11] = GS_REGISTER_XYOFFSET_1;
    cursor += 12;

    switch (unk9d)
    {
    case 0:
        *cursor++ = (area->width - 1) << 16 | ((s64)area->height - 1) << 48;
        break;
    case 1:
        *cursor++ = 0x1FF0000ULL << 32 | 0x1FF0000;
        break;
    case 2:
        *cursor++ = 0xFF0000ULL << 32 | 0x1FF0000;
        break;
    }

    *cursor++ = GS_REGISTER_SCISSOR_1;
    *cursor++ = 0x30000;
    *cursor++ = GS_REGISTER_TEST_1;
    *cursor++ = unk9d == 0 ? 1ULL : 0x61ULL;
    *cursor++ = GS_REGISTER_TEX1_1;
    u32 base = (u32)(func_004DBC70(static_cast<LibCameraContext*>(unk94)) << 13) >> 8;
    *cursor++ = (s64)(s32)(area->unk10 << 20 | (base | (area->width / 64) << 14) | 0x28000000) |
                (0x8000ULL << 16 | 2ULL << 32);
    *cursor++ = GS_REGISTER_TEX0_1;
    *cursor++ = 0x116;
    *cursor++ = GS_REGISTER_PRIM;
    *cursor++ = 0x8080ULL << 16 | 0x8080;
    *cursor++ = GS_REGISTER_RGBAQ;
    s32 strips = area->width / 32;
    s32 left = (GS_COORDINATE_CENTRE - area->width / 2) << 4;
    s32 top = (GS_COORDINATE_CENTRE - area->height / 2) << 4;
    *cursor++ = (s64)strips | GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST;
    *cursor = 0;
    GsGifTag* strip_tag = reinterpret_cast<GsGifTag*>(cursor - 1);
    strip_tag->fields.register0 = GIF_REGISTER_UV;
    strip_tag->fields.register1 = GIF_REGISTER_XYZ2;
    strip_tag->fields.register2 = GIF_REGISTER_UV;
    strip_tag->fields.register3 = GIF_REGISTER_XYZ2;
    cursor++;

    switch (unk9d)
    {
    case 0:
        for (s32 i = 0; i < strips; i++)
        {
            *cursor++ = (s64)(s32)(8 + i * 0x200);
            *cursor++ = ((s64)top << 16 | (s64)(left + i * 0x200)) | (u64)GS_DEPTH_NEAREST << 32;
            *cursor++ = (s64)(s32)(area->height << 20 | ((i + 1) * 0x200 + 8));
            *cursor++ = ((s64)(top + (area->height << 4)) << 16 | (s64)(left + (i + 1) * 0x200)) |
                        (u64)GS_DEPTH_NEAREST << 32;
        }

        break;
    case 1:
    {
        float scale_x = 512.0f / area->width;
        float scale_y = 512.0f / area->height;

        for (s32 i = 0; i < strips; i++)
        {
            *cursor++ = (s64)(s32)((8 + i * 0x200) | 0x80000);
            *cursor++ = ((s64)top << 16 | (s64)(left + (s32)(scale_x * (i * 0x200)))) | (u64)GS_DEPTH_NEAREST << 32;
            *cursor++ = (s64)(s32)(area->height << 20 | ((i + 1) * 0x200 + 8));
            *cursor++ = ((s64)(top + (s32)(8.0f + scale_y * (area->height << 4))) << 16 |
                         (s64)(left + (s32)(scale_x * ((i + 1) * 0x200)))) |
                        (u64)GS_DEPTH_NEAREST << 32;
        }

        break;
    }
    case 2:
    {
        float scale_x = 512.0f / area->width;
        float scale_y = 256.0f / area->height;

        for (s32 i = 0; i < strips; i++)
        {
            *cursor++ = (s64)(s32)((8 + i * 0x200) | 0x80000);
            *cursor++ = ((s64)top << 16 | (s64)(left + (s32)(scale_x * (i * 0x200)))) | (u64)GS_DEPTH_NEAREST << 32;
            *cursor++ = (s64)(s32)(area->height << 20 | ((i + 1) * 0x200 + 8));
            *cursor++ = ((s64)(top + (s32)(8.0f + scale_y * (area->height << 4))) << 16 |
                         (s64)(left + (s32)(scale_x * ((i + 1) * 0x200)))) |
                        (u64)GS_DEPTH_NEAREST << 32;
        }

        break;
    }
    }

    if (unk9d)
    {
        *cursor++ = GIF_TAG_NREG(1) | 2;
        *cursor = 0;
        reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
        cursor++;
        *cursor++ = 2;
        *cursor++ = GS_REGISTER_PRIM;
        *cursor++ = 0;
        *cursor++ = GS_REGISTER_RGBAQ;
        *cursor++ = 5 | GIF_TAG_NREG(1) | GIF_TAG_FLG_REGLIST;
        *cursor = 0;
        reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_XYZ2;
        cursor++;
        s32 right = ((0x7FF - area->width / 2) + request.width) << 4;
        s32 bottom = ((0x7FF - area->height / 2) + (u16)request.height) << 4;
        u64 near_left = ((s64)left | (s64)top << 16) | (u64)1 << 32;
        u64 near_right = ((s64)right | (s64)top << 16) | (u64)1 << 32;
        cursor[0] = near_left;
        cursor[1] = near_right;
        cursor[2] = ((s64)right | (s64)bottom << 16) | (u64)1 << 32;
        cursor[3] = ((s64)left | (s64)bottom << 16) | (u64)1 << 32;
        cursor[4] = near_left;
        cursor += 6;
    }

    *cursor++ = GIF_TAG_NREG(1) | GIF_TAG_EOP | 7;
    *cursor = 0;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
    cursor++;
    *cursor++ = 0x61;
    *cursor++ = GS_REGISTER_TEX1_1;
    *cursor++ = 0;
    *cursor++ = GS_REGISTER_TEXFLUSH;
    *cursor++ = func_004DBCA0(static_cast<LibCameraContext*>(unk94), 0);
    *cursor++ = GS_REGISTER_FRAME_1;
    *cursor++ = func_004DBCA0(static_cast<LibCameraContext*>(unk94), 1);
    *cursor++ = GS_REGISTER_ZBUF_1;
    *cursor++ = func_004DBCA0(static_cast<LibCameraContext*>(unk94), 2);
    *cursor++ = GS_REGISTER_XYOFFSET_1;
    *cursor++ = func_004DBCA0(static_cast<LibCameraContext*>(unk94), 3);
    *cursor++ = GS_REGISTER_SCISSOR_1;
    *cursor++ = func_004DBCA0(static_cast<LibCameraContext*>(unk94), 4);
    *cursor++ = GS_REGISTER_TEST_1;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
    qwc = resident_packet_end_unmask_path3(packet);
    *tag = VIF_DIRECTHL(qwc - 2);
    unk9c = 0;
    unk63 = 1;
}

/** @brief Delete the packet and destroy the object. */
LibClass174840::~LibClass174840()
{
    delete packet;
}

/**
 * @brief Set up the transform and allocate the packet.
 * @param unk94 Stored at unk94.
 */
LibClass174840::LibClass174840(void* unk94)
{
    this->unk94 = unk94;
    unk9c = 0;
    unk9d = 0;
    unk65 = 0;
    type_id = 0x900;
    draw_flags = 0x400;
    unka8 = 0;
    unkac = 0;
    unkae = 0;
    unkb0 = 15632.07421875f;
    unkb4 = 1;
    unkd4 = 10;
    unkd0 = unkd8;
    unkdc = 15632.07421875f;
    unke0 = 1;
    unkda = 0;
    unke4 = 0;
    packet = new (0) LibPacketBuffer(0x80);
    D_001B6560 = 0;
}

/**
 * @brief Set the receiver's byte at offset 0x60 to 8.
 * @param object Receiver to update.
 */
extern "C" void func_0044D070(LibObjectByte60* object)
{
    object->unk60 = 8;
}

/**
 * @brief Return the address of D_00508230.
 * @return The data symbol's address.
 */
extern "C" const void* func_0044D080(void)
{
    return D_00508230;
}

/**
 * @brief Clear the intrusive owner and invoke the base transform release.
 * @param object Transform owner to detach.
 */
extern "C" void func_0044D090(LibTransformOwner* object)
{
    object->owner = 0;
    object->LibTransformOwner::destroy();
}

/** @brief Update the transform and mark the renderer's first pass ready. */
void LibClass1748D0::update()
{
    LibTransform::update();
    static_cast<LibRenderer*>(g_renderer)->unk4458->unk9c = 1;
}

/**
 * @brief Send the packet on VIF1 in normal mode.
 * @param channel DMA channel; unused.
 */
void LibClass1748D0::submit_dma(u32 channel)
{
    dma_pending = 1;
    *D1_QWC = qwc;
    *D1_MADR = resident_packet_get_address(packet);
    *D_STAT = D_STAT_CIS1;
    *D1_CHCR = DMA_CHCR_START | DMA_CHCR_DIR_FROM_MEMORY;
}

/**
 * @brief Finish the packet.
 * @param channel DMA channel; unused.
 */
void LibClass1748D0::complete_dma(u32 channel)
{
    lib_finish_packet(this);
}

/** @brief Close the packet with a DIRECTHL tag for its size and queue it on VIF1. */
void LibClass1748D0::render()
{
    qwc = resident_packet_end_unmask_path3(packet);
    *packet_tag = VIF_DIRECTHL(qwc - 2);
    resident_dma_queue_push(g_vif1_dma_queue, this);
}

/** GS XYZ words as microprogram 0x958 leaves them, with the drawing-kick-off bit in the fourth word. */
struct LibScreenPoint
{
    s32 x;
    s32 y;
    s32 z;
    s32 adc;
} __attribute__((aligned(16)));

/**
 * @brief Write a Gouraud-shaded strip or fan of perspective-textured vertices into the object's packet: each vertex's
 *        colour, its ST from the projected screen point, and its XYZF2, with the drawing kick suppressed for the
 *        vertex and the two after it when a vertex falls outside the drawing area or the depth range.
 * @param object Object whose packet is written.
 * @param count Number of vertices.
 * @param positions Vertex positions.
 * @param attributes Per-vertex attribute vectors for the 0x958 microprogram.
 * @param colors Packed RGBA colour of each vertex.
 * @param blend Nonzero to alpha blend.
 * @param fan Nonzero for a fan, zero for a strip.
 */
extern "C" void func_0044D1D0(LibClass1748D0* object, s32 count, LibVector4* positions, LibVector4* attributes,
                              u32* colors, u8 blend, s32 fan)
{
    if (object->packet == 0)
    {
        return;
    }

    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(object->packet, 0));
    LibCameraContext* display = static_cast<LibRenderer*>(g_renderer)->display;
    LibDisplayArea& area = display->display_area;
    // TODO: Left over from the 2D sibling; only their loads survive, but the game has them.
    s32 left = (GS_COORDINATE_CENTRE - area.width / 2) << 4;
    s32 top = (GS_COORDINATE_CENTRE - area.height / 2) << 4;
    float half_width = 0.5f * (float)area.width;
    float half_height = 0.5f * (float)area.height;
    float right = (float)area.width + (2048.0f - half_width);
    float bottom = (float)area.height + (2048.0f - half_height);
    s32 nearest = object->unk238;
    s32 farthest = object->unk23c;
    *cursor++ = GIF_TAG_NREG(1) | 1;
    *cursor = 0;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
    cursor++;

    if (fan)
    {
        *cursor++ = (s32)((blend ? GS_PRIM_ABE : 0) | 0x1D);
    }
    else
    {
        *cursor++ = (s32)((blend ? GS_PRIM_ABE : 0) | 0x1C);
    }

    *cursor++ = GS_REGISTER_PRIM;
    *cursor++ = (s64)count | GIF_TAG_NREG(3);
    *cursor = 0;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_ST;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register1 = GIF_REGISTER_RGBAQ;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register2 = GIF_REGISTER_XYZF2;
    cursor++;

    LibVector4 screen;
    LibScreenPoint xyz;
    float s;
    float t;
    float s_scale = D_001B6554;
    u8 unclipped = D_001B655C;
    float t_scale = D_001B6558;
    u32 clip = 0;

    for (s32 i = 0; i < count; i++)
    {
        vu0_transform_point(&positions[i]);
        cursor[2] = (u64)(colors[i] & 0xFF) | (u64)(colors[i] & 0xFF00) << 24;
        vu0_start_divide_by_w();
        cursor[3] = (u64)((colors[i] & 0xFF0000) >> 16) | (u64)(colors[i] & 0xFF000000) << 8;
        vu0_scale_by_q();
        vu0_store_point_start_958(&attributes[i], &screen);
        s = s_scale * (half_width + (screen.x - 2048.0f) * object->unk24c);
        t = t_scale * (half_height + (screen.y - 2048.0f) * object->unk250);
        cursor[0] = ((s64)*reinterpret_cast<s32*>(&s) & 0xFFFFFFFF) | (s64)*reinterpret_cast<s32*>(&t) << 32;
        cursor[1] = 0x3F800000;
        cursor += 4;

        if (!unclipped)
        {
            if (!(screen.x <= right))
            {
                clip |= 1;
            }
            else if (!(screen.y <= bottom))
            {
                clip |= 1;
            }
        }

        vu0_wait_store_vf6(&xyz);

        if (xyz.x < 0 || xyz.x > 0xFFFF)
        {
            clip |= 1;
        }
        else if (xyz.y < 0 || xyz.y > 0xFFFF)
        {
            clip |= 1;
        }
        else if (xyz.z < nearest || farthest < xyz.z)
        {
            clip |= 1;
        }

        if (clip & 7)
        {
            xyz.adc = 0x8000;
        }

        *reinterpret_cast<unsigned __int128*>(cursor) = *reinterpret_cast<unsigned __int128*>(&xyz);
        clip <<= 1;
        cursor += 2;
    }

    resident_packet_align_cursor(object->packet, reinterpret_cast<u8*>(cursor));
}

/**
 * @brief Add a textured, perspective-projected triangle strip or fan to the object's packet: each point is
 *        transformed by the matrix in vf1-vf4, its ST coordinates come from the screen position scaled by unk24c /
 *        unk250, and a vertex whose last three points left the screen or depth range is drawn without a kick.
 * @param object Object whose packet to extend.
 * @param count Number of vertices.
 * @param positions Vertex positions.
 * @param attributes Vertex vectors for microprogram 0x958.
 * @param color Vertex color.
 * @param blend Nonzero to alpha blend.
 * @param fan Nonzero for a fan, zero for a strip.
 */
extern "C" void func_0044D600(LibClass1748D0* object, s32 count, LibVector4* positions, LibVector4* attributes,
                              u32 color, u8 blend, s32 fan)
{
    if (object->packet == 0)
    {
        return;
    }

    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(object->packet, 0));
    LibCameraContext* display = static_cast<LibRenderer*>(g_renderer)->display;
    LibDisplayArea& area = display->display_area;
    // TODO: Left over from the 2D sibling; only their loads survive, but the game has them.
    s32 left = (GS_COORDINATE_CENTRE - area.width / 2) << 4;
    s32 top = (GS_COORDINATE_CENTRE - area.height / 2) << 4;
    float half_width = 0.5f * (float)area.width;
    float half_height = 0.5f * (float)area.height;
    float right = (float)area.width + (2048.0f - half_width);
    float bottom = (float)area.height + (2048.0f - half_height);
    s32 nearest = object->unk238;
    s32 farthest = object->unk23c;
    *cursor++ = GIF_TAG_NREG(1) | 2;
    *cursor = 0;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
    cursor++;

    if (fan)
    {
        *cursor++ = (s32)((blend ? GS_PRIM_ABE : 0) | 0x15);
    }
    else
    {
        *cursor++ = (s32)((blend ? GS_PRIM_ABE : 0) | 0x14);
    }

    *cursor++ = GS_REGISTER_PRIM;
    *cursor++ = (u64)0x3F800000 << 32 | color;
    *cursor++ = GS_REGISTER_RGBAQ;
    *cursor++ = (s64)count | GIF_TAG_NREG(2);
    *cursor = 0;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_ST;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register1 = GIF_REGISTER_XYZF2;
    cursor++;

    LibVector4 screen;
    LibScreenPoint xyz;
    float s;
    float t;
    float s_scale = D_001B6554;
    u8 unclipped = D_001B655C;
    float t_scale = D_001B6558;
    u32 clip = 0;

    for (s32 i = 0; i < count; i++)
    {
        vu0_transform_point(&positions[i]);
        vu0_start_divide_by_w();
        vu0_store_projected_start_958(&attributes[i], &screen);
        s = s_scale * (half_width + (screen.x - 2048.0f) * object->unk24c);
        t = t_scale * (half_height + (screen.y - 2048.0f) * object->unk250);
        cursor[0] = ((s64)*reinterpret_cast<s32*>(&s) & 0xFFFFFFFF) | (s64)*reinterpret_cast<s32*>(&t) << 32;

        if (!unclipped)
        {
            if (!(screen.x <= right))
            {
                clip |= 1;
            }
            else if (!(screen.y <= bottom))
            {
                clip |= 1;
            }
        }

        cursor += 2;
        vu0_wait_store_vf6(&xyz);

        if (xyz.x < 0 || xyz.x > 0xFFFF)
        {
            clip |= 1;
        }
        else if (xyz.y < 0 || xyz.y > 0xFFFF)
        {
            clip |= 1;
        }
        else if (xyz.z < nearest || farthest < xyz.z)
        {
            clip |= 1;
        }

        if (clip & 7)
        {
            xyz.adc = 0x8000;
        }

        *reinterpret_cast<unsigned __int128*>(cursor) = *reinterpret_cast<unsigned __int128*>(&xyz);
        clip <<= 1;
        cursor += 2;
    }

    resident_packet_align_cursor(object->packet, reinterpret_cast<u8*>(cursor));
}

/**
 * @brief Add a textured triangle strip or fan, in screen coordinates relative to the display's centre, to the
 *        object's packet.
 * @param object Object whose packet to extend.
 * @param count Number of vertices.
 * @param vertices Vertices.
 * @param depth Depth of every vertex.
 * @param color Vertex colour.
 * @param blend Nonzero to alpha blend.
 * @param fan Nonzero for a triangle fan, zero for a strip.
 */
extern "C" void func_0044D9C0(LibClass1748D0* object, s32 count, const LibScreenVertex* vertices, u32 depth, u32 color,
                              s32 blend, s32 fan)
{
    if (object->packet == 0)
    {
        return;
    }

    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(object->packet, 0));
    LibCameraContext* display = static_cast<LibRenderer*>(g_renderer)->display;
    LibDisplayArea& area = display->display_area;
    s32 left = (GS_COORDINATE_CENTRE - area.width / 2) << 4;
    s32 top = (GS_COORDINATE_CENTRE - area.height / 2) << 4;
    GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor);
    tag->tag = GIF_TAG_NREG(1) | 2;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_AD;

    if (fan)
    {
        cursor[2] = (s32)((blend ? GS_PRIM_ABE : 0) | 0x115);
        cursor += 3;
    }
    else
    {
        cursor[2] = (s32)((blend ? GS_PRIM_ABE : 0) | 0x114);
        cursor += 3;
    }

    cursor[0] = GS_REGISTER_PRIM;
    cursor[1] = color;
    cursor[2] = GS_REGISTER_RGBAQ;
    tag = reinterpret_cast<GsGifTag*>(cursor + 3);
    tag->tag = (u64)count | GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_UV;
    tag->fields.register1 = GIF_REGISTER_XYZ2;
    cursor += 5;

    for (s32 i = 0; i < count; i++)
    {
        cursor[0] = (s32)((s32)(16.0f * vertices[i].u) | (s32)(16.0f * vertices[i].v) << 16);
        cursor[1] = (u64)depth << 32 | ((u64)(left + (s32)(16.0f * vertices[i].x)) | (u64)(top + (s32)(16.0f * vertices[i].y)) << 16);
        cursor += 2;
    }

    resident_packet_align_cursor(object->packet, reinterpret_cast<u8*>(cursor));
}

/** Packet that sets context 1's depth buffer, depth test and clamping for the object's drawing. */
struct LibDepthStatePacket
{
    GsGifTag tag;
    GsRegisterValue registers[3];
};

/**
 * @brief Add the depth state packet to the object's packet: the display's depth buffer with writes enabled, the depth
 * test, and the clamp mode.
 * @param object Object whose packet to extend.
 */
extern "C" void func_0044E080(LibClass1748D0* object)
{
    if (object->packet == 0)
    {
        return;
    }

    LibDepthStatePacket* state = reinterpret_cast<LibDepthStatePacket*>(resident_packet_reserve(object->packet, 0));
    state->tag.tag = GIF_TAG_NREG(1) | 3;
    state->tag.registers = 0;
    state->tag.fields.register0 = GIF_REGISTER_AD;
    state->registers[0].data = *reinterpret_cast<const u32*>(&static_cast<LibRenderer*>(g_renderer)->display->buffers[0].environment.context1.depth_buffer);
    state->registers[0].address = GS_REGISTER_ZBUF_1;
    state->registers[1].data = 0x5000B;
    state->registers[1].address = GS_REGISTER_TEST_1;
    state->registers[2].data = 0xFFFFFFF0ULL;
    state->registers[2].address = GS_REGISTER_CLAMP_1;
    resident_packet_align_cursor(object->packet, reinterpret_cast<u8*>(state + 1));
}

/** TEX0_1 value LibClass1748D0 draws with. */
extern "C" u64 D_001B6560;

/**
 * @brief Read the renderer's ZBUF_1 value.
 * @return First draw buffer's depth buffer register, zero-extended.
 */
static inline u64 lib_renderer_depth_buffer()
{
    return *reinterpret_cast<const u32*>(&static_cast<LibRenderer*>(g_renderer)->display->buffers[0].environment.context1.depth_buffer);
}

/**
 * @brief Start the packet with the drawing state (texture, alpha, depth buffer and test, clamping), then put the
 *        camera's view and projection times the object's matrix, transposed, into vf1-vf4.
 * @param matrix Camera.
 * @param context Opaque caller context; unused.
 */
void LibClass1748D0::build_packet(const void* matrix, void* context)
{
    const LibCamera* camera = static_cast<const LibCamera*>(matrix);

    if (packet == 0)
    {
        return;
    }

    resident_packet_rewind(packet);
    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 0));
    *cursor++ = 0;
    packet_tag = reinterpret_cast<u32*>(cursor) + 1;
    *reinterpret_cast<u32*>(cursor) = 0x06008000;
    *cursor++ = 0;
    *cursor++ = GIF_TAG_NREG(1) | 7;
    *cursor = 0;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
    cursor++;
    *cursor++ = D_001B6560;
    *cursor++ = GS_REGISTER_TEX0_1;
    *cursor++ = 0x80;
    *cursor++ = GS_REGISTER_TEXA;
    *cursor++ = 0;
    *cursor++ = GS_REGISTER_FBA_1;
    *cursor++ = 0x44;
    *cursor++ = GS_REGISTER_ALPHA_1;

    if (unk245)
    {
        *cursor++ = lib_renderer_depth_buffer() | (u64)1 << 32;
    }
    else
    {
        *cursor++ = lib_renderer_depth_buffer();
    }

    *cursor++ = GS_REGISTER_ZBUF_1;

    if (unk244)
    {
        *cursor++ = 0x3000B;
    }
    else
    {
        *cursor++ = 0x5000B;
    }

    *cursor++ = GS_REGISTER_TEST_1;
    *cursor++ = 0xFFFFFFF5ULL;
    *cursor++ = GS_REGISTER_CLAMP_1;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));

    if (!matrix_ready)
    {
        update_transform_matrix();
    }

    LibMatrix44Value screen;
    screen = func_004CF7C0(camera->view_matrix, *get_transform_matrix());
    screen = func_004CF7C0(camera->projection_matrix, screen);
    ee_transpose_matrix(&screen, &screen);
    unk238 = camera->unk3c8 << 4;
    unk23c = camera->unk3cc << 4;
    vu0_load_matrix(&screen);
}

/**
 * @brief Place the bounding sphere at the transform's origin, with the cull radius.
 * @return Bounding sphere.
 */
const LibVector4* LibClass1748D0::get_bounding_sphere()
{
    LibVector4 origin;
    origin.w = 1.0f;
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    vu0_dot_matrix_rows(&transform, &origin, &bounding_sphere);
    bounding_sphere.w = unk248;
    return &bounding_sphere;
}

/** @brief Delete the packet buffer. */
LibClass1748D0::~LibClass1748D0()
{
    delete packet;
}


/** @brief Start with no packet buffer, type ID 0xA00 and the class's draw bucket. */
LibClass1748D0::LibClass1748D0()
{
    packet = 0;
    unk65 = 0;
    type_id = 0xA00;
    unk248 = 1000.0f;
    unk244 = 0;
    unk245 = 1;
    unk24c = 1.0f;
    unk250 = 1.0f;
    set_default_draw_bucket();
}

extern "C" LibVector4 D_00508250[];

extern "C" LibVector4 D_0050A250[];

extern "C" void func_0044D600(LibClass1748D0* object, s32 count, LibVector4* vertices, LibVector4* offsets, u32 unk,
                              u8 blend, s32 unk2);

/**
 * @brief Build a waving grid: each row of the strip is offset by a row sine wave that flips sign every column, and
 *        each column's lower edge by a column sine wave, then draw the rows two at a time.
 * @param matrix View matrix, passed to the base builder.
 * @param context Packet building context, passed to the base builder.
 */
void LibClass174970::build_packet(const void* matrix, void* context)
{
    float offsets[256];
    float y;
    float x;
    float step;
    float next_y;
    float row_step;
    float wave;
    float previous;
    float column_step;

    if (!packet)
    {
        unk63 = 0;
        return;
    }

    LibClass1748D0::build_packet(matrix, context);
    u8 blend = 0;

    if (alpha)
    {
        resident_packet_set_alpha_1(packet, alpha);
        blend = 1;
    }

    s32 row_count = rows;
    s32 column_count = columns;
    y = top;
    next_y = y + height / ((float)row_count - 1.0f);
    row_step = 1.0f / row_count;
    column_step = 1.0f / column_count;

    for (s32 i = 0; i < column_count; i++)
    {
        offsets[i] = column_amplitude * lib_sine(column_phase + column_step * (6.2831855f * column_frequency * (float)(i + 1)));
    }

    wave = row_amplitude * lib_sine(row_phase);

    for (s32 row = 0; row < row_count; row++)
    {
        previous = wave;
        wave = row_amplitude * lib_sine(row_phase + row_step * (6.2831855f * row_frequency * (float)(row + 1)));
        x = left;
        step = width / ((float)column_count - 1.0f);

        if (row == 0)
        {
            for (s32 i = 0; i < column_count; i++)
            {
                float offset = offsets[i];

                D_00508250[i * 2].x = x;
                D_00508250[i * 2].y = y;
                D_00508250[i * 2].z = 0.0f;
                D_00508250[i * 2 + 1].x = x;
                D_00508250[i * 2 + 1].y = next_y;
                D_00508250[i * 2 + 1].z = 0.0f;
                D_0050A250[i * 2].x = x + previous;
                D_0050A250[i * 2].y = y - offset;
                D_0050A250[i * 2].z = 0.0f;
                D_0050A250[i * 2 + 1].x = x + wave;
                D_0050A250[i * 2 + 1].y = next_y + offset;
                D_0050A250[i * 2 + 1].z = 0.0f;
                previous *= -1.0f;
                wave *= -1.0f;
                x += step;
            }

            func_0044D600(this, column_count * 2, D_00508250, D_0050A250, unk298, blend, 0);
        }
        else
        {
            for (s32 i = 0; i < column_count; i++)
            {
                copy_vector(&D_00508250[i * 2], &D_00508250[i * 2 + 1]);
                copy_vector(&D_0050A250[i * 2], &D_0050A250[i * 2 + 1]);
            }

            float sign = (row & 1) ? 1.0f : -1.0f;

            for (s32 i = 0; i < column_count; i++)
            {
                D_00508250[i * 2 + 1].y = next_y;
                D_0050A250[i * 2 + 1].x = x + wave;
                float offset = offsets[i];

                D_0050A250[i * 2 + 1].y = next_y + offset * sign;
                wave *= -1.0f;
                x += step;
            }

            func_0044D600(this, column_count * 2, D_00508250, D_0050A250, unk298, blend, 0);
        }

        y = next_y;
        next_y += height / ((float)row_count - 1.0f);
    }

    func_0044E080(this);
    unk63 = 1;
}

/** @brief Destroy the transform. */
LibClass174970::~LibClass174970()
{
}

/**
 * @brief Set the grid size and replace the packet buffer with one big enough for it.
 * @param columns Number of columns.
 * @param rows Number of rows.
 */
void LibClass174970::set_grid_size(s32 columns, s32 rows)
{
    this->columns = columns;
    this->rows = rows;
    delete packet;
    packet = new (0) LibPacketBuffer(columns * rows * 6 + rows * 16 + 0x20);
}

/** @brief Start with type ID 0xA02 and no buffers. */
LibClass174970::LibClass174970()
{
    type_id = 0xA02;
    packet = 0;
}

extern "C" u32 D_0050C250[];

/**
 * @brief Build a waving disc: rows of rings from the inner to the outer radius, each ring turned by its own sine
 *        wave and shaded between the inner and outer colours; a fan for the first ring when the rings don't spread.
 * @param matrix View matrix, passed to the base builder.
 * @param context Packet building context, passed to the base builder.
 */
void LibClass174AC0::build_packet(const void* matrix, void* context)
{
    LibVector4 pair;
    // TODO: These are all declared up front, in this order, only for the target's float registers; a guessed shape.
    float outer_red;
    float angle;
    float outer_green;
    float row_step;
    float row_step2;
    float column_step;
    float first_offset;
    float offset;
    float step;
    float radius;
    float next_radius;
    float red;
    float green;
    float blue;

    if (!packet || !samples)
    {
        unk63 = 0;
        return;
    }

    LibClass1748D0::build_packet(matrix, context);
    u8 blend = 0;

    if (alpha)
    {
        resident_packet_set_alpha_1(packet, alpha);
        blend = 1;
    }

    s32 row_count = rows;
    s32 column_count = columns;
    u8 closed = 1;
    step = (unk288 - unk284) / (row_count - 1);
    radius = unk284;

    if (step > 1.0e-6)
    {
        closed = 0;
    }

    next_radius = step + radius;
    red = first_color & 0xFF;
    green = (first_color & 0xFF00) >> 8;
    blue = (first_color & 0xFF0000) >> 16;
    float alpha_value = (first_color & 0xFF000000) >> 24;
    outer_red = second_color & 0xFF;
    outer_green = (second_color & 0xFF00) >> 8;
    float outer_blue = (second_color & 0xFF0000) >> 16;
    float outer_alpha = (second_color & 0xFF000000) >> 24;
    row_step = 1.0f / row_count;
    float* table = static_cast<float*>(samples);
    column_step = 1.0f / (column_count - 1.0f);
    row_step2 = 1.0f / (row_count - 1.0f);
    first_offset = unk268 * lib_sine(unk270);

    for (s32 row = 0; row < row_count; row++)
    {
        float t = row + 1;
        LibVector4* positions = D_00508250;
        LibVector4* offsets = D_0050A250;
        u32* colors = D_0050C250;
        u32 color = (s32)(red + row_step * (t * (outer_red - red))) |
                    (s32)(green + row_step * (t * (outer_green - green))) << 8 |
                    (s32)(blue + row_step * (t * (outer_blue - blue))) << 16 |
                    (s32)(alpha_value + row_step * (t * (outer_alpha - alpha_value))) << 24;
        offset = (unk268 + row_step2 * (unk27c * row)) * lib_sine(unk270 + row_step * (6.2831855f * unk26c * t)) +
                 row_step * (unk274 * (row + 1));

        switch (row)
        {
        case 0:
            if (closed)
            {
                LibVector4* fan_positions = &D_00508250[column_count - 1];
                LibVector4* fan_offsets = &D_0050A250[column_count - 1];
                u32* fan_colors = &D_0050C250[column_count - 1];
                *reinterpret_cast<unsigned __int128*>(fan_positions) = 0;
                *reinterpret_cast<unsigned __int128*>(fan_offsets) = 0;
                *fan_colors = first_color;

                positions = fan_positions + 1;
                offsets = fan_offsets + 1;
                colors = fan_colors + 1;

                for (s32 i = 0; i < column_count; i++)
                {
                    positions->x = next_radius * table[i * 2];
                    positions->y = next_radius * table[i * 2 + 1];
                    positions->z = 0.0f;
                    positions++;
                    lib_compute_sine_cosine_pair(offset + 6.2831855f * i * column_step, &pair);
                    offsets->x = pair.z * next_radius;
                    offsets->y = pair.w * next_radius;
                    offsets->z = 0.0f;
                    offsets++;
                    *colors++ = color;
                }

                func_0044D1D0(this, column_count + 1, fan_positions, fan_offsets, fan_colors, blend, 1);
            }
            else
            {
                for (s32 i = 0; i < column_count; i++)
                {
                    positions[0].x = radius * table[i * 2];
                    positions[0].y = radius * table[i * 2 + 1];
                    positions[0].z = 0.0f;
                    angle = 6.2831855f * i * column_step;
                    lib_compute_sine_cosine_pair(first_offset + angle, &pair);
                    offsets[0].x = pair.z * radius;
                    offsets[0].y = pair.w * radius;
                    offsets[0].z = 0.0f;
                    colors[0] = first_color;
                    positions[1].x = next_radius * table[i * 2];
                    positions[1].y = next_radius * table[i * 2 + 1];
                    positions[1].z = 0.0f;
                    positions += 2;
                    lib_compute_sine_cosine_pair(offset + angle, &pair);
                    offsets[1].x = pair.z * next_radius;
                    offsets[1].y = pair.w * next_radius;
                    offsets[1].z = 0.0f;
                    colors[1] = color;
                    offsets += 2;
                    colors += 2;
                }

                func_0044D1D0(this, column_count * 2, D_00508250, D_0050A250, D_0050C250, blend, 0);
            }

            break;
        case 1:
            if (closed)
            {
                for (s32 i = 0; i < column_count; i++)
                {
                    copy_vector(&D_00508250[i * 2], &D_00508250[i + column_count]);
                    copy_vector(&D_0050A250[i * 2], &D_0050A250[i + column_count]);
                    D_0050C250[i * 2] = D_0050C250[i + column_count];
                }

                goto strip;
            }

        default:
            for (s32 i = 0; i < column_count; i++)
            {
                copy_vector(&D_00508250[i * 2], &D_00508250[i * 2 + 1]);
                copy_vector(&D_0050A250[i * 2], &D_0050A250[i * 2 + 1]);
                D_0050C250[i * 2] = D_0050C250[i * 2 + 1];
            }

        strip:
            positions++;
            colors++;
            offsets++;

            for (s32 i = 0; i < column_count; i++)
            {
                positions->x = next_radius * table[i * 2];
                positions->y = next_radius * table[i * 2 + 1];
                positions += 2;
                lib_compute_sine_cosine_pair(offset + 6.2831855f * i * column_step, &pair);
                offsets->x = pair.z * next_radius;
                offsets->y = pair.w * next_radius;
                *colors = color;
                offsets += 2;
                colors += 2;
            }

            func_0044D1D0(this, column_count * 2, D_00508250, D_0050A250, D_0050C250, blend, 0);
            break;
        }

        next_radius += step;
    }

    func_0044E080(this);
    unk63 = 1;
}

/** @brief Free the sample buffer. */
LibClass174AC0::~LibClass174AC0()
{
    ::operator delete(samples);
}

/**
 * @brief Set the grid size (2 to 256 columns, at least 2 rows), reallocate the packet and refill the sample table
 *        with the cosine and sine of each column's angle around a full turn; drops the packet when the table can't
 *        be allocated.
 * @param columns Column count.
 * @param rows Row count.
 */
void LibClass174AC0::func_0044FDA0(s32 columns, s32 rows)
{
    if (columns > 256)
    {
        columns = 256;
    }

    if (columns < 2)
    {
        columns = 2;
    }

    this->columns = columns;

    if (rows < 2)
    {
        rows = 2;
    }

    this->rows = rows;
    delete packet;
    packet = new (0) LibPacketBuffer(rows * 16 + columns * rows * 6 + 0x20);

    if (packet == 0)
    {
        return;
    }

    ::operator delete(samples);
    samples = new (0) float[columns * 2];

    if (samples == 0)
    {
        delete packet;
        packet = 0;
        return;
    }

    for (s32 i = 0; i < columns; i++)
    {
        LibVector4 pair;

        lib_compute_sine_cosine_pair(6.2831855f * i / (columns - 1.0f), &pair);
        static_cast<float*>(samples)[i * 2] = pair.z;
        static_cast<float*>(samples)[i * 2 + 1] = pair.w;
    }
}

/** @brief Start with type ID 0xA02 and no buffers. */
LibClass174AC0::LibClass174AC0()
{
    type_id = 0xA02;
    packet = 0;
    samples = 0;
}

/**
 * @brief Build a waving disc: rows of rings from the inner to the outer radius, shaded between the two colours; each
 *        ring's offsets swell with a sine wave and, when twisted, turn by the row's twist angle.
 * @param matrix View matrix, passed to the base builder.
 * @param context Packet building context, passed to the base builder.
 */
void LibClass174B70::build_packet(const void* matrix, void* context)
{
    LibVector4 pair;

    if (!packet || !samples)
    {
        unk63 = 0;
        return;
    }

    LibClass1748D0::build_packet(matrix, context);
    u8 blend = 0;

    if (alpha)
    {
        resident_packet_set_alpha_1(packet, alpha);
        blend = 1;
    }

    s32 row_count = rows;
    s32 column_count = columns;
    u8 closed = 1;
    float step = (unk288 - unk284) / (row_count - 1);
    float radius = unk284;

    if (step > 1.0e-6)
    {
        closed = 0;
    }

    float next_radius = radius + step;
    float red = first_color & 0xFF;
    float green = (first_color & 0xFF00) >> 8;
    float blue = (first_color & 0xFF0000) >> 16;
    float alpha_value = (first_color & 0xFF000000) >> 24;
    float outer_red = second_color & 0xFF;
    float outer_green = (second_color & 0xFF00) >> 8;
    float outer_blue = (second_color & 0xFF0000) >> 16;
    float outer_alpha = (second_color & 0xFF000000) >> 24;
    float row_step = 1.0f / row_count;
    float* table = static_cast<float*>(samples);
    float row_step2 = 1.0f / (row_count - 1.0f);
    float column_step = 1.0f / (column_count - 1.0f);

    for (s32 row = 0; row < row_count; row++)
    {
        LibVector4* positions = D_00508250;
        LibVector4* offsets = D_0050A250;
        u32* colors = D_0050C250;
        // TODO: twist is declared before t only for the target's register order; a guessed shape.
        float twist;
        float t = row + 1;
        twist = row_step * (unk274 * t);
        float swell = row_step * (unk278 * t);
        u32 color = (s32)(red + row_step * (t * (outer_red - red))) |
                    (s32)(green + row_step * (t * (outer_green - green))) << 8 |
                    (s32)(blue + row_step * (t * (outer_blue - blue))) << 16 |
                    (s32)(alpha_value + row_step * (t * (outer_alpha - alpha_value))) << 24;
        float offset_radius = swell + (next_radius + (unk268 + row_step2 * (unk27c * row)) *
                                                        lib_sine(unk270 + row_step * (6.2831855f * unk26c * t)));

        if (twist == 0.0f)
        {
            switch (row)
            {
            case 0:
                if (closed)
                {
                    LibVector4* fan_positions = &D_00508250[column_count - 1];
                    LibVector4* fan_offsets = &D_0050A250[column_count - 1];
                    u32* fan_colors = &D_0050C250[column_count - 1];
                    *reinterpret_cast<unsigned __int128*>(fan_positions) = 0;
                    *reinterpret_cast<unsigned __int128*>(fan_offsets) = 0;
                    *fan_colors = first_color;

                    positions = fan_positions + 1;
                    offsets = fan_offsets + 1;
                    colors = fan_colors + 1;

                    for (s32 i = 0; i < column_count; i++)
                    {
                        positions->x = next_radius * table[i * 2];
                        positions->y = next_radius * table[i * 2 + 1];
                        positions->z = 0.0f;
                        positions++;
                        offsets->x = offset_radius * table[i * 2];
                        offsets->y = offset_radius * table[i * 2 + 1];
                        offsets->z = 0.0f;
                        offsets++;
                        *colors++ = color;
                    }

                    func_0044D1D0(this, column_count + 1, fan_positions, fan_offsets, fan_colors, blend, 1);
                }
                else
                {
                    for (s32 i = 0; i < column_count; i++)
                    {
                        positions[0].x = radius * table[i * 2];
                        positions[0].y = radius * table[i * 2 + 1];
                        positions[0].z = 0.0f;
                        offsets[0].x = (offset_radius - step) * table[i * 2];
                        offsets[0].y = (offset_radius - step) * table[i * 2 + 1];
                        offsets[0].z = 0.0f;
                        colors[0] = first_color;
                        positions[1].x = next_radius * table[i * 2];
                        positions[1].y = next_radius * table[i * 2 + 1];
                        positions[1].z = 0.0f;
                        offsets[1].x = offset_radius * table[i * 2];
                        offsets[1].y = offset_radius * table[i * 2 + 1];
                        offsets[1].z = 0.0f;
                        colors[1] = color;
                        positions += 2;
                        offsets += 2;
                        colors += 2;
                    }

                    func_0044D1D0(this, column_count * 2, D_00508250, D_0050A250, D_0050C250, blend, 0);
                }

                break;
            case 1:
                if (closed)
                {
                    for (s32 i = 0; i < column_count; i++)
                    {
                        copy_vector(&D_00508250[i * 2], &D_00508250[i + column_count]);
                        copy_vector(&D_0050A250[i * 2], &D_0050A250[i + column_count]);
                        D_0050C250[i * 2] = D_0050C250[i + column_count];
                    }

                    goto strip;
                }

            default:
                for (s32 i = 0; i < column_count; i++)
                {
                    copy_vector(&D_00508250[i * 2], &D_00508250[i * 2 + 1]);
                    copy_vector(&D_0050A250[i * 2], &D_0050A250[i * 2 + 1]);
                    D_0050C250[i * 2] = D_0050C250[i * 2 + 1];
                }

            strip:
                positions++;
                colors++;
                offsets++;

                for (s32 i = 0; i < column_count; i++)
                {
                    positions->x = next_radius * table[i * 2];
                    positions->y = next_radius * table[i * 2 + 1];
                    offsets->x = offset_radius * table[i * 2];
                    offsets->y = offset_radius * table[i * 2 + 1];
                    *colors = color;
                    positions += 2;
                    offsets += 2;
                    colors += 2;
                }

                func_0044D1D0(this, column_count * 2, D_00508250, D_0050A250, D_0050C250, blend, 0);
                break;
            }
        }
        else
        {
            switch (row)
            {
            case 0:
                if (closed)
                {
                    LibVector4* fan_positions = &D_00508250[column_count - 1];
                    LibVector4* fan_offsets = &D_0050A250[column_count - 1];
                    u32* fan_colors = &D_0050C250[column_count - 1];
                    *reinterpret_cast<unsigned __int128*>(fan_positions) = 0;
                    *reinterpret_cast<unsigned __int128*>(fan_offsets) = 0;
                    *fan_colors = first_color;

                    positions = fan_positions + 1;
                    offsets = fan_offsets + 1;
                    colors = fan_colors + 1;

                    for (s32 i = 0; i < column_count; i++)
                    {
                        positions->x = next_radius * table[i * 2];
                        positions->y = next_radius * table[i * 2 + 1];
                        positions->z = 0.0f;
                        positions++;
                        lib_compute_sine_cosine_pair(twist + 6.2831855f * i * column_step, &pair);
                        offsets->x = pair.z * offset_radius;
                        offsets->y = pair.w * offset_radius;
                        offsets->z = 0.0f;
                        offsets++;
                        *colors++ = color;
                    }

                    func_0044D1D0(this, column_count + 1, fan_positions, fan_offsets, fan_colors, blend, 1);
                }
                else
                {
                    for (s32 i = 0; i < column_count; i++)
                    {
                        float angle = 6.2831855f * i * column_step;

                        lib_compute_sine_cosine_pair(angle, &pair);
                        positions[0].x = radius * table[i * 2];
                        positions[0].y = radius * table[i * 2 + 1];
                        positions[0].z = 0.0f;
                        offsets[0].x = pair.z * (offset_radius - step);
                        offsets[0].y = pair.w * (offset_radius - step);
                        offsets[0].z = 0.0f;
                        colors[0] = first_color;
                        lib_compute_sine_cosine_pair(twist + angle, &pair);
                        positions[1].x = next_radius * table[i * 2];
                        positions[1].y = next_radius * table[i * 2 + 1];
                        positions[1].z = 0.0f;
                        positions += 2;
                        offsets[1].x = pair.z * offset_radius;
                        offsets[1].y = pair.w * offset_radius;
                        offsets[1].z = 0.0f;
                        colors[1] = color;
                        offsets += 2;
                        colors += 2;
                    }

                    func_0044D1D0(this, column_count * 2, D_00508250, D_0050A250, D_0050C250, blend, 0);
                }

                break;
            case 1:
                if (closed)
                {
                    for (s32 i = 0; i < column_count; i++)
                    {
                        copy_vector(&D_00508250[i * 2], &D_00508250[i + column_count]);
                        copy_vector(&D_0050A250[i * 2], &D_0050A250[i + column_count]);
                        D_0050C250[i * 2] = D_0050C250[i + column_count];
                    }

                    goto twisted_strip;
                }

            default:
                for (s32 i = 0; i < column_count; i++)
                {
                    copy_vector(&D_00508250[i * 2], &D_00508250[i * 2 + 1]);
                    copy_vector(&D_0050A250[i * 2], &D_0050A250[i * 2 + 1]);
                    D_0050C250[i * 2] = D_0050C250[i * 2 + 1];
                }

            twisted_strip:
                positions++;
                colors++;
                offsets++;

                for (s32 i = 0; i < column_count; i++)
                {
                    positions->x = next_radius * table[i * 2];
                    positions->y = next_radius * table[i * 2 + 1];
                    positions += 2;
                    lib_compute_sine_cosine_pair(twist + 6.2831855f * i * column_step, &pair);
                    offsets->x = pair.z * offset_radius;
                    offsets->y = pair.w * offset_radius;
                    *colors = color;
                    offsets += 2;
                    colors += 2;
                }

                func_0044D1D0(this, column_count * 2, D_00508250, D_0050A250, D_0050C250, blend, 0);
                break;
            }
        }

        next_radius += step;
    }

    func_0044E080(this);
    unk63 = 1;
}

/** @brief Free the sample buffer. */
LibClass174B70::~LibClass174B70()
{
    ::operator delete(samples);
}

/**
 * @brief Set the grid size (2 to 256 columns, at least 2 rows), reallocate the packet and refill the sample table
 *        with the cosine and sine of each column's angle around a full turn.
 * @param columns Column count.
 * @param rows Row count.
 */
void LibClass174B70::func_00451850(s32 columns, s32 rows)
{
    if (columns > 256)
    {
        columns = 256;
    }

    if (columns < 2)
    {
        columns = 2;
    }

    this->columns = columns;

    if (rows < 2)
    {
        rows = 2;
    }

    this->rows = rows;
    delete packet;
    packet = new (0) LibPacketBuffer(rows * 16 + columns * rows * 6 + 0x20);
    ::operator delete(samples);
    samples = new (0) float[columns * 2];

    for (s32 i = 0; i < columns; i++)
    {
        LibVector4 pair;

        lib_compute_sine_cosine_pair(6.2831855f * i / (columns - 1.0f), &pair);
        static_cast<float*>(samples)[i * 2] = pair.z;
        static_cast<float*>(samples)[i * 2 + 1] = pair.w;
    }
}

/** @brief Start with type ID 0xA01 and no buffers. */
LibClass174B70::LibClass174B70()
{
    type_id = 0xA01;
    packet = 0;
    samples = 0;
}

/**
 * @brief Store three values, the third as turns.
 * @param values Three values.
 */
void LibClass174B70::func_00451A60(const float* values)
{
    unk268 = values[0];
    unk26c = values[1];
    unk270 = 3.1415927f * (2.0f * values[2]);
}

/**
 * @brief Store three values, the first as degrees.
 * @param values Three values.
 */
void LibClass174B70::func_00451AA0(const float* values)
{
    unk274 = DEGREES_TO_RADIANS * values[0];
    unk278 = values[1];
    unk27c = values[2];
}

/**
 * @brief Store three values: the first as degrees, the third as turns.
 * @param values Three values.
 */
void LibClass174AC0::func_00451AD0(const float* values)
{
    unk268 = DEGREES_TO_RADIANS * values[0];
    unk26c = values[1];
    unk270 = 3.1415927f * (2.0f * values[2]);
}

/**
 * @brief Store three values, the first and third as degrees.
 * @param values Three values.
 */
void LibClass174AC0::func_00451B20(const float* values)
{
    unk274 = DEGREES_TO_RADIANS * values[0];
    unk278 = values[1];
    unk27c = DEGREES_TO_RADIANS * values[2];
}

/**
 * @brief Pick 0x200020 for codes whose low four bits are below 14, else 0x200030.
 * @param code Code.
 * @return Selected value.
 */
extern "C" s32 func_00451B60(s32 code)
{
    return (code & 0xF) < 14 ? 0x200020 : 0x200030;
}

/**
 * @brief Test whether a code is in 1-10, 14-231 or from 301 on, other than 121 and 202.
 * @param code Code to test.
 * @return 1 when it is.
 */
extern "C" s32 func_00451B90(s32 code)
{
    if (code == 121 || code == 202)
    {
        return 0;
    }

    if ((code > 0 && code <= 10) || (code >= 14 && code <= 231) || code > 300)
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Upload a resource's image blocks into VRAM rows, packing them left to right across 1024 pixels, and wait
 *        for the transfer.
 * @param source Resource with the block layout.
 * @param start First destination row.
 * @param count Number of blocks.
 * @return The data after the last uploaded block.
 */
extern "C" u8* func_00451C00(LibResourceHeader* source, s32 start, s32 count)
{
    u64* packet = static_cast<u64*>(memalign(0x80, (count << 7) + 0x110));
    u8* data = reinterpret_cast<u8*>(source) + source->offsets[3];
    s32 limit = (0x400 / source->unk30) * source->unk30;
    s32 x = 0;
    u64* cursor = packet;

    for (s32 i = 0; i < count; i++)
    {
        cursor[0] = DMA_TAG(6, DMA_TAG_ID_CNT, 0);
        cursor[2] = GIF_TAG_NREG(1) | 4;
        cursor[3] = 0xE;
        cursor[4] = (u64)0x24100000 << 32;
        cursor[5] = GS_REGISTER_BITBLTBUF;
        cursor[6] = ((u64)x << 32) | ((u64)start << 48);
        cursor[7] = GS_REGISTER_TRXPOS;
        cursor[8] = source->unk30 | ((u64)source->unk34 << 32);
        cursor[9] = GS_REGISTER_TRXREG;
        cursor[10] = 0;
        cursor[11] = GS_REGISTER_TRXDIR;
        cursor[12] = (source->unk24 / 16) | (GIF_TAG_FLG_IMAGE | GIF_TAG_EOP);
        cursor[13] = 0;
        cursor[14] = DMA_TAG(source->unk24 / 16, DMA_TAG_ID_REF, data);
        x += source->unk30;
        cursor += 16;

        if (x >= limit)
        {
            start += source->unk34;
            x = 0;
        }

        data += source->unk28;
    }

    *cursor = DMA_TAG_ID_END;
    FlushCache(0);
    func_004DC4F0(g_packet_queue, 3, 0, packet, 0, 0);
    func_004DBEE0(g_packet_queue, 0);
    free_guess(packet);
    FlushCache(0);
    return data;
}

/**
 * @brief Return the entry's type code.
 * @return 35.
 */
s32 LibClass174C20::func_slot14()
{
    return 35;
}

/**
 * @brief Scale a copy of a vector.
 * @param vector Vector to scale.
 * @param scale Factor to multiply by.
 * @return The scaled copy.
 */
static inline FieldVec4B lib_grid_scaled(const FieldVec4B& vector, const float& scale)
{
    FieldVec4B result = vector;
    return result *= scale;
}

/**
 * @brief Read a float through a reference into a local copy.
 * @param value Value to read.
 * @return The copy.
 */
static inline float lib_grid_copy(const float& value)
{
    float result = value;
    return result;
}

/**
 * @brief Interpolate a cell array bilinearly over the four cells around a point.
 * @param cells Cell array.
 * @param cell Top-left cell index.
 * @param stride Cells per row.
 * @param x Position across the cell, from 0 to 1.
 * @param y Position down the cell, from 0 to 1.
 * @return The interpolated value.
 */
static inline float lib_grid_bilinear(const float* cells, s32 cell, s32 stride, float x, float y)
{
    float result = (1.0f - y) * ((1.0f - x) * cells[cell]);
    result += (1.0f - y) * (x * cells[cell + 1]);
    result += y * ((1.0f - x) * cells[cell + stride]);
    result += y * (x * cells[cell + stride + 1]);
    return result;
}

/**
 * @brief Sample the grid at a position: both depth arrays and the cell values, each interpolated bilinearly over
 *        the four cells around it.
 * @param entry Grid entry.
 * @param position Position to sample.
 * @param depth Receives the second array's value, or zero off the grid.
 * @param value Receives the interpolated cell value; unchanged off the grid.
 * @return The first array's value, or zero off the grid.
 */
extern "C" float func_00451E30(LibClass174C20* entry, const LibVector4* position, float* depth, FieldVec4B* value)
{
    s32 stride = entry->header->columns + 2;
    s32 cell;
    float x;
    float y;

    if (!func_00452390(entry, position, &cell, &x, &y))
    {
        *depth = 0.0f;
        return 0.0f;
    }

    float result = lib_grid_bilinear(entry->unk40, cell, stride, x, y);
    *depth = lib_grid_bilinear(entry->unk44, cell, stride, x, y);
    FieldVec4B* values = reinterpret_cast<FieldVec4B*>(entry->unk4c);
    // TODO: The reference, the second 1 - x and the late corner_x copy only give the original's float register order;
    // I haven't found a plainer source for them.
    const float& inverse_x = 1.0f - x;
    FieldVec4B sum = lib_grid_scaled(lib_grid_scaled(values[cell], inverse_x), 1.0f - y);
    sum += lib_grid_scaled(lib_grid_scaled(values[cell + 1], x), 1.0f - y);
    sum += lib_grid_scaled(lib_grid_scaled(values[cell + stride], 1.0f - x), y);
    const float corner_x = lib_grid_copy(x);
    sum += lib_grid_scaled(lib_grid_scaled(values[cell + stride + 1], corner_x), y);
    value->set(sum);
    return result;
}

/**
 * @brief Add an amount at a position, spread bilinearly over the four cells around it.
 * @param entry Grid entry.
 * @param position Position to add at.
 * @param amount Amount to add.
 */
extern "C" void func_00452270(LibClass174C20* entry, const LibVector4* position, float amount)
{
    s32 stride = entry->header->columns + 2;
    s32 cell;
    float x;
    float y;

    if (func_00452390(entry, position, &cell, &x, &y))
    {
        float* cells = entry->unk44;

        cells[cell] += amount * ((1.0f - x) * (1.0f - y));
        cells[cell + 1] += amount * (x * (1.0f - y));
        cells[cell + stride] += amount * ((1.0f - x) * y);
        cells[cell + stride + 1] += amount * (x * y);
    }
}

/**
 * @brief Find the grid cell a position falls in, in the space of the entry's transform, and where in the cell.
 * @param entry Grid entry.
 * @param position Position to look up.
 * @param cell Receives the cell index (one cell of border on every side).
 * @param x Receives the position across the cell, from 0 to 1.
 * @param y Receives the position down the cell, from 0 to 1.
 * @return One when the position is over the grid, otherwise zero.
 */
extern "C" s32 func_00452390(LibClass174C20* entry, const LibVector4* position, s32* cell, float* x, float* y)
{
    LibVector4 local;

    if (entry->root == 0)
    {
        return 0;
    }

    if (!entry->root->matrix_ready)
    {
        entry->root->update_transform_matrix();
        mark_transpose_current(entry->root);
        func_004D9E70(entry->root);
    }
    else if (!entry->root->unk20e_0)
    {
        transpose_transform(entry->root);
        func_004D9E70(entry->root);
    }
    else if (!entry->root->unk20e_2)
    {
        func_004D9E70(entry->root);
    }

    entry->root->to_local(position, &local);
    s32 width = entry->header->columns;
    s32 height = entry->header->rows;
    float size = entry->header->cell_size;
    float left = entry->header->left;
    float top = entry->header->top;
    float right = left + size * (width - 1);
    float bottom = top + size * (height - 1);

    if (local.x < left || !(local.x <= right) || local.z < top || !(local.z <= bottom))
    {
        return 0;
    }

    s32 column = (local.x - left) / size;
    s32 row = (local.z - top) / size;
    width += 2;
    *x = (local.x - column * size - left) / size;
    *y = (local.z - row * size - top) / size;
    *cell = (column + 1) + (row + 1) * width;
    return 1;
}

/**
 * @brief Fill the output's vertices for a bit: each vertex's cell index picks its depth (stored in y) and its
 *        16-byte value.
 * @param output Output to fill.
 * @param index Bit index, which picks the record of cell indices.
 */
void LibClass174C20::func_slot10(LibEntryOutput* output, s32 index)
{
    LibVector4* vectors = output->vectors;
    LibClass173490Entry* values = output->values;
    u16* cells = static_cast<u16*>(output->records[index]);
    s32 count = output->count;
    float* depths = unk40;
    LibClass173490Entry* entries = unk4c;

    for (s32 i = 0; i < count; i++)
    {
        u16 cell = *cells++;

        vectors->y = depths[cell];
        *values = entries[cell];
        vectors++;
        values++;
    }
}

/**
 * @brief Run one step of the ripple grid: drop a random ripple when enabled, spread the heights into the
 *        velocities (only on masked cells unless the grid is unmasked), move the masked heights, then rebuild each
 *        cell's normal on VU0. Rewind the records.
 * @param root Model transform the grid belongs to.
 * @return One.
 */
s32 LibClass174C20::func_slot1C(LibTransform* root)
{
    this->root = root;
    s32 depth = header->rows + 2;
    s32 width = header->columns + 2;
    float* height = unk40;
    float* velocity = unk44;
    LibClass173490Entry* normals = unk4c;

    if (header->random_drops)
    {
        s32 x = resident_random_below(width - 2) + 1;
        s32 y = resident_random_below(depth - 2) + 1;
        velocity[x + y * width] += header->drop_strength;
    }

    float* mask = reinterpret_cast<float*>(unk48);
    float step = header->speed * g_frame_seconds;

    if (header->unmasked)
    {
        for (s32 y = 1; y < depth - 1; y++)
        {
            for (s32 x = 1; x < width - 1; x++)
            {
                s32 cell = x + y * width;
                float sum = height[cell - 1];
                sum += height[cell + 1];
                sum += height[cell - width];
                sum += height[cell + width];
                sum -= 4.0f * height[cell];
                velocity[cell] += sum * step;
            }
        }
    }
    else
    {
        for (s32 y = 1; y < depth - 1; y++)
        {
            s32 next = y * width + 1;

            for (s32 x = width - 2; x != 0; x--)
            {
                s32 cell = next++;
                float weight = mask[cell];

                if (weight != 0.0f)
                {
                    float sum = height[cell - 1];
                    sum += height[cell + 1];
                    sum += height[cell - width];
                    sum += height[cell + width];
                    sum -= 4.0f * height[cell];
                    velocity[cell] = weight * (velocity[cell] + sum * step);
                }
            }
        }
    }

    for (s32 y = 0; y < depth; y++)
    {
        s32 next = y * width;

        for (s32 x = width; x != 0; x--)
        {
            s32 cell = next++;

            if (mask[cell] != 0.0f)
            {
                height[cell] += g_frame_seconds * velocity[cell];
            }
        }
    }

    LibVector4 slope;
    slope.y = -header->cell_size;
    vu0_set_vf31_one();

    for (s32 y = 1; y < depth; y++)
    {
        s32 cell = y * width + 1;
        const LibVector4* first = &slope;
        LibClass173490Entry* normal;
        slope.x = height[cell + 1] - height[cell - 1];
        slope.z = height[cell + width] - height[cell - width];
        vu0_start_microprogram_9b0_vf1(first);

        for (s32 x = 1; x < width - 2;)
        {
            cell++;
            slope.x = height[cell + 1] - height[cell - 1];
            slope.z = height[cell + width] - height[cell - width];
            normal = &normals[x++ + y * width];
            vu0_restart_microprogram_9b0_vf1(&slope, normal);
        }

        normal = &normals[y * width + width - 2];
        vu0_wait_store_vf3(normal);
    }

    cursor = reinterpret_cast<u8*>(unk34);
    return 1;
}

/**
 * @brief Return the record at the cursor and move past it; the size is given in halfwords and rounded up to 16 bytes.
 * @param index Bit index; unused.
 * @param size Size in halfwords; receives the size in bytes.
 * @return Record.
 */
u8* LibClass174C20::read_record(u32 index, u32* size)
{
    *size = (*size * 2 + 15) & ~15;
    u8* record = cursor;
    cursor += *size;
    return record;
}

/** @brief Zero both cell arrays over the grid, including its border. */
void LibClass174C20::clear_cells()
{
    s32 rows;
    s32 columns;
    float* first;
    float* second;

    first = unk40;

    if (first == 0)
    {
        return;
    }

    rows = header->rows + 2;
    columns = header->columns + 2;
    second = unk44;

    for (s32 row = 0; row < rows; row++)
    {
        for (s32 column = 0; column < columns; column++)
        {
            *first++ = 0;
            *second++ = 0;
        }
    }
}

/**
 * @brief Use borrowed data, allocate the cell arrays for its grid and clear them.
 * @param value Borrowed data.
 */
void LibClass174C20::set_borrowed_data(void* value)
{
    data = value;
    data_is_borrowed = 1;
    header = reinterpret_cast<LibClass174C20Header*>(static_cast<u8*>(value) + 0x10);
    s32 count = (header->columns + 2) * (header->rows + 2) + 1;
    unk48 = reinterpret_cast<u32*>(header + 1);
    unk34 = unk48 + ((count + 2) & ~3);
    unk44 = new (0) float[count];
    unk40 = new (0) float[count];
    unk4c = new (0) LibClass173490Entry[count];

    if (unk40 == 0 || unk44 == 0 || unk4c == 0)
    {
        delete[] unk40;
        delete[] unk44;
        delete[] unk4c;
        unk40 = 0;
        unk44 = 0;
    }

    clear_cells();
}

/** @brief Free the cell arrays. */
LibClass174C20::~LibClass174C20()
{
    delete[] unk40;
    delete[] unk44;
    delete[] unk4c;
}

/** @brief Start with no arrays. */
LibClass174C20::LibClass174C20()
{
    unk19 = 1;
    unk0f = 7;
    unk40 = 0;
    unk44 = 0;
    unk4c = 0;
    root = 0;
}

// TODO: The resource widget's destructor inlines its base's, which other modules keep out of line, so the base
// destructor is only inline in this unit.
inline ItemCreationClass175110::~ItemCreationClass175110()
{
}

ItemCreationClass174C40::~ItemCreationClass174C40()
{
}

/** @brief Pick up a changed resource index, then refresh the drawing state like the base widget. */
void ItemCreationClass174C40::func_00413D20()
{
    if (unkd0 != unkcc)
    {
        unkcc = unkd0;
        unkc0 = func_00464EF0(g_field_runtime, unkcc) + 0x22;
        unkc4 = 0;
        unkc9 = 1;
        needs_redraw = 1;
    }

    ItemCreationClass175110::func_00413D20();
}

/**
 * @brief Select the indexed resource and initialize its drawing position.
 * @param object Resource widget.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param index Resource index.
 * @return Initialization status.
 */
extern "C" s32 lib_indexed_resource_init(ItemCreationClass174C40* object, float x, float y, s32 index)
{
    LibIndexedResourceState* state = (LibIndexedResourceState*)object;
    state->selected = index;
    state->current = index;
    return func_00467800(object, func_00464EF0(g_field_runtime, state->current) + 0x22, 0, 0, 0, 0, x, y);
}

/**
 * @brief Upload an image animation's palette and image at a cursor (finding their VRAM in the texture cache) and
 *        flush the texture cache.
 * @param animation Animation whose resource to upload.
 * @param cursor Packet cursor, moved past the packet.
 * @param output Receives the drawing format, or null to store it in the animation.
 * @return Nonzero when the upload was written.
 */
extern "C" s32 func_00453150(LibImageAnimation* animation, u64** cursor, LibImageFormat* output)
{
    if (!animation->unk00)
    {
        return 0;
    }

    LibImageHeader* header = reinterpret_cast<LibImageHeader*>(animation->unk00 + 0x10);
    LibImageInfo* image = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(header) + header->image_offset);
    u32 clut = 0;

    if (header->unk02)
    {
        u32 address = g_texture_cache->func_004A6EA0(header, 0x3F, 1);

        if (!address)
        {
            return 0;
        }

        clut = address;
    }

    u32 texture = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(image),
                                                *reinterpret_cast<u32*>(header->name), header->id, 0xFF, header->flags,
                                                1, 0);

    if (texture < 2)
    {
        g_texture_cache->release_unstamped();
        texture = g_texture_cache->find_texture(reinterpret_cast<LibTextureRequest*>(image),
                                                *reinterpret_cast<u32*>(header->name), header->id, 0xFF, header->flags,
                                                1, 0);

        if (texture < 2)
        {
            return 0;
        }
    }

    u64* packet;
    LibImagePalette* pixels;
    u8 width_log2;
    u8 height_log2;
    u16 palette_base;
    s32 clut_block = clut >> 6;
    palette_base = clut_block;
    width_log2 = image->width_log2;
    height_log2 = image->height_log2;
    LibImagePalette* palette = reinterpret_cast<LibImagePalette*>(reinterpret_cast<u8*>(header) + header->palette_offset);
    s32 palette_format = header->palette_format;
    packet = *cursor;
    s32 palette_width = (palette->bitbltbuf >> GS_BITBLTBUF_DBW_SHIFT) & GS_BITBLTBUF_DBW_MASK;
    u64 palette_trxreg = palette->trxreg;
    packet[0] = DMA_TAG(6, DMA_TAG_ID_CNT, 0);
    packet[2] = GIF_TAG_NREG(1) | 4;
    packet[3] = GIF_REGISTER_AD;
    packet[4] = ((u64)palette_format << 56) |
                (((u64)clut_block << 32) | ((u64)palette_width << 48));
    packet[5] = GS_REGISTER_BITBLTBUF;
    packet[6] = 0;
    packet[7] = GS_REGISTER_TRXPOS;
    packet[8] = (s32)(palette_trxreg & GS_TRXREG_SIZE_MASK) |
                ((u64)(s32)((palette_trxreg >> GS_TRXREG_RRH_SHIFT) & GS_TRXREG_SIZE_MASK) << 32);
    packet[9] = GS_REGISTER_TRXREG;
    packet[10] = 0;
    packet[11] = GS_REGISTER_TRXDIR;
    packet[12] = (header->palette_size / 16) | (GIF_TAG_FLG_IMAGE | GIF_TAG_EOP);
    packet[13] = 0;
    packet[14] = DMA_TAG(header->palette_size / 16, DMA_TAG_ID_REF, palette->colors);
    s32 texture_block = texture >> 6;
    pixels = reinterpret_cast<LibImagePalette*>(reinterpret_cast<u8*>(header) + image->pixel_offset);
    u16 texture_base = texture_block;
    s32 texture_width = (pixels->bitbltbuf >> GS_BITBLTBUF_DBW_SHIFT) & GS_BITBLTBUF_DBW_MASK;
    s32 code = image->texture_code;
    u8 format = code;
    u64 pixel_trxreg = pixels->trxreg;
    u8 buffer_width = texture_width;
    packet[16] = DMA_TAG(6, DMA_TAG_ID_CNT, 0);
    packet[18] = GIF_TAG_NREG(1) | 4;
    packet[19] = GIF_REGISTER_AD;
    packet[20] = ((u64)code << 56) | (((u64)texture_block << 32) | ((u64)texture_width << 48));
    packet[21] = GS_REGISTER_BITBLTBUF;
    packet[22] = 0;
    packet[23] = GS_REGISTER_TRXPOS;
    packet[24] = (s32)(pixel_trxreg & GS_TRXREG_SIZE_MASK) |
                 ((u64)(s32)((pixel_trxreg >> GS_TRXREG_RRH_SHIFT) & GS_TRXREG_SIZE_MASK) << 32);
    packet[25] = GS_REGISTER_TRXREG;
    packet[26] = 0;
    packet[27] = GS_REGISTER_TRXDIR;
    packet[28] = ((s32)image->data_size / 16) | (GIF_TAG_FLG_IMAGE | GIF_TAG_EOP);
    packet[29] = 0;
    packet[30] = DMA_TAG((s32)image->data_size / 16, DMA_TAG_ID_REF, pixels->colors);
    packet[32] = DMA_TAG(4, DMA_TAG_ID_CNT, 0);
    packet[34] = GIF_TAG_NREG(1) | 1;
    packet[35] = GIF_REGISTER_AD;
    packet[36] = 0;
    packet[37] = GS_REGISTER_TEXFLUSH;
    packet[38] = GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
    packet[39] = 0xF7;
    packet[40] = 0x8007FF8001300000ULL;
    packet[41] = 0;
    *cursor = packet + 42;

    if (output)
    {
        output->unk00 = texture_base;
        output->unk02 = palette_base;
        output->unk04 = buffer_width;
        output->unk05 = format;
        output->unk06 = width_log2;
        output->unk07 = height_log2;
    }
    else
    {
        animation->format.unk00 = texture_base;
        animation->format.unk02 = palette_base;
        animation->format.unk04 = buffer_width;
        animation->format.unk05 = format;
        animation->format.unk06 = width_log2;
        animation->format.unk07 = height_log2;
    }

    return 1;
}

/**
 * @brief Write an ST value and step past it.
 * @param p Where to write.
 * @param s Horizontal texture coordinate.
 * @param t Vertical texture coordinate.
 * @return The word after it.
 */
static inline u64* lib_put_st(u64* p, float s, float t)
{
    reinterpret_cast<float*>(p)[0] = s;
    reinterpret_cast<float*>(p)[1] = t;
    return p + 1;
}

/**
 * @brief Write an XYZ2 value and step past it.
 * @param p Where to write.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param z Depth already shifted into the upper word.
 * @return The word after it.
 */
static inline u64* lib_put_xyz(u64* p, float x, float y, u64 z)
{
    *p = z | ((u64)(s32)x | (u64)(s32)y << 16);
    return p + 1;
}

/**
 * @brief Write an image animation's current frame as a sprite quad: its texture registers, the colour (tinted when
 *        given) and the frame's four corners scaled about one pivot and rotated about another.
 * @param animation Animation to draw.
 * @param cursor Packet cursor, advanced past the quad.
 * @param origin Position the animation is drawn relative to.
 * @param depth Z value of the vertices.
 * @param scale Alpha scale, 128 for the animation's own alpha.
 * @param tint Colour scale, 128 for none, or null.
 */
extern "C" void func_004535B0(LibImageAnimation* animation, u64** cursor, const LibVector4* origin, u32 depth, float scale,
                              const LibVector4* tint)
{
    if (animation->resource == 0)
    {
        return;
    }

    u64* packet = *cursor;
    LibImageFrame* frame = &animation->frame[animation->index];
    packet[0] = GIF_TAG_NREG(12) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
    packet[1] = 0x0000525252521077ULL;
    packet[2] = 0x8000000001300000ULL | (u64)animation->format.unk02 << 37;
    packet[3] = ((u64)animation->format.unk00 | (u64)animation->format.unk04 << 14 | (u64)animation->format.unk05 << 20 |
                 (u64)animation->format.unk06 << 26 | (u64)animation->format.unk07 << 30 | 4ULL << 32 |
                 (u64)animation->format.unk02 << 37) |
                (u64)(s32)(animation->unk5e < 0 ? frame->csa : animation->unk5e) << 56;
    packet[4] = 0x254;
    s32 red;
    s32 green;
    s32 blue;

    if (tint == 0)
    {
        red = animation->unk44;
        green = animation->unk48;
        blue = animation->unk4c;
    }
    else
    {
        red = (tint->x * animation->unk44) / 128.0f;
        green = (tint->y * animation->unk48) / 128.0f;
        blue = (tint->z * animation->unk4c) / 128.0f;
    }

    packet[5] = (((u64)blue << 16 | ((u64)red | (u64)green << 8)) | (u64)(s32)((scale * animation->unk50) / 128.0f) << 24) |
                (u64)0x3F800000 << 32;
    float xs[4];
    float ys[4];
    xs[0] = -animation->unk20;
    ys[0] = -animation->unk24;
    xs[3] = xs[0] + frame->width;
    ys[3] = ys[0] + frame->height;

    if (animation->unk30 != 1.0f)
    {
        float pivot = animation->unk28 * (1.0f - animation->unk30);
        xs[0] = pivot + xs[0] * animation->unk30;
        xs[3] = pivot + xs[3] * animation->unk30;
    }

    if (animation->unk34 != 1.0f)
    {
        float pivot = animation->unk2c * (1.0f - animation->unk34);
        ys[0] = pivot + ys[0] * animation->unk34;
        ys[3] = pivot + ys[3] * animation->unk34;
    }

    xs[1] = xs[3];
    ys[1] = ys[0];
    xs[2] = xs[0];
    ys[2] = ys[3];

    if (animation->unk40 != 0.0f)
    {
        float radians = (3.1415927f * animation->unk40) / 180.0f;
        float sine = lib_sine_degree9(radians);
        float cosine = lib_cosine_degree9(radians);
        float centre_x = animation->unk38;
        float centre_y = animation->unk3c;

        for (s32 i = 0; i < 4; i++)
        {
            float dx = xs[i] - centre_x;
            float dy = ys[i] - centre_y;
            xs[i] = centre_x + (dx * cosine - dy * sine);
            ys[i] = centre_y + (dx * sine + dy * cosine);
        }
    }

    // TODO: Declared up front and assigned in this order for the target's float registers; a guessed shape.
    float x;
    float y;
    float scale_x;
    float scale_y;
    float offset_x;
    float offset_y;
    FieldRuntime* runtime = g_field_runtime;
    scale_x = runtime->screen_scale_x;
    x = origin->x + animation->unk18;
    y = origin->y + animation->unk1c;
    scale_y = runtime->screen_scale_y;
    offset_x = runtime->screen_offset_x;
    offset_y = runtime->screen_offset_y;

    for (s32 i = 3; i >= 0; i--)
    {
        xs[i] = offset_x + scale_x * (x + xs[i]);
        ys[i] = offset_y + scale_y * (y + ys[i]);
    }

    float u0 = (float)(frame->uv0 & 0xFFFF) / 4096.0f;
    float v0 = (float)(frame->uv0 >> 16) / 4096.0f;
    float u1 = (float)(frame->uv1 & 0xFFFF) / 4096.0f;
    float v1 = (float)(frame->uv1 >> 16) / 4096.0f;
    u64 z = (u64)(s32)depth << 32;
    u64* vertex = packet + 6;
    vertex = lib_put_st(vertex, u0, v0);
    vertex = lib_put_xyz(vertex, xs[0], ys[0], z);
    vertex = lib_put_st(vertex, u1, v0);
    vertex = lib_put_xyz(vertex, xs[1], ys[1], z);
    vertex = lib_put_st(vertex, u0, v1);
    vertex = lib_put_xyz(vertex, xs[2], ys[2], z);
    vertex = lib_put_st(vertex, u1, v1);
    vertex = lib_put_xyz(vertex, xs[3], ys[3], z);
    *cursor = vertex;
}

/**
 * @brief Count the frame time down and move on when it runs out.
 * @return -1 once the last frame ended, 2 after moving to the next frame, 1 after jumping back, 0 otherwise.
 */
s8 LibImageAnimation::step()
{
    state = 0;

    if (resource && active)
    {
        timer -= static_cast<FieldRuntime*>(g_field_runtime)->rate;

        if (timer <= 0.0f)
        {
            s32 current = index;
            LibImageFrame* entry = &frame[current];
            u8 kind = entry->kind;

            if (kind == 1)
            {
                state = -1;
                active = 0;
            }
            else
            {
                if (kind == 0)
                {
                    index = current + 1;
                    state = 2;
                }
                else
                {
                    index = current - (kind - 1);
                    state = 1;
                }

                LibImageFrame* next = &frame[index];
                timer = (u32)next->duration;
            }
        }
    }

    return state;
}

/**
 * @brief Start playing from a frame.
 * @param frame Frame index.
 */
void LibImageAnimation::start(s32 frame)
{
    if (resource)
    {
        LibImageFrameList* list = reinterpret_cast<LibImageFrameList*>(static_cast<u8*>(resource) + 0x10);
        this->frame = list->frames;
        frame_count = list->count;
        index = frame;
        timer = (u32)this->frame->duration;
        state = 1;
        active = 1;
    }
}

/**
 * @brief Use an image resource and, when given, its drawing format.
 * @param resource Image resource.
 * @param format Drawing format, or null to keep the current one.
 */
void LibImageAnimation::set_resource(void* resource, const LibImageFormat* format)
{
    this->resource = resource;

    if (format)
    {
        this->format.unk00 = format->unk00;
        this->format.unk02 = format->unk02;
        this->format.unk04 = format->unk04;
        this->format.unk05 = format->unk05;
        this->format.unk06 = format->unk06;
        this->format.unk07 = format->unk07;
    }
}

/**
 * @brief Use one of the field runtime's display chunks, with the default drawing format for its range.
 * @param id Chunk index; below 34 and from 34 on use different defaults.
 */
void LibImageAnimation::set_display_chunk(s32 id)
{
    resource = func_004650B0(g_field_runtime, id);

    if (id < 34)
    {
        format.unk00 = 0;
        format.unk02 = 0x3FFC;
    }
    else
    {
        format.unk00 = 0x400;
        format.unk02 = 0x3FF8;
    }

    format.unk04 = 4;
    format.unk05 = 0x2C;
    format.unk06 = 8;
    format.unk07 = 8;
}

/**
 * @brief Initialize resource pointers, drawing scales, colors, and descriptor defaults.
 * @param state State to initialize.
 */
extern "C" void lib_draw_state_init(LibDrawState64* state)
{
    state->resource = 0;
    state->unk00 = 0;
    state->frame = 0;
    state->unk18 = state->unk1c = 0.0f;
    state->unk20 = state->unk24 = 0.0f;
    state->unk28 = state->unk2c = 0.0f;
    state->unk30 = state->unk34 = 1.0f;
    state->unk38 = state->unk3c = 0.0f;
    state->unk40 = 0.0f;
    state->unk44 = state->unk48 = state->unk4c = state->unk50 = 128.0f;
    state->unk5e = -1;
    state->unk5f = 0;
    state->unk60 = 0;
}

LibClass174C70::~LibClass174C70()
{
}

/**
 * @brief Return the entry's type code.
 * @return 43.
 */
s32 LibClass174C70::func_slot14()
{
    return 0x2B;
}

/** Record of vertex indices a LibClass174C70 maps for one bit: a vertex index and a seam group per vertex. */
struct LibEnvMapRecord
{
    u8 unk00[0x10];
    u8 pairs[1];
};

/** What microprogram 0x3B0 leaves in vf25: the u coordinate as a float, then v already converted. */
union LibEnvMapResult
{
    float u;
    u32 words[4];
} __attribute__((aligned(16)));

/**
 * @brief Fill the record's texture coordinates from the environment map on VU0, one vertex behind the
 *        microprogram. Within a seam group, a jump in u of more than 0.4 shifts the rest of the group by a whole
 *        turn so the coordinates stay continuous.
 * @param output Output whose coordinates change.
 * @param index Bit index, which picks the record of vertex indices.
 */
void LibClass174C70::func_slot10(LibEntryOutput* output, s32 index)
{
    LibEnvMapRecord* record;
    LibClass173490Entry* values;
    LibVector4* vectors;
    u8* pairs;
    u32 vertex;
    u32 group;
    u32* uv;
    LibVector4* vector;
    LibClass173490Entry* normal;
    u32* uvs;
    s32 count;
    float wrap;
    float u;
    float limit;
    float scale;
    float previous_u;
    float delta;
    u32 previous_group;
    s32 i;
    u32 v;
    u32 next_group;
    s32 packed;
    LibEnvMapResult result;

    record = static_cast<LibEnvMapRecord*>(output->records[index]);
    pairs = record->pairs;
    values = output->values;
    vectors = output->vectors;
    vu0_load_env_map_basis(&camera_position, &rotation);
    vertex = pairs[0];
    group = pairs[1];
    vector = &vectors[vertex];
    normal = &values[vertex];
    vu0_start_env_map(vector, normal);
    uvs = output->uvs;
    count = output->count;
    wrap = 0.0f;
    previous_group = 0;
    i = 1;
    previous_u = 0.0f;
    limit = 0.4f;
    // TODO: The game loads this dead 0.25 too; I haven't found what it was for.
    delta = 0.25f;
    scale = 4096.0f;

    // TODO: The loop starts at its second half in the game, so I've entered it with a goto; there may be a
    // cleaner shape.
    goto next;

    for (;;)
    {
        u = result.u;
        delta = ee_abs(u - previous_u);

        if (previous_group == group)
        {
            if (!(delta <= limit))
            {
                delta = u > previous_u ? -1.0f : 1.0f;
                wrap += delta;
            }
        }
        else
        {
            wrap = 0.0f;
        }

        previous_group = group;
        next_group = pairs[i * 2 + 1];
        v = result.words[1];
        i++;
        group = next_group;
        previous_u = u;
        packed = scale * (u + wrap);
        *uv = ee_join_halfwords(v, packed);

        if (i == count)
        {
            break;
        }

    next:
        uv = &uvs[vertex];
        vertex = pairs[i * 2];
        vector = &vectors[vertex];
        normal = &values[vertex];
        vu0_restart_env_map(&result, vector, normal);
    }

    uv = &uvs[vertex];
    vu0_wait_store_vf25(&result);
    u = result.u;
    v = result.words[1];
    delta = ee_abs(u - previous_u);

    if (previous_group == group)
    {
        if (!(delta <= limit))
        {
            delta = u > previous_u ? -1.0f : 1.0f;
            wrap += delta;
        }
    }
    else
    {
        wrap = 0.0f;
    }

    packed = scale * (u + wrap);
    *uv = (v << 16) | (packed & 0xFFFF);
}

/**
 * @brief Return the record at the cursor and move past it, when the entry is complete or has bit `index`.
 * @param index Bit index.
 * @param size Receives the record's size.
 * @return Record, or null.
 */
u8* LibClass174C70::read_record(u32 index, u32* size)
{
    return lib_entry_read_record(this, cursor, index, size);
}

extern "C" LibMatrix44Value D_0050CA50;

/**
 * @brief Note whether every bit is set and rewind the records. With a camera, rebuild the rotation from the root's
 *        matrix and move the camera's position into the root's space.
 * @param root Model transform.
 * @return One.
 */
s32 LibClass174C70::func_slot1C(LibTransform* root)
{
    if (table->bit_count == table->unk04)
    {
        unk19 = 1;
    }
    else
    {
        unk19 = 0;
    }

    cursor = records;
    LibCamera* camera;

    if (list->model->display_manager != 0)
    {
        camera = static_cast<LibCamera*>(list->model->display_manager->current_display);
    }
    else
    {
        camera = static_cast<LibCamera*>(g_display_manager->current_display);
    }

    if (camera == 0)
    {
        return 1;
    }

    if (!root->matrix_ready)
    {
        root->update_transform_matrix();
    }

    const LibMatrix44Value* matrix = root->get_transform_matrix();
    rotation = *matrix;
    vu0_start_microprogram_830_matrix(&rotation);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&rotation);
    // TODO: Only a pointer per row, each declared right before its store, gives the three address registers and
    // three zero registers the game has. I'd like to find the real shape.
    float* x_axis = rotation.m[0];
    x_axis[3] = 0.0f;
    float* y_axis = rotation.m[1];
    y_axis[3] = 0.0f;
    float* z_axis = rotation.m[2];
    z_axis[3] = 0.0f;

    if (table->unk0c != 0)
    {
        rotation = func_004CF7C0(rotation, D_0050CA50);
    }

    rotation = func_004CECD0(rotation);
    LibMatrix44Value inverse = func_004CF580(*matrix);
    camera_position.x = camera->transform.m[0][3];
    camera_position.y = camera->transform.m[1][3];
    camera_position.z = camera->transform.m[2][3];
    camera_position.w = 1.0f;
    camera_position = func_004CF6C0(inverse, reinterpret_cast<const FieldVec4A&>(camera_position));
    return 1;
}

/**
 * @brief Use a resource's bit table and the records after it, without owning them.
 * @param value Resource data.
 */
void LibClass174C70::set_borrowed_data(void* value)
{
    data = value;
    data_is_borrowed = 1;
    table = reinterpret_cast<LibBitTableHeader*>(static_cast<u8*>(value) + 0x10);
    u32* words = table->words;
    u32 count = table->bit_count;
    bits.borrow_words(count, words);
    records = reinterpret_cast<u8*>(table) + table->records_offset;
}

/** Rotation that turns (x, y, z) into (x, -z, y), rebuilt whenever a LibClass174C70 is constructed. */
extern "C" LibMatrix44Value D_0050CA50;

/** @brief Start as an entry of kind 3 and rebuild the axis-swap matrix at D_0050CA50. */
LibClass174C70::LibClass174C70()
{
    unk19 = 0;
    unk0f = 3;
    D_0050CA50.set_identity();
    D_0050CA50.m[1][1] = 0.0f;
    D_0050CA50.m[2][2] = 0.0f;
    D_0050CA50.m[1][2] = -1.0f;
    D_0050CA50.m[2][1] = 1.0f;
}

/**
 * @brief Return the entry's type code.
 * @return Ten.
 */
s32 LibClass174C90::func_slot14()
{
    return 10;
}

LibClass174CB0::~LibClass174CB0()
{
}

/**
 * @brief Return the entry's type code.
 * @return 43.
 */
s32 LibClass174CB0::func_slot14()
{
    return 0x2B;
}

/**
 * @brief LibClass174C70::func_slot10 with microprogram 0x5B0 and the table's parameter in vf29.
 * @param output Output whose coordinates change.
 * @param index Bit index, which picks the record of vertex indices.
 */
void LibClass174CB0::func_slot10(LibEntryOutput* output, s32 index)
{
    LibEnvMapRecord* record;
    LibClass173490Entry* values;
    LibVector4* vectors;
    u8* pairs;
    u32 vertex;
    u32 group;
    u32* uv;
    LibVector4* vector;
    LibClass173490Entry* normal;
    u32* uvs;
    s32 count;
    float wrap;
    float u;
    float limit;
    float scale;
    float previous_u;
    float delta;
    u32 previous_group;
    s32 i;
    u32 v;
    u32 next_group;
    s32 packed;
    LibEnvMapResult result;

    record = static_cast<LibEnvMapRecord*>(output->records[index]);
    pairs = record->pairs;
    values = output->values;
    vectors = output->vectors;
    vu0_load_env_map_basis_vf29(&camera_position, &rotation, table->unk08);
    vertex = pairs[0];
    group = pairs[1];
    vector = &vectors[vertex];
    normal = &values[vertex];
    vu0_start_env_map_5b0(vector, normal);
    uvs = output->uvs;
    count = output->count;
    wrap = 0.0f;
    previous_group = 0;
    i = 1;
    previous_u = 0.0f;
    limit = 0.4f;
    // TODO: The game loads this dead 0.25 too; I haven't found what it was for.
    delta = 0.25f;
    scale = 4096.0f;

    // TODO: The loop starts at its second half in the game, so I've entered it with a goto; there may be a
    // cleaner shape.
    goto next;

    for (;;)
    {
        u = result.u;
        delta = ee_abs(u - previous_u);

        if (previous_group == group)
        {
            if (!(delta <= limit))
            {
                delta = u > previous_u ? -1.0f : 1.0f;
                wrap += delta;
            }
        }
        else
        {
            wrap = 0.0f;
        }

        previous_group = group;
        next_group = pairs[i * 2 + 1];
        v = result.words[1];
        i++;
        group = next_group;
        previous_u = u;
        packed = scale * (u + wrap);
        *uv = ee_join_halfwords(v, packed);

        if (i == count)
        {
            break;
        }

    next:
        uv = &uvs[vertex];
        vertex = pairs[i * 2];
        vector = &vectors[vertex];
        normal = &values[vertex];
        vu0_restart_env_map_5b0(&result, vector, normal);
    }

    uv = &uvs[vertex];
    vu0_wait_store_vf25(&result);
    u = result.u;
    v = result.words[1];
    delta = ee_abs(u - previous_u);

    if (previous_group == group)
    {
        if (!(delta <= limit))
        {
            delta = u > previous_u ? -1.0f : 1.0f;
            wrap += delta;
        }
    }
    else
    {
        wrap = 0.0f;
    }

    packed = scale * (u + wrap);
    *uv = (v << 16) | (packed & 0xFFFF);
}

/**
 * @brief Return the record at the cursor and move past it, when the entry is complete or has bit `index`.
 * @param index Bit index.
 * @param size Receives the record's size.
 * @return Record, or null.
 */
u8* LibClass174CB0::read_record(u32 index, u32* size)
{
    return lib_entry_read_record(this, cursor, index, size);
}

/** Rotation that turns (x, y, z) into (x, -z, y), rebuilt whenever a LibClass174CB0 is constructed. */
extern "C" LibMatrix44Value D_0050CA90;

/**
 * @brief Note whether every bit is set and rewind the records. With a camera, rebuild the rotation from the root's
 *        matrix and move the camera's position into the root's space.
 * @param root Model transform.
 * @return One.
 */
s32 LibClass174CB0::func_slot1C(LibTransform* root)
{
    if (table->bit_count == table->unk02)
    {
        unk19 = 1;
    }
    else
    {
        unk19 = 0;
    }

    cursor = records;
    LibCamera* camera;

    if (list->model->display_manager != 0)
    {
        camera = static_cast<LibCamera*>(list->model->display_manager->current_display);
    }
    else
    {
        camera = static_cast<LibCamera*>(g_display_manager->current_display);
    }

    if (camera == 0)
    {
        return 1;
    }

    if (!root->matrix_ready)
    {
        root->update_transform_matrix();
    }

    const LibMatrix44Value* matrix = root->get_transform_matrix();
    rotation = *matrix;
    vu0_start_microprogram_830_matrix(&rotation);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&rotation);
    // TODO: Only a pointer per row, each declared right before its store, gives the three address registers and
    // three zero registers the game has. I'd like to find the real shape.
    float* x_axis = rotation.m[0];
    x_axis[3] = 0.0f;
    float* y_axis = rotation.m[1];
    y_axis[3] = 0.0f;
    float* z_axis = rotation.m[2];
    z_axis[3] = 0.0f;

    if (table->unk0c != 0)
    {
        rotation = func_004CF7C0(rotation, D_0050CA90);
    }

    rotation = func_004CECD0(rotation);
    LibMatrix44Value inverse = func_004CF580(*matrix);
    camera_position.x = camera->transform.m[0][3];
    camera_position.y = camera->transform.m[1][3];
    camera_position.z = camera->transform.m[2][3];
    camera_position.w = 1.0f;
    camera_position = func_004CF6C0(inverse, reinterpret_cast<const FieldVec4A&>(camera_position));
    return 1;
}

/**
 * @brief Use a resource's bit table and the records after it, without owning them.
 * @param value Resource data.
 */
void LibClass174CB0::set_borrowed_data(void* value)
{
    data = value;
    data_is_borrowed = 1;
    table = reinterpret_cast<LibShortBitTableHeader*>(static_cast<u8*>(value) + 0x10);
    u32* words = table->words;
    s32 count = table->bit_count;
    bits.borrow_words(count, words);
    records = reinterpret_cast<u8*>(table) + table->records_offset;
}

/** @brief Start as an entry of kind 4 and rebuild the axis-swap matrix at D_0050CA90. */
LibClass174CB0::LibClass174CB0()
{
    unk19 = 0;
    unk0f = 4;
    D_0050CA90.set_identity();
    D_0050CA90.m[1][1] = 0.0f;
    D_0050CA90.m[2][2] = 0.0f;
    D_0050CA90.m[1][2] = -1.0f;
    D_0050CA90.m[2][1] = 1.0f;
}

/**
 * @brief Read the data referenced by the resource payload header.
 * @return Data pointer, or null when storage or the stored data offset is zero.
 */
void* LibResourceBuffer::get_data()
{
    LibResourcePayloadHeader* header = reinterpret_cast<LibResourcePayloadHeader*>(lib_resource_payload(this));

    if (header == 0)
    {
        return 0;
    }

    if (header->data_offset == 0)
    {
        return 0;
    }

    return reinterpret_cast<u8*>(header) + header->data_offset;
}

/**
 * @brief Resolve a stored byte offset relative to the resource payload.
 *
 * Nonzero offsets require backing storage.
 * @param offset Pointer to the stored byte offset.
 * @return Resolved pointer, or null when the stored offset is zero.
 */
void* LibResourceBuffer::resolve_offset(const u32* offset)
{
    u32 byte_offset = *offset;

    if (byte_offset == 0)
    {
        return 0;
    }

    return lib_resource_payload(this) + byte_offset;
}

#define LIB_DRAW_STAGED_PACKETS (EE_SCRATCHPAD + 0x1800)

/**
 * @brief Point the setup packet at the buffer's texture packets, then stage one packet per texture in the scratchpad
 *        (each linked to the next) and copy them into the block packets with DMA channel 8.
 * @param buffer Draw buffer whose textures to stage.
 */
extern "C" void func_00454E90(LibDrawBuffer* buffer)
{
    s32 count = buffer->texture_count;

    if (count == 0)
    {
        buffer->setup_packet->texture_offset = 0;
        buffer->setup_packet->texture_count = 0;
        return;
    }

    u8* packets = buffer->block_packets + 0x30;
    LibDrawTexturePacket* staged = reinterpret_cast<LibDrawTexturePacket*>(LIB_DRAW_STAGED_PACKETS);

    buffer->setup_packet->texture_count = count;
    buffer->setup_packet->texture_offset = packets - reinterpret_cast<u8*>(buffer->command_begin);

    s32 i;

    for (i = 0; i < buffer->texture_count - 1; i++)
    {
        // TODO: An unsigned next index is what stops the multiply turning into a running offset like the game.
        u32 next = i + 1;

        staged[i].next_offset = packets + next * LIB_DRAW_TEXTURE_PACKET_SIZE - reinterpret_cast<u8*>(buffer->command_begin);
    }

    staged[buffer->texture_count - 1].next_offset = 0;

    for (s32 j = 0; j < buffer->texture_count; j++)
    {
        staged->unk04 = 0;
        staged->index = j;
        staged->unk08 = 0;
        staged->unk0c = 0;
        staged->unk20 = 0;
        staged->texture = buffer->textures[j];
        staged++;
    }

    while (!(*D_STAT & D_STAT_CIS8))
    {
    }

    sceDmaSync(sceDmaGetChan(D_001B6604->channel), 0, 0);
    *D8_SADR = LIB_DRAW_STAGED_PACKETS;
    *D8_MADR = reinterpret_cast<u32>(packets);
    *D8_QWC = (u32)(buffer->texture_count * LIB_DRAW_TEXTURE_PACKET_SIZE) / LIB_DRAW_QWORD_SIZE;
    *D_STAT = D_STAT_CIS8;
    *D8_CHCR = DMA_CHCR_START | DMA_CHCR_DIR_FROM_MEMORY;
}

/**
 * @brief Add an image's texture to the draw buffer's next texture slot.
 * @param buffer Draw buffer.
 * @param resource Resource whose chunk list holds the image.
 * @return The slot, or -1 when the resource has no image chunk or every slot is taken.
 */
s32 lib_draw_buffer_add_texture(LibDrawBuffer* buffer, const LibImageResource* resource)
{
    const LibResourceChunkHeader* chunk = &resource->chunk;
    const LibImageResource* image;
    const LibImageInfo* info;
    s32 index;

    for (;;)
    {
        if (chunk->magic == LIB_IMAGE_CHUNK_MAGIC)
        {
            break;
        }

        chunk = lib_next_chunk(chunk);

        if (chunk == 0)
        {
            return -1;
        }
    }

    index = buffer->texture_count;

    if (index >= LIB_DRAW_BUFFER_TEXTURE_COUNT)
    {
        return -1;
    }

    image = reinterpret_cast<const LibImageResource*>(chunk);
    info = lib_image_info(image);
    buffer->textures[index] = &image->header;
    buffer->texture_width_log2[index] = info->width_log2;
    buffer->texture_height_log2[index] = info->height_log2;
    buffer->texture_codes[index] = info->texture_code;
    buffer->texture_count++;
    return index;
}

/**
 * @brief Start a primitive of some vertices, flushing the buffer first when they wouldn't fit in 40.
 * @param buffer Draw buffer.
 * @param count Vertices in the primitive.
 */
void lib_draw_buffer_begin_primitive(LibDrawBuffer* buffer, s32 count)
{
    if (buffer->vertex_count + count >= 40)
    {
        lib_draw_buffer_start_batch(buffer);
    }

    *buffer->primitive_sizes++ = count;
    buffer->primitive_count++;
}

/**
 * @brief Copy out any pending vertices, then write the draw state the next primitives use.
 *
 * Sets the texture, blend, primitive tags and the settings' other parameters, and marks the state for the next batch.
 * @param buffer Draw buffer.
 * @param settings Settings to apply.
 */
void lib_draw_buffer_apply_settings(LibDrawBuffer* buffer, LibDrawSettings* settings)
{
    if (buffer->vertex_count != 0)
    {
        lib_draw_buffer_start_batch(buffer);
    }

    buffer->unkcf = 0;
    LibDrawState* state = &buffer->state_block->state;
    memset_guess(state, 0, sizeof(LibDrawState));

    u32 index = settings->texture_index;
    u8 width_log2 = buffer->texture_width_log2[index];
    u64 tex0 = GS_TEX0_PSM(buffer->texture_codes[index]) | GS_TEX0_TW(width_log2) | GS_TEX0_TH(buffer->texture_height_log2[index]) |
               GS_TEX0_TBW((1 << width_log2) / GS_BUFFER_WIDTH_PIXELS) | GS_TEX0_TCC;
    state->tex0 = tex0;
    state->tex0_address = GS_REGISTER_TEX0_1;
    state->unk40 = tex0;
    state->unk48 = GS_REGISTER_TEX0_1;

    if (settings->unk19 != 0 && buffer->setup_packet->unk56 < 1)
    {
        buffer->setup_packet->unk56 = 1;
    }

    if (settings->unk1A != 0 && buffer->setup_packet->unk56 < 2)
    {
        buffer->setup_packet->unk56 = 2;
    }

    if (settings->unk1B != 0 && buffer->setup_packet->unk56 < 3)
    {
        buffer->setup_packet->unk56 = 3;
    }

    if (settings->unk1C != 0 && buffer->setup_packet->unk56 < 4)
    {
        buffer->setup_packet->unk56 = 4;
    }

    state->unk80 = settings->unk05;
    state->unk24 = settings->unk06;

    if (settings->unk06 >= 2)
    {
        state->tex0_address_words[1] = settings->unk07;
    }

    if (settings->unk06 != 0)
    {
        buffer->unkcc = 1;
    }

    if (settings->unk06 == 3)
    {
        state->unk50 = settings->unk08;
        state->unk54 = settings->unk0C;
        state->unk58 = settings->unk10;
    }

    state->alpha = D_004ED320[settings->blend_mode];
    state->unk94 = settings->unk14;
    state->alpha_address = GS_REGISTER_ALPHA_1;
    state->blend = 0;

    if (settings->blend_mode != 0)
    {
        state->blend = 1;
    }

    state->register_tag.tag = GIF_TAG_NREG(1) | GIF_TAG_EOP | LIB_DRAW_REGISTER_WRITES;
    state->register_tag.registers = LIB_DRAW_AD_REGISTERS;
    state->primitive_tag.tag = GIF_TAG_PRIM(settings->prim) | LIB_DRAW_PRIMITIVE_TAG;
    state->primitive_tag.registers = LIB_DRAW_VERTEX_REGISTERS;
    state->fan_tag.tag = GIF_TAG_PRIM((settings->prim & ~GS_PRIM_TYPE_MASK) | GS_PRIM_TRIANGLE_FAN) | LIB_DRAW_PRIMITIVE_TAG;
    state->fan_tag.registers = LIB_DRAW_VERTEX_REGISTERS;
    state->texture_index = settings->texture_index;
    state->unk8c = settings->unk04;
    buffer->unkce = settings->unk18 != 0;

    if (settings->unk14 > 0.0f)
    {
        state->alpha = LIB_DRAW_ALPHA_SUBTRACT;
        state->blend = 1;
        state->unkac = 1;
        buffer->unkcf = 1;
    }

    buffer->unkc7[0] = settings->unk19;
    buffer->unkc7[1] = settings->unk1A;
    buffer->unkc7[2] = settings->unk1B;
    buffer->unkc7[3] = settings->unk1C;
    buffer->state_pending = 1;
}

/**
 * @brief Close the scratchpad batch and copy it into the command buffer.
 *
 * Writes each block's DMA tag and VIF codes, pads the streams to whole quadwords, then waits for the previous copy
 * and starts this one. A batch that wouldn't fit in the command buffer is dropped and its vertices stay pending.
 * @param buffer Draw buffer.
 */
void lib_draw_buffer_flush_batch(LibDrawBuffer* buffer)
{
    LibDrawChainBlock* chain = buffer->chain_block;
    s32 address = 0;
    s32 size = 0;

    chain->dma_tag = DMA_TAG(sizeof(LibDrawBatchInfo) / LIB_DRAW_QWORD_SIZE, DMA_TAG_ID_CNT, buffer->command_cursor);
    chain->info.vif_code = VIF_UNPACK(VIF_UNPACK_V4_16, LIB_DRAW_INFO_VU_QWORDS, VIF_UNPACK_ADD_TOPS);
    chain->info.unk24 = 0;
    chain->info.unk28 = 0;
    chain->info.unk34 = 0;
    chain->info.unk38 = 0;
    buffer->command_cursor += sizeof(LibDrawBatchInfo) / sizeof(u32);
    size += sizeof(LibDrawBatchInfo);
    LibDrawBatchInfo* info = &chain->info;

    if (buffer->state_pending)
    {
        size += sizeof(LibDrawState);
        buffer->state_block->state.vif_codes[3] = VIF_UNPACK(VIF_UNPACK_V4_32, LIB_DRAW_STATE_VU_QWORDS, VIF_UNPACK_ADD_TOPS | LIB_DRAW_INFO_VU_QWORDS);
        buffer->state_block->dma_tag = DMA_TAG(sizeof(LibDrawState) / LIB_DRAW_QWORD_SIZE, DMA_TAG_ID_CNT, buffer->command_cursor);
        buffer->block_sizes[buffer->block_count++] = ((u32)buffer->command_cursor - (u32)buffer->command_begin) / LIB_DRAW_QWORD_SIZE;
        buffer->command_cursor += sizeof(LibDrawState) / sizeof(u32);
        info->flags = LIB_DRAW_BATCH_HAS_STATE;
    }
    else
    {
        info->flags = 0;
        unsigned __int128* qwords = reinterpret_cast<unsigned __int128*>(buffer->state_block);
        qwords[0] = 0;
        qwords[1] = 0;
        qwords[2] = 0;
        qwords[3] = 0;
        qwords[4] = 0;
        qwords[5] = 0;
        qwords[6] = 0;
        qwords[7] = 0;
        qwords[8] = 0;
        qwords[9] = 0;
        qwords[10] = 0;
        qwords[11] = 0;
        qwords[12] = 0;
        qwords[13] = 0;
        qwords[14] = 0;
        qwords[15] = 0;
    }

    if (buffer->unkcf)
    {
        info->flags |= LIB_DRAW_BATCH_FLAG_08;
    }

    info->flags |= (u16)(buffer->unkce ? LIB_DRAW_BATCH_FLAG_04 : 0);
    address += LIB_DRAW_INFO_VU_QWORDS + LIB_DRAW_STATE_VU_QWORDS;

    buffer->primitive_block->header.vif_qword = 0;
    buffer->primitive_block->header.dma_tag =
        DMA_TAG((buffer->primitive_count + LIB_DRAW_QWORD_SIZE - 1) / LIB_DRAW_QWORD_SIZE + 1, DMA_TAG_ID_CNT, buffer->command_cursor);
    buffer->primitive_block->header.vif_codes[3] = VIF_UNPACK(VIF_UNPACK_S_8, buffer->primitive_count, address | VIF_UNPACK_ADD_TOPS | VIF_UNPACK_UNSIGNED);
    info->primitive_count = buffer->primitive_count;
    info->unk22 = buffer->primitive_count;
    info->primitive_offset = size + LIB_DRAW_QWORD_SIZE;
    info->primitive_address = address;
    info->unk2c[0] = buffer->unkc7[0];
    info->unk2c[1] = buffer->unkc7[1];
    info->unk2c[2] = buffer->unkc7[2];
    info->unk2c[3] = buffer->unkc7[3];
    s32 primitive_count = buffer->primitive_count;
    s32 block_size = ((primitive_count + LIB_DRAW_QWORD_SIZE - 1) & ~(LIB_DRAW_QWORD_SIZE - 1)) + LIB_DRAW_QWORD_SIZE;
    buffer->command_cursor = reinterpret_cast<u32*>(reinterpret_cast<u8*>(buffer->command_cursor) + block_size);
    size += block_size;

    info->vertex_count = buffer->vertex_count;
    LibDrawVectorBlock* normals = buffer->normal_block;
    normals->header.dma_tag = DMA_TAG(buffer->vertex_count + 1, DMA_TAG_ID_CNT, buffer->command_cursor);
    normals->header.vif_qword = 0;
    address += primitive_count;

    for (s32 i = buffer->vertex_count; i < LIB_DRAW_BATCH_VERTEX_COUNT; i++)
    {
        normals->vectors[i] = 0;
    }

    buffer->normal_block->header.vif_codes[2] = VIF_STCYCL(4, 1);
    buffer->normal_block->header.vif_codes[3] = VIF_UNPACK(VIF_UNPACK_V4_32, buffer->vertex_count, address | VIF_UNPACK_ADD_TOPS);
    info->unk4c_offset = size + LIB_DRAW_QWORD_SIZE;
    info->unk4c_address = address;
    block_size = buffer->vertex_count * LIB_DRAW_QWORD_SIZE + LIB_DRAW_QWORD_SIZE;
    buffer->command_cursor = reinterpret_cast<u32*>(reinterpret_cast<u8*>(buffer->command_cursor) + block_size);
    size += block_size;

    {
        s16 count;
        s32 index;
        s32 pad;
        s32 qword;
        LibDrawWordBlock* texcoords = buffer->texcoord_block;
        texcoords->header.dma_tag = DMA_TAG((buffer->vertex_count + 3) / 4 + 1, DMA_TAG_ID_CNT, buffer->command_cursor);
        texcoords->header.vif_qword = 0;
        count = buffer->vertex_count;
        qword = count / 4 + 1;
        index = count;

        for (pad = 0; index < LIB_DRAW_BATCH_VERTEX_COUNT && pad < 4; index++, pad++)
        {
            *buffer->texcoords++ = 0;
        }

        for (s32 i = qword; i < LIB_DRAW_BATCH_VERTEX_COUNT / 4; i++)
        {
            texcoords->qwords[i] = 0;
        }

        buffer->texcoord_block->header.vif_codes[3] = VIF_UNPACK(VIF_UNPACK_V2_16_MASKED, buffer->vertex_count, (address + 1) | VIF_UNPACK_ADD_TOPS);
        info->texcoord_offset = size + LIB_DRAW_QWORD_SIZE;
        block_size = ((buffer->vertex_count + 3) & ~3) * sizeof(u32) + LIB_DRAW_QWORD_SIZE;
        buffer->command_cursor = reinterpret_cast<u32*>(reinterpret_cast<u8*>(buffer->command_cursor) + block_size);
        size += block_size;
    }

    {
        s16 count;
        s32 index;
        s32 pad;
        s32 qword;
        LibDrawWordBlock* colors = buffer->color_block;
        colors->header.dma_tag = DMA_TAG((buffer->vertex_count + 3) / 4 + 1, DMA_TAG_ID_CNT, buffer->command_cursor);
        colors->header.vif_qword = 0;
        count = buffer->vertex_count;
        qword = count / 4 + 1;
        index = count;

        for (pad = 0; index < LIB_DRAW_BATCH_VERTEX_COUNT && pad < 4; index++, pad++)
        {
            *buffer->colors++ = 0;
        }

        for (s32 i = qword; i < LIB_DRAW_BATCH_VERTEX_COUNT / 4; i++)
        {
            colors->qwords[i] = 0;
        }

        buffer->color_block->header.vif_codes[3] = VIF_UNPACK(VIF_UNPACK_V4_8, buffer->vertex_count, (address + 2) | VIF_UNPACK_ADD_TOPS | VIF_UNPACK_UNSIGNED);
        info->color_offset = size + LIB_DRAW_QWORD_SIZE;
        block_size = ((buffer->vertex_count + 3) & ~3) * sizeof(u32) + LIB_DRAW_QWORD_SIZE;
        buffer->command_cursor = reinterpret_cast<u32*>(reinterpret_cast<u8*>(buffer->command_cursor) + block_size);
        size += block_size;
    }

    LibDrawVectorBlock* positions = buffer->position_block;
    positions->header.dma_tag = DMA_TAG(buffer->vertex_count + 2, DMA_TAG_ID_CNT, buffer->command_cursor);
    positions->header.vif_qword = 0;
    buffer->position_block->header.vif_codes[3] = VIF_UNPACK(VIF_UNPACK_V4_32, buffer->vertex_count, (address + 3) | VIF_UNPACK_ADD_TOPS);
    info->position_offset = size + LIB_DRAW_QWORD_SIZE;
    positions->vectors[buffer->vertex_count] = 0;
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(positions) + (buffer->vertex_count + 2) * LIB_DRAW_QWORD_SIZE) = VIF_STCYCL(1, 1);
    block_size = buffer->vertex_count * LIB_DRAW_QWORD_SIZE + 2 * LIB_DRAW_QWORD_SIZE;
    buffer->command_cursor = reinterpret_cast<u32*>(reinterpret_cast<u8*>(buffer->command_cursor) + block_size);
    *reinterpret_cast<u64*>(reinterpret_cast<u8*>(positions) + (buffer->vertex_count + 3) * LIB_DRAW_QWORD_SIZE) = DMA_TAG_ID_END;
    size += block_size;

    if (buffer->command_cursor <= buffer->command_begin + buffer->word_capacity)
    {
        info->size = size;

        if (buffer->batch_count != 0)
        {
            while (!(*D_STAT & D_STAT_CIS8))
            {
            }
        }

        *D8_SADR = reinterpret_cast<u32>(buffer->chain_block);
        *D8_QWC = 0;
        *D_STAT = D_STAT_CIS8;
        *D8_CHCR = DMA_CHCR_START | DMA_CHCR_MODE_CHAIN | DMA_CHCR_DIR_FROM_MEMORY;
        buffer->batch_count++;
        buffer->vertex_count = 0;
    }
}

/**
 * @brief Copy out any pending vertices, then lay out the next scratchpad batch and switch to the other half.
 * @param buffer Draw buffer.
 */
void lib_draw_buffer_start_batch(LibDrawBuffer* buffer)
{
    if (buffer->vertex_count != 0)
    {
        lib_draw_buffer_flush_batch(buffer);
    }

    buffer->chain_block = reinterpret_cast<LibDrawChainBlock*>(reinterpret_cast<u8*>(EE_SCRATCHPAD) + buffer->scratchpad_index * LIB_DRAW_BATCH_STRIDE);
    buffer->state_block = reinterpret_cast<LibDrawStateBlock*>(buffer->chain_block + 1);
    buffer->primitive_block = reinterpret_cast<LibDrawPrimitiveBlock*>(buffer->state_block + 1);
    buffer->normal_block = reinterpret_cast<LibDrawVectorBlock*>(buffer->primitive_block + 1);
    buffer->texcoord_block = reinterpret_cast<LibDrawWordBlock*>(buffer->normal_block + 1);
    buffer->color_block = buffer->texcoord_block + 1;
    buffer->position_block = reinterpret_cast<LibDrawVectorBlock*>(buffer->color_block + 1);
    buffer->primitive_sizes = buffer->primitive_block->sizes;
    reinterpret_cast<unsigned __int128*>(buffer->primitive_sizes)[0] = 0;
    reinterpret_cast<unsigned __int128*>(buffer->primitive_sizes)[1] = 0;
    buffer->positions = reinterpret_cast<FieldVec4A*>(buffer->position_block->vectors);
    buffer->normals = reinterpret_cast<FieldVec4A*>(buffer->normal_block->vectors);
    buffer->texcoords = buffer->texcoord_block->words;
    buffer->colors = buffer->color_block->words;
    buffer->vertex_count = 0;
    buffer->primitive_count = 0;
    buffer->scratchpad_index ^= 1;
    buffer->state_pending = 0;
}

/**
 * @brief Copy out any pending vertices and finish the commands, unless they've run into the space kept for the block
 *        sizes and texture packets.
 *
 * Fills in the setup packet, appends the block sizes, hands the commands over, switches command buffers, waits for
 * the draw buffer's DMA channel and turns its interrupts back on.
 * @param buffer Draw buffer.
 * @param mode Nonzero stores the setup packet's size at its offset 0x04 too.
 * @param distance Stored in the setup packet at 0x18.
 * @param flag Stored in the setup packet at 0x3F.
 */
extern "C" void lib_draw_buffer_end(LibDrawBuffer* buffer, s32 mode, float distance, s32 flag)
{
    if (buffer->vertex_count != 0)
    {
        lib_draw_buffer_flush_batch(buffer);
    }

    if (reinterpret_cast<u8*>(buffer->command_cursor) < reinterpret_cast<u8*>(buffer->command_begin) + buffer->word_capacity -
                                                            buffer->block_capacity * sizeof(u32) - buffer->texture_count * LIB_DRAW_TEXTURE_PACKET_SIZE)
    {
        buffer->setup_packet->size = sizeof(LibDrawSetupPacket);
        buffer->setup_packet->unk04 = mode != 0 ? sizeof(LibDrawSetupPacket) : 0;
        buffer->setup_packet->unk0c = 0;
        buffer->setup_packet->unk10 = 0;
        buffer->setup_packet->unk14 = 0;
        buffer->setup_packet->unk18 = distance;
        buffer->setup_packet->unk50 = 0;
        buffer->setup_packet->batch_count = buffer->batch_count;
        buffer->setup_packet->unk3e = buffer->unkcc;
        buffer->setup_packet->unk3f = flag;
        buffer->setup_packet->command_size = reinterpret_cast<u8*>(buffer->command_cursor) - reinterpret_cast<u8*>(buffer->command_begin);
        buffer->setup_packet->unk44 = 0;
        buffer->setup_packet->unk48 = 0;
        buffer->setup_packet->unk4c = 0;

        u32* words = reinterpret_cast<u32*>(reinterpret_cast<u32>(buffer->command_cursor) | UNCACHED_SEGMENT);

        *words++ = buffer->block_count;

        for (s32 i = 0; i < buffer->block_count; i++)
        {
            *words++ = buffer->block_sizes[i];
        }

        buffer->command_cursor += ((buffer->block_count + 1) * sizeof(u32) + 15) / 16 * (16 / sizeof(u32));
        func_00454E90(buffer);

        if (buffer->unkcd)
        {
            func_004D5A50(buffer, buffer->command_begin - 4);
            buffer->unkcd = 0;
        }
        else
        {
            buffer->data = buffer->command_begin - 4;
        }

        if (buffer->command_buffer_count == 2)
        {
            buffer->command_buffer_index ^= 1;
        }

        sceDmaSync(sceDmaGetChan(D_001B6604->channel), 0, 0);
        EnableDmac(D_001B6604->channel);
    }
}

/**
 * @brief Start a new packet in the draw buffer's current command buffer, then stop the DMA queue it goes out on.
 * @param buffer Draw buffer.
 * @param unk3C Stored in the setup packet at 0x3C.
 * @param unk3D Stored in the setup packet at 0x3D.
 */
void lib_draw_buffer_begin(LibDrawBuffer* buffer, u8 unk3C, u8 unk3D)
{
    buffer->command_begin = buffer->command_buffers[buffer->command_buffer_index] + LIB_DRAW_COMMAND_HEADER_WORDS;
    buffer->command_cursor = buffer->command_begin;
    buffer->setup_packet = reinterpret_cast<LibDrawSetupPacket*>(reinterpret_cast<u32>(buffer->command_cursor) | UNCACHED_SEGMENT);
    buffer->command_cursor += sizeof(LibDrawSetupPacket) / sizeof(u32);
    buffer->setup_packet->unk3C = unk3C;
    buffer->setup_packet->unk3D = unk3D;
    buffer->setup_packet->unk54 = 0;
    buffer->setup_packet->unk56 = 0;
    buffer->scratchpad_index = 0;
    buffer->vertex_count = 0;
    buffer->batch_count = 0;
    buffer->block_count = 0;
    buffer->unkcc = 0;
    lib_draw_buffer_start_batch(buffer);

    D_001B6604->wait_idle();
    D_001B6604->stop();
}

/**
 * @brief Allocate command buffers, block sizes and packet storage.
 * @param buffer_count Command-buffer count, at most two.
 * @param word_capacity Word count before the 32-word allocation overhead.
 * @param block_capacity Number of entries in the block-size array.
 * @param staging_blocks Packet-block count, capped before adding two extra blocks.
 * @return True when all allocations succeed; false on the first failure.
 */
bool LibDrawBuffer::allocate_storage(s32 buffer_count, s32 word_capacity, s32 block_capacity, s32 staging_blocks)
{
    command_buffer_count = buffer_count;
    this->word_capacity = word_capacity;
    this->block_capacity = block_capacity;
    command_buffer_index = 0;
    ::operator delete(command_buffers[0]);
    ::operator delete(command_buffers[1]);
    command_buffers[0] = 0;
    command_buffers[1] = 0;

    for (s32 i = 0; i < buffer_count; i++)
    {
        command_buffers[i] = new (0) u32[word_capacity + 32];

        if (command_buffers[i] == 0)
        {
            return false;
        }
    }

    ::operator delete(block_sizes);
    block_sizes = new (0) u32[block_capacity];

    if (block_sizes == 0)
    {
        return false;
    }

    if (staging_blocks > block_capacity)
    {
        staging_blocks = block_capacity;
    }

    block_packets = new (0) u8[(staging_blocks + 2) * 48];

    if (block_packets == 0)
    {
        return false;
    }

    FlushCache(0);
    return true;
}

/** @brief Release command buffers, block sizes and packet storage. */
LibDrawBuffer::~LibDrawBuffer()
{
    ::operator delete(command_buffers[0]);
    ::operator delete(command_buffers[1]);
    ::operator delete(block_sizes);
    delete[] block_packets;
}

/** @brief Initialize empty command storage and texture bookkeeping. */
LibDrawBuffer::LibDrawBuffer()
{
    FlushCache(0);
    command_buffers[0] = 0;
    command_buffers[1] = 0;
    block_sizes = 0;
    texture_count = 0;
    unkcd = 1;
    unkce = 0;
    block_packets = 0;
    command_begin = 0;
}


LibClass174D10::~LibClass174D10()
{
}

/**
 * @brief Return the entry's type code.
 * @return 40.
 */
s32 LibClass174D10::func_slot14()
{
    return 40;
}

/** Record of a UV scroll output: vertex count, then the vertex UV indices. */
struct LibUvScrollRecord
{
    s32 count;
    u8 unk04[0xC];
    u8 indices[1];
};

extern "C" u32 D_0050CAE0[];
extern "C" u32 D_0050CAE4[];

/**
 * @brief Scroll the output's texture coordinates by the entry's offset on VU0.
 * @param output Output whose UVs to scroll.
 * @param index Record index.
 */
void LibClass174D10::func_slot10(LibEntryOutput* output, s32 index)
{
    u32* uvs;
    LibUvScrollRecord* record;
    u32 value;
    u8* indices;
    u32* uv;
    u32* previous;
    u32* high;
    u32* low;
    s32 i;

    record = static_cast<LibUvScrollRecord*>(output->records[index]);
    uvs = output->uvs;
    indices = record->indices;
    vu0_load_vf2(&offset_u);
    uv = &uvs[indices[0]];
    value = *uv;
    vu0_start_uv_scroll(value);
    previous = uv;
    high = D_0050CAE4;
    low = D_0050CAE0;

    for (i = 1; i < record->count; i++)
    {
        uv = &uvs[indices[i]];
        value = *uv;
        vu0_restart_uv_scroll(value, low);
        u32 h = *high;
        *previous = ee_join_halfwords(h, *low);
        previous = uv;
    }

    vu0_wait_store_vf1(D_0050CAE0);
    u32 h = *high;
    *previous = ee_join_halfwords_over_high(h, *low);
}

/**
 * @brief Return the record at the cursor and move past it, when the entry is complete or has bit `index`.
 * @param index Bit index.
 * @param size Receives the record's size.
 * @return Record, or null.
 */
u8* LibClass174D10::read_record(u32 index, u32* size)
{
    return lib_entry_read_record(this, cursor, index, size);
}

/**
 * @brief Note whether every bit is set; in mapping mode 2 scroll the offsets by the camera's reflection off the
 *        model, otherwise count the blend mode down. Rewind the records.
 * @param root Model transform; unused.
 * @return Zero on the step the countdown ends, otherwise one.
 */
s32 LibClass174D10::func_slot1C(LibTransform* root)
{
    if (table->bit_count == table->unk02)
    {
        unk19 = 1;
    }
    else
    {
        unk19 = 0;
    }

    if (table->mapping == 2)
    {
        LibVector4 normal;
        LibVector4 view;
        LibVector4 reflection;
        const LibMatrix44Value* matrix = list->model->get_transform_matrix();
        normal.x = matrix->m[0][1];
        normal.y = -matrix->m[1][1];
        normal.z = matrix->m[2][1];
        lib_normalize_vector3(&normal.x);

        LibCamera* camera = static_cast<LibCamera*>(g_display_manager->current_display);

        if (camera != 0)
        {
            view.x = camera->transform.m[0][3];
            view.y = camera->transform.m[1][3];
            view.z = camera->transform.m[2][3];
            view.w = 1.0f;
        }

        view.x -= matrix->m[0][3];
        view.y -= matrix->m[1][3];
        view.z -= matrix->m[2][3];
        lib_normalize_vector3(&view.x);
        float scale = 2.0f * (normal.x * view.x + normal.y * view.y + normal.z * view.z);
        reflection.x = scale * normal.x - view.x;
        reflection.y = scale * normal.y - view.y;
        reflection.z = scale * normal.z - view.z;
        float u = 0.5f - 0.1591554433f * func_00142148(ee_abs(reflection.z), reflection.x);
        float v = 0.5f - 0.1591554433f * func_00142148(reflection.y, reflection.z);
        offset_u = u * table->scale;

        while (offset_u >= 2.0f)
        {
            offset_u -= 2.0f;
        }

        while (offset_u <= 0.0f)
        {
            offset_u += 1.0f;
        }

        offset_v = v * table->scale;

        while (offset_v >= 2.0f)
        {
            offset_v -= 2.0f;
        }

        while (offset_v <= 0.0f)
        {
            offset_v += 1.0f;
        }
    }
    else if (blend_mode != 0 && --blend_mode == 0)
    {
        if (unk18 && list)
        {
            list->unk8d_1 = 1;
        }

        unk18 = 0;
        return 0;
    }

    cursor = records;
    return 1;
}

/**
 * @brief Use a resource's bit table, records and two offsets without owning them.
 * @param value Resource data.
 */
void LibClass174D10::set_borrowed_data(void* value)
{
    data = value;
    data_is_borrowed = 1;
    table = reinterpret_cast<LibOffsetBitTableHeader*>(static_cast<u8*>(value) + 0x10);
    u32* words = table->words;
    s32 count = table->bit_count;
    bits.borrow_words(count, words);
    records = reinterpret_cast<u8*>(table) + table->records_offset;
    set_offset_u(table->offset[0]);
    set_offset_v(table->offset[1]);
}

/** @brief Start as an entry of kind 5 with blend mode 0. */
LibClass174D10::LibClass174D10()
{
    unk19 = 0;
    unk0f = 5;
    blend_mode = 0;
}

/** @brief Start unattached, with unk0e set to two. */
LibClass174D30::LibClass174D30()
{
    unk0e = 2;
}

/**
 * @brief Return the entry's type code.
 * @return Six.
 */
s32 LibClass174D30::func_slot14()
{
    return 6;
}

LibClass174D50::~LibClass174D50()
{
}

/**
 * @brief Return the entry's type code.
 * @return 36.
 */
s32 LibClass174D50::func_slot14()
{
    return 36;
}

/** Record of a color output: vertex count, then the vertex color indices. */
struct LibColorRecord
{
    s32 count;
    u8 unk04[0xC];
    u8 indices[1];
};

/**
 * @brief Tint the record's vertex colors by the entry's color on VU0.
 *
 * Each color is widened and handed to the microprogram while the previous one is read back and packed.
 * @param output Output whose colors change.
 * @param index Bit index, which picks the record of color indices.
 */
void LibClass174D50::func_slot10(LibEntryOutput* output, s32 index)
{
    u32* colors;
    LibColorRecord* record;
    u8* indices;
    u32 entry;
    u32* previous;
    u32 value;
    unsigned __int128 tinted;
    unsigned __int128 wide;
    u32 result;
    s32 count;
    s32 i;
    u32* slot;

    colors = output->colors;
    record = static_cast<LibColorRecord*>(output->records[index]);
    indices = record->indices;
    vu0_load_vf2(&color);
    entry = indices[0];
    value = colors[entry];
    wide = vu0_widen_color(value);
    vu0_start_color_tint(wide);
    count = record->count;
    previous = &colors[entry];

    for (i = 1; i < count; i++)
    {
        entry = indices[i];
        slot = &colors[entry];
        value = *slot;
        wide = vu0_widen_color(value);
        tinted = vu0_read_color_tint();
        vu0_start_color_tint(wide);
        result = vu0_pack_color(tinted);
        *previous = result;
        previous = slot;
    }

    tinted = vu0_read_color_tint();
    result = vu0_pack_color(tinted);
    *previous = result;
}

/**
 * @brief Return the record at the cursor and move past it, when the entry is complete or has bit `index`.
 * @param index Bit index.
 * @param size Receives the record's size.
 * @return Record, or null.
 */
u8* LibClass174D50::read_record(u32 index, u32* size)
{
    return lib_entry_read_record(this, cursor, index, size);
}

/**
 * @brief Note whether every bit is set, count the blend mode down and rewind the records.
 * @param root Model transform; unused.
 * @return Zero on the step the countdown ends, otherwise one.
 */
s32 LibClass174D50::func_slot1C(LibTransform* root)
{
    if (table->bit_count == table->unk02)
    {
        unk19 = 1;
    }
    else
    {
        unk19 = 0;
    }

    if (blend_mode != 0 && --blend_mode == 0)
    {
        if (unk18 && list)
        {
            list->unk8d_1 = 1;
        }

        unk18 = 0;
        return 0;
    }

    blend_mode = 0;
    cursor = records;
    return 1;
}

/**
 * @brief Use a resource's bit table, records and colour without owning them; a colour other than white marks the
 *        owning list.
 * @param value Resource data.
 */
void LibClass174D50::set_borrowed_data(void* value)
{
    data = value;
    data_is_borrowed = 1;
    table = reinterpret_cast<LibColorBitTableHeader*>(static_cast<u8*>(value) + 0x10);
    u32* words = table->words;
    s32 count = table->bit_count;
    bits.borrow_words(count, words);
    records = reinterpret_cast<u8*>(table) + table->records_offset;
    FieldVec4A source(table->color[0], table->color[1], table->color[2], table->color[3]);
    color = source;

    if (color.x != 1.0f || color.y != 1.0f || color.z != 1.0f || color.w != 1.0f)
    {
        if (unk18 != 1 && list != 0)
        {
            list->unk8d_1 = 1;
        }

        unk18 = 1;
        blend_mode = 0;
    }
    else
    {
        blend_mode = 2;
    }
}

/** @brief Start as an entry of kind 6 with a white colour. */
LibClass174D50::LibClass174D50()
{
    unk19 = 0;
    unk0f = 6;
    color = FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f);
    blend_mode = 0;
}

/**
 * @brief Find the first DTT chunk in a chunk list.
 * @param out Receives the chunk's data size and address.
 * @param chunk First chunk.
 * @return Whether a DTT chunk was found.
 */
bool func_00456D60(LibChunkData* out, LibResourceChunkHeader* chunk)
{
    for (;;)
    {
        if (chunk->magic == LIB_DTT_CHUNK_MAGIC)
        {
            break;
        }

        chunk = chunk->next_offset == 0 ? 0 : (LibResourceChunkHeader*)((u8*)chunk + chunk->next_offset);

        if (!chunk)
        {
            return false;
        }
    }

    u32* block = (u32*)(chunk + 1);
    out->size = *block;
    out->data = block + 1;
    return true;
}

/** Factor IDs whose counts LibFactorCounts keeps, padded with an unused ID. */
extern "C" const u16 D_004ED1B0[LIB_COUNTED_FACTOR_COUNT];

#define LIB_FACTOR_COUNTS_KEY 0x1C62
#define LIB_FACTOR_TABLE_KEY 0x83A8

// TODO: Like the other saved-data checksums here, these only match at optimization level 0.
#pragma push
#pragma optimization_level 0

/**
 * @brief Add up a byte range for a factor count list's checksums, each byte plus three times its index.
 * @param list Factor count list; unused.
 * @param data Bytes to add up.
 * @param size Byte count.
 * @return Sum.
 */
u16 lib_factor_checksum(LibFactorCounts* list, const u8* data, s32 size)
{
    u16 sum = 0;
    s32 i;

    for (i = 0; i < size; i++)
    {
        sum += *data;
        sum += (u16)(i * 3);
        data++;
    }

    return sum;
}

/**
 * @brief Check both of a factor count list's checksums.
 * @param list Factor count list.
 * @return Whether the counts and the factor table both match their checksums.
 */
bool lib_factor_counts_valid(LibFactorCounts* list)
{
    s32 checksum = list->checksum;

    if (checksum != (lib_factor_checksum(list, (const u8*)list->counts, sizeof(list->counts)) ^ LIB_FACTOR_COUNTS_KEY))
    {
        return false;
    }

    checksum = list->table_checksum;

    if (checksum != (lib_factor_checksum(list, (const u8*)D_004ED1B0, sizeof(D_004ED1B0)) ^ LIB_FACTOR_TABLE_KEY))
    {
        return false;
    }

    return true;
}

/**
 * @brief Check whether a factor has been counted, clearing the list first if its checksums are bad.
 * @param list Factor count list.
 * @param factor Factor ID.
 * @return Whether the factor's count is positive.
 */
bool lib_factor_counted(LibFactorCounts* list, s32 factor)
{
    if (!lib_factor_counts_valid(list))
    {
        lib_factor_counts_reset(list);
        return false;
    }

    if (lib_factor_count(list, factor) > 0)
    {
        return true;
    }

    return false;
}

/**
 * @brief Lower a factor's count by one.
 * @param list Factor count list.
 * @param factor Factor ID.
 */
void lib_factor_count_lower(LibFactorCounts* list, s32 factor)
{
    lib_factor_count_set(list, factor, lib_factor_count(list, factor) - 1);
}

/**
 * @brief Raise a factor's count by one.
 * @param list Factor count list.
 * @param factor Factor ID.
 */
void lib_factor_count_raise(LibFactorCounts* list, s32 factor)
{
    lib_factor_count_set(list, factor, lib_factor_count(list, factor) + 1);
}

/**
 * @brief Look up a factor's count.
 * @param list Factor count list.
 * @param factor Factor ID.
 * @return Count, or zero for a factor that isn't counted.
 */
s32 lib_factor_count(LibFactorCounts* list, s32 factor)
{
    s32 i;

    for (i = 0; i < LIB_COUNTED_FACTOR_COUNT; i++)
    {
        if (factor == D_004ED1B0[i])
        {
            return (s8)list->counts[i];
        }
    }

    return 0;
}

/**
 * @brief Set a factor's count and refresh the counts' checksum.
 * @param list Factor count list.
 * @param factor Factor ID.
 * @param count New count.
 * @return Whether the factor is counted.
 */
bool lib_factor_count_set(LibFactorCounts* list, s32 factor, s32 count)
{
    s32 i;

    for (i = 0; i < LIB_COUNTED_FACTOR_COUNT; i++)
    {
        if (factor == D_004ED1B0[i])
        {
            list->counts[i] = count;
            list->checksum = lib_factor_checksum(list, (const u8*)list->counts, sizeof(list->counts)) ^ LIB_FACTOR_COUNTS_KEY;
            return true;
        }
    }

    return false;
}

/**
 * @brief Clear every count and rewrite both checksums.
 * @param list Factor count list.
 */
void lib_factor_counts_reset(LibFactorCounts* list)
{
    memset_guess(list->counts, 0, sizeof(list->counts));
    list->checksum = lib_factor_checksum(list, (const u8*)list->counts, sizeof(list->counts)) ^ LIB_FACTOR_COUNTS_KEY;
    list->table_checksum = lib_factor_checksum(list, (const u8*)D_004ED1B0, sizeof(D_004ED1B0)) ^ LIB_FACTOR_TABLE_KEY;
}

#pragma pop

/** Keys of the trophy record encoding. */
enum
{
    LIB_TROPHY_RECORD_KEY_SEED = 0x437312F8,
    LIB_TROPHY_RECORD_KEY_STEP = 0x12D953F6,
    LIB_TROPHY_RECORD_CHECKSUM_SEED = 0x13129FDE,
    LIB_TROPHY_RECORD_CHECKSUM_MASK = 0xFEFCFEFD
};

// TODO: This only matches at optimization level 0, like the other saved-data checksums here.
#pragma push
#pragma optimization_level 0

/**
 * @brief Decode a trophy record in place, then check it against the checksum in its first word.
 * @param record Encoded record (LIB_TROPHY_RECORD_SIZE bytes).
 * @return Whether the decoded record's checksum matches.
 */
bool lib_trophy_record_decode(void* record)
{
    u32* word;
    u32 key;
    u32 checksum;
    s32 i;
    s32 count;
    s32 j;
    bool valid;

    word = (u32*)record;
    count = LIB_TROPHY_RECORD_SIZE / sizeof(u32);
    key = LIB_TROPHY_RECORD_KEY_SEED;

    for (i = 0; i < count; i++)
    {
        *word ^= key;
        word++;

        if (i & 1)
        {
            key <<= 2;
        }
        else
        {
            key >>= 2;
        }

        key += LIB_TROPHY_RECORD_KEY_STEP;
    }

    word = (u32*)record;
    word++;
    count = LIB_TROPHY_RECORD_SIZE / sizeof(u32) - 1;
    checksum = LIB_TROPHY_RECORD_CHECKSUM_SEED;

    for (j = 0; j < count; j++)
    {
        checksum <<= 1;
        checksum += *word++ ^ LIB_TROPHY_RECORD_CHECKSUM_MASK;
    }

    if (*(u32*)record == checksum)
    {
        valid = true;
    }
    else
    {
        valid = false;
    }

    return valid;
}

#pragma pop

// TODO: Like the decoder, this only matches at optimization level 0.
#pragma push
#pragma optimization_level 0

/**
 * @brief Store a trophy record's checksum in its first word, then encode the record in place.
 * @param record Decoded record (LIB_TROPHY_RECORD_SIZE bytes).
 */
void lib_trophy_record_encode(void* record)
{
    u32* word;
    u32 key;
    u32 checksum;
    s32 i;
    s32 count;
    s32 j;

    word = (u32*)record;
    word++;
    count = LIB_TROPHY_RECORD_SIZE / sizeof(u32) - 1;
    checksum = LIB_TROPHY_RECORD_CHECKSUM_SEED;

    for (j = 0; j < count; j++)
    {
        checksum <<= 1;
        checksum += *word++ ^ LIB_TROPHY_RECORD_CHECKSUM_MASK;
    }

    *(u32*)record = checksum;

    word = (u32*)record;
    count = LIB_TROPHY_RECORD_SIZE / sizeof(u32);
    key = LIB_TROPHY_RECORD_KEY_SEED;

    for (i = 0; i < count; i++)
    {
        *word ^= key;
        word++;

        if (i & 1)
        {
            key <<= 2;
        }
        else
        {
            key >>= 2;
        }

        key += LIB_TROPHY_RECORD_KEY_STEP;
    }
}

#pragma pop

// TODO: This only matches at optimization level 0, and with an unused local cleared at the start; I don't know
// what the local was for.
#pragma push
#pragma optimization_level 0

/**
 * @brief Compute the checksum the game stores with its saved records.
 * @param seed Starting value, usually the record's key.
 * @param data Bytes to check.
 * @param size Number of bytes.
 * @return Checksum.
 */
u16 lib_compute_checksum(u16 seed, const void* data, s32 size)
{
    u32 checksum = seed;
    u32 total = 0;
    const u8* bytes = (const u8*)data;

    for (s32 i = 0; i < size; i++)
    {
        u8 value = *bytes++;
        checksum = (value << 8) + (checksum * LIB_CHECKSUM_MULTIPLIER + LIB_CHECKSUM_INCREMENT);
    }

    return checksum;
}

// TODO: The settings functions below inline the checksum, but func_004588E0 still calls lib_compute_checksum for
// the encoded words and the extra block, so the inlined sites use this copy instead of auto inlining.
/**
 * @brief Inline copy of lib_compute_checksum.
 * @param seed Starting value, usually the record's key.
 * @param data Bytes to check.
 * @param size Number of bytes.
 * @return Checksum.
 */
static inline u16 lib_inline_checksum(u16 seed, const void* data, s32 size)
{
    u32 checksum = seed;
    u32 total = 0;
    const u8* bytes = (const u8*)data;

    for (s32 i = 0; i < size; i++)
    {
        u8 value = *bytes++;
        checksum = (value << 8) + (checksum * LIB_CHECKSUM_MULTIPLIER + LIB_CHECKSUM_INCREMENT);
    }

    return checksum;
}

#pragma pop


// TODO: Like the checksum above, this only matches at optimization level 0.
#pragma push
#pragma optimization_level 0

/**
 * @brief Read one trophy flag.
 * @param flags Trophy flags.
 * @param index Trophy number.
 * @return Whether the flag is set.
 */
static inline bool lib_trophy_flag(LibTrophyFlags* flags, u32 index)
{
    u32 byte = index / 8;
    u32 bit = index & 7;
    return !!((flags->flags.bytes[byte] >> bit) & 1);
}

/**
 * @brief Pick a new random checksum seed for the trophy flags and recompute their checksum.
 * @param flags Trophy flags.
 */
void lib_trophy_flags_update_checksum(LibTrophyFlags* flags)
{
    flags->checksum_seed = resident_next_random_word();
    u32 value = flags->checksum_seed;
    u32 sum = 0;

    for (s32 i = 0; i < LIB_TROPHY_COUNT; i++)
    {
        u32 index = i;
        s32 bit = lib_trophy_flag(flags, index);

        if (value & 1)
        {
            bit ^= 1;
        }

        value = value * LIB_CHECKSUM_MULTIPLIER + LIB_CHECKSUM_INCREMENT;
        sum += bit * value;
        value = (u64)(value * value) + 0xD45666F2;
    }

    sum += flags->trophy_key ^ value;
    flags->checksum = sum;
}

/**
 * @brief Compute the trophy flags' checksum from a seed: each flag, flipped by the seed's low bit, weighted by the next
 *        value of the seed sequence, plus the trophy key mixed with the final seed.
 * @param flags Trophy flags.
 * @param seed Seed.
 * @param checksum Receives the checksum.
 */
void lib_trophy_flags_checksum(LibTrophyFlags* flags, const u32* seed, u32* checksum)
{
    u32 value = *seed;
    u32 sum = 0;
    s32 i;

    for (i = 0; i < LIB_TROPHY_COUNT; i++)
    {
        s32 bit = lib_trophy_flag(flags, i);

        if (value & 1)
        {
            bit ^= 1;
        }

        value = value * LIB_CHECKSUM_MULTIPLIER + LIB_CHECKSUM_INCREMENT;
        sum += bit * value;
        value = (u64)(value * value) + 0xD45666F2;
    }

    sum += flags->trophy_key ^ value;
    *checksum = sum;
}

#pragma pop

// TODO: This only matches at optimization level 1 with the peephole and tree transformations off, which keeps the
// inlined checksum's O0 shape; I haven't found what the original build did instead.
#pragma push
#pragma optimization_level 1
#pragma peephole off
#pragma opt_treetransformation off

/**
 * @brief Store an entry of the settings' 10 by 10 byte grid, limited to 0 through 70, when the settings checksum is
 *        valid, and reseal the checksum.
 * @param settings System settings.
 * @param row Row, 1 through 10.
 * @param column Column, 1 through 10.
 * @param value Value to store.
 */
void func_004577A0(LibSystemSettings* settings, s32 row, s32 column, s32 value)
{
    if (settings->checksum != lib_inline_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return;
    }

    if (column <= 0 || column > LIB_SETTINGS_GRID_SIZE)
    {
        return;
    }

    if (row <= 0 || row > LIB_SETTINGS_GRID_SIZE)
    {
        return;
    }

    value += 40597;
    value = clamp(value, 40597, 40667);
    value -= 40597;
    settings->unk40[row - 1][column - 1] = value ^ LIB_RECORD_XOR_BYTE;
    settings->key = resident_next_random_word();
    settings->checksum = lib_inline_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start);
}

#pragma pop

// TODO: Like the checksums above, this only matches at optimization level 0.
#pragma push
#pragma optimization_level 0

/**
 * @brief Read an entry of the settings' 10 by 10 byte grid.
 * @param settings System settings.
 * @param row Row, 1 through 10.
 * @param column Column, 1 through 10.
 * @return Entry, or zero when the checksum is invalid or the position is out of range.
 */
s32 func_00457980(LibSystemSettings* settings, s32 row, s32 column)
{
    if (settings->checksum != lib_inline_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    if (column <= 0 || column > LIB_SETTINGS_GRID_SIZE)
    {
        return 0;
    }

    if (row <= 0 || row > LIB_SETTINGS_GRID_SIZE)
    {
        return 0;
    }

    return settings->unk40[row - 1][column - 1] ^ LIB_RECORD_XOR_BYTE;
}

#pragma pop

/** "Sophia". */
extern const char D_00505B18[];

/** "Fate". */
extern const char D_00505B20[];

// TODO: Like the saved-data functions around them, these only match at optimization level 0.
#pragma push
#pragma optimization_level 0

/**
 * @brief Give Sophia's records their starting values: level 1, three equipment slots with the first three
 *        emptied, base stamina 15, base luck 135 and Sophia's name.
 * @param record Character record.
 * @param equipment Character equipment record.
 */
extern "C" void func_00457B20(LibCharacterRecord* record, LibCharacterEquipment* equipment)
{
    set_character_base_level(record, 1);
    set_character_level(record, 1);
    set_character_experience(record, 0);
    set_equipment_slot_limit(equipment, 3);
    set_equipment_item_id(equipment, 0, 0);
    set_equipment_item_id(equipment, 1, 0);
    set_equipment_item_id(equipment, 2, 0);
    set_equipment_base_stamina(equipment, 15);
    set_equipment_base_luck(equipment, 135);

    const char* source = D_00505B18;
    char* destination = equipment->character_name;

    while ((*destination++ = *source++))
    {
    }
}

/**
 * @brief Give Fate's records their starting values: level 1, three equipment slots with the first three
 *        emptied, base stamina 15, base luck 120 and Fate's name.
 * @param record Character record.
 * @param equipment Character equipment record.
 */
extern "C" void func_00458110(LibCharacterRecord* record, LibCharacterEquipment* equipment)
{
    set_character_base_level(record, 1);
    set_character_level(record, 1);
    set_character_experience(record, 0);
    set_equipment_slot_limit(equipment, 3);
    set_equipment_item_id(equipment, 0, 0);
    set_equipment_item_id(equipment, 1, 0);
    set_equipment_item_id(equipment, 2, 0);
    set_equipment_base_stamina(equipment, 15);
    set_equipment_base_luck(equipment, 120);

    const char* source = D_00505B20;
    char* destination = equipment->character_name;

    while ((*destination++ = *source++))
    {
    }
}

#pragma pop

// TODO: Like the saved-data functions around it, this only matches at optimization level 0.
#pragma push
#pragma optimization_level 0

/**
 * @brief Clear a character's record pair, run the kind's setup and store the kind.
 * @param output Output record.
 * @param input Input record.
 * @param kind Record kind; 1 and 2 have setups.
 */
extern "C" void func_00458700(LibResourceRecordC4* output, LibResourceRecord114* input, s32 kind)
{
    memset_guess(output, 0, sizeof(LibResourceRecordC4));
    memset_guess(input, 0, sizeof(LibResourceRecord114));

    switch (kind)
    {
    case 1:
        func_00458110(reinterpret_cast<LibCharacterRecord*>(output), reinterpret_cast<LibCharacterEquipment*>(input));
        break;
    case 2:
        func_00457B20(reinterpret_cast<LibCharacterRecord*>(output), reinterpret_cast<LibCharacterEquipment*>(input));
        break;
    case 0:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        break;
    }

    output->kind = kind;
    output->unk02 = 0;
}

#pragma pop

// TODO: Like the saved-data functions around it, this only matches at optimization level 0.
#pragma push
#pragma optimization_level 0

/**
 * @brief Apply the saved sound output mode, speaker angles and vibration setting.
 * @param settings System settings.
 */
void func_004587C0(LibSystemSettings* settings)
{
    u8 output = settings->sound_output;

    switch (output)
    {
    case 0:
        resident_sound_set_output_mode(g_sound, 1);
        break;
    case 1:
        resident_sound_set_output_mode(g_sound, 0);
        break;
    case 2:
        resident_sound_set_output_mode(g_sound, 2);
        break;
    case 3:
        resident_sound_set_output_mode(g_sound, 3);
        break;
    }

    float* angles = settings->speaker_angles;
    resident_sound_set_speaker_angles(g_sound, angles);
    s32 vibration = (u8)settings->vibration;
    resident_pad_set_vibration_enabled(g_input_system, 0, vibration);
}

#pragma pop

/** Settings grid defaults, XOR-encoded, indexed [column][row]. */
extern "C" const u8 D_004ED140[LIB_SETTINGS_GRID_SIZE][LIB_SETTINGS_GRID_SIZE];

#define LIB_SETTINGS_GRID_TABLE_KEY 0xF7

// TODO: Like the saved-data functions around it, this only matches at optimization level 0.
#pragma push
#pragma optimization_level 0

/**
 * @brief Pick a new key for the settings and recompute their checksum.
 * @param settings System settings.
 */
static inline void settings_reseal(LibSystemSettings* settings)
{
    settings->key = resident_next_random_word();
    settings->checksum = lib_inline_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start);
}

/**
 * @brief Pick a new key for the extra protected block and recompute its checksum.
 * @param settings System settings.
 */
static inline void settings_reseal_extra(LibSystemSettings* settings)
{
    settings->extra_key = resident_next_random_word();
    settings->extra_checksum = lib_compute_checksum(settings->extra_key, &settings->extra_checksum_start, (u8*)&settings->extra_checksum - &settings->extra_checksum_start);
}

/**
 * @brief Store unk27 when the settings checksum is valid, and reseal the checksum.
 * @param settings System settings.
 * @param value Value to store.
 */
static inline void settings_set_unk27(LibSystemSettings* settings, u8 value)
{
    if (settings->checksum == lib_inline_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        settings->unk27 = value;
        settings_reseal(settings);
    }
}

/**
 * @brief Store the first checksummed byte when the settings checksum is valid, and reseal the checksum.
 * @param settings System settings.
 * @param value Value to store.
 */
static inline void settings_set_checksum_start(LibSystemSettings* settings, u8 value)
{
    if (settings->checksum == lib_inline_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        settings->checksum_start = value;
        settings_reseal(settings);
    }
}

/**
 * @brief Save a difficulty when the settings checksum is valid, and reseal the checksum.
 * @param settings System settings.
 * @param value Difficulty to save.
 */
static inline void settings_set_difficulty(LibSystemSettings* settings, u8 value)
{
    if (settings->checksum == lib_inline_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        settings->difficulty = value;
        settings_reseal(settings);
    }
}

/**
 * @brief Store unk2C, XOR-encoded, when the settings checksum is valid, and reseal the checksum.
 * @param settings System settings.
 * @param value Value to store.
 */
static inline void settings_set_unk2C(LibSystemSettings* settings, u32 value)
{
    if (settings->checksum == lib_inline_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        settings->unk2C = value ^ LIB_RECORD_XOR_WORD;
        settings_reseal(settings);
    }
}

/**
 * @brief Store an encoded word, limited to 0 through a maximum, when the settings checksum is valid, and reseal the
 *        checksum.
 * @param settings System settings.
 * @param field Encoded word to store.
 * @param value Value to store.
 * @param maximum Largest value kept.
 */
static inline void settings_set_encoded(LibSystemSettings* settings, u32* field, s32 value, s32 maximum)
{
    if (settings->checksum == lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        value += 40597;
        value = clamp(value, 40597, maximum + 40597);
        value -= 40597;
        *field = value ^ LIB_RECORD_XOR_WORD;
        settings->key = resident_next_random_word();
        settings->checksum = lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start);
    }
}

// TODO: An inline copy of lib_trophy_flags_update_checksum, which isn't inlined here on its own.
/**
 * @brief Pick a new random checksum seed for the trophy flags and recompute their checksum.
 * @param flags Trophy flags.
 */
static inline void trophy_flags_update_checksum(LibTrophyFlags* flags)
{
    flags->checksum_seed = resident_next_random_word();
    u32 value = flags->checksum_seed;
    u32 sum = 0;

    for (s32 i = 0; i < LIB_TROPHY_COUNT; i++)
    {
        u32 index = i;
        s32 bit = lib_trophy_flag(flags, index);

        if (value & 1)
        {
            bit ^= 1;
        }

        value = value * LIB_CHECKSUM_MULTIPLIER + LIB_CHECKSUM_INCREMENT;
        sum += bit * value;
        value = (u64)(value * value) + 0xD45666F2;
    }

    sum += flags->trophy_key ^ value;
    flags->checksum = sum;
}

/**
 * @brief Give the system settings their defaults: buttons, options, sealed record, trophy flags, protected values,
 *        speaker angles from the sound system, colours, the settings grid and the factor counts.
 * @param settings System settings.
 */
extern "C" void func_004588E0(LibSystemSettings* settings)
{
    memset_guess(settings, 0, 4);
    settings_reseal(settings);
    memset_guess(&settings->unk188, 0, 0x20);
    settings_reseal_extra(settings);
    lib_options_set_unk18(&settings->unk188, 0);
    lib_options_set_universe_unlocked(&settings->unk188, 0);
    lib_options_set_fourth_dimension_unlocked(&settings->unk188, 0);
    lib_options_set_color_unlock_level(&settings->unk188, 0);
    memset_guess(&settings->sealed_record, 0, sizeof(LibSealedRecord));
    lib_seal_record(&settings->sealed_record);
    settings->confirm_buttons = 0x4000;
    settings->cancel_buttons = 0x2000;
    settings->alternate_buttons = 0x1000;
    settings->extra_buttons = 0x8000;
    settings->unk08[0] = 0x400;
    settings->unk08[1] = 0x800;
    settings->unk08[2] = 0x100;
    settings->unk08[3] = 0x200;
    settings->unk20 = 0;
    settings->unk21 = 1;
    settings->unk24_low = 0;
    settings->unk24_mid = 0;
    settings->sound_output = LIB_SOUND_STEREO;
    settings->vibration = 0;
    settings->trophy_flags.flags.resize(LIB_TROPHY_COUNT);
    settings->trophy_flags.flags.clear();
    trophy_flags_update_checksum(&settings->trophy_flags);
    settings->unk188 = resident_next_random_word();
    settings->unk24_bit4 = 1;
    settings_set_unk27(settings, 0);
    settings_set_checksum_start(settings, 1);
    settings_set_difficulty(settings, LIB_DIFFICULTY_GALAXY);
    settings_set_encoded(settings, &settings->unk30, 0, 99999);
    settings_set_encoded(settings, &settings->encoded_fol, 0, 99999999);
    settings_set_encoded(settings, &settings->unk38, 0, 99999);
    settings_set_encoded(settings, &settings->unk3C, 0, 9999);
    settings_set_unk2C(settings, 0);
    settings->unk22 = 1;
    settings->unk23 = 0;
    settings->widescreen = 0;
    settings->unk24_bit6 = 0;
    settings->event_skip = 0;
    settings->unk18D = 0;

    for (s32 i = 0; i < 4; i++)
    {
        // TODO: Written as a byte offset; indexing the array adds the operands the other way round.
        *(float*)((u8*)settings->speaker_angles + i * 4) = resident_system_get_sound(resident_get_system())->speaker_angles[i];
    }

    settings->unk10[0] = 0x80A0A000;
    settings->unk10[1] = 0x80505000;
    settings->unk10[2] = 0x80505000;
    settings->unk10[3] = 0x80101000;
    u8 invalid = 0;

    for (s32 row = 0; row < LIB_SETTINGS_GRID_SIZE; row++)
    {
        for (s32 column = 0; column < LIB_SETTINGS_GRID_SIZE; column++)
        {
            s32 value = D_004ED140[column][row] ^ LIB_SETTINGS_GRID_TABLE_KEY;

            // TODO: A test for values above 26, but only the negated form matches.
            if (-(value + 10) < -36)
            {
                invalid = 1;
            }

            func_004577A0(settings, row + 1, column + 1, value);
        }
    }

    if (invalid)
    {
        for (s32 row = 0; row < LIB_SETTINGS_GRID_SIZE; row++)
        {
            for (s32 column = 0; column < LIB_SETTINGS_GRID_SIZE; column++)
            {
                func_004577A0(settings, row + 1, column + 1, 1);
            }
        }
    }

    lib_factor_counts_reset(&settings->factor_counts);
}

#pragma pop

// TODO: These only match with tree transformation, constant folding, lifetime splitting, loop rotation and
// control flow optimization off: the inlined checksum keeps unfolded loop bounds and one accumulator register.
// I haven't found the build setting behind it.
#pragma push
#pragma opt_treetransformation off
#pragma opt_foldconstants off
#pragma opt_lifetimes off
#pragma opt_rotateloops off
#pragma opt_optimizecontrolflow off

/**
 * @brief Encode a saved record and seal it with a fresh checksum; a damaged record is wiped instead.
 * @param record Record to seal; an already sealed record is left alone.
 */
extern "C" void lib_seal_record(LibSealedRecord* record)
{
    s32 i;

    if (record->sealed == 0)
    {
        record->sealed = LIB_RECORD_SEALED;
        record->unk00 ^= LIB_RECORD_XOR_BYTE;
        record->unk02 ^= LIB_RECORD_XOR_HALFWORD;
        record->unk04 ^= LIB_RECORD_XOR_WORD;
        record->unk08 ^= LIB_RECORD_XOR_WORD;
        record->unk0C ^= LIB_RECORD_XOR_WORD;
        record->unk10 ^= LIB_RECORD_XOR_WORD;
        record->unk14 ^= LIB_RECORD_XOR_WORD;
        record->unk18 ^= LIB_RECORD_XOR_WORD;
        record->unk1C ^= LIB_RECORD_XOR_WORD;
        record->unk20 ^= LIB_RECORD_XOR_WORD;
        record->unk24 ^= LIB_RECORD_XOR_WORD;
        record->unk28 ^= LIB_RECORD_XOR_WORD;
        record->unk2C ^= LIB_RECORD_XOR_WORD;
        record->unk30 ^= LIB_RECORD_XOR_WORD;
        record->unk34 ^= LIB_RECORD_XOR_WORD;
        record->unk38 ^= LIB_RECORD_XOR_WORD;
        record->unk3C ^= LIB_RECORD_XOR_WORD;
        record->unk40 ^= LIB_RECORD_XOR_WORD;
        record->unk44 ^= LIB_RECORD_XOR_WORD;
        record->unk48 ^= LIB_RECORD_XOR_WORD;
        record->unk4C ^= LIB_RECORD_XOR_WORD;
        record->unk50 ^= LIB_RECORD_XOR_WORD;
        record->unk54 ^= LIB_RECORD_XOR_WORD;
        record->unk58 ^= LIB_RECORD_XOR_WORD;

        for (i = 0; i < LIB_RECORD_ENCODED_TAIL_SIZE; i++)
        {
            record->encoded_tail[i] ^= LIB_RECORD_XOR_BYTE;
        }

        record->key = resident_next_random_word();
        record->checksum = lib_inline_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u8*)&record->checksum - (u8*)record);
    }
    else if (record->sealed != LIB_RECORD_SEALED)
    {
        memset_guess(record, 0, sizeof(LibSealedRecord));
    }
}

// TODO: The setters below get the settings from unk188 on, so this repeats that part of LibSystemSettings.
/** System settings from unk188 on, as the extra block's setters receive them. */
struct LibSettingsExtraView
{
    u8 unk00[0x18];
    u8 extra_checksum_start;
    u8 universe_unlocked;
    u8 fourth_dimension_unlocked;
    u8 color_unlock_level;
    u16 extra_checksum;
    u16 extra_key;
};

/**
 * @brief Store a byte of the extra protected block when its checksum is valid, and reseal the block.
 * @param extra System settings from unk188 on.
 * @param field Byte to store.
 * @param value Value to store.
 */
static inline void settings_extra_set_byte(LibSettingsExtraView* extra, u8* field, u8 value)
{
    // TODO: The size only matches as a difference of integer addresses. As a pointer difference, like the other
    // checksum calls, the compiler doesn't keep the two addresses in registers.
    if (extra->extra_checksum == lib_inline_checksum(extra->extra_key, &extra->extra_checksum_start, (s32)&extra->extra_checksum - (s32)&extra->extra_checksum_start))
    {
        *field = value;
        extra->extra_key = resident_next_random_word();
        extra->extra_checksum = lib_inline_checksum(extra->extra_key, &extra->extra_checksum_start, (s32)&extra->extra_checksum - (s32)&extra->extra_checksum_start);
    }
}

/**
 * @brief Set the colour unlock level when the extra block's checksum is valid, and reseal it.
 * @param options Settings block from unk188 on.
 * @param value New value.
 */
extern "C" void lib_options_set_color_unlock_level(void* options, u8 value)
{
    LibSettingsExtraView* extra = static_cast<LibSettingsExtraView*>(options);
    settings_extra_set_byte(extra, &extra->color_unlock_level, value);
}

/**
 * @brief Set whether the 4D difficulty is unlocked when the extra block's checksum is valid, and reseal it.
 * @param options Settings block from unk188 on.
 * @param value New value.
 */
extern "C" void lib_options_set_fourth_dimension_unlocked(void* options, u8 value)
{
    LibSettingsExtraView* extra = static_cast<LibSettingsExtraView*>(options);
    settings_extra_set_byte(extra, &extra->fourth_dimension_unlocked, value);
}

/**
 * @brief Set whether the Universe difficulty is unlocked when the extra block's checksum is valid, and reseal it.
 * @param options Settings block from unk188 on.
 * @param value New value.
 */
extern "C" void lib_options_set_universe_unlocked(void* options, u8 value)
{
    LibSettingsExtraView* extra = static_cast<LibSettingsExtraView*>(options);
    settings_extra_set_byte(extra, &extra->universe_unlocked, value);
}

/**
 * @brief Set the extra block's first byte when its checksum is valid, and reseal it.
 * @param options Settings block from unk188 on.
 * @param value New value.
 */
extern "C" void lib_options_set_unk18(void* options, u8 value)
{
    LibSettingsExtraView* extra = static_cast<LibSettingsExtraView*>(options);
    settings_extra_set_byte(extra, &extra->extra_checksum_start, value);
}

#pragma pop





// TODO: Like the saved-data functions before it, this only matches at optimization level 0.
#pragma push
#pragma optimization_level 0

/** @brief Free the system settings, the two record arrays and the padding block, and remove their entries. */
void lib_free_system_data(void)
{
    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());

    LibSystemSettings* settings = reinterpret_cast<LibSystemSettings*>(resident_find_entry(table, LIB_ENTRY_SYSTEM_SETTINGS));
    delete settings;
    LibResourceRecordC4* outputs = reinterpret_cast<LibResourceRecordC4*>(resident_find_entry(table, LIB_ENTRY_RECORD_OUTPUTS));
    delete[] outputs;
    LibResourceRecord114* inputs = reinterpret_cast<LibResourceRecord114*>(resident_find_entry(table, LIB_ENTRY_RECORD_INPUTS));
    delete[] inputs;
    u8* padding = reinterpret_cast<u8*>(resident_find_entry(table, LIB_ENTRY_PADDING));
    delete[] padding;
    resident_remove_entry(table, LIB_ENTRY_SYSTEM_SETTINGS);
    resident_remove_entry(table, LIB_ENTRY_RECORD_OUTPUTS);
    resident_remove_entry(table, LIB_ENTRY_RECORD_INPUTS);
    resident_remove_entry(table, LIB_ENTRY_PADDING);
    func_003EF860();
}

#pragma pop

#define LIB_SYSTEM_DATA_SHUFFLES 100
#define LIB_RESOURCE_RECORD_COUNT 8

extern "C" void func_0040B760(void);

extern "C" void func_004588E0(LibSystemSettings* settings);

// TODO: Like the saved-data functions before it, this only matches at optimization level 0.
#pragma push
#pragma optimization_level 0

/**
 * @brief Allocate the system settings, the two record arrays and func_0040B760's data in a random order, after a
 *        random-sized padding block, register them in the resident entry table and initialize them.
 *
 * Entry 8 is allocated and cleared only when it is missing.
 */
void lib_allocate_system_data(void)
{
    s32 order[4];
    s32 i;
    u8* entry8;
    ResidentEntryTable* table;
    s32 j;
    LibSystemSettings* settings;
    LibResourceRecordC4* outputs;
    LibResourceRecord114* inputs;

    for (i = 0; i < 4; i++)
    {
        order[i] = i;
    }

    for (s32 k = 0; k < LIB_SYSTEM_DATA_SHUFFLES; k++)
    {
        s32 first = resident_random_below(4);
        s32 second = resident_random_below(4);
        s32 swap = order[first];
        order[first] = order[second];
        order[second] = swap;
    }

    entry8 = 0;
    table = resident_get_entry_table(resident_get_system());
    entry8 = reinterpret_cast<u8*>(resident_find_entry(table, LIB_ENTRY_08));

    if (entry8 == 0)
    {
        entry8 = reinterpret_cast<u8*>(new (0) u64);
        memset_guess(entry8, 0, sizeof(u64));
        resident_store_entry(table, entry8, LIB_ENTRY_08);
    }

    u8* padding = new (0) u8[resident_random_below(16) * sizeof(u32) + 16];
    resident_store_entry(table, padding, LIB_ENTRY_PADDING);

    for (j = 0; j < 4; j++)
    {
        switch (order[j])
        {
        case 0:
            settings = new (0) LibSystemSettings;
            memset_guess(settings, 0, sizeof(LibSystemSettings));
            break;
        case 1:
            outputs = new (0) LibResourceRecordC4[LIB_RESOURCE_RECORD_COUNT];
            memset_guess(outputs, 0, sizeof(LibResourceRecordC4));
            break;
        case 2:
            inputs = new (0) LibResourceRecord114[LIB_RESOURCE_RECORD_COUNT];
            memset_guess(inputs, 0, sizeof(LibResourceRecord114));
            break;
        case 3:
            func_0040B760();
            break;
        }
    }

    resident_store_entry(table, settings, LIB_ENTRY_SYSTEM_SETTINGS);
    resident_store_entry(table, outputs, LIB_ENTRY_RECORD_OUTPUTS);
    resident_store_entry(table, inputs, LIB_ENTRY_RECORD_INPUTS);
    func_00458700(&outputs[0], &inputs[0], 1);
    func_00458700(&outputs[1], &inputs[1], 0);
    func_00458700(&outputs[2], &inputs[2], 0);
    func_00458700(&outputs[3], &inputs[3], 0);
    func_00458700(&outputs[4], &inputs[4], 0);
    func_00458700(&outputs[5], &inputs[5], 0);
    func_00458700(&outputs[6], &inputs[6], 0);
    func_00458700(&outputs[7], &inputs[7], 0);
    func_004588E0(settings);
}

#pragma pop

/**
 * @brief Report the list kind.
 * @return Nine.
 */
s32 LibClass174D70::get_default_list_kind()
{
    return 9;
}

/** @brief Copy the first display manager's camera transform (flag 0x1), fog (0x2) and view (0x4) to the others. */
void LibClass174D70::update()
{
    LibCamera* source = static_cast<LibCamera*>(managers[0]->current_display);

    if (source)
    {
        for (s32 i = 0; i < count; i++)
        {
            LibCamera* camera = static_cast<LibCamera*>(managers[i + 1]->current_display);

            if (camera)
            {
                if (flags & 0x1)
                {
                    camera->set_translation_vector(&source->translation);
                    camera->set_orientation(&source->orientation);
                    camera->set_scale_vector(&source->scale);
                }

                if (flags & 0x2)
                {
                    float offset;
                    float reciprocal_scale;

                    camera->fog_color = source->fog_color;
                    source->get_fog_coefficients(&offset, &reciprocal_scale);
                    camera->set_fog_coefficients(offset, reciprocal_scale);
                    camera->set_near_fog_fraction(source->near_fog_fraction);
                    camera->set_far_fog_fraction(source->far_fog_fraction);
                    camera->fog_enabled = source->fog_enabled;
                }

                if (flags & 0x4)
                {
                    camera->horizontal_fov = source->horizontal_fov;
                    camera->pixel_aspect = source->pixel_aspect;
                    camera->width_scale = source->width_scale;
                }
            }
        }
    }
}
