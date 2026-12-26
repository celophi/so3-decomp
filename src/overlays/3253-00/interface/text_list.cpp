#include "overlays/3253-00/interface/text_list.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/interface/battle_camp.h"
#include "overlays/3253-00/interface/factor_tooltip.h"
#include "overlays/3253-00/interface/item_list.h"

struct Battle229380Object10
{
    u8 unk00[0x220];
    u16 unk218;
    u8 unk21a[0x1];
    u8 unk21b;
};

class Battle229380Object7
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

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_addedCC_4();

    virtual void func_addedCC_0();

    virtual void func_slotCC(s32 value0);

    u8 unk14[0xC];
    u8 unk20[171];
    s8 unkcb;
    u8 unkcc[0x24];
    u8 unkf0[0x8C];
    u8 unk17c;
    u8 unk17d[0x113];
    u8 unk290[0x41];
    u8 unk2d1;
    u8 unk2d2[0x2];
    u8 unk2d4[53];
    u8 unk309;
    u8 unk30a[0x5E];
    u8 unk368[0x64];
    float unk3cc;
    float unk3d0;
    u8 unk3d4[0x4];
    float unk3d8;
    float unk3dc;
    u8 unk3e0[0x30];
    u32 unk410;
    s32 unk414;
    s32 unk418;
    s8 unk41c;
    u8 unk41d[0x1];
    s8 unk41e;
    u8 unk41f[0x5];
    u8 unk424;
    u8 unk425[0xB];
    Battle226F00Object6* unk430;
    float unk434;
    float unk438;
    u8 unk43c;
    u8 unk43d;
    u8 unk43e[0x2];
    Battle229380Object6* unk440;
    Battle229380Object10 unk444[1];
    u8 unk668[0xF70];
    float unk15d8;
    float unk15dc;
    u8 unk15e0[0x1C];
    s8 unk15fc;
    u8 unk15fd[0x7F];
    s32 unk167c;
    s32 unk1680;
    u8 unk1684[0x1];
    s8 unk1685;
    u8 unk1686[0x19A];
    s32 unk1820;
    s32 unk1824;
    s32 unk1828;
    u8 unk182c;
    u8 unk182d[0x1];
    u8 unk182e;
    u8 unk182f[0x9];
};

struct Battle229380Object6
{
    u8 unk00[0x134C];
    Battle229380Object* unk134c;
    Battle229380Object11* unk1350;
    void* unk1354;
    s32 unk1358;
    u8 unk135c[0x8];
    s32 unk1364;
};

struct Battle229380Object
{
    u8 unk00[0xCB];
    s8 unkcb;
    u8 unkcc[0x944];
    s32 unk9ec;
};

struct Battle229380Object8
{
    float unk00;
    float unk04;
    u8 unk08[0x4];
};

class Battle229380Object5
{
public:
    u8 unk00[0x338];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual s32 func_slot14();
};

struct Battle229380Object11
{
    s16 unk00;
};

struct Battle229380Object9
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
static inline void hide_help(Battle229380Object* help)
{
    help->unk9ec = 0;
    help->unkcb = 0;
}

/**
 * @brief Look up the item of a list entry.
 * @param menu Menu state.
 * @param index Entry index.
 * @param item Receives the item number, may be null.
 * @return Whether there is an item.
 */
static inline s32 find_entry(const Battle229380Object6* menu, s32 index, s32* item)
{
    s32 kind;
    s32 value2;
    s32 value3;
    s32 value4;
    s32 found = func_004093B0(menu->unk1354, menu->unk1350->unk00, index, &kind, &value3, &value2, &value4, 0);

    if (kind == 0x11)
    {
        return 0;
    }

    if (item != 0)
    {
        *item = kind;
    }

    return found;
}

/**
 * @brief Return the icon of a list entry.
 * @param menu Menu state.
 * @param index Entry index.
 * @return Icon number, 0 for none.
 */
static inline s32 entry_icon(const Battle229380Object6* menu, s32 index)
{
    s32 icon = 0;

    if (menu->unk1358 == 1)
    {
        s32 item;

        if (find_entry(menu, index, &item) != 0)
        {
            icon = item + 500;
        }
    }

    return icon;
}

/**
 * @brief Show an icon in the help window.
 * @param help Help window.
 * @param icon Icon number.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param z Depth.
 */
