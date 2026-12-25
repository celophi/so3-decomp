#include "overlays/3454-00/interface/command_list.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"

struct Battle227840Object2
{
    u8 unk00[0x134];
    Battle227840Object3* unk134;
    u8 unk138[0x4];
    float unk13c;
    float unk140;
    float unk144;
    s32 unk148;
    float unk14c;
    u32 unk150;
    s32 unk154;
    u8 unk158[0x11];
    s8 unk169;
};

struct Battle227840Object3
{
    s32 unk00;
};

/**
 * @brief Run the animation of one menu command: fade in or out, slide, turn, change of member, or the pulse of the
 *        selected one.
 * @param self Menu command.
 */
void update_command_entry(Battle227840Object2* self)
{
    float rate;
    float alpha;
    float fade_rate;
    float faded_alpha;
    float pulse_angle;
    float pulse_speed;
    float new_angle;

    switch (self->unk150)
    {
    case 1:
        if (self->unk154 == 0)
        {
            self->unk14c = self->unk148;
            self->unk13c = 0.0f;
            self->unk169 = 1;
            self->unk154++;
        }

        rate = g_field_runtime->rate;
        alpha = self->unk13c + 32.0f * rate;

        if (!(alpha < 128.0f))
        {
            self->unk150 = 7;
            alpha = 128.0f;
            self->unk134->unk00++;
        }

        self->unk13c = alpha;
        break;
    case 2:
        fade_rate = g_field_runtime->rate;
        faded_alpha = self->unk13c - 32.0f * fade_rate;
        self->unk13c = faded_alpha;

        if (faded_alpha <= 0.0f)
        {
            self->unk169 = 0;
            self->unk150 = 0;
            self->unk134->unk00++;
            return;
        }
    default:
        break;
    case 3:
        update_command_slide_in((Battle227D40Object2*)self);
        break;
    case 4:
        update_command_slide_out((Battle227C70Object2*)self);
        break;
    case 5:
        update_command_turn((Battle227B70Object2*)self);
        break;
    case 6:
        update_command_change((Battle227A40Object2*)self);
        break;
    case 7:
        if (self->unk148 == 0)
        {
            pulse_angle = self->unk144;

            if (pulse_angle < 90.0f)
            {
                pulse_speed = 9.0f;
            }
            else
            {
                pulse_speed = 3.0f;
            }

            new_angle = pulse_angle;
            new_angle += pulse_speed * g_field_runtime->rate;
            self->unk144 = new_angle;
            self->unk140 = 128.0f + 80.0f * ee_abs(func_004CC690(3.1415927f * new_angle / 180.0f));
        }

        break;
    }
}

struct Battle227A40Object2
{
    u8 unk00[0x94];
    float unk94;
    u8 unk98[0x94];
    float unk12c;
    float unk130;
    Battle227A40Object3* unk134;
    float unk138;
    u8 unk13c[0x10];
    float unk14c;
    s32 unk150;
    s32 unk154;
    float unk158;
    u8 unk15c[0x4];
    s32 unk160;
    u8 unk164[0x6];
    s8 unk16a;
};

struct Battle227A40Object3
{
    s32 unk00;
};

/**
 * @brief Unfold a menu command again after the member changed, with the blocked mark of the new member.
 * @param self Menu command.
 */
void update_command_change(Battle227A40Object2* self)
{
    if (self->unk154 == 0)
    {
        self->unk16a = self->unk160;
        self->unk94 = 0.0f;
        self->unk130 = 0.0f;
        self->unk12c = 0.0f;
        self->unk138 = 0.09f;
        self->unk154++;
        return;
    }

    float speed = self->unk138;
    float progress = self->unk94;
    progress += speed * g_field_runtime->rate;

    if (!(progress < 1.0f))
    {
        progress = 1.0f;
    }

    self->unk94 = progress;
    float new_progress = self->unk158;
    new_progress += speed * g_field_runtime->rate;
    progress = new_progress;

    if (!(progress < 1.0f))
    {
        self->unk150 = 7;
        progress = 1.0f;
        self->unk134->unk00++;
    }

    self->unk158 = progress;
    float distance = self->unk14c;
    self->unk12c = 12.0f * distance * progress;
    self->unk130 = -14.0f * distance * progress;
    speed -= 0.006f;

    if (speed < 0.05f)
    {
        speed = 0.05f;
    }

    self->unk138 = speed;
}

