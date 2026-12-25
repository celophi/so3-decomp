#include "overlays/3454-00/interface/screen_mask.h"
#include "overlays/3454-00/system/screen_pass.h"
#include "overlays/3454-00/outside_functions.h"

struct Battle24F760Object;
struct Battle24F760Object2;
struct Battle24F760Object3;

struct Battle24F760Object3
{
    u8 unk00[0x90];
    Battle24F760Object* unk90[10];
    float unkb8;
    s8 unkbc[36];
    s32 unke0;
    u8 unke4[0x20];
    Battle24F760Object2* unk104;
    s32 unk108;
    s32 unk10c;
    s32 unk110;
    s32 unk114;
    u32 unk118;
};

struct Battle24F760Object
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle24F760Object4
{
    u8 unk00[0x20];
};

struct Battle24F760Object5
{
    u8 unk00[0x20];
};

struct Battle24F760Object2
{
    Battle24F760Object4 unk00[1];
    Battle24F760Object5 unk20[1];
};

/**
 * @brief Build the packet that covers the viewport with the current color, in columns 32 pixels wide.
 * @param self Screen fade.
 * @param buffer_index Which of the two packets to build.
 */
void build_screen_fade_packet(Battle24F760Object3* self, s32 buffer_index)
{
    self->unkbc[buffer_index] = 0;
    Battle24F760Object* packet = self->unk90[buffer_index];
    packet->unk08 = packet->unk00 + 0x40;
    packet->unk0c = packet->unk08;
    packet->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)packet, g_blend_mode_alphas[self->unke0]);
    Battle24F760Object2* left = self->unk104;
    s32 top = self->unk108;
    s32 bottom = self->unk110;
    s32 width = self->unk10c - (s32)left;
    s32 column_count = width >> 5;
    column_count = width < 0 ? (width + 0x1F) >> 5 : column_count;

    for (s32 i = 0; i < column_count; i++)
    {
        resident_packet_add_rectangle((ResidentPacket*)packet, (s32)&left->unk00[i], top, (s32)&left->unk20[i], bottom, self->unk114,
                                      (self->unk118 & 0xFFFFFF) | (u32)((float)(self->unk118 >> 0x18) * self->unkb8) << 0x18);
    }

    self->unkbc[buffer_index] = 1;
}

struct Battle24F900Flags
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

class Battle24F900Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0xBA];
    u8 unkbe;
    u8 unkbf;
    u8 unkc0[0x24];
    u32 unke4;
    u32 unke8;
    u8 unkec;
    u8 unked[0x3];
    float unkf0;
    float unkf4;
    float unkf8;
    float unkfc;
    float unk100;
    u8 unk104[0x14];
    u32 unk118;
    float unk11c;
    u8 unk120;
    u8 unk121[0x3];
    u8 unk124;
    u8 unk125[0x1];
    Battle24F900Flags unk126;
};

/**
 * @brief Return the battle state bits that pause a kind of effect.
 * @param kind Kind of effect.
 * @return Bits to test.
 */
static inline s32 get_pause_mask(u8 kind)
{
    if (kind == 2)
    {
        return 8;
    }

    if (kind == 0)
    {
        return 0;
    }

    return 0xB;
}

/**
 * @brief Blend two colors by the elapsed part of a duration.
 * @param color Receives the blend; must be 0 before the call.
 * @param first Color at the start.
 * @param second Color at the end.
 * @param time Elapsed time.
 * @param duration Duration.
 */
static inline void blend_colors(u32& color, const u32& first, const u32& second, float time, float duration)
{
    for (s32 i = 0; i < 4; i++)
    {
        s32 from = (first >> (i * 8)) & 0xFF;
        s32 to = (second >> (i * 8)) & 0xFF;
        color |= (s32)(from + time * (to - from) / duration) << (i * 8);
    }
}

