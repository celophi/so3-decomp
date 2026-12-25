#include "overlays/3454-00/system/radar.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/system/screen_pass.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_stage.h"

class BattleActor;

struct Battle206230Object10;
struct Battle206230Object4;
struct Battle206CB0Object3;
struct Battle206EE0Object7;

extern const s64 D_4ED330;

struct Battle206230Object11
{
    u8 unk00[0x90];
    Battle206230Object4* unk90[6];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    s8 unkbc[0x34];
    float unkf0;
    float unkf4;
    float unkf8;
    float unkfc;
    float unk100;
    float unk104;
    float unk108;
    float unk10c;
    u8 unk110[0x4];
    float unk114;
    u8 unk118[0x4];
    Battle206230Object10* unk11c;
    u8 unk120;
};

struct Battle206230Object4
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle206230Object6
{
    u8 unk00[0x78];
    Battle206230Object10* unk78[11];
};

struct Battle206230Object10
{
    u8 unk00[0x60];
    float unk60;
    u8 unk64[0x4];
    float unk68;
};
/**
 * @brief Start a packet buffer again.
 * @param buffer Buffer.
 */
// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
static inline void reset_buffer(Battle206230Object4* buffer)
{
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    buffer->unk15 = 1;
}

/**
 * @brief Exchange two entries.
 * @param first First entry.
 * @param second Second entry.
 */
static inline void swap_entries(Battle206230Object10*& first, Battle206230Object10*& second)
{
    Battle206230Object10* entry = first;
    first = second;
    second = entry;
}

/**
 * @brief Draw a rectangle a little larger than an area.
 * @param buffer Packet buffer.
 * @param x Left.
 * @param y Top.
 * @param width Width.
 * @param height Height.
 * @param scale_x Horizontal screen scale.
 * @param scale_y Vertical screen scale.
 * @param color Colour.
 */
static inline void draw_outline(Battle206230Object4* buffer, s32 x, s32 y, s32 width, s32 height, float scale_x, float scale_y, u32 color)
{
    s32 left = (float)x - 2.0f * scale_x;
    s32 top = (float)y - scale_y;
    resident_packet_add_rectangle((ResidentPacket*)buffer, left, top, left + (s32)((float)width + 5.0f * scale_x), top + (s32)((float)height + 2.5f * scale_y),
                                  0xFFF37F, color);
}

/**
 * @brief Draw the radar: its frame and one dot for every actor. The controlled member and the highlighted target get
 * an outline.
 * @param self Radar.
 * @param index Packet to fill.
 */