static inline void show_icon(Battle229380Object* help, s32 icon, float x, float y, float z)
{
    Battle229380Object9 icons;

    icons.unk00 = icon;
    icons.unk02 = icons.unk04 = icons.unk06 = icons.unk08 = icons.unk0a = icons.unk0c = icons.unk0e = 0;
    show_factor_tooltip((BattleFactorTooltip*)help, (Battle226F00Object8*)&icons, x, y, z);
}

/** @brief Open the list, let the player choose a row while the tooltip explains a spell, then close it. */
void BattleTextList::update_state()
{
    Battle229380Object7* self = (Battle229380Object7*)this;
    Battle229380Object8 cursor_point;
    s32 hint;

    if (self->unk424 != 0)
    {
        self->func_slotCC((s32)self->unk410);
        self->unk424 = 0;
    }

    if (self->unk182c == 0)
    {
        return;
    }

    switch (self->unk182c)
    {
    case 1:
        get_list_position((Battle2249E0Object4*)self->unk440, (Battle2249E0Object5*)&self->unk1820);
        hide_help(self->unk440->unk134c);
        self->unk17c = 1;
        Battle226F00Object6* parent = self->unk430;
        s32 first_cell = self->unk1828;

        if (parent != 0)
        {
            set_list_cursor_alpha(parent, 64.0f);

            if (self->unk43c != 0)
            {
                clear_point((Battle2273A0Object*)&cursor_point);
                get_list_cursor_position(self->unk430, (Battle226F00Object7*)&cursor_point);
                Battle226F00Object* origin = (Battle226F00Object*)get_transform_translation(self->unk20);
                float offset_x = cursor_point.unk00 - origin->unk00;
                self->unk434 = offset_x;
                float offset_y = cursor_point.unk04 - origin->unk04;
                self->unk438 = offset_y;
                snap_list_cursor((Battle227340Object*)self->unk290, offset_x, offset_y);
                s8 columns = self->unk41c;
                func_004623E0(self->unk2d4, self->unk3d8 + self->unk3cc * (first_cell % columns), self->unk3dc + self->unk3d0 * (first_cell / columns), 0.16f);
                func_0022E000(self->unk290, 1);
            }
        }

        self->unk182c++;
        break;
    case 2:
        if (is_equal(self->unk17c, 0))
        {
            set_text_list_shown((Battle229BB0Object*)self, 1);
            self->unk2d1 = 1;

            if (self->unk309 != 0)
            {
                func_00419550(self->unkf0, self->unk1824, self->unk1828, self->unk1820);

                switch (self->unk440->unk1358)
                {
                case 1:
                    hint = 48;
                    break;
                case 4:
                    hint = 49;
                    break;
                case 3:
                    hint = 52;
                    break;
                case 5:
                    hint = 50;
                    break;
                }

                self->unk167c = hint;
                self->unk1680 = 0;
                self->unk1685 = 1;
                self->unk15fc = 1;
                self->unk15d8 = 0x260 - *(u16*)((u8*)func_004650B0(g_field_runtime, hint) + 0x1C);
                self->unk15dc = 109.0f;
                self->unk15fc = 1;
                self->unk182c = self->unk182e != 0 ? 0 : 3;
            }
        }

        break;
    case 3:
        if (func_00419230(self->unkf0) != 0)
        {
            const Battle229380Object10* entry = &self->unk444[self->unk41e];
            func_00420B60(self->unk368, entry->unk21b != 0 ? 0x808080L : 0x505050L);
            s32 result = func_004190C0(self->unkf0);

            if (result > 0)
            {
                const Battle229380Object10* picked = &self->unk444[self->unk41e];

                if (picked->unk21b != 0)
                {
                    self->unk440->unk1364 = 1;
                    self->unk182c = 0;
                    return;
                }

                self->unk418 = -1;

                if (picked->unk218 != 0)
                {
                    self->unk440->unk1364 = 3;
                }
            }
            else if (result < 0)
            {
                self->unk440->unk1364 = 2;
                self->unk182c = 0;
                return;
            }

            if (((Battle229380Object5*)self->unkf0)->func_slot14() == 0)
            {
                s32 icon = entry_icon(self->unk440, self->unk414 - 1);
                show_icon(self->unk440->unk134c, icon, self->unk41e % 2 * 287 + 0x24, self->unk41e / 2 * 27 + 0x35, 18.0f);
            }
            else
            {
                hide_help(self->unk440->unk134c);
            }
        }

        func_004193C0(self->unkf0);
        break;
    case 4:
        set_text_list_shown((Battle229BB0Object*)self, 0);
        remember_list_position((Battle224920Object6*)self->unk440, self->unk418, self->unk410, (u16)self->unk41e);
        hide_help(self->unk440->unk134c);
        self->unk17c = 5;

        if (self->unk430 != 0 && self->unk43d != 0)
        {
            func_004623E0(self->unk2d4, self->unk434, self->unk438, 0.16f);
        }
        else
        {
            self->unk2d1 = 0;
        }

        self->unk182c++;
        break;
    case 5:
        if (is_equal(self->unk17c, 0))
        {
            bool done = false;

            if (self->unk309 != 0)
            {
                if (self->unk430 != 0)
                {
                    self->unk2d1 = 0;
                    Battle226F00Object6* reopened_parent = self->unk430;
                    reopened_parent->unk2f0 = 128.0f;
                    reopened_parent->unk2bc = 1;
                }

                done = true;
            }

            if (done)
            {
                self->unk182c = 0;
                self->unkcb = 0;
            }
        }

        break;
    }
}

