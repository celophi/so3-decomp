#include "overlays/3253-00/interface/item_list.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/interface/battle_camp.h"
#include "overlays/3253-00/interface/factor_tooltip.h"

struct BattleMenuWindows;
#pragma pop

struct Battle226C00Object3
{
    u8 unk00[0x24];
    float unk24;
    u8 unk28[0x18];
    s8 unk40;
    u8 unk41[0xC7];
};

struct Battle226C00Object
{
    u8 unk00[0x20];
    u8 unk20[171];
    s8 unkcb;
    u8 unkcc[0x24];
    u8 unkf0[0x24];
    float unk114;
    float unk118;
    u8 unk11c[0x14];
    s8 unk130;
    u8 unk131[0x77];
    float unk1a8;
    float unk1ac;
    u8 unk1b0[0x14];
    s8 unk1c4;
    u8 unk1c5[0x8B];
    float unk250;
    u8 unk254[0x8];
    float unk25c;
    u8 unk260[0x14];
    s8 unk274;
    u8 unk275[0x5B];
    s8 unk2d0;
    u8 unk2d1[0x13];
    float unk2e4;
    float unk2e8;
    u8 unk2ec[0x1D];
    s8 unk309;
    u8 unk30a[0x7A];
    float unk384;
    float unk388;
    s32 unk38c;
    u8 unk390[0x18];
    s8 unk3a8;
    u8 unk3a9[0x6B];
    s32 unk414;
    s32 unk418;
    u8 unk41c[0x6];
    s8 unk422;
    u8 unk423[0xD];
    s32 unk430;
    u8 unk434[0x8];
    s8 unk43c;
    u8 unk43d[0x7];
    Battle226C00Object3 unk444[11];
    u8 unkf9c[0x1C];
    float unkfb8;
    float unkfbc;
    u8 unkfc0[0x1C];
    s8 unkfdc;
    u8 unkfdd[0x7F];
    s32 unk105c;
    s32 unk1060;
    u8 unk1064[0x1];
    s8 unk1065;
    u8 unk1066[0xA];
    s8 unk1070;
    s8 unk1071;
    u8 unk1072[0xE];
};

struct Battle226C00Object2
{
    const u8* unk00;
    u8 unk04[0x38];
    s8 unk3c;
    u8 unk3d[0xCB];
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
    self->unk430 = (s32)parent;
    self->unk43c = starts_at_parent;

    if (entry_count <= 9)
    {
        shown_rows = entry_count;
    }
    else
    {
        shown_rows = 10;
    }

    float width = 368.0f;
    func_004781A0(&measured_name);
    measured_name.unk00 = D_178930;
    measured_name.unk3c = 0xF;

    if (lib_item_code_init_rectangle((LibItemCodeWidget*)&measured_name, 0.0f, 0.0f, 0.0f, 0.0f, item_type, 0x63, 0) != 0)
    {
        width = 4.0f + *(float*)((u8*)(s32)func_00413D30(&measured_name) + 8);
    }

    measured_name.unk00 = D_178930;
    func_004780E0(&measured_name, 0);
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
        hint = 49;
        hint_x = window_width - 72.0f;
        window_x = (640.0f - window_width) / 2.0f;
    }
    else
    {
        hint = 50;
        hint_x = window_width - 128.0f;
        window_x = 608.0f - window_width;
    }

    self->unk114 = window_width;
    self->unk118 = window_height;
    self->unk130 = 1;
    self->unk1a8 = x;
    self->unk1ac = height;
    self->unk1c4 = 1;

    Battle226C00Object3* entry = self->unk444;

    for (s32 i = 0; i < 11; i++, entry++)
    {
        entry->unk24 = width;
        entry->unk40 = 1;
    }

    self->unk384 = 28.0f;
    self->unk388 = 40.0f;
    self->unk38c = 0;
    self->unk3a8 = 1;
    self->unk250 = right;
    self->unk25c = height;
    self->unk274 = 1;
    self->unkfb8 = hint_x;
    self->unkfbc = hint_y;
    self->unk105c = hint;
    self->unk1060 = 0;
    self->unk1065 = 1;
    self->unkfdc = 1;
    self->unk2e4 = 24.0f;
    self->unk2e8 = 30.0f;
    self->unk309 = 1;
    self->unk2d0 = 1;
    func_00419880(self->unkf0, entry_count, 1, shown_rows, x, 27.0f, 4.0f);
    func_0043AC10(self->unk20, window_x, window_y);
    self->unk1070 = for_equipment;
    self->unk1071 = 1;
    self->unkcb = 1;
    self->unk418 = -1;
    self->unk414 = -1;
    self->unk422 = -1;
}

struct Battle226F00Part
{
    u8 unk00[0x41];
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

