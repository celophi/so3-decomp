#include "overlays/3454-00/interface/text_list.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/interface/battle_camp.h"
#include "overlays/3454-00/interface/factor_tooltip.h"
#include "overlays/3454-00/interface/item_list.h"

struct Battle229380Object10
{
    u8 unk00[0x218];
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

    virtual void func_slotCC(s32 value0);

    u8 unk14[0xC];
    u8 unk20[171];
    s8 unkcb;
    u8 unkcc[0x24];
    u8 unkf0[136];
    u8 unk178;
    u8 unk179[0x107];
    u8 unk280[61];
    u8 unk2bd;
    u8 unk2be[0x2];
    u8 unk2c0[53];
    u8 unk2f5;
    u8 unk2f6[0x5A];
    u8 unk350[96];
    float unk3b0;
    float unk3b4;
    u8 unk3b8[0x4];
    float unk3bc;
    float unk3c0;
    u8 unk3c4[0x30];
    u32 unk3f4;
    s32 unk3f8;
    s32 unk3fc;
    s8 unk400;
    u8 unk401[0x1];
    s8 unk402;
    u8 unk403[0x5];
    u8 unk408;
    u8 unk409[0x7];
    Battle226F00Object6* unk410;
    float unk414;
    float unk418;
    u8 unk41c;
    u8 unk41d;
    u8 unk41e[0x2];
    Battle229380Object6* unk420;
    Battle229380Object10 unk424[1];
    u8 unk640[0xF30];
    float unk1570;
    float unk1574;
    u8 unk1578[0x1C];
    s8 unk1594;
    u8 unk1595[0x83];
    s32 unk1618;
    s32 unk161c;
    u8 unk1620[0x1];
    s8 unk1621;
    u8 unk1622[0x19A];
    s32 unk17bc;
    s32 unk17c0;
    s32 unk17c4;
    u8 unk17c8[0x4];
    u8 unk17cc;
    u8 unk17cd[0x1];
    u8 unk17ce;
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
    u8 unkcc[0x920];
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
    u8 unk00[0x31C];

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
    s32 found = func_00408EA0(menu->unk1354, menu->unk1350->unk00, index, &kind, &value3, &value2, &value4, 0);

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

    if (self->unk408 != 0)
    {
        self->func_slotCC((s32)self->unk3f4);
        self->unk408 = 0;
    }

    if (self->unk17cc == 0)
    {
        return;
    }

