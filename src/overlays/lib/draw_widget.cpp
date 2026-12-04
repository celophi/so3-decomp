#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "vu0.h"
#include "overlays/lib/shape_vu0.h"
#include "main/resident_data.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/vector_inlines.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/character_names.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/model_packet.h"
#include "overlays/lib/grid_bounds_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/lib/message_window.h"
#include "overlays/lib/item_allocation.h"
#include "sdk/main/libm_guess_0013F3E0.h"

/** @brief Destroy the panel. */
inline LibClass1722E0::~LibClass1722E0()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass1746A0::~ItemCreationClass1746A0()
{
}

/** @brief Destroy the widget. */
inline LibClass175170::~LibClass175170()
{
}

void LibWidget::draw()
{
}

/**
 * @brief Draw laid-out records: runs and numbers by their own routines, glyphs by the glyph routine, other
 *        control records not at all.
 * @param records Records to draw.
 * @param count Number of records.
 */
void LibDrawWidget::draw_records(LibDrawRecord* records, s32 count)
{
    func_00463500(records, count);

    for (s32 i = 0; i < count; i++, records++)
    {
        if (records->code == LIB_DRAW_RECORD_RUN)
        {
            func_00462FC0(records);
        }
        else if (records->code == LIB_DRAW_RECORD_NUMBER)
        {
            func_00462C70(records);
        }
        else if (!(records->code & LIB_DRAW_RECORD_CONTROL))
        {
            func_004624E0(records);
        }
    }

    func_004623F0();
}

/** @brief Close the drawing packet: a texture flush when unkdc is set, REF tags for the two blocks in use, then END. */
void LibDrawWidget::func_004623F0()
{
    u64* packet = packet_cursor;

    if (unkdc > 0)
    {
        packet[0] = DMA_TAG(2, DMA_TAG_ID_CNT, 0);
        packet[2] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 1;
        packet[3] = GIF_REGISTER_AD;
        packet[4] = 0;
        packet[5] = GS_REGISTER_TEXFLUSH;
        packet += 6;
    }

    if (unke0 > 0)
    {
        packet[0] = DMA_TAG((u32)(unk60 - unk5c) >> 4, DMA_TAG_ID_REF, (u32)unk5c & 0x0FFFFFFF);
        packet += 2;
    }

    if (unke4 > 0)
    {
        packet[0] = DMA_TAG((u32)(unk68 - unk64) >> 4, DMA_TAG_ID_REF, (u32)unk64 & 0x0FFFFFFF);
        packet += 2;
    }

    packet_tag = packet;
    packet[0] = DMA_TAG(0, DMA_TAG_ID_END, 0);
    packet_cursor = packet + 2;
}

/**
 * @brief Pack a UV value.
 * @param u Horizontal texel position, in sixteenths.
 * @param v Vertical texel position, in sixteenths.
 * @return UV register value.
 */
static inline u32 lib_glyph_uv(s32 u, s32 v)
{
    return (s64)u | (s64)v << 16;
}

/**
 * @brief Pack an XYZ2 value.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param z Depth.
 * @return XYZ2 register value.
 */
static inline u64 lib_glyph_xyz(s32 x, s32 y, s32 z)
{
    return (s64)z << 32 | ((s64)x | (s64)y << 16);
}

/**
 * @brief Draw a glyph record: copy the glyph into the next upload cell when it isn't resident, draw a seven-sprite
 *        outline when unkf8 is set, then the shadow and the glyph; flush the texture cache once the upload cells run
 *        out.
 * @param record Record to draw; unk10 is its resource slot.
 */
