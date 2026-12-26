#include "overlays/3253-00/effects/guts_guard_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/shape_lines.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"

class Battle3A6600Object2;
class Battle3A70E0Object3;
struct Battle3A6600Object3;
struct Battle3A70E0Object10;
struct Battle3A70E0Object11;
struct Battle3A70E0Object5;
struct Battle3A70E0Object6;
struct Battle3B5900Object2;
struct BattleIndexedData;
struct BattleIndexedDataBlock;

extern u8 D_3E9CC0[];
extern s32 D_3E9D20[];
extern u8 D_3E9D30[];
extern u8 D_3E9D38[];
extern u8 D_3E9D40[];
extern u8 D_3E9D50[];
extern u8 D_3EA088[];
extern u8 D_3EA090[];

void func_004A0080(void* object0, u8 value1, s32 value2);

void func_004A70C0(void* object0, void* object1);

struct Battle3A6600Object6
{
    u8 unk00[0x100];
};

struct Battle3A6600Object4
{
    Battle3A6600Object6 unk00[1];
    u8 unk100[0x4E0];
    Battle3A6600Object2* unk5f0;
};

struct Battle3A6600Object
{
    s32 unk00;
    u8 unk04;
    s8 unk05;
    s8 unk06;
};

class Battle3A6600Object2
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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0x124];
    s32 unk220;
    Battle3A6600Object3* unk224;
    s32 unk228;
    s32 unk22c;
    u8 pad220[0x4];
};

struct Battle3A6600Object3
{
    u8 unk00[0x380];
    float unk380;
    float unk384;
    u8 unk388[0x8];
    float unk390;
    float unk394;
};

struct Battle3A6600Object5
{
    u8 unk00[0x8];
};

struct Battle3A6600ObjectLayout
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[0x18];
    s32 unke8;
    u8 unkec[0x124];
    s32 unk220;
    s32 unk224;
    s32 unk228;
    s32 unk22c;
};

struct Battle3A6600ObjectLayoutInit : Battle3A6600ObjectLayout
{
    Battle3A6600ObjectLayoutInit()
    {
        construct_battle_model_object(this);
        func_003B0FE0((Battle3B60D0Object2*)&unkd0);
        unk00 = (s32)D_16F5E0;
        unke8 = (s32)D_1693A0;
    }

    ~Battle3A6600ObjectLayoutInit();
};

struct Battle3A6600ObjectLayoutMade : Battle3A6600ObjectLayoutInit
{
    Battle3A6600ObjectLayoutMade()
    {
        unk00 = (s32)D_16E720;
        unke8 = (s32)D_168500;
        unk224 = 0;
        unk220 = 0;
        unk228 = 0;
        unk22c = 0;
    }
};

/**
 * @brief Light one cell of the guard sphere. If the guard breaks, the particle object for the fragments is created on the first call.
 * @param self Guard sphere to work on.
 * @param row Row of the cell.
 * @param column Column of the cell.
 * @param is_breaking Nonzero when the guard breaks.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void light_guts_guard_cell(Battle3A6600Object4* self, u8 row, u8 column, u8 is_breaking)
{
    Battle3A6600Object5 file_list;
    FieldVec4A scale;

    if (g_battle->status->phase <= 5)
    {
        Battle3A6600Object* found_cell = (Battle3A6600Object*)((s32)&self->unk00[row] + column * 8 + 0x230);
        Battle3A6600Object* cell = found_cell;

        if (found_cell->unk04 != 0)
        {
            found_cell->unk00 = 0;
            cell->unk05 = 1;
        }
        else
        {
            cell->unk04 = 1;
        }

        cell->unk06 = is_breaking;

        if (!!is_breaking && self->unk5f0 == 0)
        {
            Battle3A6600Object2* fragments = (Battle3A6600Object2*)new (620, D_3EA030) Battle3A6600ObjectLayoutMade;

            if (fragments != 0)
            {
                set_indexed_data((CachedDescriptorF2520*)&file_list, (BattleIndexedDataBlock*)g_battle->status->common_file);
                bool has_failed = 1;

                if (fragments->func_slot50(battle_get_indexed_entry((BattleIndexedData*)&file_list, 0x34), 0, 0) & 0xFF)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, fragments, 1, 2);

                    if (slot >= 0)
                    {
                        fragments->unkd0 = 2;
                        fragments->unkd4 = slot;
                        scale = *(FieldVec4A*)((u8*)self + 0x70);
                        Battle3A6600Object3* emitter = fragments->unk224;
                        has_failed = 0;

                        if (emitter != 0)
                        {
                            float start_size = 2.0f * scale.x;
                            emitter->unk380 = start_size;
                            emitter->unk384 = start_size;
                            float end_size = 2.5f * scale.x;
                            emitter->unk390 = end_size;
                            emitter->unk394 = end_size;
                        }
                    }
                }

                if (has_failed)
                {
                    fragments->func_slot10();
                    fragments = 0;
                    FlushCache(0);
                }
            }

            self->unk5f0 = fragments;

            if (fragments == 0)
            {
                battle_show_debug_text(new (650, D_3EA030) BattleDebugText, D_3EA050);
            }
        }
    }
}

struct Battle3A6800Object16
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

class Battle3A6800Effect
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

    virtual void func_slot5C(const void* position, s32 value);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x161];
    u8 unk1dd;
};

struct Battle3A6800Color
{
    u8 unk00;
    u8 unk01;
    u8 unk02;
    u8 unk03;
};

/** Fade state of one grid point: time, active, step and whether it runs in fast mode. */
struct Battle3A6800Point
{
    float unk00;
    u8 unk04;
    u8 unk05;
    u8 unk06;
    u8 unk07;
};

