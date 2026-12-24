#include "include_asm.h"
#include "overlays/3454-00/text_003D1A40.h"
#include "main/archive.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/dust_effect.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/lib/grid_types.h"
#include "overlays/3454-00/text_003C1A40.h"
#include "overlays/3454-00/battle_packets.h"
#include "overlays/3454-00/battle_data.h"
#include "main/resident_data.h"
#include "overlays/lib/field_runtime.h"
#include "main/object.h"
#include "main/main.h"
#include "main/packet.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/clip_region.h"

void func_4D00B0(void* object);

void resident_packet_submit(void* owner, void* object);

typedef struct ConstantByteSetterOwnertext_003D1A40
{
    u8 unk00[0x60];
    u8 unk60;
} ConstantByteSetterOwnertext_003D1A40;

void func_003D1A40(void* object)
{
}

s32 func_003D1A50(void* object)
{
    return 0;
}

void func_003D1A60(void* object)
{
}

void func_003D1A70(void* object)
{
}

void func_003D1A80(void* object)
{
}

s32 func_003D1A90(void* object)
{
    return 0;
}

void func_003D1AA0(void* object)
{
}

void func_003D1AB0(void* object)
{
}

void func_003D1AC0(void* object)
{
}

void func_003D1AD0(void* object)
{
}

void func_003D1AE0(void* object)
{
}

s32 func_003D1AF0(void* object)
{
    return 0;
}

void func_003D1B00(void* object)
{
}

s32 func_003D1B10(void* object)
{
    return 0;
}

void func_003D1B20(void* object)
{
}

float func_003D1B30(void* object)
{
    return 0.0f;
}

void func_003D1B40(void* object)
{
}

void func_003D1B50(void* object)
{
}

s32 func_003D1B60(void* object)
{
    return 0;
}

void func_003D1B70(void* object)
{
}

s32 func_003D1B80(void* object)
{
    return 0;
}

void func_003D1B90(void* object)
{
}

float func_003D1BA0(void* object)
{
    return 0.0f;
}

s32 func_003D1BB0(void* object)
{
    return 0;
}

void func_003D1BC0(void* object)
{
}

float func_003D1BD0(void* object)
{
    return 100.0f;
}

void func_003D1BE0(void* object)
{
}

void func_003D1BF0(void* object)
{
}

void func_003D1C00(void* object)
{
}

void func_003D1C10(void* object)
{
}

void func_003D1C20(void* object)
{
}

void func_003D1C30(void* object)
{
}

void func_003D1C40(void* object)
{
}

s32 func_003D1C50(void* object)
{
    return 0;
}

void func_003D1C60(void* object)
{
}

void func_003D1C70(void* object)
{
}

void func_003D1C80(void* object)
{
}

s32 func_003D1C90(void* object)
{
    return 0;
}

void func_003D1CA0(void* object)
{
}

void func_003D1CB0(void* object)
{
}

void func_003D1CC0(void* object)
{
}

void func_003D1CD0(void* object)
{
}

void func_003D1CE0(void* object)
{
}

s32 func_003D1CF0(void* object)
{
    return 0;
}

void func_003D1D00(void* object)
{
}

s32 func_003D1D10(void* object)
{
    return 0;
}

void func_003D1D20(void* object)
{
}

float func_003D1D30(void* object)
{
    return 0.0f;
}

void func_003D1D40(void* object)
{
}

void func_003D1D50(void* object)
{
}

s32 func_003D1D60(void* object)
{
    return 0;
}

void func_003D1D70(void* object)
{
}

s32 func_003D1D80(void* object)
{
    return 0;
}

void func_003D1D90(void* object)
{
}

float func_003D1DA0(void* object)
{
    return 0.0f;
}

s32 func_003D1DB0(void* object)
{
    return 0;
}

void func_003D1DC0(void* object)
{
}

float func_003D1DD0(void* object)
{
    return 100.0f;
}

void func_003D1DE0(void* object)
{
}

void func_003D1DF0(void* object)
{
}

void func_003D1E00(void* object)
{
}

void func_003D1E10(void* object)
{
}

void func_003D1E20(void* object)
{
}

void func_003D1E30(void* object)
{
}

void func_003D1E40(void* object)
{
}

s32 func_003D1E50(void* object)
{
    return 0;
}

void func_003D1E60(void* object)
{
}

void func_003D1E70(void* object)
{
}

void func_003D1E80(void* object)
{
}

s32 func_003D1E90(void* object)
{
    return 0;
}

void func_003D1EA0(void* object)
{
}

void func_003D1EB0(void* object)
{
}

void func_003D1EC0(void* object)
{
}

void func_003D1ED0(void* object)
{
}

void func_003D1EE0(void* object)
{
}

s32 func_003D1EF0(void* object)
{
    return 0;
}

void func_003D1F00(void* object)
{
}

s32 func_003D1F10(void* object)
{
    return 0;
}

void func_003D1F20(void* object)
{
}

float func_003D1F30(void* object)
{
    return 0.0f;
}

void func_003D1F40(void* object)
{
}

void func_003D1F50(void* object)
{
}

s32 func_003D1F60(void* object)
{
    return 0;
}

void func_003D1F70(void* object)
{
}

s32 func_003D1F80(void* object)
{
    return 0;
}

void func_003D1F90(void* object)
{
}

float func_003D1FA0(void* object)
{
    return 0.0f;
}

s32 func_003D1FB0(void* object)
{
    return 0;
}

void func_003D1FC0(void* object)
{
}

float func_003D1FD0(void* object)
{
    return 100.0f;
}

void func_003D1FE0(void* object)
{
}

void func_003D1FF0(void* object)
{
}

void func_003D2000(void* object)
{
}

void func_003D2010(void* object)
{
}

void func_003D2020(void* object)
{
}

void func_003D2030(void* object)
{
}

void func_003D2040(void* object)
{
}