/**
 * @brief Get the width of the text under the cursor.
 * @return Width.
 */
float BattleTextList::get_selected_width()
{
    BattleTextNumber* entry = &rows[cursor_cell];
    return entry->width;
}

struct Battle229990Object2
{
    u8 unk00[0x444];
    u8 unk444[0x113C];
    float unk1580;
    float unk1584;
    float unk1588;
    u8 unk158c[0x18];
    s8 unk15a4;
    s8 unk15a5;
};

struct Battle229990Object
{
    u8 unk00[0x1C];
    float unk1c;
    float unk20;
    u8 unk24[0x1C];
    s8 unk40;
    u8 unk41[0xF3];
    float unk134;
    float unk138;
    u8 unk13c[0x1C];
    s8 unk158;
    u8 unk159[0xC3];
    float unk21c;
    u8 unk220[0x2];
    u8 unk222;
};

/**
 * @brief Place the texts and numbers in two columns, and put the box around the current one.
 * @param offset Scroll offset of the first row.
 */
void BattleTextList::arrange_rows(float offset)
{
    Battle229990Object2* self = (Battle229990Object2*)this;
    self->unk15a5 = 0;
    Battle229990Object* cell = (Battle229990Object*)self->unk444;
    s32 row = 0;
    float y = 24.0f + offset;

    do
    {
        s32 column = 0;
        float text_x = 36.0f;
        float number_x = 24.0f;

        do
        {
            cell->unk1c = text_x;
            cell->unk20 = y;
            cell->unk40 = 1;
            cell->unk134 = number_x;
            cell->unk138 = y;
            cell->unk158 = 1;

            if (cell->unk222 != 0)
            {
                self->unk15a5 = 1;
                self->unk1580 = text_x;
                self->unk1584 = y;
                self->unk15a4 = 1;
                self->unk1588 = cell->unk21c;
                self->unk15a4 = 1;
            }

            column++;
            text_x += 287.0f;
            cell++;
            number_x += 287.0f;
        } while (column < 2);

        row++;
        y += 27.0f;
    } while (row < 4);
}

struct Battle229A50Object
{
    u8 unk00[0x41];
    s8 unk41;
    u8 unk42[0x42];
    float unk84;
    u8 unk88[0x10];
    s32 unk98;
    u8 unk9c[0x58];
    float unkf4;
    u8 unkf8[0x60];
    s8 unk158;
    s8 unk159;
    u8 unk15a[0x56];
    s32 unk1b0;
    u8 unk1b4[0x64];
    s32 unk218;
    float unk21c;
    s16 unk220;
    u8 unk222;
    u8 unk223;
};

struct Battle229A50Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c;
    u8 unk0d;
    u8 unk0e[0x2];
};

/**
 * @brief Fill the rows with texts and numbers from a row on. Long texts are squeezed to fit.
 * @param index First row shown.
 */