struct Battle3A6800Counter
{
    u8 unk00[0x8];
    s32 unk08;
};

struct Battle3A6800Self
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x74];
    u8 unke4;
    u8 unke5[0x8F];
    Battle3A6800Object16* unk174;
    u8 unk178[0xA0];
    Battle3A6800Counter* unk228[3];
    Battle3A6800Color* unk234[3];
    Battle3A6800Point unk240[3][0x20];
    u8 unk540[0xB0];
    Battle3A6800Effect* unk5f0;
    float unk5f4;
    u8 unk5f8;
};

/**
 * @brief Animate the lit cells of the guard sphere and keep the sphere at its owner. Cells of a breaking guard are red, run ten times as fast and end in a
 * fragment.
 */
void BattleGutsGuardModel::update()
{
    Battle3A6800Self* self = (Battle3A6800Self*)this;

    if (has_missing_bits(g_battle->status->pause_flags, self->unke4))
    {
        return;
    }

    FieldVec4A center;
    FieldVec4A position = self->unk174->unk60;
    FieldVec4A fragment_position;
    self->unk60 = position;

    if (self->unk5f0 != 0)
    {
        center = position;
        center.y -= 0.5f * self->unk5f4;
        self->unk5f0->unk60 = center;
    }

    bool has_lit_cell = false;
    float frame_time = D_1B66B4;
    bool is_breaking = false;

    for (s32 row = 0; row < 3; row++)
    {
        Battle3A6800Point* cell = self->unk240[row];
        Battle3A6800Color* colors = self->unk234[row];

        for (s32 i = 0; i < 0x20; i++)
        {
            if (cell->unk04 != 0)
            {
                has_lit_cell = true;

                if (cell->unk06 != 0)
                {
                    is_breaking = true;
                }

                float time = cell->unk00;

                switch (cell->unk05)
                {
                case 0:
                    memcpy(&colors[D_3E9D50[i]], (void*)D_3E9D30, 8);
                    cell->unk05 = 1;
                    break;
                case 1:
                    if (time >= 3.0f)
                    {
                        u32 value;

                        if (cell->unk06 == 0)
                        {
                            value = 0xFFFFFFFF;
                        }
                        else
                        {
                            value = 0xFF4040FF;
                        }

                        Battle3A6800Color* color = &colors[D_3E9D50[i]];
                        *(u32*)color = value;
                        color++;
                        *(u32*)color = value;
                        cell->unk05 = 2;
                    }

                    break;
                case 2:
                    if (13.0f <= time)
                    {
                        cell->unk05 = 3;
                    }

                    break;
                case 3:
                {
                    const u8* source;

                    if (cell->unk06 == 0)
                    {
                        source = D_3E9D38;
                    }
                    else
                    {
                        source = D_3E9D40;
                    }

                    if (time < 38.0f)
                    {
                        Battle3A6800Color* color = &colors[D_3E9D50[i]];
                        color->unk00 -= 3.0f;
                        color->unk02 -= 7.0f;
                        color->unk03 -= 5.08f;
                        color++;
                        color->unk00 -= 3.0f;
                        color->unk02 -= 7.0f;
                        color->unk03 -= 2.2f;
                    }
                    else
                    {
                        memcpy(&colors[D_3E9D50[i]], (void*)source, 8);
                        time = 0.0f;
                        cell->unk05 = 4;
                    }

                    break;
                }
                case 4:
                {
                    Battle3A6800Color* color = &colors[D_3E9D50[i] + 1];
                    float alpha = color->unk03;
                    alpha = 200.0f - 20.0f * time;
                    alpha = ee_max(alpha, 0.0f);
                    color->unk03 = alpha;

                    if (time >= 10.0f)
                    {
                        cell->unk05 = 5;
                        time = 0.0f;

                        if (cell->unk06 != 0 && self->unk5f0 != 0)
                        {
                            const u8* directions = row * 0x20 + (D_3E9CC0 + i);

                            vu0_move_along_xyz(&fragment_position, &center, &((FieldVec4A*)D_1B6140)[*directions], self->unk5f4);
                            self->unk5f0->func_slot5C(&fragment_position, 2);
                        }
                    }

                    break;
                }
                case 5:
                {
                    Battle3A6800Color* color = &colors[D_3E9D50[i]];
                    float alpha = color->unk03;
                    alpha = 128.0f - 12.8f * time;
                    alpha = ee_max(alpha, 0.0f);
                    color->unk03 = alpha;

                    if (time >= 10.0f)
                    {
                        cell->unk00 = 0.0f;
                        cell->unk04 = 0;
                        cell->unk05 = 0;
                        cell++;
                        continue;
                    }

                    break;
                }
                }

                if (cell->unk06 == 0)
                {
                    time += frame_time;
                }
                else
                {
                    time += 10.0f * frame_time;
                }

                cell->unk00 = time;
            }

            cell++;
        }
    }

    if (self->unk5f8 != has_lit_cell)
    {
        lib_scene_set_hidden((LibEntryManager*)self->unk540, (bool)(has_lit_cell ? 0 : 1));
        self->unk5f8 = has_lit_cell;

        for (s32 i = 0; i < 3; i++)
        {
            self->unk228[i]->unk08++;
        }
    }

    if (!is_breaking)
    {
        Battle3A6800Effect* effect = self->unk5f0;

        if (effect != 0)
        {
            effect->unk1dd = 1;
            self->unk5f0 = 0;
        }
    }

    ((BattleModelObject*)((BattleModelObject*)self))->BattleModelObject::update();
}