s32 func_003D2050(void* object)
{
    return 0;
}

void func_003D2060(void* object)
{
}

void func_003D2070(void* object)
{
}

void func_003D2080(void* object)
{
}

s32 func_003D2090(void* object)
{
    return 0;
}

void func_003D20A0(void* object)
{
}

void func_003D20B0(void* object)
{
}

void func_003D20C0(void* object)
{
}

void func_003D20D0(void* object)
{
}

void func_003D20E0(void* object)
{
}

s32 func_003D20F0(void* object)
{
    return 0;
}

void func_003D2100(void* object)
{
}

s32 func_003D2110(void* object)
{
    return 0;
}

void func_003D2120(void* object)
{
}

float func_003D2130(void* object)
{
    return 0.0f;
}

void func_003D2140(void* object)
{
}

void func_003D2150(void* object)
{
}

s32 func_003D2160(void* object)
{
    return 0;
}

void func_003D2170(void* object)
{
}

s32 func_003D2180(void* object)
{
    return 0;
}

void func_003D2190(void* object)
{
}

float func_003D21A0(void* object)
{
    return 0.0f;
}

s32 func_003D21B0(void* object)
{
    return 0;
}

void func_003D21C0(void* object)
{
}

float func_003D21D0(void* object)
{
    return 100.0f;
}

void func_003D21E0(void* object)
{
}

void func_003D21F0(void* object)
{
}

void func_003D2200(void* object)
{
}

void func_003D2210(void* object)
{
}

void func_003D2220(void* object)
{
}

void func_003D2230(void* object)
{
}

void func_003D2240(void* object)
{
}

s32 func_003D2250(void* object)
{
    return 0;
}

void func_003D2260(void* object)
{
}

void func_003D2270(void* object)
{
}

void func_003D2280(void* object)
{
}

s32 func_003D2290(void* object)
{
    return 0;
}

void func_003D22A0(void* object)
{
}

void func_003D22B0(void* object)
{
}

void func_003D22C0(void* object)
{
}

void func_003D22D0(void* object)
{
}

void func_003D22E0(void* object)
{
}

s32 func_003D22F0(void* object)
{
    return 0;
}

void func_003D2300(void* object)
{
}

s32 func_003D2310(void* object)
{
    return 0;
}

void func_003D2320(void* object)
{
}

float func_003D2330(void* object)
{
    return 0.0f;
}

void func_003D2340(void* object)
{
}

void func_003D2350(void* object)
{
}

s32 func_003D2360(void* object)
{
    return 0;
}

void func_003D2370(void* object)
{
}

s32 func_003D2380(void* object)
{
    return 0;
}

void func_003D2390(void* object)
{
}

float func_003D23A0(void* object)
{
    return 0.0f;
}

struct Battle3D23B0Object
{
    s32 unk00;
    s8 unk04;
    u8 unk05[0x3];
    s32 unk08;
    u8 unk0c[0x8];
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
};

extern u8 D_15BE40[];
extern u8 D_16DCE8[];
extern u8 D_170A60[];
extern u8 D_170990[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003D23B0(Battle3D23B0Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_16DCE8;
    self->unk00 = (s32)D_170A60;
    self->unk08 = 0;
    self->unk00 = (s32)D_170990;
    self->unk04 = 0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk24 = 0;
    return self;
}

class Battle3D2410Object;

struct Battle3D2410Object2
{
    s32 unk00;
    u8 unk04[0x14];
    s32 unk18;
    Battle3D2410Object* unk1c;
    u8 unk20[0x4];
    s32 unk24;
};

struct Battle3D2410ObjectBase
{
    u8 unk00[0x10];
};

class Battle3D2410Object : public Battle3D2410ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_170990[];
extern u8 func_00398F80[];
extern u8 D_435020[];

void func_00142B20(s32 value0, void* object1, void* object2, s32 value3);

extern u8 func_00398D60[];
extern u8 D_170A60[];
extern u8 D_16DCE8[];
extern u8 D_15BE40[];

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003D2410(Battle3D2410Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_170990;
        func_00142B20(self->unk18, func_00398F80, D_435020, 0);
        Battle3D2410Object* target = self->unk1c;

        if (target != 0)
        {
            target->func_slot08(1);
        }

        func_00142B20(self->unk24, func_00398D60, D_435020, 0);

        if (self != 0)
        {
            self->unk00 = (s32)D_170A60;

            if (self != 0)
            {
                self->unk00 = (s32)D_16DCE8;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE40;
                }
            }
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D24F0);

u8* func_003D2A50(u8* object, s32 index)
{
    return *(u8**)(object + 0x14) + index * 240;
}

u8* func_003D2A70(u8* object, s32 row, s32 column)
{
    s32 width = *(s32*)(object + 0x10) - 1;
    u8* data = *(u8**)(object + 0x20);
    return data + (row * width + column) * 64;
}

u32 func_003D2A90(u8* object)
{
    return *(u32*)(object + 0x1C);
}

u32 func_003D2AA0(u8* object)
{
    return *(u32*)(object + 0xC);
}

u32 func_003D2AB0(u8* object)
{
    return *(u32*)(object + 0x10);
}

s32 func_003D2AC0(void* object)
{
    return 35;
}

class Battle3D2AD0Object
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

    virtual void func_slot58(s32 value0, s32 value1);

    u8 unk04[0x8];
    s32 unk0c;
    s32 unk10;
};

struct Battle3D2AD0Object2
{
    u8 unk00[0xC];
    s32 unk0c;
    s32 unk10;
};

void func_003D2AD0(Battle3D2AD0Object* self, Battle3D2AD0Object2* object)
{
    self->unk0c = object->unk0c;
    self->unk10 = object->unk10;
    self->func_slot58(self->unk0c, self->unk10);
}

struct Battle3D2B10Object
{
    s32 unk00;
    s8 unk04;
    u8 unk05[0x3];
    s32 unk08;
    u8 unk0c[0x8];
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
};

