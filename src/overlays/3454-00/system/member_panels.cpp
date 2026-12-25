#include "overlays/3454-00/system/member_panels.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/system/packet_helpers.h"
#include "overlays/3454-00/characters/ally_plan.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"

class BattleActor;

struct Battle1FF2D0Object8;
struct Battle203B70Object2;
struct Battle204CA0Object8;
struct Battle204FA0Object3;
struct Battle204FA0Object4;
struct Battle205BD0Object15;
struct Battle205BD0Object4;
struct Battle205BD0Object5;
struct Battle205BD0Object7;
struct Battle290E00Object;

extern s16 D_1B6048[4];
extern u8 D_1B6050;
extern u8 D_1B6051;
extern u32 D_1B6058;
extern u32 D_1B605C;
extern u32 D_3DC100[];
extern u32 D_3DC110[][4];
extern s32 D_3DC140[];
extern u32 D_3DC150[];

/** One party member's record as the status panel reads it. */
struct BattleStatusRecord
{
    u8 unk00[0x38];
    u8 unk38;
};

/** The battle's status panel, as far as its fields are known: one column for each of the three party members. */
class BattleStatusPanel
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

    virtual void func_slot74(s32 value0);

    virtual void func_slot78(s32 value0);

    u8 unk04[0x8C];
    LibPacketBuffer* packets[2];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    s8 unkbc[2];
    s8 unkbe;
    u8 unkbf;
    u8 unkc0[0x30];
    BattleActor* unkf0[3];
    LibCharacterRecord** unkfc;
    BattleStatusRecord** unk100;
    u8 unk104;
    u8 unk105[0x3];
    s32 unk108;
    s32 unk10c;
    s32 unk110;
    float unk114;
    float unk118;
    float unk11c;
    float unk120;
    float unk124;
    float unk128;
    float unk12c;
    float unk130;
    float unk134;
    float unk138;
    float unk13c;
    float unk140;
    float unk144;
    float unk148;
    float unk14c[3][3];
    float unk170[3][3];
    float unk194[3];
    float unk1a0[3];
    float unk1ac[3];
    float unk1b8[3];
    float unk1c4;
    float unk1c8;
    float unk1cc;
    float unk1d0;
    float unk1d4;
    s64 unk1d8;
    s64 unk1e0;
    s64 unk1e8;
    s64 unk1f0;
    s64 unk1f8;
    s64 unk200;
    s64 unk208;
    s64 unk210;
    s32 unk218;
    s32 unk21c;
    s32 unk220;
    s32 unk224;
    s32 unk228[3];
    s32 unk234[3][3];
    s32 unk258;
    u8 unk25c;
    u8 unk25d;
    u8 unk25e;
    u8 unk25f;
    u8 unk260[3];
    u8 unk263[3];
};

/**
 * @brief Shake the portrait of a member and tint its panel for 30 ticks.
 * @param self Member panels.
 * @param actor Member that took damage.
 */
void shake_member_panel(BattleStatusPanel* self, void* actor)
{
    for (s32 i = 0; i < 3; i++)
    {
        if (self->unkf0[i] == (BattleActor*)actor)
        {
            self->unk228[i] = 30;
            return;
        }
    }
}

struct Battle1FF2D0Object8
{
    u8 unk00[0x56];
    u16 unk56;
    u16 unk58;
    u8 unk5a[0x32];
    BattleData_68_8c* unk8c;
};

struct Battle1FF2D0Uv
{
    float s;
    float t;
};

struct Battle1FF2D0Color
{
    u32 color;
    float q;
};

struct Battle1FF2D0Object2
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    Battle1FF2D0Color unk18;
    Battle1FF2D0Uv unk20;
    s64 unk28;
    Battle1FF2D0Uv unk30;
    s64 unk38;
    u8 unk40[1];
};

/**
 * @brief Write a colour with its alpha scaled, and the Q value after it.
 * @param out Receives both words.
 * @param color Packed colour.
 * @param alpha Alpha factor.
 */
static inline void set_color(u32* out, u32 color, float alpha)
{
    out[0] = scale_alpha(color, alpha);
    ((float*)out)[1] = 1.0f;
}

/**
 * @brief Draw the glowing icon of the player who controls a member. It is used in versus battles.
 * @param self Member panels.
 * @param member Place of the member.
 * @param buffer Packet to write to.
 * @param actor Actor whose controller selects the icon and its color.
 * TODO: My guess is that the icon shows the player's number.
 */
void draw_member_player_icon(BattleStatusPanel* self, s32 member, s32 buffer, BattleActor* actor)
{
    s32 offset = self->unk110 * member;
    Battle1FF2D0Object8* battle = (Battle1FF2D0Object8*)g_battle->status;
    u16 image_page = battle->unk56;
    u16 palette_block = battle->unk58;
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)palette_block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)image_page | 0x626C20000ULL | (u64)palette_block << 37 | 0x600000000000000ULL);
    Battle1FF2D0Object2* packet = (Battle1FF2D0Object2*)resident_packet_reserve((ResidentPacket*)buffer, 3);
    packet->unk00 = self->unk208;
    packet->unk08 = self->unk210;
    s32 kind = actor->controller;
    u32 color = D_3DC150[kind];
    float factor = 1.0f + 0.2f * func_004CC690(self->unk138);
    scale_rgb_in_place(color, factor);
    packet->unk10 = 0x256;
    set_color((u32*)((s64*)packet + 3), color, 1.0f);
    BattleImageRegion* image = get_image(D_3DC140[kind]);
    float width = 1.7f * ((float)(u32)image->width * self->unka8);
    float drop = 1.0f;
    s32 x = (float)self->unk98 + (self->unka8 * (41.0f + (self->unk128 + (float)offset)) - 0.5f * width);
    s32 y = (float)self->unk9c + 0.5f * (55.0f + self->unk12c) * self->unkac - 1.0f;
    float* uv = (float*)((s64*)packet + 4);
    set_uv(uv, image->uv_start);
    packet->unk28 = (s64)(x << 4) | (s64)(y << 4) << 16 | (s64)0xFFF3ED << 32;
    float* uv2 = (float*)((s64*)packet + 6);
    set_uv(uv2, image->uv_end);
    packet->unk38 = (s64)(s32)(16.0f * ((float)x + width)) | (s64)(s32)(16.0f * ((float)y + drop * (0.5f * (float)(u32)image->height * self->unkac))) << 16 |
                    (s64)0xFFF3ED << 32;
    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)packet->unk40);
}

struct Battle1FF940Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
    u8 unk69c[0x280C];
    u8 unk2ea8;
};

/**
 * @brief Project a point with the battle camera's matrix.
 * @param out Receives the projected point.
 * @param point Point.
 * @param root Object that holds the matrix.
 */
static inline void project_point(void* out, const void* point, BattleState* root)
{
    vu0_load_matrix((void*)((s32)root->app + 0x120));
    vu0_start_microprogram_vf5(point);
    vu0_wait_microprogram();
    vu0_read_vf6(out);
}

/**
 * @brief Watch a member's strategy, and float a sign over the member's head when it changes to or from strategy 5.
 * @param self Member panels.
 * @param index Place of the member.
 * @param buffer Packet to write to.
 * TODO: My guess is that the sign tells that the member is set to manual or back to automatic.
 */
