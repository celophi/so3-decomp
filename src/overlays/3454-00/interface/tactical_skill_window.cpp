#include "overlays/3454-00/interface/tactical_skill_window.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/interface/battle_camp.h"
#include "overlays/3454-00/interface/factor_tooltip.h"

struct Battle22A030Row
{
    u8 unk00[0x3C];
    s8 unk3c;
    s8 unk3d;
    u8 unk3e[0x56];
    s32 unk94;
    u8 unk98[0x7C];
    float unk114;
};

/** @brief Cursor frame around a row. */
struct Battle22A030Frame
{
    u8 unk00[0x10];
    float unk10;
    float unk14;
    u8 unk18[0x18];
    float unk30;
    u8 unk34[0x1];
    u8 unk35;
    u8 unk36[0x1E];
    float unk54;
    float unk58;
    float unk5c;
    u8 unk60[0x18];
    s8 unk78;
    s8 unk79;
    u8 unk7a[0x1A];
};

struct Battle22A030Object10
{
    u8 unk00[0xCB];
    s8 unkcb;
    u8 unkcc[0x24];
    Battle22A030Object2* unkf0;
    Battle22A030Row unkf4[7];
    u8 unk89c[0x88];
    u8 unk924;
    u8 unk925[0x2A7];
    s8 unkbcc;
    u8 unkbcd[0x3];
    Battle22A030Frame unkbd0;
    Battle22A030Row unkc64[7];
    u8 unk140c[0x88];
    u8 unk1494;
    u8 unk1495[0x44];
    s8 unk14d9;
    u8 unk14da[0x53];
    s8 unk152d;
    u8 unk152e[0x2];
    Battle22A030Frame unk1530;
    float unk15c4;
    s32 unk15c8;
    s32 unk15cc;
    s32 unk15d0;
    s32 unk15d4;
    s32 unk15d8;
    s32 unk15dc;
    s32 unk15e0;
    s32 unk15e4;
    s8 unk15e8[7];
    u8 unk15ef[7];
    u8 unk15f6[8];
    s8 unk15fe;
    u8 unk15ff;
};

struct Battle22A030Object2
{
    u8 unk00[0x134C];
    Battle22A030Object* unk134c;
    u8 unk1350[0x14];
    s32 unk1364;
    u8 unk1368[0x2C];
    u16 unk1394;
    u16 unk1396;
    u8 unk1398[0xB];
    u8 unk13a3;
};

struct Battle22A030Object
{
    u8 unk00[0xCB];
    s8 unkcb;
    u8 unkcc[0x920];
    s32 unk9ec;
};

struct Battle22A030Icons
{
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0a;
    s16 unk0c;
    s16 unk0e;
};

/**
 * @brief Hide the help window.
 * @param help Help window.
 */
static inline void hide_help(Battle22A030Object* help)
{
    help->unk9ec = 0;
    help->unkcb = 0;
}

/**
 * @brief Show an icon in the help window.
 * @param help Help window.
 * @param icon Icon number.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param z Depth.
 */
static inline void show_icon(Battle22A030Object* help, s32 icon, float x, float y, float z)
{
    Battle22A030Icons icons;

    icons.unk00 = icon;
    icons.unk02 = icons.unk04 = icons.unk06 = icons.unk08 = icons.unk0a = icons.unk0c = icons.unk0e = 0;
    show_factor_tooltip((BattleFactorTooltip*)help, (Battle226F00Object8*)&icons, x, y, z);
}

/**
 * @brief Place a cursor frame.
 * @param frame Cursor frame.
 * @param x Horizontal position.
 * @param y Vertical position.
 */
static inline void place_frame(Battle22A030Frame* frame, float x, float y)
{
    frame->unk10 = x;
    frame->unk14 = y;
}

/**
 * @brief Place the arrow of a cursor frame.
 * @param frame Cursor frame.
 * @param x Horizontal position.
 * @param y Vertical position.
 */
