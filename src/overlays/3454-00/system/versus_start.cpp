#include "overlays/3454-00/system/versus_start.h"
#include "overlays/3454-00/interface/battle_interface_input.h"

struct Battle1F7840Buffer
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle1F7840Owner
{
    u8 unk00[0x90];
    Battle1F7840Buffer* unk90[2];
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
    s32 unkf8;
    float unkfc;
    float unk100;
    float unk104;
};

/**
 * @brief Draw the start banner of a versus battle twice, plain and shifted in a second color. The second image
 *        shakes.
 * @param self Versus start banner.
 */
void build_versus_start_packet(Battle1F7840Owner* self)
{
    self->unkbc[self->unkbf] = 0;
    Battle1F7840Buffer* packet = self->unk90[self->unkbf];
    packet->unk08 = packet->unk00 + 0x40;
    packet->unk0c = packet->unk08;
    packet->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)packet, *(s64*)0x4ED330);
    u16 image_address = g_battle->status->image_address;
    u16 palette_address = g_battle->status->palette_address;
    resident_packet_set_tex0_2((ResidentPacket*)packet, (((u64)palette_address << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)packet, (u64)image_address | 0x626C20000ULL | (u64)palette_address << 37 | (u64)7 << 56);
    s64* cursor = (s64*)resident_packet_reserve((ResidentPacket*)packet, 0xC);
    float opacity = self->unkb8;
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    float x = (float)self->unk98 + (320.0f + self->unkfc) * scale_x;
    float y = (float)self->unk9c + 0.5f * (224.0f + self->unk100) * scale_y;
    cursor[0] = self->unke8;
    cursor[1] = self->unkf0;
    cursor[2] = 0x256;
    u32* color = (u32*)(cursor + 3);

    set_color(color, make_color(opacity, 0x808080));

    if (self->unkf8 == 0x3B && !(g_battle->status->pause_flags & 9))
    {
        x += battle_random_below(8.0f);
        y += battle_random_below(4.0f);
    }

    {
        BattleImageRegion* image = get_image(self->unkf8);
        float width = 1.1f * (self->unk104 * ((float)(u32)image->width * scale_x));
        float height = self->unk104 * (0.5f * (float)(u32)image->height * scale_y);
        float left = x - 0.5f * width;
        float top = y - 0.5f * height;
        float* uv = (float*)(cursor + 4);
        set_uv(uv, image->uv_start);
        cursor[5] = pack_position(left, top, 0xFFF442);
        float* uv2 = (float*)(cursor + 6);
        set_uv(uv2, image->uv_end);
        cursor[7] = pack_position(left + width, top + height, 0xFFF442);
        resident_packet_align_cursor((ResidentPacket*)packet, (u8*)(s32)(cursor + 8));
    }

    u16 image_address2 = g_battle->status->image_address;
    u16 palette_address2 = g_battle->status->palette_address;
    resident_packet_set_tex0_2((ResidentPacket*)packet, (((u64)palette_address2 << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)packet, (u64)image_address2 | 0x626C20000ULL | (u64)palette_address2 << 37);
    cursor = (s64*)resident_packet_reserve((ResidentPacket*)packet, 0xC);
    x -= 6.0f;
    y -= 6.0f;
    cursor[0] = self->unke8;
    cursor[1] = self->unkf0;
    cursor[2] = 0x256;
    cursor += 3;

    if (self->unkf8 == 0x3B)
    {
        u32* color2 = (u32*)cursor;
        cursor++;
        set_color(color2, make_color(opacity, 0xE2290));
    }
    else
    {
        u32* color2 = (u32*)cursor;
        cursor++;
        set_color(color2, make_color(opacity, 0x104480));
    }

    {
        BattleImageRegion* image = get_image(self->unkf8);
        float width = 1.1f * (self->unk104 * ((float)(u32)image->width * scale_x));
        float height = self->unk104 * (0.5f * (float)(u32)image->height * scale_y);
        float left = x - 0.5f * width;
        float top = y - 0.5f * height;
        set_uv((float*)cursor, image->uv_start);
        cursor[1] = pack_position(left, top, 0xFFF442);
        float* uv2 = (float*)(cursor + 2);
        set_uv(uv2, image->uv_end);
        cursor[3] = pack_position(left + width, top + height, 0xFFF442);
        resident_packet_align_cursor((ResidentPacket*)packet, (u8*)(s32)(cursor + 4));
    }

    self->unkbc[self->unkbf] = 1;
}

class Battle1F81B0Object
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
    u8 unke1[0x17];
    s32 unkf8;
    u8 unkfc[0x8];
    float unk104;
    float unk108;
    u8 unk10c;
};