void draw_strategy_sign(BattleStatusPanel* self, s32 index, s32 buffer)
{
    s32 last;
    u8* phase;
    float* fade;
    float* height;
    float* speed;
    s32 state;
    state = self->unk100[index]->unk38;
    phase = &self->unk263[index];
    last = self->unk260[index];
    fade = &self->unk194[index];
    height = &self->unk1a0[index];
    speed = &self->unk1ac[index];

    if (state != last)
    {
        Battle1FF940Object2* unit = (Battle1FF940Object2*)self->unkf0[index];
        unit->unk2ea8 = state;
        apply_ally_tactics((Battle28A6E0Object*)unit);
        bool changed = false;

        if (state != 5 && last == 5)
        {
            changed = true;
        }
        else if (state == 5 && last != 5)
        {
            changed = true;
        }

        if (changed)
        {
            (*phase) = 1;
            (*height) = -30.0f;
            (*speed) = 5.0f;
            (*fade) = 0.0f;
        }
    }

    float step = g_battle->frame_ticks;

    if (g_battle->status->pause_flags & 0x29)
    {
        step = 0.0f;
    }

    self->unk260[index] = state;
    s32 ticks = step;

    if ((*phase) == 0)
    {
        return;
    }

    switch ((*phase))
    {
    case 1:
        (*fade) += 0.084f * step;

        if ((*fade) > 1.0f)
        {
            (*fade) = 1.0f;
        }

        for (s32 i = 0; i < ticks; i++)
        {
            (*speed) -= 0.45f;

            if ((*speed) < 0.8f)
            {
                (*speed) = 0.8f;
            }

            (*height) += (*speed);
        }

        if ((*height) > 0.0f)
        {
            (*height) = 0.0f;
            (*phase) = 2;
        }

        break;
    case 2:
        (*speed) += step;

        if ((*speed) >= 40.0f)
        {
            (*speed) = -5.0f;
            (*phase) = 3;
        }

        break;
    default:
        for (s32 i = 0; i < ticks; i++)
        {
            (*speed) += 0.8f;
            (*height) += (*speed);
        }

        (*fade) -= 0.06f * step;

        if ((*fade) < 0.0f)
        {
            (*fade) = 0.0f;
            (*phase) = 0;
        }

        break;
    }

    BattleState* root = g_battle;
    Battle1FF940Object2* unit = (Battle1FF940Object2*)self->unkf0[index];
    FieldVec4A position = unit->unk60;
    FieldVec4A screen;
    float size = ((Battle1FF940Object2*)self->unkf0[index])->unk698;
    position.y -= 0.4f * size;
    project_point(&screen, &position, root);
    float offset_x = screen.x - 2048.0f;
    float offset_y = screen.y - 2048.0f;

    if (!(offset_x <= 288.0f && !(offset_x < -288.0f) && offset_y <= 240.0f && !(offset_y < -240.0f)) || screen.z < 0.0f)
    {
        return;
    }

    s32 depth = 0xFFF221;
    s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 6);

    for (s32 pass = 0; pass < 2; pass++)
    {
        s32 shift_y;
        s32 shift_x;
        u32 color;
        s32 kind;
        float scale;
        float stretch;

        if (pass == 0)
        {
            if (state == 5)
            {
                scale = 1.15f;
                color = D_1B6058;
                kind = D_1B6050;
            }
            else
            {
                color = D_1B605C;
                kind = D_1B6051;
                scale = 1.4f;
            }

            shift_y = 0;
            stretch = 1.18f;
            shift_x = 0;
        }
        else
        {
            kind = 50;
            color = 0x807C7C7C;
            scale = 1.0f;
            shift_y = -14;
            shift_x = 1;
            stretch = 1.0f;
        }

        *packet++ = self->unk208;
        *packet++ = self->unk210;
        *packet++ = 0x256;
        u32* tint = (u32*)packet++;
        set_color(tint, color, (*fade) * self->unk118);
        BattleImageRegion* image = get_image(kind);
        float width = (float)(u32)image->width * scale;
        s32 x = shift_x + (s32)(screen.x - 0.5f * width * self->unka8);
        s32 y = shift_y + ((s32)screen.y + (s32)(*height));
        float* uv = (float*)packet++;
        set_uv(uv, image->uv_start);
        *packet++ = pack_position(x, y, depth);
        float* uv2 = (float*)packet++;
        set_uv(uv2, image->uv_end);
        *packet++ = (s64)depth << 32 | ((s64)(s32)(16.0f * ((float)x + width * self->unka8)) |
                                        (s64)(s32)(16.0f * ((float)y + stretch * (0.5f * (float)(u32)image->height * self->unkac))) << 16);
    }

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)packet);
}

struct Battle200120Packet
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
 * @brief Fade a sign on a member's panel in while its strategy is 5 and out otherwise, and draw it.
 * @param self Member panels.
 * @param member Place of the member.
 * @param buffer Packet to write to.
 * TODO: My guess is that strategy 5 is manual control, because no AI tactic belongs to it.
 */
// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
void draw_member_manual_sign(BattleStatusPanel* self, s32 member, s32 buffer)
{
    float level = self->unk1b8[member];
    float step = g_battle->frame_ticks;
    bool closing;

    if (g_battle->status->pause_flags & 0x29)
    {
        step = 0.0f;
    }

    if (self->unk100[member]->unk38 != 5)
    {
        level -= 0.1f * step;

        if (level < 0.0f)
        {
            self->unk1b8[member] = 0.0f;
            return;
        }

        closing = true;
    }
    else
    {
        level += 0.1f * step;

        if (level > 1.0f)
        {
            level = 1.0f;
        }

        closing = false;
    }

    self->unk1b8[member] = level;
    level *= self->unk11c;

    if (level > 0.0f)
    {
        float shade = 1.0f + 0.19f * func_004CC690(self->unk13c);
        s32 offset;
        u32 color = (u32)(128.0f * shade) | (u32)(96.0f * shade) << 8 | (u32)(48.0f * shade) << 16 | 0x80000000;
        offset = self->unk110 * member;
        Battle200120Packet* packet = (Battle200120Packet*)resident_packet_reserve((ResidentPacket*)buffer, 3);
        packet->unk00 = self->unk208;
        packet->unk08 = self->unk210;
        packet->unk10 = 0x256;
        set_color((u32*)((s64*)packet + 3), color, level);
        s32 x = (float)self->unk98 + self->unka8 * (7.0f + self->unk128 + (float)offset);

        if (closing)
        {
            x += (12.0f - 12.0f * level);
        }
        else
        {
            x += (-12.0f + 12.0f * level);
        }

        s32 y = (float)self->unk9c + 0.5f * (61.0f + self->unk12c) * self->unkac - 1.0f;
        BattleImageRegion* image = get_image(31);
        float* uv = (float*)((s64*)packet + 4);
        set_uv(uv, image->uv_start);
        packet->unk28 = pack_position(x, y, 0xFFF3ED);
        float* uv2 = (float*)((s64*)packet + 6);
        set_uv(uv2, image->uv_end);
        packet->unk38 = pack_position((float)x + (float)(u32)image->width * self->unka8,
                                      (float)y + 0.9f * (level * (0.5f * (float)(u32)image->height * self->unkac)), 0xFFF3ED);
        resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)packet->unk40);
    }
}
#pragma pop

struct Battle2007A0Packet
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
 * @brief Draw the escape sign on a member's panel. It stands still once the member is out of the battle and blinks
 * before that.
 * @param self Member panels.
 * @param member Place of the member.
 * @param buffer Packet to write to.
 */
void draw_member_escape_sign(BattleStatusPanel* self, s32 member, s32 buffer)
{
    float level;
    u32 color;

    if (is_out_of_battle((const BattleObjectB84*)(self->unkf0[member])))
    {
        level = 1.0f;
        color = 0x5A8032;
    }
    else
    {
        level = self->unk148;
        color = 0x605080;
    }

    level *= self->unk11c;

    if (level > 0.0f)
    {
        s32 offset = self->unk110 * member;
        Battle2007A0Packet* packet = (Battle2007A0Packet*)resident_packet_reserve((ResidentPacket*)buffer, 3);
        u32 tint = 0x80000000;
        u32 shade = (u32)(128.0f * (0.35f + 0.65f * level));
        tint |= ((color & 0xFF) * shade) >> 7;
        tint |= (((color >> 8) & 0xFF) * shade) >> 7 << 8;
        tint |= (((color >> 16) & 0xFF) * shade) >> 7 << 16;
        packet->unk00 = self->unk208;
        packet->unk08 = self->unk210;
        packet->unk10 = 0x256;
        set_color((u32*)((s64*)packet + 3), tint, level);
        s32 x = (float)self->unk98 + self->unka8 * (7.0f + self->unk128 + (float)offset);
        s32 y = (float)self->unk9c + 0.5f * (58.0f + self->unk12c) * self->unkac;
        BattleImageRegion* image = get_image(33);
        float* uv = (float*)((s64*)packet + 4);
        set_uv(uv, image->uv_start);
        packet->unk28 = pack_position(x, y, 0xFFF3ED);
        float* uv2 = (float*)((s64*)packet + 6);
        set_uv(uv2, image->uv_end);
        packet->unk38 = pack_position((float)x + (float)(u32)image->width * self->unka8, (float)y + 0.5f * (float)(u32)image->height * self->unkac, 0xFFF3ED);
        resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)packet->unk40);
    }
}

struct Battle200C90Object4
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    u32 unk18;
    float unk1c;
    float unk20[2];
    s64 unk28;
    u32 unk30;
    float unk34;
    float unk38[2];
    s64 unk40;
    u32 unk48;
    float unk4c;
    float unk50[2];
    s64 unk58;
    u32 unk60;
    float unk64;
    float unk68[2];
    s64 unk70;
    s64 unk78;
    u8 unk80[1];
};

/**
 * @brief Get the grey of a brightness.
 * @param level Brightness from zero to one.
 * @return The colour.
 */
// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
static inline u32 make_gray(float level)
{
    u32 shade = (u32)(128.0f * level);
    return (shade << 16 | (shade << 8 | shade)) | 0x80000000;
}

/**
 * @brief Write a texture corner in ST coordinates.
 * @param out Receives S and T.
 * @param u Column in sixteenths of a texel.
 * @param v Row in sixteenths of a texel, in the upper half.
 */