void draw_radar(Battle206230Object11* self, s32 index)
{
    if (g_battle->unk2c_bits.is_versus)
    {
        self->unk11c = 0;
    }

    self->unkbc[index] = 0;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    float scale_x;
    float scale_y;
    float right;
    scale_x = self->unka8;
    scale_y = self->unkac;

    if (g_battle->status->unk08_bits.has_bonus_gauge)
    {
        right = 602.0f + 0.165f * self->unk10c;
    }
    else
    {
        right = 602.0f + self->unk114;
    }

    float top = 14.0f + 0.5f * self->unk10c;
    float left = 12.0f + self->unkf4;
    height = (6.0f + self->unkf8) * scale_y;
    Battle206230Object4* buffer = self->unk90[index];
    reset_buffer(buffer);
    x = scale_x * (right - left);
    y = top * scale_y;
    resident_packet_set_alpha_2((ResidentPacket*)buffer, D_4ED330);
    width = left * scale_x;
    s32 x1 = x + width;
    s32 x2 = x1 + 1;
    resident_packet_add_rectangle((ResidentPacket*)buffer, x - 1, y - 2, x2, y, 0xFFF37F, (u32)(88.0f * self->unkb8) << 24 | 0xE0A04);
    s32 y1 = y + height;
    s32 y2 = y1 + 1;
    resident_packet_add_rectangle((ResidentPacket*)buffer, x1, y - 1, x1 + 2, y2, 0xFFF37F, (u32)(88.0f * self->unkb8) << 24 | 0xE0A04);
    resident_packet_add_rectangle((ResidentPacket*)buffer, x - 1, y1, x2, y1 + 2, 0xFFF37F, (u32)(88.0f * self->unkb8) << 24 | 0xE0A04);
    resident_packet_add_rectangle((ResidentPacket*)buffer, x - 2, y - 1, x, y2, 0xFFF37F, (u32)(88.0f * self->unkb8) << 24 | 0xE0A04);
    resident_packet_add_rectangle((ResidentPacket*)buffer, x, y, x1, y1, 0xFFF37F, (u32)(64.0f * self->unkb8) << 24 | 0xC120A);
    Battle206230Object10* focus = 0;
    s32 selected = -1;
    s32 focused = -1;
    s32 count = 0;
    Battle206230Object6* group = (Battle206230Object6*)g_battle->app->characters;
    Battle206230Object10* entries[11];

    for (s32 i = 0; i < 11; i++)
    {
        Battle206230Object10* entry = group->unk78[i];

        if (entry != 0 && !is_out_of_battle((const BattleObjectB84*)entry) &&
            (battle_get_side((BattleActor*)entry, 0) == 0 || !battle_actor_is_down((BattleActor*)entry)))
        {
            if (self->unk11c == entry)
            {
                selected = count;
            }

            if (!g_battle->unk2c_bits.is_versus && i == g_battle->status->controlled_member)
            {
                focused = count;
                focus = entry;
            }

            entries[count] = entry;
            count++;
        }
    }

    if (selected == -1)
    {
        if (focused != -1)
        {
            swap_entries(entries[0], entries[focused]);
        }
    }
    else if (selected == focused)
    {
        swap_entries(entries[0], entries[focused]);
    }
    else
    {
        if (focused != -1)
        {
            Battle206230Object10** slot = &entries[focused];
            Battle206230Object10* entry = entries[0];
            entries[0] = *slot;
            *slot = entry;
        }

        Battle206230Object10** slot = &entries[selected];
        Battle206230Object10* entry = entries[0];
        entries[0] = *slot;
        *slot = entry;
    }

    u32 alpha = (u32)(128.0f * self->unkb8);

    for (s32 i = count - 1; i >= 0; i--)
    {
        Battle206230Object10* entry = entries[i];
        x = scale_x * (right - self->unkf4 - 3.0f - 6.0f + self->unkf4 * (entry->unk60 - self->unk104) / self->unkfc);
        y = scale_y * (3.0f + (top - 1.5f) + self->unkf8 * (self->unk108 - entry->unk68) / self->unk100);
        width = 6.0f * scale_x;
        height = 3.0f * scale_y;

        if (entry == focus && entry != self->unk11c)
        {
            u32 color;
            float level;

            if (selected == -1)
            {
                color = 0xA0A0A0;
                level = 128.0f + 56.0f * func_004CC690(self->unkf0);
            }
            else
            {
                color = 0x888888;
                level = 100.0f + 56.0f * func_004CC690(self->unkf0);
            }

            color |= ((u32)level * alpha >> 7) << 24;
            draw_outline(buffer, x, y, width, height, scale_x, scale_y, color);
        }

        bool marked = false;

        if (entry == self->unk11c)
        {
            marked = true;
        }
        else if (self->unk120)
        {
            if ((self->unk120 & 1) && battle_get_side((BattleActor*)entry, 0) == 0)
            {
                marked = true;
            }
            else if ((self->unk120 & 2) && battle_get_side((BattleActor*)entry, 0) == 1)
            {
                marked = true;
            }
        }

        if (marked)
        {
            u32 color = 0x60BAC4;
            float level = 128.0f + 56.0f * func_004CC690(self->unkf0);
            color |= ((u32)level * alpha >> 7) << 24;
            draw_outline(buffer, x, y, width, height, scale_x, scale_y, color);
        }

        u32 color;

        if (battle_get_side((BattleActor*)entry, 0) == 0)
        {
            if (battle_actor_is_down((BattleActor*)entry))
            {
                color = 0xA85018;
            }
            else if (is_hp_low((Battle290E00Object*)entry))
            {
                color = 0x30A0B8;
            }
            else
            {
                color = 0xF89030;
            }
        }
        else
        {
            color = 0x142CD0;
        }

        color |= alpha << 24;
        resident_packet_add_rectangle((ResidentPacket*)buffer, x, y, x + width, y + height, 0xFFF37F, color);
    }

    self->unkbc[index] = 1;
}
#pragma pop

struct Battle206CB0Object3Bits7
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle206CB0Object3
{
    u8 unk00[0x2];
    u8 unk02;
    u8 unk03[0x4];
    union
    {
    u8 unk07;
    Battle206CB0Object3Bits7 unk07_bits;
    };
};

