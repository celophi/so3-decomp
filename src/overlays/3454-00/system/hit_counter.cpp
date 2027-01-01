#include "overlays/3454-00/system/hit_counter.h"
#include "overlays/3454-00/system/packet_helpers.h"
#include "overlays/3454-00/outside_functions.h"

struct Battle1FBD50Owner;
class BattleHitCounter;

extern u32 D_3DC160[3][4];

struct Battle1FBD50Owner
{
    u8 unk00[0x90];
    ResidentPacket* unk90[2];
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
    ResidentPacket* buffer = self->unk90[self->unkbf];
    buffer->unk08 = (u8*)(((s32)buffer->unk00) + 0x40);
    buffer->unk0c = (u8*)(((s32)buffer->unk08));
    buffer->is_blended = 1;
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

/**
 * @brief Limit a number to 1 to 9999, split it into digits and measure them.
 * @param self Hit counter.
 * @param value Number to show.
 */
void set_hit_counter_digits(BattleHitCounter* self, s32 value)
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

    resident_format_decimal(text, number, 0, 0x20);
    s32 count = strlen(text);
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
    self->pad128 = number;
}

/**
 * @brief Slide the counter in from two hits on, animate each new hit, and slide it out when no hit follows in time.
 */
void BattleHitCounter::update()
{
    float frames = g_battle->frame_ticks;
    s32 step = (u32)frames & 0xFF;

    if (!(g_battle->status->pause_flags & 0x29))
    {
        switch (this->step)
        {
        case 0:
            if (hit_count >= 2)
            {
                is_packet_ready = 1;
                opacity = 1.0f;
                slide_x = 170.0f;
                padf0 = 40.0f;
                this->step++;
            }

            break;
        case 1:
            for (s32 i = 0; i < (u8)step; i++)
            {
                padf0 -= 4.37f;

                if (padf0 < 2.0f)
                {
                    padf0 = 2.0f;
                }

                slide_x -= padf0;
            }

            if (slide_x < 0.0f)
            {
                slide_x = 0.0f;
                this->step++;
            }

            break;
        case 2:
            if ((u8)is_closing != 0 || hit_count <= 0)
            {
                padf0 = -12.0f;
                this->step++;
            }

            break;
        case 3:
            for (s32 i = 0; i < (u8)step; i++)
            {
                padf0 += 3.0f;

                if (padf0 > 1.0f)
                {
                    padf0 *= 1.15f;
                }

                slide_x += padf0;
            }

            if (hit_count >= 2 && hit_count != previous_hit_count)
            {
                this->step = 1;
            }
            else if (slide_x > 170.0f)
            {
                slide_x = 170.0f;
                is_packet_ready = 0;
                opacity = 0.0f;

                if ((u8)is_closing != 0)
                {
                    this->step++;
                }
                else
                {
                    this->step = 0;
                }
            }

            break;
        default:
            is_packet_ready = 0;
            lib_object_detach_owner(this);
            destroy();
            return;
        }

        if (hit_count != previous_hit_count)
        {
            if ((u8)keeps_longer != 0)
            {
                time_left = 140.0f;
            }
            else
            {
                time_left = 75.0f;
            }

            if (hit_count >= 2)
            {
                set_hit_counter_digits((BattleHitCounter*)this, hit_count);
                digit_scale = 4.2f;
                padf8 = 1.025f;
                pad100 = 0.2f;
                has_flashed = 0;

                if (hit_count / 10 != previous_hit_count / 10)
                {
                    unk104 = 0.12f;
                    unk152 = 1;
                }
                else
                {
                    unk104 = 0.0f;
                    unk152 = 0;
                }

                if (hit_count / 100 != previous_hit_count / 100)
                {
                    unk153 = 1;
                }
                else
                {
                    unk153 = 0;
                }
            }
        }

        keeps_longer = 0;

        if (digit_scale > 1.0f)
        {
            for (s32 i = 0; i < (u8)step; i++)
            {
                padf8 -= 0.15f;

                if (padf8 < 0.08f)
                {
                    padf8 = 0.08f;
                }

                digit_scale -= padf8;
            }

            if (digit_scale < 1.0f)
            {
                digit_scale = 1.0f;
            }
        }

        pad100 += 0.12f * frames;

        if (pad100 > 1.0f)
        {
            pad100 = 1.0f;
        }

        if (digit_scale < 1.05f)
        {
            if (unk104 == 0.0f && has_flashed == 0)
            {
                unk104 = 1.0f;
                has_flashed = 1;
            }

            if (unk152 != 0)
            {
                unk104 -= 0.07f * frames;
            }
            else
            {
                unk104 -= 0.08f * frames;
            }

            if (unk104 < 0.0f)
            {
                unk104 = 0.0f;
            }
        }

        if (time_left > 0.0f && !(g_battle->status->pause_flags & 2))
        {
            time_left -= frames;

            if (time_left <= 0.0f)
            {
                hit_count = 0;
            }
        }

        previous_hit_count = hit_count;
    }

    if (opacity > 0.0f)
    {
        draw_hit_counter((Battle1FBD50Owner*)this);
        is_packet_ready = 1;
    }
    else
    {
        is_packet_ready = 0;
    }
}

/**
 * @brief Raise the hit counter and mark the change, except in a versus battle.
 * @param count Hits to add.
 */
void BattleHitCounter::add_combo_hits(s32 count)
{
    if (g_battle->unk2c_bits.is_versus == 0)
    {
        hit_count += count;
        keeps_longer = 1;
    }
}

/**
 * @brief Raise the hit counter, except in a versus battle.
 * @param count Hits to add.
 */
void BattleHitCounter::add_hits(s32 count)
{
    if (g_battle->unk2c_bits.is_versus == 0)
    {
        hit_count += count;
    }
}

/** @brief Create the packets and place the counter outside of the screen. */
BattleHitCounter::BattleHitCounter() : BattleScreenCallbackPass(1)
{
    type_id = 0x400B;
    step = 0;
    unke1 = 0;
    unke2 = 0;
    unke3 = 0;

    create_packets(packets, 0xCC);
    init_shaded_quad_tag((GsGifTag*)shaded_quad_tag);
    init_sprite_tag((GsGifTag*)sprite_tag);
    x = 264.0f;
    y = 29.0f;
    slide_x = 170.0f;
    digit_scale = 2.0f;
    time_left = 0;
    hit_count = 0;
    previous_hit_count = hit_count;
    is_closing = 0;
    keeps_longer = 0;
}