    virtual void func_addedCC_4();

    virtual void func_addedCC_0();

    virtual void func_slotCC(s32 value0);

    u8 unk14[0xC];
    u8 unk20[32];
    float unk40;
    u8 unk44[0x87];
    s8 unkcb;
    u8 unkcc[0x24];
    u8 unkf0[0x8C];
    u8 unk17c;
    u8 unk17d[0x48];
    s8 unk1c5;
    u8 unk1c6[0x57];
    s8 unk21d;
    u8 unk21e[0x57];
    s8 unk275;
    u8 unk276[0x1A];
    u8 unk290[0x41];
    s8 unk2d1;
    u8 unk2d2[0x2];
    u8 unk2d4[53];
    u8 unk309;
    u8 unk30a[0x9F];
    s8 unk3a9;
    u8 unk3aa[0x22];
    float unk3cc;
    float unk3d0;
    u8 unk3d4[0x4];
    float unk3d8;
    float unk3dc;
    u8 unk3e0[0x24];
    s32 unk404;
    u8 unk408[0x8];
    s32 unk410;
    s32 unk414;
    u8 unk418[0x4];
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
    BattleMenuWindows* unk440;
    Battle226F00Part unk444[11];
    u8 unkf9c[0x41];
    s8 unkfdd;
    u8 unkfde[0x93];
    u8 unk1071;
    u8 unk1072[0x2E];
};

struct Battle226F00Object5
{
    u8 unk00[0xCB];
    s8 unkcb;
    u8 unkcc[0x944];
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
    u8 unk00[0x338];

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
    u8 unk48[0x288];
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
    s32 columns = self->unk41c;
    func_004623E0(self->unk2d4, self->unk3d8 + self->unk3cc * (frame % columns), self->unk3dc + self->unk3d0 * (frame / columns), 0.16f);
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

    if (self->unk424 != 0)
    {
        self->func_slotCC(self->unk410);
        self->unk424 = 0;
    }

    if (self->unk1071 == 0)
    {
        return;
    }

    switch (self->unk1071)
    {
    case 1:
        tooltip = (Battle226F00Object5*)self->unk440->factor_tooltip;
        tooltip->unk9ec = 0;
        tooltip->unkcb = 0;
        self->unk17c = 1;
        parent = self->unk430;

        if (parent != 0)
        {
            set_list_cursor_alpha(parent, 64.0f);

            if (self->unk43c != 0)
            {
                clear_point((Battle2273A0Object*)&cursor_point);
                get_list_cursor_position(self->unk430, &cursor_point);
                origin = (Battle226F00Object*)get_transform_translation(self->unk20);
                offset_x = cursor_point.unk00 - origin->unk00;
                self->unk434 = offset_x;
                offset_y = cursor_point.unk04 - origin->unk04;
                self->unk438 = offset_y;
                snap_list_cursor((Battle227340Object*)self->unk290, offset_x, offset_y);
                set_frame(self, 0);
                func_0022E000(self->unk290, 1);
            }
        }

        self->unk1071++;
        break;
    case 2:
        if (is_equal(self->unk17c, 0))
        {
            show_parts(self->unk444, 1);

            self->unk1c5 = 1;
            self->unk21d = 1;
            self->unk3a9 = 1;
            self->unk275 = 1;
            self->unkfdd = 1;
            self->unk2d1 = 1;

            if (self->unk309 != 0)
            {
                func_00419550(self->unkf0, 0, 0, self->unk404);
                self->unk1071++;
                return;
            }
        }

        break;
    case 3:
        if (func_00419230(self->unkf0) != 0)
        {
            choice = func_004190C0(self->unkf0);

            if (choice > 0)
            {
                self->unk440->pending_sound = 1;
                self->unk1071 = 0;
                return;
            }

            if (choice < 0)
            {
                self->unk440->pending_sound = 2;
                self->unk1071 = 0;
                return;
            }

            if (((Battle226F00Object3*)self->unkf0)->func_slot14() == 0)
            {
                get_item_factor_texts((Battle2241D0Object4*)self->unk440, (Battle2241D0Object*)&factor_texts, self->unk414 - 1);
                const Point226F00* point = (const Point226F00*)&self->unk40;
                show_factor_tooltip((BattleFactorTooltip*)(Battle226F00Object5*)self->unk440->factor_tooltip, &factor_texts, 28.0f + point->x,
                                    45.0f + (point->y + self->unk41e * 0x1B), 4.0f);
            }
            else
            {
                hidden_tooltip = (Battle226F00Object5*)self->unk440->factor_tooltip;
                hidden_tooltip->unk9ec = 0;
                hidden_tooltip->unkcb = 0;
            }
        }

        func_004193C0(self->unkf0);
        break;
    case 4:
        show_parts(self->unk444, 0);

        self->unk1c5 = 0;
        self->unk21d = 0;
        self->unk3a9 = 0;
        self->unk275 = 0;
        self->unkfdd = 0;
        closed_tooltip = (Battle226F00Object5*)self->unk440->factor_tooltip;
        closed_tooltip->unk9ec = 0;
        closed_tooltip->unkcb = 0;
        self->unk17c = 5;

        if (self->unk430 != 0 && self->unk43d != 0)
        {
            func_004623E0(self->unk2d4, self->unk434, self->unk438, 0.16f);
        }
        else
        {
            self->unk2d1 = 0;
        }

        self->unk1071++;
        break;
    case 5:
        if (is_equal(self->unk17c, 0))
        {
            is_done = 0;

            if (self->unk309 != 0)
            {
                if (self->unk430 != 0)
                {
                    self->unk2d1 = 0;
                    reopened_parent = self->unk430;
                    reopened_parent->unk2f0 = 128.0f;
                    reopened_parent->unk2bc = 1;
                }

                is_done = 1;
            }

            if (is_done)
            {
                self->unk1071 = 0;
                self->unkcb = 0;
            }
        }

        break;
    }
}

