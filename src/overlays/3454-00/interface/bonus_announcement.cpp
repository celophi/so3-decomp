#include "overlays/3454-00/interface/bonus_announcement.h"
#include "overlays/3454-00/system/battle_app.h"
#include "overlays/3454-00/system/packet_helpers.h"
#include "overlays/3454-00/system/screen_pass.h"
#include "overlays/3454-00/interface/screen_mask.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"

class BattleActor;

struct Battle240760Object2;
struct Battle240D80Size;
class Battle2422C0Object;
struct Battle2422C0Object2;
class Battle242470Object;
class Battle242470Object2;
class Battle242570Object;
struct Battle242570Object10;
struct Battle242570Object4;
struct Battle242570Object6;

extern s32 D_3DC8DC[];

Battle240D80Size* func_004C69B0(void* object0);

struct Battle23F930Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s16 unk0c;
    s16 unk0e;
    s32 unk10;
    float unk14;
    float unk18;
    float unk1c;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    float unk2c;
    FieldVec4A unk30;
};

/**
 * @brief Show a word above an actor, when an entry is free.
 * @param popups Word popups.
 * @param actor Actor.
 * @param kind Word, 0 to 4; 4 is the length of a chain.
 * @param number Number shown with a chain.
 * @param level Color of a chain, limited to 4.
 */
void add_word_popup(s32 popups, BattleActor* actor, s32 kind, s16 number, s32 level)
{
    s32 color_index = level;
    Battle23F930Object* entry = (Battle23F930Object*)(popups + 240);
    s32 index = 0;

    do
    {
        if (entry->unk00 == 0)
        {
            break;
        }

        index++;
        entry++;
    } while (index < 0x12);

    if (index < 0x12)
    {
        entry->unk30 = actor->position;
        entry->unk08 = kind;

        switch (kind)
        {
        case 0:
            entry->unk04 = 0x49;
            entry->unk10 = 0x80807858;
            entry->unk14 = 50.0f;
            *(s32*)&entry->unk18 = 0;
            *(s32*)&entry->unk1c = 0xBFECCCCD;
            entry->unk28 = 0x3E4CCCCD;
            entry->unk2c = 70.0f;
            entry->unk30.y -= 0.9f * actor->height;
            break;
        case 1:
            entry->unk04 = 80;
            entry->unk10 = 0x801C7080;
            entry->unk14 = 50.0f;
            entry->unk18 = -16.0f;
            *(s32*)&entry->unk1c = 0xBFECCCCD;
            entry->unk28 = 0x3E4CCCCD;
            entry->unk2c = 70.0f;
            entry->unk30.y -= 0.9f * actor->height;
            break;
        case 2:
            entry->unk04 = 0x51;
            entry->unk10 = 0x80488080;
            entry->unk14 = 60.0f;
            entry->unk18 = -32.0f;
            entry->unk1c = -2.0f;
            entry->unk28 = 0x3E8F5C29;
            entry->unk2c = 70.0f;
            entry->unk30.y -= 0.4f * actor->height;
            entry->unk30.y -= 40.0f;
            break;
        case 3:
            entry->unk04 = 0x20;
            entry->unk10 = 0x80104A88;
            entry->unk14 = 60.0f;
            entry->unk18 = -32.0f;
            entry->unk1c = -2.0f;
            entry->unk28 = 0x3E99999A;
            entry->unk2c = 70.0f;
            entry->unk30.y -= 0.9f * actor->height;
            break;
        case 4:
            if (color_index >= 4)
            {
                color_index = 4;
            }

            entry->unk04 = 0x38;
            entry->unk10 = D_3DC8DC[color_index];
            entry->unk14 = 50.0f;
            entry->unk18 = -32.0f;
            entry->unk1c = -4.0f;
            entry->unk28 = 0x3ED70A3D;
            entry->unk2c = 75.0f;
            entry->unk30.y -= 0.7f * actor->height;
            entry->unk0c = number;
            entry->unk0e = color_index;
            break;
        }

        entry->unk00 = 1;
        entry->unk20 = 0;
        entry->unk24 = 0;
    }
}

struct Battle23FC00Window
{
    u8 unk00[0x98];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    u8 unkbc[0x34];
    s64 unkf0;
    s64 unkf8;
    u8 unk100[0x10];
    float unk110;
    float unk114;
    float unk118;
    u8 unk11c[0x30];
    float unk14c;
    float unk150;
    float unk154[8];
    float unk174[8];
};

struct Battle23FC00Image
{
    u32 unk00;
    u32 unk04;
    u16 unk08;
    u16 unk0a;
    u8 unk0c;
};

struct Battle23FC00Packet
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

struct Battle23FC00Sheet
{
    u8 unk00[0x4];
    Battle23FC00Image* unk04;
};

struct Battle23FC00Status
{
    u8 unk00[0x2];
    u8 unk02;
    u8 unk03[0x53];
    u16 unk56;
    u16 unk58;
    u8 unk5a[0x32];
    Battle23FC00Sheet* unk8c;
};

struct Battle23FC00Manager
{
    u8 unk00[0x68];
    Battle23FC00Status* unk68;
};

/**
 * @brief Combine a color with a scaled alpha.
 * @param color Packed color without alpha.
 * @param level Alpha level, up to 128.
 * @param alpha Window alpha factor.
 * @return Packed color.
 */