void LibDrawWidget::func_004624E0(LibDrawRecord* record)
{
    u16 glyph = record->glyph;
    FieldRuntime* runtime = g_field_runtime;
    LibContainer* owner = container;
    LibManagedResourceSlot* slot = static_cast<LibManagedResourceSlot*>(record->unk10);
    float scale_x = runtime->screen_scale_x;
    float offset_x = runtime->screen_offset_x;
    float scale_y = runtime->screen_scale_y;
    float offset_y = runtime->screen_offset_y;
    float x = owner->translation.x + unk18.unk00 - unk78;
    float y = owner->translation.y + unk18.unk04 - unk7c;
    // TODO: Declared before they're assigned, top before right, for the target's register order; a guessed shape.
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
    left = (s32)(offset_x + scale_x * (x + record->left));
    right = (s32)(offset_x + scale_x * (x + record->right));
    top = (s32)(offset_y + scale_y * (y + record->top));
    bottom = (s32)(offset_y + scale_y * (y + record->bottom));
    u32 uv_top;
    u32 uv_bottom;
    bool uploaded;

    if (glyph >= slot->loaded)
    {
        s32 row = runtime->resource_area_end;
        u64* packet = packet_cursor;
        packet[0] = DMA_TAG(6, DMA_TAG_ID_CNT, 0);
        packet[2] = GIF_TAG_NREG(1) | 4;
        packet[3] = GIF_REGISTER_AD;
        packet[4] = (u64)0x24100000 << 32;
        packet[5] = GS_REGISTER_BITBLTBUF;
        packet[6] = (u64)unkd8 << 32 | (u64)row << 48;
        packet[7] = GS_REGISTER_TRXPOS;
        packet[8] = slot->unk28 | (u64)slot->unk2c << 32;
        packet[9] = GS_REGISTER_TRXREG;
        packet[10] = 0;
        packet[11] = GS_REGISTER_TRXDIR;
        packet[12] = (s64)(slot->unk1c / 16) | GIF_TAG_FLG_IMAGE | GIF_TAG_EOP;
        packet[13] = 0;
        packet[14] = DMA_TAG(slot->unk1c / 16, DMA_TAG_ID_REF, slot->sections[3] + slot->unk20 * (record->glyph - slot->loaded));
        packet_cursor = packet + 16;
        uv_top = lib_glyph_uv(unkd8 * 16 + 8, row * 16 + 8);
        uv_bottom = lib_glyph_uv((unkd8 + record->unk14.width) * 16 - 8, (row + slot->unk24) * 16 - 8);
        uploaded = true;
    }
    else
    {
        s32 columns = slot->unit_count;
        uploaded = false;
        s32 u = slot->unk28 * (glyph % columns);
        s32 v = slot->start + slot->unk2c * (glyph / columns);
        uv_top = lib_glyph_uv(u * 16 + 8, v * 16 + 8);
        uv_bottom = lib_glyph_uv((u + record->unk14.width) * 16 - 8, (v + slot->unk24) * 16 - 8);
    }

    // TODO: These are declared ahead of their values for the target's register order; a guessed shape.
    u32 alpha_bits;
    s32 color = record->color;
    alpha_bits = (s32)(draw_alpha * lib_widget_container_alpha(container) / 128.0f) << 24;
    s32 shadow_depth;
    s32 offset;
    u64* packet;
    u32 shadow;

    if (color == 0 || !unkf9)
    {
        shadow = 0;
    }
    else
    {
        shadow = alpha_bits | draw_color;
    }

    u32 fill = color | alpha_bits;
    offset = g_field_runtime->unk544;
    packet = reinterpret_cast<u64*>(unk60);
    s32 depth = container->unka4;
    shadow_depth = depth + 4;
    s32 glyph_depth = depth + 5;

    if (unkf8)
    {
        packet[0] = GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST | 1;
        packet[1] = 0xF1;
        packet[2] = shadow;
        packet[3] = 0;
        packet[4] = GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST | 7;
        packet[5] = 0x5353;
        packet[6] = uv_top;
        packet[7] = lib_glyph_xyz(left - offset, top - offset, shadow_depth);
        packet[8] = uv_bottom;
        packet[9] = lib_glyph_xyz(right - offset, bottom - offset, shadow_depth);
        packet[10] = uv_top;
        packet[11] = lib_glyph_xyz(left, top - offset, shadow_depth);
        packet[12] = uv_bottom;
        packet[13] = lib_glyph_xyz(right, bottom - offset, shadow_depth);
        packet[14] = uv_top;
        packet[15] = lib_glyph_xyz(left + offset, top - offset, shadow_depth);
        packet[16] = uv_bottom;
        packet[17] = lib_glyph_xyz(right + offset, bottom - offset, shadow_depth);
        packet[18] = uv_top;
        packet[19] = lib_glyph_xyz(left - offset, top, shadow_depth);
        packet[20] = uv_bottom;
        packet[21] = lib_glyph_xyz(right - offset, bottom, shadow_depth);
        packet[22] = uv_top;
        packet[23] = lib_glyph_xyz(left + offset, top, shadow_depth);
        packet[24] = uv_bottom;
        packet[25] = lib_glyph_xyz(right + offset, bottom, shadow_depth);
        packet[26] = uv_top;
        packet[27] = lib_glyph_xyz(left - offset, top + offset, shadow_depth);
        packet[28] = uv_bottom;
        packet[29] = lib_glyph_xyz(right - offset, bottom + offset, shadow_depth);
        packet[30] = uv_top;
        packet[31] = lib_glyph_xyz(left, top + offset, shadow_depth);
        packet[32] = uv_bottom;
        packet[33] = lib_glyph_xyz(right, bottom + offset, shadow_depth);
        packet += 34;
    }

    packet[0] = GIF_TAG_NREG(10) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
    packet[1] = 0x0000005353153531;
    packet[2] = shadow;
    packet[3] = uv_top;
    packet[4] = lib_glyph_xyz(left + offset, top + offset, shadow_depth);
    packet[5] = uv_bottom;
    packet[6] = lib_glyph_xyz(right + offset, bottom + offset, shadow_depth);
    packet[7] = fill;
    packet[8] = uv_top;
    packet[9] = lib_glyph_xyz(left, top, glyph_depth);
    packet[10] = uv_bottom;
    packet[11] = lib_glyph_xyz(right, bottom, glyph_depth);
    unk60 = reinterpret_cast<u8*>(packet + 12);
    unke0++;

    if (uploaded)
    {
        if (++unkdc < g_field_runtime->unk550)
        {
            unkd8 += 32;
        }
        else
        {
            u64* cursor = packet_cursor;
            cursor[0] = DMA_TAG(2, DMA_TAG_ID_CNT, 0);
            cursor[2] = GIF_TAG_NREG(1) | GIF_TAG_EOP | 1;
            cursor[3] = GIF_REGISTER_AD;
            cursor[4] = 0;
            cursor[5] = GS_REGISTER_TEXFLUSH;
            cursor[6] = DMA_TAG((u32)(unk60 - unk5c) >> 4, DMA_TAG_ID_REF, (u32)unk5c & 0x0FFFFFFF);
            packet_cursor = cursor + 8;
            unke0 = 0;
            unkdc = 0;
            unkd8 = 0;
            unk5c = unk60;
        }
    }
}

/**
 * @brief Get a container's transform.
 * @param container Container.
 * @return The container's transform.
 */
static inline const LibCallbackTransform& lib_container_transform(const LibContainer* container)
{
    return *container;
}

/**
 * @brief Draw a number record: a shadow sprite 2 px down and right, then the glyph, for each digit.
 * @param record Record to draw; unk10 holds its digits, one-based.
 */