static inline void place_arrow(Battle22A030Frame* frame, float x, float y)
{
    frame->unk54 = x;
    frame->unk58 = y;
}

/**
 * @brief Point the cursor of the command list at the selected row.
 * @param self Settings window.
 */
static inline void point_at_command(Battle22A030Object10* self)
{
    place_arrow(&self->unkbd0, 40.0f, self->unk15d0 * 27 + 0x30);
    self->unkbd0.unk5c = self->unkf4[self->unk15d0].unk114;
    self->unkbd0.unk78 = 1;
}

/**
 * @brief Point the cursor of the value list at the selected row.
 * @param self Settings window.
 */
static inline void point_at_value(Battle22A030Object10* self)
{
    place_arrow(&self->unk1530, 344.0f, 40.0f + (self->unk15c4 + self->unk15e0 * 27));
    self->unk1530.unk5c = self->unkc64[self->unk15e0].unk114;
    self->unk1530.unk78 = 1;
}

/**
 * @brief Move a list selection by the pad.
 * @param buttons Pressed buttons.
 * @param index Selected row.
 * @param count Number of rows.
 * @return New row.
 */
static inline s32 moved_row(s32 buttons, s32 index, const s32& count)
{
    s32 next = index;

    if (buttons & 0x10)
    {
        if (index > 0)
        {
            next = index - 1;
        }
    }
    else if ((buttons & 0x40) && index < count - 1)
    {
        next = index + 1;
    }

    return next;
}

/**
 * @brief Open the window, let the player turn tactical skills on and off or choose an aura or what to preserve, then
 *        close it.
 */