extern u8 D_15BE40[];
extern u8 D_16DCE8[];
extern u8 D_170A60[];
extern u8 D_1708C0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003D2B10(Battle3D2B10Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_16DCE8;
    self->unk00 = (s32)D_170A60;
    self->unk08 = 0;
    self->unk00 = (s32)D_1708C0;
    self->unk04 = 0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk24 = 0;
    return self;
}

class Battle3D2B70Object;

struct Battle3D2B70Object2
{
    s32 unk00;
    u8 unk04[0x14];
    s32 unk18;
    Battle3D2B70Object* unk1c;
    u8 unk20[0x4];
    s32 unk24;
};

struct Battle3D2B70ObjectBase
{
    u8 unk00[0x10];
};

class Battle3D2B70Object : public Battle3D2B70ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_1708C0[];
struct Battle3A5BA0Object;

void* func_003A5BA0(Battle3A5BA0Object* self, s16 value);

extern u8 D_435020[];

void func_00142B20(s32 value0, void* object1, void* object2, s32 value3);

extern u8 func_00398D60[];
extern u8 D_170A60[];
extern u8 D_16DCE8[];
extern u8 D_15BE40[];

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003D2B70(Battle3D2B70Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1708C0;
        func_00142B20(self->unk18, (void*)func_003A5BA0, D_435020, 0);
        Battle3D2B70Object* target = self->unk1c;

        if (target != 0)
        {
            target->func_slot08(1);
        }

        func_00142B20(self->unk24, func_00398D60, D_435020, 0);

        if (self != 0)
        {
            self->unk00 = (s32)D_170A60;

            if (self != 0)
            {
                self->unk00 = (s32)D_16DCE8;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE40;
                }
            }
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D2C50);

u8* func_003D31B0(u8* object, s32 index)
{
    return *(u8**)(object + 0x14) + index * 192;
}

u8* func_003D31D0(u8* object, s32 row, s32 column)
{
    s32 width = *(s32*)(object + 0x10) - 1;
    u8* data = *(u8**)(object + 0x20);
    return data + (row * width + column) * 64;
}

u32 func_003D31F0(u8* object)
{
    return *(u32*)(object + 0xC);
}

u32 func_003D3200(u8* object)
{
    return *(u32*)(object + 0x10);
}

s32 func_003D3210(void* object)
{
    return 35;
}

/** Partial receiver callback interface with a method at offset 0x58. */
class FieldCallbackDispatch58
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34();

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual void slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void callback(u32 first, u32 second);
};

#pragma push
#pragma inline_depth(6)
void func_003D3220(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
}
#pragma pop

#pragma push
#pragma inline_depth(6)
FieldDebrisParticleArray::FieldDebrisParticleArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}
#pragma pop

u8* func_003D32C0(u8* object, s32 index)
{
    return *(u8**)(object + 0x14) + index * 192;
}

u8* func_003D32E0(u8* object, s32 row, s32 column)
{
    s32 width = *(s32*)(object + 0x10) - 1;
    u8* data = *(u8**)(object + 0x20);
    return data + (row * width + column) * 64;
}

u32 func_003D3300(u8* object)
{
    return *(u32*)(object + 0x1C);
}

u32 func_003D3310(u8* object)
{
    return *(u32*)(object + 0xC);
}

u32 func_003D3320(u8* object)
{
    return *(u32*)(object + 0x10);
}

s32 func_003D3330(void* object)
{
    return 35;
}

s32 func_003D3340(u8* object)
{
    return *(u32*)(object + 0x14) != 0;
}

#pragma push
#pragma inline_depth(6)
void func_003D3350(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
}
#pragma pop

FieldFootstepDustParticleArray::FieldFootstepDustParticleArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

u8* func_003D33F0(u8* object, s32 index)
{
    return *(u8**)(object + 0x14) + index * 144;
}

u8* func_003D3410(u8* object, s32 row, s32 column)
{
    s32 width = *(s32*)(object + 0x10) - 1;
    u8* data = *(u8**)(object + 0x20);
    return data + (row * width + column) * 64;
}

u32 func_003D3430(u8* object)
{
    return *(u32*)(object + 0x1C);
}

u32 func_003D3440(u8* object)
{
    return *(u32*)(object + 0xC);
}

u32 func_003D3450(u8* object)
{
    return *(u32*)(object + 0x10);
}

s32 func_003D3460(void* object)
{
    return 1;
}

#pragma push
#pragma inline_depth(6)
/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param other Grid whose size is copied.
 */
void FieldDebrisParticleArray::copy_settings(const FieldDebrisParticleArray* other)
{
    cell_count = other->cell_count;
    columns = other->columns;
    resize(cell_count, columns);
}
#pragma pop

struct Battle3D34B0Object
{
    s32 unk00;
    s8 unk04;
    u8 unk05[0x3];
    s32 unk08;
    u8 unk0c[0x8];
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
};

extern u8 D_15BE40[];
extern u8 D_16DCE8[];
extern u8 D_170A60[];
extern u8 D_170650[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003D34B0(Battle3D34B0Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_16DCE8;
    self->unk00 = (s32)D_170A60;
    self->unk08 = 0;
    self->unk00 = (s32)D_170650;
    self->unk04 = 0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk24 = 0;
    return self;
}

FieldPrecipitationCellArray::~FieldPrecipitationCellArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D35F0);

u8* func_003D3B50(u8* object, s32 index)
{
    return *(u8**)(object + 0x14) + index * 192;
}

u8* func_003D3B70(u8* object, s32 row, s32 column)
{
    s32 width = *(s32*)(object + 0x10) - 1;
    u8* data = *(u8**)(object + 0x20);
    return data + (row * width + column) * 64;
}

u32 func_003D3B90(u8* object)
{
    return *(u32*)(object + 0xC);
}

u32 func_003D3BA0(u8* object)
{
    return *(u32*)(object + 0x10);
}