void BattleTextList::refresh_rows(s32 index)
{
    BattleTextList* self = (BattleTextList*)this;
    Battle229A50Object3 row_data;
    s32 text_slot = self->windows->text_slot;
    Battle229A50Object* row = (Battle229A50Object*)self->rows;
    s32 entry = index * 2;
    s32 row_index = 0;

    do
    {
        get_list_row((Battle224630Object4*)self->windows, (Battle224630Object5*)&row_data, entry);
        row->unk220 = row_data.unk00;
        row->unk222 = row_data.unk0c;
        row->unk223 = row_data.unk0d;
        row->unk41 = 0;
        row->unk159 = 0;
        row->unk21c = 0.0f;

        if (row_data.unk00 > 0)
        {
            row->unk41 = 1;
            row->unk98 = row_data.unk08;
            row->unk84 = 1.0f;
            ((LibTextWidget*)row)->func_004C67C0(text_slot, row_data.unk00);
            float width = row->unkf4;
            float max_width = 245.0f;

            if (!(width <= max_width))
            {
                float shrink = max_width / width;
                width *= shrink;
                row->unk84 = shrink;
            }

            row->unk21c = width;

            if (row_data.unk04 >= 0)
            {
                row->unk159 = 1;
                row->unk1b0 = row_data.unk08;
                row->unk218 = row_data.unk04;
                row->unk158 = 1;
            }
        }

        row_index++;
        row++;
        entry++;
    } while (row_index < 8);
}

struct Battle229BB0Object
{
    u8 unk00[0x1C5];
    s8 unk1bd;
    u8 unk1be[0x57];
    s8 unk211;
    u8 unk212[0x57];
    s8 unk265;
    u8 unk266[0x133];
    s8 unk38d;
    u8 unk38e[0xDB];
    s8 unk461;
    u8 unk462[0x117];
    s8 unk575;
    u8 unk576[0x10B];
    s8 unk67d;
    u8 unk67e[0x117];
    s8 unk791;
    u8 unk792[0x10B];
    s8 unk899;
    u8 unk89a[0x117];
    s8 unk9ad;
    u8 unk9ae[0x10B];
    s8 unkab5;
    u8 unkab6[0x117];
    s8 unkbc9;
    u8 unkbca[0x10B];
    s8 unkcd1;
    u8 unkcd2[0x117];
    s8 unkde5;
    u8 unkde6[0x10B];
    s8 unkeed;
    u8 unkeee[0x117];
    s8 unk1001;
    u8 unk1002[0x10B];
    s8 unk1109;
    u8 unk110a[0x117];
    s8 unk121d;
    u8 unk121e[0x10B];
    s8 unk1325;
    u8 unk1326[0x117];
    s8 unk1439;
    u8 unk143a[0x10B];
    s8 unk1541;
    u8 unk1542[0x57];
    s8 unk1595;
    u8 unk1596[0xCB];
    s8 unk1661;
    u8 unk1662[0xCB];
    s8 unk172d;
    u8 unk172e[0x97];
    u8 unk17cd;
};

/**
 * @brief Show or hide the widgets of the text list. The images above the numbers only appear for symbology.
 * @param self Text list.
 * @param is_shown One to show them.
 */
void set_text_list_shown(Battle229BB0Object* self, s32 is_shown)
{
    self->unk461 = is_shown;
    self->unk575 = is_shown;
    self->unk67d = is_shown;
    self->unk791 = is_shown;
    self->unk899 = is_shown;
    self->unk9ad = is_shown;
    self->unkab5 = is_shown;
    self->unkbc9 = is_shown;
    self->unkcd1 = is_shown;
    self->unkde5 = is_shown;
    self->unkeed = is_shown;
    self->unk1001 = is_shown;
    self->unk1109 = is_shown;
    self->unk121d = is_shown;
    self->unk1325 = is_shown;
    self->unk1439 = is_shown;
    self->unk1bd = is_shown;
    self->unk211 = is_shown;
    self->unk1541 = is_shown;
    self->unk38d = is_shown;
    self->unk265 = is_shown;
    self->unk1595 = is_shown;

    if (is_shown == 0 || self->unk17cd != 0)
    {
        self->unk1661 = is_shown;
        self->unk172d = is_shown;
    }
}

