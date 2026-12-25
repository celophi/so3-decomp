#include "overlays/3454-00/interface/item_list.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/interface/battle_camp.h"
#include "overlays/3454-00/interface/factor_tooltip.h"

struct BattleMenuWindows;
#pragma pop

struct Battle226C00Object3
{
    u8 unk00[0x20];
    float unk20;
    u8 unk24[0x18];
    s8 unk3c;
    u8 unk3d[0xC7];
};

struct Battle226C00Object
{
    u8 unk00[0x20];
    u8 unk20[171];
    s8 unkcb;
    u8 unkcc[0x24];
    u8 unkf0[32];
    float unk110;
    float unk114;
    u8 unk118[0x14];
    s8 unk12c;
    u8 unk12d[0x73];
    float unk1a0;
    float unk1a4;
    u8 unk1a8[0x14];
    s8 unk1bc;
    u8 unk1bd[0x83];
    float unk240;
    u8 unk244[0x8];
    float unk24c;
    u8 unk250[0x14];
    s8 unk264;
    u8 unk265[0x57];
    s8 unk2bc;
    u8 unk2bd[0x13];
    float unk2d0;
    float unk2d4;
    u8 unk2d8[0x1D];
    s8 unk2f5;
    u8 unk2f6[0x72];
    float unk368;
    float unk36c;
    s32 unk370;
    u8 unk374[0x18];
    s8 unk38c;
    u8 unk38d[0x6B];
    s32 unk3f8;
    s32 unk3fc;
    u8 unk400[0x6];
    s8 unk406;
    u8 unk407[0x9];
    s32 unk410;
    u8 unk414[0x8];
    s8 unk41c;
    u8 unk41d[0x7];
    Battle226C00Object3 unk424[11];
    u8 unkf50[0x18];
    float unkf68;
    float unkf6c;
    u8 unkf70[0x1C];
    s8 unkf8c;
    u8 unkf8d[0x83];
    s32 unk1010;
    s32 unk1014;
    u8 unk1018[0x1];
    s8 unk1019;
    u8 unk101a[0xA];
    s8 unk1024;
    s8 unk1025;
};

struct Battle226C00Object2
{
    const u8* unk00;
    u8 unk04[0x34];
    s8 unk38;
    u8 unk39[0xC7];
};

/**
 * @brief Open the item list with room for the item's name and up to ten rows. It stands in the middle, or on the
 *        right for equipment.
 * @param self Item list.
 * @param parent List that opens it.
 * @param starts_at_parent Nonzero to let the cursor start from the parent's cursor.
 * @param item_type Item type whose name sets the width.
 * @param entry_count Number of items.
 * @param for_equipment Whether the list belongs to the equipment page.
 */
void open_item_list(Battle226C00Object* self, void* parent, s8 starts_at_parent, u16 item_type, s32 entry_count, u8 for_equipment)
{
    Battle226C00Object2 measured_name;
    s32 shown_rows;
    self->unk410 = (s32)parent;
    self->unk41c = starts_at_parent;

    if (entry_count <= 9)
    {
        shown_rows = entry_count;
    }
    else
    {
        shown_rows = 10;
    }

    float width = 368.0f;
    func_00464B10(&measured_name);
    measured_name.unk00 = D_172410;
    measured_name.unk38 = 0xF;

    if (lib_item_code_init_rectangle((LibItemCodeWidget*)&measured_name, 0.0f, 0.0f, 0.0f, 0.0f, item_type, 0x63, 0) != 0)
    {
        width = 4.0f + *(float*)((u8*)(s32)func_00413D30(&measured_name) + 8);
    }

    measured_name.unk00 = D_172410;
    func_00464A80(&measured_name, 0);
    float x = 8.0f + (28.0f + width) - 16.0f;
    float right = 16.0f + x;
    float window_width = 12.0f + (14.0f + right);
    float height = shown_rows * 27;
    float window_height = 32.0f + height;
    float hint_y = window_height - 12.0f;
    float window_y = (330.0f - window_height) / 2.0f;
    s32 hint;
    float hint_x;
    float window_x;

    if (!for_equipment)
    {
        hint = 7;
        hint_x = window_width - 72.0f;
        window_x = (640.0f - window_width) / 2.0f;
    }
    else
    {
        hint = 8;
        hint_x = window_width - 128.0f;
        window_x = 608.0f - window_width;
    }

    self->unk110 = window_width;
    self->unk114 = window_height;
    self->unk12c = 1;
    self->unk1a0 = x;
    self->unk1a4 = height;
    self->unk1bc = 1;

    Battle226C00Object3* entry = self->unk424;

    for (s32 i = 0; i < 11; i++, entry++)
    {
        entry->unk20 = width;
        entry->unk3c = 1;
    }

    self->unk368 = 28.0f;
    self->unk36c = 40.0f;
    self->unk370 = 0;
    self->unk38c = 1;
    self->unk240 = right;
    self->unk24c = height;
    self->unk264 = 1;
    self->unkf68 = hint_x;
    self->unkf6c = hint_y;
    self->unk1010 = hint;
    self->unk1014 = 0;
    self->unk1019 = 1;
    self->unkf8c = 1;
    self->unk2d0 = 24.0f;
    self->unk2d4 = 30.0f;
    self->unk2f5 = 1;
    self->unk2bc = 1;
    func_00413C00(self->unkf0, entry_count, 1, shown_rows, x, 27.0f, 4.0f);
    func_0044B190(self->unk20, window_x, window_y);
    self->unk1024 = for_equipment;
    self->unk1025 = 1;
    self->unkcb = 1;
    self->unk3fc = -1;
    self->unk3f8 = -1;
    self->unk406 = -1;
}