struct Battle227B70Object2
{
    u8 unk00[0x12C];
    float unk12c;
    float unk130;
    Battle227B70Object3* unk134;
    float unk138;
    u8 unk13c[0xC];
    s32 unk148;
    float unk14c;
    s32 unk150;
    s32 unk154;
    float unk158;
    u8 unk15c[0x4];
    s32 unk160;
};

struct Battle227B70Object3
{
    s32 unk00;
};

/**
 * @brief Move a menu command to its new row when the selection turns.
 * @param self Menu command.
 */
void update_command_turn(Battle227B70Object2* self)
{
    float position;

    if (self->unk154 == 0)
    {
        self->unk158 = self->unk160;
        self->unk14c = self->unk148;
        self->unk138 = (self->unk158 - self->unk14c) / 4.0f;
        self->unk154++;
    }

    float goal = self->unk158;
    position = self->unk14c + self->unk138 * g_field_runtime->rate;

    if (!(self->unk138 < 0.0f))
    {
        if (position < goal)
        {
            goto block_5;
        }

        goto block_7;
    }

block_5:

    if (self->unk138 < 0.0f && position <= goal)
    {
    block_7:
        self->unk150 = 7;
        position = goal;
        self->unk134->unk00++;
    }

    self->unk14c = position;
    self->unk12c = 12.0f * position;
    self->unk130 = -14.0f * position;
    self->unk148 = (s32)position;
}

struct Battle227C70Object2
{
    u8 unk00[0x12C];
    float unk12c;
    u8 unk130[0x4];
    Battle227C70Object3* unk134;
    float unk138;
    float unk13c;
    u8 unk140[0x10];
    s32 unk150;
    s32 unk154;
    float unk158;
    u8 unk15c[0xD];
    s8 unk169;
};

struct Battle227C70Object3
{
    s32 unk00;
};

/**
 * @brief Slide a menu command out to the left and fade it out.
 * @param entry Menu command.
 */
void update_command_slide_out(Battle227C70Object2* entry)
{
    if (entry->unk154 == 0)
    {
        entry->unk138 = 0.0f;
        entry->unk158 = entry->unk12c;
        entry->unk154++;
    }

    float speed = 1.68f + entry->unk138;
    entry->unk138 = speed;
    float x = entry->unk12c;
    x -= speed * g_field_runtime->rate;
    entry->unk12c = x;
    float alpha = 128.0f * (1.0f - ee_abs(x - entry->unk158) / 128.0f);
    entry->unk13c = alpha;

    if (alpha <= 0.0f)
    {
        entry->unk169 = 0;
        entry->unk150 = 0;
        entry->unk134->unk00++;
    }
}

struct Battle227D40Object2
{
    u8 unk00[0x12C];
    float unk12c;

    float get_unk12c() const
    {
    return unk12c;
    }

    float unk130;
    Battle227D40Object3* unk134;
    float unk138;
    float unk13c;
    u8 unk140[0x8];
    s32 unk148;
    float unk14c;
    s32 unk150;
    s32 unk154;
    float unk158;
    u8 unk15c[0xD];
    s8 unk169;
};

struct Battle227D40Object3
{
    s32 unk00;
};

/**
 * @brief Slide a menu command in from the right and fade it in.
 * @param self Menu command.
 */
void update_command_slide_in(Battle227D40Object2* self)
{
    if (self->unk154 == 0)
    {
        float row = self->unk148;
        self->unk14c = row;
        self->unk130 = -14.0f * row;
        self->unk158 = 12.0f * row;
        self->unk12c = 256.0f + 12.0f * row;
        self->unk138 = 30.0f;
        self->unk13c = 0.0f;
        self->unk169 = 1;
        self->unk154++;
    }

    float speed = self->unk138 - 1.68f;

    if (speed < 1.0f)
    {
        speed = 1.0f;
    }

    self->unk138 = speed;
    float goal_x = self->unk158;
    float x = self->get_unk12c() - speed * g_field_runtime->rate;

    if (x <= goal_x)
    {
        self->unk150 = 7;
        x = goal_x;
        self->unk134->unk00++;
    }

    self->unk12c = x;
    self->unk13c = 128.0f * (1.0f - ee_abs(x - goal_x) / 256.0f);
}