void BattleTacticalSkillWindow::update_state()
{
    Battle22A030Object10* self = (Battle22A030Object10*)this;

    switch (self->unk15c8)
    {
    case 1:
        load_tactical_skills((Battle224500Object5*)self->unkf0);
        fill_tactical_skills((Battle22AC90Object5*)self);
        self->unk924 = 1;
        self->unk15c8++;
        break;
    case 2:
        if (is_equal(self->unk924, 0))
        {
            set_tactical_skills_shown((Battle22AE30Object2*)self, 1);
            place_frame(&self->unkbd0, 36.0f, self->unk15d0 * 27 + 0x26);
            self->unkbd0.unk35 = 1;
            self->unkbcc = 1;
            point_at_command(self);
            self->unk15fe = self->unk15e8[3];
            hide_help(self->unkf0->unk134c);
            self->unk15c8++;
        }

        break;
    case 3:
        if (self->unkbd0.unk35 != 0)
        {
            point_at_command(self);
            self->unk15d4 = self->unk15ef[self->unk15d0];
            Battle22A030Object2* menu = self->unkf0;

            if (menu->unk13a3 != 0)
            {
                self->unk15d4 = -1;
                self->unk15c8 = 4;
                return;
            }

            s32 pressed = menu->unk1394;
            const u16* buttons = g_field_runtime->button_map->buttons;

            if (pressed & buttons[3])
            {
                s32 choice = self->unk15d4;

                if (choice < 2)
                {
                    return;
                }

                if (choice == 3 && self->unk15ff != 0)
                {
                    menu->unk1364 = 3;
                    return;
                }

                s8* setting = &self->unk15e8[choice];
                s8 value = -*setting;
                *setting = value;
                Battle22A030Row* row = &self->unkf4[self->unk15d0];
                row->unk94 = value > 0 ? 0x808080L : 0x505050L;
                row->unk3c = 1;
                self->unkf0->unk1364 = 0;
                return;
            }

            if (pressed & buttons[0])
            {
                s32 choice = self->unk15d4;

                if (choice < 2)
                {
                    menu->unk1364 = 1;
                    self->unk15c8 = 4;
                    return;
                }

                if (choice == 4 || choice == 5)
                {
                    menu->unk1364 = 1;
                    self->unk15c8 = 6;
                    return;
                }
            }
            else if (pressed & buttons[1])
            {
                menu->unk1364 = 2;
                self->unk15d4 = -1;
                self->unk15c8 = 4;
                return;
            }

            s32 index = self->unk15d0;
            s32 next = moved_row(menu->unk1396, self->unk15d0, self->unk15cc);

            if (next != index)
            {
                self->unk15d0 = next;
                func_00466E40(&self->unkbd0, 36.0f, next * 27 + 0x26, 0.05f);
                self->unkf0->unk1364 = 0;
                hide_help(self->unkf0->unk134c);
            }
            else
            {
                show_icon(menu->unk134c, self->unk15d4 + 0x528, 40.0f, next * 27 + 0x35, 18.0f);
            }
        }

        break;
    case 4:
        if (self->unk15fe != self->unk15e8[3])
        {
            self->unk15ff = 1;
        }

        hide_help(self->unkf0->unk134c);
        set_tactical_skills_shown((Battle22AE30Object2*)self, 0);
        store_tactical_skills((Battle224340Object5*)self->unkf0);
        self->unk924 = 5;
        self->unk15c8++;
        break;
    case 5:
        if (is_equal(self->unk924, 0))
        {
            self->unk15c8 = 0;
            self->unkcb = 0;
        }

        break;
    case 6:
        hide_help(self->unkf0->unk134c);
        fill_skill_options((Battle22A9D0Object5*)self);
        self->unkbd0.unk30 = 64.0f;
        self->unkbcc = 1;
        self->unk152d = 1;
        place_frame(&self->unk1530, self->unkbd0.unk10, self->unkbd0.unk14);
        self->unk1530.unk35 = 1;
        func_00466E40(&self->unk1530, 340.0f, 30.0f + (self->unk15c4 + self->unk15e0 * 27), 0.16f);
        self->unk1494 = 1;
        self->unk15c8++;
        break;
    case 7:
        if (is_equal(self->unk1494, 0) && self->unk1530.unk35 != 0)
        {
            Battle22A030Row* row = self->unkc64;

            for (s32 i = 0; i < self->unk15d8; i++, row++)
            {
                row->unk3d = 1;
            }

            self->unk14d9 = 1;
            self->unk1530.unk79 = 1;
            point_at_value(self);
            self->unk15c8++;
        }

        break;
    case 8:
        if (self->unk1530.unk35 != 0)
        {
            point_at_value(self);
            self->unk15e4 = self->unk15f6[self->unk15e0];
            Battle22A030Object2* menu = self->unkf0;

            if (menu->unk13a3 != 0)
            {
                self->unk15e4 = -1;
                self->unk15c8++;
                return;
            }

            s32 pressed = menu->unk1394;
            const u16* buttons = g_field_runtime->button_map->buttons;

            if (pressed & buttons[0])
            {
                menu->unk1364 = 1;
                s8 value = self->unk15e4 + 1;
                s8* setting = &self->unk15e8[self->unk15d4];

                if (*setting < 0)
                {
                    value = -value;
                }

                *setting = value;
                self->unk15c8++;
                return;
            }

            if (pressed & buttons[1])
            {
                menu->unk1364 = 2;
                self->unk15e4 = -1;
                self->unk15c8++;
                return;
            }

            s32 index = self->unk15e0;
            s32 next = moved_row(menu->unk1396, index, self->unk15d8);

            if (next != index)
            {
                self->unk15e0 = next;
                func_00466E40(&self->unk1530, 340.0f, 30.0f + (self->unk15c4 + self->unk15e0 * 27), 0.05f);
                self->unkf0->unk1364 = 0;
                hide_help(self->unkf0->unk134c);
            }
            else
            {
                show_icon(menu->unk134c, self->unk15e4 + self->unk15dc, 344.0f, 45.0f + (self->unk15c4 + next * 27), 18.0f);
            }
        }

        break;
    case 9:
    {
        hide_help(self->unkf0->unk134c);
        Battle22A030Row* row = self->unkc64;

        for (s32 i = 0; i < self->unk15d8; i++, row++)
        {
            row->unk3d = 0;
        }

        self->unk14d9 = 0;
        self->unk1530.unk79 = 0;
        func_00466E40(&self->unk1530, self->unkbd0.unk10, self->unkbd0.unk14, 0.16f);
        self->unk1494 = 5;
        self->unk15c8++;
        break;
    }
    case 10:
        if (is_equal(self->unk1494, 0) && self->unk1530.unk35 != 0)
        {
            self->unk152d = 0;
            self->unkbd0.unk30 = 128.0f;
            self->unkbcc = 1;
            self->unk15c8 = 3;
        }

        break;
    }
}

