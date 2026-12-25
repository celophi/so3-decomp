#include "overlays/3454-00/system/bonus_gauge.h"
#include "overlays/3454-00/system/packet_helpers.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"

struct Battle20CBC0Object4;

extern u16 D_1B6028[4];
extern float D_3DC0C0[];

struct Battle209590Sprite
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
};

/**
 * @brief Get an image's size.
 * @param index Image.
 * @param width Receives the width.
 * @param height Receives the height.
 */
static inline void get_size(s32 index, float& width, float& height)
{
    BattleImageRegion* images = (BattleImageRegion*)g_battle->status->image_table->unk04;
    width = (float)(u32)((BattleImageRegion*)((u8*)images + index * sizeof(BattleImageRegion)))->width;
    height = (float)(u32)((BattleImageRegion*)((u8*)images + index * sizeof(BattleImageRegion)))->height;
}

/**
 * @brief Draw the glowing message of three images that appears when a full bonus gauge drops.
 * @param self Bonus gauge.
 * @param buffer Packet to write to.
 * TODO: My guess is that the message says that the bonus was broken.
 */
void draw_gauge_break_message(BattleBonusGauge* self, s32 buffer)
{
    BattleStatus* texture = g_battle->status;
    u16 page = texture->image_address;
    u16 block = texture->palette_address;
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page | 0x626C20000ULL | (u64)block << 37);
    Battle209590Sprite* packet = (Battle209590Sprite*)resident_packet_reserve((ResidentPacket*)buffer, 9);
    float level = self->opacity * self->break_message_opacity;
    float scale_x = self->area_scale_x;
    float scale_y = self->area_scale_y;
    float x = (float)self->viewport_left + scale_x * (320.0f + (self->break_message_x + self->break_message_slide));
    float y = (float)self->viewport_top + 0.5f * (224.0f + self->break_message_y) * scale_y;

    float width = 0.0f;

    for (s32 i = 0; i < 3; i++)
    {
        float image_width;
        float image_height;
        get_size(D_1B6028[i], image_width, image_height);
        width += image_width;
    }

    x -= 0.5f * (1.15f * width * scale_x);

    for (s32 i = 0; i < 3; i++)
    {
        packet->unk00 = self->sprite_tag;
        packet->unk08 = self->unk2520;
        packet->unk10 = 0x256;
        u32 color = ((u32)(128.0f * level) << 24) | 0x144C80;
        u32* out = &packet->unk18;
        float factor = 0.84f + 0.28f * func_004CC690(self->break_message_phase);
        u32 shade = color;
        scale_rgb_in_place(shade, factor);
        out[0] = shade;
        ((float*)out)[1] = 1.0f;
        BattleImageRegion* image = get_image(D_1B6028[i]);
        float image_width = 1.15f * ((float)(u32)image->width * scale_x);
        float image_height = 1.1f * (0.5f * (float)(u32)image->height * scale_y);
        x += scale_x * D_3DC0C0[i];
        float* uv = (float*)((s64*)packet + 4);
        set_uv(uv, image->uv_start);
        packet->unk28 = pack_position(x, y, 0xFFF2B7);
        float* uv2 = (float*)((s64*)packet + 6);
        set_uv(uv2, image->uv_end);
        packet->unk38 = pack_position(x + image_width, y + image_height, 0xFFF2B7);
        x += image_width;
        packet++;
    }

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)packet);
}

/**
 * @brief Pack a sprite corner in fixed point, vertical position first.
 * @param x Horizontal position in sixteenths of a pixel.
 * @param y Vertical position in sixteenths of a pixel.
 * @param depth Depth value.
 * @return Packed fixed-point position.
 */
static inline s64 pack_fixed_position_yx(s32 x, s32 y, s32 depth)
{
    return (s64)y << 16 | (s64)x | (s64)depth << 32;
}

/**
 * @brief Combine an alpha that is already in place with a color.
 * @param level Alpha in the top byte.
 * @param rgb Packed color without alpha.
 * @return Packed color.
 */
static inline u32 join_color(u32 level, u32 rgb)
{
    return level | rgb;
}

/**
 * @brief Draw the bonus rate in percent. Below it stands the count that a victory with a full gauge raises.
 * @param self Bonus gauge.
 * @param buffer Packet to write to.
 */