class Battle206CB0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0xB4];
    float unkb8;
    u8 unkbc[0x2];
    s8 unkbe;
    u8 unkbf;
    u8 unkc0[0x20];
    s32 unke0;
    s32 unke4;
    u8 unke8[0x8];
    float unkf0;
    u8 unkf4[0x18];
    float unk10c;
    u8 unk110[0x11];
    u8 unk121;
};

/** @brief Fade the radar in, draw it, and fade it out and delete it when it is closed. */
void BattleClass15C5A0::update()
{
    Battle206CB0Object2* self = (Battle206CB0Object2*)this;
    float step = g_battle->frame_ticks;

    if (!(((Battle206CB0Object3*)g_battle->status)->unk02 & 0x29))
    {
        switch (self->unke0)
        {
        case 0:
        {
            s32 time = self->unke4;
            time += (s32)step;

            if (time > 15)
            {
                self->unkbe = 1;
                time = 0;
                self->unke0++;
            }

            self->unke4 = time;
            break;
        }
        case 1:
            self->unkb8 += 0.04f * step;

            if (self->unkb8 > 1.0f)
            {
                self->unkb8 = 1.0f;
                self->unke0++;
            }

            break;
        case 2:
            if (self->unk121 != 0)
            {
                self->unke0++;
            }

            break;
        case 3:
            self->unkb8 -= 0.03f * step;

            if (self->unkb8 < 0.0f)
            {
                self->unkb8 = 0.0f;
                self->unke0++;
            }

            break;
        default:
            self->unkbe = 0;
            func_004D65C0(self);
            self->func_slot10();
            return;
        }

        self->unk10c = approach_over_time(self, 3.0f, self->unk10c, ((Battle206CB0Object3*)g_battle->status)->unk07_bits.bit7 != 0 ? 106.0f : 0.0f);
        self->unkf0 += 0.125f * step;

        if (self->unkf0 > 50000.0f)
        {
            self->unkf0 = 0.0f;
        }
    }

    if (self->unkb8 > 0.0f)
    {
        draw_radar((Battle206230Object11*)self, self->unkbf);
        self->unkbe = 1;
    }
    else
    {
        self->unkbe = 0;
    }
}

struct Battle206EE0Object7Bits8
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle206EE0Object7
{
    u8 unk00[0x8];
    union
    {
    u8 unk08;
    Battle206EE0Object7Bits8 unk08_bits;
    };
};

/** @brief Create the packets, and take the size of the map from the limits of the stage. */
BattleClass15C5A0::BattleClass15C5A0() : BattleScreenCallbackPass(1)
{
    BattleClass15C5A0* self = this;
    type_id = 0x4002;
    self->step = 0;
    self->start_time = 0;
    self->unke8 = 0;
    self->unkec = 0;
    create_packets(self->packets, 0x9E);
    self->is_closing = 0;
    self->glow_phase = 0;
    BattleStage* stage = g_battle->app->stage_holder->stage;
    self->stage_min_x = stage->unk1b4;
    self->stage_max_z = stage->unk1c0;
    float stage_width;
    float stage_depth;
    float max_x;
    float min_x;
    float max_z;
    float min_z;
    max_x = stage->unk1b8;
    min_x = stage->unk1b4;
    max_z = stage->unk1c0;
    min_z = stage->unk1bc;
    stage_depth = max_z - min_z;
    self->unk118 = self->area_scale_y;
    stage_width = max_x - min_x;

    if (((Battle206EE0Object7*)g_battle->status)->unk08 & 1)
    {
        self->map_width = 0.75f * (0.015f * stage_width);
        self->map_height = 0.5f * (0.015f * stage_depth);
    }
    else
    {
        self->map_width = 0.015f * stage_width;
        self->map_height = 0.5f * (0.015f * stage_depth);
    }

    self->stage_width = stage_width;
    self->stage_depth = stage_depth;
    self->slide = 0;
    self->unk110 = 0;

    if (((Battle206EE0Object7*)g_battle->status)->unk08_bits.bit5 != 0)
    {
        self->right_offset = 0.0f;
    }
    else
    {
        self->right_offset = 17.0f;
    }

    self->highlighted_actor = 0;
    self->highlighted_sides = 0;
}