struct Battle22A9D0Object5
{
    u8 unk00[0xF0];
    BattleMenuWindows* unkf0;
    u8 unkf4[0xB70];
    u8 unkc64[1988];
    float unk1428;
    float unk142c;
    float unk1430;
    u8 unk1434[0x84];
    float unk14b8;
    float unk14bc;
    u8 unk14c0[0x104];
    float unk15c4;
    u8 unk15c8[0x8];
    s32 unk15d0;
    s32 unk15d4;
    s32 unk15d8;
    s32 unk15dc;
    s32 unk15e0;
    u8 unk15e4[0x4];
    s8 unk15e8[14];
    u8 unk15f6[7];
    u8 unk15fd;
};

struct Battle22A9D0Object
{
    u8 unk00[0x18];
    float unk18;
    float unk1c;
    u8 unk20[0xF4];
    float unk114;
};

struct Battle22A9D0Object2
{
    s8 unk00;
};

struct Battle22A9D0Object7
{
    u8 unk00[0x18];
    float unk18;
    float unk1c;
    u8 unk20[0xF4];
    float unk114;
};

struct Battle22A9D0Object3
{
    Battle22A9D0Object7 unk00[1];
};

/**
 * @brief Fill the right side of the tactical skill window: the learned auras, or whether to preserve HP or MP.
 * @param self Tactical skill window.
 */