void draw_bonus_rate(BattleBonusGauge* self, s32 buffer)
{
    u16 page = g_battle->status->image_address;
    u16 block = g_battle->status->palette_address;
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page | 0x626C20000ULL | (u64)block << 37);
    s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 0x1E);
    float alpha = self->opacity;
    float scale_x = self->area_scale_x;
    float scale_y = self->area_scale_y;
    float x = (float)self->viewport_left + scale_x * (320.0f + (self->rate_x + self->slide_x));
    float y = (float)self->viewport_top + 0.5f * (224.0f + self->rate_y) * scale_y;
    bool chained = func_003F5CC0(g_battle->bonus_values) >= 1;
    packet[0] = self->shaded_quad_tag;
    packet[1] = self->unk2500;
    float bar_height;

    if (chained)
    {
        bar_height = 65.0f;
    }
    else
    {
        bar_height = 20.0f;
    }

    packet[2] = 0x24C;
    u32 dark = scale_alpha(0xD0F460, alpha);
    float height = scale_y * bar_height;
    *(u32*)(packet + 3) = dark;
    u32* out;
    s64 top = (s64)(s32)(16.0f * (y - 0.5f * height)) << 16;
    s64 left = (s32)(16.0f * (x - 130.0f * scale_x));
    packet[4] = left | top | (s64)0xFFF2B7 << 32;
    u32 light = scale_alpha(0x70682800, alpha);
    *(u32*)(packet + 5) = light;
    packet[6] = (s64)(s32)(16.0f * x) | top | (s64)0xFFF2B7 << 32;
    *(u32*)(packet + 7) = dark;
    packet[8] = pack_fixed_position_yx((s32)(16.0f * (x - 158.0f * scale_x)), (s32)(16.0f * y), 0xFFF2B7);
    *(u32*)(packet + 9) = light;
    packet[10] = pack_fixed_position((s32)(16.0f * x), (s32)(16.0f * y), 0xFFF2B7);
    packet[11] = 0;
    packet[12] = self->sprite_tag;
    packet[13] = self->unk2520;
    packet[14] = 0x256;
    out = (u32*)(packet + 15);
    u32 level = (u32)(128.0f * alpha) << 24;
    set_color(out, level | 0x806848);
    x -= 78.0f * scale_x;
    y += scale_y;
    float base_x = x;

    {
        BattleImageRegion* image = get_image(62);
        float width = 1.05f * ((float)(u32)image->width * scale_x);
        float height = 1.05f * (0.5f * (float)(u32)image->height * scale_y);
        x -= 0.5f * width;
        y -= 0.5f * height;
        float* uv = (float*)(packet + 16);
        set_uv(uv, image->uv_start);
        packet[17] = pack_position(x, y, 0xFFF2B7);
        float* uv2 = (float*)(packet + 18);
        set_uv(uv2, image->uv_end);
        packet[19] = pack_position(x + width, y + height, 0xFFF2B7);
    }

    BattleState* manager = g_battle;
    s32 count = (manager->status->bonus_rate_key & 0xFF00) >> 8 == ((manager->status->encoded_bonus_rate ^ manager->status->bonus_rate_key) & 0xFF)
                    ? (manager->status->encoded_bonus_rate ^ g_battle->status->bonus_rate_key) - 0x27
                    : 0;
    u32 color;

    if (count <= 0)
    {
        float glow = 0.8f + 0.2f * func_004CC690(self->empty_rate_phase);
        color = (u32)(72.0f * glow) << 16 | ((u32)(128.0f * glow) | (u32)(64.0f * glow) << 8) | 0x80000000;
    }
    else if (!(self->rate_time < 0.8f * self->rate_interval) || count <= 20)
    {
        if ((self->blink_frames & 3) >= 2)
        {
            color = 0x80808080;
        }
        else
        {
            color = 0x80106060;
        }

        if (count <= 20)
        {
            color &= 0xFF00FFFF;
        }
    }
    else
    {
        color = 0x80808080;
    }

    x += 20.0f * scale_x;
    y -= 11.0f * scale_y;
    packet[20] = self->sprite_tag;
    packet[21] = self->unk2520;
    packet[22] = 0x256;
    out = (u32*)(packet + 23);
    color = scale_alpha(color, alpha);
    set_color(out, color);

    {
        BattleImageRegion* image = get_image(30);
        float width = (float)(u32)image->width * scale_x;
        float height = 1.1f * (0.5f * (float)(u32)image->height * scale_y);
        float top = y + 2.0f * scale_y;
        float* uv = (float*)(packet + 24);
        set_uv(uv, image->uv_start);
        packet[25] = pack_position(x, top, 0xFFF2B7);
        float* uv2 = (float*)(packet + 26);
        set_uv(uv2, image->uv_end);
        packet[27] = pack_position(x + width, top + height, 0xFFF2B7);
    }

    x -= scale_x;
    packet += 28;
    char text[4];
    func_0010D710(text, count, 0, 0x20);

    for (s32 i = func_0013CA60(text) - 1; i >= 0; i--)
    {
        packet[0] = self->sprite_tag;
        packet[1] = self->unk2520;
        packet[2] = 0x256;
        set_color((u32*)(packet + 3), color);
        const float top = y;
        BattleImageRegion* image = get_image(text[i] - 0x1C);
        float width = 1.25f * ((float)(u32)image->width * scale_x);
        float height = 1.1f * (0.5f * (float)(u32)image->height * scale_y);
        x -= width - 2.0f;
        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = pack_position(x, top, 0xFFF2B7);
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        packet[7] = pack_position(x + width, top + height, 0xFFF2B7);
        packet += 8;
    }

    if (chained)
    {
        packet[0] = self->sprite_tag;
        packet[1] = self->unk2520;
        packet[2] = 0x256;
        set_color((u32*)(packet + 3), level | 0x308080);
        y -= 5.0f * scale_y;
        BattleImageRegion* image = get_image(63);
        float width = 1.05f * ((float)(u32)image->width * scale_x);
        float height = 1.05f * (0.5f * (float)(u32)image->height * scale_y);
        base_x -= 0.5f * width;
        y -= 0.5f * height;
        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = pack_position(base_x, y, 0xFFF2B7);
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        packet[7] = pack_position(base_x + width, y + height, 0xFFF2B7);
        packet += 8;
        char chain_text[4];
        func_0010D710(chain_text, func_003F5CC0(g_battle->bonus_values), 0, 0x20);
        s32 length = func_0013CA60(chain_text);
        base_x += 39.0f * scale_x;
        y -= 15.5f * scale_y;

        for (s32 i = length - 1; i >= 0; i--)
        {
            packet[0] = self->sprite_tag;
            packet[1] = self->unk2520;
            packet[2] = 0x256;
            set_color((u32*)(packet + 3), join_color(level, 0x808080));
            const float top = y;
            BattleImageRegion* image = get_image(chain_text[i] - 0xB);
            float width = 1.08f * ((float)(u32)image->width * scale_x);
            float height = 1.08f * (0.5f * (float)(u32)image->height * scale_y);
            base_x -= width - 1.0f;
            float* uv = (float*)(packet + 4);
            set_uv(uv, image->uv_start);
            packet[5] = pack_position(base_x, top, 0xFFF2B7);
            float* uv2 = (float*)(packet + 6);
            set_uv(uv2, image->uv_end);
            packet[7] = pack_position(base_x + width, top + height, 0xFFF2B7);
            packet += 8;
        }
    }

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)packet);
}