/** @brief Wait, fade in, hold, fade out and wait again, then keep the last color until the fade is closed. */
void BattleScreenFade::update()
{
    Battle24F900Object2* self = (Battle24F900Object2*)this;
    u32 color = 0;
    u8 kind = self->unk124;
    float ticks = g_battle->frame_ticks;

    if (kind == 4 && g_battle->status->phase >= 7)
    {
        self->unk126.bit0 = 1;
    }

    s32 mask = get_pause_mask(kind);

    if (!(mask & g_battle->status->pause_flags))
    {
        switch (self->unk120)
        {
        case 0:
            self->unk11c += ticks;

            if (self->unkf0 <= self->unk11c)
            {
                self->unk11c = 0.0f;
                self->unkbe = 1;

                if (self->unkec != 0)
                {
                    if (!(self->unkfc <= 0.0f))
                    {
                        self->unk120 += 2;
                    }
                    else
                    {
                        self->unk120 += 3;
                    }
                }
                else
                {
                    self->unk120++;
                }
            }

            break;
        case 1:
            blend_colors(color, self->unke4, self->unke8, self->unk11c, self->unkf4);
            self->unk118 = color;
            self->unk11c += ticks;

            if (self->unkf4 <= self->unk11c)
            {
                self->unk11c = 0.0f;
                self->unk118 = self->unke8;
                self->unk120++;
            }

            break;
        case 2:
            self->unk11c += ticks;

            if (self->unk126.bit1 || (self->unkfc <= self->unk11c && !(self->unkfc < 0.0f)))
            {
                self->unk11c = 0.0f;

                if (!(self->unkf8 <= 0.0f))
                {
                    self->unk120++;
                }
                else if (!(self->unk100 <= 0.0f))
                {
                    self->unk120 += 2;
                }
                else
                {
                    self->unk120 += 3;
                }
            }

            break;
        case 3:
            self->unk11c += ticks;

            if (self->unkf8 <= self->unk11c)
            {
                self->unk118 = self->unke4;
                self->unk11c = 0.0f;

                if (!(self->unk100 <= 0.0f))
                {
                    self->unk120++;
                }
                else
                {
                    self->unk120 += 2;
                }
            }
            else
            {
                blend_colors(color, self->unke8, self->unke4, self->unk11c, self->unkf8);
                self->unk118 = color;
            }

            break;
        case 4:
            self->unk11c += ticks;

            if (self->unk100 <= self->unk11c)
            {
                self->unk11c = 0.0f;
                self->unk120++;
            }

            break;
        default:
        {
            s32 is_done = 1;
            self->unk126.bit2 = is_done;

            if (self->unk126.bit3)
            {
                self->unk126.bit0 = is_done;
            }

            break;
        }
        }
    }

    if (self->unk126.bit0)
    {
        self->unkbe = 0;
        func_004D65C0(self);
        self->func_slot10();
        return;
    }

    if (self->unkbe != 0)
    {
        build_screen_fade_packet((Battle24F760Object3*)self, self->unkbf);
    }
}

struct Battle24FE90ObjectBits126
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle24FE90Object
{
    u8 unk00[0xB8];
    float unkb8;
    u8 unkbc[0x2];
    s8 unkbe;
    u8 unkbf[0x21];
    u8 unke0[4];
    s32 unke4;
    u8 unke8[0x1C];
    s32 unk104;
    s32 unk108;
    s32 unk10c;
    s32 unk110;
    s32 unk114;
    s32 unk118;
    s32 unk11c;
    s8 unk120;
    s8 unk121;
    s8 unk122;
    s8 unk123;
    s8 unk124;
    s8 unk125;
    union
    {
    u8 unk126;
    Battle24FE90ObjectBits126 unk126_bits;
    };
};

s32 memcpy_guess(s32 value0, s32 value1, s32 value2);

/**
 * @brief Create the packets of a screen fade and start it over the whole viewport.
 * @param self Screen fade.
 * @return 1, or 0 if there was no memory for the packets.
 */
s32 set_up_screen_fade(Battle24FE90Object* self, void* object, s32 value, u16 value2)
{
    if (!(create_screen_packets((BattleScreenCallbackPass*)self, 0xA8) & 0xFF))
    {
        return 0;
    }

    self->unk120 = 0;
    self->unk121 = 0;
    self->unk122 = 0;
    self->unk123 = 0;
    memcpy_guess((s32)self->unke0, (s32)object, 0x24);
    s32 state = value2 & 0xFF;
    s32 width = g_battle->viewport_left;
    width = g_battle->viewport_right - width;
    s32 height = g_battle->viewport_top;
    height = g_battle->viewport_bottom - height;
    self->unk104 = 0;
    self->unk108 = 0;
    self->unk10c = width;
    self->unk110 = height;
    self->unk114 = value;
    self->unk118 = self->unke4;
    self->unk11c = 0;
    self->unkb8 = 1.0f;
    self->unkbe = 0;
    self->unk126_bits.bit0 = 0;
    self->unk126_bits.bit1 = 0;
    self->unk126_bits.bit2 = 0;
    self->unk126_bits.bit3 = 0;
    self->unk124 = value2;

    if (state != 3)
    {
        if (state == 4)
        {
            goto block_6;
        }
    }
    else
    {
    block_6:
        self->unk125 = 9;
    }

    return 1;
}

struct Battle24FFF0Object
{
    s32 unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x62];
    s32 unkd0;
    u8 unkd4[0x30];
    s32 unk104;
    s32 unk108;
    s32 unk10c;
    s32 unk110;
    u8 unk114[0x11];
    s8 unk125;
};

/** @brief Start without a color, drawn in bucket 10. */
BattleScreenFade::BattleScreenFade()
{
    bottom = 0;
    right = 0;
    top = 0;
    left = 0;
    draw_bucket_index = 10;
    type_id = 0x4001;
}
