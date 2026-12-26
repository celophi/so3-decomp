#include "overlays/3253-00/interface/battle_camp.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/characters/equip_change.h"
#include "overlays/3253-00/interface/battle_kernel.h"
#include "overlays/3253-00/interface/command_list.h"
#include "overlays/3253-00/interface/equipment_list.h"
#include "overlays/3253-00/interface/factor_tooltip.h"
#include "overlays/3253-00/interface/item_list.h"
#include "overlays/3253-00/interface/tactical_skill_window.h"
#include "overlays/3253-00/interface/text_list.h"

struct Battle221A00Object2;
struct Battle221A00Object6;
class Battle221C10Object10;
struct Battle221C10Object11;
struct Battle221C10Object12;
struct Battle221C10Object13;
struct Battle221C10Object14;
struct Battle221C10Object19;
struct Battle221C10Object20;
struct Battle221C10Object21;
struct Battle221C10Object22;
struct Battle221C10Object3;
struct Battle2225D0Object11;
struct Battle2225D0Object16;
struct Battle2225D0Object17;
struct Battle2225D0Object18;
struct Battle2225D0Object19;
struct Battle2225D0Object6;
class Battle2225D0Object7;
struct Battle2225D0Object9;
struct Battle222BC0Object;
class Battle222BC0Object3;
struct Battle222BC0Object4;
struct Battle222BC0Object5;
struct Battle222BC0Object6;
struct Battle222BC0Object7;
struct Battle222BC0Object8;
struct Battle222BC0Object9;
struct Battle222F80Object;
struct Battle222F80Object3;
class Battle222F80Object4;
struct Battle222F80Object5;
struct Battle222F80Object6;
struct Battle222F80Object7;
struct Battle222F80Object8;
struct Battle222F80Object9;
struct Battle223260Object10;
struct Battle223260Object2;
class Battle223260Object3;
struct Battle223260Object5;
struct Battle223260Object6;
struct Battle223260Object7;
struct Battle223260Object8;
struct Battle223260Object9;
struct Battle223730Object;
struct Battle223730Object2;
struct Battle2238E0Object;
struct Battle2238E0Object10;
struct Battle2238E0Object11;
class Battle2238E0Object3;
struct Battle2238E0Object7;
struct Battle2238E0Object8;
struct Battle2238E0Object9;
class Battle223D70Object2;
struct Battle223D70Object3;
struct Battle223D70Object4;
struct Battle223D70Object5;
struct Battle223D70Object6;
struct Battle223D70Object7;
struct Battle223D70Object8;
struct Battle223D70Object9;
struct Battle224090Object3;
struct Battle224120Object5;
struct Battle2241D0Object;
struct Battle2241D0Object4;
struct Battle224340Object5;
struct Battle224500Object5;
struct Battle224500Object6;
struct Battle224500Object7;
struct Battle224630Object7;
struct Battle224920Object5;
struct Battle224920Object6;
struct Battle224920Object7;
struct Battle224920Object8;
struct Battle2249E0Object4;
struct Battle2249E0Object5;
struct Battle2249E0Object6;
class Battle224B50Object;
class Battle224B50Object2;
class Battle224B50Object3;
class Battle224B50Object4;
class Battle224B50Object5;
class Battle224B50Object6;
struct Battle226C00Object;
struct Battle227460Object3;
struct Battle227580Object2;
struct Battle227840Object3;
struct Battle227A40Object3;
struct Battle227B70Object3;
struct Battle227C70Object3;
struct Battle227D40Object3;
struct Battle228B60Object2;
struct Battle229210Object2;
struct Battle229380Object;
struct Battle229380Object11;
struct Battle229380Object6;
struct Battle229C30Object2;
struct Battle22A030Object;
struct Battle22A030Object2;
struct Battle22AE80Object4;
struct Battle230570Object3;
struct Battle263ED0Object14;
class Battle263ED0Object15;
struct Battle264560Object;

extern u8 D_178930[];
extern u8 D_1B60A0[8];
extern ItemCreationAllocationRecord* D_1B6578;

void func_0042EDA0(void* object0, s16 value1, s32 value2);

s32 func_0042F540(void* object0, void* object1, u16 value2);

s32 func_004302A0(void* object0);

u16 func_00414CC0(void* object0);

void func_00419880(void* object0, s32 value1, s32 value2, s32 value3, float value4, float value5, float value6);

Battle227460Object3* func_00413D30(void* object0);

s32 func_0043EF00(void* object0, float value1, float value2, float value3, float value4, float value5);

s32 func_00439F40(void* object0, float value1, float value2, float value3, float value4);

s32 func_00420FC0(void* object0, float value1, float value2, float value3, float value4);

s32 func_0043AF90(void* object0, s32 value1);

s32 func_0043AFF0(void* object0, float value1, float value2, float value3, float value4);

void func_0045F320(void* value0, void* value1, void* value2, s32 value3, float value4);

void func_004780E0(void* object0, s16 value1);

void func_004781A0(void* object0);

s32 func_00478420(void* object0, u32 value1, s32 value2, u8 value3, float value4, float value5, float value6, float value7);

void func_004623E0(void* object0, float value1, float value2, float value3);

s32 func_004628F0(void* object0, float value1, float value2);

s32 func_00495E90(void* object0, s32 value1, float value2, float value3, float value4, float value5, float value6);

s32 func_004C6910(void* object0, s32 value1);

void func_474E70(void* embedded, void* adjusted);

struct Battle221A00Object4
{
    u8 unk00[0x1338];
    Battle221A00Object2* unk1338;
    u8 unk133c[0x20];
    u32 unk135c;
    s32 unk1360;
    s32 unk1364;
    u8 unk1368[0x2A];
    u16 unk1392;
    u16 unk1394;
    u16 unk1396;
    u8 unk1398[0x9];
    s8 unk13a1;
};

struct Battle221A00Object2
{
    u8 unk00[0x900];
    s32 unk900;
    u8 unk904[0x4];
    s32 unk908;
    s32 unk90c;
    u8 unk910[0x4];
    s32 unk914;
    s32 unk918;
    s32 unk91c;
    s32 unk920;
    s32 unk924;
    s32 unk928;
    s32 unk92c;
    s32 unk930;
    s32 unk934;
    s32 unk938;
    s32 unk93c;
    s32 unk940;
    s32 unk944;
    s32 unk948;
    s32 unk94c;
    s32 unk950;
    s32 unk954;
    u8 unk958[0x44];
};

struct Battle221A00Object6Bitsf4
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle221A00Object6
{
    u8 unk00[0xC0];
    union
    {
    u8 unkf4;
    Battle221A00Object6Bitsf4 unkf4_bits;
    };
};

/**
 * @brief Read the first controller and run the page of the battle menu that is open.
 * @param self Menu windows.
 */
void update_menu_windows(Battle221A00Object4* self)
{
    if (self->unk135c != 0 && g_field_runtime->unk5fe != 0 && g_field_runtime->unk5ff != 0)
    {
        FieldRuntime* runtime = g_field_runtime;
        self->unk1392 = runtime->inputs[0].held;
        self->unk1394 = runtime->inputs[0].pressed;
        self->unk1396 = runtime->inputs[0].repeated;

        switch (self->unk135c)
        {
        case 1:
            open_command_page((Battle223D70Object4*)self);
            break;
        case 2:
            if (self->unk1360 == 0)
            {
                Battle221A00Object2* commands = self->unk1338;
                commands->unk908 = 2;
                commands->unk90c = 0;
                commands->unk914 = 0;
                commands->unk900 = 0;
                commands->unk918 = 0;
                commands->unk938 = 0;
                commands->unk91c = 0;
                commands->unk93c = 0;
                commands->unk920 = 0;
                commands->unk940 = 0;
                commands->unk924 = 0;
                commands->unk944 = 0;
                commands->unk928 = 0;
                commands->unk948 = 0;
                commands->unk92c = 0;
                commands->unk94c = 0;
                commands->unk930 = 0;
                commands->unk950 = 0;
                commands->unk934 = 0;
                commands->unk954 = 0;
                self->unk13a1 = 1;
                self->unk1360++;
            }
            else if (is_equal(self->unk1338->unk908, 0))
            {
                self->unk135c = 0;
                self->unk1360 = 0;
                ((Battle221A00Object6*)g_battle->app->kernel)->unkf4_bits.bit0 = 1;
            }

            break;
        case 3:
            update_command_page(self);
            break;
        case 4:
            update_target_view((Battle223730Object2*)self);
            break;
        case 5:
            update_symbology_page((Battle223260Object2*)self);
            break;
        case 6:
            update_tactical_page((Battle222BC0Object6*)self);
            break;
        case 7:
            update_strategy_page((Battle222F80Object6*)self);
            break;
        case 8:
            update_item_page((Battle2225D0Object6*)self);
            break;
        case 9:
            update_equipment_page((Battle221C10Object3*)self);
            break;
        }

        s32 sound = self->unk1364;

        if (sound >= 0)
        {
            func_00112FE0(D_1B6624, sound, 0, 0, 0x7F, 0x40, 0);
            self->unk1364 = -1;
        }
    }
    else
    {
        self->unk1396 = 0;
        self->unk1394 = 0;
        self->unk1392 = 0;
    }
}

struct Battle221C10Object17
{
    u16 unk00;
    u8 unk02[0x4];
};

struct Battle221C10Object3Bits139e
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle221C10Object3
{
    u8 unk00[0xE];
    Battle221C10Object17 unk0e[1];
    u8 unk14[4496];
    void* unk11a4[1];
    void* unk11a8[100];
    Battle221C10Object11* unk1338;
    Battle221C10Object13* unk133c;
    u8 unk1340[0x4];
    Battle221C10Object14* unk1344;
    Battle221C10Object12* unk1348;
    u8 unk134c[0x4];
    LibCharacterRecord* unk1350;
    LibCharacterEquipment* unk1354;
    s32 unk1358;
    s32 unk135c;
    u32 unk1360;
    u8 unk1364[0xC];
    s32 unk1370;
    s32 unk1374;
    u8 unk1378[0x6];
    s16 unk137e[4];
    s16 unk1386[4];
    u8 unk138e[0x2];
    u16 unk1390;
    u8 unk1392[0x9];
    u8 unk139b;
    u8 unk139c;
    u8 unk139d;
    union
    {
    u8 unk139e;
    Battle221C10Object3Bits139e unk139e_bits;
    };
    u8 unk139f;
    u8 unk13a0;
    u8 unk13a1[0x2];
    u8 unk13a3;
};

/** @brief One page of the status window. */
struct Battle221C10Page
{
    u8 unk00[0x15E];
    u8 unk15e;
    u8 unk15f[0x1];
};

struct Battle221C10Object11
{
    u8 unk00[0xC0];
    Battle221C10Page unkc0[6];
    s32 unk900;
    u8 unk904[0x4];
    s32 unk908;
    s32 unk90c;
    u8 unk910[0x4];
    s32 unk914;
    s32 unk918;
    s32 unk91c;
    s32 unk920;
    s32 unk924;
    s32 unk928;
    s32 unk92c;
    s32 unk930;
    s32 unk934;
    s32 unk938;
    s32 unk93c;
    s32 unk940;
    s32 unk944;
    s32 unk948;
    s32 unk94c;
    s32 unk950;
    s32 unk954;
};

struct Battle221C10Object
{
    u8 unk00[0x18];
    Battle221C10Object19* unk18;
    u8 unk1c[0x4C];
    Battle221C10Object20* unk68;
};

struct Battle221C10Object20Bits7
{
    u8 bit0 : 3;
    u8 bit3 : 3;
    u8 bit6 : 2;
};

struct Battle221C10Object20Bits8
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle221C10Object20
{
    u8 unk00;
    u8 unk01[0x6];
    union
    {
    u8 unk07;
    Battle221C10Object20Bits7 unk07_bits;
    };
    union
    {
    u8 unk08;
    Battle221C10Object20Bits8 unk08_bits;
    };
};

struct Battle221C10Object19
{
    u8 unk00[0x18];
    Battle221C10Object21* unk18;
    u8 unk1c[0x54];
    Battle221C10Object22* unk70;
};

struct Battle221C10Object22
{
    u8 unk00[0x78];
    Battle221C10Object10* unk78[1];
};

class Battle221C10Object10
{
public:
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

