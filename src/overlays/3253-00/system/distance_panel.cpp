#include "overlays/3253-00/system/distance_panel.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/system/packet_helpers.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/system/screen_pass.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"

class BattleActor;

struct Battle2080C0Object3;
struct Battle2080C0Object4;
struct Battle2080C0Object5;
struct Battle2080C0Object6;
struct Battle208200Object5;
class Battle208200Object6;
struct Battle2ABD90Object2;

extern u8 D_1B6018[4];
extern u8 D_1B601C[4];
extern u8 D_1B6020[8];
extern u32 D_1B6040_old[2];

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
    u8 unk98_old[0x10];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    u8 unkbc_old[0x30];
    float unkac;
    float unkb8;
    s8 unkbc[0x1];
    u8 unkbf;
    float unkec;
    float unkf0;
    u8 unkf4[0x8];
    float unkfc;
    float unk100;
    u8 unk104[0x8];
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

extern Battle207100Gradient D_3DC0E0_old[];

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
    resident_packet_set_alpha_2((ResidentPacket*)buffer, (s64)(g_normal_blend_alpha[0]));
    u16 page = g_battle->status->image_address;
    u16 block = g_battle->status->palette_address;
    load_battle_palette((ResidentPacket*)buffer, block);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page | 0x626C20000ULL | (s64)block << 6 << 31);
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
    *(u32*)(packet + 3) = scale_alpha(D_3DC0E0_old[side].unk00, alpha);
    packet[4] = pack_fixed_position(x << 4, bar_y << 4, 0xFFF37F);
    *(u32*)(packet + 5) = scale_alpha(D_3DC0E0_old[side].unk04, alpha);
    packet[6] = pack_fixed_position((s32)(16.0f * ((float)x + top_width * scale_x)), bar_y << 4, 0xFFF37F);
    *(u32*)(packet + 7) = scale_alpha(D_3DC0E0_old[side].unk08, alpha);
    s32 bottom = (s32)(16.0f * ((float)bar_y + 0.5f * (9.0f * scale_y)));
    packet[8] = pack_fixed_position(x << 4, bottom, 0xFFF37F);
    *(u32*)(packet + 9) = scale_alpha(D_3DC0E0_old[side].unk0c, alpha);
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
        BattleImageRegion* image = get_image(D_1B601C[self->unk128]);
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
        set_color(color, scale_alpha(D_1B6040_old[side], alpha));
        float factor = 1.0f;
        BattleImageRegion* image = get_image(D_1B6020[self->unk129]);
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

// ASIDE void update_distance_state(Battle2080C0Object3* self)
void update_distance_state(Battle2080C0Object3* self);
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

// ASIDE void BattleClass15C630::update()
// ASIDE BattleClass15C630::BattleClass15C630(s32 player)