/**
 * @brief Run the start banner of a versus battle: show the first image until the battle starts, then the second for
 *        a moment, each with the announcer's voice.
 */
void BattleVersusStart::update()
{
    Battle1F81B0Object* self = (Battle1F81B0Object*)this;
    BattleStatus* status = g_battle->status;
    float frame_ticks = g_battle->frame_ticks;
    u8 phase = status->phase;

    if (phase >= 5)
    {
        self->unk10c = 1;
        goto check_closing;
    }

    if (!(status->pause_flags & 9))
    {
        u8 step = self->unke0;

        switch (step)
        {
        case 0:
            self->unkb8 = 0.0f;
            self->unk104 = 0.0f;
            self->unk108 = 0.0f;
            self->unke0++;
            self->unkf8 = 0x3A;
        case 1:
            float elapsed = self->unk108 + frame_ticks;
            self->unk108 = elapsed;

            if (!(elapsed < 30.0f))
            {
                play_announcer_voice((Battle220840Object*)g_battle, 0);
                self->unk108 = 0.0f;
                self->unke0++;
            }

            break;
        case 2:
            float opacity = self->unkb8 + 0.2f * frame_ticks;
            self->unkb8 = opacity;

            if (!(opacity < 1.0f))
            {
                self->unkb8 = 1.0f;
            }

            float grown_scale = self->unk104 + 0.25f * frame_ticks;
            self->unk104 = grown_scale;

            if (!(grown_scale <= 2.2f))
            {
                self->unke0++;
            }

            break;
        case 3:
            float shrunk_scale = self->unk104 - 0.18f * frame_ticks;
            self->unk104 = shrunk_scale;

            if (shrunk_scale <= 1.9f)
            {
                self->unk104 = 1.9f;
                self->unke0++;
            }

            break;
        case 4:
            if (phase >= 3)
            {
                self->unke0 = step + 1;
            }

            break;
        case 5:
            self->unkb8 = 0.5f;
            self->unk104 = 7.6f;
            self->unk108 = 0.0f;
            self->unke0++;
            self->unkf8 = 0x3B;
            play_announcer_voice((Battle220840Object*)g_battle, 1);
            break;
        case 6:
            float opacity2 = self->unkb8 + 0.2f * frame_ticks;
            self->unkb8 = opacity2;

            if (!(opacity2 < 1.0f))
            {
                self->unkb8 = 1.0f;
            }

            float shrunk_scale2 = self->unk104 - 0.6f * frame_ticks;
            self->unk104 = shrunk_scale2;

            if (shrunk_scale2 <= 2.8f)
            {
                self->unk104 = 2.8f;
                self->unke0++;
            }

            break;
        default:
            float elapsed2 = self->unk108 + frame_ticks;
            self->unk108 = elapsed2;

            if (!(elapsed2 < 55.0f))
            {
                self->unk108 = 0.0f;
                self->unkb8 = 0.0f;
                self->unk10c = 1;
                self->unke0++;
            }

            break;
        }

    check_closing:

        if (self->unk10c != 0)
        {
            self->unkbe = 0;
            lib_object_detach_owner(self);
            self->func_slot10();
            return;
        }
    }

    if (!(self->unkb8 <= 0.0f))
    {
        build_versus_start_packet((Battle1F7840Owner*)self);
        self->unkbe = 1;
        return;
    }

    self->unkbe = 0;
}
