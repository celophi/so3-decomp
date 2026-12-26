#include "overlays/3253-00/interface/equipment_list.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/interface/battle_camp.h"
#include "overlays/3253-00/interface/factor_tooltip.h"

class Battle2301D0Object3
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

    u8 unk14[0xB7];
    s8 unkcb;
    u8 unkcc[0x24];
    u8 unkf0[0x8C];
    u8 unk178;
    u8 unk179[0x287];
    s32 unk3e8;
    u8 unk3ec[0x8];
    s32 unk3f4;
    s32 unk3f8;
    u8 unk3fc[0x6];
    s8 unk402;
    u8 unk403[0x5];
    u8 unk408;
    u8 unk409[0x1B];
    BattleMenuWindows* unk420;
    u8 unk424[0x99C];
    u8 unkda0;
};

struct Battle2301D0Object
{
    u8 unk00[0xCB];
    s8 unkcb;
    u8 unkcc[0x944];
    s32 unk9ec;
};

class Battle2301D0Object2
{
public:
    u8 unk00[0x338];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual s32 func_slot14();
};

/** @brief Run the list of equipped items: move the selection, show the factors of the selected item and report a choice or a cancel. */
void BattleEquipmentList::update_state()
{
    Battle2301D0Object3* self = (Battle2301D0Object3*)this;
    Battle223F20Object2 factors;

    if (self->unk408 != 0)
    {
        self->func_slotCC(self->unk3f4);
        self->unk408 = 0;
    }

    u8 step = self->unkda0;

    if (step == 0)
    {
        return;
    }

    switch (step)
    {
    case 1:
        Battle2301D0Object* empty_tooltip = (Battle2301D0Object*)self->unk420->factor_tooltip;
        empty_tooltip->unk9ec = 0;
        empty_tooltip->unkcb = 0;
        self->unk178 = 1;
        self->unkda0++;
        break;
    case 2:
        if (is_equal(self->unk178, 0))
        {
            set_equipment_list_visible((Battle230540Object*)self, 1);
            func_00419550(self->unkf0, 0, 0, self->unk3e8);
            self->unkda0++;
        }

        break;
    case 3:
        if (func_00419230(self->unkf0) != 0)
        {
            s32 input = func_004190C0(self->unkf0);

            if (input > 0)
            {
                self->unk420->pending_sound = 1;
                self->unkda0 = 0;
            }
            else if (input < 0)
            {
                self->unk420->pending_sound = 2;
                self->unkda0 = 0;
            }

            if (input != 0)
            {
                self->unkda0 = 0;
                return;
            }

            if (((Battle2301D0Object2*)self->unkf0)->func_slot14() == 0)
            {
                get_equipped_factor_texts((Battle223F20Object5*)self->unk420, &factors, self->unk3f8 - 1);
                show_factor_tooltip((BattleFactorTooltip*)(Battle2301D0Object*)self->unk420->factor_tooltip, (Battle226F00Object8*)&factors, 36.0f,
                                    179.0f + 41.0f * self->unk402, 18.0f);
            }
            else
            {
                Battle2301D0Object* closed_tooltip = (Battle2301D0Object*)self->unk420->factor_tooltip;
                closed_tooltip->unk9ec = 0;
                closed_tooltip->unkcb = 0;
            }
        }

        func_004193C0(self->unkf0);
        break;
    case 4:
        set_equipment_list_visible((Battle230540Object*)self, 0);
        Battle2301D0Object* tooltip = (Battle2301D0Object*)self->unk420->factor_tooltip;
        tooltip->unk9ec = 0;
        tooltip->unkcb = 0;
        self->unk178 = 5;
        self->unkda0++;
        break;
    case 5:
        if (is_equal(self->unk178, 0))
        {
            self->unkda0 = 0;
            self->unkcb = 0;
        }

        break;
    }
}

/**
 * @brief Read the width of the selected item's name.
 * @return Width.
 */
float BattleEquipmentList::get_selected_width()
{
    return item_names[cursor_cell].width;
}

struct Battle230440Object
{
    u8 unk00[0x40];
    s8 unk3c;
    u8 unk3d[0x43];
    float unk80;
    u8 unk84[0x6C];
    float unkf0;
    u8 unkf4[0x20];
    float unk114;
};

struct Battle230440Object5
{
    s16 unk00;
};

struct Battle230440Object4
{
    u8 unk00[0x1378];
    s32 unk1378;
    u8 unk137c[0xA];
    Battle230440Object5 unk1386[1];
};

/**
 * @brief Set a number that messages can refer to.
 * @param runtime Runtime that holds the message numbers.
 * @param index Index of the number.
 * @param value New value.
 */
static inline void set_message_number(FieldRuntime* runtime, u32 index, s16 value)
{
    runtime->message_arguments[index] = value;
}

/**
 * @brief Write the names of the four equipped items and narrow the long ones.
 * @param index First row shown.
 */
void BattleEquipmentList::refresh_rows(s32 index)
{
    s32 texts = ((Battle230440Object4*)windows)->unk1378;
    Battle230440Object* name = (Battle230440Object*)item_names;

    for (s32 i = 0; i < 4; i++, index++, name++)
    {
        s32 item = ((Battle230440Object4*)windows)->unk1386[index].unk00;
        s32 text;

        if (item != 0)
        {
            set_message_number(g_field_runtime, i + 0x1C, item);
            text = i + 0xA4B;
        }
        else
        {
            text = 0xA4F;
        }

        func_004C67C0(name, texts, text);
        float scale = name->unkf0;

        if (!(scale <= 304.0f))
        {
            name->unk80 = 304.0f / scale;
            scale = 304.0f;
            name->unk3c = 1;
        }

        name->unk114 = scale;
    }
}