struct Battle226F00Part
{
    u8 unk00[0x3D];
    u8 unk3d;
    u8 unk3e[0xC6];
};

class Battle226F00Object4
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
    u8 unk20[32];
    float unk40;
    float unk44;
    u8 unk48[0x83];
    s8 unkcb;
    u8 unkcc[0x24];
    u8 unkf0[136];
    u8 unk178;
    u8 unk179[0x44];
    s8 unk1bd;
    u8 unk1be[0x53];
    s8 unk211;
    u8 unk212[0x53];
    s8 unk265;
    u8 unk266[0x1A];
    u8 unk280[61];
    s8 unk2bd;
    u8 unk2be[0x2];
    u8 unk2c0[53];
    u8 unk2f5;
    u8 unk2f6[0x97];
    s8 unk38d;
    u8 unk38e[0x22];
    float unk3b0;
    float unk3b4;
    u8 unk3b8[0x4];
    float unk3bc;
    float unk3c0;
    u8 unk3c4[0x24];
    s32 unk3e8;
    u8 unk3ec[0x8];
    s32 unk3f4;
    s32 unk3f8;
    u8 unk3fc[0x4];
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
    BattleMenuWindows* unk420;
    Battle226F00Part unk424[11];
    u8 unkf50[0x3D];
    s8 unkf8d;
    u8 unkf8e[0x97];
    u8 unk1025;
};

struct Battle226F00Object5
{
    u8 unk00[0xCB];
    s8 unkcb;
    u8 unkcc[0x920];
    s32 unk9ec;
};

struct Battle226F00Object
{
    float unk00;
    float unk04;
};

struct Battle226F00Object7
{
    float unk00;
    float unk04;
};

class Battle226F00Object3
{
public:
    u8 unk00[0x31C];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual s32 func_slot14();
};

struct Battle226F00Object6
{
    u8 unk0[0x40];
    float unk40;
    float unk44;
    u8 unk48[0x274];
    s8 unk2bc;
    u8 unk2bd[0x13];
    float unk2d0;
    float unk2d4;
    u8 unk2d8[0x18];
    float unk2f0;
};

struct Battle226F00Object8
{
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unka;
    u16 unkc;
    u16 unke;
    u8 unk10[0x8];
};

struct Point226F00
{
    float x;
    float y;
};

/**
 * @brief Show or hide the eleven parts.
 * @param part First part.
 * @param shown Whether to show them.
 */
static inline void show_parts(Battle226F00Part* part, u8 shown)
{
    for (s32 i = 0; i < 11; i++, part++)
    {
        part->unk3d = shown;
    }
}

/**
 * @brief Move an icon to a frame of the sheet.
 * @param self Window.
 * @param frame Frame number.
 */
static inline void set_frame(Battle226F00Object4* self, s32 frame)
{
    s32 columns = self->unk400;
    func_00466E40(self->unk2c0, self->unk3bc + self->unk3b0 * (frame % columns), self->unk3c0 + self->unk3b4 * (frame / columns), 0.16f);
}