void LibDrawWidget::func_00462C70(LibDrawRecord* record)
{
    const LibVector4& position = lib_container_transform(container).translation;
    FieldRuntime* runtime = g_field_runtime;
    // TODO: x is declared ahead of its value for the target's register order; a guessed shape.
    float x;
    float left = record->left;
    float scale_x = runtime->screen_scale_x;
    float world_x = position.x + unk18.unk00 - unk78;
    x = runtime->screen_offset_x + scale_x * (world_x + left);
    float step = (record->right - left) / (9.0f * (u32)record->glyph);
    float world_y = position.y + unk18.unk04 - unk7c;
    float top = world_y + record->top;
    float alpha = (draw_alpha * lib_widget_container_alpha(container)) / 128.0f;
    u32 color = record->color;
    float width = 12.0f * step * scale_x;
    float advance = 9.0f * step * scale_x;
    float scale_y = runtime->screen_scale_y;
    float offset_y = runtime->screen_offset_y;
    s32 top_y = (s32)(offset_y + scale_y * top);
    s32 bottom = (s32)(offset_y + scale_y * (12.0f * record->unk14.scale + top));
    u32 alpha_bits = (s32)alpha << 24;
    u32 shadow = (color == 0 || !unkf9) ? 0 : alpha_bits | draw_color;

    u32 count = record->glyph;
    s32 depth = lib_container_transform(container).unka4;
    u32 fill = color | alpha_bits;
    s32 shadow_depth = depth + 4;
    s32 glyph_depth = depth + 5;
    u64* packet = reinterpret_cast<u64*>(unk68);
    packet[0] = (u64)(count & 0xFFFF) | (GIF_TAG_NREG(10) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP);
    packet[1] = 0x0000005353153531;
    u8* digits = static_cast<u8*>(record->unk10);
    packet += 2;

    for (s32 i = 0; i < record->glyph; i++)
    {
        s32 glyph = (*digits++ - 1) * 192;
        s32 left_x = (s32)x;
        s32 right = (s32)(x + width);
        u32 uv_top = lib_glyph_uv(glyph + 8, 0xF48);
        u32 uv_bottom = lib_glyph_uv(glyph + 0xB8, 0xFF8);
        packet[0] = shadow;
        packet[1] = uv_top;
        packet[2] = lib_glyph_xyz(left_x + 32, top_y + 32, shadow_depth);
        packet[3] = uv_bottom;
        packet[4] = lib_glyph_xyz(right + 32, bottom + 32, shadow_depth);
        packet[5] = fill;
        packet[6] = uv_top;
        packet[7] = lib_glyph_xyz(left_x, top_y, glyph_depth);
        packet[8] = uv_bottom;
        packet[9] = lib_glyph_xyz(right, bottom, glyph_depth);
        x += advance;
        packet += 10;
    }

    unk68 = reinterpret_cast<u8*>(packet);
    unke4++;
}

/**
 * @brief Draw an icon record: each icon from the 21-column icon sheet, spread over the record's width, over a shadow
 *        2 pixels down and to the right; while the text is still appearing, only the share of icons it has reached.
 * @param record Record to draw; unk10 holds the icons, one-based.
 */
void LibDrawWidget::func_00462FC0(LibDrawRecord* record)
{
    s32 count;

    if (unk74 >= reinterpret_cast<u8*>(record->unk14.end))
    {
        count = record->glyph;
    }
    else
    {
        u32 first = reinterpret_cast<u32>(record + 1);
        count = (float)record->glyph * ((float)(reinterpret_cast<u32>(unk74) - first) / (float)(reinterpret_cast<u32>(record->unk14.end) - first));
    }

    if (count > 0)
    {
        s32 glyphs = record->glyph;
        float pad;
        // TODO: size, top and bottom are declared before their values for the target's register order; a guessed shape.
        float size;
        float top;
        float gap;
        float span = record->right - record->left;
        float width = (float)(glyphs * 12);

        if (width < span)
        {
            if (glyphs == 1)
            {
                pad = (span - 12.0f) / 2.0f;
                gap = 0.0f;
            }
            else
            {
                gap = (span - width) / (float)(glyphs + 1);

                if (gap <= 12.0f)
                {
                    pad = gap;
                }
                else
                {
                    pad = (span - (width + 12.0f * (float)(glyphs - 1))) / 2.0f;
                    gap = 12.0f;
                }
            }
        }
        else
        {
            pad = 0.0f;
            gap = 0.0f;
        }

        LibContainer* owner = container;
        FieldRuntime* runtime = g_field_runtime;
        float alpha = (draw_alpha * lib_widget_container_alpha(owner)) / 128.0f;
        float scale_x = runtime->screen_scale_x;
        float world_x = owner->translation.x + unk18.unk00 - unk78;
        float x = runtime->screen_offset_x + scale_x * (pad + (world_x + record->left));
        float step = (12.0f + gap) * scale_x;
        float scale_y = runtime->screen_scale_y;
        float world_y = owner->translation.y + unk18.unk04 - unk7c;
        top = world_y + record->top;
        float offset_y = runtime->screen_offset_y;
        s32 top_y = (s32)(offset_y + scale_y * (top - 12.0f));
        s32 bottom;
        u32 color = record->color;
        bottom = (s32)(offset_y + scale_y * top);
        size = 12.0f * scale_x;
        u32 alpha_bits = (s32)alpha << 24;
        LibCallbackTransform& transform = *owner;
        bool no_shadow = color == 0 || !unkf9;
        u32 shadow;

        if (no_shadow)
        {
            shadow = 0;
        }
        else
        {
            shadow = alpha_bits | draw_color;
        }

        color |= alpha_bits;
        s32 depth = transform.unka4;
        s32 shadow_depth = depth + 4;
        s32 glyph_depth = depth + 5;
        u64* packet = reinterpret_cast<u64*>(unk68);
        packet[0] = (s64)count | (GIF_TAG_NREG(10) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP);
        packet[1] = 0x0000005353153531;
        u8* icons = static_cast<u8*>(record->unk10);
        packet += 2;

        for (s32 i = 0; i < count; i++)
        {
            s32 icon = *icons++ - 1;
            s32 u = (icon % 21) * 192;
            s32 v = (icon / 21) * 192;
            s32 left_x = (s32)x;
            s32 right = (s32)(x + size);
            x += step;
            u32 uv_top = lib_glyph_uv(u + 8, v + 8);
            u32 uv_bottom = lib_glyph_uv(u + 0xB8, v + 0xB8);
            packet[0] = shadow;
            packet[1] = uv_top;
            packet[2] = lib_glyph_xyz(left_x + 32, top_y + 32, shadow_depth);
            packet[3] = uv_bottom;
            packet[4] = lib_glyph_xyz(right + 32, bottom + 32, shadow_depth);
            packet[5] = color;
            packet[6] = uv_top;
            packet[7] = lib_glyph_xyz(left_x, top_y, glyph_depth);
            packet[8] = uv_bottom;
            packet[9] = lib_glyph_xyz(right, bottom, glyph_depth);
            packet += 10;
        }

        unk68 = reinterpret_cast<u8*>(packet);
        unke4++;
    }
}