    virtual LibCharacterEquipment* func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual s32 func_slotB4();

    u8 unk04[0xB80];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x169];
    u8 unkce2;
};

struct Battle221C10Object14
{
    u8 unk00[0xCB];
    s8 unkcb;
    u8 unkcc[0x204];
    s8 unk2d0;
    u8 unk2d1[0x33];
    float unk304;
    u8 unk308[0x10C];
    s32 unk414;
    s32 unk418;
    u8 unk41c[0x6];
    s8 unk422;
    u8 unk423[0x1];
    s8 unk424;
    u8 unk425[0x9BB];
    s8 unkde0;
};

struct Battle221C10Object13
{
    u8 unk00[0xCB];
    s8 unkcb;
    u8 unkcc[0x348];
    s32 unk414;
    s32 unk418;
    u8 unk41c[0x6];
    s8 unk422;
    u8 unk423[0xD];
    Battle221C10Object14* unk430;
    u8 unk434[0x8];
    s8 unk43c;
    s8 unk43d;
    u8 unk43e[0x13EE];
    u8 unk182c;
    s8 unk182d;
    s8 unk182e;
};

struct Battle221C10Object12
{
    u8 unk00[0x418];
    s32 unk418;
    u8 unk41c[0x21];
    s8 unk43d;
    u8 unk43e[0xC33];
    u8 unk1071;
};

class Battle221C10Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle221C10Object21Bitsf4
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle221C10Object21
{
    u8 unk00[0xC0];
    union
    {
    u8 unkf4;
    Battle221C10Object21Bitsf4 unkf4_bits;
    };
};

struct Battle221C10Object7
{
    s16 unk00;
    s16 unk02;
    u8 unk04;
    u8 unk05[0x1];
};

struct Battle221C10Object8
{
    u8 unk00[0x2];
    u16 unk02;
    u8 unk04[0x4];
    u8 unk08;
    u8 unk09[0x3];
};

/** @brief Item tables of the save data. */
struct Battle221C10Items
{
    u8 unk00[0xEA60];
    Battle221C10Object8 unkea60[750];
};

s32 func_00100E70(u32 size, s32 line, const char* file);

/**
 * @brief Restart the status window's animation in a new state.
 * @param window Status window.
 * @param state New state.
 */
static inline void set_window_state(Battle221C10Object11* window, s32 state)
{
    window->unk908 = state;
    window->unk90c = 0;
    window->unk914 = 0;
    window->unk900 = 0;
    window->unk918 = 0;
    window->unk938 = 0;
    window->unk91c = 0;
    window->unk93c = 0;
    window->unk920 = 0;
    window->unk940 = 0;
    window->unk924 = 0;
    window->unk944 = 0;
    window->unk928 = 0;
    window->unk948 = 0;
    window->unk92c = 0;
    window->unk94c = 0;
    window->unk930 = 0;
    window->unk950 = 0;
    window->unk934 = 0;
    window->unk954 = 0;
}

/**
 * @brief Clear a list's selection.
 * @param list List window.
 */
template <class T> static inline void clear_selection(T* list)
{
    list->unk418 = -1;
    list->unk414 = -1;
    list->unk422 = -1;
}

/**
 * @brief Show the pages of the status window that a mask has set.
 * @param mask Page bits.
 * @param window Status window.
 */
static inline void show_pages(u8 mask, Battle221C10Object11* window)
{
    Battle221C10Page* page = window->unkc0;

    for (s32 i = 0; i < 6; i++, page++)
    {
        page->unk15e = mask & 1;
        mask >>= 1;
    }
}

/**
 * @brief Return the selected battle member.
 * @param index Member index.
 * @return Battle member.
 */
static inline Battle221C10Object10* member_at(s32 index)
{
    return ((Battle221C10Object*)g_battle)->unk18->unk70->unk78[index];
}

/**
 * @brief Store an equipped item after validating the equipment checksum.
 * @param equipment Character equipment record.
 * @param slot Slot index.
 * @param item_id Item ID.
 */
static inline void store_equipment_item(LibCharacterEquipment* equipment, s32 slot, s16 item_id)
{
    if (equipment->equipment_checksum != (equipment->checksum_salt ^ ((equipment->encoded_equipment_ids[1] + equipment->encoded_equipment_ids[2]) ^
                                                                      (equipment->encoded_equipment_ids[3] + equipment->encoded_equipment_ids[0]))))
    {
        return;
    }

    if (slot < 0)
    {
        return;
    }

    if (slot > (equipment->encoded_slot_limit ^ 0x7E93))
    {
        return;
    }

    equipment->encoded_equipment_ids[slot] = item_id ^ 0x7E93;
    equipment->equipment_checksum = equipment->checksum_salt ^ ((equipment->encoded_equipment_ids[1] + equipment->encoded_equipment_ids[2]) ^
                                                                (equipment->encoded_equipment_ids[3] + equipment->encoded_equipment_ids[0]));
}

/**
 * @brief Close the item list.
 * @param list Item list.
 */
static inline void close_items(Battle221C10Object12* list)
{
    list->unk1071 = 4;
    list->unk43d = 0;
}

/**
 * @brief Close the kind list.
 * @param list Kind list.
 */
static inline void close_kinds(Battle221C10Object13* list)
{
    list->unk43d = 0;
    list->unk182c = 4;
}

/**
 * @brief Make the equipment list opaque.
 * @param list Equipment list.
 */
static inline void show_equipment(Battle221C10Object14* list)
{
    list->unk304 = 128.0f;
    list->unk2d0 = 1;
}

/**
 * @brief Return to the equipment list.
 * @param list Equipment list.
 */
static inline void resume_equipment(Battle221C10Object14* list)
{
    list->unkde0 = 3;
    clear_selection(list);
}

/**
 * @brief Run the equipment page: choose a slot, an item type and an item, then equip what was changed.
 * @param self Menu windows.
 */
void update_equipment_page(Battle221C10Object3* self)
{
    void* items[100];

    switch (self->unk1360)
    {
    case 0:
    {
        self->unk1358 = 5;
        set_window_state(self->unk1338, 5);
        self->unk139c = ((Battle221C10Object*)g_battle)->unk68->unk00;
        Battle221C10Object10* member = member_at(self->unk139c);
        self->unk1350 = member->unkb84;
        self->unk1354 = member->func_slotA0();
        self->unk139d = member->unkce2;
        self->unk139e = self->unk139b | self->unk139d;

        for (s32 i = 0; i < 4; i++)
        {
            self->unk137e[i] = self->unk1386[i] = equipment_item_id(self->unk1354, i);
        }

        Battle221C10Object14* list = self->unk1344;
        list->unkde0 = 1;
        list->unkcb = 1;
        clear_selection(list);
        self->unk1360++;
        break;
    }
    case 1:
        if (is_equal(self->unk133c->unk182c, 0) && is_equal(self->unk1348->unk1071, 0))
        {
            if (self->unk1344->unk418 == 0 || self->unk13a3 != 0)
            {
                self->unk13a0 = 0;

                for (s32 i = 0; i < 4; i++)
                {
                    if (self->unk1386[i] != self->unk137e[i])
                    {
                        store_equipment_item(self->unk1354, i, self->unk1386[i]);
                        self->unk13a0 = 1;
                    }
                }

                if (self->unk13a0 != 0)
                {
                    func_003F9EF0(self->unk1350, self->unk1354, 0, -1);
                    Battle221C10Object10* member;
                    Battle221C10Object4* equipment_change = (Battle221C10Object4*)func_00100E70(0x30, 1437, D_3E0BB8);

                    if (equipment_change != 0)
                    {
                        equipment_change = (Battle221C10Object4*)construct_equipment_change((Battle264560Object*)equipment_change);
                    }

                    if (equipment_change != 0)
                    {
                        member = ((Battle221C10Object*)g_battle)->unk18->unk70->unk78[((Battle221C10Object*)g_battle)->unk68->unk00];

                        if (start_equipment_change((Battle263ED0Object14*)equipment_change, (Battle263ED0Object15*)member) != 0)
                        {
                            g_update_list->append_node(equipment_change, -1);
                        }
                        else
                        {
                            equipment_change->func_slot10();
                        }

                        self->unk139b |= 4;
                        self->unk139e |= 4;

                        if (member->func_slotB4() == 0)
                        {
                            self->unk139e |= 8;
                        }
                        else
                        {
                            self->unk139e &= ~8;
                        }

                        show_pages(self->unk139e, self->unk1338);
                    }
                }

                self->unk1344->unkde0 = 4;
                set_window_state(self->unk1338, 4);
                self->unk1360++;
            }
            else if (self->unk1344->unk418 > 0)
            {
                self->unk139f = self->unk1344->unk418 - 1;
                self->unk1360 += 2;
            }
        }

        break;
    case 2:
        if ((self->unk13a0 == 0 || ((Battle221C10Object*)g_battle)->unk68->unk08_bits.bit6 == 0) && is_equal(self->unk1338->unk908, 0))
        {
            self->unk135c = 3;
            self->unk1360 = 0;
            ((Battle221C10Object*)g_battle)->unk18->unk18->unkf4_bits.bit0 = 1;
        }

        break;
    case 3:
    {
        self->unk1370 = 0;
        u8 category = self->unk139f < 3 ? self->unk139f : 2;
        u8 user_mask = 1 << (lib_character_id(self->unk1350) - 1);
        const ItemCreationCategoryDefinition* definition = D_1B6570;
        Battle221C10Object7* entry = (Battle221C10Object7*)self->unk14;
        const Battle221C10Object8* stack = ((Battle221C10Items*)D_1B6578)->unkea60;

        for (s32 i = 0; i < 750; i++, definition++, stack++)
        {
            if (stack->unk08 > 0 && definition->category == category && definition->equipment_mask & user_mask)
            {
                entry->unk00 = stack->unk02 + 1;
                entry->unk02 = D_1B6570[stack->unk02].sort_order;
                entry->unk04 = stack->unk08;
                entry++;
                self->unk1370++;
            }
        }

        sort_item_types((Battle224120Object5*)self);
        Battle221C10Object13* list = self->unk133c;
        list->unk430 = self->unk1344;
        list->unk43c = 1;
        list->unk182d = 0;
        list->unk182e = 0;
        list->unk182c = 1;
        list->unkcb = 1;
        clear_selection(list);
        self->unk1360++;
        break;
    }
    case 4:
    {
        s32 choice;
        Battle221C10Object13* list = self->unk133c;
        choice = list->unk418;

        if (choice == 0 || self->unk13a3 != 0)
        {
            list->unk43d = 1;
            list->unk182c = 4;
            self->unk1360++;
        }
        else if (choice > 0)
        {
            self->unk1390 = self->unk0e[choice].unk00;
            self->unk1360 += 2;
        }

        break;
    }
    case 5:
        if (is_equal(self->unk133c->unk182c, 0))
        {
            Battle221C10Object14* list = self->unk1344;
            list->unkde0 = 3;
            clear_selection(list);
            self->unk1360 = 1;
        }

        break;
    case 6:
    {
        s32 found = func_0042F540(((Battle221C10Items*)D_1B6578), items, self->unk1390);
        s32 count = 0;
        void** entry = self->unk11a8;

        for (s32 i = 0; i < found; i++)
        {
            *entry++ = items[i];
            count++;
        }

        self->unk1374 = count;
        sort_item_records((Battle224090Object3*)self);
        open_item_list((Battle226C00Object*)self->unk1348, self->unk133c, 1, self->unk1390, self->unk1374, 1);
        self->unk1360++;
        break;
    }
    case 7:
    {
        Battle221C10Object12* list = self->unk1348;
        s32 choice = list->unk418;

        if (choice == 0 || self->unk13a3 != 0)
        {
            list->unk1071 = 4;
            list->unk43d = 1;
            self->unk1360++;
        }
        else if (choice > 0)
        {
            if (self->unk1386[self->unk139f] != 0)
            {
                func_0042EDA0(((Battle221C10Items*)D_1B6578), self->unk1386[self->unk139f], 0);
            }

            s16 item = func_004302A0(self->unk11a4[choice]);
            self->unk1386[self->unk139f] = item;
            func_0042EDA0(((Battle221C10Items*)D_1B6578), item, lib_character_id(self->unk1350));
            close_items(self->unk1348);
            close_kinds(self->unk133c);
            show_equipment(self->unk1344);
            self->unk1344->unk424 = 1;
            resume_equipment(self->unk1344);
            self->unk1360 = 1;
        }

        break;
    }
    case 8:
        if (is_equal(self->unk1348->unk1071, 0))
        {
            Battle221C10Object13* list = self->unk133c;
            list->unk182c = 3;
            clear_selection(list);
            self->unk1360 = 4;
        }

        break;
    default:
        break;
    }
}