    switch (self->unk17cc)
    {
    case 1:
        get_list_position((Battle2249E0Object4*)self->unk420, (Battle2249E0Object5*)&self->unk17bc);
        hide_help(self->unk420->unk134c);
        self->unk178 = 1;
        Battle226F00Object6* parent = self->unk410;
        s32 first_cell = self->unk17c4;

        if (parent != 0)
        {
            set_list_cursor_alpha(parent, 64.0f);

            if (self->unk41c != 0)
            {
                clear_point((Battle2273A0Object*)&cursor_point);
                get_list_cursor_position(self->unk410, (Battle226F00Object7*)&cursor_point);
                Battle226F00Object* origin = (Battle226F00Object*)get_transform_translation(self->unk20);
                float offset_x = cursor_point.unk00 - origin->unk00;
                self->unk414 = offset_x;
                float offset_y = cursor_point.unk04 - origin->unk04;
                self->unk418 = offset_y;
                snap_list_cursor((Battle227340Object*)self->unk280, offset_x, offset_y);
                s8 columns = self->unk400;
                func_00466E40(self->unk2c0, self->unk3bc + self->unk3b0 * (first_cell % columns), self->unk3c0 + self->unk3b4 * (first_cell / columns), 0.16f);
                func_00227330(self->unk280, 1);
            }
        }

        self->unk17cc++;
        break;
    case 2:
        if (is_equal(self->unk178, 0))
        {
            set_text_list_shown((Battle229BB0Object*)self, 1);
            self->unk2bd = 1;

            if (self->unk2f5 != 0)
            {
                func_004138E0(self->unkf0, self->unk17c0, self->unk17c4, self->unk17bc);

                switch (self->unk420->unk1358)
                {
                case 1:
                    hint = 6;
                    break;
                case 4:
                    hint = 7;
                    break;
                case 3:
                    hint = 10;
                    break;
                case 5:
                    hint = 8;
                    break;
                }

                self->unk1618 = hint;
                self->unk161c = 0;
                self->unk1621 = 1;
                self->unk1594 = 1;
                self->unk1570 = 0x260 - *(u16*)((u8*)func_004650B0(g_field_runtime, hint) + 0x1C);
                self->unk1574 = 109.0f;
                self->unk1594 = 1;
                self->unk17cc = self->unk17ce != 0 ? 0 : 3;
            }
        }

        break;
    case 3:
        if (func_004135D0(self->unkf0) != 0)
        {
            const Battle229380Object10* entry = &self->unk424[self->unk402];
            func_00420D20(self->unk350, entry->unk21b != 0 ? 0x808080L : 0x505050L);
            s32 result = func_00413460(self->unkf0);

            if (result > 0)
            {
                const Battle229380Object10* picked = &self->unk424[self->unk402];

                if (picked->unk21b != 0)
                {
                    self->unk420->unk1364 = 1;
                    self->unk17cc = 0;
                    return;
                }

                self->unk3fc = -1;

                if (picked->unk218 != 0)
                {
                    self->unk420->unk1364 = 3;
                }
            }
            else if (result < 0)
            {
                self->unk420->unk1364 = 2;
                self->unk17cc = 0;
                return;
            }

            if (((Battle229380Object5*)self->unkf0)->func_slot14() == 0)
            {
                s32 icon = entry_icon(self->unk420, self->unk3f8 - 1);
                show_icon(self->unk420->unk134c, icon, self->unk402 % 2 * 287 + 0x24, self->unk402 / 2 * 27 + 0x35, 18.0f);
            }
            else
            {
                hide_help(self->unk420->unk134c);
            }
        }

        func_00413750(self->unkf0);
        break;
    case 4:
        set_text_list_shown((Battle229BB0Object*)self, 0);
        remember_list_position((Battle224920Object6*)self->unk420, self->unk3fc, self->unk3f4, (u16)self->unk402);
        hide_help(self->unk420->unk134c);
        self->unk178 = 5;

        if (self->unk410 != 0 && self->unk41d != 0)
        {
            func_00466E40(self->unk2c0, self->unk414, self->unk418, 0.16f);
        }
        else
        {
            self->unk2bd = 0;
        }

        self->unk17cc++;
        break;
    case 5:
        if (is_equal(self->unk178, 0))
        {
            bool done = false;

            if (self->unk2f5 != 0)
            {
                if (self->unk410 != 0)
                {
                    self->unk2bd = 0;
                    Battle226F00Object6* reopened_parent = self->unk410;
                    reopened_parent->unk2f0 = 128.0f;
                    reopened_parent->unk2bc = 1;
                }

                done = true;
            }

            if (done)
            {
                self->unk17cc = 0;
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
    u8 unk00[0x424];
    u8 unk424[4344];
    float unk151c;
    float unk1520;
    float unk1524;
    u8 unk1528[0x18];
    s8 unk1540;
    s8 unk1541;
};

struct Battle229990Object
{
    u8 unk00[0x18];
    float unk18;
    float unk1c;
    u8 unk20[0x1C];
    s8 unk3c;
    u8 unk3d[0xEF];
    float unk12c;
    float unk130;
    u8 unk134[0x1C];
    s8 unk150;
    u8 unk151[0xC3];
    float unk214;
    u8 unk218[0x2];
    u8 unk21a;
    u8 unk21b[0x1];
};

/**
 * @brief Place the texts and numbers in two columns, and put the box around the current one.
 * @param offset Scroll offset of the first row.
 */
void BattleTextList::arrange_rows(float offset)
{
    Battle229990Object2* self = (Battle229990Object2*)this;
    self->unk1541 = 0;
    Battle229990Object* cell = (Battle229990Object*)self->unk424;
    s32 row = 0;
    float y = 24.0f + offset;

    do
    {
        s32 column = 0;
        float text_x = 36.0f;
        float number_x = 24.0f;

        do
        {
            cell->unk18 = text_x;
            cell->unk1c = y;
            cell->unk3c = 1;
            cell->unk12c = number_x;
            cell->unk130 = y;
            cell->unk150 = 1;

            if (cell->unk21a != 0)
            {
                self->unk1541 = 1;
                self->unk151c = text_x;
                self->unk1520 = y;
                self->unk1540 = 1;
                self->unk1524 = cell->unk214;
                self->unk1540 = 1;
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
    u8 unk00[0x3D];
    s8 unk3d;
    u8 unk3e[0x42];
    float unk80;
    u8 unk84[0x10];
    s32 unk94;
    u8 unk98[0x58];
    float unkf0;
    u8 unkf4[0x5C];
    s8 unk150;
    s8 unk151;
    u8 unk152[0x56];
    s32 unk1a8;
    u8 unk1ac[0x64];
    s32 unk210;
    float unk214;
    s16 unk218;
    u8 unk21a;
    u8 unk21b;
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
        row->unk218 = row_data.unk00;
        row->unk21a = row_data.unk0c;
        row->unk21b = row_data.unk0d;
        row->unk3d = 0;
        row->unk151 = 0;
        row->unk214 = 0.0f;

        if (row_data.unk00 > 0)
        {
            row->unk3d = 1;
            row->unk94 = row_data.unk08;
            row->unk80 = 1.0f;
            ((LibTextWidget*)row)->func_004C67C0(text_slot, row_data.unk00);
            float width = row->unkf0;
            float max_width = self->unk17c8;

            if (!(width <= max_width))
            {
                float shrink = max_width / width;
                width *= shrink;
                row->unk80 = shrink;
            }

            row->unk214 = width;

            if (row_data.unk04 >= 0)
            {
                row->unk151 = 1;
                row->unk1a8 = row_data.unk08;
                row->unk210 = row_data.unk04;
                row->unk150 = 1;
            }
        }

        row_index++;
        row++;
        entry++;
    } while (row_index < 8);
}

struct Battle229BB0Object
{
    u8 unk00[0x1BD];
    s8 unk1bd;
    u8 unk1be[0x53];
    s8 unk211;
    u8 unk212[0x53];
    s8 unk265;
    u8 unk266[0x127];
    s8 unk38d;
    u8 unk38e[0xD3];
    s8 unk461;
    u8 unk462[0x113];
    s8 unk575;
    u8 unk576[0x107];
    s8 unk67d;
    u8 unk67e[0x113];
    s8 unk791;
    u8 unk792[0x107];
    s8 unk899;
    u8 unk89a[0x113];
    s8 unk9ad;
    u8 unk9ae[0x107];
    s8 unkab5;
    u8 unkab6[0x113];
    s8 unkbc9;
    u8 unkbca[0x107];
    s8 unkcd1;
    u8 unkcd2[0x113];
    s8 unkde5;
    u8 unkde6[0x107];
    s8 unkeed;
    u8 unkeee[0x113];
    s8 unk1001;
    u8 unk1002[0x107];
    s8 unk1109;
    u8 unk110a[0x113];
    s8 unk121d;
    u8 unk121e[0x107];
    s8 unk1325;
    u8 unk1326[0x113];
    s8 unk1439;
    u8 unk143a[0x107];
    s8 unk1541;
    u8 unk1542[0x53];
    s8 unk1595;
    u8 unk1596[0xCB];
    s8 unk1661;
    u8 unk1662[0xCB];
    s8 unk172d;
    u8 unk172e[0x9F];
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
    u8 unk00[0x8C];
    s16 unk8c;
    u8 unk8e[0x3D];
    s8 unkcb;
    u8 unkcc[0x24];
    u8 unkf0[140];
    s8 unk17c;
    u8 unk17d[0x3];
    u8 unk180[84];
    u8 unk1d4[84];
    u8 unk228[88];
    u8 unk280[61];
    s8 unk2bd;
    u8 unk2be[0x92];
    u8 unk350[208];
    s32 unk420;
    u8 unk424[4320];
    u8 unk1504[84];
    u8 unk1558[204];
    u8 unk1624[204];
    u8 unk16f0[220];
    s8 unk17cc;
    s8 unk17cd;
};

struct Battle229C30Object
{
    u8 unk00[0x114];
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

    if (func_004C5A80(self->unkf0, 0, 8.0f, 8.0f, 624.0f, 113.0f, 88.0f) == 0)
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

    func_004C6190(self, self->unkf0);

    if (func_0044B570(self->unk180, 24.0f, 24.0f, 574.0f, 81.0f) == 0)
    {
        return 0;
    }

    func_004C6190(self, self->unk180);

    if (func_0041AD10(self->unk1504, 0.0f, 0.0f, 0.0f, 27.0f) == 0)
    {
        return 0;
    }

    func_004C6190(self, self->unk1504);
    Battle229C30Object* row = (Battle229C30Object*)self->unk424;
    s32 index = 0;

    do
    {
        if (func_004C6910(row, 0x40) == 0)
        {
            return 0;
        }

        func_004C6190(self, row);

        if (func_00464D90(row->unk114, 0, 0, 0, 0.0f, 0.0f, 285.0f, 27.0f) == 0)
        {
            return 0;
        }

        func_004C6190(self, row->unk114);
        index++;
        row = (Battle229C30Object*)((u8*)row + 540);
    } while (index < 8);

    if (func_0044B510(self->unk1d4, 1) == 0)
    {
        return 0;
    }

    func_004C6190(self, self->unk1d4);

    if (func_00421170(self->unk350, 36.0f, 48.0f, 0.0f, 2.25f) == 0)
    {
        return 0;
    }

    func_004C6190(self, self->unk350);

    if (func_0041A930(self->unk228, 606.0f, 24.0f, 81.0f, 100.0f, 0.0f) == 0)
    {
        return 0;
    }

    func_004C6190(self, self->unk228);

    if (func_00467800(self->unk1558, 0, 0, 0, 0, 0, 0.0f, 0.0f) == 0)
    {
        return 0;
    }

    func_004C6190(self, self->unk1558);

    if (func_00467800(self->unk1624, 0xB, 0, 0, 0, 0, 287.0f, 9.0f) == 0)
    {
        return 0;
    }

    func_004C6190(self, self->unk1624);

    if (func_00467800(self->unk16f0, 0xB, 0, 0, 0, 0, 574.0f, 9.0f) == 0)
    {
        return 0;
    }

    func_004C6190(self, self->unk16f0);

    if (func_00467360(self->unk280, 32.0f, 38.0f) == 0)
    {
        return 0;
    }

    func_004C6190(self, self->unk280);
    self->unk2bd = 0;
    set_text_list_shown((Battle229BB0Object*)self, 0);
    func_00413C00(self->unkf0, 0, 2, 3, 287.0f, 27.0f, 4.0f);
    self->unk17cc = 0;
    self->unk17cd = 0;
    self->unkcb = 0;
    return 1;
}