struct BattleGaugeParticle
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    u32 unk20;
    u8 unk24;
    u8 unk25[0x3];
};

struct Battle20B1D0Object3
{
    u8 unk00[0xA8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    u8 unkbc[0x28];
    BattleGaugeParticle unke4[230];
    u8 unk24d4[0x4];
    s64 unk24d8;
    s64 unk24e0;
    s64 unk24e8;
    s64 unk24f0;
};

struct Battle20B1D0Object
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    s32 unk18;
    u8 unk1c[0x4];
    s64 unk20;
    s64 unk28;
    s64 unk30;
    s64 unk38;
};

/**
 * @brief Turn a point around a centre.
 * @param rotation Cosine in z and sine in w.
 * @param center_x Centre X.
 * @param center_y Centre Y.
 * @param x X from the centre.
 * @param y Y from the centre.
 * @param px Receives X.
 * @param py Receives Y.
 */
// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
static inline void rotate_point(const FieldVec4A& rotation, float center_x, float center_y, float x, float y, float& px, float& py)
{
    px = center_x + (rotation.z * x - rotation.w * y);
    py = center_y + (rotation.w * x + rotation.z * y);
}

/**
 * @brief Move and fade the particles that fall from the bar, and draw them as triangles and points.
 * @param self Bonus gauge.
 * @param buffer Packet to write to.
 */
void draw_gauge_particles(Battle20B1D0Object3* self, s32 buffer)
{
    float alpha = self->unkb8;

    if (!(alpha <= 0.0f))
    {
        Battle20B1D0Object* packet = (Battle20B1D0Object*)resident_packet_reserve((ResidentPacket*)buffer, 690);
        float step = g_battle->frame_ticks;
        s32 fade = (s32)step * 2;
        BattleGaugeParticle* entry = self->unke4;

        for (s32 i = 0; i < 230; i++, entry++)
        {
            u32 color = entry->unk20;
            s32 level = (color & 0xFF000000) >> 0x18;

            if (level > 0)
            {
                if (!(g_battle->status->pause_flags & 0x29))
                {
                    level -= fade;

                    if (level <= 0)
                    {
                        level = 0;
                    }

                    entry->unk20 = (color & 0xFFFFFF) | (level << 0x18);
                    entry->unk00 += entry->unk10 * step;
                    entry->unk04 += entry->unk14 * step;
                    entry->unk14 += 0.08f;
                    entry->unk10 *= 0.98f;
                    entry->unk18 += entry->unk1c * step;
                }

                if (entry->unk24 != 0)
                {
                    FieldVec4A rotation;
                    float width, full, x, y, height, center_x, center_y, px, py;
                    func_004CC2D0(entry->unk18, &rotation);
                    width = entry->unk08;
                    full = entry->unk0c;
                    x = entry->unk00;
                    y = entry->unk04;
                    height = 0.5f * full;
                    center_x = x + 0.5f * width * self->unka8;
                    center_y = y + 0.5f * height * self->unkac;
                    packet->unk00 = self->unk24e8;
                    packet->unk08 = self->unk24f0;
                    packet->unk10 = 0x24B;
                    packet->unk18 = (entry->unk20 & 0xFFFFFF) | ((u32)((float)(entry->unk20 >> 0x18) * alpha) << 0x18);
                    px = center_x + (rotation.z * (x - center_x) - rotation.w * (y - center_y));
                    py = center_y + (rotation.w * (x - center_x) + rotation.z * (y - center_y));
                    packet->unk20 = pack_position(px, py, 0xFFF2B7);
                    px = center_x + (rotation.z * (x + width - center_x) - rotation.w * (y + height - center_y));
                    py = center_y + (rotation.w * (x + width - center_x) + rotation.z * (y + height - center_y));
                    packet->unk28 = pack_position(px, py, 0xFFF2B7);
                    px = center_x + (rotation.z * (x - center_x) - rotation.w * (y + full - center_y));
                    py = center_y + (rotation.w * (x - center_x) + rotation.z * (y + full - center_y));
                    packet->unk30 = pack_position(px, py, 0xFFF2B7);
                    packet->unk38 = 0;
                    packet = (Battle20B1D0Object*)((u8*)packet + 0x40);
                }
                else
                {
                    packet->unk00 = self->unk24d8;
                    packet->unk08 = self->unk24e0;
                    packet->unk10 = 0x248;
                    packet->unk18 = (entry->unk20 & 0xFFFFFF) | ((u32)((float)(entry->unk20 >> 0x18) * alpha) << 0x18);
                    packet->unk20 = pack_position(entry->unk00, entry->unk04, 0xFFF2B7);
                    packet->unk28 = 0;
                    packet = (Battle20B1D0Object*)((u8*)packet + 0x30);
                }
            }
        }

        resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)packet);
    }
}
#pragma pop

