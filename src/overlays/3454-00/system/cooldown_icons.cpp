#include "overlays/3454-00/system/cooldown_icons.h"
#include "overlays/3454-00/system/packet_helpers.h"
#include "overlays/3454-00/system/screen_pass.h"
#include "overlays/3454-00/outside_functions.h"

struct Battle1FE120Object3;
struct Battle1FE6F0Object3;

extern u8 D_1B6060[4];
extern u8 D_1B6064[4];

struct Battle1FE120Object2
{
    u8 unk00[0x90];
    Battle1FE120Object3* unk90[2];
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
    float unkf8;
    float unkfc;
    float unk100;
    u8 unk104[0x4];
    float unk108[4];
    s32 unk118;
};

struct Battle1FE120Object3
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle1FE120Object4
{
    u32 unk00;
    u32 unk04;
    u16 unk08;
    u16 unk0a;
    u8 unk0c;
};

struct Battle1FE120Object
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    u32 unk18;
    float unk1c;
    float unk20[2];
    s64 unk28;
    float unk30[2];
    s64 unk38;
    u8 unk40[1];
};

/**
 * @brief Write a neutral colour with an alpha value and a texture Q of one.
 * @param out Vertex colour.
 * @param alpha Alpha.
 */
static inline void set_alpha(u32* out, float alpha)
{
    out[0] = ((u32)alpha << 24) | 0x808080;
    ((float*)out)[1] = 1.0f;
}

/**
 * @brief Draw an icon with a pulsing image over it for every command that is on cooldown. An icon blinks shortly
 * before its time is over.
 * @param self Cooldown icons.
 */
void draw_cooldown_icons(Battle1FE120Object2* self)
{
    self->unkbc[self->unkbf] = 0;
    Battle1FE120Object3* buffer = self->unk90[self->unkbf];
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    buffer->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)buffer, *(s64*)0x4ED330);
    float alpha = self->unkb8;
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    float x = (float)self->unk98 + (320.0f + self->unkf8) * scale_x;
    float y = (float)self->unk9c + 0.5f * (224.0f + self->unkfc) * scale_y;
    s32 phase = self->unk118 & 3;

    for (s32 i = 0; i < 3; i++)
    {
        if (self->unk108[i] > 0.0f && (self->unk108[i] >= 75.0f || phase < 2))
        {
            for (s32 j = 0; j < 2; j++)
            {
                s32 id;
                float level;

                if (j == 0)
                {
                    id = D_1B6064[i];
                    level = alpha;
                }
                else
                {
                    id = 0x4B;
                    level = self->unk100 * alpha;
                }

                void* bank = g_field_runtime;
                u16 page;
                u16 block;

                if (id < 0x22)
                {
                    page = 0;
                    block = 0x3FFC;
                }
                else
                {
                    page = 0x400;
                    block = 0x3FF8;
                }

                LibChunkData data;
                data.func_00456D60((LibResourceChunkHeader*)func_004650B0(bank, id));
                Battle1FE120Object4* image = (Battle1FE120Object4*)data.data;
                resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
                resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page | 0x622C10000ULL | (u64)block << 37 | (u64)image->unk0c << 56);
                Battle1FE120Object* packet = (Battle1FE120Object*)resident_packet_reserve((ResidentPacket*)buffer, 3);
                packet->unk00 = self->unke8;
                packet->unk08 = self->unkf0;
                packet->unk10 = 0x256;
                set_alpha((u32*)((s64*)packet + 3), 128.0f * level);
                float* uv = (float*)((s64*)packet + 4);
                set_uv(uv, image->unk00);
                packet->unk28 = pack_position(x, y, 0xFFF37F);
                float* uv2 = (float*)((s64*)packet + 6);
                set_uv(uv2, image->unk04);
                packet->unk38 = pack_position(x + (float)(u32)image->unk08 * scale_x, y + 0.5f * (float)(u32)image->unk0a * scale_y, 0xFFF37F);
                resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)packet->unk40);
            }
        }

        x += 42.0f * scale_x;
    }

    self->unkbc[self->unkbf] = 1;
}

