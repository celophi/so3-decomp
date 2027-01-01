#include "overlays/3454-00/interface/word_popups.h"
#include "overlays/3454-00/outside_functions.h"

struct Battle23E7B0Drawer
{
    u8 unk00[0x90];
    ResidentPacket* unk90[2];
    u8 unk98[0x10];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    s8 unkbc[3];
    u8 unkbf;
    u8 unkc0[0x20];
    s64 unke0;
    s64 unke8;
    BattleWordPopup unkf0[18];
    u32 unk570;
};

/**
 * @brief Scale the three color channels and keep the alpha.
 * @param color Packed color.
 * @param factor Brightness factor.
 * @return Scaled color.
 */
static inline u32 scale_color_23E7B0(u32 color, float factor)
{
    u32 red = (float)(color & 0xFF) * factor;
    u32 green = (float)((color & 0xFF00) >> 8) * factor;
    u32 blue = (float)((color & 0xFF0000) >> 16) * factor;
    return (color & 0xFF000000) | (blue << 16 | (red | green << 8));
}

/**
 * @brief Scale the alpha of a packed color.
 * @param color Packed color.
 * @param factor Alpha factor.
 * @return Color with the scaled alpha.
 */
static inline u32 scale_alpha_23E7B0(u32 color, float factor)
{
    u32 level = (float)(color >> 24) * factor;
    return (color & 0xFFFFFF) | level << 24;
}

/**
 * @brief Find an image of the battle sheet.
 * @param index Image index.
 * @return Image record.
 */
static inline BattleImageRegion* get_image_23E7B0(BattleState* manager, s32 index)
{
    return &((BattleImageRegion*)manager->status->image_table->unk04)[index];
}

/**
 * @brief Draw the words above the actors. The chain bonus also gets its percentage.
 * @param self Word popups.
 */
void draw_word_popups(Battle23E7B0Drawer* self)
{
    self->unkbc[self->unkbf] = 0;
    ResidentPacket* buffer = self->unk90[self->unkbf];
    buffer->unk08 = (u8*)(((s32)buffer->unk00) + 0x40);
    buffer->unk0c = (u8*)(((s32)buffer->unk08));
    buffer->is_blended = 1;
    resident_packet_set_alpha_2((ResidentPacket*)buffer, *(s64*)0x4ED330);
    BattleStatus* status = g_battle->status;
    u16 texture_address = status->image_address;
    u16 palette_address = status->palette_address;
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)palette_address << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)texture_address | 0x626C20000ULL | (u64)palette_address << 37);
    vu0_load_matrix((void*)((s32)g_battle->app + 0x120));

    for (s32 i = 17; i >= 0; i--)
    {
        float width;
        float x;
        float height;
        float y;
        BattleWordPopup* entry = &self->unkf0[i];
        float alpha = self->unkb8 * self->unkf0[i].unk20;

        if (alpha <= 0.0f || entry->unk00 <= 0)
        {
            continue;
        }

        FieldVec4A screen;
        vu0_start_microprogram_vf5(&entry->unk30);
        vu0_wait_microprogram();
        vu0_read_vf6(&screen);
        screen.y += entry->unk1c + (entry->unk18 + entry->unk14);
        float offset_x = screen.x - 2048.0f;
        float offset_y = screen.y - 2048.0f;

        if (!(offset_x <= 288.0f && !(offset_x < -288.0f) && offset_y <= 228.0f && !(offset_y < -228.0f)) || screen.z < 0.0f)
        {
            continue;
        }

        s64* packet;

        if (entry->unk08 == 4)
        {
            packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 15);
        }
        else
        {
            packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 3);
        }

        *packet++ = self->unke0;
        *packet++ = self->unke8;
        u32 color;

        if (entry->unk08 == 4 && entry->unk0e >= 4)
        {
            color = self->unk570;
        }
        else
        {
            color = entry->unk10;
        }

        float factor = 0.95f + 0.14f * lib_sine_degree9(entry->unk24);
        color = scale_color_23E7B0(scale_alpha_23E7B0(color, alpha), factor);
        *packet++ = 0x256;
        set_color((u32*)packet++, color);
        BattleImageRegion* image = get_image_23E7B0(g_battle, entry->unk04);
        width = 1.2f * ((float)(u32)image->width * self->unka8);
        height = 1.1f * (0.5f * (float)(u32)image->height * self->unkac);
        x = screen.x;
        x -= 0.5f * width;
        y = screen.y;
        y -= 0.5f * height;
        set_uv((float*)packet++, image->uv_start);
        *packet++ = pack_position(x, y, 0xFFF285);
        set_uv((float*)packet++, image->uv_end);
        *packet++ = pack_position((s32)(x + width), (s32)(y + height), 0xFFF285);

        if (entry->unk08 == 4)
        {
            s8 text[8];
            resident_format_decimal((char*)text, entry->unk0c * 100 / 16, 0, 32);
            s32 count = strlen((const char*)text);
            BattleImageRegion* glyph;
            float glyph_width;
            float glyph_height;
            glyph_width = 1.25f * ((float)(u32)((BattleImageRegion*)g_battle->status->image_table->unk04)[30].width * self->unka8) - 3.0f;

            for (s32 j = 0; j < count; j++)
            {
                glyph = get_image_23E7B0(g_battle, text[j] - 28);
                glyph_width += 1.25f * ((float)(u32)glyph->width * self->unka8);
                glyph_width -= 3.0f;
            }

            float left = screen.x - 0.5f * glyph_width;
            float bottom = screen.y + 1.25f * (14.0f * self->unkac);

            for (s32 j = 0; j < count; j++)
            {
                *packet++ = self->unke0;
                *packet++ = self->unke8;
                *packet++ = 0x256;
                set_color((u32*)packet++, color);
                glyph = get_image_23E7B0(g_battle, text[j] - 28);
                glyph_width = 1.25f * ((float)(u32)glyph->width * self->unka8);
                glyph_height = 1.25f * (0.5f * (float)(u32)glyph->height * self->unkac);
                float top = bottom - glyph_height;
                set_uv((float*)packet++, glyph->uv_start);
                *packet++ = pack_position(left, top, 0xFFF285);
                set_uv((float*)packet++, glyph->uv_end);
                *packet++ = pack_position((s32)(left + glyph_width), (s32)(top + glyph_height), 0xFFF285);
                left += glyph_width - 3.0f;
            }

            *packet++ = self->unke0;
            *packet++ = self->unke8;
            *packet++ = 0x256;
            set_color((u32*)packet++, color);
            glyph = get_image_23E7B0(g_battle, 30);
            glyph_width = 1.25f * ((float)(u32)glyph->width * self->unka8);
            glyph_height = 1.25f * (0.5f * (float)(u32)glyph->height * self->unkac);
            bottom -= glyph_height;
            set_uv((float*)packet++, glyph->uv_start);
            *packet++ = pack_position(left, bottom, 0xFFF285);
            set_uv((float*)packet++, glyph->uv_end);
            *packet++ = pack_position((s32)(left + glyph_width), (s32)(bottom + glyph_height), 0xFFF285);
        }

        resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)packet);
    }

    self->unkbc[self->unkbf] = 1;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/** @brief Move and fade every word, then draw them. The words end with the battle. */