struct Battle229C30Object2
{
    u8 unk00[0x8E];
    s16 unk8c;
    u8 unk8e[0x3B];
    s8 unkcb;
    u8 unkcc[0x24];
    u8 unkf0[0x90];
    s8 unk17c;
    u8 unk17d[0x3];
    u8 unk180[0x58];
    u8 unk1d4[0x58];
    u8 unk228[0x5C];
    u8 unk280[0x41];
    s8 unk2bd;
    u8 unk2be[0x96];
    u8 unk350[0xD8];
    s32 unk420;
    u8 unk424[0x1120];
    u8 unk1504[0x58];
    u8 unk1558[204];
    u8 unk1624[204];
    u8 unk16f0[0xD8];
    s8 unk17cc;
    s8 unk17cd;
};

struct Battle229C30Object
{
    u8 unk00[0x118];
    u8 unk114[1];
};

/**
 * @brief Set the text list up with eight texts and numbers in two columns, all hidden.
 * @param self Text list.
 * @param windows Menu windows that own the list.
 * @return One on success, else zero.
 */
s32 init_text_list(Battle229C30Object2* self, void* windows)
{
    bool is_frame_ready;
    self->unk420 = (s32)windows;
    lib_container_init((LibContainer*)self, 5, 0.0f, 0.0f, 0, 0.0f, 0);
    self->unk8c = 0x7FF1;

    if (func_00495E90(self->unkf0, 0, 8.0f, 8.0f, 624.0f, 113.0f, 88.0f) == 0)
    {
        is_frame_ready = 0;
    }
    else
    {
        self->unk17c = 0;
        is_frame_ready = 1;
    }

    if (!is_frame_ready)
    {
        return 0;
    }

    func_00496760(self, self->unkf0);

    if (func_0043AFF0(self->unk180, 24.0f, 24.0f, 574.0f, 81.0f) == 0)
    {
        return 0;
    }

    func_00496760(self, self->unk180);

    if (func_00439F40(self->unk1504, 0.0f, 0.0f, 0.0f, 27.0f) == 0)
    {
        return 0;
    }

    func_00496760(self, self->unk1504);
    Battle229C30Object* row = (Battle229C30Object*)self->unk424;
    s32 index = 0;

    do
    {
        if (func_004C6910(row, 0x10) == 0)
        {
            return 0;
        }

        func_00496760(self, row);

        if (func_00478420(row->unk114, 0, 0, 0, 0.0f, 0.0f, 285.0f, 27.0f) == 0)
        {
            return 0;
        }

        func_00496760(self, row->unk114);
        index++;
        row = (Battle229C30Object*)((u8*)row + 0x224);
    } while (index < 8);

    if (func_0043AF90(self->unk1d4, 1) == 0)
    {
        return 0;
    }

    func_00496760(self, self->unk1d4);

    if (func_00420FC0(self->unk350, 36.0f, 48.0f, 0.0f, 2.25f) == 0)
    {
        return 0;
    }

    func_00496760(self, self->unk350);

    if (func_0043EF00(self->unk228, 606.0f, 24.0f, 81.0f, 100.0f, 0.0f) == 0)
    {
        return 0;
    }

    func_00496760(self, self->unk228);

    if (func_00462DA0(self->unk1558, 0, 0, 0, 0, 0, 0.0f, 0.0f) == 0)
    {
        return 0;
    }

    func_00496760(self, self->unk1558);

    if (func_00462DA0(self->unk1624, 0x35, 0, 0, 0, 0, 287.0f, 10.0f) == 0)
    {
        return 0;
    }

    func_00496760(self, self->unk1624);

    if (func_00462DA0(self->unk16f0, 0x35, 0, 0, 0, 0, 574.0f, 10.0f) == 0)
    {
        return 0;
    }

    func_00496760(self, self->unk16f0);

    if (func_004628F0(self->unk280, 32.0f, 38.0f) == 0)
    {
        return 0;
    }

    func_00496760(self, self->unk280);
    self->unk2bd = 0;
    set_text_list_shown((Battle229BB0Object*)self, 0);
    func_00419880(self->unkf0, 0, 2, 3, 287.0f, 27.0f, 4.0f);
    self->unk17cc = 0;
    self->unk17cd = 0;
    self->unkcb = 0;
    return 1;
}
