#include "overlays/3454-00/system/hit_counter.h"
#include "overlays/3454-00/system/packet_helpers.h"
#include "overlays/3454-00/outside_functions.h"

struct Battle1FBD50Owner;
struct Battle1FD660Object2;

extern u32 D_3DC160[3][4];

struct Battle1FBD50Buffer
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle1FBD50Owner
{
    u8 unk00[0x90];
    Battle1FBD50Buffer* unk90[2];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    s8 unkbc[3];
    u8 unkbf;
    u8 unkc0[0x24];
    float unke4;
    float unke8;
    float unkec;
    u8 unkf0[0x4];
    float unkf4;
    u8 unkf8[0x8];
    float unk100;
    float unk104;
    u8 unk108[0x4];
    s32 unk10c;
    s32 unk110[4];
    s32 unk120;
    u8 unk124[0x4];
    s32 unk128;
    u8 unk12c[0x4];
    s64 unk130;
    s64 unk138;
    s64 unk140;
    s64 unk148;
    u8 unk150[0x2];
    u8 unk152;
    u8 unk153;
};

struct Battle1FBD50Vertex
{
    u32 color;
    s64 position;
};

struct Battle1FBD50Panel
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    Battle1FBD50Vertex vertices[4];
    s64 unk58;
};

struct Battle1FBD50Span
{
    s32 start;
    s32 end;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Draw the panel, the word behind the number, the digits and their enlarged, fading copies.
 * @param self Hit counter.
 */
void draw_hit_counter(Battle1FBD50Owner* self)
{
    self->unkbc[self->unkbf] = 0;
    Battle1FBD50Buffer* buffer = self->unk90[self->unkbf];
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    buffer->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)buffer, *(s64*)0x4ED330);
    s32 origin_x = self->unk98;
    s32 origin_y = self->unk9c;
    float alpha = self->unkb8;
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    u16 page = g_battle->status->image_address;
    u16 block = g_battle->status->palette_address;
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page | 0x626C20000ULL | (u64)block << 37);
    s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 0xB);
    Battle1FBD50Panel* panel = (Battle1FBD50Panel*)packet;
    panel->unk00 = self->unk140;
    panel->unk08 = self->unk148;
    float center = self->unke4 + self->unkec;
    float extra = 22.0f * (float)(self->unk10c - 1);
    s32 x = (s32)((float)origin_x + scale_x * (320.0f + (center - (50.0f + extra))));
    s32 y = (s32)((float)origin_y + 0.5f * (224.0f + (13.0f + self->unke8)) * scale_y);
    panel->unk10 = 0x24C;
    panel->vertices[0].color = scale_alpha(scale_rgb(0x000020FF, 0.2f + 0.8f * self->unk100), alpha);
    panel->vertices[0].position = (s64)(x * 16) | (s64)(y * 16) << 16 | (s64)0xFFF31B << 32;
    panel->vertices[1].color = scale_alpha(scale_rgb(0x642088E0, 0.2f + 0.8f * self->unk100), alpha);
    panel->vertices[1].position = (s64)(s32)(16.0f * ((float)x + (124.0f + extra) * scale_x)) | (s64)(y * 16) << 16 | (s64)0xFFF31B << 32;
    panel->vertices[2].color = scale_alpha(scale_rgb(0x000020FF, 0.2f + 0.8f * self->unk100), alpha);
    panel->vertices[2].position =
        (s64)(s32)(16.0f * ((float)x - 22.0f * scale_x)) | (s64)(s32)(16.0f * ((float)y + 0.5f * (24.0f * scale_y))) << 16 | (s64)0xFFF31B << 32;
    panel->vertices[3].color = scale_alpha(scale_rgb(0x642088E0, 0.2f + 0.8f * self->unk100), alpha);
    panel->vertices[3].position =
        (s64)(s32)(16.0f * ((float)x + (124.0f + extra) * scale_x)) | (s64)(s32)(16.0f * ((float)y + 0.5f * (24.0f * scale_y))) << 16 | (s64)0xFFF31B << 32;
    panel->unk58 = 0;
    s32 left = (s32)((float)origin_x + (320.0f + center) * scale_x);
    s32 top = (s32)((float)origin_y + 0.5f * (224.0f + (17.0f + self->unke8)) * scale_y);
    BattleImageRegion* image = get_image(35);
    float sprite_alpha = self->unkb8;
    packet[12] = self->unk130;
    packet[13] = self->unk138;
    packet[14] = 0x256;
    u32* color_out = (u32*)(packet + 15);
    s32 color = make_color(sprite_alpha, 0x407890);
    set_color(color_out, color);
    s32 width = (s32)((float)(u32)image->width * scale_x);
    float* uv = (float*)(packet + 16);
    set_uv(uv, image->uv_start);
    packet[17] = (s64)(left * 16) | (s64)(top * 16) << 16 | (s64)0xFFF31B << 32;
    float* uv2 = (float*)(packet + 18);
    set_uv(uv2, image->uv_end);
    packet[19] = (s64)(s32)(16.0f * ((float)top + 0.5f * (float)(u32)image->height * scale_y)) << 16 | (s64)((left + width) * 16) | (s64)0xFFF31B << 32;
    packet += 20;

    if (self->unk128 >= 2)
    {
        BattleImageRegion* image = get_image(36);
        packet[0] = self->unk130;
        packet[1] = self->unk138;
        packet[2] = 0x256;
        set_color((u32*)(packet + 3), color);
        left += (float)width - 2.0f * scale_x;
        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = (s64)(left * 16) | (s64)(top * 16) << 16 | (s64)0xFFF31B << 32;
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        packet[7] = (s64)(s32)(16.0f * ((float)left + (float)(u32)image->width * scale_x)) |
                    (s64)(s32)(16.0f * ((float)top + 0.5f * (float)(u32)image->height * scale_y)) << 16 | (s64)0xFFF31B << 32;
        packet += 8;
    }

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)packet);
    Battle1FBD50Span columns[4];
    Battle1FBD50Span rows[4];
    float scale = 1.2f * self->unkf4;
    s32 offset = 0;
    s32 height;

    for (s32 i = 0; i < self->unk10c; i++)
    {
        BattleImageRegion* image = get_image(self->unk110[i] + 37);
        float width = scale_x * (scale * (float)(u32)image->width);
        height = (s32)(0.5f * (scale_y * (scale * (float)(u32)image->height)));
        columns[i].start = offset;
        rows[i].start = 0;
        columns[i].end = offset + (s32)width;
        rows[i].end = height;
        offset += (s32)(width - 2.0f * scale * scale_x);
    }

    s32 move_x = (s32)((float)origin_x + ((float)((s32)(10.0f * scale) - offset) + (320.0f + (center - 17.5f)) * scale_x));
    s32 move_y = (s32)((float)origin_y + ((float)((s32)(8.0f * scale) - height) + 0.5f * (224.0f + (25.0f + self->unke8)) * scale_y));

    for (s32 i = 0; i < self->unk10c; i++)
    {
        columns[i].start += move_x;
        rows[i].start += move_y;
        columns[i].end += move_x;
        rows[i].end += move_y;
    }

    resident_packet_set_alpha_2((ResidentPacket*)buffer, *(s64*)0x4ED330);
    packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 0xC);
    float level = self->unkb8 * self->unk100;

    for (s32 i = 0; i < self->unk10c; i++)
    {
        BattleImageRegion* image = get_image(self->unk110[i] + 37);
        packet[0] = self->unk130;
        packet[1] = self->unk138;
        packet[2] = 0x256;
        set_color((u32*)(packet + 3), make_color(level, 0x808080));
        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = (s64)(columns[i].start * 16) | (s64)(rows[i].start * 16) << 16 | (s64)0xFFF31B << 32;
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        packet[7] = (s64)(columns[i].end * 16) | (s64)(rows[i].end * 16) << 16 | (s64)0xFFF31B << 32;
        packet += 8;
    }

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)packet);
    resident_packet_set_alpha_2((ResidentPacket*)buffer, *(s64*)0x4ED328);
    packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 0x30);
    s32 kind;
    s32 count;

    if (self->unk152 != 0 || self->unk120 >= 100)
    {
        count = 4;

        if (self->unk120 >= 100)
        {
            scale = 1.0f + 0.002f * (float)self->unk120;
        }

        if (self->unk153 != 0)
        {
            kind = 2;
            scale *= 1.8f;
        }
        else
        {
            kind = 1;
        }

        if (scale > 12.0f)
        {
            scale = 12.0f;
        }
    }
    else
    {
        scale = 1.0f;
        kind = 0;
        count = 1;
    }

    for (s32 j = 0; j < count; j++)
    {
        float spread_x;
        float spread_y;

        if (self->unk153 != 0)
        {
            spread_x = scale * ((1.2f - self->unk104) * (12.0f + 16.0f * (float)j));
            spread_y = scale * ((1.2f - self->unk104) * (8.0f + 7.5f * (float)j));
        }
        else
        {
            spread_x = scale * ((1.2f - self->unk104) * (12.0f + 9.5f * (float)j));
            spread_y = scale * ((1.2f - self->unk104) * (8.0f + 5.0f * (float)j));
        }

        float level = self->unkb8 * self->unk104;

        if (level > 0.0f)
        {
            for (s32 i = 0; i < self->unk10c; i++)
            {
                BattleImageRegion* image = get_image(self->unk110[i] + 37);
                packet[0] = self->unk130;
                packet[1] = self->unk138;
                u32* color_out = (u32*)(packet + 3);
                packet[2] = 0x256;
                set_color(color_out, scale_alpha(D_3DC160[kind][j], level));
                float* uv = (float*)(packet + 4);
                set_uv(uv, image->uv_start);
                packet[5] = (s64)(s32)(16.0f * ((float)columns[i].start - spread_x)) | (s64)(s32)(16.0f * ((float)rows[i].start - spread_y)) << 16 |
                            (s64)0xFFF31B << 32;
                float* uv2 = (float*)(packet + 6);
                set_uv(uv2, image->uv_end);
                packet[7] =
                    (s64)(s32)(16.0f * (spread_x + (float)columns[i].end)) | (s64)(s32)(16.0f * (spread_y + (float)rows[i].end)) << 16 | (s64)0xFFF31B << 32;
                packet += 8;
            }
        }
    }

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)packet);
    self->unkbc[self->unkbf] = 1;
}
#pragma pop

