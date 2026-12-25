#include "overlays/3454-00/system/versus_timer.h"
#include "overlays/3454-00/system/packet_helpers.h"
#include "overlays/3454-00/system/screen_pass.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"

struct Battle1FBBC0Object2;

extern u8 D_3DF638[];
extern u8 D_3DF640[];
extern u8 D_3DF648[];

s32 strcpy_guess(void* value0, void* value1);

struct Battle1FAC70Buffer
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle1FAC70Owner
{
    u8 unk00[0x90];
    Battle1FAC70Buffer* unk90[2];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    s8 unkbc[3];
    u8 unkbf;
    u8 unkc0[0x28];
    s64 unke8;
    s64 unkf0;
    s64 unkf8;
    s64 unk100;
    float unk108;
    float unk10c;
    float unk110;
    u8 unk114;
};

s32 func_0013CA60(void* object0);

/**
 * @brief Put an alpha value into a colour.
 * @param alpha Alpha.
 * @param color Colour without alpha.
 * @return The colour.
 */
static inline u32 make_color_1FAC70(float alpha, u32 color)
{
    return ((u32)alpha << 24) | color;
}

/**
 * @brief Draw the time that is left in a versus battle. The digits blink and a sound ticks in the last seconds; a
 * battle without a limit shows an image instead.
 * @param self Versus timer.
 */
void draw_versus_timer(Battle1FAC70Owner* self)
{
    self->unkbc[self->unkbf] = 0;
    Battle1FAC70Buffer* buffer = self->unk90[self->unkbf];
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    buffer->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)buffer, *(s64*)0x4ED330);
    u16 page = g_battle->status->image_address;
    u16 block = g_battle->status->palette_address;
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page | 0x626C20000ULL | (u64)block << 37);
    s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 0xF);
    float alpha = self->unkb8;
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    float x = (float)self->unk98 + scale_x * (320.0f + (self->unk110 + self->unk108));
    float y = (float)self->unk9c + 0.5f * (224.0f + self->unk10c) * scale_y;
    float time = g_battle->status->time_left;
    bool over = false;

    if (!(time < 59940.0f) || time <= -1.0f)
    {
        over = true;
    }

    packet[0] = self->unkf8;
    packet[1] = self->unk100;
    float bar_width;

    if (over)
    {
        bar_width = 120.0f;
    }
    else
    {
        bar_width = 160.0f;
    }

    s32 bar_x = x - (bar_width - 33.0f) * scale_x;
    s32 bar_y = y - 13.0f * scale_y;
    packet[2] = 0x24C;
    u32 dark = scale_alpha(0x10DC, alpha);
    s64 row = (s64)(bar_y << 4) << 16;
    s64 column = bar_x << 4;
    s64 bottom;
    s64 right;
    *(u32*)(packet + 3) = dark;
    packet[4] = column | row | (s64)0xFFF442 << 32;
    u32 light = scale_alpha(0x641C78B0, alpha);
    *(u32*)(packet + 5) = light;
    right = (s32)(16.0f * ((float)bar_x + bar_width * scale_x));
    packet[6] = right | row | (s64)0xFFF442 << 32;
    *(u32*)(packet + 7) = dark;
    bottom = (s64)(s32)(16.0f * ((float)bar_y + 0.5f * (28.0f * scale_y))) << 16;
    s64 edge = (s32)(16.0f * ((float)bar_x - 22.0f * scale_x));
    packet[8] = edge | bottom | (s64)0xFFF442 << 32;
    *(u32*)(packet + 9) = light;
    packet[10] = right | bottom | (s64)0xFFF442 << 32;
    packet[11] = 0;
    packet += 12;

    if (over)
    {
        packet[0] = self->unke8;
        packet[1] = self->unkf0;
        packet[2] = 0x256;
        u32* color = (u32*)(packet + 3);
        set_color(color, scale_alpha(0x80808080, alpha));
        BattleImageRegion* image = get_image(15);
        float width = 1.65f * ((float)(u32)image->width * scale_x);
        float height = 1.65f * (0.5f * (float)(u32)image->height * scale_y);
        float top = y - height;
        float left = x - 48.0f;
        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = pack_position(left, top, 0xFFF442);
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        packet[7] = pack_position(left + width, top + height, 0xFFF442);
        packet += 8;
    }
    else
    {
        u32 color = 0x80808080;

        if (!(time < 0.0f) && time / 60.0f <= 11.0f && (s32)(1.6666666f * time) % 100 >= 50)
        {
            color = 0x8038407C;

            if (self->unk114 == 0)
            {
                func_00112400(D_1B65F8, 0xE, 0, 0, 0x7F, 0x40, 0x2AF8);
                self->unk114 = 1;
            }
        }
        else
        {
            self->unk114 = 0;
        }

        s32 i = 0;
        u32 shade;
        s32 hundredths = (s32)(1.6666666f * time) % 100;
        shade = scale_alpha(color, alpha);

        for (; i < 2; i++)
        {
            char text[4];
            s32 digits[7];

            if (i == 0)
            {
                s32 value;

                if (!(time < 59940.0f) || time <= -1.0f)
                {
                    value = 99;
                }
                else
                {
                    value = hundredths;
                }

                sprintf(text, (const char*)D_3DF638, value);
            }
            else if (!(time < 59940.0f) || time <= -1.0f)
            {
                strcpy_guess(text, D_3DF640);
            }
            else
            {
                sprintf(text, (const char*)D_3DF648, (s32)(time / 60.0f));
            }

            s32 count = func_0013CA60(text);

            for (s32 j = 0; j < count; j++)
            {
                digits[j] = text[j] - 0xB;
            }

            float digit_x = x;

            for (s32 j = count - 1; j >= 0; j--)
            {
                packet[0] = self->unke8;
                packet[1] = self->unkf0;
                const float base = y;
                packet[2] = 0x256;
                set_color((u32*)(packet + 3), shade);
                BattleImageRegion* image = get_image(digits[j]);
                float width = (float)(u32)image->width * scale_x;
                float height = 0.5f * (float)(u32)image->height * scale_y;

                if (i == 0)
                {
                    width *= 0.85f;
                    height *= 0.85f;
                }
                else
                {
                    width *= 1.4f;
                    height *= 1.4f;
                }

                float top = base - height;
                float left = digit_x - 0.5f * width;
                float* uv = (float*)(packet + 4);
                set_uv(uv, image->uv_start);
                packet[5] = pack_position(left, top, 0xFFF442);
                float* uv2 = (float*)(packet + 6);
                set_uv(uv2, image->uv_end);
                packet[7] = pack_position(left + width, top + height, 0xFFF442);
                packet += 8;

                if (i == 0)
                {
                    digit_x -= 12.0f;
                }
                else
                {
                    digit_x -= 19.0f;
                }
            }

            x -= 30.0f;
        }
    }

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)packet);
    self->unkbc[self->unkbf] = 1;
}