static inline void set_corner_uv(float* out, const u32& u, const u32& v)
{
    out[0] = 0.00024414f * (float)(((u & 0xFFFF) | (v & 0xFFFF0000)) & 0xFFFF);
    out[1] = 0.00024414f * (float)((((u & 0xFFFF) | (v & 0xFFFF0000)) >> 16) & 0xFFFF);
}

/**
 * @brief Find an image of the first image table of a battle state.
 * @param battle Battle state.
 * @param index Image index.
 * @return Texture region of the image.
 */
static inline BattleImageRegion* get_image(const BattleState* battle, s32 index)
{
    return &((BattleImageRegion*)battle->status->image_table->unk04)[index];
}

/**
 * @brief Draw an icon for each condition a member suffers from: paralysis, petrification, freeze, silence, confusion
 * and poison.
 * @param self Member panels.
 * @param index Place of the member.
 * @param buffer Packet to write to.
 * @param actor Member.
 */
void draw_member_conditions(BattleStatusPanel* self, s32 index, s32 buffer, BattleActor* actor)
{
    s32 flags = character_flags(actor->record);

    if (flags & 0x7E)
    {
        s32 column = self->unk110 * index;

        for (s32 i = 0; i < 6; i++)
        {
            float offset_x;
            float offset_y;
            float level;
            float scale_x;
            float scale_y;
            float angle;
            s32 icon;
            bool visible;

            level = 1.0f;
            visible = false;
            scale_x = 0.85f;
            scale_y = 0.85f;
            angle = 0.0f;

            switch (i)
            {
            case 0:
                if (flags & 2)
                {
                    offset_y = 53.0f;

                    if (self->unk1c8 >= 3.0f)
                    {
                        offset_x = 14.0f;

                        if (self->unk1c8 >= 6.0f)
                        {
                            self->unk1c8 = 0.0f;
                        }
                    }
                    else
                    {
                        offset_x = 16.0f;
                    }

                    icon = 0x4D;
                    visible = true;
                }

                break;
            case 1:
                if (flags & 4)
                {
                    offset_x = 40.0f + 2.0f * func_004CC690(self->unk1c4);
                    offset_y = 53.0f + 2.0f * func_004CC4D0(self->unk1c4);
                    icon = 0x4B;
                    visible = true;
                }

                break;
            case 2:
                if (flags & 0x20)
                {
                    level = self->unk1cc;
                    icon = 0x4A;
                    offset_y = 53.0f;
                    offset_x = 64.0f;
                    visible = true;
                }

                break;
            case 3:
                if (flags & 0x40)
                {
                    scale_x = 1.0f;
                    scale_y = 1.0f;
                    offset_x = 10.0f;
                    offset_y = -6.0f + 3.0f * func_004CC690(self->unk1c4);
                    icon = 0x4F;
                    visible = true;
                }

                break;
            case 4:
                if (flags & 0x10)
                {
                    angle = -self->unk1d4;
                    offset_x = 41.0f;
                    offset_y = -6.0f;
                    icon = 0x4C;
                    visible = true;
                }

                break;
            case 5:
                if (flags & 8)
                {
                    scale_x = 0.8f + 0.15f * func_004CC690(self->unk1c4);
                    scale_y = scale_x;
                    offset_x = 66.0f;
                    offset_y = -6.0f;
                    icon = 0x4E;
                    visible = true;
                }

                break;
            }

            if (visible)
            {
                BattleImageRegion* image = get_image(g_battle, icon);
                u16 page = g_battle->status->image_address;
                u16 block = g_battle->status->palette_address;
                resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
                resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page | 0x626C20000ULL | (u64)block << 37 | (u64)image->unk0c << 56);
                Battle200C90Object4* packet = (Battle200C90Object4*)resident_packet_reserve((ResidentPacket*)buffer, 7);
                packet->unk00 = self->unk1f8;
                packet->unk08 = self->unk200;
                packet->unk10 = 0x254;
                float x[4];
                float y[4];
                float width = scale_x * (float)(u32)image->width;
                float height = scale_y * (float)(u32)image->height;
                float left = self->unk98 + self->unka8 * (column + (self->unk128 + offset_x) - 0.5f * width);
                float top = self->unk9c + self->unkac * (0.5f * (self->unk12c + offset_y - 0.5f * height));
                width *= self->unka8;
                height *= 0.5f * self->unkac;
                float right = left + width;
                float bottom = top + height;
                x[0] = left;
                y[0] = top;
                x[1] = right;
                y[1] = top;
                x[2] = left;
                y[2] = bottom;
                x[3] = right;
                y[3] = bottom;

                if (angle != 0.0f)
                {
                    float sine = func_004CC690(angle);
                    float cosine = func_004CC4D0(angle);
                    float center_x = self->unk98 + self->unka8 * (column + (self->unk128 + offset_x));
                    float center_y = self->unk9c + self->unkac * (0.5f * (self->unk12c + offset_y));

                    for (s32 j = 0; j < 4; j++)
                    {
                        float dx = x[j] - center_x;
                        float dy = y[j] - center_y;
                        x[j] = center_x + (dx * cosine - dy * sine);
                        y[j] = center_y + (dx * sine + dy * cosine);
                    }
                }

                u32* out = &packet->unk18;
                u32 color = make_gray(level);
                out[0] = color;
                ((float*)out)[1] = 1.0f;
                float* uv = packet->unk20;
                set_uv(uv, image->uv_start);
                packet->unk28 = pack_position(x[0], y[0], 0xFFF3ED);
                packet->unk30 = color;
                packet->unk34 = 1.0f;
                float* uv2 = packet->unk38;
                set_corner_uv(uv2, image->uv_end, image->uv_start);
                packet->unk40 = pack_position(x[1], y[1], 0xFFF3ED);
                packet->unk48 = color;
                packet->unk4c = 1.0f;
                float* uv3 = packet->unk50;
                set_corner_uv(uv3, image->uv_start, image->uv_end);
                packet->unk58 = pack_position(x[2], y[2], 0xFFF3ED);
                packet->unk60 = color;
                packet->unk64 = 1.0f;
                float* uv4 = packet->unk68;
                set_uv(uv4, image->uv_end);
                packet->unk70 = pack_position(x[3], y[3], 0xFFF3ED);
                packet->unk78 = 0;
                resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)packet->unk80);
            }
        }
    }
}
#pragma pop

struct Battle2017B0Sprite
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
 * @brief Draw HP, MP and fury of a member as numbers. The color shows a low or empty value.
 * @param self Member panels.
 * @param index Place of the member.
 * @param buffer Packet to write to.
 */