struct Battle227E70Part
{
    u8 unk00[0x30];
    float unk30;
    u8 unk34[0x10];
    float unk44;
    float unk48;
    float unk4c;
    u8 unk50[0xE];
    s8 unk5e;
    u8 unk5f[0x5];
};

struct Battle227E70Number
{
    Battle227E70Part parts[3];
    float unk12c;
    float unk130;
    u8 unk134[0x8];
    float unk13c;
    float unk140;
    u8 unk144[0x4];
    s32 unk148;
    float unk14c;
    u8 unk150[0x18];
    u8 unk168;
    u8 unk169;
    u8 unk16a;
};

struct Battle227E70Point
{
    float unk00;
    float unk04;
};

struct Battle227E70Packet
{
    u64* unk00;
};

/**
 * @brief Put an alpha value on top of a color.
 * @param alpha Alpha value.
 * @param color Packed color without alpha.
 * @return Packed color.
 */
static inline s64 make_vertex_color(float alpha, s64 color)
{
    return (s32)alpha << 24 | color;
}

/**
 * @brief Write the packet of one menu command: a bar behind the selected one, the images, and the mark on a blocked
 *        one.
 * @param self Menu command.
 * @param packet Packet cursor to advance.
 * @param origin Position of the command list.
 * @param z Depth.
 * @param alpha Opacity of the whole list.
 */
void draw_command_entry(Battle227E70Number* self, Battle227E70Packet* packet, Battle227E70Point* origin, s32 z, float alpha)
{
    if (self->unk13c > 0.0f)
    {
        FieldVec4A position;
        position.x = origin->unk00 + self->unk12c;
        position.y = origin->unk04 + self->unk130;
        alpha = alpha * self->unk13c / 128.0f;
        float distance = ee_abs(self->unk14c);

        if (distance < 1.0f)
        {
            float scale_x = g_field_runtime->screen_scale_x;
            float scale_y = g_field_runtime->screen_scale_y;
            float offset_y = g_field_runtime->screen_offset_y;
            float offset_x = g_field_runtime->screen_offset_x;
            s32 left;
            s32 left2;
            s32 top;
            s32 bottom;
            float y = position.y;
            float x = position.x;
            top = (s32)(offset_y + (4.0f + y) * scale_y);
            bottom = (s32)(offset_y + (18.0f + y) * scale_y);
            left = (s32)(offset_x + (-24.0f + x) * scale_x);
            left2 = (s32)(offset_x + (-40.0f + x) * scale_x);
            float width = (float)(u32)D_1B60F0[self->unk168] * self->parts[1].unk30;
            s32 right = (s32)(offset_x + scale_x * (84.0f + width + x));
            s32 right2 = (s32)(offset_x + scale_x * (68.0f + width + x));
            float opacity = (1.0f - distance) * alpha;
            u64* data = packet->unk00;
            *data++ = GIF_TAG_NREG(10) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
            *data++ = 0x15151510 | (s64)0xF5 << 32;
            *data++ = 0x24C;
            *data++ = make_vertex_color(opacity, 0x683028);
            *data++ = (s64)left | (s64)top << 16 | (s64)z << 32;
            *data++ = make_vertex_color(0.0625f * opacity, 0x342420);
            *data++ = (s64)right | (s64)top << 16 | (s64)z << 32;
            *data++ = make_vertex_color(opacity, 0x683028);
            *data++ = (s64)left2 | (s64)bottom << 16 | (s64)z << 32;
            *data++ = make_vertex_color(0.0625f * opacity, 0x342420);
            *data++ = (s64)right2 | (s64)bottom << 16 | (s64)z << 32;
            *data++ = 0;
            packet->unk00 = data;
        }

        float size = self->unk140 > 0.0f ? self->unk140 : distance < 1.0f ? 128.0f - 48.0f * distance : 80.0f;
        self->parts[1].unk44 = size;
        self->parts[1].unk48 = size;
        self->parts[1].unk4c = size;
        self->parts[0].unk44 = size;
        self->parts[0].unk48 = size;
        self->parts[0].unk4c = size;
        self->parts[2].unk44 = size;
        self->parts[2].unk48 = size;
        self->parts[2].unk4c = size;
        self->parts[0].unk5e = self->unk148 == 0 ? -1 : 9;
        float shade;

        if (self->unk14c < 0.0f)
        {
            shade = 128.0f - 96.0f * distance;
        }
        else if (self->unk14c < 1.0f)
        {
            shade = 128.0f - 104.0f * distance;
        }
        else
        {
            shade = 104.0f - 16.0f * distance;
        }

        shade = shade * alpha / 128.0f;
        func_004535B0(&self->parts[1], packet, &position, z, shade, 0);
        func_004535B0(&self->parts[0], packet, &position, z, shade, 0);

        if (self->unk16a != 0)
        {
            func_004535B0(&self->parts[2], packet, &position, z, shade, 0);
        }
    }
}

