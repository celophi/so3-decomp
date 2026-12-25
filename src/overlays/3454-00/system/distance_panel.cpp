#include "overlays/3454-00/system/distance_panel.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/system/packet_helpers.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/system/screen_pass.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"

class BattleActor;

struct Battle2080C0Object3;
struct Battle2080C0Object4;
struct Battle2080C0Object5;
struct Battle2080C0Object6;
struct Battle208200Object5;
class Battle208200Object6;
struct Battle2ABD90Object2;

extern u8 D_1B6030[4];
extern u8 D_1B6034[4];
extern u8 D_1B6038[8];
extern u32 D_1B6040[2];

struct Battle207100Buffer
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle207100Owner
{
    u8 unk00[0x90];
    Battle207100Buffer* unk90[2];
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
    u8 unke8[0x4];
    float unkec;
    float unkf0;
    u8 unkf4[0x8];
    float unkfc;
    float unk100;
    u8 unk104[0x4];
    s64 unk108;
    s64 unk110;
    s64 unk118;
    s64 unk120;
    s8 unk128;
    u8 unk129;
};

struct Battle207100Gradient
{
    u32 unk00;
    u32 unk04;
    u32 unk08;
    u32 unk0c;
};

extern Battle207100Gradient D_3DC0E0[];

/**
 * @brief Draw the distance panel: its background, the player's label in a versus battle, its title and the word for
 * the distance.
 * @param self Distance panel.
 * TODO: My guess is that the two words tell short and long range.
 */
void draw_distance_panel(Battle207100Owner* self)
{
    self->unkbc[self->unkbf] = 0;
    Battle207100Buffer* buffer = self->unk90[self->unkbf];
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    buffer->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)buffer, (s64)(*(s64*)0x4ED330));
    u16 page = g_battle->status->image_address;
    u16 block = g_battle->status->palette_address;
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page | 0x626C20000ULL | (u64)block << 37);
    s32 side = self->unk128 == 0;
    s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 0xE);
    float alpha = self->unkb8;
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    s32 x = (float)self->unk98 + scale_x * (320.0f + (self->unkfc + self->unkec));
    s32 y = (float)self->unk9c + scale_y * (0.5f * (224.0f + (self->unk100 + self->unkf0)));
    packet[0] = self->unk108;
    packet[1] = self->unk110;
    s32 bar_y = (float)y + 4.5f * scale_y;
    float top_width;
    float bottom_width;

    if (self->unk128 >= 0)
    {
        top_width = 170.0f;
        bottom_width = 160.0f;
    }
    else
    {
        top_width = 150.0f;
        bottom_width = 140.0f;
    }

    packet[2] = 0x24C;
    *(u32*)(packet + 3) = scale_alpha(D_3DC0E0[side].unk00, alpha);
    packet[4] = pack_fixed_position(x << 4, bar_y << 4, 0xFFF37F);
    *(u32*)(packet + 5) = scale_alpha(D_3DC0E0[side].unk04, alpha);
    packet[6] = pack_fixed_position((s32)(16.0f * ((float)x + top_width * scale_x)), bar_y << 4, 0xFFF37F);
    *(u32*)(packet + 7) = scale_alpha(D_3DC0E0[side].unk08, alpha);
    s32 bottom = (s32)(16.0f * ((float)bar_y + 0.5f * (9.0f * scale_y)));
    packet[8] = pack_fixed_position(x << 4, bottom, 0xFFF37F);
    *(u32*)(packet + 9) = scale_alpha(D_3DC0E0[side].unk0c, alpha);
    packet[10] = pack_fixed_position((s32)(16.0f * ((float)x + bottom_width * scale_x)), bottom, 0xFFF37F);
    packet[11] = 0;
    packet += 12;

    if (self->unk128 >= 0)
    {
        packet[0] = self->unk118;
        packet[1] = self->unk120;
        packet[2] = 0x256;
        u32* color = (u32*)(packet + 3);
        set_color(color, scale_alpha(0x80808080, alpha));
        BattleImageRegion* image = get_image(D_1B6034[self->unk128]);
        float width = (float)(u32)image->width * scale_x;
        s32 left = (float)x + 29.0f * scale_x - 0.5f * width;
        s32 top = (float)y + scale_y;
        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = pack_fixed_position(left << 4, top << 4, 0xFFF37F);
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        s64 low = (s64)(s32)(16.0f * ((float)top + 0.5f * (float)(u32)image->height * scale_y)) << 16;
        s64 right = (s64)(s32)(16.0f * ((float)left + width));
        packet[7] = right | low | (s64)0xFFF37F << 32;
        packet += 8;
    }

    {
        packet[0] = self->unk118;
        packet[1] = self->unk120;
        packet[2] = 0x256;
        u32* color = (u32*)(packet + 3);
        set_color(color, scale_alpha(0x80808080, alpha));
        BattleImageRegion* image = get_image(12);
        s32 left;

        if (self->unk128 <= -1)
        {
            left = (float)x + 16.0f * scale_x;
        }
        else
        {
            left = (float)x + 40.0f * scale_x;
        }

        s32 top = (float)y + 1.5f * scale_y;
        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = pack_fixed_position(left << 4, top << 4, 0xFFF37F);
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        s64 low = (s64)(s32)(16.0f * ((float)top + 0.5f * (float)(u32)image->height * scale_y)) << 16;
        s64 right = (s64)(s32)(16.0f * ((float)left + (float)(u32)image->width * scale_x));
        packet[7] = right | low | (s64)0xFFF37F << 32;
        packet += 8;
    }

    if (self->unk129 != 2)
    {
        packet[0] = self->unk118;
        packet[1] = self->unk120;
        packet[2] = 0x256;
        u32* color = (u32*)(packet + 3);
        set_color(color, scale_alpha(D_1B6040[side], alpha));
        float factor = 1.0f;
        BattleImageRegion* image = get_image(D_1B6038[self->unk129]);
        s32 left;

        if (self->unk128 <= -1)
        {
            left = (float)x + 68.0f * scale_x;
        }
        else
        {
            left = (float)x + 92.0f * scale_x;
            factor = 0.86f;
        }

        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = pack_fixed_position(left << 4, y << 4, 0xFFF37F);
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        packet[7] = pack_fixed_position((s32)(16.0f * ((float)left + factor * ((float)(u32)image->width * scale_x))),
                                        (s32)(16.0f * ((float)y + (float)(u32)image->height / 2.0f * scale_y)), 0xFFF37F);
        packet += 8;
    }

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)packet);
    self->unkbc[self->unkbf] = 1;
}