s32 func_003D3BB0(void* object)
{
    return 35;
}

class Battle3D3BC0Object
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

    virtual void func_slot58(s32 value0, s32 value1);

    u8 unk04[0x8];
    s32 unk0c;
    s32 unk10;
};

struct Battle3D3BC0Object2
{
    u8 unk00[0xC];
    s32 unk0c;
    s32 unk10;
};

void func_003D3BC0(Battle3D3BC0Object* self, Battle3D3BC0Object2* object)
{
    self->unk0c = object->unk0c;
    self->unk10 = object->unk10;
    self->func_slot58(self->unk0c, self->unk10);
}

#pragma push
#pragma inline_depth(7)
FieldGrid60::FieldGrid60()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    active = 0;
    rows = 0;
    row_storage = 0;
}
#pragma pop

class Battle3D3C60Object;

struct Battle3D3C60Object2
{
    s32 unk00;
    u8 unk04[0x14];
    s32 unk18;
    Battle3D3C60Object* unk1c;
    u8 unk20[0x4];
    s32 unk24;
};

struct Battle3D3C60ObjectBase
{
    u8 unk00[0x10];
};

class Battle3D3C60Object : public Battle3D3C60ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_170580[];
struct Battle3BE5B0Object2;

void* func_003BE5B0(Battle3BE5B0Object2* self, s16 value);

extern u8 D_435020[];

void func_00142B20(s32 value0, void* object1, void* object2, s32 value3);

extern u8 func_00398D60[];
extern u8 D_170A60[];
extern u8 D_16DCE8[];
extern u8 D_15BE40[];

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003D3C60(Battle3D3C60Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_170580;
        func_00142B20(self->unk18, (void*)func_003BE5B0, D_435020, 0);
        Battle3D3C60Object* target = self->unk1c;

        if (target != 0)
        {
            target->func_slot08(1);
        }

        func_00142B20(self->unk24, func_00398D60, D_435020, 0);

        if (self != 0)
        {
            self->unk00 = (s32)D_170A60;

            if (self != 0)
            {
                self->unk00 = (s32)D_16DCE8;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE40;
                }
            }
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D3D40);

u8* func_003D4290(u8* object, s32 index)
{
    return *(u8**)(object + 0x14) + index * 128;
}

u8* func_003D42A0(u8* object, s32 row, s32 column)
{
    s32 width = *(s32*)(object + 0x10) - 1;
    u8* data = *(u8**)(object + 0x20);
    return data + (row * width + column) * 64;
}

u32 func_003D42C0(u8* object)
{
    return *(u32*)(object + 0xC);
}

u32 func_003D42D0(u8* object)
{
    return *(u32*)(object + 0x10);
}

s32 func_003D42E0(void* object)
{
    return 35;
}

#pragma push
#pragma inline_depth(6)
void func_003D42F0(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
}
#pragma pop

struct Battle3D4330Object
{
    s32 unk00;
    s8 unk04;
    u8 unk05[0x3];
    s32 unk08;
    u8 unk0c[0x8];
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
};

extern u8 D_15BE40[];
extern u8 D_16DCE8[];
extern u8 D_170A60[];
extern u8 D_1704B0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003D4330(Battle3D4330Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_16DCE8;
    self->unk00 = (s32)D_170A60;
    self->unk08 = 0;
    self->unk00 = (s32)D_1704B0;
    self->unk04 = 0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk24 = 0;
    return self;
}

u8* func_003D4390(u8* object, s32 index)
{
    return *(u8**)(object + 0x14) + index * 272;
}

u8* func_003D43B0(u8* object, s32 row, s32 column)
{
    s32 width = *(s32*)(object + 0x10) - 1;
    u8* data = *(u8**)(object + 0x20);
    return data + (row * width + column) * 64;
}

u32 func_003D43D0(u8* object)
{
    return *(u32*)(object + 0x1C);
}

u32 func_003D43E0(u8* object)
{
    return *(u32*)(object + 0xC);
}

u32 func_003D43F0(u8* object)
{
    return *(u32*)(object + 0x10);
}

s32 func_003D4400(void* object)
{
    return 35;
}

s32 func_003D4410(u8* object)
{
    return *(u32*)(object + 0x14) != 0;
}

#pragma push
#pragma inline_depth(6)
void func_003D4420(void* object, const void* source)
{
    u32* destinationWords = (u32*)object;
    const u32* sourceWords = (const u32*)source;
    destinationWords[3] = sourceWords[3];
    destinationWords[4] = sourceWords[4];
    ((FieldCallbackDispatch58*)object)->callback(destinationWords[3], destinationWords[4]);
}
#pragma pop

struct Battle3D4460Object
{
    s32 unk00;
    s8 unk04;
    u8 unk05[0x3];
    s32 unk08;
    u8 unk0c[0x8];
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
};

extern u8 D_15BE40[];
extern u8 D_16DCE8[];
extern u8 D_170A60[];
extern u8 D_1703E0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003D4460(Battle3D4460Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_16DCE8;
    self->unk00 = (s32)D_170A60;
    self->unk08 = 0;
    self->unk00 = (s32)D_1703E0;
    self->unk04 = 0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk24 = 0;
    return self;
}

class Battle3D44C0Object;

struct Battle3D44C0Object2
{
    s32 unk00;
    u8 unk04[0x14];
    s32 unk18;
    Battle3D44C0Object* unk1c;
    u8 unk20[0x4];
    s32 unk24;
};

struct Battle3D44C0ObjectBase
{
    u8 unk00[0x10];
};

class Battle3D44C0Object : public Battle3D44C0ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_1703E0[];
struct Battle39C2C0Object2;

void* func_0039C2C0(Battle39C2C0Object2* self, s16 value);

extern u8 D_435020[];

void func_00142B20(s32 value0, void* object1, void* object2, s32 value3);