struct Battle230540Object
{
    u8 unk00[0x2D1];
    s8 unk2bd;
    u8 unk2be[0xD7];
    s8 unk38d;
    u8 unk38e[0xDB];
    s8 unk461;
    u8 unk462[0x117];
    s8 unk575;
    u8 unk576[0x117];
    s8 unk689;
    u8 unk68a[0x117];
    s8 unk79d;
    u8 unk79e[0x117];
    s8 unk8b1;
    u8 unk8b2[0x11B];
    s8 unk9c9;
    u8 unk9ca[0x11B];
    s8 unkae1;
    u8 unkae2[0x11B];
    s8 unkbf9;
    u8 unkbfa[0x11B];
    s8 unkd11;
};

/**
 * @brief Show or hide the equipment list with all of its labels, names and images.
 * @param self Equipment list.
 * @param is_visible Nonzero to show the list.
 */
void set_equipment_list_visible(Battle230540Object* self, s8 is_visible)
{
    self->unkd11 = is_visible;
    self->unk8b1 = is_visible;
    self->unk9c9 = is_visible;
    self->unkae1 = is_visible;
    self->unkbf9 = is_visible;
    self->unk38d = is_visible;
    self->unk461 = is_visible;
    self->unk575 = is_visible;
    self->unk689 = is_visible;
    self->unk79d = is_visible;
    self->unk2bd = is_visible;
}

struct Battle230570Object3
{
    u8 unk00[0x8E];
    s16 unk8c;
    u8 unk8e[0x3B];
    s8 unkcb;
    u8 unkcc[0x24];
    u8 unkf0[0x90];
    s8 unk17c;
    u8 unk17d[0x10F];
    u8 unk280[0xD8];
    u8 unk350[0xD8];
    BattleMenuWindows* unk420;
    u8 unk424[0x460];
    u8 unk874[0x470];
    u8 unkcd4[204];
    s8 unkda0;
};

struct Battle230570Object
{
    u8 unk00[0x1C];
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    u8 unk28[0x14];
    s8 unk3c;
    u8 unk3d[0xDB];
};

struct Battle230570Object2
{
    u8 unk00[0x40];
    s8 unk3c;
    u8 unk3d[0x43];
    s32 unk80;
    float unk84;
    u8 unk88[0xC];
    s32 unk94;
    u8 unk98[0x7C];
};

/**
 * @brief Set up the list of the four equipment slots with a label and an item name for each.
 * @param self Equipment list.
 * @param owner Owner of the menu windows.
 * @return Nonzero on success.
 */
s32 init_equipment_list(Battle230570Object3* self, BattleMenuWindows* owner)
{
    bool has_failed;
    self->unk420 = owner;
    lib_container_init((LibContainer*)self, 5, 8.0f, 124.0f, 0, 0.0f, 0);
    self->unk8c = 0x7FF5;

    if (lib_panel_init_rectangle((LibPanel*)self->unkf0, 0, 0.0f, 0.0f, 348.0f, 192.0f, 88.0f) == 0)
    {
        has_failed = 0;
    }
    else
    {
        self->unk17c = 0;
        has_failed = 1;
    }

    if (!has_failed)
    {
        return 0;
    }

    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unkf0);

    if (lib_image_widget_init((LibImageWidget*)self->unkcd4, 50, 0, 0, 0, 0, 220.0f, 180.0f) == 0)
    {
        return 0;
    }

    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unkcd4);
    Battle230570Object* name = (Battle230570Object*)self->unk874;
    s32 name_index = 0;

    do
    {
        if (((LibTextWidget*)name)->func_004C6910(0x1C) == 0)
        {
            return 0;
        }

        name->unk18 = 28.0f;
        name->unk1c = 25.0f + 41.0f * name_index;
        name->unk20 = 304.0f;
        name->unk24 = 24.0f;
        name->unk3c = 1;
        lib_container_attach_widget((LibContainer*)self, (LibWidget*)name);
        name_index++;
        name++;
    } while (name_index < 4);

    if (lib_marker_init_rectangle((LibMarker*)self->unk350, 28.0f, 49.0f, 0.0f, 2.25f) == 0)
    {
        return 0;
    }

    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unk350);
    s32 texts = self->unk420->text_slot;
    Battle230570Object2* label = (Battle230570Object2*)self->unk424;
    s32 label_index = 0;

    do
    {
        if (lib_text_init_resource_rectangle((LibTextWidget*)label, texts, label_index + 0xA50, 1, 28.0f, 12.0f + 41.0f * label_index, 0.0f, 0.0f) == 0)
        {
            return 0;
        }

        label->unk80 = 0x3F4CCCCD;
        label->unk84 = 0.5f;
        label->unk3c = 1;
        label->unk94 = 0x505080;
        label->unk3c = 1;
        lib_container_attach_widget((LibContainer*)self, (LibWidget*)label);
        label_index++;
        label++;
    } while (label_index < 4);

    if (lib_moving_widget_init_position((LibMovingWidget*)self->unk280, 28.0f, 39.0f) == 0)
    {
        return 0;
    }

    lib_container_attach_widget((LibContainer*)self, (LibWidget*)self->unk280);
    set_equipment_list_visible((Battle230540Object*)self, 0);
    ((LibWidgetAggregate*)self->unkf0)->configure_layout(4, 1, 4, 316.0f, 41.0f, 3.0f);
    self->unkda0 = 0;
    self->unkcb = 0;
    return 1;
}
