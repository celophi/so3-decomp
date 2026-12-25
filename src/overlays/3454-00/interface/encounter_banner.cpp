#include "overlays/3454-00/interface/encounter_banner.h"
#include "overlays/3454-00/system/packet_helpers.h"
#include "overlays/3454-00/interface/battle_collection_counter.h"
#include "overlays/3454-00/system/screen_pass.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"

struct Battle2435C0Object2;

struct Battle242B00Window
{
    u8 unk00[0x90];
    LibPacketBuffer* unk90[2];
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
    float unk108;
    float unk10c;
    float unk110;
    u8 unk114[0x6];
    u8 unk11a;
};

struct Battle242B00Packet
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

struct Battle242B00Status
{
    u8 unk00[0x56];
    u16 unk56;
    u16 unk58;
    u8 unk5a[0x32];
    BattleData_68_8c* unk8c;
};

/**
 * @brief Draw the banner that tells how the battle started.
 * @param self Encounter banner.
 */
void draw_encounter_banner(Battle242B00Window* self)
{
    self->unkbc[self->unkbf] = 0;
    LibPacketBuffer* buffer = self->unk90[self->unkbf];
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    buffer->unk15 = 1;
    func_0011F140(((void*)buffer), (s64)(*(s64*)0x4ED330));
    u16 page = ((Battle242B00Status*)g_battle->status)->unk56;
    u16 block = ((Battle242B00Status*)g_battle->status)->unk58;
    func_0011F020(((void*)buffer), (u64)((((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL));
    func_0011F020(((void*)buffer), (u64)page | 0x626C20000ULL | (u64)block << 37);
    Battle242B00Packet* packet = (Battle242B00Packet*)func_0011F860(((void*)buffer), (s32)12);
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    float alpha = self->unkb8;
    float origin_x = self->unk98;
    u32* rgba = (u32*)((s64*)packet + 3);
    float x = origin_x + scale_x * (320.0f + (self->unkf8 + self->unk100));
    float y = self->unk9c + 0.5f * (224.0f + self->unkfc) * scale_y;
    x -= 0.5f * self->unk108;
    packet->unk00 = self->unke8;
    packet->unk08 = self->unkf0;
    packet->unk10 = 0x256;
    set_color(rgba, with_alpha_23FC00(0x63D76, 128.0f, alpha));

    {
        BattleImageRegion* image = get_image(self->unk11a);
        float width = 1.55f * ((float)(u32)image->width * scale_x);
        float height = 1.28f * (0.5f * (float)(u32)image->height * scale_y);
        float top = y - 0.5f * height;
        float* uv = (float*)((s64*)packet + 4);
        set_uv(uv, image->uv_start);
        packet->unk28 = pack_position(x, top, 0xFFF451);
        float* uv2 = (float*)((s64*)packet + 6);
        set_uv(uv2, image->uv_end);
        packet->unk38 = pack_position(x + width, top + height, 0xFFF451);
        x += 2.0f + width;
    }

    packet[1].unk00 = self->unke8;
    packet[1].unk08 = self->unkf0;
    packet[1].unk10 = 0x256;
    packet[1].unk18 = with_alpha_23FC00(0x63D76, 128.0f, alpha);
    packet[1].unk1c = 1.0f;

    {
        BattleImageRegion* image = get_image(82);
        float width = 1.55f * ((float)(u32)image->width * scale_x);
        float height = 1.28f * (0.5f * (float)(u32)image->height * scale_y);
        float top = y - 0.5f * height;
        float* uv = (float*)((s64*)packet + 12);
        set_uv(uv, image->uv_start);
        packet[1].unk28 = pack_position(x, top, 0xFFF451);
        float* uv2 = (float*)((s64*)packet + 14);
        set_uv(uv2, image->uv_end);
        packet[1].unk38 = pack_position(x + width, top + height, 0xFFF451);
    }

    packet += 2;
    func_0011F830(((void*)buffer), ((void*)packet));
    x = 320.0f * scale_x + origin_x;
    x -= 0.5f * self->unk10c;
    y += 26.0f;
    packet = (Battle242B00Packet*)func_0011F860(((void*)buffer), (s32)18);
    alpha *= self->unk110;

    for (s32 i = 0; i < 3; i++)
    {
        packet->unk00 = self->unke8;
        packet->unk08 = self->unkf0;
        packet->unk10 = 0x256;
        u32 tint = with_alpha_23FC00(0x787878, 128.0f, alpha);
        packet->unk18 = tint;
        packet->unk1c = 1.0f;
        BattleImageRegion* image = get_image(i + 88);
        float width = 1.1f * ((float)(u32)image->width * scale_x);
        float height = 1.1f * (0.5f * (float)(u32)image->height * scale_y);
        float top = y - 0.5f * height;
        float* uv = (float*)((s64*)packet + 4);
        set_uv(uv, image->uv_start);
        packet->unk28 = pack_position(x, top, 0xFFF451);
        float* uv2 = (float*)((s64*)packet + 6);
        set_uv(uv2, image->uv_end);
        packet->unk38 = pack_position(x + width, top + height, 0xFFF451);
        x += width;
        packet++;
    }

    func_0011F830(((void*)buffer), ((void*)packet));
    self->unkbc[self->unkbf] = 1;
}

struct Battle2435C0Object
{
    u8 unk00[0x58];
    float unk58;
    u8 unk5c[0xC];
    Battle2435C0Object2* unk68;

    Battle2435C0Object2* get_unk68() const
    {
    return unk68;
    }
};

struct Battle2435C0Object2
{
    u8 unk00[0x1];
    u8 unk01;
    u8 unk02;
    u8 unk03[0x2];
    u8 unk05;
    u8 unk06[0xEA];
    void* unkf0;
};

class Battle2435C0Object3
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
    u8 unke1[0x1B];
    float unkfc;
    float unk100;
    float unk104;
    u8 unk108[0x8];
    float unk110;
    float unk114;
    u8 unk118;
    u8 unk119;
};

/** @brief Slide the banner in, show its lines, count the encounter for the trophies, then slide it out and destroy it. */
void BattleEncounterBanner::update()
{
    Battle2435C0Object3* self = (Battle2435C0Object3*)this;
    float ticks = ((Battle2435C0Object*)g_battle)->unk58;
    Battle2435C0Object2* status = ((Battle2435C0Object*)g_battle)->unk68;
    s32 whole_ticks = ticks;

    if (status->unk01 >= 5)
    {
        self->unk118 = 1;
        goto block_49;
    }

    if (!(status->unk02 & 9))
    {
        switch (self->unke0)
        {
        case 0:
            self->unkb8 = 1.0f;
            func_00112400(D_1B65F8, 0x15, 0, 0, 0x7F, 0x40, 0);
            self->unke0++;
        case 1:
            if (0 < whole_ticks)
            {
                s32 tick = 0;

                do
                {
                    float slide_speed = self->unk104 - 1.39f;
                    self->unk104 = slide_speed;

                    if (slide_speed < 0.8f)
                    {
                        self->unk104 = 0.8f;
                    }

                    tick++;
                    self->unk100 += self->unk104;
                } while (tick < whole_ticks);
            }

            if (!(self->unk100 <= 0.0f))
            {
                self->unk100 = 0.0f;
                self->unke0++;
            }

            break;
        case 2:
            float wait_time = self->unk114 + ticks;
            self->unk114 = wait_time;

            if (!(wait_time < 20.0f))
            {
                self->unk114 = 0.0f;
                self->unke0++;
            }

            break;
        case 3:
            float line_opacity = self->unk110 + 0.04f * ticks;
            self->unk110 = line_opacity;

            if (!(line_opacity < 1.0f))
            {
                self->unk110 = 1.0f;
                self->unke0++;
            }

            break;
        case 4:
            if (self->unk119 == 0)
            {
                void* trophies = ((Battle2435C0Object*)g_battle)->get_unk68()->unkf0;

                if (trophies != 0)
                {
                    count_encounter_kind((Battle23C590Object2*)trophies, status->unk05, self->unkfc);
                }

                self->unk119 = 1;
            }

            self->unk114 += ticks;
            bool is_over = 0;

            if (((Battle2435C0Object*)g_battle)->unk68->unk01 >= 4)
            {
                if (!(self->unk114 < 60.0f))
                {
                    is_over = 1;
                }
            }
            else if (!(self->unk114 < 90.0f))
            {
                is_over = 1;
            }

            if (is_over)
            {
                self->unk114 = 0.0f;
                self->unk104 = -14.0f;
                self->unke0++;
            }

            break;
        default:
            if (0 < whole_ticks)
            {
                s32 leaving_tick = 0;

                do
                {
                    float leaving_speed = self->unk104;
                    leaving_speed += 3.0f;
                    float next_speed = leaving_speed;
                    self->unk104 = next_speed;

                    if (!(next_speed <= 1.0f))
                    {
                        next_speed *= 1.12f;
                        self->unk104 = next_speed;
                    }

                    leaving_tick++;
                    self->unk100 += self->unk104;
                } while (leaving_tick < whole_ticks);
            }

            if (!(self->unk100 <= 500.0f))
            {
                self->unk100 = 500.0f;
            }

            float opacity = self->unkb8 - 0.04f * ticks;
            self->unkb8 = opacity;

            if (opacity <= 0.0f)
            {
                self->unkb8 = 0.0f;
                self->unk118 = 1;
            }

            break;
        }

    block_49:

        if (self->unk118 != 0)
        {
            self->unkbe = 0;
            func_004D65C0(self);
            self->func_slot10();
            return;
        }
    }

    if (!(self->unkb8 <= 0.0f))
    {
        draw_encounter_banner((Battle242B00Window*)self);
        self->unkbe = 1;
        return;
    }

    self->unkbe = 0;
}

struct Battle2439A0Object2
{
    u8 unk00[0xA8];
    float unka8;

    float get_unka8() const
    {
    return unka8;
    }

    u8 unkac[0x12];
    s8 unkbe;
    u8 unkbf[0x29];
    u8 unke8[16];
    s32 unkf8;
    float unkfc;
    float unk100;
    float unk104;
    float unk108;
    float unk10c;
    u8 unk110[0x4];
    s32 unk114;
    u8 unk118[0x2];
    u8 unk11a;
};

struct Battle2439A0Object
{
    u8 unk00[0x8];
    u16 unk08;
};

/**
 * @brief Set up the banner for a rear attack, an ambush or a surrounded party.
 * @param self Encounter banner.
 * @return Nonzero on success.
 */
s32 init_encounter_banner(Battle2439A0Object2* self)
{
    if (!create_screen_packets((BattleScreenCallbackPass*)self, 0x60))
    {
        return 0;
    }

    self->unkbe = 1;
    init_sprite_tag((GsGifTag*)self->unke8);
    self->unkf8 = 0;

    if (!(g_battle->status->unk09 & 1))
    {
        self->unkfc = 35.0f;
    }
    else
    {
        self->unkfc = -32.0f;
    }

    self->unk100 = -500.0f;
    self->unk104 = 38.0f;
    BattleData_68_8c* texture_set = g_battle->status->image_table;
    BattleData_68_8c_4* images = texture_set->unk04;
    Battle2439A0Object* title_image = (Battle2439A0Object*)((s32)images + self->unk11a * 0x10);
    float title_width = (float)(u32)title_image->unk08;
    title_width += (float)(u32)images->unk528;
    self->unk108 = 2.0f + 1.55f * (title_width * self->get_unka8());
    BattleData_68_8c_4* line_images = texture_set->unk04;
    float line_width = (float)(u32)line_images->unk588;
    line_width += (float)(u32)line_images->unk598;
    line_width += (float)(u32)line_images->unk5a8;
    self->unk10c = 1.1f * (line_width * self->get_unka8());
    self->unk114 = 0;
    return 1;
}

struct Battle243BA0Object
{
    s32 unk00;
    u8 unk04[0x68];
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
    u8 unke4[0x2C];
    s32 unk110;
    u8 unk114[0x4];
    s8 unk118;
    s8 unk119;
    s8 unk11a;
};

/** @brief Construct the banner without starting it. */
BattleEncounterBanner::BattleEncounterBanner()
{
    type_id = 0x4012;
    step = 0;
    unke1 = 0;
    unke2 = 0;
    unke3 = 0;

    switch (g_battle->status->encounter_kind)
    {
    case 1:
        image_index = 0x53;
        break;
    case 2:
        image_index = 0x54;
        break;
    case 3:
        image_index = 0x55;
        break;
    }

    opacity = 0.0f;
    line_opacity = 0;
    is_finished = 0;
    is_counted = 0;
}