struct Battle3A70E0Object9
{
    u8 unk00[0xF];
    u8 unk0f;
    u8 unk10[0x48];
    Battle3A70E0Object11* unk58;
    Battle3A70E0Object3* unk5c;
    u8 unk60[16];
    FieldVec4A unk70;
    u8 unk80[0x10];
    u8 unk90[64];
    u8 unkd0[64];
    u8 unk110[16];
    s32 unk120;
    u8 unk124[0x50];
    Battle3A70E0Object10* unk174;
    u8 unk178[0x5F];
    u8 unk1e3;
    s8 unk1e4;
    u8 unk1d9[0x2B];
    BattleShapeLines* unk204;
    u8 unk208[0x8];
    Battle3A70E0Object5* unk220;
    s32 unk224;
    Battle3A70E0Object6* unk228[3];
    s32 unk234[3];
    u8 unk240[0x300];
    u8 unk540[180];
    float unk5f4;
};

/** View of the debug object that func_00277A90 constructs for a model. */
struct Battle3A70E0Object11
{
    u8 unk00[0x94];
    s32 unk94;
    u8 unk98[0x8];
};

class Battle3A70E0Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34(s32 value0);

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44(s32 value0);
};

struct Battle3A70E0Object4Bits59d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle3A70E0Object4
{
    u8 unk00[0x59D];
    union
    {
        u8 unk59d;
        Battle3A70E0Object4Bits59d unk59d_bits;
    };
};

struct Battle3A70E0Object6
{
    u8 unk00[0x4];
    s32 unk04;
    s32 unk08;
};

struct Battle3A70E0Object5
{
    u8 unk00[0x820];
    Battle3A70E0Object6* unk820[3];
};

struct Battle3A70E0Object10
{
    u8 unk00[0x561];
    u8 unk561;
};

s32 func_004A1120(void* object0, const char* name);

void* func_00277A90(void* self);

/**
 * @brief Load the guard sphere, give it its own copy of the three palettes, and size it to its owner. It starts hidden.
 * @param self Guard sphere to load.
 * @param model_data Model file.
 * @param shape_data Shape file, or null.
 * @param owns_shape_data Nonzero when the sphere frees the shape file.
 * @return One, or zero when the model could not be made.
 */