/** @brief Open the list, let the player choose an item while the tooltip shows its factors, then close it. */
void BattleCampItemList::update_state()
{
    Battle226F00Object4* self = (Battle226F00Object4*)this;
    float offset_x;
    float offset_y;
    s32 choice;
    Battle226F00Object* origin;
    Battle226F00Object5* hidden_tooltip;
    Battle226F00Object5* tooltip;
    Battle226F00Object6* parent;
    bool is_done;
    Battle226F00Object5* closed_tooltip;
    Battle226F00Object6* reopened_parent;
    Battle226F00Object7 cursor_point;
    Battle226F00Object8 factor_texts;

    if (self->unk408 != 0)
    {
        self->func_slotCC(self->unk3f4);
        self->unk408 = 0;
    }

    if (self->unk1025 == 0)
    {
        return;
    }

    switch (self->unk1025)
    {
    case 1:
        tooltip = (Battle226F00Object5*)self->unk420->factor_tooltip;
        tooltip->unk9ec = 0;
        tooltip->unkcb = 0;
        self->unk178 = 1;
        parent = self->unk410;

        if (parent != 0)
        {
            set_list_cursor_alpha(parent, 64.0f);

            if (self->unk41c != 0)
            {
                clear_point((Battle2273A0Object*)&cursor_point);
                get_list_cursor_position(self->unk410, &cursor_point);
                origin = (Battle226F00Object*)get_transform_translation(self->unk20);
                offset_x = cursor_point.unk00 - origin->unk00;
                self->unk414 = offset_x;
                offset_y = cursor_point.unk04 - origin->unk04;
                self->unk418 = offset_y;
                snap_list_cursor((Battle227340Object*)self->unk280, offset_x, offset_y);
                set_frame(self, 0);
                func_00227330(self->unk280, 1);
            }
        }

        self->unk1025++;
        break;
    case 2:
        if (is_equal(self->unk178, 0))
        {
            show_parts(self->unk424, 1);

            self->unk1bd = 1;
            self->unk211 = 1;
            self->unk38d = 1;
            self->unk265 = 1;
            self->unkf8d = 1;
            self->unk2bd = 1;

            if (self->unk2f5 != 0)
            {
                func_004138E0(self->unkf0, 0, 0, self->unk3e8);
                self->unk1025++;
                return;
            }
        }

        break;
    case 3:
        if (func_004135D0(self->unkf0) != 0)
        {
            choice = func_00413460(self->unkf0);

            if (choice > 0)
            {
                self->unk420->pending_sound = 1;
                self->unk1025 = 0;
                return;
            }

            if (choice < 0)
            {
                self->unk420->pending_sound = 2;
                self->unk1025 = 0;
                return;
            }

            if (((Battle226F00Object3*)self->unkf0)->func_slot14() == 0)
            {
                get_item_factor_texts((Battle2241D0Object4*)self->unk420, (Battle2241D0Object*)&factor_texts, self->unk3f8 - 1);
                const Point226F00* point = (const Point226F00*)&self->unk40;
                show_factor_tooltip((BattleFactorTooltip*)(Battle226F00Object5*)self->unk420->factor_tooltip, &factor_texts, 28.0f + point->x,
                                    45.0f + (point->y + self->unk402 * 0x1B), 4.0f);
            }
            else
            {
                hidden_tooltip = (Battle226F00Object5*)self->unk420->factor_tooltip;
                hidden_tooltip->unk9ec = 0;
                hidden_tooltip->unkcb = 0;
            }
        }

        func_00413750(self->unkf0);
        break;
    case 4:
        show_parts(self->unk424, 0);

        self->unk1bd = 0;
        self->unk211 = 0;
        self->unk38d = 0;
        self->unk265 = 0;
        self->unkf8d = 0;
        closed_tooltip = (Battle226F00Object5*)self->unk420->factor_tooltip;
        closed_tooltip->unk9ec = 0;
        closed_tooltip->unkcb = 0;
        self->unk178 = 5;

        if (self->unk410 != 0 && self->unk41d != 0)
        {
            func_00466E40(self->unk2c0, self->unk414, self->unk418, 0.16f);
        }
        else
        {
            self->unk2bd = 0;
        }

        self->unk1025++;
        break;
    case 5:
        if (is_equal(self->unk178, 0))
        {
            is_done = 0;

            if (self->unk2f5 != 0)
            {
                if (self->unk410 != 0)
                {
                    self->unk2bd = 0;
                    reopened_parent = self->unk410;
                    reopened_parent->unk2f0 = 128.0f;
                    reopened_parent->unk2bc = 1;
                }

                is_done = 1;
            }

            if (is_done)
            {
                self->unk1025 = 0;
                self->unkcb = 0;
            }
        }

        break;
    }
}