void BattleWordPopups::update()
{
    float ticks = g_battle->frame_ticks;
    BattleStatus* status = (BattleStatus*)g_battle->status;

    if (status->phase >= 8)
    {
        is_packet_ready = 0;
        lib_object_detach_owner(this);
        destroy();
        return;
    }

    if (!(status->pause_flags & 0x29))
    {
        random_color = (battle_random() % 0xFFFFFF) | 0x80000000;

        BattleWordPopup* entry = popups;

        for (s32 i = 0; i < 18; i++, entry++)
        {
            if (entry->unk00 != 0 && g_battle->status->phase != 4 && entry->unk08 != 2)
            {
                entry->unk00 = 0;
            }

            if (entry->unk00 == 0)
            {
                continue;
            }

            switch (entry->unk00)
            {
            case 1:
                entry->unk14 += entry->unk1c * ticks;
                entry->unk20 += 0.12f * ticks;

                if (entry->unk14 <= 0.0f)
                {
                    entry->unk14 = 0.0f;
                }

                if (!(entry->unk20 < 1.0f))
                {
                    entry->unk20 = 1.0f;
                }

                if (entry->unk14 <= 0.0f && !(entry->unk20 < 1.0f))
                {
                    entry->unk00++;
                }

                break;
            case 2:
                entry->unk2c -= ticks;

                if (entry->unk2c <= 0.0f)
                {
                    entry->unk00++;
                }

                break;
            default:
                entry->unk20 -= 0.075f * ticks;

                if (entry->unk20 <= 0.0f)
                {
                    entry->unk20 = 0.0f;
                    entry->unk00 = 0;
                }

                break;
            }

            entry->unk24 += entry->unk28;

            if (!(entry->unk24 < 100000.0f))
            {
                entry->unk24 = 0.0f;
            }
        }
    }

    if (!(opacity <= 0.0f))
    {
        draw_word_popups((Battle23E7B0Drawer*)this);
        is_packet_ready = 1;
        return;
    }

    is_packet_ready = 0;
}
#pragma pop