void fill_skill_options(Battle22A9D0Object5* self)
{
    float aura_width;
    float option_width;
    float aura_y;
    float option_y;
    s32 aura_text_slot;
    s32 current;
    s32 aura_count;
    s32 option_count;
    s32 text_slot;
    Battle22A9D0Object* aura_row;
    Battle22A9D0Object2* aura_number;
    Battle22A9D0Object3* option_row;
    Battle22A9D0Object2* option_number;
    u8 learned_auras;
    s32 aura;
    s32 i;
    float top = self->unk15d0 * 0x1B + 0x18;
    self->unk15c4 = top;
    self->unk1428 = top;
    s32 skill = self->unk15d4;
    current = self->unk15e8[skill];

    if (current < 0)
    {
        current = -current;
    }

    if (skill == 4)
    {
        learned_auras = self->unk15fd;
        aura_count = 0;
        aura_width = 0.0f;
        aura_row = (Battle22A9D0Object*)self->unkc64;
        aura_number = (Battle22A9D0Object2*)self->unk15f6;
        aura = 0;
        aura_text_slot = self->unkf0->text_slot;
        aura_y = 16.0f + self->unk15c4;

        do
        {
            if (learned_auras & 1)
            {
                lib_text_set_resource((LibTextWidget*)aura_row, aura_text_slot, aura + 0x52F, 0);
                aura_row->unk18 = 344.0f;
                aura_row->unk1c = aura_y;
                float aura_text_width = *(float*)((u8*)lib_text_measure_bounds((LibTextWidget*)aura_row) + 8);
                aura_row->unk114 = aura_text_width;

                if (!(aura_text_width <= aura_width))
                {
                    aura_width = aura_text_width;
                }

                if (aura == current - 1)
                {
                    self->unk15e0 = aura_count;
                    self->unk14bc = aura_text_width;
                    self->unk14b8 = aura_y;
                }

                aura_number->unk00 = aura;
                aura_row++;
                aura_number++;
                aura_y += 27.0f;
                aura_count++;
            }

            aura++;
            learned_auras >>= 1;
        } while (aura < 7);

        self->unk142c = 20.0f + (32.0f + aura_width);
        self->unk1430 = aura_count * 0x1B + 0x20;
        self->unk15d8 = aura_count;
        self->unk15dc = 0x536;
        return;
    }

    option_count = 0;
    option_row = (Battle22A9D0Object3*)self->unkc64;
    option_number = (Battle22A9D0Object2*)self->unk15f6;
    option_width = 0.0f;
    text_slot = self->unkf0->text_slot;
    option_y = 16.0f + self->unk15c4;

    for (i = 0; i < 2; i++)
    {
        lib_text_set_resource((LibTextWidget*)option_row->unk00, text_slot, i + 0x53D, 0);
        option_row->unk00[0].unk18 = 344.0f;
        option_row->unk00[0].unk1c = option_y;
        float option_text_width = *(float*)((u8*)lib_text_measure_bounds((LibTextWidget*)option_row->unk00) + 8);
        option_row->unk00[0].unk114 = option_text_width;

        if (!(option_text_width <= option_width))
        {
            option_width = option_text_width;
        }

        if (i == current - 1)
        {
            self->unk15e0 = option_count;
            self->unk14bc = option_text_width;
            self->unk14b8 = option_y;
        }

        option_number->unk00 = i;
        option_row++;
        option_y += 27.0f;
        option_number++;
        option_count++;
    }

    self->unk142c = 20.0f + (32.0f + option_width);
    self->unk1430 = 86.0f;
    self->unk15d8 = 2;
    self->unk15dc = 0x53F;
}

struct Battle22AC90Object
{
    u8 unk00[0x18];
    float unk18;
    float unk1c;
    u8 unk20[0x74];
    s32 unk94;
    u8 unk98[0x7C];
    float unk114;
};

struct Battle22AC90Object4
{
    u8 unk00[0x1c];
    float unk1c;
    u8 unk20[0x1C];
    s8 unk3c;
    u8 unk3d[0x2];
    s8 unk3f;
    u8 unk40[0x8C];
};

struct Battle22AC90Object5
{
    u8 unk00[0xF0];
    BattleMenuWindows* unkf0;
    Battle22AC90Object unkf4[7];
    u8 unk89c[0x24];
    float unk8c0;
    u8 unk8c4[0x84];
    float unk948;
    u8 unk94c[0x1C];
    s8 unk968;
    u8 unk969[0x8F];
    Battle22AC90Object4 unk9f8[2];
    u8 unkb90[0xA3C];
    s32 unk15cc;
    u8 unk15d0[0x18];
    s8 unk15e8[7];
    s8 unk15ef[1];
};

/**
 * @brief Fill the left side of the tactical skill window with the skills the member has. Skills that are off are
 *        gray.
 * @param self Tactical skill window.
 */