/**
 * @brief Start the drawing packet: reset the block counts, open the main packet with its fixed GS setup, and open
 *        the second block with the same setup when there's one.
 * @param records Records to draw; unused.
 * @param count Number of records; unused.
 */
void LibDrawWidget::func_00463500(LibDrawRecord* records, s32 count)
{
    unke4 = 0;
    unke0 = 0;
    unkdc = 0;
    unkd8 = 0;
    packet = (u64*)dma_address;
    packet_cursor = (u64*)dma_address;

    u64* cursor = packet_cursor;
    cursor[0] = DMA_TAG(3, DMA_TAG_ID_CNT, 0);
    cursor[2] = GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
    cursor[3] = 0xF077;
    cursor[4] = 0x8007FF8001300000ULL;
    cursor[5] = 0x0007FF86AA440000ULL;
    cursor[6] = 0x356;
    cursor[7] = 0;
    packet_cursor = cursor + 8;
    unk5c = (u8*)dma_address + unk48;
    unk60 = unk5c;

    if (unkac > 0)
    {
        unk64 = unk5c + unk4c;
        unk68 = unk64;

        u64* block = (u64*)unk68;
        block[0] = GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
        block[1] = 0xF077;
        block[2] = 0x8007FF8001300000ULL;
        block[3] = 0x0007FF8622C10000ULL;
        block[4] = 0x356;
        block[5] = 0;
        unk68 = (u8*)(block + 6);
    }
}

#define LIB_ALIGN_CENTER 1

/**
 * @brief Shift laid-out records to the vertical alignment and finish the extent.
 * @param records Records to shift.
 * @param count Number of records.
 */
void LibDrawWidget::align_records_vertically(LibDrawRecord* records, s32 count)
{
    if (vertical_align != 0)
    {
        float offset = unk18.unk0c - (pen_y - unk8c);

        if (vertical_align == LIB_ALIGN_CENTER)
        {
            offset /= 2.0f;
        }

        for (s32 i = 0; i < count; i++)
        {
            records->top += offset;
            records->bottom += offset;
            records++;
        }

        extent.unk04 = offset;
    }

    extent.height = pen_y - unk8c;
    extent.width = extent.width - extent.unk00;
}

/**
 * @brief Shift laid-out records to the horizontal alignment, drop them to the line's bottom, and move the pen to the
 *        next line.
 * @param records Records to shift.
 * @param count Number of records.
 */
void LibDrawWidget::func_004637A0(LibDrawRecord* records, s32 count)
{
    if (horizontal_align != 0)
    {
        float shift = unk18.unk08 - (pen_x - unk88 - unk90);

        if (horizontal_align == 1)
        {
            shift /= 2.0f;
        }

        LibDrawRecord* record = records;

        for (s32 i = 0; i < count; i++, record++)
        {
            record->left += shift;
            record->right += shift;
        }
    }

    if (min_height != max_height)
    {
        float bottom = pen_y + max_height;

        LibDrawRecord* record = records;

        for (s32 i = 0; i < count; i++, record++)
        {
            record->top = bottom - (record->bottom - record->top);
            record->bottom = bottom;
        }
    }

    if (run_head != 0)
    {
        LibDrawRecord* record = records;

        for (s32 i = 0; i < count; i++, record++)
        {
            record->top += 12.0f;
            record->bottom += 12.0f;
        }

        max_height += 12.0f;
    }

    float left = records->left;

    if (left < extent.unk00)
    {
        extent.unk00 = left;
    }

    float right = left + (pen_x - unk88 - unk90);

    if (!(right <= extent.width))
    {
        extent.width = right;
    }

    pen_y += max_height + unk8c;
}

/** "%d". */
extern const char D_00505CF8[];

extern "C" s32 func_00463C90(LibDrawWidget* widget, u16* codes, s32 id, u8 variant);

/**
 * @brief Lay out the text for a 16-bit ID glyph by glyph.
 * @param widget Widget to lay out into.
 * @param id ID passed to the code lookup.
 * @param variant Second lookup argument.
 */
extern "C" void func_00463C00(LibDrawWidget* widget, s32 id, u8 variant)
{
    u16 codes[0x80];
    s32 count = func_00463C90(widget, codes, id, variant);

    if (count > 0)
    {
        u16* code = codes;

        for (s32 i = 0; i < count; i++)
        {
            widget->add_glyph(*code++);
        }
    }
}