struct Battle20B6C0Object2
{
    u8 unk00[0xA8];
    float unka8;
    float unkac;
    u8 unkb0[0x34];
    u8 unke4[9340];
    float unk2560;
    float unk2564;
};

struct Battle20B6C0Object
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    s32 unk20;
    s8 unk24;
    u8 unk25[0x3];
};

/**
 * @brief Start particles at the top of the bar, in free entries.
 * @param self Bonus gauge.
 * @param count Number of particles to start.
 */
// TODO: this one only matches with level 4 and inline depth 7; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
void start_gauge_particles(Battle20B6C0Object2* self, s32 count)
{
    Battle20B6C0Object* particle = (Battle20B6C0Object*)self->unke4;
    s32 started = 0;
    s32 index = 0;

    do
    {
        if (!(particle->unk20 & 0xFF000000))
        {
            if (((battle_random() & 0xFFFF) < 0x3E80) != 0)
            {
                particle->unk00 = self->unk2560 + self->unka8 * (6.0f * battle_random_fraction());
                particle->unk04 = self->unk2564;
                particle->unk08 = self->unka8 * (4.0f + 8.0f * battle_random_fraction());
                particle->unk0c = self->unkac * (4.0f + 8.0f * battle_random_fraction());
                particle->unk18 = 2.0f * battle_random_fraction();
                particle->unk1c = 0.4f - 0.8f * battle_random_fraction();
                particle->unk20 = (battle_random() & 0x1F) + 0x60 << 0x18 | 0xECF4FF;
                particle->unk24 = 1;
            }
            else
            {
                particle->unk00 = self->unk2560 + self->unka8 * (6.0f * battle_random_fraction());
                particle->unk04 = self->unk2564;
                particle->unk20 = (battle_random() & 0x1F) << 8 | 0x80E0F0FF;
                particle->unk24 = 0;
            }

            started++;
            particle->unk10 = 6.0f * battle_random_fraction() - 3.0f;
            particle->unk14 = -2.8f * battle_random_fraction();

            if (started < count)
            {
                goto block_7;
            }

            break;
        }

    block_7:
        index++;
        particle++;
    } while (index < 230);
}
#pragma pop

struct Battle20BC20OwnerBits2598
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle20BC20Owner
{
    u8 unk00[0x98];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    u8 unkbc[0x243C];
    s64 unk24f8;
    s64 unk2500;
    s64 unk2508;
    s64 unk2510;
    s64 unk2518;
    s64 unk2520;
    s32 unk2528;
    u8 unk252c[0x8];
    s32 unk2534;
    u8 unk2538[0x10];
    float unk2548;
    u8 unk254c[0x4];
    float unk2550;
    float unk2554;
    u8 unk2558[0x8];
    float unk2560;
    float unk2564;
    u8 unk2568[0x30];
    Battle20BC20OwnerBits2598 unk2598;
};

struct Battle20BC20Gradient
{
    u32 unk00;
    u32 unk04;
};

extern Battle20BC20Gradient D_3DC0A0[];

struct Battle20BC20Corner
{
    u32 color;
    float q;
    s64 position;
};

struct Battle20BC20Bar
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    u32 unk18;
    u32 unk1c;
    s64 unk20[4];
    s64 unk40;
    s64 unk48;
    s64 unk50;
    Battle20BC20Corner unk58[4];
    s64 unk98;
};

struct Battle20BC20Sprite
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
};

/**
 * @brief Draw the bar of the bonus gauge. A full bar changes its color and shows an extra image.
 * @param self Bonus gauge.
 * @param buffer Packet to write to.
 */