void fill_tactical_skills(Battle22AC90Object5* self)
{
    s32 count = 0;
    Battle22AC90Object* text = self->unkf4;
    s8* shown = self->unk15ef;
    s32 i;
    s32 y;
    self->unk9f8[0].unk3f = 0;
    self->unk9f8[1].unk3f = 0;
    s8* state = self->unk15e8;
    i = 0;
    y = 0x18;
    s32 resource = self->unkf0->text_slot;

    for (; i < 7; i++)
    {
        s32 setting = *state++;

        if (setting != 0)
        {
            lib_text_set_resource((LibTextWidget*)text, resource, i + 0x521, 0);
            text->unk18 = 40.0f;
            text->unk1c = y;
            text->unk94 = setting > 0 ? 0x808080L : 0x505050L;
            text->unk114 = *(float*)((u8*)lib_text_measure_bounds((LibTextWidget*)text) + 8);

            if (i == 4 || i == 5)
            {
                Battle22AC90Object4* arrow = &self->unk9f8[i - 4];
                arrow->unk1c = y;
                arrow->unk3c = 1;
                arrow->unk3f = 1;
            }

            *shown = i;
            text++;
            shown++;
            y += 0x1B;
            count++;
        }
    }

    self->unk15cc = count;
    float scale = count * 0x1B + 0x20;
    self->unk8c0 = scale;
    self->unk948 = -4.0f + scale;
    self->unk968 = 1;
}

struct Battle22AE30Object2
{
    u8 unk00[0xF4];
    u8 unkf4[2165];
    s8 unk969;
    u8 unk96a[0xCB];
    s8 unka35;
    u8 unka36[0xCB];
    s8 unkb01;
    u8 unkb02[0xCB];
    s8 unkbcd;
    u8 unkbce[0x7B];
    s8 unkc49;
    u8 unkc4a[0x982];
    s32 unk15cc;
};

struct Battle22AE30Object
{
    u8 unk00[0x3D];
    s8 unk3d;
    u8 unk3e[0xDA];
};

/**
 * @brief Show or hide the left side of the tactical skill window.
 * @param self Tactical skill window.
 * @param is_shown One to show it.
 */
void set_tactical_skills_shown(Battle22AE30Object2* self, s8 is_shown)
{
    Battle22AE30Object* row = (Battle22AE30Object*)self->unkf4;
    s32 index = 0;

    if (0 < self->unk15cc)
    {
        do
        {
            row->unk3d = is_shown;
            index++;
            row++;
        } while (index < self->unk15cc);
    }

    self->unka35 = is_shown;
    self->unkb01 = is_shown;
    self->unk969 = is_shown;
    self->unkbcd = is_shown;
    self->unkc49 = is_shown;
}

struct Battle22AE80Object4
{
    u8 unk00[0x8C];
    s16 unk8c;
    u8 unk8e[0x3D];
    s8 unkcb;
    u8 unkcc[0x24];
    s32 unkf0;
    u8 unkf4[1960];
    u8 unk89c[140];
    s8 unk928;
    u8 unk929[0x3];
    u8 unk92c[61];
    s8 unk969;
    u8 unk96a[0x8E];
    u8 unk9f8[408];
    u8 unkb90[61];
    s8 unkbcd;
    u8 unkbce[0x3E];
    u8 unkc0c[61];
    s8 unkc49;
    u8 unkc4a[0x1A];
    u8 unkc64[1960];
    u8 unk140c[140];
    s8 unk1498;
    u8 unk1499[0x3];
    u8 unk149c[61];
    s8 unk14d9;
    u8 unk14da[0x16];
    u8 unk14f0[61];
    s8 unk152d;
    u8 unk152e[0x3E];
    u8 unk156c[61];
    s8 unk15a9;
};

struct Battle22AE80Object
{
    u8 unk00[0x3D];
    s8 unk3d;
    u8 unk3e[0xDA];
};

struct Battle22AE80Object2
{
    u8 unk00[0x3D];
    s8 unk3d;
    u8 unk3e[0x8E];
};

struct Battle22AE80Object3
{
    u8 unk00[0x3D];
    s8 unk3d;
    u8 unk3e[0xDA];
};

/**
 * @brief Set the tactical skill window up with the skills on the left and the options on the right, all hidden.
 * @param self Tactical skill window.
 * @param windows Menu windows that own it.
 * @return One on success, else zero.
 */