static inline u32 with_alpha_23FC00(u32 color, float level, float alpha)
{
    return (u32)(level * alpha) << 24 | color;
}

/**
 * @brief Pack a sprite corner.
 * @param x Horizontal position in pixels.
 * @param y Vertical position in pixels.
 * @return Packed fixed-point position.
 */
static inline s64 pack_marker_position(float x, float y)
{
    return (s64)(s32)(16.0f * x) | (s64)(s32)(16.0f * y) << 16 | (s64)0xFFFC17 << 32;
}

/**
 * @brief Pass a slide offset by value.
 * @param slide Slide offset.
 * @return Slide offset.
 */
static inline float slide_offset(float slide)
{
    return slide;
}

/**
 * @brief Find an image of the battle sheet.
 * @param index Image index.
 * @return Image record.
 */
static inline Battle23FC00Image* get_sheet_image(s32 index)
{
    return &((Battle23FC00Manager*)g_battle)->unk68->unk8c->unk04[index];
}

/**
 * @brief Draw the two halves of the banner that slide together when a new bonus is won, with fading copies behind them.
 * @param self Bonus announcement.
 * @param buffer Packet buffer to write to.
 */
void draw_bonus_banner(Battle23FC00Window* self, s32 buffer)
{
    Battle23FC00Packet* packet;
    u16 page = ((Battle23FC00Manager*)g_battle)->unk68->unk56;
    u16 block = ((Battle23FC00Manager*)g_battle)->unk68->unk58;
    func_0011F020((void*)buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    func_0011F020((void*)buffer, (u64)page | 0x626C20000ULL | (u64)block << 37);
    float alpha = self->unkb8;
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    float origin_x = self->unk98;
    float y = self->unk9c + 0.5f * (224.0f + self->unk114) * scale_y;

    if (!(((Battle23FC00Manager*)g_battle)->unk68->unk02 & 9))
    {
        for (s32 i = 7; i > 0; i--)
        {
            self->unk154[i] = self->unk154[i - 1];
            self->unk174[i] = self->unk174[i - 1];
        }
    }

    for (s32 i = 0; i < 9; i++)
    {
        float level;
        float x;

        if (i > 0)
        {
            func_0011F140((void*)buffer, *(s64*)0x4ED328);
            packet = (Battle23FC00Packet*)func_0011F860((void*)buffer, 6);
            x = self->unk154[i];
            level = self->unk150 * (alpha * (0.125f * (float)(8 - i)));
        }
        else
        {
            func_0011F140((void*)buffer, *(s64*)0x4ED330);
            packet = (Battle23FC00Packet*)func_0011F860((void*)buffer, 6);
            level = alpha;
            x = origin_x + scale_x * (320.0f + (self->unk110 + slide_offset(self->unk118)));
            self->unk154[i] = x;
        }

        if (level <= 0.0f)
        {
            continue;
        }

        u32* rgba = (u32*)((s64*)packet + 3);
        packet->unk00 = self->unkf0;
        packet->unk08 = self->unkf8;
        packet->unk10 = 0x256;
        set_color(rgba, with_alpha_23FC00(0x648054, 128.0f, level));
        Battle23FC00Image* image = get_sheet_image(67);
        float width = (float)(u32)image->unk08 * scale_x;
        float height = 0.5f * (float)(u32)image->unk0a * scale_y;
        x -= 0.5f * width;
        float* uv = (float*)((s64*)packet + 4);
        set_uv(uv, image->unk00);
        packet->unk28 = pack_marker_position(x, y);
        float* uv2 = (float*)((s64*)packet + 6);
        set_uv(uv2, image->unk04);
        packet->unk38 = pack_marker_position(x + width, y + height);

        if (i >= 8)
        {
            y -= 0.5f * height;
        }

        func_0011F830((void*)buffer, (packet + 1));
    }

    y += 34.0f;

    for (s32 i = 0; i < 9; i++)
    {
        float level;
        float x;

        if (i > 0)
        {
            func_0011F140((void*)buffer, *(s64*)0x4ED328);
            packet = (Battle23FC00Packet*)func_0011F860((void*)buffer, 6);
            x = self->unk174[i];
            level = self->unk150 * (alpha * (0.125f * (float)(8 - i)));
        }
        else
        {
            func_0011F140((void*)buffer, *(s64*)0x4ED330);
            packet = (Battle23FC00Packet*)func_0011F860((void*)buffer, 6);
            level = alpha;
            x = origin_x + scale_x * (320.0f + (self->unk110 - slide_offset(self->unk118)));
            self->unk174[i] = x;
        }

        if (level <= 0.0f)
        {
            continue;
        }

        u32* rgba = (u32*)((s64*)packet + 3);
        packet->unk00 = self->unkf0;
        packet->unk08 = self->unkf8;
        packet->unk10 = 0x256;
        float shade = 0.8f + 0.24f * func_004CC690(self->unk14c);
        set_color(rgba, scale_color_23E7B0(with_alpha_23FC00(0x206C80, 128.0f, level), shade));
        Battle23FC00Image* image = get_sheet_image(68);
        float width = 1.25f * ((float)(u32)image->unk08 * scale_x);
        float height = 1.1f * (0.5f * (float)(u32)image->unk0a * scale_y);
        x -= 0.5f * width;
        float* uv = (float*)((s64*)packet + 4);
        set_uv(uv, image->unk00);
        packet->unk28 = pack_marker_position(x, y);
        float* uv2 = (float*)((s64*)packet + 6);
        set_uv(uv2, image->unk04);
        packet->unk38 = pack_marker_position(x + width, y + height);

        if (i >= 8)
        {
            y -= 0.5f * height;
        }

        func_0011F830((void*)buffer, (packet + 1));
    }
}

struct Battle240760Object2
{
    u8 unk00[0x56];
    u16 unk56;
    u16 unk58;
    u8 unk5a[0x32];
    BattleData_68_8c* unk8c;
};

struct Battle240760Packet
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
 * @brief Draw the title above the list of the active bonuses.
 * @param self Bonus announcement.
 * @param buffer Packet buffer to write to.
 */
void draw_bonus_title(BattleBonusAnnouncement* self, s32 buffer)
{
    u16 page = ((Battle240760Object2*)g_battle->status)->unk56;
    u16 block = ((Battle240760Object2*)g_battle->status)->unk58;
    func_0011F020((void*)buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    func_0011F020((void*)buffer, (u64)page | 0x626C20000ULL | (u64)block << 37);
    Battle240760Packet* packet = (Battle240760Packet*)func_0011F860((void*)buffer, 6);
    float alpha = self->opacity;
    float scale_x = self->area_scale_x;
    float scale_y = self->area_scale_y;
    float x = self->viewport_left + scale_x * (320.0f + (self->left + self->slide_offset));
    float y = self->viewport_top + 0.5f * (224.0f + self->top) * scale_y;
    packet->unk00 = self->unkf0;
    packet->unk08 = self->unkf8;
    packet->unk10 = 0x256;
    u32* rgba = (u32*)((s64*)packet + 3);
    float shade = 0.8f + 0.24f * func_004CC690(self->pulse);
    set_color(rgba, scale_rgb((u32)(128.0f * alpha) << 24 | 0x206C80, shade));
    BattleImageRegion* image = get_image(68);
    float width = 0.9f * ((float)(u32)image->width * scale_x);
    float height = 0.8f * (0.5f * (float)(u32)image->height * scale_y);
    x -= 0.5f * width;
    y -= 0.5f * height;
    float* uv = (float*)((s64*)packet + 4);
    set_uv(uv, image->uv_start);
    packet->unk28 = pack_position(x, y, 0xFFFC17);
    float* uv2 = (float*)((s64*)packet + 6);
    set_uv(uv2, image->uv_end);
    packet->unk38 = pack_position(x + width, y + height, 0xFFFC17);
    func_0011F830((void*)buffer, (packet + 1));
}

#define PACK_ROW_POSITION(x, y) ((s64)(s32)(16.0f * (x)) | (s64)(s32)(16.0f * (y)) << 16 | (s64)0xFFFC17 << 32)

struct Battle240D80Image
{
    u32 unk00;
    u32 unk04;
    u16 unk08;
    u16 unk0a;
    u8 unk0c;
};

struct Battle240D80Sheet
{
    u8 unk00[0x4];
    Battle240D80Image* unk04;
};

struct Battle240D80Status
{
    u8 unk00[0x56];
    u16 unk56;
    u16 unk58;
    u8 unk5a[0x32];
    Battle240D80Sheet* unk8c;
};

struct Battle240D80Manager
{
    u8 unk00[0x68];
    Battle240D80Status* unk68;
};

struct Battle240D80Vertex
{
    u32 unk00;
    s64 unk08;
};

struct Battle240D80Strip
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    Battle240D80Vertex unk18[4];
    s64 unk58;
};

struct Battle240D80Sprite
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

struct Battle240D80Row
{
    Battle240D80Strip unk00[2];
    Battle240D80Sprite unkc0;
};

struct Battle240D80Label
{
    u8 unk00[0x18];
    float unk18;
    float unk1c;
    u8 unk20[0x8];
    float unk28;
    u8 unk2c[0x10];
    s8 unk3c;
    s8 unk3d;
    u8 unk3e[0x42];
    float unk80;
    u8 unk84[0x4];
    float unk88;
};

struct Battle240D80Window
{
    u8 unk00[0x98];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    u8 unkbc[0x2C];
    s32 unke8;
    u8 unkec[0x4];
    s64 unkf0;
    s64 unkf8;
    s64 unk100;
    s64 unk108;
    u8 unk110[0x10];
    float unk120;
    float unk124;
    float unk128;
    u8 unk12c[0x8];
    Battle240D80Label* unk134[4];
    Battle240D80Label* unk144;
    float unk148;
};

struct Battle240D80Size
{
    u8 unk00[0x8];
    float unk08;
};

/**
 * @brief Find an image of the battle sheet.
 * @param index Image index.
 * @return Image record.
 */
static inline Battle240D80Image* get_panel_image(s32 index)
{
    return &((Battle240D80Manager*)g_battle)->unk68->unk8c->unk04[index];
}

/**
 * @brief Scale a height to the interlaced screen.
 * @param scale Vertical window scale.
 * @param height Height in pixels.
 * @return Half the scaled height.
 */
static inline float half_height(float scale, float height)
{
    return 0.5f * (scale * height);
}

/**
 * @brief Set a label's letter scale and spacing.
 * @param label Label.
 * @param spacing Spacing factor.
 * @param scale Letter scale.
 */
static inline void set_scale(Battle240D80Label* label, float spacing, float scale)
{
    label->unk88 = spacing;
    label->unk3c = 1;
    label->unk80 = scale;
    label->unk3c = 1;
}

/**
 * @brief Move a label.
 * @param label Label.
 * @param x Horizontal position.
 * @param y Vertical position.
 */
static inline void set_position(Battle240D80Label* label, float x, float y)
{
    label->unk18 = x;
    label->unk1c = y;
    label->unk3c = 1;
}

/**
 * @brief Set a label's alpha.
 * @param label Label.
 * @param alpha Alpha, up to 128.
 */
static inline void set_alpha(Battle240D80Label* label, float alpha)
{
    label->unk28 = alpha;
    label->unk3c = 1;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Draw a bar and a text for each active bonus, and the closing line of a new bonus.
 * @param self Bonus announcement.
 * @param buffer Packet buffer to write to.
 */
void draw_bonus_rows(Battle240D80Window* self, s32 buffer)
{
    u16 page = ((Battle240D80Manager*)g_battle)->unk68->unk56;
    u16 block = ((Battle240D80Manager*)g_battle)->unk68->unk58;
    func_0011F020((void*)buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    func_0011F020((void*)buffer, (u64)page | 0x626C20000ULL | (u64)block << 37);
    func_0011F140((void*)buffer, *(s64*)0x4ED330);
    Battle240D80Row* packet = (Battle240D80Row*)func_0011F860((void*)buffer, 78);
    float alpha = self->unkb8 * self->unk128;
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    float origin_x = self->unk98;
    float origin_y = self->unk9c;
    float top;
    u32* rgba;

    for (s32 i = 0; i < self->unke8; i++)
    {
        Battle240D80Label* label = self->unk134[i];

        if (label == 0)
        {
            continue;
        }

        bool centered = i == self->unke8 - 1 && (i & 1) == 0;

        if (alpha <= 0.0f)
        {
            label->unk3d = 0;
            continue;
        }

        label->unk3d = 1;
        s32 length = func_004C6A40(label);
        float spacing = 0.9f;
        float scale = 0.9f;

        if (!centered)
        {
            if (length >= 28)
            {
                spacing = 0.1f;
                scale = 0.82f;
            }
            else if (length >= 15)
            {
                spacing = 0.4f;
                scale = 0.84f;
            }
        }

        set_scale(label, spacing, scale);
        float width = func_004C69B0(label)->unk08;
        float left;

        if (centered)
        {
            left = self->unk120 - 0.5f * width;
        }
        else if (i & 1)
        {
            left = 30.0f + self->unk120;
        }
        else
        {
            left = self->unk120 - 220.0f;
        }

        top = self->unk124 + 42.0f * (float)(i / 2);
        float x = origin_x + (320.0f + left) * scale_x;
        float y = origin_y + 0.5f * (224.0f + top) * scale_y;
        Battle240D80Strip* strip = packet->unk00;
        strip[0].unk00 = self->unk100;
        strip[0].unk08 = self->unk108;
        strip[0].unk10 = 0x24C;
        strip[0].unk18[0].unk00 = with_alpha_23FC00(0xA04000, 0.0f, alpha);
        strip[0].unk18[0].unk08 = PACK_ROW_POSITION(x - 15.0f * scale_x, y);
        strip[0].unk18[1].unk00 = with_alpha_23FC00(0xA04000, 112.0f, alpha);
        strip[0].unk18[1].unk08 = PACK_ROW_POSITION(x, y);
        strip[0].unk18[2].unk00 = with_alpha_23FC00(0xA04000, 0.0f, alpha);
        strip[0].unk18[2].unk08 = PACK_ROW_POSITION(x - 39.0f * scale_x, y + half_height(scale_y, 25.0f));
        strip[0].unk18[3].unk00 = with_alpha_23FC00(0xA04000, 112.0f, alpha);
        strip[0].unk18[3].unk08 = PACK_ROW_POSITION(x - 24.0f * scale_x, y + half_height(scale_y, 25.0f));
        strip[0].unk58 = 0;
        strip[1].unk00 = self->unk100;
        strip[1].unk08 = self->unk108;
        strip[1].unk10 = 0x24C;
        strip[1].unk18[0].unk00 = with_alpha_23FC00(0xA04000, 112.0f, alpha);
        strip[1].unk18[0].unk08 = PACK_ROW_POSITION(x, y);
        strip[1].unk18[1].unk00 = with_alpha_23FC00(0xFFFF30, 0.0f, alpha);
        strip[1].unk18[1].unk08 = PACK_ROW_POSITION(x + (16.0f + width) * scale_x, y);
        strip[1].unk18[2].unk00 = with_alpha_23FC00(0xA04000, 112.0f, alpha);
        strip[1].unk18[2].unk08 = PACK_ROW_POSITION(x - 24.0f * scale_x, y + half_height(scale_y, 25.0f));
        strip[1].unk18[3].unk00 = with_alpha_23FC00(0xFFFF30, 0.0f, alpha);
        strip[1].unk18[3].unk08 = PACK_ROW_POSITION(x + ((16.0f + width) - 24.0f) * scale_x, y + half_height(scale_y, 25.0f));
        strip[1].unk58 = 0;
        y -= 4.0f * scale_y;
        packet->unkc0.unk00 = self->unkf0;
        packet->unkc0.unk08 = self->unkf8;
        packet->unkc0.unk10 = 0x256;
        packet->unkc0.unk18 = with_alpha_23FC00(0x808060, 128.0f, alpha);
        packet->unkc0.unk1c = 1.0f;
        Battle240D80Image* image = get_panel_image(81);
        float image_width = 1.05f * ((float)(u32)image->unk08 * scale_x);
        float image_height = 1.05f * (0.5f * (float)(u32)image->unk0a * scale_y);
        float* uv = (float*)((s64*)packet + 28);
        set_uv(uv, image->unk00);
        packet->unkc0.unk28 = pack_marker_position(x, y);
        float* uv2 = (float*)((s64*)packet + 30);
        set_uv(uv2, image->unk04);
        packet->unkc0.unk38 = pack_marker_position(x + image_width, y + image_height);
        packet++;
        set_position(label, left - 10.0f, 8.0f + top);
        set_alpha(label, 128.0f * alpha);
    }

    Battle240D80Label* title = self->unk144;

    if (title != 0)
    {
        if (alpha <= 0.0f)
        {
            title->unk3d = 0;
        }
        else
        {
            title->unk3d = 1;
            float title_width = func_004C69B0(title)->unk08;
            top += 48.0f;
            set_position(title, self->unk120 - 0.5f * title_width, top);
            set_alpha(title, 128.0f * alpha);
            top += 34.0f;
            Battle240D80Sprite* sprite = (Battle240D80Sprite*)packet;
            rgba = (u32*)((s64*)sprite + 3);
            float x = origin_x + (320.0f + self->unk120) * scale_x;
            float y = origin_y + 0.5f * (224.0f + top) * scale_y;
            sprite->unk00 = self->unkf0;
            sprite->unk08 = self->unkf8;
            sprite->unk10 = 0x256;
            float shade = 0.95f + 0.12f * func_004CC690(self->unk148);
            set_color(rgba, scale_rgb(with_alpha_23FC00(0x347474, 128.0f, alpha), shade));
            Battle240D80Image* image = get_panel_image(69);
            float width = 1.1f * ((float)(u32)image->unk08 * scale_x);
            float height = 1.1f * (0.5f * (float)(u32)image->unk0a * scale_y);
            x -= 0.5f * width;
            float* uv = (float*)((s64*)sprite + 4);
            set_uv(uv, image->unk00);
            sprite->unk28 = pack_marker_position(x, y);
            float* uv2 = (float*)((s64*)sprite + 6);
            set_uv(uv2, image->unk04);
            sprite->unk38 = pack_marker_position(x + width, y + height);
            packet = (Battle240D80Row*)(sprite + 1);
        }
    }

    func_0011F830((void*)buffer, packet);
}
#pragma pop

struct Battle241C20Object2
{
    u8 unk00[0xB8];
    float unkb8;
    u8 unkbc[0x24];
    u8 unke0;
    u8 unke1[0x1];
    u8 unke2;
    u8 unke3[0x35];
    float unk118;
    float unk11c;
    u8 unk120[0x8];
    float unk128;
    float unk12c;
    s32 unk130;
    u8 unk134[0x14];
    float unk148;
    float unk14c;
    float unk150;
    u8 unk154[0x40];
    LibListObject* unk194;
};

/**
 * @brief Run the announcement of a new bonus: sound and vibration, slide the banner in, then wait for a button.
 * @param announcement Bonus announcement.
 * @return One when the announcement is over, else zero.
 */
u8 update_new_bonus(Battle241C20Object2* announcement)
{
    s32 step = announcement->unke0;
    float ticks = g_battle->frame_ticks;
    s32 whole_ticks = ticks;

    switch (step)
    {
    case 0:
        if (g_battle->status->battle_id != 0xF6)
        {
            resident_sound_play(g_sound, 0x13, 0, 0, 0x7F, 0x40, 0);
        }

        start_pad_motor_fade(g_battle->pads, 0, 0, 0xFF, 0, 0xE);
        announcement->unke0++;
        break;
    case 1:
        float opacity = announcement->unkb8 + 0.2f * ticks;
        announcement->unkb8 = opacity;

        if (!(opacity < 1.0f))
        {
            announcement->unkb8 = 1.0f;
            start_pad_motor_fade(g_battle->pads, 0, 1, 0xFF, 0, 0x19);
            announcement->unke0++;
        }

        break;
    case 2:
        float shown_time = announcement->unk12c + ticks;
        announcement->unk12c = shown_time;

        if (!(shown_time < 12.0f))
        {
            announcement->unke0++;
            announcement->unk12c = 0.0f;
        }

        break;
    case 3:
        BattlePads* pads = g_battle->pads;

        if (announcement->unk130 & (pads->pads[0].held & pads->pads[0].button_mask))
        {
            announcement->unke0 = step + 1;
        }

        break;
    case 4:
        float closing_time = announcement->unk12c + ticks;
        announcement->unk12c = closing_time;

        if (!(closing_time < 6.0f))
        {
            start_pad_motor_fade(g_battle->pads, 0, 0, 0, 0, 0);
            start_pad_motor_fade(g_battle->pads, 0, 1, 0, 0, 0);
            LibListObject* fade = announcement->unk194;

            if (fade != 0 && fade != 0)
            {
                lib_object_detach_owner(fade);
                announcement->unk194->destroy();
                announcement->unk194 = 0;
            }

            announcement->unke0++;
            announcement->unk12c = 0.0f;
        }

        break;
    default:
        g_battle->status->requested_pause_flags &= ~0x20;
        return 1;
    }

    switch (announcement->unke2)
    {
    case 0:
        for (s32 i = 0; i < whole_ticks; i++)
        {
            float speed = announcement->unk11c - 1.39f;
            announcement->unk11c = speed;

            if (speed < 0.8f)
            {
                announcement->unk11c = 0.8f;
            }

            announcement->unk118 += announcement->unk11c;
        }

        if (!(announcement->unk118 <= 0.0f))
        {
            announcement->unk150 = 1.0f;
            announcement->unk118 = 0.0f;
            announcement->unke2++;
        }

        break;
    case 1:
        float flash = announcement->unk150 - 0.1f * ticks;
        announcement->unk150 = flash;

        if (flash <= 0.0f)
        {
            announcement->unk150 = 0.0f;
            announcement->unke2++;
        }

        break;
    }

    if (announcement->unke2 > 0)
    {
        float row_opacity = announcement->unk128 + 0.065f * ticks;
        announcement->unk128 = row_opacity;

        if (!(row_opacity <= 1.0f))
        {
            announcement->unk128 = 1.0f;
        }

        float pulse = announcement->unk14c + 0.1f * ticks;
        announcement->unk14c = pulse;

        if (!(pulse <= 50000.0f))
        {
            announcement->unk14c = 0.0f;
        }

        float prompt_phase = announcement->unk148 + 0.18f * ticks;
        announcement->unk148 = prompt_phase;

        if (!(prompt_phase <= 50000.0f))
        {
            announcement->unk148 = 0.0f;
        }
    }

    return 0;
}

struct Battle242030Object
{
    u8 unk00[0xB8];
    float unkb8;
    u8 unkbc[0x24];
    u8 unke0;
    u8 unke1[0x33];
    float unk114;
    u8 unk118[0xC];
    float unk124;
    u8 unk128[0x4];
    float unk12c;
    u8 unk130[0x1C];
    float unk14c;
};

/**
 * @brief Run the list of the active bonuses at the start of a battle: wait, fade in, stay for a while, fade out.
 * @param self Bonus announcement.
 * @return One when the list is over, else zero.
 */
u8 update_active_bonuses(Battle242030Object* self)
{
    s32 step = self->unke0;
    float ticks = g_battle->frame_ticks;

    switch (step)
    {
    case 0:
        float wait_time = self->unk12c - ticks;
        self->unk12c = wait_time;

        if (wait_time <= 0.0f)
        {
            if (g_battle->status->battle_id != 0xF6)
            {
                resident_sound_play(g_sound, 0x13, 0, 0, 0x7F, 0x40, 0);
            }

            self->unke0++;
        }

        break;
    case 1:
        float opacity = self->unkb8 + 0.065f * ticks;
        self->unkb8 = opacity;

        if (!(opacity < 1.0f))
        {
            self->unkb8 = 1.0f;
            self->unke0++;
        }

        break;
    case 2:
        self->unk12c += ticks;
        bool is_over = 0;

        if (g_battle->status->phase >= 4)
        {
            if (!(self->unk12c < 100.0f))
            {
                is_over = 1;
            }
        }
        else if (!(self->unk12c < 130.0f))
        {
            is_over = 1;
        }

        if (is_over)
        {
            self->unk12c = 0.0f;
            self->unke0++;
        }

        break;
    case 3:
        float fading_opacity = self->unkb8 - 0.065f * ticks;
        self->unkb8 = fading_opacity;

        if (fading_opacity <= 0.0f)
        {
            self->unkb8 = 0.0f;
            self->unke0++;
        }

        break;
    default:
        g_battle->status->unk09_bits.bit0 = 1;
        return 1;
    }

    float pulse = self->unk14c + 0.125f * ticks;
    self->unk14c = pulse;

    if (!(pulse <= 50000.0f))
    {
        self->unk14c = 0.0f;
    }

    if (g_battle->app->unk1e4_bits.has_advantage_banner != 0)
    {
        float next_y = approach_over_time(self, 7.0f, self->unk114, -100.0f);
        self->unk114 = next_y;
        self->unk124 = 32.0f + next_y;
    }

    return 0;
}

class Battle2422C0Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x8C];
    Battle2422C0Object2* unk90[10];
    float unkb8;
    s8 unkbc[2];
    s8 unkbe;
    u8 unkbf;
    u8 unkc0[0x24];
    s32 unke4;
    u8 unke8[0xAC];
    Battle2422C0Object* unk194;
};

class Battle2422C0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle2422C0Object2
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

/** @brief Run and draw the announcement, and destroy it once it is over or the battle ends. */
void BattleBonusAnnouncement::update()
{
    Battle2422C0Object3* self = (Battle2422C0Object3*)this;
    s32 is_over;
    BattleStatus* status = g_battle->status;

    if (status->phase >= 9)
    {
        self->unkbe = 0;
        Battle2422C0Object* fade = self->unk194;

        if (fade != 0)
        {
            lib_object_detach_owner(fade);
            self->unk194->func_slot10();
            self->unk194 = 0;
        }

        lib_object_detach_owner(self);
        self->func_slot10();
        return;
    }

    if (!(status->pause_flags & 9))
    {
        if (self->unke4 == 0)
        {
            is_over = update_active_bonuses((Battle242030Object*)self) & 0xFF;
        }
        else
        {
            is_over = update_new_bonus((Battle241C20Object2*)self) & 0xFF;
        }

        if (is_over != 0)
        {
            self->unkbe = 0;
            lib_object_detach_owner(self);
            self->func_slot10();
            return;
        }
    }

    if (!(self->unkb8 <= 0.0f))
    {
        self->unkbc[self->unkbf] = 0;
        Battle2422C0Object2* buffer = self->unk90[self->unkbf];
        buffer->unk08 = buffer->unk00 + 0x40;
        buffer->unk0c = buffer->unk08;
        buffer->unk15 = 1;
        resident_packet_set_alpha_2((ResidentPacket*)buffer, *(s64*)0x4ED330);

        if (self->unke4 == 0)
        {
            draw_bonus_title((BattleBonusAnnouncement*)self, (s32)buffer);
            draw_bonus_rows((Battle240D80Window*)self, (s32)buffer);
        }
        else
        {
            draw_bonus_banner((Battle23FC00Window*)self, (s32)buffer);
            draw_bonus_rows((Battle240D80Window*)self, (s32)buffer);
        }

        self->unkbc[self->unkbf] = 1;
        self->unkbe = 1;
        return;
    }

    self->unkbe = 0;
}

struct Battle242470Object3
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    u8 unkd4[0x60];
    Battle242470Object* unk134[4];
    Battle242470Object2* unk144;
};