/**
 * @brief Check a one-based text ID against the size of its bank.
 * @param id One-based text ID.
 * @param limit One past the last ID.
 * @return True when the ID is in the bank.
 */
static inline bool text_id_valid(u16 id, s32 limit)
{
    bool valid = false;

    if (id > 0 && id < limit)
    {
        valid = true;
    }

    return valid;
}

/**
 * @brief Check for the zero byte that ends a bank text.
 * @param text Position in the text.
 * @return True at the end of the text.
 */
static inline bool text_at_end(const u8* text)
{
    return *text == 0;
}

/**
 * @brief Convert the second text bank's text for an ID to glyph codes, with the item's count box appended on request.
 * @param widget Widget whose resource slot must be the bank's.
 * @param codes Receives the codes and a terminating zero.
 * @param id One-based text ID, below 0x2C0.
 * @param variant Whether to append the count box when func_0040B2F0 gives a count for the ID.
 * @return Number of codes written before the terminator, or zero.
 */
extern "C" s32 func_00463C90(LibDrawWidget* widget, u16* codes, s32 id, u8 variant)
{
    s32 count = 0;
    u16 index = id;

    if (text_id_valid(index, 0x2C0))
    {
        FieldRuntime* runtime = g_field_runtime;
        LibManagedResourceSlot* slot = widget->resource_slot;
        // TODO: The game copies the runtime for the lookup here, as if through a 64-bit integer; this cast is my guess.
        FieldRuntime* owner = reinterpret_cast<FieldRuntime*>(static_cast<s64>(reinterpret_cast<s32>(runtime)));

        if (slot == &runtime->resource_slots[runtime->text_banks[1].resource_slot])
        {
            u8* text = static_cast<u8*>(func_00465340(owner, slot->identifier, index + runtime->text_banks[1].base_key - 1));

            while (!text_at_end(text))
            {
                u16 code = *text++;

                if (code & 0x80)
                {
                    code = (code & 0x7F) | (*text++ << 7);
                }

                *codes++ = code;
                count++;
            }

            if (variant)
            {
                s32 items = func_0040B2F0(id);

                if (items > 0)
                {
                    codes[0] = 0xE8;
                    codes[1] = 0x107;
                    codes[2] = items + 1;
                    codes[3] = 0xF4;
                    codes += 4;
                    count += 4;
                }
            }

            *codes = 0;
        }
    }

    return count;
}

/**
 * @brief Lay out the text for a 16-bit ID glyph by glyph.
 * @param widget Widget to lay out into.
 * @param id ID passed to the code lookup.
 * @param variant Second lookup argument.
 */
extern "C" void func_00463DD0(LibDrawWidget* widget, u16 id, s32 variant)
{
    u16 codes[0x80];
    s32 count = func_00463E60(widget, codes, id, variant);

    if (count > 0)
    {
        u16* code = codes;

        for (s32 i = 0; i < count; i++)
        {
            widget->add_glyph(*code++);
        }
    }
}

/**
 * @brief Convert the first text bank's text for an ID to glyph codes, with a number appended when one is given.
 * @param widget Widget whose resource slot must be the bank's.
 * @param codes Receives the codes and a terminating zero.
 * @param id One-based text ID, below 0x2EF.
 * @param variant Number to append after a separator, or zero for none.
 * @return Number of codes written before the terminator, or zero.
 */
extern "C" s32 func_00463E60(LibDrawWidget* widget, u16* codes, u16 id, s32 variant)
{
    s32 count = 0;

    if (text_id_valid(id, 0x2EF))
    {
        FieldRuntime* runtime = g_field_runtime;
        LibManagedResourceSlot* slot = widget->resource_slot;
        // TODO: The game copies the runtime for the lookup here, as if through a 64-bit integer; this cast is my guess.
        FieldRuntime* owner = reinterpret_cast<FieldRuntime*>(static_cast<s64>(reinterpret_cast<s32>(runtime)));

        if (slot == &runtime->resource_slots[runtime->text_banks[0].resource_slot])
        {
            u8* text = static_cast<u8*>(func_00465340(owner, slot->identifier, id - 1 + runtime->text_banks[0].base_key));

            while (!text_at_end(text))
            {
                u16 code = *text++;

                if (code & 0x80)
                {
                    code = (code & 0x7F) | (*text++ << 7);
                }

                *codes++ = code;
                count++;
            }

            if ((u8)variant > 0)
            {
                char number[16];
                codes[0] = 0xB;
                codes[1] = 0x1F;
                count += 2;
                codes += 2;
                sprintf_guess(number, D_00505CF8, (u8)variant);

                for (char* cursor = number; *cursor; cursor++)
                {
                    u16 character = *cursor;
                    *codes++ = character - 0x2F;
                    count++;
                }
            }

            *codes = 0;
        }
    }

    return count;
}

/**
 * @brief Lay out text glyph by glyph.
 * @param text Text to lay out.
 */
void LibDrawWidget::add_text(const char* text)
{
    u16 codes[0x80];
    s32 count = func_00464040(this, codes, text);

    if (count > 0)
    {
        u16* code = codes;

        for (s32 i = 0; i < count; i++)
        {
            add_glyph(*code++);
        }
    }
}

/** Glyph code for a character the converter has no range for. */
struct LibCharacterGlyph
{
    u8 character;
    u16 code;
};

/** Glyph codes for the punctuation in ASCII text, ending with a zero character. */
extern "C" const LibCharacterGlyph D_004ED230[];

/**
 * @brief Convert ASCII and half-width katakana text to glyph codes. A '~' switches between hiragana and katakana;
 *        a following dakuten or handakuten mark is merged into the kana.
 * @param widget Widget the codes are for; unused.
 * @param codes Receives the glyph codes, ending with zero.
 * @param text Text to convert.
 * @return Number of glyphs written.
 */