void draw_member_numbers(BattleStatusPanel* self, s32 index, s32 buffer)
{
    s32 offset = self->unk110 * index;
    Battle2017B0Sprite* packet = (Battle2017B0Sprite*)resident_packet_reserve((ResidentPacket*)buffer, 0x2D);
    float shift;
    float top;
    float scale_x;
    float scale_y;
    s32 origin_x = self->unk98;
    top = self->unk12c - 5.5f + 8.0f * (1.0f - self->unk11c);
    shift = self->unk128;
    scale_x = self->unka8;
    scale_y = self->unkac;
    s32 origin_y = self->unk9c;

    for (s32 i = 0; i < 3; i++)
    {
        LibCharacterRecord* record = self->unkfc[index];
        s32 value;
        u32 color;

        if (i == 0)
        {
            value = read_character_hp(record);
            value += 0x60C;

            if (value > 0x18CAB)
            {
                value = 0x18CAB;
            }

            value -= 0x60C;

            if (value < 0)
            {
                value = 0;
            }

            if (value <= 0)
            {
                color = 0x802C4490;
            }
            else if (is_hp_low((Battle290E00Object*)self->unkf0[index]) != 0)
            {
                color = 0x80207888;
            }
            else
            {
                color = 0x80808080;
            }
        }
        else if (i == 1)
        {
            value = read_character_mp(record);
            value += 0x27F;

            if (value > 0x1891E)
            {
                value = 0x1891E;
            }

            value -= 0x27F;

            if (value < 0)
            {
                value = 0;
            }

            float ratio = (float)value / (float)read_character_max_mp(record);

            if (value <= 0)
            {
                color = 0x802C4490;
            }
            else if (ratio < 0.3f)
            {
                color = 0x80207888;
            }
            else
            {
                color = 0x80808080;
            }
        }
        else
        {
            value = 0.0625f * record->scaled_fury;

            if (value > 100)
            {
                value = 100;
            }

            if (value < 0)
            {
                value = 0;
            }

            if (value <= 0)
            {
                color = 0x802C4490;
            }
            else if (value >= 100)
            {
                color = 0x80808080;
            }
            else
            {
                color = 0x80207888;
            }

            if (value <= 30)
            {
                float factor = 0.9f + 0.22f * func_004CC690(self->unk140);
                scale_rgb_in_place(color, factor);
            }
        }

        s8 text[16];
        func_0010D710(text, value, 0, 0x20);
        s32 length = func_0013CA60(text);
        float pen = 182.0f;
        const s64* tag = &self->unk208;

        if (i == 2)
        {
            color = scale_alpha(color, self->unk11c);
            BattleImageRegion* image = get_image(0x1E);
            float width = (float)(u32)image->width;
            float height = (float)(u32)image->height;
            pen -= width - 1.2f;
            packet->unk00 = tag[0];
            packet->unk08 = tag[1];
            packet->unk10 = 0x256;
            packet->unk18 = color;
            packet->unk1c = 1.0f;
            s32 x = (float)origin_x + scale_x * ((float)offset + (1.0f + shift + pen));
            s32 y = (float)origin_y + scale_y * ((3.0f + top + (float)(i * 24)) / 2.0f);
            float* uv = (float*)((s64*)packet + 4);
            set_uv(uv, image->uv_start);
            packet->unk28 = pack_fixed_position(x << 4, y << 4, 0xFFF3ED);
            float* uv2 = (float*)((s64*)packet + 6);
            set_uv(uv2, image->uv_end);
            packet->unk38 = pack_fixed_position((s32)(16.0f * ((float)x + width * scale_x)), (s32)(16.0f * ((float)y + height / 2.0f * scale_y)), 0xFFF3ED);
            packet++;
        }

        for (s32 j = 0; j < length; j++)
        {
            BattleImageRegion* image = get_image(text[length - 1 - j] - 0x1C);
            float width = (float)(u32)image->width;
            float height = (float)(u32)image->height;
            pen -= width - 1.2f;
            packet->unk00 = tag[0];
            packet->unk08 = tag[1];
            packet->unk10 = 0x256;
            packet->unk18 = color;
            packet->unk1c = 1.0f;
            s32 x = (float)origin_x + scale_x * ((float)offset + (shift + pen));
            s32 y = (float)origin_y + scale_y * (0.5f * (top - 1.0f + (float)(i * 24)));
            float* uv = (float*)((s64*)packet + 4);
            set_uv(uv, image->uv_start);
            packet->unk28 = pack_fixed_position(x << 4, y << 4, 0xFFF3ED);
            float* uv2 = (float*)((s64*)packet + 6);
            set_uv(uv2, image->uv_end);
            packet->unk38 = pack_fixed_position((s32)(16.0f * ((float)x + width * scale_x)), (s32)(16.0f * ((float)y + 0.5f * height * scale_y)), 0xFFF3ED);
            packet++;
        }
    }

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)packet);
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Draw the bars for HP, MP and fury of a member, with the part that was just lost and their labels.
 * @param self Member panels.
 * @param index Place of the member.
 * @param buffer Packet to write to.
 */
void draw_member_bars(BattleStatusPanel* self, s32 index, s32 buffer)
{
    s32 offset = self->unk110 * index;
    s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 0x2D);
    float base_x = self->unk128;
    float base_y = self->unk12c - 5.5f + 8.0f * (1.0f - self->unk11c);
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    s32 origin_x = self->unk98;
    s32 origin_y = self->unk9c;

    for (s32 i = 0; i < 3; i++)
    {
        float alpha;
        s32 width;
        s32 height;

        if (i == 2)
        {
            alpha = self->unk11c;
        }
        else
        {
            alpha = 1.0f;
        }

        {
            packet[0] = self->unk1e8;
            packet[1] = self->unk1f0;
            packet[2] = 0x24C;
            s32 x = (s32)((float)origin_x + scale_x * (94.0f + base_x + (float)offset));
            width = (s32)(102.0f * scale_x);
            height = (s32)(4.0f * scale_y);
            s32 y = (s32)((float)origin_y + scale_y * ((16.0f + base_y + (float)(i * 24)) / 2.0f));
            *(u32*)(packet + 3) = (u32)(112.0f * alpha) << 24 | 0x101010;
            packet[4] = (s64)(x * 16) | (s64)(y * 16) << 16 | (s64)0xFFF3ED << 32;
            packet[5] = (s64)(y * 16) << 16 | (s64)((x + width) * 16) | (s64)0xFFF3ED << 32;
            packet[6] = (s64)((x - 6) * 16) | (s64)((y + height) * 16) << 16 | (s64)0xFFF3ED << 32;
            packet[7] = (s64)((x - 6 + width) * 16) | (s64)((y + height) * 16) << 16 | (s64)0xFFF3ED << 32;
        }

        {
            s32 x = (s32)((float)origin_x + scale_x * (92.0f + base_x + (float)offset));
            width = (s32)(103.0f * scale_x);
            s32 y = (s32)((float)origin_y + scale_y * ((13.0f + base_y + (float)(i * 24)) / 2.0f));
            height = (s32)(4.0f * scale_y);
            packet[8] = self->unk1e8;
            packet[9] = self->unk1f0;
            packet[10] = 0x24C;
            *(u32*)(packet + 11) = scale_alpha(D_3DC100[i], alpha);
            packet[12] = (s64)(x * 16) | (s64)(y * 16) << 16 | (s64)0xFFF3ED << 32;
            packet[13] = (s64)(y * 16) << 16 | (s64)((x + width) * 16) | (s64)0xFFF3ED << 32;
            packet[14] = (s64)((x - 7) * 16) | (s64)((y + height) * 16) << 16 | (s64)0xFFF3ED << 32;
            packet[15] = (s64)((x - 7 + width) * 16) | (s64)((y + height) * 16) << 16 | (s64)0xFFF3ED << 32;
        }

        packet[16] = self->unk1e8;
        packet[17] = self->unk1f0;
        s32 x = (s32)((float)origin_x + scale_x * (93.0f + base_x + (float)offset));
        s32 y = (s32)((float)origin_y + scale_y * ((14.0f + base_y + (float)(i * 24)) / 2.0f));
        height = (s32)(3.0f * scale_y);

        {
            width = (s32)self->unk14c[index][i];
            packet[18] = 0x24C;
            *(u32*)(packet + 19) = make_color(alpha, 0x838C0);
            packet[20] = (s64)(x * 16) | (s64)(y * 16) << 16 | (s64)0xFFF3ED << 32;
            packet[21] = (s64)(y * 16) << 16 | (s64)((x + width) * 16) | (s64)0xFFF3ED << 32;
            packet[22] = (s64)((x - 6) * 16) | (s64)((y + height) * 16) << 16 | (s64)0xFFF3ED << 32;
            packet[23] = (s64)((x - 6 + width) * 16) | (s64)((y + height) * 16) << 16 | (s64)0xFFF3ED << 32;
        }

        float glow = 1.0f;
        s32 x2 = (s32)((float)origin_x + scale_x * (93.0f + base_x + (float)offset));
        packet[24] = self->unk1d8;
        packet[25] = self->unk1e0;
        LibCharacterRecord* record = self->unkfc[index];
        s32 current;
        s32 maximum;

        if (i == 0)
        {
            current = character_hp(record);
            maximum = character_max_hp(record);
        }
        else if (i == 1)
        {
            current = character_mp(record);
            maximum = character_max_mp(record);
        }
        else
        {
            current = (s32)(0.0625f * record->scaled_fury);
            maximum = 100;

            if ((float)current <= 30.0f)
            {
                glow = 0.8f + 0.2f * func_004CC690(self->unk140);
            }
        }

        packet[26] = 0x24C;
        width = (s32)(98.0f * scale_x * (float)current / (float)maximum);
        *(u32*)(packet + 27) = scale_rgb(scale_alpha(D_3DC110[i][0], alpha), glow);
        packet[28] = (s64)(x2 * 16) | (s64)(y * 16) << 16 | (s64)0xFFF3ED << 32;
        *(u32*)(packet + 29) = scale_rgb(scale_alpha(D_3DC110[i][1], alpha), glow);
        packet[30] = (s64)(y * 16) << 16 | (s64)((x2 + width) * 16) | (s64)0xFFF3ED << 32;
        *(u32*)(packet + 31) = scale_rgb(scale_alpha(D_3DC110[i][2], alpha), glow);
        packet[32] = (s64)((x2 - 6) * 16) | (s64)((y + height) * 16) << 16 | (s64)0xFFF3ED << 32;
        *(u32*)(packet + 33) = scale_rgb(scale_alpha(D_3DC110[i][3], alpha), glow);
        packet[34] = (s64)((x2 - 6 + width) * 16) | (s64)((y + height) * 16) << 16 | (s64)0xFFF3ED << 32;
        packet[35] = 0;
        packet += 36;
    }

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)packet);
    u16 page = g_battle->status->image_address;
    u16 block = g_battle->status->palette_address;
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page | 0x626C20000ULL | (u64)block << 37);
    packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 9);

    for (s32 i = 0; i < 3; i++)
    {
        packet[0] = self->unk208;
        packet[1] = self->unk210;
        u32 color;

        if (i == 2)
        {
            color = make_color(self->unk11c, 0x808080);
        }
        else
        {
            color = 0x80808080;
        }

        packet[2] = 0x256;
        set_color((u32*)(packet + 3), color);
        BattleImageRegion* image = get_image(D_1B6048[i]);
        s32 x = (s32)((float)origin_x + scale_x * (80.0f + base_x + (float)offset));
        s32 y = (s32)((float)origin_y + scale_y * ((base_y + 23.5f * (float)i) / 2.0f));
        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = (s64)(x * 16) | (s64)(y * 16) << 16 | (s64)0xFFF3ED << 32;
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        packet[7] = (s64)(s32)(16.0f * ((float)x + (float)(u32)image->width * scale_x)) |
                    (s64)(s32)(16.0f * ((float)y + (float)(u32)image->height / 2.0f * scale_y)) << 16 | (s64)0xFFF3ED << 32;
        packet += 8;
    }

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)packet);
}
#pragma pop