struct Battle228320Object4
{
    u8 unk00[0xC0];
    u8 unkc0[2192];
    u32 unk950;
    s32 unk954;
    u8 unk958[0x4];
    s32 unk95c;
    u8 unk960[0x20];
    u32 unk980;
};

struct Battle228320Object
{
    u8 unk00[0x140];
    s32 unk140;
    s32 unk144;
    u8 unk148[0x8];
    s32 unk150;
    s32 unk154;
    s32 unk158;
    s32 unk15c;
    s32 unk160;
    s32 unk164;
    u8 unk168[0x4];
};

/**
 * @brief Run the animation of the menu's command list, then that of its six commands.
 * @param self Command list.
 */
void update_command_list(Battle228320Object4* self)
{
    switch (self->unk950)
    {
    case 1:
        open_command_list((Battle228780Object3*)self);
        break;
    case 2:
        close_command_list((Battle228640Object3*)self);
        break;
    case 3:
        turn_command_list((BattleCommandList*)self);
        break;
    case 4:
        Battle228320Object* shown_entry = (Battle228320Object*)self->unkc0;

        if (self->unk954 == 0)
        {
            s32 shown_index = 0;

            do
            {
                shown_entry->unk150 = 1;
                shown_entry->unk154 = 0;
                shown_index++;
                shown_entry->unk140 = 0;
                shown_entry->unk144 = 0;
                shown_entry->unk158 = 0;
                shown_entry->unk160 = 0;
                shown_entry->unk15c = 0;
                shown_entry->unk164 = 0;
                shown_entry++;
            } while (shown_index < 6);

            self->unk954++;
        }
        else if (self->unk95c == 6)
        {
            self->unk950 = 0;
        }

        break;
    case 5:
        Battle228320Object* hidden_entry = (Battle228320Object*)self->unkc0;

        if (self->unk954 == 0)
        {
            s32 hidden_index = 0;

            do
            {
                hidden_entry->unk150 = 2;
                hidden_entry->unk154 = 0;
                hidden_index++;
                hidden_entry->unk140 = 0;
                hidden_entry->unk144 = 0;
                hidden_entry->unk158 = 0;
                hidden_entry->unk160 = 0;
                hidden_entry->unk15c = 0;
                hidden_entry->unk164 = 0;
                hidden_entry++;
            } while (hidden_index < 6);

            self->unk954++;
        }
        else if (self->unk95c == 6)
        {
            self->unk950 = 0;
        }

        break;
    case 6:
        if (self->unk954 == 0)
        {
            u32 blocked = self->unk980;
            Battle228320Object* changed_entry = (Battle228320Object*)self->unkc0;
            s32 changed_index = 0;

            do
            {
                changed_entry->unk150 = 6;
                changed_entry->unk154 = 0;
                s32 is_blocked = blocked & 1;
                changed_entry->unk140 = 0;
                changed_index++;
                changed_entry->unk144 = 0;
                changed_entry->unk158 = 0;
                blocked >>= 1;
                changed_entry->unk160 = 0;
                changed_entry->unk15c = 0;
                changed_entry->unk164 = 0;
                changed_entry->unk160 = is_blocked;
                changed_entry++;
            } while (changed_index < 6);

            self->unk954++;
        }
        else if (self->unk95c == 6)
        {
            self->unk950 = 0;
        }

        break;
    }

    void* entry = self->unkc0;
    s32 index = 0;

    do
    {
        update_command_entry((Battle227840Object2*)entry);
        index++;
        entry = (u8*)entry + 0x16C;
    } while (index < 6);
}

