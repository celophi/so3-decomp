#include "overlays/lib/dma_callbacks_inlines.h"
#include "overlays/lib/ripple_vu0.h"
#include "overlays/lib/env_map_vu0.h"
#include "overlays/lib/link_vu0.h"
#include "overlays/lib/uv_scroll_vu0.h"
#include "overlays/lib/color_tint_vu0.h"
#include "include_asm.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/frame_capture.h"
#include "overlays/lib/string_label.h"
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

class LibCameraContext;

/** Hardware address register of DMA channel 1 (VIF1). Proposed for ee.h next to D1_QWC. */
#define D1_MADR ((volatile u32*)0x10009010)

#pragma inline_depth(7)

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

// TODO: The resource widget's destructor inlines its base's, which other modules keep out of line, so the base
// destructor is only inline in this unit.
inline ItemCreationClass175110::~ItemCreationClass175110()
{
}