/**
 * @brief Turn a widget on or off.
 * @param widget Widget.
 * @param is_enabled One to draw the widget.
 */
void func_00227330(void* widget, u8 is_enabled)
{
    ByteSetterOwnertext_0021D990* receiver = (ByteSetterOwnertext_0021D990*)widget;
    receiver->unk3d = is_enabled;
}

struct Battle227340Object
{
    u8 unk00[0x50];
    float unk50;
    float unk54;
    u8 unk58[0x1D];
    s8 unk75;
};

/**
 * @brief Put a cursor at a position at once, without letting it move there.
 * @param self Cursor of a list.
 * @param x Horizontal position.
 * @param y Vertical position.
 */
void snap_list_cursor(Battle227340Object* self, float x, float y)
{
    self->unk50 = x;
    self->unk54 = y;
    self->unk75 = 1;
}

/**
 * @brief Get the position of a container.
 * @param transform Transform of the container.
 * @return Horizontal and vertical position.
 */
const float* get_transform_translation(const void* transform)
{
    return (const float*)((const u8*)transform + 0x20);
}

/**
 * @brief Work out where on the screen the cursor of a list is.
 * @param self List.
 * @param point Receives the position.
 */
void get_list_cursor_position(Battle226F00Object6* self, Battle226F00Object7* point)
{
    point->unk00 = self->unk40 + self->unk2d0;
    point->unk04 = self->unk44 + self->unk2d4;
}

struct Battle2273A0Object
{
    s32 unk00;
    s32 unk04;
};

/**
 * @brief Set a point to zero.
 * @param self Point.
 * @return The point.
 */
void* clear_point(Battle2273A0Object* self)
{
    self->unk04 = 0;
    self->unk00 = 0;
    return self;
}

/**
 * @brief Set the opacity of a list's cursor.
 * @param self List.
 * @param alpha Opacity, 128 for opaque.
 */
void set_list_cursor_alpha(Battle226F00Object6* self, float alpha)
{
    self->unk2f0 = alpha;
    self->unk2bc = 1;
}

/**
 * @brief Get the width of the item name under the cursor.
 * @return Width.
 */
float BattleCampItemList::get_selected_width()
{
    BattleItemCodeEntry* entry = &rows[cursor_cell];
    return entry->width;
}

struct Battle2273E0Object
{
    u8 unk00[0x1C];
    float unk1c;
    u8 unk20[0x1C];
    s8 unk3c;
    u8 unk3d[0xE3];
    float unk120;
    u8 unk124[0x1C];
    s8 unk140;
    u8 unk141[0xE3];
    float unk224;
    u8 unk228[0x1C];
    s8 unk244;
    u8 unk245[0xE3];
    float unk328;
    u8 unk32c[0x1C];
    s8 unk348;
    u8 unk349[0xE3];
    float unk42c;
    u8 unk430[0x1C];
    s8 unk44c;
    u8 unk44d[0xC7];
};

/**
 * @brief Place the item names one below the other.
 * @param offset Scroll offset of the first row.
 */
void BattleCampItemList::arrange_rows(float offset)
{
    Battle2273E0Object* rows = (Battle2273E0Object*)this->rows;
    s32 placed_rows = 0;
    float y = 16.0f + offset;

    do
    {
        placed_rows += 5;
        rows->unk1c = y;
        float next_y = y;
        next_y += 27.0f;
        rows->unk3c = 1;
        rows->unk120 = next_y;
        y = next_y;
        y += 27.0f;
        rows->unk140 = 1;
        rows->unk224 = y;
        y += 27.0f;
        rows->unk244 = 1;
        rows->unk328 = y;
        y += 27.0f;
        rows->unk348 = 1;
        rows->unk42c = y;
        y += 27.0f;
        rows->unk44c = 1;
        rows++;
    } while (placed_rows < 6);

    rows->unk1c = y;
    rows->unk3c = 1;
}

struct Battle227460Object2
{
    u8 unk00[0x11A8];
    ItemCreationAllocationRecord* unk11a8[115];
    s32 unk1374;
};