/**
 * @brief Turn the command list to a new selection.
 * @param list Command list.
 */
void turn_command_list(BattleCommandList* list)
{
    s32 shift;

    if (list->state_step == 0)
    {

        if (list->unk980 == 0 && list->selected_command == 5)
        {
            shift = 1;
        }
        else if (list->selected_command == 0 && list->unk980 == 5)
        {
            shift = -1;
        }
        else
        {
            shift = list->unk980 - list->selected_command;
        }

        BattleCommandEntry* entry = list->entries;
        s32 index = 0;

        do
        {
            s32 row = entry->unk148 - shift;

            if (row <= -2)
            {
                row = 4;
            }
            else if (row > 4)
            {
                row = -1;
            }

            entry->state = 5;
            entry->unk154 = 0;
            index++;
            entry->unk140 = 0;
            entry->unk144 = 0;
            entry->unk158 = 0;
            entry->unk160 = 0;
            entry->unk15c = 0;
            entry->unk164 = 0;
            entry->unk160 = row;
            entry++;
        } while (index < 6);

        list->selected_command = list->unk980;
        list->state_step++;
        return;
    }

    if (list->finished_count == 6)
    {
        list->state = 0;
    }
}

struct Battle228640Object4
{
    s32 unk0;
    s32 unk4;
    u8 unk8[0x8];
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    u8 unk28[0x144];
};

struct Battle228640Object3
{
    u8 unk00[0x200];
    Battle228640Object4 unk200[5];
    u8 unk91c[0x2C];
    float unk948;
    u8 unk94c[0x4];
    s32 unk950;
    s32 unk954;
    s32 unk958;
    s32 unk95c;
    u8 unk960[0x20];
    s32 unk980;
    s32 unk984;
};

/**
 * @brief Close the command list: the commands slide out one after the other.
 * @param list Command list.
 */
void close_command_list(Battle228640Object3* list)
{
    switch (list->unk954)
    {
    case 0:
        list->unk980 = list->unk958 + 5;
        list->unk984 = 5;
        list->unk954++;
        break;
    case 1:
        float delay = list->unk948 - g_field_runtime->rate;

        if (delay <= 0.0f)
        {
            list->unk980--;
            list->unk984--;
            s32 index = list->unk980;

            if (index >= 0)
            {
                index = index % 6;
            }
            else
            {
                index = 5;
            }

            Battle228640Object4* entry = &list->unk200[index];
            entry->unk10 = 4;
            entry->unk14 = 0;
            entry->unk0 = 0;
            entry->unk4 = 0;
            entry->unk18 = 0;
            entry->unk20 = 0;
            entry->unk1c = 0;
            entry->unk24 = 0;

            if (list->unk984 >= 0)
            {
                delay = 1.2f;
            }
            else
            {
                list->unk954++;
            }
        }

        list->unk948 = delay;
        break;
    case 2:
        if (list->unk95c == 6)
        {
            list->unk950 = 0;
        }

        break;
    }
}

struct Battle228780Object4
{
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 unkc[0x4];
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    u8 unk28[0x144];
};