class Battle242470Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle242470Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

/** @brief Destroy the bonus texts. */
BattleBonusAnnouncement::~BattleBonusAnnouncement()
{
    for (s32 i = 0; i < 4; i++)
    {
        LibListObject* label = bonus_labels[i];

        if (label != 0)
        {
            label->destroy();
            bonus_labels[i] = 0;
        }
    }

    if (prompt_label != 0)
    {
        prompt_label->destroy();
        prompt_label = 0;
    }
}

struct Battle242570Object9
{
    float unk00[8];
};

struct Battle242570Object5
{
    u8 unk00[0x98];
    s32 unk98;
    u8 unk9c[0xC];
    float unka8;
    u8 unkac[0x12];
    s8 unkbe;
    u8 unkbf[0x25];
    s32 unke4;
    u8 unke8[0x8];
    u8 unkf0[16];
    u8 unk100[16];
    float unk110;
    float unk114;
    float unk118;
    float unk11c;
    s32 unk120;
    float unk124;
    float unk128;
    u8 unk12c[0x8];
    Battle242570Object6* unk134[4];
    LibTextWidget* unk144;
    s32 unk148;
    s32 unk14c;
    float unk150;
    Battle242570Object9 unk154[2];
    Battle242570Object* unk194;
};

class Battle242570Object
{
public:
    virtual void func_slot08(s32 value0);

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

struct Battle242570Object8
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s8 unk0c;
    u8 unk0d[0x3];
    s32 unk10;
    float unk14;
    s32 unk18;
    float unk1c;
    s32 unk20;
    u8 unk24[0xC];
};