extern u8 func_00398D60[];
extern u8 D_170A60[];
extern u8 D_16DCE8[];
extern u8 D_15BE40[];

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003D44C0(Battle3D44C0Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1703E0;
        func_00142B20(self->unk18, (void*)func_0039C2C0, D_435020, 0);
        Battle3D44C0Object* target = self->unk1c;

        if (target != 0)
        {
            target->func_slot08(1);
        }

        func_00142B20(self->unk24, func_00398D60, D_435020, 0);

        if (self != 0)
        {
            self->unk00 = (s32)D_170A60;

            if (self != 0)
            {
                self->unk00 = (s32)D_16DCE8;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE40;
                }
            }
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D45A0);

u8* func_003D4B00(u8* object, s32 index)
{
    return *(u8**)(object + 0x14) + index * 224;
}

u8* func_003D4B20(u8* object, s32 row, s32 column)
{
    s32 width = *(s32*)(object + 0x10) - 1;
    u8* data = *(u8**)(object + 0x20);
    return data + (row * width + column) * 64;
}

u32 func_003D4B40(u8* object)
{
    return *(u32*)(object + 0x1C);
}

u32 func_003D4B50(u8* object)
{
    return *(u32*)(object + 0xC);
}

u32 func_003D4B60(u8* object)
{
    return *(u32*)(object + 0x10);
}

s32 func_003D4B70(void* object)
{
    return 1;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Copy another grid's size and resize this grid to match.
 * @param source Grid to copy.
 */
void LibGridB0::copy_settings(const LibClass173A40* source)
{
    cell_count = source->cell_count;
    columns = source->columns;
    resize(cell_count, columns);
}
#pragma pop

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D4BC0);

struct Battle3D5120Object
{
    s32 unk00;
    u8 unk04[0x2C];
    s32 unk30;
    s32 unk34;
    s8 unk38;
    u8 unk39[0x7];
    s32 unk40;
    u8 unk44[0x84];
    s32 unkc8;
    u8 unkcc[0xC];
    s8 unkd8;
};

extern u8 D_15BE40[];
extern u8 D_16DCE8[];
extern u8 D_16DCF8[];
extern u8 D_16DCD8[];
extern u8 D_16E5B0[];
extern u8 D_1703D0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003D5120(Battle3D5120Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_16DCE8;
    self->unk00 = (s32)D_16DCF8;
    self->unk00 = (s32)D_16DCD8;
    self->unk30 = 0;
    self->unk34 = 0;
    self->unk38 = 0;
    self->unk00 = (s32)D_16E5B0;
    self->unk40 = 0;
    self->unkc8 = -1;
    self->unkd8 = 0;
    self->unk00 = (s32)D_1703D0;
    return self;
}

struct Battle3D5190Object2
{
    s32 unk00;
    u8 unk04[0xC4];
    s32 unkc8;
};

struct Battle3D5190Object
{
    u8 unk00[0x78];
    s32 unk78;
    s8 unk7c;
};