struct Battle228780Object3
{
    u8 unk00[0x200];
    Battle228780Object4 unk200[1];
    u8 unk36c[0x29];
    s8 unk395;
    u8 unk396[0x16B];
    s8 unk501;
    u8 unk502[0x16B];
    s8 unk66d;
    u8 unk66e[0x16B];
    s8 unk7d9;
    u8 unk7da[0x16B];
    s8 unk945;
    u8 unk946[0x2];
    float unk948;
    u8 unk94c[0x4];
    s32 unk950;
    s32 unk954;
    s32 unk958;
    s32 unk95c;
    u8 unk960[0x20];
    s32 unk980;
    s32 unk984;
};

/**
 * @brief Open the command list: the commands slide in one after the other.
 * @param self Command list.
 */
void open_command_list(Battle228780Object3* self)
{
    s32 index;

    switch (self->unk954)
    {
    case 0:
        *(s8*)((u8*)self + 0x229) = 0;
        self->unk395 = 0;
        self->unk501 = 0;
        self->unk66d = 0;
        self->unk7d9 = 0;
        self->unk945 = 0;
        self->unk980 = self->unk958 + 5;
        self->unk984 = 5;
        self->unk954++;
    case 1:
        float delay = self->unk948 - g_field_runtime->rate;

        if (delay <= 0.0f)
        {
            self->unk980--;
            self->unk984--;
            s32 next_index = self->unk980;

            if (next_index >= 0)
            {
                index = next_index;
                index = index % 6;
            }
            else
            {
                index = 5;
            }

            s32 row;
            Battle228780Object4* entry = &self->unk200[index];
            row = self->unk984;
            entry->unk10 = 3;
            entry->unk14 = 0;
            entry->unk0 = 0;
            entry->unk4 = 0;
            entry->unk18 = 0;
            entry->unk20 = 0;
            entry->unk1c = 0;
            entry->unk24 = 0;
            entry->unk8 = row;

            if (self->unk984 >= 0)
            {
                delay = 1.2f;
            }
            else
            {
                self->unk954++;
            }
        }

        self->unk948 = delay;
        break;
    case 2:
        if (self->unk95c == 6)
        {
            self->unk950 = 0;
        }

        break;
    }
}

struct Battle2288E0Tag
{
    u64 unk00;
    u64 unk08;
};
struct Battle2288E0Object
{
    u8 unk00[0x20];
    u8 unk20[0x84];
    s32 unka4;
    u8 unka8[0x10];
    Battle2288E0Tag* unkb8;
    u8 unkbc[0x4];
    Battle227E70Number unkc0[6];
    u8 unk948[0x4];
    float unk94c;
};
struct Battle2288E0Entry
{
    Battle227E70Number* part;
    s32 depth;
};

/**
 * @brief Draw the visible menu commands, from the last row to the first.
 * @param self Command list.
 * @return Whether anything was drawn.
 */
bool draw_command_list(Battle2288E0Object* self)
{
    Battle2288E0Entry entries[9];
    Battle2288E0Entry* entry = entries;
    Battle227E70Number* part = self->unkc0;
    s32 count = 0;

    for (s32 i = 0; i < 6; i++, part++)
    {
        if (part->unk169 != 0)
        {
            entry->part = part;
            count++;
            entry->depth = part->unk148;
            entry++;
        }
    }

    if (count == 0)
    {
        return false;
    }

    if (count >= 2)
    {
        for (s32 i = 0; i < count - 1; i++)
        {
            s32 j = count - 1;
            Battle2288E0Entry* current = &entries[j];
            Battle2288E0Entry* previous = current - 1;

            for (; j > i; j--, current--, previous--)
            {
                Battle227E70Number* swapped;
                s32 depth = previous->depth;

                if (depth < current->depth)
                {
                    swapped = previous->part;
                    previous->part = current->part;
                    previous->depth = current->depth;
                    current->part = swapped;
                    current->depth = depth;
                }
            }
        }
    }

    void* origin = self->unk20;
    s32 depth;
    Battle2288E0Entry* item;
    s32 i;
    Battle2288E0Tag* start = self->unkb8;
    Battle2288E0Tag* cursor = start;
    cursor++;
    depth = self->unka4;
    float scale = self->unk94c;

    item = entries;

    for (i = 0; i < count; i++, item++)
    {
        draw_command_entry(item->part, (Battle227E70Packet*)&cursor, (Battle227E70Point*)origin, depth, scale);
    }

    start->unk00 = (u64)(((u32)cursor - (u32)start - 0x10) / 16) | 0x70000000;
    return true;
}