extern "C" s32 func_00464040(LibDrawWidget* widget, u16* codes, const char* text)
{
    s32 count = 0;

    if (text != 0)
    {
        u8 hiragana = 0;

        while (1)
        {
            u8 character = *text++;
            u16 code;

            // TODO: Comparing with 0L (long is 64 bits here) is the only way I've found to get the sign extension before
            // this test. My guess is the original compared the character with NULL.
            if (character == 0L)
            {
                *codes = 0;
                break;
            }

            if (character == '~')
            {
                hiragana ^= 1;
                continue;
            }

            code = 0xF1;

            if (character >= '0' && character <= '9')
            {
                code = character - 0x2F;
            }
            else if (character >= 'A' && character <= 'Z')
            {
                code = character - 0x33;
            }
            else if (character >= 'a' && character <= 'z')
            {
                code = character - 0x39;
            }
            else if (character == 0xB0)
            {
                code = 0x9D;
            }
            else if (character >= 0xA6 && character < 0xDE)
            {
                if (hiragana)
                {
                    if (character < 0xB0)
                    {
                        code = character - 0x64;
                    }
                    else if (static_cast<u8>(*text) == 0xDE)
                    {
                        text++;

                        if (character >= 0xB6 && character < 0xC5)
                        {
                            code = character - 0x3C;
                        }
                        else if (character >= 0xCA && character < 0xCF)
                        {
                            code = character - 0x41;
                        }
                    }
                    else if (static_cast<u8>(*text) == 0xDF)
                    {
                        text++;

                        if (character >= 0xCA && character < 0xCF)
                        {
                            code = character - 0x3C;
                        }
                    }
                    else
                    {
                        code = character - 0x64;
                    }
                }
                else
                {
                    if (character < 0xB0)
                    {
                        code = character - 0x13;
                    }
                    else if (static_cast<u8>(*text) == 0xDE)
                    {
                        text++;

                        if (character == 0xB3)
                        {
                            code = 0xCB;
                        }
                        else if (character >= 0xB6 && character < 0xC5)
                        {
                            code = character + 0x16;
                        }
                        else if (character >= 0xCA && character < 0xCF)
                        {
                            code = character + 0x11;
                        }
                    }
                    else if (static_cast<u8>(*text) == 0xDF)
                    {
                        text++;

                        if (character >= 0xCA && character < 0xCF)
                        {
                            code = character + 0x16;
                        }
                    }
                    else
                    {
                        code = character - 0x13;
                    }
                }
            }
            else
            {
                u8 key;

                for (const LibCharacterGlyph* entry = D_004ED230; (key = entry->character) != 0; entry++)
                {
                    if (key == character)
                    {
                        code = entry->code;
                        break;
                    }
                }
            }

            *codes++ = code;
            count++;
        }
    }

    return count;
}

/**
 * @brief Text code callback: the name of party slot `index`.
 * @param context Text layout context; unused.
 * @param index One-based character slot, 1 through 10.
 * @return Name, or null for an out-of-range slot or with no name provider.
 */
extern "C" char* func_004642E0(void* context, s32 index)
{
    if (index <= 0 || index > 10)
    {
        return 0;
    }

    if (g_field_runtime->character_names == 0)
    {
        return 0;
    }

    return g_field_runtime->character_names->get_character_name(index);
}

/**
 * @brief Lay out a number glyph by glyph.
 * @param value Number to lay out.
 */
void LibDrawWidget::add_number(s32 value)
{
    u16 codes[0x80];
    s32 count = format_number_codes(codes, value);
    u16* code = codes;

    for (s32 i = 0; i < count; i++)
    {
        add_glyph(*code++);
    }
}

#define LIB_NUMBER_CODE_OTHER 11

/**
 * @brief Format a number as character codes: one plus the digit for digits, 11 for anything else.
 * @param codes Receives the codes and a terminating zero.
 * @param value Number to format.
 * @return Number of codes written before the terminator.
 */
s32 LibDrawWidget::format_number_codes(u16* codes, s32 value)
{
    char text[32];
    s32 count = 0;

    sprintf_guess(text, D_00505CF8, value);

    for (char* cursor = text;; count++)
    {
        u16 character = *cursor++;
        u16 code;

        // TODO: Comparing with 0L (long is 64 bits here) is the only way I've found to get the sign extension before
        // this test. My guess is the original compared the character with NULL.
        if (character == 0L)
        {
            *codes = 0;
            break;
        }

        if (character >= '0' && character <= '9')
        {
            code = character - '0' + 1;
        }
        else
        {
            code = LIB_NUMBER_CODE_OTHER;
        }

        *codes++ = code;
    }

    return count;
}

#define LIB_NUMBER_DIGIT_WIDTH 9.0f

/**
 * @brief Lay out a number as one record.
 * @param value Value stored in the record.
 * @param digits Number of digits.
 */
void LibDrawWidget::add_number_record(void* value, s32 digits)
{
    float width = LIB_NUMBER_DIGIT_WIDTH * digits;

    next_record->code = LIB_DRAW_RECORD_NUMBER;
    next_record->left = pen_x - unk88 - unk90;
    next_record->right = next_record->left + width * draw_scale;
    next_record->top = pen_y;
    next_record->bottom = next_record->top + line_height;
    next_record->unk14.scale = draw_scale_y;
    next_record->color = tint;
    next_record->unk10 = value;
    next_record->glyph = digits;
    pen_x = next_record->right + unk88 + unk90;
    next_record++;
    record_count++;
}

/**
 * @brief Close the current run of records.
 * @param value Value stored in the run's head record.
 * @param count Value stored as the run's glyph index.
 */