struct Battle227460Object3
{
    u8 unk00[0x8];
    float unk08;
};

/**
 * @brief Fill the rows with the item names from a row on.
 * @param index First entry shown.
 */
void BattleCampItemList::refresh_rows(s32 index)
{
    BattleItemCodeEntry* row = rows;

    for (s32 i = 0; i < 11; i++)
    {
        Battle227460Object2* list = (Battle227460Object2*)windows;
        u16 item = 0;
        s32 count = 0;

        if (index < list->unk1374)
        {
            ItemCreationAllocationRecord* record = list->unk11a8[index];
            item = record->definition_index() + 1;
            count = record->modification_number;
        }

        row->code.set_item(item, count);
        row->width = func_00413D30(row)->unk08;
        index++;
        row++;
    }
}

struct Battle227580Object2
{
    u8 unk00[0x8C];
    s16 unk8c;
    u8 unk8e[0x3D];
    s8 unkcb;
    u8 unkcc[0x24];
    u8 unkf0[140];
    s8 unk17c;
    u8 unk17d[0x3];
    u8 unk180[61];
    s8 unk1bd;
    u8 unk1be[0x16];
    u8 unk1d4[61];
    s8 unk211;
    u8 unk212[0x16];
    u8 unk228[61];
    s8 unk265;
    u8 unk266[0x1A];
    u8 unk280[61];
    s8 unk2bd;
    u8 unk2be[0x92];
    u8 unk350[61];
    s8 unk38d;
    u8 unk38e[0x92];
    s32 unk420;
    u8 unk424[2860];
    u8 unkf50[61];
    s8 unkf8d;
    u8 unkf8e[0x97];
    s8 unk1025;
};

struct Battle227580Object
{
    u8 unk00[0x3D];
    s8 unk3d;
    u8 unk3e[0xC6];
};

/**
 * @brief Set the item list up with its eleven names, cursor and scroll bar, all hidden.
 * @param self Item list.
 * @param windows Menu windows that own the list.
 * @return One on success, else zero.
 */
s32 init_item_list(Battle227580Object2* self, void* windows)
{
    bool is_frame_ready;
    self->unk420 = (s32)windows;
    lib_container_init((LibContainer*)self, 5, 0.0f, 0.0f, 0, 0.0f, 0);
    self->unk8c = 0x7FF4;

    if (func_004C5A80(self->unkf0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 88.0f) == 0)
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

    if (func_0044B570(self->unk180, 16.0f, 16.0f, 0.0f, 0.0f) == 0)
    {
        return 0;
    }

    func_004C6190(self, self->unk180);
    void* row = self->unk424;
    s32 index = 0;

    do
    {
        if (lib_item_code_init_rectangle((LibItemCodeWidget*)row, 28.0f, 0.0f, 0.0f, 24.0f, 0, 0, 0) == 0)
        {
            return 0;
        }

        func_004C6190(self, row);
        index++;
        row = (u8*)row + 260;
    } while (index < 0xB);

    if (func_0044B510(self->unk1d4, 1) == 0)
    {
        return 0;
    }

    func_004C6190(self, self->unk1d4);

    if (func_00421170(self->unk350, 0.0f, 0.0f, 0.0f, 2.25f) == 0)
    {
        return 0;
    }

    func_004C6190(self, self->unk350);

    if (func_0041A930(self->unk228, 0.0f, 16.0f, 0.0f, 100.0f, 0.0f) == 0)
    {
        return 0;
    }

    func_004C6190(self, self->unk228);

    if (func_00467800(self->unkf50, 0, 0, 0, 0, 0, 0.0f, 0.0f) == 0)
    {
        return 0;
    }

    func_004C6190(self, self->unkf50);

    if (func_00467360(self->unk280, 0.0f, 0.0f) == 0)
    {
        return 0;
    }

    func_004C6190(self, self->unk280);
    self->unk2bd = 0;
    Battle227580Object* row_flags = (Battle227580Object*)self->unk424;

    for (s32 i = 0; i < 0xB; i++)
    {
        row_flags->unk3d = 0;
        row_flags++;
    }

    self->unk1bd = 0;
    self->unk211 = 0;
    self->unk38d = 0;
    self->unk265 = 0;
    self->unkf8d = 0;
    self->unk1025 = 0;
    self->unkcb = 0;
    return 1;
}