struct ConstantByteSetterOwnertext_001FD660
{
    u8 unk00[0x12E];
    u8 unk12e;
};

struct Battle1FD660Object2
{
    u8 unk00[0x108];
    s32 unk108;
    s32 unk10c;
    s32 unk110[6];
    s32 unk128;
};

/**
 * @brief Limit a number to 1 to 9999, split it into digits and measure them.
 * @param self Hit counter.
 * @param value Number to show.
 */
void set_hit_counter_digits(Battle1FD660Object2* self, s32 value)
{
    char text[16];
    s32 number = value;
    number += 812;

    if (number > 10811)
    {
        number = 10811;
    }

    number -= 812;

    if (number <= 0)
    {
        number = 1;
    }

    func_0010D710(text, number, 0, 0x20);
    s32 count = func_0013CA60(text);
    self->unk10c = count;
    u16 width = 0;

    for (s32 i = 0; i < count; i++)
    {
        s32 digit = text[i] - 0x30;
        u16 step = get_image(digit + 37)->width - 2;
        self->unk110[i] = digit;
        width += step;
    }

    self->unk108 = width;
    self->unk128 = number;
}

class Battle1FD960Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0xB4];
    float unkb8;
    u8 unkbc[0x2];
    s8 unkbe;
    u8 unkbf[0x21];
    u8 unke0;
    u8 unke1[0xB];
    float unkec;
    float unkf0;
    float unkf4;
    float unkf8;
    float unkfc;
    float unk100;
    float unk104;
    u8 unk108[0x18];
    s32 unk120;
    s32 unk124;
    u8 unk128[0x28];
    u8 unk150;
    u8 unk151;
    u8 unk152;
    s8 unk153;
    u8 unk154;
};

