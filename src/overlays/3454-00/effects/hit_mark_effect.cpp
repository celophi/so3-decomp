#include "overlays/3454-00/effects/hit_mark_effect.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"

struct Battle3A5F90Object3
{
    FieldVec4A unk00;
};

struct Battle3A5F90Object2
{
    Battle3A5F90Object5* unk00;
    Battle3A5F90Object6* unk04;
    u8 unk08;
};

class Battle3A5F90Object5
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

    u8 unk04[0x26C];
    u8 unk270;
};

class Battle3A5F90Object6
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

    u8 unk04[0x26C];
    u8 unk270;
};

/**
 * @brief Show a hit mark near a point. The mark is moved a little at random.
 * @param self Hit marks of the battle.
 * @param point Where the hit landed.
 * @param kind 0 for damage to HP, 1 for damage to MP.
 */
void show_hit_mark(Battle3A5F90Object2* self, Battle3A5F90Object3* point, s32 kind)
{
    if (g_battle->status->phase > 6)
    {
        return;
    }

    FieldVec4A position = point->unk00;
    float* values = &position.x;
    u32 random_bits;
    float offset;

    // TODO: The Z axis is written apart with its own statement order, a loop over all three does not match.
    for (s32 i = 0; i < 2; i++)
    {
        random_bits = (lib_light_random() & 0x7FFFFF) | 0x3F800000;
        offset = *(float*)&random_bits - 1.0f;
        values[i] += 12.0f - 24.0f * offset;
    }

    random_bits = (lib_light_random() & 0x7FFFFF) | 0x3F800000;
    offset = *(float*)&random_bits - 1.0f;
    offset = 12.0f - 24.0f * offset;
    values[2] += offset;

    switch (kind)
    {
    case 0:
        self->unk00->unk270 = self->unk08;
        self->unk00->func_slot5C(&position, 1);
        break;
    case 1:
        self->unk04->unk270 = self->unk08;
        self->unk04->func_slot5C(&position, 1);
        break;
    }

    self->unk08 = 1;
}

struct Battle3A61C0Object
{
    u8 unk00[0xC];
    s32 unk0c;
};