class Battle242570Object2
{
public:
    u8 unk00[0x10];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C(s32 value0, s32 value1, s32 value2);
};

struct Battle242570Object3
{
    u8 unk00[0x10];
    void* unk10;
    u8 unk14[0x4];
    Battle242570Object10* unk18;
    u8 unk1c[0x4C];
    Battle242570Object4* unk68;
};

struct Battle242570Object4
{
    u8 unk00[0x3];
    u8 unk03;
    u8 unk04[0x100];
    s32 unk104;
};

struct Battle242570Object6
{
    const u8* unk00;
    u8 unk04[0x34];
    s8 unk38;
    u8 unk39[0x3];
    s8 unk3c;
    s8 unk3d;
    u8 unk3e[0x42];
    s32 unk80;
    s32 unk84;
    s32 unk88;
    u8 unk8c[0xC];
    s32 unk98;
    u8 unk9c[0x78];
};

struct Battle242570Object10
{
    u8 unk00[0xC8];
    void* unkc8[2];
};

s32 func_00100AC0(u32 value0, s32 value1);

/**
 * @brief Set up the announcement with one text for each bonus the party has.
 * @param self Bonus announcement.
 * @param is_new_bonus Nonzero for a bonus that was just won, 0 for the list at the start of a battle.
 * @return Nonzero on success.
 */