struct Battle203B70ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle203B70Object
{
    u8 unk00[0x2C];
    union
    {
    u8 unk2c;
    Battle203B70ObjectBits2c unk2c_bits;
    };
    u8 unk2d[0x37];
    s32 unk64;
    Battle203B70Object2* unk68;
    u8 unk6c[0x4];
    s32 unk70;
};

struct Battle203B70Object2
{
    u8 unk00[0x2];
    u8 unk02;
    u8 unk03[0x5];
    u8 unk08;
    u8 unk09[0x51];
    u16 unk5a;
    u16 unk5c;
};

struct Battle203B70Object3
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    u32 unk18;
    u8 unk1c[0x4];
    s64 unk20;
    s64 unk28;
    s64 unk30;
    s64 unk38;
};

struct Battle203B70Packet
{
    GsGifTag tag;
    s64 unk10;
    u32 unk18;
    float unk1c;
    s64 unk20;
    s64 unk28;
    s64 unk30;
    s64 unk38;
    u8 unk40[1];
};

/**
 * @brief Write a colour scaled by a brightness and a texture Q of one.
 * @param out Vertex colour.
 * @param color Colour.
 * @param level Brightness.
 */
// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
static inline void set_lit_color(u32* out, u32 color, float level)
{
    out[0] = scale_rgb(color, level);
    ((float*)out)[1] = 1.0f;
}

/**
 * @brief Pack the middle of a texel as a GS UV value.
 * @param u Column.
 * @param v Row.
 * @return The packed value.
 */
static inline s64 pack_uv(s32 u, s32 v)
{
    return ((u << 4) + 8) | ((v << 4) + 8) << 16;
}

/**
 * @brief Draw the face of a member. It shakes after damage, turns gray when the member is down and glows when it is
 * the shown target.
 * @param self Member panels.
 * @param member Place of the member.
 * @param buffer Packet to write to.
 * @param record Record of the member.
 * @param actor Actor of the member.
 */
void draw_member_portrait(BattleStatusPanel* self, s32 member, s32 buffer, LibCharacterRecord* record, s32 actor)
{
    s32 offset = self->unk110 * member;
    s32 fallen = character_flags(record);
    fallen &= 1;
    Battle203B70Object2* battle = ((Battle203B70Object*)g_battle)->unk68;
    u16 page = battle->unk5a;
    u16 row = battle->unk5c;

    if (fallen != 0)
    {
        row += 12;
    }
    else
    {
        row += (u16)(member * 256 / 64);
    }

    resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)row << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page | 0x5E1B10000ULL | (u64)row << 37);
    Battle203B70Object3* packet = (Battle203B70Object3*)resident_packet_reserve((ResidentPacket*)buffer, 16);
    s32 shake_x = 0;
    s32 shake_y = 0;

    if (self->unk228[member] > 0 && !(((Battle203B70Object*)g_battle)->unk68->unk02 & 0x29))
    {
        s32 range = self->unk228[member] * 8 / 30;
        shake_x = func_0010CC40(-range, range);
        shake_y = func_0010CC40(-range, range);
    }

    u32 back_color = 0x60060E18;
    u32 color;

    if (fallen != 0)
    {
        color = 0x805E706E;
        back_color = 0x6010141C;
    }
    else if (is_out_of_battle((const BattleObjectB84*)((void*)self->unkf0[member])))
    {
        color = 0x4C807A78;
        back_color = 0x14000000;
    }
    else
    {
        color = 0x80808080;
    }

    s32 u = member * 72;
    s32 x, y, width, height;

    if (((Battle203B70Object*)g_battle)->unk68->unk08 & 1)
    {
        x = (float)shake_x + ((float)self->unk98 + self->unka8 * (12.0f + self->unk128 + (float)offset));
        y = (float)shake_y + ((float)self->unk9c + 0.5f * (self->unk12c - 10.0f) * self->unkac);
        width = 3.0f + 0.75f * (72.0f * self->unka8);
        height = 36.0f * self->unkac;
    }
    else
    {
        x = (float)shake_x + ((float)self->unk98 + self->unka8 * (5.0f + self->unk128 + (float)offset));
        y = (float)shake_y + ((float)self->unk9c + 0.5f * (self->unk12c - 8.0f) * self->unkac);
        width = 72.0f * self->unka8;
        height = 36.0f * self->unkac;
    }

    if (back_color != 0)
    {
        packet->unk00 = self->unk1e8;
        packet->unk08 = self->unk1f0;
        packet->unk10 = 0x24C;
        packet->unk18 = back_color;
        packet->unk20 = pack_position(x, y, 0xFFF3ED);
        packet->unk28 = (s64)(y << 4) << 16 | (s64)((x + width) << 4) | (s64)0xFFF3ED << 32;
        packet->unk30 = pack_position(x, y + height, 0xFFF3ED);
        packet->unk38 = pack_position(x + width, y + height, 0xFFF3ED);
        packet++;
    }

    float level;

    if (((Battle203B70Object*)g_battle)->unk2c_bits.bit7 == 0 &&
        (((Battle203B70Object*)g_battle)->unk70 == actor || (((Battle203B70Object*)g_battle)->unk64 & 9) == 9))
    {
        level = 0.82f + 0.25f * func_004CC690(self->unk114);
    }
    else
    {
        level = 1.0f;
    }

    self->unk108 = ((Battle203B70Object*)g_battle)->unk64 & 9;
    self->unk10c = ((Battle203B70Object*)g_battle)->unk70;
    Battle203B70Packet* image = (Battle203B70Packet*)packet;
    image->tag.tag = 0x6400000000000001;
    image->tag.registers = 0;
    image->tag.fields.register0 = GIF_REGISTER_PRIM;
    image->tag.fields.register1 = GIF_REGISTER_RGBAQ;
    image->tag.fields.register2 = GIF_REGISTER_UV;
    image->tag.fields.register3 = GIF_REGISTER_XYZ2;
    image->tag.fields.register4 = GIF_REGISTER_UV;
    image->tag.fields.register5 = GIF_REGISTER_XYZ2;
    image->unk10 = 0x356;
    set_lit_color((u32*)((s64*)image + 3), color, level);
    x += 2;
    y += 2;
    width -= 4;
    height -= 4;
    image->unk20 = pack_uv(u, 0);
    image->unk28 = pack_position(x, y, 0xFFF3ED);
    image->unk30 = pack_uv(u + 72, 72);
    image->unk38 = pack_position(x + width, y + height, 0xFFF3ED);
    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)image->unk40);
}
#pragma pop

struct Battle204370Object
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    u32 unk18;
    u8 unk1c[0x4];
    s64 unk20;
    u32 unk28;
    u8 unk2c[0x4];
    s64 unk30;
    u32 unk38;
    u8 unk3c[0x4];
    s64 unk40;
    u32 unk48;
    u8 unk4c[0x4];
    s64 unk50;
    s64 unk58;
    u8 unk60[1];
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Scale a color's alpha.
 * @param color Color to change.
 * @param alpha Scale, 30 for the full alpha.
 */
static inline void fade_color_by_ticks(u32& color, s32 alpha)
{
    u32 scaled = (color >> 0x18) & 0xFF;
    scaled = scaled * alpha / 30;
    color = scaled << 0x18 | (color & 0xFFFFFF);
}

/**
 * @brief Draw a red gradient behind a member's panel that fades with the time since the damage.
 * @param self Member panels.
 * @param index Place of the member.
 * @param buffer Packet to write to.
 */