/**
 * @brief Slide the timer in, keep it until the time runs out or the battle is decided, then slide it out and delete
 * it.
 */
void BattleVersusTimer::update()
{
    BattleState* battle = g_battle;
    BattleStatus* status = battle->status;

    if (!(status->pause_flags & 9))
    {
        if (status->phase >= 9)
        {
            step = 0xFF;
        }

        switch (step)
        {
        case 0:
            opacity = 1.0f;
            step++;
        case 1:
            float offset = approach_over_time(this, 5.0f, slide_x, 0.0f);
            slide_x = offset;

            if (offset <= 0.0f)
            {
                step++;
            }

            break;
        case 2:
            if (g_battle->status->time_left <= 0.0f || g_battle->get_unk68()->phase >= 5)
            {
                slide_x = 0.0f;
                step++;
            }

            break;
        case 3:
            float end_offset = approach_over_time(this, 5.0f, slide_x, 160.0f);
            slide_x = end_offset;

            if (!(end_offset < 160.0f))
            {
                step++;
            }

            break;
        default:
            unkbe = 0;
            lib_object_detach_owner(this);
            destroy();
            return;
        }
    }

    if (!(opacity <= 0.0f))
    {
        draw_versus_timer((Battle1FAC70Owner*)this);
        unkbe = 1;
        return;
    }

    unkbe = 0;
}

struct Battle1FBBC0Object
{
    Battle1FBBC0Object2* unk00;
};

struct Battle1FBBC0Object2
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0xD];
    s8 unk15;
    u8 unk16[0x2];
    s32 unk18;
};

/**
 * @brief Create the packets and place the timer outside of the screen.
 * @param self Versus timer.
 * @return One, or zero when a packet could not be allocated.
 */
// TODO: this one only matches with loop-invariant motion off; I haven't worked out what the original did.
#pragma push
#pragma opt_loop_invariants off
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
s32 set_up_versus_timer(BattleVersusTimer* self)
{
    Battle1FBBC0Object* slot;
    s32 index;
    bool created;
    index = 0;
    slot = (Battle1FBBC0Object*)self->packets;
loop_1:
    Battle1FBBC0Object2* packet = (Battle1FBBC0Object2*)operator new(0x1C, 0);

    if ((bool)(packet != 0))
    {
        packet->unk18 = (s32)D_15BC90;
        packet->unk04 = 0;
        packet->unk15 = 0;
        resident_packet_allocate((ResidentPacket*)packet, 0x7C);
    }

    slot->unk00 = packet;

    if (slot->unk00 == 0)
    {
        created = 0;
    }
    else
    {
        index++;
        slot++;

        if (index >= 2)
        {
            FlushCache(0);
            created = 1;
        }
        else
        {
            goto loop_1;
        }
    }

    if (!created)
    {
        return 0;
    }

    self->unkbe = 1;
    init_shaded_quad_tag((GsGifTag*)self->shaded_quad_tag);
    init_sprite_tag((GsGifTag*)self->sprite_tag);
    self->x = 290.0f;
    self->y = 105.0f;
    self->slide_x = 159.0f;
    return 1;
}
#pragma pop

struct Battle1FBCC0Object
{
    s32 unk00;
    u8 unk04[0x61];
    s8 unk65;
    u8 unk66[0x6];
    s16 unk6c;
    u8 unk6e[0x4A];
    s32 unkb8;
    u8 unkbc[0x14];
    s32 unkd0;
    u8 unkd4[0xC];
    s8 unke0;
    s8 unke1;
    s8 unke2;
    s8 unke3;
    u8 unke4[0x30];
    s8 unk114;
};

/** @brief Start hidden. */
BattleVersusTimer::BattleVersusTimer() : BattleScreenCallbackPass(1)
{
    Battle1FBCC0Object* self = (Battle1FBCC0Object*)this;
    type_id = 0x4017;
    self->unke0 = 0;
    self->unke1 = 0;
    self->unke2 = 0;
    self->unke3 = 0;
    self->unkb8 = 0;
    self->unk114 = 0;
}