struct Battle2225D0Object13
{
    u16 unk00;
    u8 unk02[0x4];
};

struct Battle2225D0Object6
{
    u8 unk00[0xE];
    Battle2225D0Object13 unk0e[1];
    u8 unk14[4496];
    s32 unk11a4[1];
    Battle2225D0Object11* unk11a8[100];
    Battle221C10Object11* unk1338;
    Battle2225D0Object9* unk133c;
    u8 unk1340[0x8];
    Battle221C10Object12* unk1348;
    u8 unk134c[0x4];
    s32 unk1350;
    s32 unk1354;
    s32 unk1358;
    s32 unk135c;
    u32 unk1360;
    u8 unk1364[0xC];
    s32 unk1370;
    s32 unk1374;
    u8 unk1378[0x4];
    s16 unk137c;
    u8 unk137e[0x10];
    u16 unk138e;
    u8 unk1390[0xB];
    u8 unk139b;
    u8 unk139c;
    u8 unk139d;
    s8 unk139e;
    u8 unk139f[0x2];
    s8 unk13a1;
    u8 unk13a2[0x1];
    u8 unk13a3;
};

struct Battle2225D0Object
{
    s16 unk00;
    s16 unk02;
    u8 unk04;
    u8 unk05[0x1];
};

struct Battle2225D0Object14
{
    u8 unk00[0x2];
    u16 unk02;
    u8 unk04[0x6];
    u8 unk0a;
    u8 unk0b;
};

struct Battle2225D0Object2
{
    u8 unk00[0xEA60];
    Battle2225D0Object14 unkea60[750];
};

struct Battle2225D0Object4
{
    u8 unk00[0x18];
    Battle2225D0Object16* unk18;
    u8 unk1c[0x4C];
    Battle2225D0Object17* unk68;
};

struct Battle2225D0Object17Bits7
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle2225D0Object17
{
    u8 unk00;
    u8 unk01[0x6];
    union
    {
    u8 unk07;
    Battle2225D0Object17Bits7 unk07_bits;
    };
};

struct Battle2225D0Object16
{
    u8 unk00[0x18];
    Battle2225D0Object18* unk18;
    u8 unk1c[0x54];
    Battle2225D0Object19* unk70;
};

struct Battle2225D0Object19
{
    u8 unk00[0x78];
    Battle2225D0Object7* unk78[1];
};

class Battle2225D0Object7
{
public:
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

    virtual s32 func_slotA0();

    u8 unk04[0xB80];
    s32 unkb84;
    u8 unkb88[0x169];
    u8 unkcf1;
};

struct Battle2225D0Object9
{
    u8 unk00[0xCB];
    s8 unkcb;
    u8 unkcc[0x348];
    s32 unk414;
    s32 unk418;
    u8 unk41c[0x6];
    s8 unk422;
    u8 unk423[0xD];
    s32 unk430;
    u8 unk434[0x8];
    s8 unk43c;
    s8 unk43d;
    u8 unk43e[0x13EE];
    u8 unk182c;
    s8 unk182d;
    s8 unk182e;
};

struct Battle2225D0Object11Bitsc
{
    u16 bit0 : 7;
    u16 bit7 : 4;
    u16 bit11 : 2;
    u16 bit13 : 1;
    u16 bit14 : 2;
};

struct Battle2225D0Object11
{
    u8 unk00[0xC];
    union
    {
    u16 unk0c;
    Battle2225D0Object11Bitsc unk0c_bits;
    };
};

struct Battle2225D0Object18Bitsf4
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle2225D0Object18
{
    u8 unk00[0xC0];
    union
    {
    u8 unkf4;
    Battle2225D0Object18Bitsf4 unkf4_bits;
    };
};

/**
 * @brief Open the kind list.
 * @param list Kind list.
 * @param again Whether the list is opened again.
 */
static inline void open_kinds(Battle2225D0Object9* list, s32 again)
{
    list->unk430 = 0;
    list->unk43c = 0;
    list->unk182d = 0;
    list->unk182e = again;
    list->unk182c = 1;
    list->unkcb = 1;
    clear_selection(list);
}

/**
 * @brief Close the kind list.
 * @param list Kind list.
 */
static inline void close_kinds(Battle2225D0Object9* list)
{
    list->unk43d = 0;
    list->unk182c = 4;
}

/**
 * @brief Run the item page: choose an item type and an item, then the target to use it on.
 * @param self Menu windows.
 */
void update_item_page(Battle2225D0Object6* self)
{
    Battle2225D0Object11* items[100];

    switch (self->unk1360)
    {
    case 0:
    {
        self->unk1358 = 4;
        self->unk1370 = 0;
        Battle2225D0Object* entry = (Battle2225D0Object*)self->unk14;
        const Battle2225D0Object14* stack = ((Battle2225D0Object2*)D_1B6578)->unkea60;

        for (s32 i = 0; i < 750; i++, stack++)
        {
            if (stack->unk0a > 0)
            {
                entry->unk00 = stack->unk02 + 1;
                entry->unk02 = D_1B6570[stack->unk02].sort_order;
                entry->unk04 = stack->unk0a;
                entry++;
                self->unk1370++;
            }
        }

        sort_item_types((Battle224120Object5*)self);
        set_window_state(self->unk1338, 5);
        self->unk139c = ((Battle2225D0Object4*)g_battle)->unk68->unk00;
        Battle2225D0Object7* member = ((Battle2225D0Object4*)g_battle)->unk18->unk70->unk78[self->unk139c];
        self->unk1350 = member->unkb84;
        self->unk1354 = member->func_slotA0();
        self->unk139d = member->unkcf1;
        self->unk139e = self->unk139b | self->unk139d;
        open_kinds(self->unk133c, 0);
        ((Battle2225D0Object4*)g_battle)->unk68->unk07_bits.bit7 = 1;
        self->unk1360++;
        break;
    }
    case 1:
    {
        s32 choice;
        Battle2225D0Object9* list = self->unk133c;
        choice = list->unk418;

        if (choice == 0 || self->unk13a3 != 0)
        {
            close_kinds(list);
            ((Battle2225D0Object4*)g_battle)->unk68->unk07_bits.bit7 = 0;
            set_window_state(self->unk1338, 4);
            self->unk1360++;
        }
        else if (choice > 0)
        {
            self->unk138e = self->unk0e[choice].unk00;
            s32 found = func_0042F540(((Battle2225D0Object2*)D_1B6578), items, self->unk138e);
            s32 count = 0;
            Battle2225D0Object11** entry = self->unk11a8;

            for (s32 i = 0; i < found; i++)
            {
                Battle2225D0Object11* item = items[i];

                if (item->unk0c_bits.bit13 && !(item->unk0c_bits.bit7 & 0xFF))
                {
                    *entry++ = item;
                    count++;
                }
            }

            self->unk1374 = count;
            sort_item_records((Battle224090Object3*)self);
            open_item_list((Battle226C00Object*)self->unk1348, self->unk133c, 1, self->unk138e, self->unk1374, 0);
            self->unk1360 = 3;
        }

        break;
    }
    case 2:
        if (is_equal(self->unk1338->unk908, 0))
        {
            self->unk135c = 3;
            self->unk1360 = 0;
            ((Battle2225D0Object4*)g_battle)->unk18->unk18->unkf4_bits.bit0 = 1;
        }

        break;
    case 3:
    {
        s32 choice;
        Battle221C10Object12* list = self->unk1348;
        choice = list->unk418;

        if (choice == 0 || self->unk13a3 != 0)
        {
            list->unk1071 = 4;
            list->unk43d = 1;
            self->unk1360++;
        }
        else if (choice > 0)
        {
            self->unk137c = func_004302A0((void*)self->unk11a4[choice]);
            start_item_target_selection((Battle21E2C0Object*)(((Battle2225D0Object4*)g_battle)->unk18->unk18), self->unk137c);
            close_items(self->unk1348);
            close_kinds(self->unk133c);
            ((Battle2225D0Object4*)g_battle)->unk68->unk07_bits.bit7 = 0;
            self->unk1360 = 5;
        }

        break;
    }
    case 4:
        if (is_equal(self->unk1348->unk1071, 0))
        {
            Battle2225D0Object9* list = self->unk133c;
            list->unk182c = 3;
            clear_selection(list);
            self->unk1360 = 1;
        }

        break;
    case 5:
    {
        Battle2225D0Object9* list = self->unk133c;

        if (is_equal(list->unk182c, 0) && is_equal(self->unk1348->unk1071, 0) &&
            is_different(((Battle2225D0Object4*)g_battle)->unk18->unk18->unkf4_bits.bit1, 1))
        {
            if (((Battle2225D0Object4*)g_battle)->unk18->unk18->unkf4_bits.bit2 == 0)
            {
                open_kinds(list, 1);
                open_item_list((Battle226C00Object*)self->unk1348, self->unk133c, 0, self->unk138e, self->unk1374, 0);
                ((Battle2225D0Object4*)g_battle)->unk68->unk07_bits.bit7 = 1;
                self->unk1360 = 3;
            }
            else
            {
                self->unk13a1 = 1;
                self->unk135c = 0;
                self->unk1360 = 0;
                ((Battle2225D0Object4*)g_battle)->unk18->unk18->unkf4_bits.bit0 = 1;
            }
        }

        break;
    }
    default:
        break;
    }
}

struct Battle222BC0Object6
{
    u8 unk00[0x1338];
    Battle222BC0Object* unk1338;
    u8 unk133c[0x4];
    Battle222BC0Object4* unk1340;
    u8 unk1344[0xC];
    s32 unk1350;
    s32 unk1354;
    s32 unk1358;
    s32 unk135c;
    s32 unk1360;
    u8 unk1364[0x8];
    s32 unk136c;
    u8 unk1370[0x2B];
    u8 unk139b;
    u8 unk139c;
    u8 unk139d;
    s8 unk139e;
    u8 unk139f[0x2];
    s8 unk13a1;
    u8 unk13a2[0x1];
    u8 unk13a3;
};

struct Battle222BC0Object
{
    u8 unk00[0x900];
    s32 unk948;
    u8 unk94c[0x4];
    s32 unk950;
    s32 unk954;
    u8 unk958[0x4];
    s32 unk95c;
    s32 unk960;
    s32 unk964;
    s32 unk968;
    s32 unk96c;
    s32 unk970;
    s32 unk974;
    s32 unk978;
    s32 unk97c;
    s32 unk980;
    s32 unk984;
    s32 unk988;
    s32 unk98c;
    s32 unk990;
    s32 unk994;
    s32 unk998;
    s32 unk99c;
};

struct Battle222BC0Object2
{
    u8 unk00[0x18];
    Battle222BC0Object7* unk18;
    u8 unk1c[0x4C];
    Battle222BC0Object8* unk68;

    Battle222BC0Object8* get_unk68() const
    {
    return unk68;
    }
};

struct Battle222BC0Object8Bits8
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle222BC0Object8
{
    u8 unk00;
    u8 unk01[0x7];
    union
    {
    u8 unk08;
    Battle222BC0Object8Bits8 unk08_bits;
    };
};

struct Battle222BC0Object7
{
    u8 unk00[0x18];
    Battle222BC0Object5* unk18;
    u8 unk1c[0x54];
    Battle222BC0Object9* unk70;
};

struct Battle222BC0Object9
{
    u8 unk00[0x78];
    Battle222BC0Object3* unk78[1];
};

class Battle222BC0Object3
{
public:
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

    virtual s32 func_slotA0(s32 value0);

    u8 unk04[0xB80];
    s32 unkb84;
    u8 unkb88[0x169];
    u8 unkce2;
};

struct Battle222BC0Object4
{
    u8 unk00[0xCB];
    s8 unkcb;
    u8 unkcc[0x1550];
    s32 unk15c8;
    u8 unk15cc[0x8];
    s32 unk15d4;
};