/**
 * @brief Finish the packet.
 * @param value Notification value, not used.
 */
void BattleCommandList::on_packet_complete(u32 value)
{
    func_4D00B0(this);
}

/** @brief Mark the packet active and queue it. */
void BattleCommandList::render()
{
    dma_pending = 1;
    func_461830(&storage, (LibDmaCallbacks*)this);
}

/**
 * @brief Update the command list, then draw it.
 * @param first Whether to do anything.
 * @param second Whether to update.
 * @param third Whether to draw.
 */
void BattleCommandList::update_and_draw(bool first, bool second, bool third)
{
    if (first)
    {
        if (second)
        {
            update_command_list((Battle228320Object4*)this);
        }

        if (third && draw_command_list((Battle2288E0Object*)this))
        {
            packet_built = 1;
        }
    }
}

struct Battle228B60Object2
{
    u8 unk00[0x20];
    s32 unk20;
    s32 unk24;
    s32 unk28;
    float unk2c;
    u8 unk30[0x3C];
    s16 unk6c;
    u8 unk6e[0x42];
    u8 unkb0[16];
    u8 unkc0[2188];
    float unk94c;
    s32 unk950;
    s32 unk954;
    s32 unk958;
    u8 unk95c[1];
};

struct Battle228B60Object
{
    u8 unk00[0x20];
    float unk20;
    float unk24;
    u8 unk28[0x3C];
    u8 unk64[32];
    float unk84;
    float unk88;
    u8 unk8c[0x3C];
    u8 unkc8[32];
    float unke8;
    float unkec;
    u8 unkf0[0x44];
    s32 unk134;
    u8 unk138[0x18];
    s32 unk150;
    u8 unk154[0x14];
    s8 unk168;
    s8 unk169;
    s8 unk16a;
    u8 unk16b[0x1];
};

// TODO: this one only matches with loop-invariant motion off; I haven't worked out what the original did.
#pragma push
#pragma opt_loop_invariants off
/**
 * @brief Set the command list up with the images of its six commands, all hidden.
 * @param self Command list.
 * @return One on success, else zero.
 */
s32 init_command_list(Battle228B60Object2* self)
{
    self->unk6c = 0x7FF0;
    self->unk20 = 0;
    self->unk24 = 0;
    self->unk28 = 0;
    self->unk2c = 1.0f;

    if (lib_allocate_drawing_storage((LibStorageBlock0C*)self->unkb0, 410) == 0)
    {
        return 0;
    }

    Battle228B60Object* entry = (Battle228B60Object*)self->unkc0;
    s32 index = 0;

    do
    {
        entry->unk134 = (s32)self->unk95c;
        ((LibImageAnimation*)entry)->lib_draw_state_init();
        ((LibImageAnimation*)entry)->set_display_chunk(index + 0x45);
        ((LibImageAnimation*)entry)->start(0);
        entry->unk20 = 20.0f;
        entry->unk24 = 16.0f;
        ((LibImageAnimation*)entry->unk64)->lib_draw_state_init();
        ((LibImageAnimation*)entry->unk64)->set_display_chunk(index);
        ((LibImageAnimation*)entry->unk64)->start(0);
        entry->unk84 = -20.0f;
        entry->unk88 = 4.0f;
        ((LibImageAnimation*)entry->unkc8)->lib_draw_state_init();
        ((LibImageAnimation*)entry->unkc8)->set_display_chunk(0x4B);
        ((LibImageAnimation*)entry->unkc8)->start(0);
        entry->unke8 = 20.0f;
        entry->unkec = 20.0f;
        entry->unk150 = 0;
        entry->unk168 = index;
        entry->unk16a = 0;
        index++;
        entry->unk169 = 0;
        entry++;
    } while (index < 6);

    self->unk94c = 128.0f;
    self->unk950 = 0;
    self->unk954 = 0;
    self->unk958 = 0;
    return 1;
}
#pragma pop