void draw_member_damage_tint(BattleStatusPanel* self, s32 index, s32 buffer)
{
    if (self->unk11c >= 1.0f)
    {
        s32 offset = self->unk110 * index;
        Battle204370Object* packet = (Battle204370Object*)resident_packet_reserve((ResidentPacket*)buffer, 6);
        packet->unk00 = self->unk1d8;
        packet->unk08 = self->unk1e0;
        s32 x = self->unk98 + self->unka8 * (self->unk128 + offset);
        s32 y = self->unk9c + (self->unk12c - 15.0f) / 2.0f * self->unkac;
        s32 width = 200.0f * self->unka8;
        s32 height = 46.0f * self->unkac;
        u32 colors[2];
        colors[0] = 0x580830C8;
        colors[1] = 0xC81040E0;

        for (s32 i = 0; i < 2; i++)
        {
            fade_color_by_ticks(colors[i], self->unk228[index]);
        }

        packet->unk10 = 0x24C;
        packet->unk18 = colors[0];
        packet->unk20 = pack_position(x, y, 0xFFF3EB);
        packet->unk28 = colors[0];
        packet->unk30 = (s64)(y << 4) << 0x10 | (s64)((x + width) << 4) | (s64)0xFFF3EB << 0x20;
        packet->unk38 = colors[1];
        packet->unk40 = pack_position(x, y + height, 0xFFF3EB);
        packet->unk48 = colors[1];
        packet->unk50 = pack_position(x + width, y + height, 0xFFF3EB);
        packet->unk58 = 0;
        resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)packet->unk60);
    }
}
#pragma pop

struct Battle2045B0Tag
{
    s64 unk00;
    s64 unk08;
};

struct Battle2045B0Object2
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    u32 unk18;
    u8 unk1c[0x4];
    s64 unk20;
    u32 unk28;
    u8 unk2c[0x4];
    s64 unk30;
    u32 unk38;
    u8 unk3c[0x4];
    s64 unk40;
    u32 unk48;
    u8 unk4c[0x4];
    s64 unk50;
    s64 unk58;
};

struct Battle2045B0Object3
{
    Battle2045B0Tag unk00;
    s64 unk10;
    u32 unk18;
    u8 unk1c[0x4];
    s64 unk20;
    s64 unk28;
    s64 unk30;
    s64 unk38;
};

/**
 * @brief Pack a screen position as a GS XYZ2 value in front of everything.
 * @param x X in pixels.
 * @param y Y in pixels.
 * @return The packed value.
 */
// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
static inline s64 pack_position_yx(s32 x, s32 y)
{
    return (s64)(y << 4) << 16 | (s64)(x << 4) | (s64)0xFFF3E3 << 32;
}

/**
 * @brief Scale a colour's alpha.
 * @param color Colour to change.
 * @param alpha Scale in sixty-fourths.
 */
static inline void fade_color_fixed(u32& color, float alpha)
{
    color = (color & 0xFFFFFF) | ((color & 0xFF000000) >> 24) * (u32)alpha >> 6 << 24;
}

/**
 * @brief Draw the glow and the frame of the controlled member's panel, and slide them when another member is chosen.
 * @param self Member panels.
 * @param member Place of the controlled member.
 * @param buffer Packet to write to.
 */
void draw_controlled_member_frame(BattleStatusPanel* self, s32 member, s32 buffer)
{
    if (self->unk11c >= 1.0f)
    {
        if (self->unk258 != g_battle->status->controlled_member)
        {
            self->unk130 = 0.0f;
        }

        self->unk258 = g_battle->status->controlled_member;
        s32 offset = self->unk110 * member;
        s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 12);

        if (!(g_battle->status->pause_flags & 0x29))
        {
            float delta = (float)offset - self->unk134;
            delta = delta / (4.0f / (float)g_battle->frame_ticks);
            self->unk134 += delta;
        }

        s32 x = self->unk98 + self->unka8 * (self->unk128 + self->unk134);
        s32 y = self->unk9c + (self->unk12c - 15.0f) / 2.0f * self->unkac;
        s32 width = 200.0f * self->unka8;
        s32 height = 46.0f * self->unkac;
        u32 colors[2];
        colors[0] = 0x20C05002;
        colors[1] = 0x78D0C808;

        for (s32 i = 0; i < 2; i++)
        {
            fade_color_fixed(colors[i], 52.0f + 28.0f * func_004CC690(self->unk130));
        }

        Battle2045B0Object2* quad = (Battle2045B0Object2*)packet;
        quad->unk00 = self->unk1d8;
        quad->unk08 = self->unk1e0;
        quad->unk10 = 0x24C;
        quad->unk18 = colors[0];
        quad->unk20 = pack_position(x, y, 0xFFF3E3);
        quad->unk28 = colors[0];
        quad->unk30 = pack_position_yx(x + width, y);
        quad->unk38 = colors[1];
        quad->unk40 = pack_position(x, y + height, 0xFFF3E3);
        quad->unk48 = colors[1];
        quad->unk50 = pack_position(x + width, y + height, 0xFFF3E3);
        quad->unk58 = 0;
        packet += 12;

        if (!(g_battle->status->pause_flags & 0x29))
        {
            float step = g_battle->frame_ticks;

            switch (self->unk25d)
            {
            case 0:
                self->unk144 += 0.095f * step;

                if (self->unk144 > 0.95f)
                {
                    self->unk144 = 0.95f;
                    self->unk25d++;
                }

                break;
            case 1:
                self->unk25c += (u8)(s32)step;

                if (self->unk25c > 0x1C)
                {
                    self->unk25c = 0;
                    self->unk25d++;
                }

                break;
            case 2:
                self->unk144 -= 0.095f * step;

                if (self->unk144 < 0.25f)
                {
                    self->unk144 = 0.25f;
                    self->unk25d++;
                }
            default:
                self->unk25c += (u8)(s32)step;

                if (self->unk25c > 0xF)
                {
                    self->unk25c = 0;
                    self->unk25d = 0;
                }

                break;
            }
        }

        Battle2045B0Tag* tag = (Battle2045B0Tag*)&self->unk1e8;

        for (s32 j = 0; j < 4; j++)
        {
            Battle2045B0Object3* edge = (Battle2045B0Object3*)packet;
            edge->unk00 = *tag;
            edge->unk10 = 0x24C;
            float level = 0.21f + 0.75f * self->unk144;
            u32 color = (u32)(12.0f * level) | (u32)(168.0f * level) << 8 | (u32)(176.0f * level) << 16 | 0x80000000;
            edge->unk18 = scale_alpha(color, self->unk144);

            if (j == 0)
            {
                edge->unk20 = pack_position(x, y - 2, 0xFFF3E3);
                edge->unk28 = pack_position_yx(x + width, y - 2);
                edge->unk30 = pack_position(x, y, 0xFFF3E3);
                edge->unk38 = pack_position_yx(x + width, y);
                packet += 8;
            }
            else if (j == 1)
            {
                edge->unk20 = pack_position_yx(x + width, y);
                edge->unk28 = pack_position_yx(x + width + 2, y);
                edge->unk30 = pack_position(x + width, y + height, 0xFFF3E3);
                edge->unk38 = pack_position(x + width + 2, y + height, 0xFFF3E3);
                packet += 8;
            }
            else if (j == 2)
            {
                edge->unk20 = pack_position(x, y + height, 0xFFF3E3);
                edge->unk28 = pack_position(x + width, y + height, 0xFFF3E3);
                edge->unk30 = pack_position(x, y + height + 2, 0xFFF3E3);
                edge->unk38 = pack_position(x + width, y + height + 2, 0xFFF3E3);
                packet += 8;
            }
            else
            {
                edge->unk20 = pack_position(x - 2, y, 0xFFF3E3);
                edge->unk28 = pack_position(x, y, 0xFFF3E3);
                edge->unk30 = pack_position(x - 2, y + height, 0xFFF3E3);
                edge->unk38 = pack_position(x, y + height, 0xFFF3E3);
                packet += 8;
            }
        }

        resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)packet);
    }
}
#pragma pop

struct Battle204CA0Object
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle204CA0Object2
{
    GsGifTag tag;
    s64 unk10;
    s64 unk18;
    u8 unk20[1];
};

struct Battle204CA0Object4Bits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle204CA0Object4
{
    u8 unk00[0x2C];
    union
    {
    u8 unk2c;
    Battle204CA0Object4Bits2c unk2c_bits;
    };
    u8 unk2d[0x3B];
    Battle204CA0Object8* unk68;
};

struct Battle204CA0Object8Bits7
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle204CA0Object8
{
    u8 unk00;
    u8 unk01[0x6];
    union
    {
    u8 unk07;
    Battle204CA0Object8Bits7 unk07_bits;
    };
};

/**
 * @brief Fill the current packet with the panels of all three members.
 * @param self Member panels.
 */