s32 load_guts_guard_model(Battle3A70E0Object9* self, s32 model_data, s32 shape_data, s8 owns_shape_data)
{
    FieldVec4A scale;
    FieldVec4A target_scale;
    self->unk120 = shape_data;
    self->unk1e4 = owns_shape_data;
    func_004A70C0(self->unk540, (void*)model_data);
    float ambient_red = g_light_list->ambient.x;
    float ambient_green = g_light_list->ambient.y;
    float ambient_blue = g_light_list->ambient.z;

    s32 is_created = func_004A17F0(self->unk540, g_battle->app->display, g_update_list, g_light_list, g_display_manager, g_renderer, 0) & 0xFF;
    func_0049FF00(self->unk540, 1);
    func_0049FD50(self->unk540, 1);

    if (is_created == 0)
    {
        return 0;
    }

    LibLightList* lights = g_light_list;

    if (ambient_red < 0.0f)
    {
        ambient_red = 0.0f;
    }

    if (ambient_green < 0.0f)
    {
        ambient_green = 0.0f;
    }

    if (ambient_blue < 0.0f)
    {
        ambient_blue = 0.0f;
    }

    lights->ambient.x = ambient_red;
    lights->ambient.y = ambient_green;
    lights->ambient.z = ambient_blue;
    self->unk5c = (Battle3A70E0Object3*)func_004A0D10(self->unk540, D_3EA088);
    self->unk5c->func_slot34((s32)self->unk90);
    self->unk5c->func_slot44((s32)&self->unk70);
    self->unk5c->func_slot20((s32)self->unk60);

    Battle3A70E0Object11* debug_object = (Battle3A70E0Object11*)func_00100E70(0xA0, 241, D_3EA030);

    if (debug_object != 0)
    {
        debug_object = (Battle3A70E0Object11*)func_00277A90(debug_object);
    }

    self->unk58 = debug_object;
    self->unk58->unk94 = func_004A1120(self->unk540, 0);
    g_update_list->append_node(self->unk58, -1);

    if (shape_data != 0)
    {
        func_0046E860(self->unk110, (void*)((shape_data + 0x7F) & ~0x7F));
        func_0046E760(self->unk110, self->unk540);
        self->unk204 = new (254, D_3EA030) BattleShapeLines((FieldShapeResource*)self->unk110);
        battle_show_shape_lines(self->unk204);
    }

    func_004A0080(self->unk540, self->unk1e3 != 0, 0);
    Battle3A70E0Object4* entry = (Battle3A70E0Object4*)func_004A1120(self->unk540, 0);

    while (entry != 0)
    {
        entry->unk59d_bits.bit1 = 1;
        entry->unk59d_bits.bit0 = 1;
        entry = (Battle3A70E0Object4*)func_004A0690(self->unk540, entry);
    }

    self->unk220 = (Battle3A70E0Object5*)func_004A1120(self->unk540, (const char*)D_3EA090);
    self->unk224 = (s32)operator new[](0x1FD0, 281, D_3EA030);
    s32 palettes = (self->unk224 + 0x7F) & ~0x7F;
    memcpy((void*)palettes, (void*)(model_data + 0x14100), 0x1F50);
    s32 first_image_id = self->unk174->unk561 * 3 + 100;

    for (s32 i = 0; i < 3; i++)
    {
        u8* palette = (u8*)(palettes + D_3E9D20[i]);
        Battle3A70E0Object6* image = (Battle3A70E0Object6*)(palette + 0x10);
        self->unk228[i] = image;
        image->unk04 = first_image_id + i;
        printf(D_3EA0A0, first_image_id + i);
        image->unk08 = 1;
        self->unk234[i] = (s32)(palette + 0x100);
        self->unk220->unk820[i] = image;
    }

    for (s32 i = 0; i < 3; i++)
    {
        memset((void*)self->unk234[i], 0, 0x400);
    }

    lib_scene_set_hidden((LibEntryManager*)self->unk540, true);
    get_target_scale((Battle3B5900Object2*)self->unkd0, &target_scale, 1);
    scale = self->unk70 = target_scale;
    self->unk5f4 = 133.0f * scale.x;
    self->unk0f |= 4;
    return 1;
}

/** @brief Destroy the guard sphere, free its palettes and let its fragments end. */
BattleGutsGuardModel::~BattleGutsGuardModel()
{
    delete[] (u8*)palettes;
    palettes = 0;
    Battle3A6800Effect* fragments = this->fragments;

    if (fragments != 0)
    {
        fragments->unk1dd = 1;
        this->fragments = 0;
    }

    FlushCache(0);
}