/**
 * @brief Destroy the hit marks. The two particle objects belong to the effect manager.
 * @param self Hit marks to destroy.
 * @param flags Positive to also free the memory.
 * @return The hit marks.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A61C0(Battle3A61C0Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk0c = (s32)D_16ED10;

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3A6210Object10
{
    Battle3A6210Object* unk00;
    Battle3A6210Object6* unk04;
    s8 unk08;
    u8 unk09[0x3];
    s32 unk0c;
};

class Battle3A6210Object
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

    u8 unk04[0xB];
    u8 unk0f;
    u8 unk10[0xC0];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x134];
    s32 unk220;
    s32 unk224;
    s32 unk228;
    s32 unk22c;
    s32 unk230;
    u8 unk234[0xC];
    s32 unk240;
    u8 unk244[0xC];
    FieldVec4A unk250;
    s32 unk260;
    float unk264;
    s32 unk268;
    float unk26c;
    s8 unk270;
};

class Battle3A6210Object6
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

    u8 unk04[0xB];
    u8 unk0f;
    u8 unk10[0xC0];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x134];
    s32 unk220;
    s32 unk224;
    s32 unk228;
    s32 unk22c;
    s32 unk230;
    u8 unk234[0xC];
    s32 unk240;
    u8 unk244[0xC];
    FieldVec4A unk250;
    s32 unk260;
    float unk264;
    s32 unk268;
    float unk26c;
    s8 unk270;
};

struct Battle3A6210Object11
{
    u8 unk00[0x8];
};

struct Battle3A6210ObjectLayout
{
    s32 unk00;
    u8 unk04[0xB];
    u8 unk0f;
    u8 unk10[0xC0];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x134];
    s32 unk220;
    s32 unk224;
    s32 unk228;
    s32 unk22c;
    s32 unk230;
    u8 unk234[0xC];
    s32 unk240;
    u8 unk244[0xC];
    FieldVec4A unk250;
    s32 unk260;
    float unk264;
    s32 unk268;
    float unk26c;
    s8 unk270;
};

struct Battle3A6210Object6Layout
{
    s32 unk00;
    u8 unk04[0xB];
    u8 unk0f;
    u8 unk10[0xC0];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x134];
    s32 unk220;
    s32 unk224;
    s32 unk228;
    s32 unk22c;
    s32 unk230;
    u8 unk234[0xC];
    s32 unk240;
    u8 unk244[0xC];
    FieldVec4A unk250;
    s32 unk260;
    float unk264;
    s32 unk268;
    float unk26c;
    s8 unk270;
};

struct Battle3A6210ObjectLayoutInit : Battle3A6210ObjectLayout
{
    Battle3A6210ObjectLayoutInit()
    {
    construct_battle_model_object(this);
    }

    ~Battle3A6210ObjectLayoutInit();
};

struct Battle3A6210ObjectLayoutMade : Battle3A6210ObjectLayoutInit
{
    Battle3A6210ObjectLayoutMade()
    {
    func_003B60D0((Battle3B60D0Object2*)unkd0);
    unk00 = (s32)D_16F5E0;
    unke8 = (s32)D_16F600;
    unk00 = (s32)D_16E720;
    unke8 = (s32)D_16E740;
    unk224 = 0;
    unk220 = 0;
    unk228 = 0;
    unk22c = 0;
    unk230 = 0;
    unk00 = (s32)D_16E6C0;
    unke8 = (s32)D_16E6E0;
    unk260 = 40;
    unk270 = 1;
    unk240 = (s32) operator new[](160, 0);

    if (unk240 != 0)
    {
        for (s32 i = 0; i < 40; i++)
        {
            ((s32*)unk240)[i] = 0;
        }
    }
    }
};

struct Battle3A6210Object6LayoutInit2 : Battle3A6210Object6Layout
{
    Battle3A6210Object6LayoutInit2()
    {
    construct_battle_model_object(this);
    }

    ~Battle3A6210Object6LayoutInit2();
};

struct Battle3A6210Object6LayoutMade2 : Battle3A6210Object6LayoutInit2
{
    Battle3A6210Object6LayoutMade2()
    {
    func_003B60D0((Battle3B60D0Object2*)unkd0);
    unk00 = (s32)D_16F5E0;
    unke8 = (s32)D_16F600;
    unk00 = (s32)D_16E720;
    unke8 = (s32)D_16E740;
    unk224 = 0;
    unk220 = 0;
    unk228 = 0;
    unk22c = 0;
    unk230 = 0;
    unk00 = (s32)D_16E6C0;
    unke8 = (s32)D_16E6E0;
    unk260 = 40;
    unk270 = 1;
    unk240 = (s32) operator new[](160, 0);

    if (unk240 != 0)
    {
        for (s32 i = 0; i < 40; i++)
        {
            ((s32*)unk240)[i] = 0;
        }
    }
    }
};

/**
 * @brief Construct the hit marks and load the two particle objects, one for HP damage and one for MP damage.
 * @param self Hit marks to construct.
 * @return The hit marks.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A6210(Battle3A6210Object10* self)
{
    Battle3A6210Object11 file_list;
    FieldVec4A hp_light_color;
    FieldVec4A mp_light_color;
    self->unk0c = (s32)D_16ED10;
    set_indexed_data((CachedDescriptorF2520*)&file_list, (BattleIndexedDataBlock*)g_battle->status->common_file);
    Battle3A6210Object* hp_mark = (Battle3A6210Object*)new (0) Battle3A6210ObjectLayoutMade;

    if (hp_mark != 0 && hp_mark->func_slot50(battle_get_indexed_entry((BattleIndexedData*)&file_list, 1), 0, 0) & 0xFF &&
        battle_add_effect_entry(g_battle->app->effects, hp_mark, 1, 0) >= 0)
    {
        self->unk00 = hp_mark;
        hp_light_color.x = 1.0f;
        hp_light_color.y = 0.5f;
        hp_light_color.z = 0.0f;
        hp_mark->unk250 = hp_light_color;
        hp_mark->unk264 = 0.5f;
        hp_mark->unk268 = 0x3D088889;
        hp_mark->unk26c = 300.0f;
        hp_mark->unk0f |= 4;
    }

    Battle3A6210Object6* mp_mark = (Battle3A6210Object6*)new (0) Battle3A6210Object6LayoutMade2;

    if (mp_mark != 0 && mp_mark->func_slot50(battle_get_indexed_entry((BattleIndexedData*)&file_list, 2), 0, 0) & 0xFF &&
        battle_add_effect_entry(g_battle->app->effects, mp_mark, 1, 0) >= 0)
    {
        self->unk04 = mp_mark;
        mp_light_color.x = 1.0f;
        mp_light_color.y = 0.6f;
        mp_light_color.z = 0.9f;
        mp_mark->unk250 = mp_light_color;
        mp_mark->unk264 = 0.5f;
        mp_mark->unk268 = 0x3D088889;
        mp_mark->unk26c = 300.0f;
        mp_mark->unk0f |= 4;
    }

    self->unk08 = 1;
    return self;
}