struct Battle222BC0Object5Bitsf4
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle222BC0Object5
{
    u8 unk00[0x84];
    s32 unkb0;
    u8 unkb4[0x20];
    s32 unkdc;
    s32 unke0;
    u8 unke4[0x10];
    union
    {
    u8 unkf4;
    Battle222BC0Object5Bitsf4 unkf4_bits;
    };
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Run the page of the tactical skills. Taunt closes the menu, Scan Enemy first asks for a target.
 * @param self Menu windows.
 */
void update_tactical_page(Battle222BC0Object6* self)
{
    s32 page_step = self->unk1360;

    switch (page_step)
    {
    case 0:
        self->unk1358 = 2;
        Battle222BC0Object* commands = self->unk1338;
        commands->unk950 = 5;
        commands->unk954 = 0;
        commands->unk95c = 0;
        commands->unk948 = 0;
        commands->unk960 = 0;
        commands->unk980 = 0;
        commands->unk964 = 0;
        commands->unk984 = 0;
        commands->unk968 = 0;
        commands->unk988 = 0;
        commands->unk96c = 0;
        commands->unk98c = 0;
        commands->unk970 = 0;
        commands->unk990 = 0;
        commands->unk974 = 0;
        commands->unk994 = 0;
        commands->unk978 = 0;
        commands->unk998 = 0;
        commands->unk97c = 0;
        commands->unk99c = 0;
        self->unk139c = ((Battle222BC0Object2*)g_battle)->unk68->unk00;
        Battle222BC0Object3* member = ((Battle222BC0Object2*)g_battle)->unk18->unk70->unk78[self->unk139c];
        self->unk1350 = member->unkb84;
        self->unk1354 = member->func_slotA0(page_step);
        self->unk139d = member->unkce2;
        self->unk139e = self->unk139b | self->unk139d;
        Battle222BC0Object4* window = self->unk1340;
        window->unk15c8 = 1;
        window->unkcb = 1;
        ((Battle222BC0Object2*)g_battle)->unk68->unk08_bits.bit7 = 1;
        self->unk1360++;
        break;
    case 1:
        if (self->unk1340->unk15c8 != 5)
        {
            break;
        }

        ((Battle222BC0Object2*)g_battle)->unk68->unk08_bits.bit7 = 0;
        s32 choice = self->unk1340->unk15d4;
        self->unk136c = choice;

        if (choice == 0)
        {
            self->unk13a1 = 1;
            self->unk135c = 0;
            self->unk1360 = 0;
            ((Battle222BC0Object2*)g_battle)->unk18->unk18->unkf4_bits.bit0 = 1;
            break;
        }

        if (choice == 1)
        {
            Battle222BC0Object5* kernel = ((Battle222BC0Object2*)g_battle)->unk18->unk18;
            kernel->unkf4_bits.bit1 = 1;
            kernel->unkdc = 1;
            kernel->unke0 = 6;
            kernel->unkb0 = 0;
            self->unk1360++;
            break;
        }

        if (choice < 0 || self->unk13a3 != 0)
        {
            Battle222BC0Object* closing_commands = self->unk1338;
            closing_commands->unk950 = 4;
            closing_commands->unk954 = 0;
            closing_commands->unk95c = 0;
            closing_commands->unk948 = 0;
            closing_commands->unk960 = 0;
            closing_commands->unk980 = 0;
            closing_commands->unk964 = 0;
            closing_commands->unk984 = 0;
            closing_commands->unk968 = 0;
            closing_commands->unk988 = 0;
            closing_commands->unk96c = 0;
            closing_commands->unk98c = 0;
            closing_commands->unk970 = 0;
            closing_commands->unk990 = 0;
            closing_commands->unk974 = 0;
            closing_commands->unk994 = 0;
            closing_commands->unk978 = 0;
            closing_commands->unk998 = 0;
            closing_commands->unk97c = 0;
            closing_commands->unk99c = 0;
            self->unk1360 = 3;
            break;
        }

        break;
    case 2:
        if (self->unk1340->unk15c8 == 0)
        {
            if (is_different(((Battle222BC0Object2*)g_battle)->unk18->unk18->unkf4_bits.bit1, 1))
            {
                if (((Battle222BC0Object2*)g_battle)->unk18->unk18->unkf4_bits.bit2 != 0)
                {
                    self->unk13a1 = 1;
                    self->unk135c = 0;
                    self->unk1360 = 0;
                    ((Battle222BC0Object2*)g_battle)->unk18->unk18->unkf4_bits.bit0 = 1;
                    return;
                }

                ((Battle222BC0Object2*)g_battle)->get_unk68()->unk08_bits.bit7 = 1;
                Battle222BC0Object4* reopened_window = self->unk1340;
                reopened_window->unk15c8 = 1;
                reopened_window->unkcb = 1;
                self->unk1360--;
                return;
            }
        }

        break;
    case 3:
        if (is_equal(self->unk1338->unk950, 0))
        {
            self->unk135c = 3;
            self->unk1360 = 0;
            ((Battle222BC0Object2*)g_battle)->unk18->unk18->unkf4_bits.bit0 = 1;
        }

        break;
    }
}
#pragma pop

struct Battle222F80Object6
{
    u8 unk00[0x1338];
    Battle222F80Object* unk1338;
    Battle222F80Object5* unk133c;
    u8 unk1340[0x10];
    s32 unk1350;
    s32 unk1354;
    s32 unk1358;
    s32 unk135c;
    s32 unk1360;
    u8 unk1364[0x37];
    u8 unk139b;
    u8 unk139c;
    u8 unk139d;
    s8 unk139e;
    u8 unk139f[0x4];
    u8 unk13a3;
};

struct Battle222F80Object
{
    u8 unk00[0x900];
    s32 unk900;
    u8 unk904[0x4];
    s32 unk908;
    s32 unk90c;
    u8 unk910[0x4];
    s32 unk914;
    s32 unk918;
    s32 unk91c;
    s32 unk920;
    s32 unk924;
    s32 unk928;
    s32 unk92c;
    s32 unk930;
    s32 unk934;
    s32 unk938;
    s32 unk93c;
    s32 unk940;
    s32 unk944;
    s32 unk948;
    s32 unk94c;
    s32 unk950;
    s32 unk954;
};

struct Battle222F80Object2
{
    u8 unk00[0x18];
    Battle222F80Object7* unk18;
    u8 unk1c[0x4C];
    Battle222F80Object8* unk68;
};

struct Battle222F80Object7
{
    u8 unk00[0x18];
    Battle222F80Object3* unk18;
    u8 unk1c[0x54];
    Battle222F80Object9* unk70;
};

struct Battle222F80Object3Bitsf4
{
    u8 bit0 : 1;
    u8 bit1 : 3;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle222F80Object3
{
    u8 unk00[0xC0];
    union
    {
    u8 unkf4;
    Battle222F80Object3Bitsf4 unkf4_bits;
    };
};

struct Battle222F80Object8Bits7
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle222F80Object8
{
    u8 unk00;
    u8 unk01[0x6];
    union
    {
    u8 unk07;
    Battle222F80Object8Bits7 unk07_bits;
    };
};

struct Battle222F80Object9
{
    u8 unk00[0x78];
    Battle222F80Object4* unk78[1];
};

class Battle222F80Object4
{
public:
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

    virtual s32 func_slotA0(s32 value0);

    u8 unk04[0xB80];
    s32 unkb84;
    u8 unkb88[0x169];
    u8 unkce2;
};

struct Battle222F80Object5
{
    u8 unk00[0xCB];
    s8 unkcb;
    u8 unkcc[0x348];
    s32 unk414;
    s32 unk418;
    u8 unk41c[0x6];
    s8 unk422;
    u8 unk423[0xD];
    s32 unk430;
    u8 unk434[0x8];
    s8 unk43c;
    s8 unk43d;
    u8 unk43e[0x13EE];
    s8 unk182c;
    s8 unk182d;
    s8 unk182e;
};

/**
 * @brief Run the page on which the strategy of a party member is chosen.
 * @param self Menu windows.
 */
void update_strategy_page(Battle222F80Object6* self)
{
    switch (self->unk1360)
    {
    case 0:
        self->unk1358 = 3;
        Battle222F80Object* commands = self->unk1338;
        commands->unk908 = 5;
        commands->unk90c = 0;
        commands->unk914 = 0;
        commands->unk900 = 0;
        commands->unk918 = 0;
        commands->unk938 = 0;
        commands->unk91c = 0;
        commands->unk93c = 0;
        commands->unk920 = 0;
        commands->unk940 = 0;
        commands->unk924 = 0;
        commands->unk944 = 0;
        commands->unk928 = 0;
        commands->unk948 = 0;
        commands->unk92c = 0;
        commands->unk94c = 0;
        commands->unk930 = 0;
        commands->unk950 = 0;
        commands->unk934 = 0;
        commands->unk954 = 0;
        Battle222F80Object3* kernel = ((Battle222F80Object2*)g_battle)->unk18->unk18;
        kernel->unkf4_bits.bit4 = 1;
        self->unk139c = ((Battle222F80Object2*)g_battle)->unk68->unk00;
        Battle222F80Object4* member = ((Battle222F80Object2*)g_battle)->unk18->unk70->unk78[self->unk139c];
        self->unk1350 = member->unkb84;
        self->unk1354 = member->func_slotA0((s32)kernel);
        self->unk139d = member->unkce2;
        self->unk139e = self->unk139b | self->unk139d;
        ((Battle222F80Object2*)g_battle)->unk68->unk07_bits.bit7 = 1;
        Battle222F80Object5* opened_list = self->unk133c;
        opened_list->unk430 = 0;
        opened_list->unk43c = 0;
        opened_list->unk182d = 0;
        opened_list->unk182e = 0;
        opened_list->unk182c = 1;
        opened_list->unkcb = 1;
        opened_list->unk418 = -1;
        opened_list->unk414 = -1;
        opened_list->unk422 = -1;
        self->unk1360++;
        return;
    case 1:
        Battle222F80Object5* list = self->unk133c;

        if (list->unk418 < 0)
        {
            if (self->unk13a3 != 0)
            {
                goto block_10;
            }

            return;
        }

    block_10:
        list->unk43d = 0;
        list->unk182c = 4;
        ((Battle222F80Object2*)g_battle)->unk68->unk07_bits.bit7 = 0;
        Battle222F80Object* closing_commands = self->unk1338;
        closing_commands->unk908 = 4;
        closing_commands->unk90c = 0;
        closing_commands->unk914 = 0;
        closing_commands->unk900 = 0;
        closing_commands->unk918 = 0;
        closing_commands->unk938 = 0;
        closing_commands->unk91c = 0;
        closing_commands->unk93c = 0;
        closing_commands->unk920 = 0;
        closing_commands->unk940 = 0;
        closing_commands->unk924 = 0;
        closing_commands->unk944 = 0;
        closing_commands->unk928 = 0;
        closing_commands->unk948 = 0;
        closing_commands->unk92c = 0;
        closing_commands->unk94c = 0;
        closing_commands->unk930 = 0;
        closing_commands->unk950 = 0;
        closing_commands->unk934 = 0;
        closing_commands->unk954 = 0;
        self->unk1360++;
        return;
    case 2:
        if (is_equal(self->unk1338->unk908, 0))
        {
            ((Battle222F80Object2*)g_battle)->unk18->unk18->unkf4_bits.bit4 = 0;
            self->unk135c = 3;
            self->unk1360 = 0;
            ((Battle222F80Object2*)g_battle)->unk18->unk18->unkf4_bits.bit0 = 1;
        }

        break;
    }
}

struct Battle223260Object2
{
    u8 unk00[0x1338];
    Battle221C10Object11* unk1338;
    Battle223260Object6* unk133c;
    u8 unk1340[0x10];
    Battle223260Object7* unk1350;
    void* unk1354;
    s32 unk1358;
    s32 unk135c;
    s32 unk1360;
    u8 unk1364[0x8];
    s32 unk136c;
    u8 unk1370[0x2B];
    u8 unk139b;
    u8 unk139c;
    u8 unk139d;
    s8 unk139e;
    u8 unk139f[0x2];
    s8 unk13a1;
    u8 unk13a2[0x1];
    u8 unk13a3;
};

struct Battle223260Object
{
    u8 unk00[0x18];
    Battle223260Object8* unk18;
    u8 unk1c[0x4C];
    Battle223260Object9* unk68;
};

struct Battle223260Object9Bits7
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle223260Object9
{
    u8 unk00;
    u8 unk01[0x6];
    union
    {
    u8 unk07;
    Battle223260Object9Bits7 unk07_bits;
    };
};

struct Battle223260Object8
{
    u8 unk00[0x18];
    Battle223260Object5* unk18;
    u8 unk1c[0x54];
    Battle223260Object10* unk70;
};

struct Battle223260Object10
{
    u8 unk00[0x78];
    Battle223260Object3* unk78[1];
};

class Battle223260Object3
{
public:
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

    virtual void* func_slotA0();

    u8 unk04[0xB80];
    Battle223260Object7* unkb84;
    u8 unkb88[0x169];
    u8 unkce2;
};

struct Battle223260Object6
{
    u8 unk00[0xCB];
    s8 unkcb;
    u8 unkcc[0x348];
    s32 unk414;
    s32 unk418;
    u8 unk41c[0x6];
    s8 unk422;
    u8 unk423[0xD];
    s32 unk430;
    u8 unk434[0x8];
    s8 unk43c;
    s8 unk43d;
    u8 unk43e[0x13EE];
    u8 unk182c;
    s8 unk182d;
    s8 unk182e;
};

struct Battle223260Object7
{
    s16 unk00;
};

struct Battle223260Object5Bitsf4
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle223260Object5
{
    u8 unk00[0x84];
    float unkb0;
    u8 unkb4[0x20];
    s32 unkdc;
    s32 unke0;
    u8 unke4[0x10];
    union
    {
    u8 unkf4;
    Battle223260Object5Bitsf4 unkf4_bits;
    };
};

s32 func_00408750(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4, s32* value5, s32* value6, s32 value7, float* value8, s32 value9);

/**
 * @brief Open the kind list.
 * @param list Kind list.
 * @param again Whether the list is opened again.
 */
static inline void open_kinds(Battle223260Object6* list, s32 again)
{
    list->unk430 = 0;
    list->unk43c = 0;
    list->unk182d = 1;
    list->unk182e = again;
    list->unk182c = 1;
    list->unkcb = 1;
    clear_selection(list);
}

/**
 * @brief Close the kind list.
 * @param list Kind list.
 */
static inline void close_kinds(Battle223260Object6* list)
{
    list->unk43d = 0;
    list->unk182c = 4;
}

/**
 * @brief Read the item in a slot of a character's list.
 * @param items Item list.
 * @param character_id Character.
 * @param slot Slot number.
 * @param item Receives the item.
 */
static inline void read_item(void* items, s32 character_id, s32 slot, s32* item)
{
    s32 found;
    s32 value1;
    s32 value2;
    s32 value3;
    func_004093B0(items, character_id, slot, &found, &value2, &value1, &value3, 0);

    if (found != 0x11 && item != 0)
    {
        *item = found;
    }
}

/**
 * @brief Start choosing a target.
 * @param cursor Target cursor.
 * @param kinds Kinds of targets.
 * @param range Range.
 */
static inline void start_targeting(Battle223260Object5* cursor, s32 kinds, float range)
{
    cursor->unkf4_bits.bit1 = 1;
    cursor->unkdc = 1;
    cursor->unke0 = kinds;
    cursor->unkb0 = range;
}

/**
 * @brief Run the symbology page: choose a spell, then its target.
 * @param self Menu windows.
 */
void update_symbology_page(Battle223260Object2* self)
{
    switch (self->unk1360)
    {
    case 0:
    {
        self->unk1358 = 1;
        set_window_state(self->unk1338, 5);
        self->unk139c = ((Battle223260Object*)g_battle)->unk68->unk00;
        Battle223260Object3* character = ((Battle223260Object*)g_battle)->unk18->unk70->unk78[self->unk139c];
        self->unk1350 = character->unkb84;
        self->unk1354 = character->func_slotA0();
        self->unk139d = character->unkce2;
        self->unk139e = self->unk139b | self->unk139d;
        ((Battle223260Object*)g_battle)->unk68->unk07_bits.bit7 = 1;
        open_kinds(self->unk133c, 0);
        self->unk1360++;
        break;
    }
    case 1:
    {
        s32 choice;
        Battle223260Object6* list = self->unk133c;
        choice = list->unk418;

        if (choice == 0 || self->unk13a3 != 0)
        {
            close_kinds(list);
            ((Battle223260Object*)g_battle)->unk68->unk07_bits.bit7 = 0;
            set_window_state(self->unk1338, 4);
            self->unk1360++;
        }
        else if (choice > 0)
        {
            s32 item;
            s32 shape;
            s32 side;
            float range;
            self->unk136c = choice - 1;
            read_item(self->unk1354, self->unk1350->unk00, self->unk136c, &item);
            s32 kinds = 0;
            func_00408750(item, 1, 1, 0, 0, &shape, &side, 0, &range, 0);

            if (shape == 0)
            {
                kinds |= 4;
            }
            else if (shape == 1)
            {
                kinds |= 8;
            }
            else
            {
                kinds |= 0x10;
            }

            if (side == 0)
            {
                kinds |= 1;
            }
            else
            {
                kinds |= 2;
            }

            start_targeting(((Battle223260Object*)g_battle)->unk18->unk18, kinds, range);
            close_kinds(self->unk133c);
            ((Battle223260Object*)g_battle)->unk68->unk07_bits.bit7 = 0;
            self->unk1360 = 3;
        }

        break;
    }
    case 2:
        if (is_equal(self->unk1338->unk908, 0))
        {
            self->unk135c = 3;
            self->unk1360 = 0;
            ((Battle223260Object*)g_battle)->unk18->unk18->unkf4_bits.bit0 = 1;
        }

        break;
    case 3:
        if (is_equal(self->unk133c->unk182c, 0) && is_different(((Battle223260Object*)g_battle)->unk18->unk18->unkf4_bits.bit1, 1))
        {
            if (((Battle223260Object*)g_battle)->unk18->unk18->unkf4_bits.bit2 == 0)
            {
                ((Battle223260Object*)g_battle)->unk68->unk07_bits.bit7 = 1;
                open_kinds(self->unk133c, 0);
                self->unk1360 = 1;
            }
            else
            {
                self->unk13a1 = 1;
                self->unk135c = 0;
                self->unk1360 = 0;
                ((Battle223260Object*)g_battle)->unk18->unk18->unkf4_bits.bit0 = 1;
            }
        }

        break;
    }
}

struct Battle223730Object2
{
    u8 unk00[0x1338];
    Battle223730Object* unk1338;
    u8 unk133c[0x20];
    s32 unk135c;
    s32 unk1360;
};

struct Battle223730Object
{
    u8 unk00[0x900];
    s32 unk948;
    u8 unk94c[0x4];
    s32 unk950;
    s32 unk954;
    u8 unk958[0x4];
    s32 unk95c;
    s32 unk960;
    s32 unk964;
    s32 unk968;
    s32 unk96c;
    s32 unk970;
    s32 unk974;
    s32 unk978;
    s32 unk97c;
    s32 unk980;
    s32 unk984;
    s32 unk988;
    s32 unk98c;
    s32 unk990;
    s32 unk994;
    s32 unk998;
    s32 unk99c;
};

/**
 * @brief Hide the commands and let the player look at the targets, then return to the commands.
 * @param self Menu windows.
 */
void update_target_view(Battle223730Object2* self)
{
    switch (self->unk1360)
    {
    case 0:
        Battle223730Object* commands = self->unk1338;
        commands->unk950 = 5;
        commands->unk954 = 0;
        commands->unk95c = 0;
        commands->unk948 = 0;
        commands->unk960 = 0;
        commands->unk980 = 0;
        commands->unk964 = 0;
        commands->unk984 = 0;
        commands->unk968 = 0;
        commands->unk988 = 0;
        commands->unk96c = 0;
        commands->unk98c = 0;
        commands->unk970 = 0;
        commands->unk990 = 0;
        commands->unk974 = 0;
        commands->unk994 = 0;
        commands->unk978 = 0;
        commands->unk998 = 0;
        commands->unk97c = 0;
        commands->unk99c = 0;
        BattleKernel* kernel = g_battle->app->kernel;
        kernel->unkf4_bits.is_selecting_item_target = 1;
        kernel->selection_kind = 3;
        kernel->selectable_targets = 0;
        kernel->unkb0 = 0;
        self->unk1360++;
        break;
    case 1:
        if (is_different(g_battle->app->kernel->unkf4_bits.is_selecting_item_target, 1))
        {
            Battle223730Object* closing_commands = self->unk1338;
            closing_commands->unk950 = 4;
            closing_commands->unk954 = 0;
            closing_commands->unk95c = 0;
            closing_commands->unk948 = 0;
            closing_commands->unk960 = 0;
            closing_commands->unk980 = 0;
            closing_commands->unk964 = 0;
            closing_commands->unk984 = 0;
            closing_commands->unk968 = 0;
            closing_commands->unk988 = 0;
            closing_commands->unk96c = 0;
            closing_commands->unk98c = 0;
            closing_commands->unk970 = 0;
            closing_commands->unk990 = 0;
            closing_commands->unk974 = 0;
            closing_commands->unk994 = 0;
            closing_commands->unk978 = 0;
            closing_commands->unk998 = 0;
            closing_commands->unk97c = 0;
            closing_commands->unk99c = 0;
            self->unk1360++;
        }

        break;
    case 2:
        if (is_equal(self->unk1338->unk950, 0))
        {
            self->unk135c = 3;
            self->unk1360 = 0;
            g_battle->app->kernel->unkf4_bits.can_switch_member = 1;
        }

        break;
    }
}

struct Battle2238E0Object6
{
    u8 unk00[0x1334];
    Battle2238E0Object7* unk1334;
    Battle2238E0Object* unk1338;
    u8 unk133c[0x14];
    s32 unk1350;
    s32 unk1354;
    u8 unk1358[0x4];
    s32 unk135c;
    s32 unk1360;
    s32 unk1364;
    s32 unk1368;
    u8 unk136c[0x26];
    u16 unk1392;
    u16 unk1394;
    u16 unk1396;
    u8 unk1398[0x3];
    u8 unk139b;
    u8 unk139c;
    u8 unk139d;
    u8 unk139e;
    u8 unk139f[0x3];
    s8 unk13a2;
    u8 unk13a3;
};

struct Battle2238E0Object
{
    u8 unk00[0x900];
    s32 unk948;
    u8 unk94c[0x4];
    s32 unk950;
    s32 unk954;
    u8 unk958[0x4];
    s32 unk95c;
    s32 unk960;
    s32 unk964;
    s32 unk968;
    s32 unk96c;
    s32 unk970;
    s32 unk974;
    s32 unk978;
    s32 unk97c;
    s32 unk980;
    s32 unk984;
    s32 unk988;
    s32 unk98c;
    s32 unk990;
    s32 unk994;
    s32 unk998;
    s32 unk99c;
};

struct Battle2238E0Object2
{
    u8 unk00[0x18];
    Battle2238E0Object8* unk18;
    u8 unk1c[0x4C];
    Battle2238E0Object9* unk68;
};

struct Battle2238E0Object9
{
    u8 unk00;
};

struct Battle2238E0Object8
{
    u8 unk00[0x18];
    Battle2238E0Object10* unk18;
    u8 unk1c[0x54];
    Battle2238E0Object11* unk70;
};

struct Battle2238E0Object11
{
    u8 unk00[0x78];
    Battle2238E0Object3* unk78[1];
};

class Battle2238E0Object3
{
public:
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

    virtual s32 func_slotA0(s32 value0);

    u8 unk04[0xB80];
    s32 unkb84;
    u8 unkb88[0x169];
    u8 unkce2;
};

struct Battle2238E0Object10Bitsf4
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle2238E0Object10
{
    u8 unk00[0xC0];
    union
    {
    u8 unkf4;
    Battle2238E0Object10Bitsf4 unkf4_bits;
    };
};

struct Battle2238E0Object7
{
    u8 unk00[0x5A];
    u8 unk5a;
};

/**
 * @brief Start one of the display's animations from its first frame.
 * @param target Display.
 * @param kind Animation kind.
 * @param value Value the animation runs with.
 */
static inline void start_display(Battle2238E0Object* target, s32 kind, s32 value)
{
    target->unk950 = kind;
    target->unk954 = 0;
    target->unk95c = 0;
    target->unk948 = 0;
    target->unk960 = 0;
    target->unk980 = 0;
    target->unk964 = 0;
    target->unk984 = 0;
    target->unk968 = 0;
    target->unk988 = 0;
    target->unk96c = 0;
    target->unk98c = 0;
    target->unk970 = 0;
    target->unk990 = 0;
    target->unk974 = 0;
    target->unk994 = 0;
    target->unk978 = 0;
    target->unk998 = 0;
    target->unk97c = 0;
    target->unk99c = 0;
    target->unk980 = value;
}

/**
 * @brief Let the player choose one of the six menu commands.
 * @param windows Menu windows.
 */
void update_command_page(void* windows)
{
    s32 next;
    Battle2238E0Object6* self = (Battle2238E0Object6*)windows;
    Battle2238E0Object* commands = self->unk1338;

    if (is_equal(commands->unk950, 0))
    {
        s32 controlled = ((Battle2238E0Object2*)g_battle)->unk68->unk00;

        if (self->unk139c != controlled)
        {
            self->unk139c = controlled;
            Battle2238E0Object3* member = ((Battle2238E0Object2*)g_battle)->unk18->unk70->unk78[self->unk139c];
            self->unk1350 = member->unkb84;
            self->unk1354 = member->func_slotA0(controlled);
            self->unk139d = member->unkce2;
            self->unk139e = self->unk139b | self->unk139d;
            start_display(self->unk1338, 6, self->unk139e);
            return;
        }

        if (self->unk13a3 != 0)
        {
            self->unk135c = 2;
            self->unk1360 = 0;
            ((Battle2238E0Object2*)g_battle)->unk18->unk18->unkf4_bits.bit0 = 1;
            self->unk1368 = self->unk1334->unk5a;
            self->unk13a2 = 0;
            return;
        }

        const u16* buttons = g_field_runtime->button_map->buttons;

        if (self->unk1392 & buttons[3])
        {
            self->unk135c = 4;
            self->unk1360 = 0;
            ((Battle2238E0Object2*)g_battle)->unk18->unk18->unkf4_bits.bit0 = 0;
            return;
        }

        s32 pressed = self->unk1394;

        if (pressed & buttons[0])
        {
            s32 command = self->unk1334->unk5a;

            if (self->unk139e & (1 << command))
            {
                self->unk1364 = 3;
                return;
            }

            self->unk1364 = 1;

            switch (command)
            {
            case 0:
                self->unk135c = 5;
                self->unk1360 = 0;
                ((Battle2238E0Object2*)g_battle)->unk18->unk18->unkf4_bits.bit0 = 0;
                break;
            case 1:
                self->unk135c = 8;
                self->unk1360 = 0;
                ((Battle2238E0Object2*)g_battle)->unk18->unk18->unkf4_bits.bit0 = 0;
                break;
            case 2:
                self->unk135c = 9;
                self->unk1360 = 0;
                ((Battle2238E0Object2*)g_battle)->unk18->unk18->unkf4_bits.bit0 = 0;
                break;
            case 3:
                self->unk135c = 6;
                self->unk1360 = 0;
                ((Battle2238E0Object2*)g_battle)->unk18->unk18->unkf4_bits.bit0 = 0;
                break;
            case 4:
                self->unk135c = 7;
                self->unk1360 = 0;
                ((Battle2238E0Object2*)g_battle)->unk18->unk18->unkf4_bits.bit0 = 0;
                break;
            case 5:
                self->unk135c = 2;
                self->unk1360 = 0;
                ((Battle2238E0Object2*)g_battle)->unk18->unk18->unkf4_bits.bit0 = 1;
                break;
            }

            self->unk1368 = command;
            self->unk13a2 = 1;
            return;
        }

        if (pressed & buttons[1])
        {
            self->unk1364 = 2;
            self->unk135c = 2;
            self->unk1360 = 0;
            ((Battle2238E0Object2*)g_battle)->unk18->unk18->unkf4_bits.bit0 = 1;
            self->unk1368 = self->unk1334->unk5a;
            self->unk13a2 = 0;
            return;
        }

        s32 selected = self->unk1334->unk5a;
        next = selected;

        if (self->unk1396 & 0x10)
        {
            next = selected + 1;

            if (next > 5)
            {
                next = 0;
            }
        }
        else if (self->unk1396 & 0x40)
        {
            next = selected - 1;

            if (next < 0)
            {
                next = 5;
            }
        }

        if (next != selected)
        {
            start_display(commands, 3, next);
            self->unk1334->unk5a = next;
            self->unk1364 = 0;
        }
    }
}

struct Battle223D70Object4
{
    u8 unk00[0x1334];
    Battle223D70Object5* unk1334;
    Battle223D70Object3* unk1338;
    u8 unk133c[0x14];
    s32 unk1350;
    s32 unk1354;
    u8 unk1358[0x4];
    s32 unk135c;
    s32 unk1360;
    u8 unk1364[0x37];
    u8 unk139b;
    u8 unk139c;
    u8 unk139d;
    u8 unk139e;
};

struct Battle223D70Object
{
    u8 unk00[0x18];
    Battle223D70Object6* unk18;
    u8 unk1c[0x4C];
    Battle223D70Object7* unk68;
};

struct Battle223D70Object7
{
    u8 unk00;
};

struct Battle223D70Object6
{
    u8 unk00[0x18];
    Battle223D70Object8* unk18;
    u8 unk1c[0x54];
    Battle223D70Object9* unk70;
};

struct Battle223D70Object9
{
    u8 unk00[0x78];
    Battle223D70Object2* unk78[1];
};

class Battle223D70Object2
{
public:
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

    virtual s32 func_slotA0();

    u8 unk04[0xB80];
    s32 unkb84;
    u8 unkb88[0x169];
    u8 unkce2;
};

struct Battle223D70Part
{
    u8 unk00[0x15E];
    u8 is_visible;
    u8 unk15f;
};

struct Battle223D70Object3
{
    u8 unk00[0xC0];
    Battle223D70Part parts[6];
    s32 unk900;
    u8 unk904[0x4];
    s32 unk908;
    s32 unk90c;
    s32 unk910;
    s32 unk914;
    s32 unk918[8];
    s32 unk938[8];

    /**
     * @brief Show or hide the six commands.
     * @param flags One bit per command.
     */
    void set_visible_parts(u8 flags)
    {
        Battle223D70Part* part = parts;

        for (s32 i = 0; i < 6; i++, part++)
        {
            part->is_visible = flags & 1;
            flags >>= 1;
        }
    }

    /**
     * @brief Start an animation of all eight channels.
     * @param mode Animation.
     * @param target Value stored for it.
     */
    void start(s32 mode, s32 target)
    {
        unk908 = mode;
        unk90c = 0;
        unk914 = 0;
        unk900 = 0;

        for (s32 i = 0; i < 8; i++)
        {
            unk918[i] = 0;
            unk938[i] = 0;
        }

        unk910 = target;
    }
};

struct Battle223D70Object5
{
    u8 unk00[0x5A];
    u8 unk5a;
};

struct Battle223D70Object8Bitsf4
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle223D70Object8
{
    u8 unk00[0xC0];
    union
    {
    u8 unkf4;
    Battle223D70Object8Bitsf4 unkf4_bits;
    };
};

/**
 * @brief Open the menu: read the controlled member and let the commands slide in.
 * @param self Menu windows.
 */
void open_command_page(Battle223D70Object4* self)
{
    if (self->unk1360 == 0)
    {
        self->unk139c = ((Battle223D70Object*)g_battle)->unk68->unk00;
        Battle223D70Object2* member = ((Battle223D70Object*)g_battle)->unk18->unk70->unk78[self->unk139c];
        self->unk1350 = member->unkb84;
        self->unk1354 = member->func_slotA0();
        self->unk139d = member->unkce2;
        self->unk139e = self->unk139b | self->unk139d;
        self->unk1338->set_visible_parts(self->unk139e);
        self->unk1338->start(1, self->unk1334->unk5a);
        self->unk1360++;
        return;
    }

    if (is_equal(self->unk1338->unk908, 0))
    {
        self->unk135c = 3;
        self->unk1360 = 0;
        ((Battle223D70Object*)g_battle)->unk18->unk18->unkf4_bits.bit0 = 1;
    }
}

struct Battle223F20Object2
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

struct Battle223F20Object5
{
    u8 unk00[0x1386];
    s16 unk1386[1];
};

struct Battle223F20Object6Bits0
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle223F20Object3
{
    u8 unk00[0x3];
    Battle223F20Object6Bits0 unk03;
};

extern Battle223F20Object3 D_513F30[];

struct Battle223F20Object4
{
    u16 unk00;
    u16 unk02;
};

extern Battle223F20Object4 D_3E099C[];

/**
 * @brief Find an item instance by its number.
 * @param records Item instances, the first one for number 1.
 * @param number Instance number.
 * @return The instance, or null for a number out of range.
 */
static inline ItemCreationAllocationRecord* find_record(ItemCreationAllocationRecord* records, s16 number)
{
    bool valid = false;

    if (number > 0 && number <= 3000)
    {
        valid = true;
    }

    return valid ? &records[number - 1] : 0;
}

/**
 * @brief Write the name numbers of an item's factors.
 * @param record Item instance.
 * @param object Receives the eight names.
 */
static inline void write_names(ItemCreationAllocationRecord* record, Battle223F20Object2* object)
{
    s16* names = &object->unk00;

    for (s32 i = 0; i < 8; i++)
    {
        s32 factor = func_00430340(record, i) & 0xFFFF;

        if (factor > 0 && factor != 700 && (D_513F30[factor - 1].unk03.bit2 || D_513F30[factor - 1].unk03.bit3))
        {
            s32 name = -1;
            Battle223F20Object4* range = D_3E099C;

            for (s32 j = 0; j < 0x14; j++, range--)
            {
                s32 first = range->unk00;

                if (factor >= first)
                {
                    name = range->unk02 + (factor - first);
                    break;
                }
            }

            *names++ = name + 0x832;
        }
    }
}

/**
 * @brief Look up the texts for the factors of an equipped item.
 * @param windows Menu windows.
 * @param texts Receives up to eight text numbers, zero after the last one.
 * @param slot Equipment slot.
 */
void get_equipped_factor_texts(Battle223F20Object5* windows, Battle223F20Object2* texts, s32 slot)
{
    texts->unk00 = 0;
    texts->unk02 = 0;
    texts->unk04 = 0;
    texts->unk06 = 0;
    texts->unk08 = 0;
    texts->unk0a = 0;
    texts->unk0c = 0;
    texts->unk0e = 0;
    s32 number = windows->unk1386[slot];

    if (number == 0)
    {
        return;
    }

    ItemCreationAllocationRecord* record = find_record(D_1B6578, number);

    if (record && record->allocated)
    {
        write_names(record, texts);
    }
}

struct Battle224090Object
{
    u8 unk00[0xC];
    u8 unk0c;
};

struct Battle224090Object3
{
    u8 unk00[0x11A8];
    Battle224090Object* unk11a8[115];
    s32 unk1374;
};

/**
 * @brief Exchange two list entries.
 * @param first First entry.
 * @param second Second entry.
 */
static inline void swap_entries(Battle224090Object** first, Battle224090Object** second)
{
    Battle224090Object* entry = *first;
    *first = *second;
    *second = entry;
}

/**
 * @brief Read the rank of an entry.
 * @param entry Entry.
 * @return Rank.
 */
static inline s32 rank_of(const Battle224090Object* entry)
{
    return entry->unk0c & 0x7F;
}

/**
 * @brief Sort the items of the chosen type, highest modification number first.
 * @param self Menu windows.
 */
void sort_item_records(Battle224090Object3* self)
{
    for (s32 i = 0; i <= self->unk1374 - 2; i++)
    {
        for (s32 j = self->unk1374 - 1; j >= i + 1; j--)
        {
            Battle224090Object** entry = &self->unk11a8[j];
            Battle224090Object** before = entry - 1;
            s32 rank = rank_of(*entry);

            if (rank > rank_of(*before))
            {
                swap_entries(entry, before);
            }
        }
    }
}

struct Battle224120Object5
{
    u8 unk00[0x1370];
    s32 unk1370;
};

struct Battle224120Object
{
    u8 unk00[0x10];
    u16 unk10;
    u8 unk12[0x2];
    u8 unk14[2];
    u16 unk16;
};

struct Battle224120Object2
{
    u16 unk0;
    u16 unk02;
    u8 unk04;
};

struct Battle224120Object3
{
    u16 unk00;
    u16 unk02;
    u8 unk04;
};

/**
 * @brief Sort the item types of the list by their sort order.
 * @param self Menu windows.
 */
void sort_item_types(Battle224120Object5* self)
{
    for (s32 i = 0; self->unk1370 - 2 >= i; i++)
    {
        s32 j = self->unk1370 - 1;

        if (j >= i + 1)
        {
            Battle224120Object* cursor = (Battle224120Object*)(j * 6);
            cursor = (Battle224120Object*)((s32)self + (s32)cursor);

            do
            {
                u16 sort_order = cursor->unk16;
                Battle224120Object2* entry = (Battle224120Object2*)cursor->unk14;
                Battle224120Object3* previous = (Battle224120Object3*)((s32)entry - 6);

                if (sort_order < cursor->unk10)
                {
                    Battle224120Object2* swapped = (Battle224120Object2*)cursor->unk14;
                    u16 item_type = swapped->unk0;
                    u8 count = entry->unk04;
                    swapped->unk0 = previous->unk00;
                    entry->unk02 = previous->unk02;
                    entry->unk04 = previous->unk04;
                    previous->unk00 = item_type;
                    previous->unk02 = sort_order;
                    previous->unk04 = count;
                }

                j--;
                cursor = (Battle224120Object*)((u8*)cursor - 6);
            } while (j >= i + 1);
        }
    }
}

struct Battle2241D0Object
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

struct Battle2241D0Object4
{
    u8 unk00[0x11A8];
    s32 unk11a8[108];
    s32 unk1358;
};

/**
 * @brief Look up the texts for the factors of an item in the item list, leaving out the factors that don't matter on
 *        this page.
 * @param self Menu windows.
 * @param texts Receives up to eight text numbers, zero after the last one.
 * @param record Row of the item list; the function then reuses it for the item record.
 */
void get_item_factor_texts(Battle2241D0Object4* self, Battle2241D0Object* texts, s32 record)
{
    Battle2241D0Object* next_text = texts;
    texts->unk00 = 0;
    texts->unk02 = 0;
    texts->unk04 = 0;
    texts->unk06 = 0;
    texts->unk08 = 0;
    texts->unk0a = 0;
    texts->unk0c = 0;
    texts->unk0e = 0;
    record = self->unk11a8[record];

    for (s32 i = 0; i < 8; i++)
    {
        s32 factor = func_00430340((void*)record, i) & 0xFFFF;

        if (factor > 0 && factor != 700)
        {
            bool is_shown = 0;

            if (D_513F30[factor - 1].unk03.bit3)
            {
                is_shown = 1;
            }
            else if (self->unk1358 == 4)
            {
                if (D_513F30[factor - 1].unk03.bit1)
                {
                    is_shown = 1;
                }
            }
            else if (D_513F30[factor - 1].unk03.bit2)
            {
                is_shown = 1;
            }

            if (is_shown)
            {
                s32 text = -1;
                Battle223F20Object4* range = D_3E099C;
                s32 range_index = 0;
            loop_13:
                u16 first_factor = range->unk00;

                if (factor >= first_factor)
                {
                    text = range->unk02 + (factor - first_factor);
                }
                else
                {
                    range_index++;
                    range--;

                    if (range_index < 0x14)
                    {
                        goto loop_13;
                    }
                }

                next_text->unk00 = text + 0x832;
                next_text = (Battle2241D0Object*)((u8*)next_text + 2);
            }
        }
    }
}

struct Battle224340Object6
{
    u8 unk00[0x4F];
    s8 unk4f[1];
};

struct Battle224340Object5
{
    u8 unk00[0x1334];
    Battle224340Object6* unk1334;
    u8 unk1338[0x8];
    BattleTacticalSkillWindow* unk1340;
    u8 unk1344[0xC];
    LibCharacterRecord* unk1350;
    LibCharacterEquipment* unk1354;
    u8 unk1358[0x40];
    u8 unk1398[1];
};

/**
 * @brief Store a tactical skill state after validating the state checksum and the index.
 * @param equipment Character equipment record.
 * @param index State index.
 * @param state State to store.
 */
static inline void store_skill_state(LibCharacterEquipment* equipment, s32 index, s32 state)
{
    if (equipment->tactical_skill_states_checksum != tactical_skill_states_checksum(equipment->encoded_tactical_skill_states))
    {
        return;
    }

    if (index < 0)
    {
        return;
    }

    if ((u32)index >= 7)
    {
        return;
    }

    equipment->encoded_tactical_skill_states[index] = state ^ 0x77;
    equipment->tactical_skill_states_checksum = tactical_skill_states_checksum(equipment->encoded_tactical_skill_states);
}

/**
 * @brief Store the tactical skills as they are set in the window, and remember the selected row.
 * @param self Menu windows.
 */
void store_tactical_skills(Battle224340Object5* self)
{
    BattleTacticalSkillWindow* window = self->unk1340;
    self->unk1334->unk4f[self->unk1350->character_id] = window->selected_row;
    LibCharacterEquipment* equipment = self->unk1354;

    for (s32 i = 0; i < 7; i++)
    {
        store_skill_state(equipment, i, window->skill_states[i]);
    }

    self->unk1398[g_battle->status->controlled_member] = window->has_toggled_training;
}

struct Battle224500Object5
{
    u8 unk00[0x1334];
    Battle224500Object6* unk1334;
    u8 unk1338[0x8];
    BattleTacticalSkillWindow* unk1340;
    u8 unk1344[0xC];
    Battle224500Object7* unk1350;
    LibCharacterEquipment* unk1354;
    u8 unk1358[0x40];
    u8 unk1398[1];
};

struct Battle224500Object6
{
    u8 unk00[0x4F];
    u8 unk4f[1];
};

struct Battle224500Object7
{
    s16 unk00;
};

/**
 * @brief Decode a tactical skill state after validating the state checksum and the index.
 * @param equipment Character equipment record.
 * @param index State index.
 * @return State, or zero for an invalid checksum or index.
 */
static inline s32 checked_tactical_skill_state(const LibCharacterEquipment* equipment, s32 index)
{
    u32 checksum = 0x8D3C43F9;

    for (s32 entry = 0; entry < 7; entry++)
    {
        checksum ^= equipment->encoded_tactical_skill_states[entry];
        checksum = checksum * 2 + 0x31;
    }

    if (equipment->tactical_skill_states_checksum != checksum)
    {
        return 0;
    }

    if (index < 0)
    {
        return 0;
    }

    if ((u32)index >= 7)
    {
        return 0;
    }

    return (s8)equipment->encoded_tactical_skill_states[(u32)index] ^ 0x77;
}

/**
 * @brief Copy the member's tactical skills and learned auras into the window.
 * @param self Menu windows.
 */
void load_tactical_skills(Battle224500Object5* self)
{
    BattleTacticalSkillWindow* window = self->unk1340;
    window->selected_row = self->unk1334->unk4f[self->unk1350->unk00];
    const LibCharacterEquipment* equipment = self->unk1354;

    for (s32 i = 0; i < 7; i++)
    {
        window->skill_states[i] = checked_tactical_skill_state(equipment, i);
    }

    window->skill_states[21] = equipment->encoded_anti_attack_aura_mask ^ 0x77;
    window->has_toggled_training = self->unk1398[g_battle->status->controlled_member];
}

struct Battle224630Object6
{
    u8 unk00[0x6];
};

struct Battle224630Object4
{
    Battle224630Object6 unk00[824];
    LibCharacterRecord* unk1350;
    Battle224630Object7* unk1354;
    s32 unk1358;
    u8 unk135c[0x14];
    s32 unk1370;
    u8 unk1374[0x28];
    u8 unk139c;
};

struct Battle224630Object3
{
    u8 unk00[0x14];
    u16 unk14;
    u8 unk16[0x2];
    u8 unk18;
};

struct Battle224630Object7
{
    u8 unk00[0x38];
    u8 unk38;
};

struct Battle224630Object5
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s8 unk0c;
    s8 unk0d;
};

/**
 * @brief Read the character record of a menu.
 * @param menu Skill menu.
 * @return Character record.
 */
static inline LibCharacterRecord* record_of(Battle224630Object4* menu)
{
    return menu->unk1350;
}

s32 func_004095C0(s32 value0, void* object1, s32* value2, s32* value3, s32* value4, s32* value5, s32* value6, s32* value7, s32* value8, s32* value9);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Work out what a row of the text list shows on the open page: a spell with its MP cost, an item type with its
 *        count, or a strategy.
 * @param self Menu windows.
 * @param row Receives the text number, the number behind it, the color and whether the row is current and usable.
 * @param index Row of the list.
 */
void get_list_row(Battle224630Object4* self, Battle224630Object5* row, s32 index)
{
    s32 skill;
    s32 found;
    s32 unused;
    s32 unused2;
    s32 unused3;
    s32 needed;
    s32 text = 0;
    s32 cost = -1;
    s32 color = 0x505050;
    bool selected = false;
    bool usable = false;

    switch (self->unk1358)
    {
    case 1:
    {
        s32 valid = func_004093B0(self->unk1354, self->unk1350->character_id, index, &found, &unused2, &unused, &unused3, 0);

        if (found == 0x11)
        {
            valid = 0;
        }
        else if (&skill != 0)
        {
            skill = found;
        }

        if (valid != 0)
        {
            text = skill;
            func_004095C0(text, self->unk1354, &needed, 0, 0, 0, 0, 0, 0, 0);
            cost = needed;
            s32 mp = character_mp(record_of(self));

            if (mp > cost)
            {
                usable = true;
                color = 0x808080;
            }
        }

        break;
    }
    case 4:
    case 5:
        if (index < self->unk1370)
        {
            usable = true;
            Battle224630Object3* tactic = (Battle224630Object3*)&self->unk00[index];
            color = 0x808080;
            text = tactic->unk14 + 0x543;
            cost = tactic->unk18;
        }

        break;
    case 3:
        text = index + (self->unk1350->character_id == 2 ? 0x3EF : 0x3E9);

        if (index == self->unk1354->unk38)
        {
            selected = true;
        }

        usable = true;
        color = 0x808080;
        break;
    }

    row->unk00 = text;
    row->unk04 = cost;
    row->unk08 = color;
    row->unk0c = selected;
    row->unk0d = usable;
}
#pragma pop

struct Battle224920Object6
{
    u8 unk00[0x1334];
    Battle224920Object7* unk1334;
    u8 unk1338[0x18];
    Battle224920Object8* unk1350;
    Battle224920Object5* unk1354;
    s32 unk1358;
};

struct Battle224920Object8
{
    s16 unk00;
};

struct Battle224920Object
{
    s8 unk00;
};

struct Battle224920Object2
{
    s8 unk00;
};

struct Battle224920Object7
{
    s16 unk00[9];
    s16 unk12[1];
};

struct Battle224920Object3
{
    s8 unk00;
    u8 unk01[0x3A];
};

struct Battle224920Object4
{
    s8 unk00;
};

struct Battle224920Object5
{
    u8 unk00[0x38];
    u8 unk38;
    u8 unk39;
};

/**
 * @brief Remember where the list was left for the character. On the strategy page also set the chosen strategy.
 * @param self Menu windows.
 * @param chosen Chosen entry, one-based; zero or less when nothing was chosen.
 * @param first_row First row shown.
 * @param cell Cell the cursor was on.
 */
void remember_list_position(Battle224920Object6* self, s32 chosen, u32 first_row, u16 cell)
{
    s32 page_kind = self->unk1358;
    s32 character_id = self->unk1350->unk00;

    switch (page_kind)
    {
    case 1:
        Battle224920Object* symbology_row = (Battle224920Object*)(character_id + (s32)self->unk1334 + 0x27);
        symbology_row->unk00 = first_row;
        Battle224920Object2* symbology_cell = (Battle224920Object2*)(character_id + (s32)self->unk1334 + 0x31);
        symbology_cell->unk00 = cell;
        break;
    case 4:
        self->unk1334->unk00[character_id - 1] = first_row;
        self->unk1334->unk12[character_id] = cell;
        break;
    case 3:
        Battle224920Object3* strategy_row = (Battle224920Object3*)(character_id + (s32)self->unk1334);
        strategy_row++;
        strategy_row->unk00 = first_row;
        Battle224920Object4* strategy_cell = (Battle224920Object4*)(character_id + (s32)self->unk1334 + 0x45);
        strategy_cell->unk00 = cell;

        if (chosen > 0)
        {
            s32 strategy = chosen - 1;
            Battle224920Object5* equipment = self->unk1354;
            s32 previous_strategy = equipment->unk38;

            if (strategy != previous_strategy)
            {
                equipment->unk39 = previous_strategy;
                self->unk1354->unk38 = strategy;
            }
        }

        break;
    }
}

struct Battle2249E0Object4
{
    u8 unk00[0x1334];
    s32 unk1334;
    u8 unk1338[0x18];
    Battle2249E0Object6* unk1350;
    LibCharacterEquipment* unk1354;
    s32 unk1358;
    u8 unk135c[0x14];
    s32 unk1370;
};

struct Battle2249E0Object6
{
    s16 unk00;
};

struct Battle2249E0Object
{
    u8 unk00[0x27];
    u8 unk27;
    u8 unk28[0x9];
    u8 unk31;
};

struct Battle2249E0Object2
{
    u8 unk00[0x12];
    u16 unk12;
};

struct Battle2249E0Object3
{
    u8 unk00[0x3B];
    u8 unk3b;
    u8 unk3c[0x9];
    u8 unk45;
};

struct Battle2249E0Object5
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

/**
 * @brief Count the entries of the open page, and look up where the character left the list.
 * @param self Menu windows.
 * @param position Receives the number of entries, the first row and the cursor cell.
 */
void get_list_position(Battle2249E0Object4* self, Battle2249E0Object5* position)
{
    s32 skill;
    s32 ignored;
    s32 ignored2;
    s32 ignored3;
    s32 entry_count;
    s32 slot;
    s32 checked;
    s32 first_row = 0;
    s32 cell = 0;
    s32 page_kind = self->unk1358;
    s32 character_id = self->unk1350->unk00;
    entry_count = 0;

    switch (page_kind)
    {
    case 1:
        slot = 0x1F;
        checked = 0;

        do
        {
            s32 mastery = (self->unk1354)->get_skill_mastery(self->unk1350->unk00, slot, &skill, &ignored2, &ignored, &ignored3, 0);

            if (skill == 0x11)
            {
                mastery = 0;
            }

            if (mastery != 0)
            {
                entry_count = (slot & ~1) + 2;
                break;
            }

            checked++;
            slot--;
        } while (checked < 0x20);

        Battle2249E0Object* symbology = (Battle2249E0Object*)(character_id + self->unk1334);
        first_row = symbology->unk27;
        cell = symbology->unk31;
        break;
    case 4:
        Battle2249E0Object2* items = (Battle2249E0Object2*)(character_id * 2);
        items = (Battle2249E0Object2*)((s32)items + self->unk1334);
        first_row = *(u16*)((u8*)items - 2);
        cell = *(u16*)((u8*)items + 0x12);
        entry_count = self->unk1370;
        break;
    case 3:
        Battle2249E0Object3* strategies = (Battle2249E0Object3*)(character_id + self->unk1334);
        first_row = strategies->unk3b;
        cell = strategies->unk45;
        entry_count = 6;
        break;
    case 5:
        entry_count = self->unk1370;
        break;
    }

    position->unk00 = entry_count;
    position->unk04 = first_row;
    position->unk08 = cell;
}

struct Battle224B50Object7
{
    s32 unk00;
    u8 unk04[0x1334];
    Battle224B50Object* unk1338;
    Battle224B50Object2* unk133c;
    Battle224B50Object3* unk1340;
    Battle224B50Object4* unk1344;
    Battle224B50Object5* unk1348;
    Battle224B50Object6* unk134c;
};

class Battle224B50Object
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle224B50Object2Base
{
    u8 unk00[0x10];
};

class Battle224B50Object2 : public Battle224B50Object2Base
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle224B50Object3Base
{
    u8 unk00[0x10];
};

class Battle224B50Object3 : public Battle224B50Object3Base
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle224B50Object4Base
{
    u8 unk00[0x10];
};

class Battle224B50Object4 : public Battle224B50Object4Base
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle224B50Object5Base
{
    u8 unk00[0x10];
};

class Battle224B50Object5 : public Battle224B50Object5Base
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle224B50Object6Base
{
    u8 unk00[0x10];
};

class Battle224B50Object6 : public Battle224B50Object6Base
{
public:
    virtual void func_slot08(s32 value0);
};

/**
 * @brief Destroy the menu windows object and its six windows.
 * @param self Menu windows, may be null.
 * @param free_memory Above zero to free the memory as well.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_menu_windows(Battle224B50Object7* self, s16 free_memory)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_159090;
        Battle224B50Object* commands = self->unk1338;

        if (commands != 0)
        {
            if (commands != 0)
            {
                commands->func_slot08(1);
            }

            self->unk1338 = 0;
        }

        Battle224B50Object2* list = self->unk133c;

        if (list != 0)
        {
            if (list != 0)
            {
                list->func_slot08(1);
            }

            self->unk133c = 0;
        }

        Battle224B50Object3* tactical_window = self->unk1340;

        if (tactical_window != 0)
        {
            if (tactical_window != 0)
            {
                tactical_window->func_slot08(1);
            }

            self->unk1340 = 0;
        }

        Battle224B50Object4* equipment_list = self->unk1344;

        if (equipment_list != 0)
        {
            if (equipment_list != 0)
            {
                equipment_list->func_slot08(1);
            }

            self->unk1344 = 0;
        }

        Battle224B50Object5* item_list = self->unk1348;

        if (item_list != 0)
        {
            if (item_list != 0)
            {
                item_list->func_slot08(1);
            }

            self->unk1348 = 0;
        }

        Battle224B50Object6* tooltip = self->unk134c;

        if (tooltip != 0)
        {
            if (tooltip != 0)
            {
                tooltip->func_slot08(1);
            }

            self->unk134c = 0;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_157610;
            lib_object_detach_owner(self);

            if (self != 0)
            {
                self->unk00 = (s32)D_157600;

                if (self != 0)
                {
                    self->unk00 = (s32)D_1575F0;
                }
            }
        }

        if (free_memory > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** @brief Destroy the widget. */
inline LibImageWidget::~LibImageWidget()
{
}

/** @brief Destroy the frame. */
inline BattleFactorTooltipFrame::~BattleFactorTooltipFrame()
{
}

/** @brief Destroy the container. */
inline BattleMenuList::~BattleMenuList()
{
}

// TODO: these only match with an inline depth of 1; I haven't worked out what the original did.
#pragma push
#pragma inline_depth(1)
/** @brief Destroy the tooltip. */
BattleFactorTooltip::~BattleFactorTooltip()
{
}

struct BattleMenuWindows;
#pragma pop

#pragma push
#pragma inline_depth(1)
/** @brief Destroy the container. */
BattleCampItemList::~BattleCampItemList()
{
}

struct BattleMenuWindows;
#pragma pop

#pragma push
#pragma inline_depth(1)
/** @brief Destroy the container. */
BattleEquipmentList::~BattleEquipmentList()
{
}

struct BattleMenuWindows;
#pragma pop

/** @brief Destroy the container. */
BattleTacticalSkillWindow::~BattleTacticalSkillWindow()
{
}

struct BattleMenuWindows;

#pragma push
#pragma inline_depth(1)
/** @brief Destroy the container. */
BattleTextList::~BattleTextList()
{
}

struct BattleMenuWindows;
#pragma pop

/** @brief Destroy the transform. */
BattleCommandList::~BattleCommandList()
{
}

struct BattleMenuWindows;

s32 init_factor_tooltip(Battle229210Object2* self, void* object);

#pragma push
// TODO: this one only matches with bottom-up inlining; I haven't worked out what the original did.
#pragma inline_bottom_up on
/**
 * @brief Create the six windows of the battle menu, place them one behind the other and queue them for display.
 * @param self Menu windows.
 * @param text_slot Resource slot of the battle texts.
 * @param base Depth of the first window.
 * @param clear Nonzero to forget the remembered cursor positions.
 * @return One on success, or zero when the memory for the positions or a window is missing.
 */
s32 init_menu_windows(BattleMenuWindows* self, s32 text_slot, u32 base, s32 clear)
{
    self->text_slot = text_slot;
    FieldRuntime* runtime = g_field_runtime;
    runtime->text_banks[0].resource_slot = text_slot;
    runtime->text_banks[0].base_key = 0x544;
    self->remembered_positions = (void*)resident_find_entry(resident_get_entry_table(resident_get_system()), 0x9525090);

    if (self->remembered_positions == 0)
    {
        return 0;
    }

    if (clear)
    {
        memset_guess(self->remembered_positions, 0, 0x5C);
    }

    self->commands = new (152, D_3E0BB8) BattleCommandList;

    if (self->commands == 0)
    {
        return 0;
    }

    if (init_command_list((Battle228B60Object2*)self->commands) == 0)
    {
        return 0;
    }

    self->commands->set_codes_and_z(0, 9, 0.0f, base, 0);

    self->text_list = new (161, D_3E0BB8) BattleTextList;

    if (self->text_list == 0)
    {
        return 0;
    }

    if (init_text_list((Battle229C30Object2*)self->text_list, self) == 0)
    {
        return 0;
    }

    self->text_list->set_codes_and_z(0, 9, 0.0f, base + 0x10, 0);

    self->tactical_window = new (170, D_3E0BB8) BattleTacticalSkillWindow;

    if (self->tactical_window == 0)
    {
        return 0;
    }

    if (init_tactical_window((Battle22AE80Object4*)self->tactical_window, self) == 0)
    {
        return 0;
    }

    self->tactical_window->set_codes_and_z(0, 9, 0.0f, base + 0x10, 0);

    self->equipment_list = new (179, D_3E0BB8) BattleEquipmentList;

    if (self->equipment_list == 0)
    {
        return 0;
    }

    if (init_equipment_list((Battle230570Object3*)self->equipment_list, self) == 0)
    {
        return 0;
    }

    self->equipment_list->set_codes_and_z(0, 9, 0.0f, base + 0x10, 0);

    self->item_list = new (188, D_3E0BB8) BattleCampItemList;

    if (self->item_list == 0)
    {
        return 0;
    }

    if (init_item_list((Battle227580Object2*)self->item_list, self) == 0)
    {
        return 0;
    }

    self->item_list->set_codes_and_z(0, 9, 0.0f, base + 0x20, 1);

    self->factor_tooltip = new (197, D_3E0BB8) BattleFactorTooltip;

    if (self->factor_tooltip == 0)
    {
        return 0;
    }

    if (init_factor_tooltip((Battle229210Object2*)self->factor_tooltip, self) == 0)
    {
        return 0;
    }

    self->factor_tooltip->set_codes_and_z(0, 9, 0.0f, base + 0x30, 0);
    lib_queue_display_object(g_field_runtime, self->commands);
    lib_queue_display_object(g_field_runtime, self->text_list);
    lib_queue_display_object(g_field_runtime, self->tactical_window);
    lib_queue_display_object(g_field_runtime, self->equipment_list);
    lib_queue_display_object(g_field_runtime, self->item_list);
    lib_queue_display_object(g_field_runtime, self->factor_tooltip);
    self->page_kind = 0;
    self->step = 0;
    self->page_step = 0;
    self->pending_sound = -1;
    self->is_closed = 1;
    self->has_toggled_training = 0;
    self->unk1399 = 0;
    self->unk139a = 0;
    return 1;
}

struct BattleMenuWindows;
#pragma pop

#include "overlays/lib/image_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"

/** @brief Initialize the panel. */
inline LibAggregateFrame::LibAggregateFrame()
{
    kind = 2;
}

#pragma push
#pragma inline_bottom_up on
/** @brief Construct the container and its widget aggregate. */
inline LibAggregateContainer::LibAggregateContainer()
{
}

/** @brief Construct the container. */
inline BattleMenuList::BattleMenuList()
{
    parent_list = 0;
}