extern u8 D_1703D0[];
extern u8 D_16E5B0[];
extern u8 D_16DCD8[];
extern u8 D_16DCF8[];
extern u8 D_16DCE8[];
extern u8 D_15BE40[];

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003D5190(Battle3D5190Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1703D0;

        if (self != 0)
        {
            self->unk00 = (s32)D_16E5B0;
            s32 valuec8 = self->unkc8;

            if (valuec8 >= 0)
            {
                BattleData_18_c0* target = D_1B6468->unk18->unkc0;

                if (target != 0)
                {
                    Battle3D5190Object* target2 = (Battle3D5190Object*)(((BattleData_18_c0_4*)*(s32*)&target->unk04)->unk14 + (valuec8 << 7));
                    target2->unk7c = 1;
                    target2->unk78 = 0;
                }

                self->unkc8 = -1;
            }

            if (self != 0)
            {
                self->unk00 = (s32)D_16DCD8;

                if (self != 0)
                {
                    self->unk00 = (s32)D_16DCF8;

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_16DCE8;

                        if (self != 0)
                        {
                            self->unk00 = (s32)D_15BE40;
                        }
                    }
                }
            }
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

class Battle3D5280Object;

struct Battle3D5280Object2
{
    s32 unk00;
    u8 unk04[0x14];
    s32 unk18;
    Battle3D5280Object* unk1c;
    u8 unk20[0x4];
    s32 unk24;
};

struct Battle3D5280ObjectBase
{
    u8 unk00[0x10];
};

class Battle3D5280Object : public Battle3D5280ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_1704B0[];
extern u8 D_435020[];

void func_00142B20(s32 value0, void* object1, void* object2, s32 value3);

extern u8 func_00398D60[];
extern u8 D_170A60[];
extern u8 D_16DCE8[];
extern u8 D_15BE40[];

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003D5280(Battle3D5280Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1704B0;
        func_00142B20(self->unk18, (void*)func_003D5190, D_435020, 0);
        Battle3D5280Object* target = self->unk1c;

        if (target != 0)
        {
            target->func_slot08(1);
        }

        func_00142B20(self->unk24, func_00398D60, D_435020, 0);

        if (self != 0)
        {
            self->unk00 = (s32)D_170A60;

            if (self != 0)
            {
                self->unk00 = (s32)D_16DCE8;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE40;
                }
            }
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D5360);

struct Battle3D58C0Object
{
    s32 unk00;
    u8 unk04[0x2C];
    s32 unk30;
    s32 unk34;
    s8 unk38;
};

extern u8 D_15BE40[];
extern u8 D_16DCE8[];
extern u8 D_16DCF8[];
extern u8 D_16DCD8[];
extern u8 D_1703C0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003D58C0(Battle3D58C0Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_16DCE8;
    self->unk00 = (s32)D_16DCF8;
    self->unk00 = (s32)D_16DCD8;
    self->unk30 = 0;
    self->unk34 = 0;
    self->unk38 = 0;
    self->unk00 = (s32)D_1703C0;
    return self;
}

struct Battle3D5910Object
{
    s32 unk00;
};

extern u8 D_1703C0[];
extern u8 D_16DCD8[];
extern u8 D_16DCF8[];
extern u8 D_16DCE8[];
extern u8 D_15BE40[];

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003D5910(Battle3D5910Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1703C0;

        if (self != 0)
        {
            self->unk00 = (s32)D_16DCD8;

            if (self != 0)
            {
                self->unk00 = (s32)D_16DCF8;

                if (self != 0)
                {
                    self->unk00 = (s32)D_16DCE8;

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_15BE40;
                    }
                }
            }
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

#pragma push
#pragma inline_depth(7)
FieldGridB0::~FieldGridB0()
{
    delete[] cell_storage;
    delete active;
    delete[] row_storage;
}
#pragma pop

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D5A80);

struct Battle3D5FE0Object
{
    s32 unk00;
    u8 unk04[0x2C];
    s32 unk30;
    s32 unk34;
    s8 unk38;
};

extern u8 D_15BE40[];
extern u8 D_16DCE8[];
extern u8 D_16DCF8[];
extern u8 D_16DCD8[];
extern u8 D_1703C0[];
extern u8 D_1703B0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003D5FE0(Battle3D5FE0Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_16DCE8;
    self->unk00 = (s32)D_16DCF8;
    self->unk00 = (s32)D_16DCD8;
    self->unk30 = 0;
    self->unk34 = 0;
    self->unk38 = 0;
    self->unk00 = (s32)D_1703C0;
    self->unk00 = (s32)D_1703B0;
    return self;
}

struct Battle3D6040Object
{
    s32 unk00;
};

extern u8 D_1703B0[];
extern u8 D_1703C0[];
extern u8 D_16DCD8[];
extern u8 D_16DCF8[];
extern u8 D_16DCE8[];
extern u8 D_15BE40[];

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003D6040(Battle3D6040Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1703B0;

        if (self != 0)
        {
            self->unk00 = (s32)D_1703C0;

            if (self != 0)
            {
                self->unk00 = (s32)D_16DCD8;

                if (self != 0)
                {
                    self->unk00 = (s32)D_16DCF8;

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_16DCE8;

                        if (self != 0)
                        {
                            self->unk00 = (s32)D_15BE40;
                        }
                    }
                }
            }
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

class Battle3D60E0Object;

struct Battle3D60E0Object2
{
    s32 unk00;
    u8 unk04[0x14];
    s32 unk18;
    Battle3D60E0Object* unk1c;
    u8 unk20[0x4];
    s32 unk24;
};

struct Battle3D60E0ObjectBase
{
    u8 unk00[0x10];
};

class Battle3D60E0Object : public Battle3D60E0ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_1707F0[];
extern u8 D_435020[];

void func_00142B20(s32 value0, void* object1, void* object2, s32 value3);

extern u8 func_00398D60[];
extern u8 D_170A60[];
extern u8 D_16DCE8[];
extern u8 D_15BE40[];

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003D60E0(Battle3D60E0Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1707F0;
        func_00142B20(self->unk18, (void*)func_003D6040, D_435020, 0);
        Battle3D60E0Object* target = self->unk1c;

        if (target != 0)
        {
            target->func_slot08(1);
        }

        func_00142B20(self->unk24, func_00398D60, D_435020, 0);

        if (self != 0)
        {
            self->unk00 = (s32)D_170A60;

            if (self != 0)
            {
                self->unk00 = (s32)D_16DCE8;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE40;
                }
            }
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D6230);

struct Battle3D64E0Object
{
    s32 unk00;
    u8 unk04[0x2C];
    s32 unk30;
    s32 unk34;
    s8 unk38;
    u8 unk39[0x7];
    s32 unk40;
    u8 unk44[0x84];
    s32 unkc8;
    u8 unkcc[0xC];
    s8 unkd8;
};

extern u8 D_15BE40[];
extern u8 D_16DCE8[];
extern u8 D_16DCF8[];
extern u8 D_16DCD8[];
extern u8 D_16E5B0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003D64E0(Battle3D64E0Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_16DCE8;
    self->unk00 = (s32)D_16DCF8;
    self->unk00 = (s32)D_16DCD8;
    self->unk30 = 0;
    self->unk34 = 0;
    self->unk38 = 0;
    self->unk00 = (s32)D_16E5B0;
    self->unk40 = 0;
    self->unkc8 = -1;
    self->unkd8 = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D6540);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D67F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D6C80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D7030);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D7590);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D7940);

float func_003D7EA0(void* object)
{
    return 1.0f;
}

float func_003D7EB0(void* object)
{
    return 1.0f;
}

float func_003D7EC0(void* object)
{
    return 1.0f;
}

float func_003D7ED0(void* object)
{
    return 1.0f;
}

float func_003D7EE0(void* object)
{
    return 1.0f;
}

float func_003D7EF0(void* object)
{
    return 1.0f;
}

float func_003D7F00(void* object)
{
    return 1.0f;
}

float func_003D7F10(void* object)
{
    return 1.0f;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D7F20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D7F30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D7F40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D7F50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D7F60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D7F70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D7F80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D7F90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D7FA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D7FB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D7FC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D7FD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D7FE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D7FF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8000);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8010);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8020);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8030);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8040);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8050);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8060);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8070);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8080);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8090);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D80A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D80B0);

#pragma push
#pragma exceptions off
/** Call func_003CB390 with the object adjusted backward by 0x290. */
void func_003D80C0(void* object)
{
    func_003CB390((u8*)object - 0x290);
}
#pragma pop

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D80D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D80E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D80F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8100);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8110);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8120);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8130);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8140);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8150);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8160);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8170);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8180);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8190);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D81A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D81B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D81C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D81D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D81E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D81F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8200);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8210);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8220);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8230);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8240);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8250);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8260);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8270);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8280);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8290);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D82A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D82B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D82C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D82D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8470);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D8DF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D9290);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D9D20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003D9F20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003DA0E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003DA3A0);

