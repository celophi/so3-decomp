#include "overlays/3454-00/system/radar.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/system/screen_pass.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_stage.h"

class BattleActor;

struct ResidentPacket;

struct BattleStatus;

struct BattleStatus;

extern const s64 D_4ED330;

struct Battle206230Object11
{
    u8 unk00[0x90];
    ResidentPacket* unk90[6];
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
    BattleActor* unk11c;
    u8 unk120;
};

/**
 * @brief Start a packet buffer again.
 * @param buffer Buffer.
 */
// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
static inline void reset_buffer(ResidentPacket* buffer)
{
    buffer->unk08 = (u8*)(((s32)buffer->unk00) + 0x40);
    buffer->unk0c = (u8*)(((s32)buffer->unk08));
    buffer->is_blended = 1;
}

/**
 * @brief Exchange two entries.
 * @param first First entry.
 * @param second Second entry.
 */
static inline void swap_entries(BattleActor*& first, BattleActor*& second)
{
    BattleActor* entry = first;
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
static inline void draw_outline(ResidentPacket* buffer, s32 x, s32 y, s32 width, s32 height, float scale_x, float scale_y, u32 color)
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
    ResidentPacket* buffer = self->unk90[index];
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
    BattleActor* focus = 0;
    s32 selected = -1;
    s32 focused = -1;
    s32 count = 0;
    BattleCharacterManager* group = (BattleCharacterManager*)g_battle->app->characters;
    BattleActor* entries[11];

    for (s32 i = 0; i < 11; i++)
    {
        BattleActor* entry = (BattleActor*)group->actors[i];

        if (entry != 0 && !is_out_of_battle((const BattleObjectB84*)entry) &&
            (battle_get_side((BattleActor*)entry, 0) == 0 || !entry->is_down()))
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
            BattleActor** slot = &entries[focused];
            BattleActor* entry = entries[0];
            entries[0] = *slot;
            *slot = entry;
        }

        BattleActor** slot = &entries[selected];
        BattleActor* entry = entries[0];
        entries[0] = *slot;
        *slot = entry;
    }

    u32 alpha = (u32)(128.0f * self->unkb8);

    for (s32 i = count - 1; i >= 0; i--)
    {
        BattleActor* entry = entries[i];
        x = scale_x * (right - self->unkf4 - 3.0f - 6.0f + self->unkf4 * (entry->position.x - self->unk104) / self->unkfc);
        y = scale_y * (3.0f + (top - 1.5f) + self->unkf8 * (self->unk108 - entry->position.z) / self->unk100);
        width = 6.0f * scale_x;
        height = 3.0f * scale_y;

        if (entry == focus && entry != self->unk11c)
        {
            u32 color;
            float level;

            if (selected == -1)
            {
                color = 0xA0A0A0;
                level = 128.0f + 56.0f * lib_sine_degree9(self->unkf0);
            }
            else
            {
                color = 0x888888;
                level = 100.0f + 56.0f * lib_sine_degree9(self->unkf0);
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
            float level = 128.0f + 56.0f * lib_sine_degree9(self->unkf0);
            color |= ((u32)level * alpha >> 7) << 24;
            draw_outline(buffer, x, y, width, height, scale_x, scale_y, color);
        }

        u32 color;

        if (battle_get_side((BattleActor*)entry, 0) == 0)
        {
            if (entry->is_down())
            {
                color = 0xA85018;
            }
            else if (entry->is_hp_low())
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

/** @brief Fade the radar in, draw it, and fade it out and delete it when it is closed. */
void BattleRadar::update()
{
    float step = g_battle->frame_ticks;

    if (!(((BattleStatus*)g_battle->status)->pause_flags & 0x29))
    {
        switch (this->step)
        {
        case 0:
        {
            s32 time = start_time;
            time += (s32)step;

            if (time > 15)
            {
                is_packet_ready = 1;
                time = 0;
                this->step++;
            }

            start_time = time;
            break;
        }
        case 1:
            opacity += 0.04f * step;

            if (opacity > 1.0f)
            {
                opacity = 1.0f;
                this->step++;
            }

            break;
        case 2:
            if ((u8)is_closing != 0)
            {
                this->step++;
            }

            break;
        case 3:
            opacity -= 0.03f * step;

            if (opacity < 0.0f)
            {
                opacity = 0.0f;
                this->step++;
            }

            break;
        default:
            is_packet_ready = 0;
            lib_object_detach_owner(this);
            destroy();
            return;
        }

        slide = approach_over_time(this, 3.0f, slide, ((BattleStatus*)g_battle->status)->unk07_bits.is_menu_list_open != 0 ? 106.0f : 0.0f);
        glow_phase += 0.125f * step;

        if (glow_phase > 50000.0f)
        {
            glow_phase = 0.0f;
        }
    }

    if (opacity > 0.0f)
    {
        draw_radar((Battle206230Object11*)this, fill_index);
        is_packet_ready = 1;
    }
    else
    {
        is_packet_ready = 0;
    }
}

/** @brief Create the packets, and take the size of the map from the limits of the stage. */
BattleRadar::BattleRadar() : BattleScreenCallbackPass(1)
{
    type_id = 0x4002;
    step = 0;
    start_time = 0;
    unke8 = 0;
    unkec = 0;
    create_packets(packets, 0x9E);
    is_closing = 0;
    glow_phase = 0;
    BattleStage* stage = g_battle->app->stage_holder->stage;
    stage_min_x = stage->min_x;
    stage_max_z = stage->max_z;
    float stage_width;
    float stage_depth;
    float max_x;
    float min_x;
    float max_z;
    float min_z;
    max_x = stage->max_x;
    min_x = stage->min_x;
    max_z = stage->max_z;
    min_z = stage->min_z;
    stage_depth = max_z - min_z;
    unk118 = area_scale_y;
    stage_width = max_x - min_x;

    if (((BattleStatus*)g_battle->status)->unk08 & 1)
    {
        map_width = 0.75f * (0.015f * stage_width);
        map_height = 0.5f * (0.015f * stage_depth);
    }
    else
    {
        map_width = 0.015f * stage_width;
        map_height = 0.5f * (0.015f * stage_depth);
    }

    this->stage_width = stage_width;
    this->stage_depth = stage_depth;
    slide = 0;
    unk110 = 0;

    if (((BattleStatus*)g_battle->status)->unk08_bits.has_bonus_gauge != 0)
    {
        right_offset = 0.0f;
    }
    else
    {
        right_offset = 17.0f;
    }

    highlighted_actor = 0;
    highlighted_sides = 0;
}