void draw_bonus_bar(Battle20BC20Owner* self, s32 buffer)
{
    BattleStatus* texture = g_battle->status;
    u16 page = texture->image_address;
    u16 block = texture->palette_address;
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page | 0x626C20000ULL | (u64)block << 37);
    Battle20BC20Bar* bar = (Battle20BC20Bar*)resident_packet_reserve((ResidentPacket*)buffer, 9);
    float alpha = self->unkb8;
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    s32 x = (float)self->unk98 + (320.0f + self->unk2550) * scale_x;
    s32 y = (float)self->unk9c + 0.5f * (224.0f + self->unk2554) * scale_y;
    bar->unk00 = self->unk2508;
    bar->unk08 = self->unk2510;
    bar->unk10 = 0x24C;

    bar->unk18 = ((u32)(88.0f * alpha) << 24) | 0x61004;
    s64 bottom;
    s64 row = y << 4;
    s64 column = x << 4;
    s64 right;
    bar->unk20[0] = column | row << 16 | (s64)0xFFF2B7 << 32;
    right = (s32)(16.0f * ((float)x + 13.0f * scale_x));
    bottom = (s64)(s32)(16.0f * ((float)y + 112.0f * scale_y)) << 16;
    bar->unk20[1] = right | row << 16 | (s64)0xFFF2B7 << 32;
    bar->unk20[2] = column | bottom | (s64)0xFFF2B7 << 32;
    bar->unk20[3] = right | bottom | (s64)0xFFF2B7 << 32;
    s32 left = (float)x + 4.0f * scale_x;
    s32 top = (float)y + scale_y;
    bar->unk40 = self->unk24f8;
    bar->unk48 = self->unk2500;
    s32 amount = self->unk2534;
    s32 height = 110.0f * (float)amount / 6400.0f;
    s32 first = 0;

    if (self->unk2598.bit2)
    {
        first = 2;
    }

    u32 colors[2];

    for (s32 i = first; i < first + 2; i++)
    {
        colors[i - first] = 0x80000000;
        // TODO: This self copy only keeps the element address in a register, it is a guess.
        colors[i - first] = colors[i - first];

        for (s32 j = 0; j < 3; j++)
        {
            s32 from = (D_3DC0A0[i].unk00 >> (j * 8)) & 0xFF;
            s32 to = (D_3DC0A0[i].unk04 >> (j * 8)) & 0xFF;
            s32 level;

            if (self->unk2598.bit2)
            {
                level = from + self->unk2528 * (to - from) / 120;
            }
            else
            {
                level = from + amount * (to - from) / 6400;
            }

            colors[i - first] |= level << (j * 8);
        }
    }

    float glow;

    if (!self->unk2598.bit2 && amount > 0x12C0)
    {
        glow = alpha * (1.0f - 0.6f * func_004CC690(self->unk2548));
    }
    else
    {
        glow = alpha;
    }

    self->unk2560 = (float)left;
    float fill_y = (float)top + scale_y * (110.0f - (float)height);
    self->unk2564 = fill_y;
    bar->unk50 = 0x24C;
    bar->unk58[0].color = scale_alpha(colors[0], glow);
    bar->unk58[0].position = pack_fixed_position(left << 4, (s32)(16.0f * fill_y), 0xFFF2B7);
    bar->unk58[1].color = scale_alpha(colors[0], glow);
    float right_edge = (float)left + 6.0f * scale_x;
    bar->unk58[1].position = pack_fixed_position((s32)(16.0f * right_edge), (s32)(16.0f * fill_y), 0xFFF2B7);
    bar->unk58[2].color = scale_alpha(colors[1], glow);
    float bottom_edge = (float)top + 110.0f * scale_y;
    bar->unk58[2].position = pack_fixed_position(left << 4, (s32)(16.0f * bottom_edge), 0xFFF2B7);
    bar->unk58[3].color = scale_alpha(colors[1], glow);
    bar->unk58[3].position = pack_fixed_position((s32)(16.0f * right_edge), (s32)(16.0f * bottom_edge), 0xFFF2B7);
    bar->unk98 = 0;
    bar++;

    if (self->unk2598.bit2)
    {
        Battle20BC20Sprite* packet = (Battle20BC20Sprite*)bar;
        packet->unk00 = self->unk2518;
        packet->unk08 = self->unk2520;
        s32 color;
        u16 id;

        if (self->unk2598.bit2)
        {
            id = 0x42;
            float fade = 1.0f - 0.5f * ((float)self->unk2528 / 120.0f);
            u32 red = 136.0f * fade;
            u32 green = 108.0f * fade;
            u32 blue = 44.0f * fade;
            color = (blue << 16 | (red | green << 8)) | 0x80000000;
            scale_x *= 1.1f;
            y += 6;
        }
        else
        {
            id = 0x22;
            color = 0x80808080;
        }

        packet->unk10 = 0x256;
        set_color((u32*)((s64*)packet + 3), color, alpha);
        BattleImageRegion* image = get_image(id);
        s32 image_x = (float)x - (float)(image->width - 1) * scale_x;
        s32 image_y = (float)y + (108.0f - 0.5f * (float)(u32)image->height) * scale_y;
        float* uv = (float*)((s64*)packet + 4);
        set_uv(uv, image->uv_start);
        packet->unk28 = pack_fixed_position(image_x << 4, image_y << 4, 0xFFF2B7);
        float* uv2 = (float*)((s64*)packet + 6);
        set_uv(uv2, image->uv_end);
        packet->unk38 = pack_fixed_position((s32)(16.0f * ((float)image_x + (float)(u32)image->width * scale_x)),
                                            (s32)(16.0f * ((float)image_y + 0.5f * (float)(u32)image->height * scale_y)), 0xFFF2B7);
        bar = (Battle20BC20Bar*)(packet + 1);
    }

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)bar);
}