struct Battle1FE6F0Object2Bits2c
{
    u8 bit0 : 4;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle1FE6F0Object2
{
    u8 unk00[0x2C];
    union
    {
    u8 unk2c;
    Battle1FE6F0Object2Bits2c unk2c_bits;
    };
    u8 unk2d[0x2B];
    float unk58;
    u8 unk5c[0xC];
    Battle1FE6F0Object3* unk68;
};

struct Battle1FE6F0Object3Bits7
{
    u8 bit0 : 3;
    u8 bit3 : 3;
    u8 bit6 : 2;
};

struct Battle1FE6F0Object3
{
    u8 unk00[0x2];
    u8 unk02;
    u8 unk03[0x4];
    union
    {
    u8 unk07;
    Battle1FE6F0Object3Bits7 unk07_bits;
    };
};

/**
 * @brief Negate a value.
 * @param value Value.
 * @return The opposite.
 */
static inline bool is_not(bool value)
{
    return !value;
}

/** @brief Count the cooldowns down, free a command when its time is over, and slide the icons in and out. */
void BattleCooldownIcons::update()
{
    if (!(((Battle1FE6F0Object2*)g_battle)->unk68->unk02 & 0x29))
    {
        float frame_ticks = ((Battle1FE6F0Object2*)g_battle)->unk58;
        s32 frames = (s32)frame_ticks;

        for (s32 j = 0; j < 3; j++)
        {
            float time_left = times_left[j];

            if (D_1B6060[j] & ((Battle1FE6F0Object2*)g_battle)->unk68->unk07_bits.bit3 && time_left <= 0.0f)
            {
                time_left = 270.0f;
            }

            // TODO: the volatile read is only there to make the pointer load again; I haven't found the original reason.
            if (!(time_left <= 0.0f) && !((*(Battle1FE6F0Object2* volatile*)&((Battle1FE6F0Object2*)g_battle))->unk68->unk02 & 0x33))
            {
                time_left -= frame_ticks;

                if (time_left <= 0.0f)
                {
                    ((Battle1FE6F0Object2*)g_battle)->unk68->unk07_bits.bit3 &= ~D_1B6060[j];
                    time_left = 0.0f;
                }
            }

            times_left[j] = time_left;
        }

        bool has_cooldown = 0;

        for (s32 i = 0; i < 3; i++)
        {
            if (!is_not(times_left[i] > 0.0f))
            {
                has_cooldown = 1;
                break;
            }
        }

        if (!has_cooldown || is_closing != 0)
        {
            slide_x = approach_over_time(this, 5.0f, slide_x, -450.0f);
        }
        else
        {
            slide_x = approach_over_time(this, 5.0f, slide_x, -298.0f);
        }

        if (((Battle1FE6F0Object2*)g_battle)->unk2c_bits.bit4 != 0)
        {
            slide_y = approach_over_time(this, 5.0f, slide_y, 25.0f);
        }
        else
        {
            slide_y = approach_over_time(this, 5.0f, slide_y, 64.0f);
        }

        if (is_closing != 0 && slide_x <= -450.0f)
        {
            is_packet_ready = 0;
            lib_object_detach_owner(this);
            destroy();
            return;
        }

        if (slide_x <= -450.0f)
        {
            opacity = 0.0f;
        }
        else
        {
            opacity = 1.0f;
            blink_frames += frames;
        }

        switch (pulse_step)
        {
        case 0:
            float lowered_level = overlay_opacity - 0.085f * frame_ticks;
            overlay_opacity = lowered_level;

            if (lowered_level <= 0.3f)
            {
                overlay_opacity = 0.3f;
                pulse_step++;
            }

            break;
        case 1:
            float low_time = pulse_time + frame_ticks;
            pulse_time = low_time;

            if (!(low_time <= 25.0f))
            {
                pulse_time = 0.0f;
                pulse_step++;
            }

            break;
        case 2:
            float raised_level = overlay_opacity + 0.085f * frame_ticks;
            overlay_opacity = raised_level;

            if (!(raised_level < 1.0f))
            {
                overlay_opacity = 1.0f;
                pulse_step++;
            }

            break;
        default:
            float high_time = pulse_time + frame_ticks;
            pulse_time = high_time;

            if (!(high_time <= 10.0f))
            {
                pulse_time = 0.0f;
                pulse_step = 0;
            }

            break;
        }
    }

    if (!(opacity <= 0.0f))
    {
        draw_cooldown_icons((Battle1FE120Object2*)this);
        is_packet_ready = 1;
        return;
    }

    is_packet_ready = 0;
}

struct Battle1FEB00Object2
{
    s32 unk00;
    s32 unk04;
    u8 unk08[0xD];
    s8 unk15;
    u8 unk16[0x2];
    s32 unk18;
    u8 unk1c[0x49];
    s8 unk65;
    u8 unk66[0x6];
    s16 unk6c;
    u8 unk6e[0x22];
    LibPacketBuffer* unk90[2];
    u8 unk98[0x20];
    float unkb8;
    u8 unkbc[0x2];
    s8 unkbe;
    u8 unkbf[0x11];
    s32 unkd0;
    u8 unkd4[0xC];
    s8 unke0;
    s8 unke1;
    s8 unke2;
    s8 unke3;
    u8 unke4[0x4];
    u8 unke8[16];
    float unkf8;
    float unkfc;
    float unk100;
    s32 unk104;
    s32 unk108;
    s32 unk10c;
    s32 unk110;
    s32 unk114;
    s32 unk118;
    s8 unk11c;
};

/** @brief Create the packets and place the icons outside of the screen. */
BattleCooldownIcons::BattleCooldownIcons() : BattleScreenCallbackPass(1)
{
    Battle1FEB00Object2* self = (Battle1FEB00Object2*)this;
    type_id = 0x4007;
    self->unke0 = 0;
    self->unke1 = 0;
    self->unke2 = 0;
    self->unke3 = 0;

    create_packets(self->unk90, 0x5C);
    self->unkb8 = 1.0f;
    self->unkbe = 0;
    self->unk11c = 0;
    init_sprite_tag((GsGifTag*)self->unke8);
    self->unkf8 = -450.0f;
    self->unkfc = 64.0f;
    self->unk100 = 1.0f;
    self->unk104 = 0;
    self->unk108 = 0;
    self->unk10c = 0;
    self->unk110 = 0;
    self->unk118 = 0;
    self->unk114 = 0;
}
