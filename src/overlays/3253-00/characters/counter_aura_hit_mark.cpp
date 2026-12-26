#include "overlays/3253-00/characters/counter_aura_hit_mark.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_emitters.h"

struct BattleIndexedData;

struct BattleIndexedDataBlock;

struct Battle2735B0Params;

struct Battle2735B0Params
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    float unk30;
    float unk34;
    float unk38;
    u8 unk3c[0x4];
    float unk40;
    float unk44;
    float unk48;
    u8 unk4c[0x34];
    s32 unk80;
    u8 unk84[0x4];
    s32 unk88;
    float unk8c;
    float unk90;
    s32 unk94;
    u8 unk98[0x4];
    float unk9c;
    s32 unka0;
    u8 unka4[0x4];
    float unka8;
    u8 unkac[0x8];
    float unkb4;
    float unkb8;
    float unkbc;
    float unkc0;
    float unkc4;
    u8 unkc8[0x8];
    s32 unkd0;
    float unkd4;
    u8 unkd8[0x4];
    s32 unkdc;
    s32 unke0;
    float unke4;
    u8 unke8[0x48];
};

class Battle2735B0Emitter
{
public:
    u8 unk00[0xC];

    virtual void func_slot08();

    virtual s32 func_slot0C(Battle2735B0Params* params);

    virtual void func_slot10(Battle2735B0Params* params);
};

struct Battle2735B0Files
{
    s32 unk00;
    s32 unk04;
};

struct Battle2735B0Colors
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    u8 unk30[0x60];
    FieldVec4A unk90;
    u8 unka0[0x80];
    FieldVec4A unk120;
    u8 unk130[0x20];
    FieldVec4A unk150;
    u8 unk160[0x60];
    FieldVec4A unk1c0;
    u8 unk1d0[0x60];
    FieldVec4A unk230;
};

// TODO: this one only matches with a deeper inline limit; I haven't worked out what the original did. The limit is read after the next definition starts, so it
// ends there.
#pragma push
#pragma inline_depth(6)
/**
 * @brief Show sparks in the color of an element at a position.
 * @param self Object that was hit; unused.
 * @param element Element bit; other values give yellow sparks.
 * @param position Where to show the sparks.
 * TODO: My guess is that the bits are elements, as each one has a color of its own.
 */
void create_element_hit_mark(void* self, s32 element, const FieldVec4A* position)
{
    Battle2735B0Files files;
    FieldVec4A color;
    set_indexed_data((CachedDescriptorF2520*)&files, (BattleIndexedDataBlock*)(g_battle->status->common_file));
    Battle2735B0Colors* colors = (Battle2735B0Colors*)battle_get_indexed_entry((BattleIndexedData*)&files, 0x2C);

    switch (element)
    {
    case 1:
        color = colors->unk20;
        break;
    case 2:
        color = colors->unk90;
        break;
    case 4:
        color = colors->unk120;
        break;
    case 8:
        color = colors->unk150;
        break;
    case 0x10:
        color = colors->unk1c0;
        break;
    case 0x20:
        color = colors->unk230;
        break;
    default:
        color.x = 180.0f;
        color.y = 180.0f;
        color.z = 60.0f;
        color.w = 255.0f;
        break;
    }

    if (element != 0x20)
    {
        BattleTimedSparkEmitter* task = new (96, D_3E1620) BattleTimedSparkEmitter;

        if (task != 0)
        {
            Battle2735B0Params params;
            ((Battle2735B0Emitter*)&task->model)->func_slot10(&params);
            params.unk00 = *position;
            params.unk20 = color;
            params.unk88 = 3;
            params.unk8c = 10.0f;
            params.unk90 = 5.0f;
            params.unk94 = 3;
            params.unk9c = 10.0f;
            params.unk80 = get_effect_texture(g_battle->app->clut_changer);
            params.unka0 = 0x24;
            params.unka8 = 0.2f;
            params.unk30 = 300.0f;
            params.unk34 = 300.0f;
            params.unk38 = 300.0f;
            params.unk40 = -120.0f;
            params.unk44 = -120.0f;
            params.unk48 = -120.0f;
            params.unkb4 = -30.0f;
            params.unkb8 = -500.0f;
            params.unkbc = 1.2f;
            params.unkc0 = 1.2f;
            params.unkc4 = 0.7f;
            params.unkd0 = 3;
            params.unkd4 = 1.0f;
            params.unkdc = 50;
            params.unke0 = 1;
            task->lifetime = 5.0f;
            bool failed = true;

            if (((Battle2735B0Emitter*)&task->model)->func_slot0C(&params) != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), task, 1, 2);

                if (slot >= 0)
                {
                    failed = false;
                    task->pool = 2;
                    task->slot = slot;
                }
            }

            if (failed)
            {
                task->destroy();
                task = 0;
                func_0013DAA0(0);
            }
        }

        if (task == 0)
        {
            battle_show_debug_text(new (138, D_3E1620) BattleDebugText, D_3E1640);
        }
    }
    else
    {
        BattleTimedSparkEmitter* task = new (142, D_3E1620) BattleTimedSparkEmitter;

        if (task != 0)
        {
            Battle2735B0Params params;
            ((Battle2735B0Emitter*)&task->model)->func_slot10(&params);
            params.unk00 = *position;
            params.unk10.x = 0.0f;
            params.unk10.y = -1.0f;
            params.unk10.z = 0.0f;
            params.unk20 = color;
            params.unk88 = 3;
            params.unk8c = 8.0f;
            params.unk90 = 4.0f;
            params.unk94 = 3;
            params.unk9c = 10.0f;
            params.unk80 = get_effect_texture(g_battle->app->clut_changer);
            params.unka0 = 0x24;
            params.unka8 = 0.75f;
            params.unk30 = 200.0f;
            params.unk34 = 100.0f;
            params.unk38 = 200.0f;
            params.unk40 = -80.0f;
            params.unk44 = -20.0f;
            params.unk48 = -80.0f;
            params.unkb4 = -100.0f;
            params.unkb8 = -50.0f;
            params.unkbc = 1.2f;
            params.unkc0 = 1.2f;
            params.unkc4 = 0.5f;
            params.unkd0 = 3;
            params.unkd4 = 1.0f;
            params.unkdc = 40;
            params.unke0 = 1;
            task->lifetime = 5.0f;
            bool failed = true;

            if (((Battle2735B0Emitter*)&task->model)->func_slot0C(&params) != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), task, 1, 2);

                if (slot >= 0)
                {
                    failed = false;
                    task->pool = 2;
                    task->slot = slot;
                }
            }

            if (failed)
            {
                task->destroy();
                task = 0;
                func_0013DAA0(0);
            }
        }

        if (task == 0)
        {
            battle_show_debug_text(new (185, D_3E1620) BattleDebugText, D_3E1640);
        }
    }
}

#pragma pop