void draw_member_panels(BattleStatusPanel* self)
{
    self->unkbc[self->unkbf] = 0;
    Battle204CA0Object* buffer = (Battle204CA0Object*)self->packets[self->unkbf];
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    self->func_slot74((s32)buffer);
    buffer->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)buffer, *(s64*)0x4ED330);
    Battle204CA0Object* current_buffer = (Battle204CA0Object*)self->packets[self->unkbf];
    Battle204CA0Object2* header = (Battle204CA0Object2*)resident_packet_reserve((ResidentPacket*)current_buffer, 2);
    header->tag.tag = 0x1000000000000001;
    header->tag.registers = 0;
    header->tag.fields.register0 = GIF_REGISTER_AD;
    header->unk10 = 0x5000D;
    header->unk18 = 0x48;
    resident_packet_align_cursor((ResidentPacket*)current_buffer, (u8*)(s32)header->unk20);

    for (s32 i = 0; i < 3; i++)
    {
        BattleActor* controlled = self->unkf0[i];

        if (controlled != 0 && controlled->battle_slot == ((Battle204CA0Object4*)g_battle)->unk68->unk00 &&
            ((Battle204CA0Object4*)g_battle)->unk2c_bits.bit7 == 0)
        {
            draw_controlled_member_frame(self, i, (s32)buffer);
            break;
        }
    }

    for (s32 j = 0; j < 3; j++)
    {
        LibCharacterRecord* record = self->unkfc[j];

        if (record->character_id != 0)
        {
            if (self->unk228[j] > 0)
            {
                draw_member_damage_tint(self, j, (s32)buffer);
            }

            draw_member_portrait(self, j, (s32)buffer, record, (s32)self->unkf0[j]);
            BattleActor* actor = self->unkf0[j];

            if (actor != 0)
            {
                draw_member_conditions(self, j, (s32)buffer, actor);
            }

            draw_member_bars(self, j, (s32)buffer);
            draw_member_numbers(self, j, (s32)buffer);

            if (((Battle204CA0Object4*)g_battle)->unk68->unk07_bits.bit6 != 0 && battle_actor_is_down(self->unkf0[j]) == 0)
            {
                draw_member_escape_sign(self, j, (s32)buffer);
            }
            else if (((Battle204CA0Object4*)g_battle)->unk2c_bits.bit7 == 0)
            {
                draw_member_manual_sign(self, j, (s32)buffer);
            }

            if (((Battle204CA0Object4*)g_battle)->unk2c_bits.bit7 != 0)
            {
                draw_member_player_icon(self, j, (s32)buffer, self->unkf0[j]);
            }

            draw_strategy_sign(self, j, (s32)buffer);
        }
    }

    self->func_slot78((s32)buffer);
    self->unkbc[self->unkbf] = 1;
}

struct Battle204FA0Object
{
    u8 unk00[0x18];
    Battle204FA0Object3* unk18;
    u8 unk1c[0x3C];
    float unk58;
    u8 unk5c[0x8];
    s32 unk64;
    Battle204FA0Object4* unk68;
    u8 unk6c[0x4];
    s32 unk70;
};

struct Battle204FA0Object4Bits7
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle204FA0Object4
{
    u8 unk00[0x1];
    u8 unk01;
    u8 unk02;
    u8 unk03[0x4];
    union
    {
    u8 unk07;
    Battle204FA0Object4Bits7 unk07_bits;
    };
};

struct Battle204FA0Object3
{
    u8 unk00[0x90];
    s32 unk90;
};

/**
 * @brief Get the battle's record at unk68.
 * @param battle Battle data.
 * @return The record.
 */
static inline Battle204FA0Object4* get_setup(const Battle204FA0Object* battle)
{
    return battle->unk68;
}

/**
 * @brief Slide the panels in, keep the bars and icons moving during the battle, and slide the panels out at its end.
 */
void BattleClass15C500::update()
{
    BattleStatusPanel* self = (BattleStatusPanel*)this;
    float time = ((Battle204FA0Object*)g_battle)->unk58;
    s32 frames = time;
    u8 phase = ((Battle204FA0Object*)g_battle)->unk68->unk01;

    if (phase >= 6 && !(get_setup(((Battle204FA0Object*)g_battle))->unk07 & 7) && self->unk11c > 0.0f)
    {
        self->unk11c -= 0.03f * time;
        self->unk120 += 0.18f * time;

        if (self->unk120 > 6.0f)
        {
            self->unk120 = 6.0f;
        }

        if (self->unk11c < 0.0f)
        {
            self->unk11c = 0.0f;
        }
    }

    if (phase >= 8 && self->unk104 == 0)
    {
        self->unk104 = 1;
    }

    if (phase >= 9)
    {
        self->unkbe = 0;
        ((Battle204FA0Object*)g_battle)->unk18->unk90 = 0;
        func_004D65C0(self);
        self->func_slot10();
        return;
    }

    if (((Battle204FA0Object*)g_battle)->unk68->unk02 & 0x29)
    {
        time = 0.0f;
        frames = 0;
    }
    else
    {
        switch (self->unk218)
        {
        case 0:
            s32 wait = self->unk21c;

            wait += frames;

            if (wait > 15)
            {
                self->unkbe = 1;
                wait = 0;
                self->unkb8 = 1.0f;
                self->unk218++;
            }

            self->unk21c = wait;
            break;
        case 1:
            for (s32 i = 0; i < frames; i++)
            {
                self->unk124 += 2.85f;

                if (self->unk124 > -1.0f)
                {
                    self->unk124 = -1.0f;
                }

                self->unk120 += self->unk124;
            }

            if (self->unk120 < 0.0f)
            {
                self->unk120 = 0.0f;
                self->unk218++;
            }

            self->unk12c = 354.0f + self->unk120;
            break;
        case 2:
            if (self->unk104 != 0)
            {
                self->unk124 = 29.2f;
                self->unk218++;
            }

            self->unk12c = 354.0f + self->unk120;
            break;
        case 3:
            self->unk118 -= 0.125f;

            if (self->unk118 < 0.0f)
            {
                self->unk118 = 0.0f;
            }

            for (s32 i = 0; i < frames; i++)
            {
                self->unk124 -= 2.9f;

                if (self->unk124 < 2.0f)
                {
                    self->unk124 = 2.0f;
                }

                self->unk120 += self->unk124;
            }

            if (self->unk120 > 120.0f)
            {
                self->unk120 = 120.0f;
                self->unk218++;
            }

            self->unk12c = 354.0f + self->unk120;
            break;
        default:
            self->unkbe = 0;
            ((Battle204FA0Object*)g_battle)->unk18->unk90 = 0;
            func_004D65C0(self);
            self->func_slot10();
            return;
        }
    }

    self->unk1d0 -= time;

    if (self->unk1cc == 1.0f && self->unk1d0 <= 0.0f)
    {
        self->unk1cc = 1.95f;
        self->unk1d0 = 75.0f;
    }

    self->unk130 += 0.065f * time;
    self->unk13c += 0.058f * time;
    self->unk138 += 0.078f * time;
    self->unk140 += 0.17f * time;
    self->unk114 += 0.14f * time;
    self->unk1c4 += 0.1f * time;
    self->unk1c8 += time;
    self->unk1d4 += 0.025f * time;

    if (self->unk1cc > 1.0f)
    {
        self->unk1cc -= 0.1f * time;
    }
    else
    {
        self->unk1cc = 1.0f;
    }

    if (self->unk10c != ((Battle204FA0Object*)g_battle)->unk70 || self->unk108 != (((Battle204FA0Object*)g_battle)->unk64 & 9))
    {
        self->unk114 = 5.0f;
    }

    if (self->unk130 > 500000.0f)
    {
        self->unk130 = 0.0f;
    }

    if (self->unk13c > 500000.0f)
    {
        self->unk13c = 0.0f;
    }

    if (self->unk138 > 500000.0f)
    {
        self->unk138 = 0.0f;
    }

    if (self->unk140 > 500000.0f)
    {
        self->unk140 = 0.0f;
    }

    if (self->unk1c4 > 500000.0f)
    {
        self->unk1c4 = 0.0f;
    }

    if (self->unk1c8 > 500000.0f)
    {
        self->unk1c8 = 0.0f;
    }

    if (self->unk1d4 > 400000.0f)
    {
        self->unk1d4 = 0.0f;
    }

    if (self->unk114 > 400000.0f)
    {
        self->unk114 = 0.0f;
    }

    for (s32 j = 0; j < 3; j++)
    {
        if (self->unkfc[j]->character_id != 0)
        {
            if (self->unk228[j] > 0)
            {
                s32 left = self->unk228[j] - frames;

                if (left < 0)
                {
                    left = 0;
                }

                self->unk228[j] = left;
            }

            for (s32 i = 0; i < 3; i++)
            {
                s32 delay = self->unk234[j][i];
                float shown = self->unk14c[j][i];
                float width = self->unk170[j][i];
                s32 current;
                s32 maximum;

                if (delay > 0)
                {
                    delay -= frames;

                    if (delay < 0)
                    {
                        delay = 0;
                    }
                }

                if (delay <= 0 && shown > 0.0f)
                {
                    shown -= 1.85f * time;

                    if (shown < 0.0f)
                    {
                        shown = 0.0f;
                    }
                }

                LibCharacterRecord* record = self->unkfc[j];

                if (i == 0)
                {
                    current = character_hp(record);
                    maximum = character_max_hp(record);
                }
                else if (i == 1)
                {
                    current = character_mp(record);
                    maximum = character_max_mp(record);
                }
                else
                {
                    current = 0.0625f * record->scaled_fury;
                    maximum = 100;
                }

                float target = 98.0f * self->unka8 * current / maximum;

                if (width != target)
                {
                    shown = width;
                    delay = 20;
                }

                self->unk234[j][i] = delay;
                self->unk14c[j][i] = shown;
                self->unk170[j][i] = target;
            }
        }
    }

    if (((Battle204FA0Object*)g_battle)->unk68->unk07_bits.bit6 && !(get_setup(((Battle204FA0Object*)g_battle))->unk02 & 0x29))
    {
        switch (self->unk25f)
        {
        case 0:
            self->unk148 += 0.125f * time;

            if (self->unk148 >= 1.0f)
            {
                self->unk148 = 1.0f;
                self->unk25f++;
            }

            break;
        case 1:
            self->unk25e += frames;

            if (self->unk25e > 20)
            {
                self->unk25e = 0;
                self->unk25f++;
            }

            break;
        case 2:
            self->unk148 -= 0.125f * time;

            if (self->unk148 <= 0.25f)
            {
                self->unk148 = 0.25f;
                self->unk25f++;
            }
        default:
            self->unk25e += frames;

            if (self->unk25e > 8)
            {
                self->unk25e = 0;
                self->unk25f = 0;
            }

            break;
        }
    }

    if (self->unkb8 > 0.0f)
    {
        draw_member_panels(self);
        self->unkbe = 1;
    }
    else
    {
        self->unkbe = 0;
    }
}