/**
 * @brief Slide the counter in from two hits on, animate each new hit, and slide it out when no hit follows in time.
 */
void BattleClass15C230::update()
{
    Battle1FD960Object2* self = (Battle1FD960Object2*)this;
    float frames = g_battle->frame_ticks;
    s32 step = (u32)frames & 0xFF;

    if (!(g_battle->status->pause_flags & 0x29))
    {
        switch (self->unke0)
        {
        case 0:
            if (self->unk120 >= 2)
            {
                self->unkbe = 1;
                self->unkb8 = 1.0f;
                self->unkec = 170.0f;
                self->unkf0 = 40.0f;
                self->unke0++;
            }

            break;
        case 1:
            for (s32 i = 0; i < (u8)step; i++)
            {
                self->unkf0 -= 4.37f;

                if (self->unkf0 < 2.0f)
                {
                    self->unkf0 = 2.0f;
                }

                self->unkec -= self->unkf0;
            }

            if (self->unkec < 0.0f)
            {
                self->unkec = 0.0f;
                self->unke0++;
            }

            break;
        case 2:
            if (self->unk150 != 0 || self->unk120 <= 0)
            {
                self->unkf0 = -12.0f;
                self->unke0++;
            }

            break;
        case 3:
            for (s32 i = 0; i < (u8)step; i++)
            {
                self->unkf0 += 3.0f;

                if (self->unkf0 > 1.0f)
                {
                    self->unkf0 *= 1.15f;
                }

                self->unkec += self->unkf0;
            }

            if (self->unk120 >= 2 && self->unk120 != self->unk124)
            {
                self->unke0 = 1;
            }
            else if (self->unkec > 170.0f)
            {
                self->unkec = 170.0f;
                self->unkbe = 0;
                self->unkb8 = 0.0f;

                if (self->unk150 != 0)
                {
                    self->unke0++;
                }
                else
                {
                    self->unke0 = 0;
                }
            }

            break;
        default:
            self->unkbe = 0;
            func_004D65C0(self);
            self->func_slot10();
            return;
        }

        if (self->unk120 != self->unk124)
        {
            if (self->unk154 != 0)
            {
                self->unkfc = 140.0f;
            }
            else
            {
                self->unkfc = 75.0f;
            }

            if (self->unk120 >= 2)
            {
                set_hit_counter_digits((Battle1FD660Object2*)self, self->unk120);
                self->unkf4 = 4.2f;
                self->unkf8 = 1.025f;
                self->unk100 = 0.2f;
                self->unk151 = 0;

                if (self->unk120 / 10 != self->unk124 / 10)
                {
                    self->unk104 = 0.12f;
                    self->unk152 = 1;
                }
                else
                {
                    self->unk104 = 0.0f;
                    self->unk152 = 0;
                }

                if (self->unk120 / 100 != self->unk124 / 100)
                {
                    self->unk153 = 1;
                }
                else
                {
                    self->unk153 = 0;
                }
            }
        }

        self->unk154 = 0;

        if (self->unkf4 > 1.0f)
        {
            for (s32 i = 0; i < (u8)step; i++)
            {
                self->unkf8 -= 0.15f;

                if (self->unkf8 < 0.08f)
                {
                    self->unkf8 = 0.08f;
                }

                self->unkf4 -= self->unkf8;
            }

            if (self->unkf4 < 1.0f)
            {
                self->unkf4 = 1.0f;
            }
        }

        self->unk100 += 0.12f * frames;

        if (self->unk100 > 1.0f)
        {
            self->unk100 = 1.0f;
        }

        if (self->unkf4 < 1.05f)
        {
            if (self->unk104 == 0.0f && self->unk151 == 0)
            {
                self->unk104 = 1.0f;
                self->unk151 = 1;
            }

            if (self->unk152 != 0)
            {
                self->unk104 -= 0.07f * frames;
            }
            else
            {
                self->unk104 -= 0.08f * frames;
            }

            if (self->unk104 < 0.0f)
            {
                self->unk104 = 0.0f;
            }
        }

        if (self->unkfc > 0.0f && !(g_battle->status->pause_flags & 2))
        {
            self->unkfc -= frames;

            if (self->unkfc <= 0.0f)
            {
                self->unk120 = 0;
            }
        }

        self->unk124 = self->unk120;
    }

    if (self->unkb8 > 0.0f)
    {
        draw_hit_counter((Battle1FBD50Owner*)self);
        self->unkbe = 1;
    }
    else
    {
        self->unkbe = 0;
    }
}