s32 init_bonus_announcement(Battle242570Object5* self, s32 is_new_bonus)
{
    Battle242570Object8 fade_settings;
    s32 layer;

    if (!create_screen_packets((BattleScreenCallbackPass*)self, 0xF6))
    {
        return 0;
    }

    self->unkbe = 1;
    init_sprite_tag((GsGifTag*)self->unkf0);
    init_shaded_quad_tag((GsGifTag*)self->unk100);

    if (is_new_bonus == 0)
    {
        self->unk120 = 0;
        self->unk128 = 1.0f;
        self->unk14c = 0;
        self->unk110 = 0.0f;
        self->unk114 = -60.0f;
        self->unk124 = 32.0f + self->unk114;
        self->unk118 = 0.0f;
        layer = 1;
    }
    else
    {
        self->unk110 = 0.0f;
        self->unk114 = -118.0f;
        layer = 1;
        self->unk118 = -500.0f;
        self->unk11c = 38.0f;
        self->unk120 = 0;
        self->unk124 = -12.0f;
        *(s32*)&self->unk128 = 0;
        self->unk150 = 1.0f;
        self->unk14c = 0;
        self->unk148 = 0;

        for (s32 j = 0; j < 2; j++)
        {
            for (s32 i = 0; i < 8; i++)
            {
                if (j == 0)
                {
                    self->unk154[j].unk00[i] = self->unk98 + self->unka8 * (320.0f + (self->unk110 + self->unk118));
                }
                else
                {
                    self->unk154[j].unk00[i] = self->unk98 + self->unka8 * (320.0f + (self->unk110 - self->unk118));
                }
            }
        }

        Battle242570Object* allocated_fade = (Battle242570Object*)new (0) BattleScreenFade(10);
        Battle242570Object* fade = allocated_fade;

        if (fade != 0)
        {
            fade_settings.unk00 = 2;
            fade_settings.unk04 = 0;
            fade_settings.unk08 = 0x5C030614;
            fade_settings.unk10 = 0;
            fade_settings.unk14 = 8.0f;
            fade_settings.unk18 = 0;
            fade_settings.unk1c = -1.0f;
            fade_settings.unk20 = 0;
            fade_settings.unk0c = 0;

            if (set_up_screen_fade((Battle24FE90Object*)fade, &fade_settings, 0xFFF861, 1) != 0)
            {
                ((LibUpdateList*)g_renderer)->insert_node_after(((Battle242570Object2*)g_renderer), fade, -1);
            }
            else
            {
                if (fade != 0)
                {
                    fade->func_slot08(1);
                }

                fade = 0;
            }
        }

        self->unk194 = fade;
        Battle242570Object4* status = ((Battle242570Object3*)g_battle)->unk68;
        status->unk03 |= 0x20;
    }

    s32 bonuses = func_003F5C40(((Battle242570Object3*)g_battle)->unk10);

    s32 count = 0;

    for (s32 k = 0; k < 4; k++)
    {
        if (bonuses & (1 << k))
        {
            Battle242570Object6* label = (Battle242570Object6*)new (0) LibTextWidget;

            if (label != 0)
            {
                func_004C7FE0(label, 0.0f, 30.0f + 25.0f * k, 0.0f, 0.0f, ((Battle242570Object3*)g_battle)->unk68->unk104, k + 1, 1);
                label->unk84 = 0x3F555555;
                label->unk80 = 0x3F555555;
                label->unk3c = 1;
                label->unk88 = 0x3F19999A;
                label->unk3c = 1;
                label->unk80 = 0x3F4CCCCD;
                label->unk3c = 1;
                label->unk3d = 0;
                label->unk98 = 0x100800;
                label->unk3c = 1;
                func_004C6190(((Battle242570Object3*)g_battle)->unk18->unkc8[layer], label);
            }

            self->unk134[count++] = label;
        }
    }

    if (is_new_bonus == 1)
    {
        LibTextWidget* prompt = new (0) LibTextWidget;

        if (prompt != 0)
        {
            func_004C7FE0(prompt, 0.0f, 30.0f, 0.0f, 0.0f, ((Battle242570Object3*)g_battle)->unk68->unk104, 5, 0);
            prompt->enabled = 0;
            func_004C6190(((Battle242570Object3*)g_battle)->unk18->unkc8[layer], prompt);
        }

        self->unk144 = prompt;
    }

    self->unke4 = is_new_bonus;
    return 1;
}