/** @brief Destroy the panels. */
BattleClass15C500::~BattleClass15C500()
{
}

struct Battle205BD0Object10
{
    s32 unk00[3];
};

struct Battle205BD0Object11
{
    float unk00[3];
};

struct Battle205BD0Object12
{
    s32 unk00[3];
};

struct Battle205BD0Object9
{
    s32 unk00;
    u8 unk04[0x61];
    s8 unk65;
    u8 unk66[0x6];
    s16 unk6c;
    u8 unk6e[0x22];
    LibPacketBuffer* unk90[2];
    u8 unk98[0x10];
    float unka8;
    u8 unkac[0x24];
    s32 unkd0;
    u8 unkd4[0x1C];
    s32 unkf0[3];
    Battle205BD0Object4* unkfc;
    Battle205BD0Object5* unk100;
    s8 unk104;
    u8 unk105;
    u8 unk106[0x2];
    s32 unk108;
    s32 unk10c;
    s32 unk110;
    float unk114;
    float unk118;
    float unk11c;
    float unk120;
    float unk124;
    float unk128;
    float unk12c;
    s32 unk130;
    float unk134;
    s32 unk138;
    s32 unk13c;
    s32 unk140;
    float unk144;
    s32 unk148;
    Battle205BD0Object10 unk14c[3];
    Battle205BD0Object11 unk170[6];
    float unk1b8[3];
    float unk1c4;
    float unk1c8;
    float unk1cc;
    float unk1d0;
    float unk1d4;
    u8 unk1d8[16];
    u8 unk1e8[16];
    u8 unk1f8[16];
    u8 unk208[16];
    s32 unk218;
    s32 unk21c;
    s32 unk220;
    s32 unk224;
    s32 unk228[3];
    Battle205BD0Object12 unk234[3];
    s32 unk258;
    s8 unk25c;
    s8 unk25d;
    s8 unk25e;
    s8 unk25f;
    u8 unk260[3];
    s8 unk263[3];
};

struct Battle205BD0Object3Bits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle205BD0Object3Bits2d
{
    u8 bit0 : 3;
    u8 bit3 : 2;
    u8 bit5 : 2;
    u8 bit7 : 1;
};

struct Battle205BD0Object3
{
    u8 unk00[0x4];
    BattleData_4* unk04;
    u8 unk08[0x10];
    BattleData_18* unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle205BD0Object3Bits2c unk2c_bits;
    };
    union
    {
    u8 unk2d;
    Battle205BD0Object3Bits2d unk2d_bits;
    };
    u8 unk2e[0x3A];
    BattleStatus* unk68;
};

struct Battle205BD0Object4
{
    LibCharacterRecord* unk00[1];
};

struct Battle205BD0Object5
{
    Battle205BD0Object15* unk00[1];
};

struct Battle205BD0Object7
{
    u8 unk00[0x78];
    s32 unk78[11];
};

struct Battle205BD0Object15
{
    u8 unk00[0x38];
    u8 unk38;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Read the first byte of a checked block.
 * @param block The block.
 * @return The byte, or zero for a failed checksum.
 */
static inline s32 get_count(BattleData_4* block)
{
    if (block->unka4 != func_00457470(block->unka6, &block->unk26, (u8*)&block->unka4 - &block->unk26))
    {
        return 0;
    }

    return block->unk26;
}

/** @brief Create the packets, and set the bars of every member from its current HP, MP and fury. */
BattleClass15C500::BattleClass15C500()
{
    Battle205BD0Object9* self = (Battle205BD0Object9*)this;
    type_id = 0x4003;
    self->unk218 = 0;
    self->unk21c = 0;
    self->unk220 = 0;
    self->unk224 = 0;
    create_packets(self->unk90, 0x31E);
    init_shaded_quad_tag((GsGifTag*)self->unk1d8);
    init_flat_quad_tag((GsGifTag*)self->unk1e8);
    init_shaded_sprite_tag((GsGifTag*)((s32)self->unk1f8));
    init_sprite_tag((GsGifTag*)self->unk208);
    self->unkfc = (Battle205BD0Object4*)((Battle205BD0Object3*)g_battle)->unk18->party_records;
    self->unk100 = (Battle205BD0Object5*)&((Battle205BD0Object3*)g_battle)->unk18->party_equipment;
    self->unk118 = 1.0f;
    self->unk11c = 1.0f;
    self->unk120 = 126.0f;
    self->unk124 = -28.0f;
    self->unk12c = 354.0f + self->unk120;

    if (((Battle205BD0Object3*)g_battle)->unk2c_bits.bit7 != 0 &&
        ((Battle205BD0Object3*)g_battle)->unk2d_bits.bit3 + ((Battle205BD0Object3*)g_battle)->unk2d_bits.bit5 < 3)
    {
        self->unk110 = 250;
        self->unk128 = 95.0f;
    }
    else
    {
        self->unk110 = 204;
        self->unk128 = 15.0f;
    }

    self->unk130 = 0;
    self->unk138 = 0;
    self->unk13c = 0;
    self->unk140 = 0;
    self->unk148 = 0;
    self->unk258 = ((Battle205BD0Object3*)g_battle)->unk68->controlled_member;
    self->unk104 = 0;
    self->unk105 = get_count(((Battle205BD0Object3*)g_battle)->unk04);
    s32 count;
    s32 j;
    s32 i;
    s32 current;
    s32 maximum;
    LibCharacterRecord* record;
    Battle205BD0Object7* group;
    count = 0;
    group = (Battle205BD0Object7*)((Battle205BD0Object3*)g_battle)->unk18->characters;

    for (j = 0; j < 3; j++)
    {
        if (self->unkfc->unk00[j]->character_id != 0)
        {
            self->unkf0[j] = group->unk78[count];

            for (i = 0; i < 3; i++)
            {
                record = self->unkfc->unk00[j];

                if (i == 0)
                {
                    current = character_hp(record);
                    maximum = character_max_hp(record);
                }
                else if (i == 1)
                {
                    current = character_mp(record);
                    maximum = character_max_mp(record);
                }
                else
                {
                    current = 0.0625f * record->scaled_fury;
                    maximum = 100;
                }

                self->unk228[j] = 0;
                self->unk234[j].unk00[i] = 0;
                self->unk14c[j].unk00[i] = 0;
                self->unk170[j].unk00[i] = 98.0f * self->unka8 * current / maximum;
            }

            self->unk260[j] = self->unk100->unk00[j]->unk38;
            self->unk263[j] = 0;

            if (count == ((Battle205BD0Object3*)g_battle)->unk68->controlled_member)
            {
                self->unk134 = self->unk110 * j;
                self->unk258 = count;
            }

            count++;
        }
        else
        {
            self->unkf0[j] = 0;
        }

        self->unk1b8[j] = 0.0f;
    }

    self->unk25c = 0;
    self->unk25d = 0;
    self->unk25e = 0;
    self->unk25f = 0;
    self->unk144 = 0.5f;
    self->unk1c4 = 0.0f;
    self->unk1c8 = 0.0f;
    self->unk1cc = 1.0f;
    self->unk1d0 = 0.0f;
    self->unk1d4 = 0.0f;
    self->unk108 = 0;
    self->unk10c = 0;
    self->unk114 = 0.0f;
}
#pragma pop