struct Battle1FDF60Object
{
    u8 unk00[0x120];
    s32 unk120;
    u8 unk124[0x30];
    s8 unk154;
};

/**
 * @brief Raise the hit counter and mark the change, except in a versus battle.
 * @param self Hit counter.
 * @param count Hits to add.
 */
void add_combo_hits(Battle1FDF60Object* self, s32 count)
{
    if (g_battle->unk2c_bits.is_versus == 0)
    {
        self->unk120 += count;
        self->unk154 = 1;
    }
}

/**
 * @brief Raise the hit counter, except in a versus battle.
 * @param self Hit counter.
 * @param count Hits to add.
 */
void add_hits(BattleData_18_98* self, s32 count)
{
    if (g_battle->unk2c_bits.is_versus == 0)
    {
        self->hit_count += count;
    }
}

/** @brief Create the packets and place the counter outside of the screen. */
BattleClass15C230::BattleClass15C230() : BattleScreenCallbackPass(1)
{
    BattleClass15C230* self = this;
    type_id = 0x400B;
    self->step = 0;
    self->unke1 = 0;
    self->unke2 = 0;
    self->unke3 = 0;

    create_packets(self->packets, 0xCC);
    init_shaded_quad_tag((GsGifTag*)self->shaded_quad_tag);
    init_sprite_tag((GsGifTag*)self->sprite_tag);
    self->x = 264.0f;
    self->y = 29.0f;
    self->slide_x = 170.0f;
    self->digit_scale = 2.0f;
    self->time_left = 0;
    self->hit_count = 0;
    self->previous_hit_count = self->hit_count;
    self->is_closing = 0;
    self->keeps_longer = 0;
}
