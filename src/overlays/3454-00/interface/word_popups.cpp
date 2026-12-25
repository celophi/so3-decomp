#include "overlays/3454-00/interface/word_popups.h"
#include "overlays/3454-00/outside_functions.h"

struct Battle23F670Object2;

struct Battle23E7B0Image
{
    u32 unk00;
    u32 unk04;
    u16 unk08;
    u16 unk0a;
    u8 unk0c;
};

struct Battle23E7B0Sheet
{
    u8 unk00[0x4];
    Battle23E7B0Image* unk04;
};

struct Battle23E7B0Status
{
    u8 unk00[0x56];
    u16 unk56;
    u16 unk58;
    u8 unk5a[0x32];
    Battle23E7B0Sheet* unk8c;
};

struct Battle23E7B0Manager
{
    u8 unk00[0x18];
    s32 unk18;
    u8 unk1c[0x4C];
    Battle23E7B0Status* unk68;
};

struct Battle23E7B0Buffer
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle23E7B0Entry
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s16 unk0c;
    s16 unk0e;
    u32 unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    u8 unk28[0x8];
    FieldVec4A unk30;
};

struct Battle23E7B0Drawer
{
    u8 unk00[0x90];
    Battle23E7B0Buffer* unk90[2];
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
    Battle23E7B0Entry unkf0[18];
    u32 unk570;
};

s32 func_0013CA60(const void* object0);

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
static inline Battle23E7B0Image* get_image_23E7B0(Battle23E7B0Manager* manager, s32 index)
{
    return &manager->unk68->unk8c->unk04[index];
}

/**
 * @brief Draw the words above the actors. The chain bonus also gets its percentage.
 * @param self Word popups.
 */
void draw_word_popups(Battle23E7B0Drawer* self)
{
    self->unkbc[self->unkbf] = 0;
    Battle23E7B0Buffer* buffer = self->unk90[self->unkbf];
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    buffer->unk15 = 1;
    func_0011F140(buffer, *(s64*)0x4ED330);
    Battle23E7B0Status* status = ((Battle23E7B0Manager*)g_battle)->unk68;
    u16 texture_address = status->unk56;
    u16 palette_address = status->unk58;
    func_0011F020(buffer, (((u64)palette_address << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    func_0011F020(buffer, (u64)texture_address | 0x626C20000ULL | (u64)palette_address << 37);
    vu0_load_matrix((void*)(((Battle23E7B0Manager*)g_battle)->unk18 + 0x120));

    for (s32 i = 17; i >= 0; i--)
    {
        float width;
        float x;
        float height;
        float y;
        Battle23E7B0Entry* entry = &self->unkf0[i];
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
            packet = (s64*)func_0011F860(buffer, 15);
        }
        else
        {
            packet = (s64*)func_0011F860(buffer, 3);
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

        float factor = 0.95f + 0.14f * func_004CC690(entry->unk24);
        color = scale_color_23E7B0(scale_alpha_23E7B0(color, alpha), factor);
        *packet++ = 0x256;
        set_color((u32*)packet++, color);
        Battle23E7B0Image* image = get_image_23E7B0(((Battle23E7B0Manager*)g_battle), entry->unk04);
        width = 1.2f * ((float)(u32)image->unk08 * self->unka8);
        height = 1.1f * (0.5f * (float)(u32)image->unk0a * self->unkac);
        x = screen.x;
        x -= 0.5f * width;
        y = screen.y;
        y -= 0.5f * height;
        set_uv((float*)packet++, image->unk00);
        *packet++ = pack_position(x, y, 0xFFF285);
        set_uv((float*)packet++, image->unk04);
        *packet++ = pack_position((s32)(x + width), (s32)(y + height), 0xFFF285);

        if (entry->unk08 == 4)
        {
            s8 text[8];
            func_0010D710(text, entry->unk0c * 100 / 16, 0, 32);
            s32 count = func_0013CA60(text);
            Battle23E7B0Image* glyph;
            float glyph_width;
            float glyph_height;
            glyph_width = 1.25f * ((float)(u32)((Battle23E7B0Manager*)g_battle)->unk68->unk8c->unk04[30].unk08 * self->unka8) - 3.0f;

            for (s32 j = 0; j < count; j++)
            {
                glyph = get_image_23E7B0(((Battle23E7B0Manager*)g_battle), text[j] - 28);
                glyph_width += 1.25f * ((float)(u32)glyph->unk08 * self->unka8);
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
                glyph = get_image_23E7B0(((Battle23E7B0Manager*)g_battle), text[j] - 28);
                glyph_width = 1.25f * ((float)(u32)glyph->unk08 * self->unka8);
                glyph_height = 1.25f * (0.5f * (float)(u32)glyph->unk0a * self->unkac);
                float top = bottom - glyph_height;
                set_uv((float*)packet++, glyph->unk00);
                *packet++ = pack_position(left, top, 0xFFF285);
                set_uv((float*)packet++, glyph->unk04);
                *packet++ = pack_position((s32)(left + glyph_width), (s32)(top + glyph_height), 0xFFF285);
                left += glyph_width - 3.0f;
            }

            *packet++ = self->unke0;
            *packet++ = self->unke8;
            *packet++ = 0x256;
            set_color((u32*)packet++, color);
            glyph = get_image_23E7B0(((Battle23E7B0Manager*)g_battle), 30);
            glyph_width = 1.25f * ((float)(u32)glyph->unk08 * self->unka8);
            glyph_height = 1.25f * (0.5f * (float)(u32)glyph->unk0a * self->unkac);
            bottom -= glyph_height;
            set_uv((float*)packet++, glyph->unk00);
            *packet++ = pack_position(left, bottom, 0xFFF285);
            set_uv((float*)packet++, glyph->unk04);
            *packet++ = pack_position((s32)(left + glyph_width), (s32)(bottom + glyph_height), 0xFFF285);
        }

        func_0011F830(buffer, packet);
    }

    self->unkbc[self->unkbf] = 1;
}

struct Battle23F670Object2
{
    u8 unk00[0x1];
    u8 unk01;
    u8 unk02;
};

struct Battle23F670Object4
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    u8 unk0c[0x8];
    float unk14;
    u8 unk18[0x4];
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    u8 unk30[0x10];
};

class Battle23F670Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0xB4];
    float unkb8;
    u8 unkbc[0x2];
    s8 unkbe;
    u8 unkbf[0x31];
    Battle23F670Object4 unkf0[18];
    s32 unk570;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/** @brief Move and fade every word, then draw them. The words end with the battle. */
void BattleClass15E690::update()
{
    Battle23F670Object3* self = (Battle23F670Object3*)this;
    float ticks = g_battle->frame_ticks;
    Battle23F670Object2* status = (Battle23F670Object2*)g_battle->status;

    if (status->unk01 >= 8)
    {
        self->unkbe = 0;
        func_004D65C0(self);
        self->func_slot10();
        return;
    }

    if (!(status->unk02 & 0x29))
    {
        self->unk570 = (battle_random() % 0xFFFFFF) | 0x80000000;

        Battle23F670Object4* entry = self->unkf0;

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

    if (!(self->unkb8 <= 0.0f))
    {
        draw_word_popups((Battle23E7B0Drawer*)self);
        self->unkbe = 1;
        return;
    }

    self->unkbe = 0;
}
#pragma pop