void LibDrawWidget::end_run(void* value, s32 count)
{
    run_head->unk10 = value;
    run_head->glyph = count;
    run_head->right = pen_x - unk88;
    run_head->bottom = run_head->top + line_height;
    run_head->unk14.end = next_record;
}

/** @brief Start a run of records at the pen position. */
void LibDrawWidget::begin_run()
{
    run_head = next_record;
    run_head->code = LIB_DRAW_RECORD_RUN;
    run_head->color = tint;
    run_head->left = pen_x;
    run_head->top = pen_y;
    next_record++;
    record_count++;
}

#define LIB_SHARED_GLYPH_COUNT 300

/**
 * @brief Lay out one glyph and advance the pen.
 * @param code Character code.
 */
void LibDrawWidget::add_glyph(s32 code)
{
    LibManagedResourceSlot* slot;
    float spacing;
    float width;
    float height;

    next_record->glyph = code - 1;
    slot = resource_slot;
    spacing = unk88;

    if (slot->flag)
    {
        if (code <= LIB_SHARED_GLYPH_COUNT)
        {
            slot = g_field_runtime->resource_slots;

            if (code == 0xE8 || code == 0xE9)
            {
                code = 0xFFFF;
            }
        }
        else
        {
            next_record->glyph -= LIB_SHARED_GLYPH_COUNT;
        }

        if ((code >= 0x94 && code <= 0x9C) || (code >= 0x43 && code < 0x4D))
        {
            pen_x -= 1.0f;
            spacing -= 1.5f;
        }
        else if (code >= 0x93 && code < 0xEA && code != 0x9D)
        {
            spacing -= 1.0f;
        }
    }

    next_record->unk10 = slot;
    next_record->code = code;
    next_record->color = tint;
    next_record->unk14.width = slot->sections[2][next_record->glyph];
    width = next_record->unk14.width * draw_scale;
    next_record->left = pen_x;
    next_record->right = pen_x + width;
    pen_x += unk90 + (width + spacing * draw_scale);
    height = slot->unk24 * draw_scale_y;
    next_record->top = pen_y;
    next_record->bottom = pen_y + height;
    line_height = height;

    if (height < min_height)
    {
        min_height = height;
    }

    if (height > max_height)
    {
        max_height = height;
    }

    next_record++;
    record_count++;
}

#define LIB_LAYOUT_HEIGHT_MAX 9999.0f

/**
 * @brief Start laying out records at the left edge of a line.
 * @param records First record to fill.
 * @param y Vertical pen position; zero also resets the measured extent.
 */
void LibDrawWidget::begin_layout(LibDrawRecord* records, float y)
{
    min_height = LIB_LAYOUT_HEIGHT_MAX;
    max_height = 0.0f;
    line_height = 0.0f;
    pen_x = 0.0f;
    pen_y = y;
    run_head = 0;
    next_record = records;
    record_count = 0;

    if (y == 0.0f)
    {
        extent.unk00 = LIB_LAYOUT_HEIGHT_MAX;
        extent.height = 0.0f;
        extent.width = 0.0f;
        extent.unk04 = 0.0f;
    }
}

#define LIB_TEXT_PALETTE_SIZE 11

/** Text palette colours. */
extern u32 D_004ED200[LIB_TEXT_PALETTE_SIZE];

/**
 * @brief Look up one of the eleven text palette colours.
 * @param index Palette index; larger values select the last colour.
 * @return Packed colour.
 */
u32 LibDrawWidget::get_palette_color(u8 index)
{
    if (index > LIB_TEXT_PALETTE_SIZE - 1)
    {
        index = LIB_TEXT_PALETTE_SIZE - 1;
    }

    return D_004ED200[index];
}

#define LIB_DRAW_WIDGET_DEFAULT_EXTENT 1024.0f

/**
 * @brief Set the display rectangle; a zero width or height selects 1024.
 * @param x Left edge.
 * @param y Top edge.
 * @param width Width.
 * @param height Height.
 */
void LibDrawWidget::set_rectangle(float x, float y, float width, float height)
{
    if (width == 0.0f)
    {
        width = LIB_DRAW_WIDGET_DEFAULT_EXTENT;
    }

    if (height == 0.0f)
    {
        height = LIB_DRAW_WIDGET_DEFAULT_EXTENT;
    }

    unk18.unk00 = x;
    unk18.unk04 = y;
    unk18.unk08 = width;
    unk18.unk0c = height;
}

/** @brief Hand the drawing storage to the resident release queue. */
void LibDrawWidget::release_storage()
{
    if (allocation != 0)
    {
        resident_queue_allocation_release(g_resident_release_queues, allocation);
        allocation = 0;
    }
}

/**
 * @brief Size and allocate the drawing storage.
 * @param first First entry count.
 * @param capacity Second entry count.
 * @param second Third entry count.
 * @param third Fourth entry count.
 * @return One on success, or zero when nothing could be allocated.
 */
s32 LibDrawWidget::allocate_storage(s32 first, s32 capacity, s32 second, s32 third)
{
    s32 lines;

    unka4 = first;
    unka8 = capacity;
    unkac = second;
    unkb0 = third;

    if (capacity == 0)
    {
        lines = 0;
    }
    else
    {
        lines = (capacity - 1) / g_field_runtime->unk550 + 1;
    }

    unk48 = capacity * 128 + 160 + lines * 64;
    unk4c = (unkf8 ? 368 : 96) * (first + capacity);
    unk50 = second == 0 ? 0 : unkac * 16 + 48 + unkb0 * 80;
    allocation = new (0) u8[unk48 + unk4c + unk50 + 256];

    if (allocation == 0)
    {
        return 0;
    }

    u8* buffer = static_cast<u8*>(allocation) + DRAWING_STORAGE_PREFIX;
    aligned = reinterpret_cast<void*>((reinterpret_cast<u32>(buffer) + DRAWING_STORAGE_ALIGNMENT - 1) & ~(DRAWING_STORAGE_ALIGNMENT - 1u));
    dma_address = reinterpret_cast<u32>(aligned) | DRAWING_STORAGE_DMA_ADDRESS_TAG;
    FlushCache(0);
    return 1;
}