struct Battle2080C0Object3
{
    u8 unk00[0xE4];
    Battle2080C0Object4* unke4;
    Battle2080C0Object5* unke8;
    u8 unkec[0x3C];
    s8 unk128;
    s8 unk129;
};

struct Battle2080C0Object4
{
    u8 unk00[0x78];
    BattleActor* unk78[1];
};

struct Battle2080C0Object
{
    Battle2080C0Object6* unk00;
};

struct Battle2080C0Object6
{
    u8 unk00[0x74];
    s32 unk74;
};

struct Battle2080C0Object5
{
    u8 unk00[0x74];
    s32 unk74[1];
};

/**
 * @brief Compare the gap between an actor and its target with 500. The state is 0 below that, 1 above it, and 2 when
 * one of them is missing or down.
 * @param self Distance panel.
 */
void update_distance_state(Battle2080C0Object3* self)
{
    BattleActor* actor;
    void* opponent;
    s32 player = self->unk128;

    if (player <= -1)
    {
        actor = self->unke4->unk78[g_battle->status->controlled_member];
        Battle2080C0Object* targets = (Battle2080C0Object*)&self->unke8;
        opponent = (void*)targets->unk00->unk74;
    }
    else
    {
        for (s32 i = 0; i < 0xB; i++)
        {
            BattleActor* candidate = self->unke4->unk78[i];

            if (candidate != 0 && D_1B6030[player] == candidate->controller)
            {
                actor = candidate;
                break;
            }
        }

        opponent = (void*)self->unke8->unk74[player];
    }

    if (actor == 0)
    {
        self->unk129 = 2;
        return;
    }

    if (battle_actor_is_down(actor) || opponent == 0 || battle_actor_is_down((BattleActor*)opponent))
    {
        self->unk129 = 2;
        return;
    }

    if (!(get_gap_between_actors(actor, (Battle2ABD90Object2*)opponent) < 500.0f))
    {
        self->unk129 = 1;
        return;
    }

    self->unk129 = 0;
}

struct Battle208200Object4Bits7
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle208200Object4Bits8
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle208200Object4
{
    u8 unk00;
    u8 unk01[0x1];
    u8 unk02;
    u8 unk03[0x4];
    union
    {
    u8 unk07;
    Battle208200Object4Bits7 unk07_bits;
    };
    union
    {
    u8 unk08;
    Battle208200Object4Bits8 unk08_bits;
    };
};