struct Battle242A20Object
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
    u8 unke4[0x4];
    s32 unke8;
    u8 unkec[0x40];
    s32 unk12c;
    s32 unk130;
    s32 unk134;
    s32 unk138;
    s32 unk13c;
    s32 unk140;
    s32 unk144;
    u8 unk148[0x4C];
    s32 unk194;
};

/** @brief Construct the announcement, count the party's bonuses and look up the confirm buttons. */
BattleBonusAnnouncement::BattleBonusAnnouncement()
{
    type_id = 0x4010;
    step = 0;
    unke1 = 0;
    slide_step = 0;
    unke3 = 0;
    screen_fade = 0;
    opacity = 0.0f;
    bonus_labels[0] = 0;
    bonus_labels[1] = 0;
    bonus_labels[2] = 0;
    bonus_labels[3] = 0;
    s32 bonus_count = 0;
    s32 bonuses = ((LibProtectedValues*)(g_battle->bonus_values))->get_checked_word();

    for (s32 i = 0; i < 4; i++)
    {
        if (bonuses & (1 << i))
        {
            bonus_count++;
        }
    }

    BattleData_4* settings = g_battle->settings;
    confirm_buttons = settings->unk00 | settings->unk02;
    this->bonus_count = bonus_count;
    timer = 0;
    prompt_label = 0;
}