/** @brief Clear the storage and restore the default scale, colours and alignment. */
void LibDrawWidget::reset_drawing_state()
{
    allocation = 0;
    unk7c = 0;
    unk78 = 0;
    draw_scale_y = 1.0f;
    draw_scale = 1.0f;
    unk88 = 0.0f;
    unk8c = 2.0f;
    unk90 = 0.0f;
    tint = 0x808080;
    draw_color = 0x020202;
    horizontal_align = 0;
    vertical_align = 0;
}

#define LIB_DRAW_WIDGET_HEAP_ADDRESS_MIN 0x10000

/** @brief Free the drawing storage, then destroy the widget. */
LibDrawWidget::~LibDrawWidget()
{
    if (allocation != 0)
    {
        if (reinterpret_cast<u32>(allocation) >= LIB_DRAW_WIDGET_HEAP_ADDRESS_MIN)
        {
            delete[] static_cast<u8*>(allocation);
        }

        allocation = 0;
    }
}

/** @brief Initialize drawing storage, bounds, scale, colors, and display flags. */
LibDrawWidget::LibDrawWidget()
{
    extent.height = 0.0f;
    extent.width = 0.0f;
    extent.unk04 = 0.0f;
    extent.unk00 = 0.0f;
    unk38 = 10;
    unkf8 = 0;
    unkf9 = 1;
    unkfa = 0;
    allocation = 0;
    unk7c = 0;
    unk78 = 0;
    draw_scale_y = 1.0f;
    draw_scale = 1.0f;
    unk88 = 0.0f;
    unk8c = 2.0f;
    unk90 = 0;
    tint = 0x808080;
    draw_color = 0x020202;
    horizontal_align = 0;
    vertical_align = 0;
}

/** @brief Destroy the widget. */
LibObject174F20::~LibObject174F20()
{
}

/**
 * @brief Lay the numeric widget's number out off screen and measure it.
 * @param object Numeric widget to measure.
 * @return Extent of the laid-out number.
 */
LibTextExtent* func_00464C20(LibObject174F20* object)
{
    LibDrawRecord records[0x40];
    object->begin_layout(records, 0.0f);
    object->add_number(object->numeric_value);
    object->func_004637A0(records, object->record_count);
    object->align_records_vertically(records, object->record_count);
    return &object->extent;
}

/** @brief Lay the number out in the scratchpad and draw it, once; the largest s32 means no number. */
void LibObject174F20::draw()
{
    if (numeric_value == 0x7FFFFFFF)
    {
        unk3b = 0;
        return;
    }

    if (!unk3b)
    {
        lib_restore_texture_cache(static_cast<LibRenderer*>(g_renderer));
        LibDrawRecord* records = reinterpret_cast<LibDrawRecord*>(0x70000000);
        begin_layout(records, 0.0f);
        add_number(numeric_value);
        func_004637A0(records, record_count);
        align_records_vertically(records, record_count);
        draw_records(records, record_count);
        unk3b = 1;
    }
}

/** One opaque 0x50-byte resource slot in the runtime's sixteen-slot table. */
typedef struct LibNumericResourceSlot
{
    u8 bytes[0x50];
} LibNumericResourceSlot;

/** Partial runtime prefix containing the resource slot table. */
typedef struct LibNumericResourceOwner
{
    u8 pad00[0x14];
    LibNumericResourceSlot slots[16];
} LibNumericResourceOwner;

/** Partial numeric widget fields used during resource initialization. */
typedef struct LibNumericResourceState
{
    u8 pad00[0x39];
    u8 initialized;
    u8 pad3a[0x32];
    LibNumericResourceSlot* source;
    u8 pad70[0x2C];
    s32 mode;
    u8 pada0[0x58];
    u8 flag;
    u8 padf9[3];
    u32 value;
} LibNumericResourceState;

/**
 * @brief Initialize the numeric widget rectangle, resource slot, and displayed value.
 * @param object Numeric widget.
 * @param value Initial numeric value.
 * @param slot Runtime resource slot index.
 * @param flag Slot state flag.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @return One when initialization succeeds, otherwise zero.
 */
extern "C" s32 lib_numeric_widget_init_rectangle(LibObject174F20* object, u32 value, s32 slot, u8 flag, float x, float y, float width, float height)
{
    LibNumericResourceState* state = (LibNumericResourceState*)object;
    state->flag = flag;
    object->set_rectangle(x, y, width, height);
    state->source = &((LibNumericResourceOwner*)g_field_runtime)->slots[slot];

    if (!object->allocate_storage(0, 16, 0, 0))
    {
        return 0;
    }

    state->value = value;
    state->mode = 2;
    state->initialized = 1;
    return 1;
}
extern "C" void* func_00465340(FieldRuntime* runtime, u32 slot_index, s32 key);

/** @brief Release the widget storage and destroy its bases. */
inline ItemCreationClass175030::~ItemCreationClass175030()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass172600::~ItemCreationClass172600()
{
}

/** @brief Release the widget storage and destroy its base. */
inline ItemCreationClass172870::~ItemCreationClass172870()
{
}

// TODO: The cursor's destructor inlines LibCallbackTransform's (which text_0044ABE0 keeps out of line) but not
// LibClass172000's, so the base destructor is only inline in this unit and the inline depth is one here.
inline LibCallbackTransform::~LibCallbackTransform()
{
}