class Battle3DA850Object4;
class Battle3DA850Object5;
class Battle3DA850Object6;
class Battle3DA850Object7;
class Battle3DA850Object8;

struct Battle3DA850Object9
{
    u8 unk00[0x24];
    void* unk24;
    u8 unk28[0x4];
    s32 unk2c;
    s32 unk30;
    s32 unk34;
    Battle3DA850Object4* unk38;
    Battle3DA850Object5* unk3c;
    Battle3DA850Object6* unk40;
    Battle3DA850Object7* unk44;
    s32 unk48;
    Battle3DA850Object8* unk4c;
};

class Battle3DA850Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

};

class Battle3DA850Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

};

class Battle3DA850Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

};

class Battle3DA850Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

};

class Battle3DA850Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

};

class Battle3DA850Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

};

class Battle3DA850Object7
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

};

class Battle3DA850Object8
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

};

void operator delete[](void* object);

void func_003DA850(Battle3DA850Object9* self)
{
    operator delete[](self->unk24);
    self->unk24 = 0;
    s32 value2c = self->unk2c;

    if (value2c != 0)
    {
        ((Battle3DA850Object*)(value2c + 0x20))->func_slot10();
        self->unk2c = 0;
    }

    s32 value30 = self->unk30;

    if (value30 != 0)
    {
        ((Battle3DA850Object2*)(value30 + 0x20))->func_slot10();
        self->unk30 = 0;
    }

    s32 value34 = self->unk34;

    if (value34 != 0)
    {
        ((Battle3DA850Object3*)(value34 + 0x20))->func_slot10();
        self->unk34 = 0;
    }

    Battle3DA850Object4* target = self->unk38;

    if (target != 0)
    {
        target->func_slot10();
        self->unk38 = 0;
    }

    Battle3DA850Object5* target2 = self->unk3c;

    if (target2 != 0)
    {
        target2->func_slot10();
        self->unk3c = 0;
    }

    Battle3DA850Object6* target3 = self->unk40;

    if (target3 != 0)
    {
        target3->func_slot10();
        self->unk40 = 0;
    }

    Battle3DA850Object7* target4 = self->unk44;

    if (target4 != 0)
    {
        target4->func_slot10();
        self->unk44 = 0;
    }

    Battle3DA850Object8* target5 = self->unk4c;

    if (target5 != 0)
    {
        target5->func_slot10();
        self->unk4c = 0;
    }

    s32 value48 = self->unk48;

    if (value48 != 0)
    {
        lib_release_resource_slot(g_field_runtime, value48);
        self->unk48 = 0;
    }
}

class Battle3DA9A0Object
{
public:
    virtual void func_slot08(s32 value0);
};

void func_003DA850(Battle3DA850Object9* self);

void func_003DA9A0(Battle3DA9A0Object* self)
{
    func_003DA850((Battle3DA850Object9*)self);

    if (self != 0)
    {
        self->func_slot08(1);
    }
}

struct Battle3DA9E0Object
{
    s32 unk00;
};

extern u8 D_170B30[];

void func_003DA850(Battle3DA850Object9* self);

extern u8 D_15BE60[];

extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003DA9E0(Battle3DA9E0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_170B30;
        func_003DA850((Battle3DA850Object9*)self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15BE60;
            lib_object_detach_owner(self);

            if (self != 0)
            {
                self->unk00 = (s32)D_15BE50;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE40;
                }
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003DAA80);

struct Battle3DAB70Object
{
    u8 unk00[0x6A];
    u16 unk6a;
    u8 unk6c[0x884];
    float unk8f0;
    float unk8f4;
    s32 unk8f8;
    u8 unk8fc;
};

void func_003DAC80(void* object0);

void func_003DAB70(Battle3DAB70Object* self)
{
    if (!(self->unk6a & 1))
    {
        if (self->unk8fc == 0 && !(D_1B6468->unk68->unk02 & 8))
        {
            float value58 = D_1B6468->unk58;
            float scale = self->unk8f0 + 0.15f * value58;
            self->unk8f0 = scale;

            if (!(scale < 50000.0f))
            {
                self->unk8f0 = 0.0f;
            }

            if (self->unk8f8 == 0)
            {
                float scale2 = self->unk8f4 + 1.1f * value58;
                self->unk8f4 = scale2;

                if (!(scale2 < 0.0f))
                {
                    self->unk8f4 = 0.0f;
                    self->unk8f8++;
                }
            }
            else
            {
                float scale3 = self->unk8f4 - 0.5f * value58;
                self->unk8f4 = scale3;

                if (scale3 <= -9.5f)
                {
                    self->unk8f4 = -9.5f;
                    self->unk8f8 = 0;
                }
            }
        }

        func_003DAC80(self);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003DAC80);

struct Battle3DB0A0Object
{
    s32 unk00;
    u8 unk04[0x63C];
    s32 unk640;
    u8 unk644[0x1DC];
    u8 unk820[1];
};

extern u8 D_170B80[];
extern u8 D_170C34[];

void func_00456010(void* object0, s32 value1);

void func_004A8450(void* object0, s16 value1);

void operator delete(void* object);

void* func_003DB0A0(Battle3DB0A0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_170B80;
        self->unk640 = (s32)D_170C34;
        func_00456010(self->unk820, -1);
        func_004A8450(self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** Partial LibTextWidget text widget with vtable D_15A010 in main data. */
class SkillStatusText : public LibTextWidget
{
public:
    /** @brief Destroy the object. */
    virtual ~SkillStatusText();

    /** @brief Build the text packet once while there is text; without text, mark it unbuilt. */
    virtual void draw();
};

#pragma push
#pragma optimization_level 4
/** @brief Destroy the object. */
SkillStatusText::~SkillStatusText()
{
}
#pragma pop

/**
 * @brief Disc power-off callback: wake the power-off thread.
 * @param argument Power-off thread.
 */
void func_003DB180(void* argument)
{
    resident_thread_wakeup(argument);
}

/** Store 0x9 at receiver offset 0x60. */
void func_003DB1A0(void* object)
{
    ConstantByteSetterOwnertext_003D1A40* receiver = (ConstantByteSetterOwnertext_003D1A40*)object;
    receiver->unk60 = 0x9;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003DB1B0);

struct Battle3DB440Object
{
    s32 unk00;
};

extern u8 D_170C80[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003DB440(Battle3DB440Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_170C80;

        if (self != 0)
        {
            self->unk00 = (s32)D_15BE60;
            lib_object_detach_owner(self);

            if (self != 0)
            {
                self->unk00 = (s32)D_15BE50;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE40;
                }
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3DB4D0Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
};

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_15BE60[];
extern u8 D_170C80[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003DB4D0(Battle3DB4D0Object* self, s32 value, s32 value2, s32 value3, s32 value4)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_170C80;
    self->unk1c = value;
    self->unk20 = value2;
    self->unk14 = value4 + 1;
    self->unk18 = value3;
    return self;
}

void BattleClass170CA0::on_packet_complete(u32 value)
{
    lib_finish_packet(this);
}

struct N50Owner98_003D1A40 { u8 pad00[0x64]; u8 active; u8 pad65[0x33]; void* owner; };

void BattleClass170CA0::render()
{
    dma_pending = 1;
    resident_packet_submit(packet, (LibDmaCallbacks*)this);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003D1A40", func_003DB590);

class Battle3DBD30Object;

class Battle3DBD30Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

void BattleClass170CA0::destroy()
{
    if (unkcc != 0)
    {
        unkcc->detach_owner();
        unkcc->destroy();
        unkcc = 0;
    }

    LibTransformOwner::destroy();
}

#pragma push
#pragma inline_depth(6)
BattleClass170CA0::~BattleClass170CA0()
{
    delete packet;
    operator delete(unkd0);
}
#pragma pop

struct Battle3DBEC0Object;
struct Battle3DBEC0Object2;

struct Battle3DBEC0Object4
{
    s32 unk00;
    u8 unk04[0xB];
    s8 unk0f;
    u8 unk10[0x50];
    s8 unk60;
    s8 unk61;
    u8 unk62[0x1];
    s8 unk63;
    u8 unk64[0x1];
    s8 unk65;
    s8 unk66;
    u8 unk67[0x1];
    s8 unk68;
    s8 unk69;
    s16 unk6a;
    u16 unk6c;
    u8 unk6e[0x12];
    s32 unk80;
    u8 unk84[0x4];
    s32 unk88;
    s32 unk8c;
    s32 unk90;
    s32 unk94;
    Battle3DBEC0Object* unk98;
    u8 unk9c[0xC];
    s64 unka8;
    u8 unkb0[0x10];
    s32 unkc0;
    u8 unkc4[0x8];
    Battle3DBEC0Object2* unkcc;
    s32 unkd0;
    u8 unkd4[0x1C];
    s8 unkf0;
};

struct Battle3DBEC0Object
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0xD];
    s8 unk15;
    u8 unk16[0x2];
    s32 unk18;
};

struct Battle3DBEC0Object2
{
    u8 unk00[0x65];
    s8 unk65;
    u8 unk66[0x2E];
    s8 unk94;
};

struct Battle3DBEC0Object3Base
{
    u8 unk00[0x10];
};

class Battle3DBEC0Object3 : public Battle3DBEC0Object3Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24(s32 value0, s32 value1);
};

void func_004E0FC0(void* object0);

extern u8 D_178A90[];
extern u8 D_15BCA0[];
extern u8 D_170CA0[];
extern u8 D_170D14[];
extern u8 D_15BC90[];

void* operator new[](u32 size, s32 value);

s32 func_00433580(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003DBEC0(Battle3DBEC0Object4* self, s32 value, s32 value2)
{
    func_004E0FC0(self);
    self->unk00 = (s32)D_178A90;
    self->unk60 = 0;
    self->unk61 = 0;
    self->unk63 = 0;
    self->unk66 = 0;
    self->unk68 = 0;
    self->unk69 = 0;
    self->unk6a = 0x10;
    self->unk6c = 1;
    self->unk80 = 0;
    self->unk88 = 0;
    self->unk8c = 0;
    self->unk0f = 2;
    self->unk90 = (s32)D_15BCA0;
    self->unk00 = (s32)D_170CA0;
    self->unk90 = (s32)D_170D14;
    self->unk65 = 1;
    self->unk6c = 0xF000;
    self->unk6a = 0x400;
    self->unk94 = value;
    Battle3DBEC0Object* target = (Battle3DBEC0Object*)operator new(0x1C, 0);

    if (target != 0)
    {
        target->unk18 = (s32)D_15BC90;
        target->unk04 = 0;
        target->unk15 = 0;
        resident_packet_allocate((ResidentPacket*)target, 0x80);
    }

    self->unk98 = target;
    FlushCache(0);
    self->unka8 = 0;
    self->unkc0 = value2;
    self->unkd0 = (s32)operator new[](0x3000, 0);
    Battle3DBEC0Object2* target2 = (Battle3DBEC0Object2*)operator new(0x210, 0);

    if (target2 != 0)
    {
        target2 = (Battle3DBEC0Object2*)func_00433580(target2);
    }

    self->unkcc = target2;
    self->unkcc->unk65 = 1;
    self->unkcc->unk94 = 10;
    ((Battle3DBEC0Object3*)g_renderer)->func_slot24((s32)self, -1);
    ((Battle3DBEC0Object3*)g_renderer)->func_slot24((s32)self->unkcc, -1);
    self->unkf0 = 0;
    return self;
}

void BattleClass170CA0::set_default_draw_bucket()
{
    draw_bucket = 10;
}