s32 init_tactical_window(Battle22AE80Object4* self, void* windows)
{
    bool is_skill_frame_ready;
    bool is_option_frame_ready;
    self->unkf0 = (s32)windows;
    lib_container_init((LibContainer*)self, 5, 0, 0, 0.0f, 0.0f, 0.0f);
    self->unk8c = 0x7FF3;

    if (lib_panel_init_rectangle((LibPanel*)self->unk89c, 0, 8.0f, 8.0f, 312.0f, 0.0f, 88.0f) == 0)
    {
        is_skill_frame_ready = 0;
    }
    else
    {
        self->unk928 = 0;
        is_skill_frame_ready = 1;
    }

    if (!is_skill_frame_ready)
    {
        return 0;
    }

    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unk89c);

    if (lib_image_widget_init((LibImageWidget*)self->unk92c, 9, 0, 0, 0, 0, 155.0f, 0.0f) == 0)
    {
        return 0;
    }

    self->unk969 = 0;
    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unk92c);
    Battle22AE80Object* skill_row = (Battle22AE80Object*)self->unkf4;
    s32 skill_index = 0;

    do
    {
        if (lib_text_init_resource_rectangle((LibTextWidget*)skill_row, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f) == 0)
        {
            return 0;
        }

        skill_row->unk3d = 0;
        lib_container_attach_widget((LibContainer*)self, (LibWidget*)skill_row);
        skill_index++;
        skill_row++;
    } while (skill_index < 7);

    Battle22AE80Object2* arrow = (Battle22AE80Object2*)self->unk9f8;
    s32 arrow_index = 0;

    do
    {
        if (lib_image_widget_init((LibImageWidget*)arrow, 0x4C, 0, 0, 0, 0, 296.0f, 0.0f) == 0)
        {
            return 0;
        }

        arrow->unk3d = 0;
        lib_container_attach_widget((LibContainer*)self, (LibWidget*)arrow);
        arrow_index++;
        arrow++;
    } while (arrow_index < 2);

    if (lib_moving_widget_init_position((LibMovingWidget*)self->unkb90, 0.0f, 0.0f) == 0)
    {
        return 0;
    }

    self->unkbcd = 0;
    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unkb90);

    if (lib_marker_init_rectangle((LibMarker*)self->unkc0c, 0.0f, 0.0f, 0.0f, 2.25f) == 0)
    {
        return 0;
    }

    self->unkc49 = 0;
    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unkc0c);

    if (lib_panel_init_rectangle((LibPanel*)self->unk140c, 0, 312.0f, 0.0f, 0.0f, 0.0f, 88.0f) == 0)
    {
        is_option_frame_ready = 0;
    }
    else
    {
        self->unk1498 = 0;
        is_option_frame_ready = 1;
    }

    if (!is_option_frame_ready)
    {
        return 0;
    }

    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unk140c);

    if (lib_selection_box_init((LibSelectionBox*)self->unk149c, 344.0f, 0.0f, 0.0f, 27.0f) == 0)
    {
        return 0;
    }

    self->unk14d9 = 0;
    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unk149c);
    Battle22AE80Object3* option_row = (Battle22AE80Object3*)self->unkc64;
    s32 option_index = 0;

    do
    {
        if (lib_text_init_resource_rectangle((LibTextWidget*)option_row, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f) == 0)
        {
            return 0;
        }

        option_row->unk3d = 0;
        lib_container_attach_widget((LibContainer*)self, (LibWidget*)option_row);
        option_index++;
        option_row++;
    } while (option_index < 7);

    if (lib_moving_widget_init_position((LibMovingWidget*)self->unk14f0, 0.0f, 0.0f) == 0)
    {
        return 0;
    }

    self->unk152d = 0;
    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unk14f0);

    if (lib_marker_init_rectangle((LibMarker*)self->unk156c, 0.0f, 0.0f, 0.0f, 2.25f) == 0)
    {
        return 0;
    }

    self->unk15a9 = 0;
    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unk156c);
    self->unkcb = 0;
    return 1;
}