class Battle208200Object3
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
    u8 unke1[0x1];
    u8 unke2;
    u8 unke3[0x1];
    Battle208200Object5* unke4;
    u8 unke8[0x4];
    float unkec;
    float unkf0;
    float unkf4;
    u8 unkf8[0x30];
    s8 unk128;
    u8 unk129[0x1];
    u8 unk12a;
};

struct Battle208200Object5
{
    u8 unk00[0x78];
    Battle208200Object6* unk78[1];
};

class Battle208200Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual s32 func_slotA0();
};

/** @brief Slide the distance panel in, update and draw it, and slide it out when it is closed. */
void BattleClass15C630::update()
{
    Battle208200Object3* self = (Battle208200Object3*)this;
    s32 step = (u32)g_battle->frame_ticks & 0xFF;

    if (!(g_battle->status->pause_flags & 0x29))
    {
        switch (self->unke0)
        {
        case 0:
        {
            s32 level = self->unke2 + (u8)step;

            if (level > 15)
            {
                level = 0;
                self->unkb8 = 1.0f;
                self->unke0++;
            }

            self->unke2 = level;
            break;
        }
        case 1:
            for (s32 i = 0; i < (u8)step; i++)
            {
                self->unkf4 -= 3.0f;

                if (self->unkf4 < 2.0f)
                {
                    self->unkf4 = 2.0f;
                }

                self->unkec += self->unkf4;
            }

            if (self->unkec > 0.0f)
            {
                self->unkec = 0.0f;
                self->unkf4 = 32.0f;
                self->unke0++;
            }

            break;
        case 2:
            if (self->unk12a != 0)
            {
                self->unkec = 0.0f;
                self->unkf4 = 32.0f;
                self->unke0++;
            }

            break;
        case 3:
            for (s32 j = 0; j < (u8)step; j++)
            {
                self->unkf4 -= 3.0f;

                if (self->unkf4 < 2.0f)
                {
                    self->unkf4 = 2.0f;
                }

                self->unkec -= self->unkf4;
            }

            if (self->unkec < -160.0f)
            {
                self->unkec = -160.0f;
                self->unke0++;
            }

            break;
        default:
            self->unkbe = 0;
            func_004D65C0(self);
            self->func_slot10();
            return;
        }

        if (self->unk128 <= -1)
        {
            Battle208200Object4* state = (Battle208200Object4*)g_battle->status;
            float width;

            if (state->unk08_bits.bit7 != 0)
            {
                s32 index = ((volatile BattleState*)g_battle)->status->controlled_member;
                LibCharacterEquipment* equipment = (LibCharacterEquipment*)self->unke4->unk78[index]->func_slotA0();
                float total = 0.0f;

                for (s32 k = 0; k < 7; k++)
                {
                    if (checked_tactical_skill_state(equipment, k) != 0)
                    {
                        total += 26.5f;
                    }
                }

                width = 20.5f + total;
            }
            else if (state->unk07_bits.bit7 != 0)
            {
                width = 102.0f;
            }
            else
            {
                width = 0.0f;
            }

            self->unkf0 = approach_over_time(self, 3.0f, self->unkf0, width);
        }
    }

    update_distance_state((Battle2080C0Object3*)self);

    if (self->unkb8 > 0.0f)
    {
        draw_distance_panel((Battle207100Owner*)self);
        self->unkbe = 1;
        return;
    }

    self->unkbe = 0;
}

/**
 * @brief Create the packets and place the panel outside of the screen.
 * @param player Player of a versus battle, or a negative number for the controlled member.
 */
BattleClass15C630::BattleClass15C630(s32 player) : BattleScreenCallbackPass(1)
{
    BattleClass15C630* self = this;
    type_id = 0x4008;
    self->step = 0;
    self->unke1 = 0;
    self->start_time = 0;
    self->unke3 = 0;
    self->distance_state = 2;

    create_packets(self->packets, 0x34);
    init_shaded_quad_tag((GsGifTag*)self->shaded_quad_tag);
    init_sprite_tag((GsGifTag*)self->sprite_tag);
    self->x = -320.0f;

    if (player == 1)
    {
        self->y = -178.0f;
    }
    else
    {
        self->y = -200.0f;
    }

    self->slide_x = -160.0f;
    self->slide_y = 0;
    self->slide_speed = 32.0f;
    self->unkf8 = 0;
    self->is_closing = 0;
    self->player = player;
    self->characters = (s32)g_battle->app->characters;
    self->kernel = (s32)g_battle->app->kernel;
}