struct Battle20C950Object
{
    u8 unk00[0x253C];
    s32 unk253c;
    u8 unk2540[0x38];
    s32 unk2578;
    float unk257c;
    float unk2580;
    float unk2584;
    float unk2588;
    float unk258c;
    float unk2590;
};

/**
 * @brief Slide the message for a dropped gauge in, hold it, and slide it out.
 * @param self Bonus gauge.
 */
void update_gauge_break_message(Battle20C950Object* self)
{
    s32 step = self->unk253c;
    float frame_ticks = g_battle->frame_ticks;
    s32 steps = frame_ticks;

    switch (step)
    {
    case 0:
        break;
    case 1:
        self->unk2578 = 0;
        self->unk257c = 10.0f;
        self->unk2580 = -128.0f;
        self->unk2584 = 26.0f;
        self->unk2588 = 0.0f;
        self->unk258c = 0.0f;
        self->unk2590 = 0.0f;
        self->unk253c++;
    case 2:
        float raised_opacity = self->unk2588 + 0.125f * frame_ticks;
        self->unk2588 = raised_opacity;

        if (!(raised_opacity <= 1.0f))
        {
            self->unk2588 = 1.0f;
        }

        s32 slide_in_index = 0;

        while (slide_in_index < steps)
        {
            float lowered_speed = self->unk2584 - 2.5f;
            self->unk2584 = lowered_speed;

            if (lowered_speed < 0.8f)
            {
                self->unk2584 = 0.8f;
            }

            slide_in_index++;
            self->unk2580 += self->unk2584;
        }

        if (!(self->unk2580 <= 0.0f))
        {
            self->unk2580 = 0.0f;
        }

        if (!(self->unk2580 < 0.0f) && !(self->unk2588 < 1.0f))
        {
            self->unk253c++;
        }

        break;
    case 3:
        float shown_time = self->unk258c + frame_ticks;
        self->unk258c = shown_time;

        if (!(shown_time <= 110.0f))
        {
            self->unk258c = 0.0f;
            self->unk2584 = 0.0f;
            self->unk253c++;
        }

        break;
    case 4:
        s32 slide_out_index = 0;

        while (slide_out_index < steps)
        {
            self->unk2584 += 2.3f;

            if (!(self->unk2584 <= 24.0f))
            {
                self->unk2584 = 24.0f;
            }

            slide_out_index++;
            self->unk2580 += self->unk2584;
        }

        float lowered_opacity = self->unk2588 - 0.1f * frame_ticks;
        self->unk2588 = lowered_opacity;

        if (lowered_opacity < 0.0f)
        {
            self->unk2588 = 0.0f;
            self->unk253c = 0;
        }

        break;
    }

    if (self->unk253c > 0)
    {
        self->unk2590 += 0.19f * frame_ticks;
    }
}

struct Battle20CBC0Object3Bits2598
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

class Battle20CBC0Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x8C];
    Battle20CBC0Object4* unk90[10];
    float unkb8;
    s8 unkbc[2];
    s8 unkbe;
    u8 unkbf;
    u8 unkc0[0x20];
    u8 unke0;
    u8 unke1;
    u8 unke2;
    u8 unke3[0x2445];
    s32 unk2528;
    s32 unk252c;
    s32 unk2530;
    s32 unk2534;
    s32 unk2538;
    s32 unk253c;
    float unk2540;
    float unk2544;
    float unk2548;
    float unk254c;
    u8 unk2550[0x8];
    float unk2558;
    float unk255c;
    u8 unk2560[0x8];
    float unk2568;
    float unk256c;
    u8 unk2570[0x24];
    float unk2594;
    union
    {
    u8 unk2598;
    Battle20CBC0Object3Bits2598 unk2598_bits;
    };
};

struct Battle20CBC0Object4
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

/**
 * @brief Hide the gauge and delete it.
 * @param self Gauge.
 */
static inline void close_gauge(Battle20CBC0Object3* self)
{
    self->unkbe = 0;
    func_004D65C0(self);
    self->func_slot10();
}

/**
 * @brief Return the fury gauge.
 * @param manager Battle manager.
 * @return Gauge.
 */
static inline void* gauge_of(const BattleState* manager)
{
    return manager->bonus_values;
}

/**
 * @brief Let the bar follow the gauge, lower the bonus rate every 180 ticks, and draw the gauge. It is hidden while
 * the menu list is open.
 */
