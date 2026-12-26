#include "overlays/3253-00/magic/item_effects.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3253-00/magic/item_effect_list.h"

class LibScreenText;

/** Text of one digit. */
struct BattleItemTestDigit
{
    s16 characters;
};

extern s32 D_1B64A8;
extern s32 D_1B64AC;
extern BattleItemTestDigit D_1B6138;
extern s8 D_1B613C[3];
extern LibScreenText* D_1B6644;
extern const char D_3E8200[];

void func_004D91E0(LibScreenText* text, u32 color, s32 width, s32 height);

void func_004D9590(LibScreenText* text, const char* string);

void func_004D9980(LibScreenText* text, u16 x, u16 y);

struct BattleIndexedDataBlock;

struct CachedDescriptorF2520;
struct Battle3779E0Object
{
    s32 unk00;
};

/**
 * @brief Try out the item effects with the second pad. While a button is held, the digits of a message number can be changed; otherwise
 * three other buttons play the message.
 * @param self Item effect player.
 */
void func_0036AEB0(BattleMagicScript* self)
{
    BattlePads* pads = g_battle->pads;

    if ((pads->pads[1].held & pads->pads[1].button_mask & 0x4000) == 0)
    {
        BattleCharacterManager* characters = g_battle->app->characters;
        BattleActor* first = characters->actors[0];
        BattleActor* second = characters->actors[1];

        if (pads->pads[1].pressed & pads->pads[1].button_mask & 0x10)
        {
            show_item_result(self, D_1B64A8, first, first, 1, 1);
        }
        else if (pads->pads[1].pressed & pads->pads[1].button_mask & 0x20)
        {
            show_item_result(self, 1001, first, first, 1, 1);
        }
        else if (pads->pads[1].pressed & pads->pads[1].button_mask & 0x40)
        {
            if (second != 0)
            {
                show_item_result(self, D_1B64A8, second, first, 1, 1);
            }
        }
    }
    else
    {
        char number[0x100];
        BattleItemTestDigit digit = D_1B6138;
        sprintf(number, D_3E8200, D_1B64A8);
        func_004D9980(D_1B6644, 150, 50);
        *(s8*)&digit = number[0];
        func_004D91E0(D_1B6644, D_1B64AC == 2 ? 0x802C2C80 : 0x802C7080, 0x22, 0x1C);
        func_004D9590(D_1B6644, (const char*)&digit);
        *(s8*)&digit = number[1];
        func_004D91E0(D_1B6644, D_1B64AC == 1 ? 0x802C2C80 : 0x802C7080, 0x22, 0x1C);
        func_004D9590(D_1B6644, (const char*)&digit);
        *(s8*)&digit = number[2];
        func_004D91E0(D_1B6644, D_1B64AC == 0 ? 0x802C2C80 : 0x802C7080, 0x22, 0x1C);
        func_004D9590(D_1B6644, (const char*)&digit);
        func_004D91E0(D_1B6644, 0x80808080, 0x10, 0x10);

        if (g_battle->pads->pads[1].pressed & g_battle->pads->pads[1].button_mask & 0x10)
        {
            D_1B64A8 += D_1B613C[D_1B64AC];
        }
        else if (g_battle->pads->pads[1].pressed & g_battle->pads->pads[1].button_mask & 0x20)
        {
            D_1B64AC--;

            if (D_1B64AC < 0)
            {
                D_1B64AC = 2;
            }
        }
        else if (g_battle->pads->pads[1].pressed & g_battle->pads->pads[1].button_mask & 0x40)
        {
            D_1B64A8 -= D_1B613C[D_1B64AC];
        }
        else if (g_battle->pads->pads[1].pressed & g_battle->pads->pads[1].button_mask & 0x80)
        {
            D_1B64AC++;

            if (D_1B64AC > 2)
            {
                D_1B64AC = 0;
            }
        }

        if (D_1B64A8 > 800)
        {
            D_1B64A8 -= 801;
        }

        if (D_1B64A8 < 0)
        {
            D_1B64A8 += 801;
        }
    }
}

/**
 * @brief Make the index of the file with the item effects.
 * @param self Item effect player.
 * @param file File to index.
 */
void set_item_effect_data(Battle3779E0Object* self, void* file)
{
    void* index = operator new(8, 492, D_3E81F0);

    if (index != 0)
    {
        set_indexed_data((CachedDescriptorF2520*)index, (BattleIndexedDataBlock*)file);
    }

    self->unk00 = (s32)index;
}