struct Battle22E000Object
{
    u8 unk00[0x41];
    u8 unk41;
};

/**
 * @brief Turn a widget on or off.
 * @param widget Widget.
 * @param is_enabled One to draw the widget.
 */
void func_0022E000(void* widget, u8 is_enabled)
{
    ((Battle22E000Object*)widget)->unk41 = is_enabled;
}

struct Battle227340Object
{
    u8 unk00[0x54];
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
    u8 unk00[0x20];
    float unk1c;
    u8 unk20[0x1C];
    s8 unk3c;
    u8 unk3d[0xE7];
    float unk120;
    u8 unk124[0x1C];
    s8 unk140;
    u8 unk141[0xE7];
    float unk224;
    u8 unk228[0x1C];
    s8 unk244;
    u8 unk245[0xE7];
    float unk328;
    u8 unk32c[0x1C];
    s8 unk348;
    u8 unk349[0xE7];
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
    u8 unk00[0x8E];
    s16 unk8c;
    u8 unk8e[0x3B];
    s8 unkcb;
    u8 unkcc[0x24];
    u8 unkf0[0x90];
    s8 unk17c;
    u8 unk17d[0x3];
    u8 unk180[0x41];
    s8 unk1bd;
    u8 unk1be[0x16];
    u8 unk1d4[0x41];
    s8 unk211;
    u8 unk212[0x16];
    u8 unk228[0x41];
    s8 unk265;
    u8 unk266[0x1A];
    u8 unk280[0x41];
    s8 unk2bd;
    u8 unk2be[0x96];
    u8 unk350[0x41];
    s8 unk38d;
    u8 unk38e[0x96];
    s32 unk420;
    u8 unk424[0xB58];
    u8 unkf50[0x41];
    s8 unkf8d;
    u8 unkf8e[0x93];
    s8 unk1025;
};

struct Battle227580Object
{
    u8 unk00[0x41];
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

    if (func_00495E90(self->unkf0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 88.0f) == 0)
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

    if (func_0043AFF0(self->unk180, 16.0f, 16.0f, 0.0f, 0.0f) == 0)
    {
        return 0;
    }

    func_00496760(self, self->unk180);
    void* row = self->unk424;
    s32 index = 0;

    do
    {
        if (lib_item_code_init_rectangle((LibItemCodeWidget*)row, 28.0f, 0.0f, 0.0f, 24.0f, 0, 0, 0) == 0)
        {
            return 0;
        }

        func_00496760(self, row);
        index++;
        row = (u8*)row + 0x108;
    } while (index < 0xB);

    if (func_0043AF90(self->unk1d4, 1) == 0)
    {
        return 0;
    }

    func_00496760(self, self->unk1d4);

    if (func_00420FC0(self->unk350, 0.0f, 0.0f, 0.0f, 2.25f) == 0)
    {
        return 0;
    }

    func_00496760(self, self->unk350);

    if (func_0043EF00(self->unk228, 0.0f, 16.0f, 0.0f, 100.0f, 0.0f) == 0)
    {
        return 0;
    }

    func_00496760(self, self->unk228);

    if (func_00462DA0(self->unkf50, 0, 0, 0, 0, 0, 0.0f, 0.0f) == 0)
    {
        return 0;
    }

    func_00496760(self, self->unkf50);

    if (func_004628F0(self->unk280, 0.0f, 0.0f) == 0)
    {
        return 0;
    }

    func_00496760(self, self->unk280);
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