void BattleBonusGauge::update()
{
    Battle20CBC0Object3* self = (Battle20CBC0Object3*)this;
    float ticks = g_battle->frame_ticks;
    s32 steps = ticks;

    if (g_battle->status->phase >= 9)
    {
        close_gauge(self);
        return;
    }

    self->unk2598_bits.bit3 = self->unk2598_bits.bit2;
    void* gauge = gauge_of(g_battle);

    if (func_003F5D40(gauge) >= 0x1900)
    {
        self->unk2534 = 0x1900;
        self->unk2598_bits.bit2 = 1;
    }
    else
    {
        if (self->unk2538 >= 0x1900)
        {
            func_00112400(D_1B65F8, 0x1C1, 0, 0, 120, 0x40, 3000);
            func_00112400(D_1B65F8, 0x1E2, 0, 0, 0x70, 0x40, -4000);
            self->unk253c = 1;
        }

        self->unk2598_bits.bit2 = 0;
    }

    self->unk2538 = func_003F5D40(gauge);

    if (!(g_battle->status->pause_flags & 0x29))
    {
        if (!(g_battle->status->pause_flags & 0x12))
        {
            self->unk2540 += g_battle->frame_ticks;

            if (!(self->unk2540 < self->unk2544))
            {
                self->unk2540 = 0.0f;
                BattleState* manager = g_battle;
                s32 bonus = (manager->status->bonus_rate_key & 0xFF00) >> 8 == ((manager->status->encoded_bonus_rate ^ manager->status->bonus_rate_key) & 0xFF)
                                ? (manager->status->encoded_bonus_rate ^ g_battle->status->bonus_rate_key) - 0x27
                                : 0;

                if (bonus > 0)
                {
                    s32 rate = clamp_rate(bonus - 10);
                    u16 key = ((rate & 0xFF) << 8) + (resident_next_random_word() & 0xFF);
                    manager->status->encoded_bonus_rate = rate ^ key;
                    manager->status->bonus_rate_key = key;
                    func_00112400(D_1B65F8, 0x10, 0, 0, 0x7F, 0x40, 0);
                }
            }
        }

        switch (self->unke0)
        {
        case 0:
            self->unke1 += static_cast<u8>(static_cast<s32>(g_battle->frame_ticks));

            if (self->unke1 > 0xF)
            {
                self->unk256c = -20.0f;
                self->unke1 = 0;
                self->unke0++;
            }

            break;
        case 1:
            self->unk255c += static_cast<float>(g_battle->frame_ticks) * 0.04f;

            if (!(self->unk255c <= 1.0f))
            {
                self->unk255c = 1.0f;
            }

            for (s32 i = 0; i < steps; i++)
            {
                self->unk256c += 1.28f;

                if (!(self->unk256c <= -0.8f))
                {
                    self->unk256c = -0.8f;
                }

                self->unk2568 += self->unk256c;
            }

            if (self->unk2568 < 0.0f)
            {
                self->unk2568 = 0.0f;
            }

            if (!(self->unk255c < 1.0f) && self->unk2568 <= 0.0f)
            {
                self->unke0++;
            }

            break;
        case 2:
            if (self->unk2598 & 1)
            {
                self->unk256c = 20.0f;
                self->unke0++;
            }

            break;
        case 3:
            self->unk2594 -= ticks;

            if (self->unk2594 <= 0.0f)
            {
                self->unke0++;
            }

            break;
        case 4:
            self->unk255c -= 0.03f * ticks;

            if (self->unk255c < 0.0f)
            {
                self->unk255c = 0.0f;
            }

            for (s32 i = 0; i < steps; i++)
            {
                self->unk256c -= 1.28f;

                if (self->unk256c < 0.8f)
                {
                    self->unk256c = 0.8f;
                }

                self->unk2568 += self->unk256c;
            }

            if (!(self->unk2568 <= 145.0f))
            {
                self->unk2568 = 145.0f;
            }

            if (self->unk255c <= 0.0f && !(self->unk2568 < 145.0f))
            {
                self->unke0++;
            }

            break;
        default:
            close_gauge(self);
            return;
        }

        u8 hidden = g_battle->status->unk07_bits.is_menu_list_open;

        if (self->unk2598_bits.bit1 != hidden)
        {
            if (hidden == 1)
            {
                self->unke2 = 1;
            }
            else
            {
                self->unke2 = 2;
            }
        }

        self->unk2598_bits.bit1 = hidden;

        if (self->unke2 == 1)
        {
            self->unk2558 -= 0.08f * ticks;

            if (self->unk2558 < 0.0f)
            {
                self->unk2558 = 0.0f;
                self->unke2 = 0;
            }
        }
        else if (self->unke2 == 2)
        {
            self->unk2558 += 0.08f * ticks;

            if (!(self->unk2558 <= 1.0f))
            {
                self->unk2558 = 1.0f;
                self->unke2 = 0;
            }
        }

        s32 amount = func_003F5D40(gauge);

        if (self->unk2534 > amount)
        {
            self->unk2534 -= steps * 0x60;

            if (self->unk2534 <= amount)
            {
                self->unk2534 = amount;
            }

            start_gauge_particles((Battle20B6C0Object2*)self, steps * 4);
        }
        else
        {
            self->unk2534 += steps * 0x1C;

            if (self->unk2534 >= amount)
            {
                self->unk2534 = amount;
            }
        }

        if (self->unk2598_bits.bit2 != 0)
        {
            if (self->unk252c == 0)
            {
                self->unk2528 += steps * 4;

                if (self->unk2528 >= 120)
                {
                    self->unk2528 = 120;
                    self->unk252c++;
                }
            }
            else
            {
                self->unk2528 -= steps * 0x22;

                if (self->unk2528 <= 0)
                {
                    self->unk2528 = 0;
                    self->unk252c--;
                }
            }
        }
        else
        {
            if (func_003F5D40(gauge) > 0x1580)
            {
                self->unk2548 += 0.78f * ticks;
            }
            else
            {
                self->unk2548 += 0.22f * ticks;
            }

            if (!(self->unk2548 <= 50000.0f))
            {
                self->unk2548 = 0.0f;
            }
        }

        self->unk254c += 0.09f * ticks;

        if (!(self->unk254c <= 50000.0f))
        {
            self->unk254c = 0.0f;
        }

        if (!(g_battle->status->pause_flags & 2))
        {
            self->unk2530 += steps;
        }

        update_gauge_break_message((Battle20C950Object*)self);
    }

    self->unkb8 = self->unk2558 * self->unk255c;

    if (!(self->unkb8 <= 0.0f))
    {
        self->unkbc[self->unkbf] = 0;
        Battle20CBC0Object4* packet = self->unk90[self->unkbf];
        packet->unk08 = packet->unk00 + 0x40;
        packet->unk0c = packet->unk08;
        packet->unk15 = 1;
        resident_packet_set_alpha_2((ResidentPacket*)packet, *(s64*)0x4ED330);
        draw_bonus_rate((BattleBonusGauge*)self, (s32)packet);
        draw_bonus_bar((Battle20BC20Owner*)self, (s32)packet);
        draw_gauge_particles((Battle20B1D0Object3*)self, (s32)packet);

        if (self->unk253c > 0)
        {
            draw_gauge_break_message((BattleBonusGauge*)self, (s32)packet);
        }

        self->unkbc[self->unkbf] = 1;
        self->unkbe = 1;
    }
    else
    {
        self->unkbe = 0;
    }
}

