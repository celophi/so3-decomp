#include "overlays/lib/dma_callbacks_inlines.h"
#include "overlays/lib/ripple_vu0.h"
#include "overlays/lib/env_map_vu0.h"
#include "overlays/lib/link_vu0.h"
#include "overlays/lib/uv_scroll_vu0.h"
#include "overlays/lib/color_tint_vu0.h"
#include "include_asm.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/disc_effects.h"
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

/** Partial indexed-resource fields at CC and D0. */
typedef struct LibIndexedResourceState
{
    u8 pad00[0xCC];
    s32 current;
    s32 selected;
} LibIndexedResourceState;

extern "C" s32 func_00467800(ItemCreationClass175110* object, s32 resource, void* source, const LibImageFormat* format, u32 first, u8 second, float x,
                             float y);
extern "C" ResidentDmaQueue* D_001B6604;

extern "C" void func_00454E90(LibDrawBuffer* buffer);

extern "C" void func_004D5A50(LibDrawBuffer* buffer, u32* commands);

#pragma inline_depth(7)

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