struct Battle20D4E0Object4Bits2598
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle20D4E0Object4
{
    s32 unk00;
    u8 unk04[0x61];
    s8 unk65;
    u8 unk66[0x6];
    s16 unk6c;
    u8 unk6e[0x22];
    u8 unk90[46];
    s8 unkbe;
    u8 unkbf[0x11];
    s32 unkd0;
    u8 unkd4[0xC];
    s8 unke0;
    s8 unke1;
    s8 unke2;
    s8 unke3;
    u8 unke4[9204];
    u8 unk24d8[16];
    u8 unk24e8[16];
    u8 unk24f8[16];
    u8 unk2508[16];
    u8 unk2518[16];
    s32 unk2528;
    s32 unk252c;
    s32 unk2530;
    s32 unk2534;
    s32 unk2538;
    s32 unk253c;
    s32 unk2540;
    float unk2544;
    s32 unk2548;
    s32 unk254c;
    s32 unk2550;
    float unk2554;
    float unk2558;
    s32 unk255c;
    u8 unk2560[0x8];
    float unk2568;
    s32 unk256c;
    float unk2570;
    s32 unk2574;
    u8 unk2578[0x1C];
    s32 unk2594;
    union
    {
    u8 unk2598;
    Battle20D4E0Object4Bits2598 unk2598_bits;
    };
};

struct Battle20D4E0Object3
{
    u8 unk00[0x20];
    s32 unk20;
    u8 unk24[0x4];
};

/** @brief Create the packets, read the current gauge, and start without particles. */
BattleBonusGauge::BattleBonusGauge() : BattleScreenCallbackPass(1)
{
    Battle20D4E0Object4* self = (Battle20D4E0Object4*)this;
    type_id = 0x400A;
    self->unke0 = 0;
    self->unke1 = 0;
    self->unke2 = 0;
    self->unke3 = 0;

    create_packets(packets, 0x5E2);
    self->unk2558 = 1.0f;
    self->unk255c = 0;
    self->unkbe = 1;
    self->unk2598_bits.bit0 = 0;
    self->unk2598_bits.bit1 = 0;
    self->unk2598_bits.bit2 = 0;
    init_point_tag((GsGifTag*)self->unk24d8);
    init_flat_triangle_tag((GsGifTag*)self->unk24e8);
    init_shaded_quad_tag((GsGifTag*)self->unk24f8);
    init_flat_quad_tag((GsGifTag*)self->unk2508);
    init_sprite_tag((GsGifTag*)self->unk2518);
    self->unk2540 = 0;
    self->unk2544 = 180.0f;
    self->unk2548 = 0;
    self->unk254c = 0;
    self->unk2550 = 0x438F8000;
    self->unk2554 = -199.0f;
    self->unk2568 = 145.0f;
    self->unk256c = 0;
    self->unk2570 = 320.0f;
    self->unk2574 = 0;
    self->unk2594 = 0;
    self->unk2528 = 0;
    self->unk252c = 0;
    self->unk2530 = 0;
    self->unk2538 = ((LibProtectedValues*)g_battle->bonus_values)->get_large_value();
    Battle20D4E0Object3* particle = (Battle20D4E0Object3*)self->unke4;
    self->unk2534 = self->unk2538;
    self->unk253c = 0;

    for (s32 i = 0; i < 230; i++)
    {
        particle->unk20 = 0;
        particle++;
    }
}
