#include "include_asm.h"
#include "overlays/3454-00/text_003806E0.h"
#include "overlays/3454-00/battle_objects.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/animation.h"
#include "main/resident_data.h"
#include "overlays/3454-00/battle_data.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/object.h"
#include "main/sound.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/3454-00/battle_checks.h"
#include "main/main.h"

extern void func_003B24E0(void* object);

extern s32 func_003B31B0(void* object, s32 arg2, s32 arg3);

extern void func_003B41F0(void* object);

struct ConstantByteSetterOwnertext_003806E0
{
    u8 unk00[0x1AC];
    u8 unk1ac;
};

struct NestedWordResultOwnertext_003806E0
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x40C];
    u32 unk460;
    u32 unk464;
    u8 unk468[0x2C];
    u32 unk494;
};

extern u32 func_473390(u32 value, const void* data);

extern u32 func_4737E0(u32 value, const void* data);

extern u32 func_473040(u32 value, const void* data);

extern const u8 D_3E3FE8[];
extern const u8 D_3E3FF8[];
extern const u8 D_3E41A8[];

struct Battle3806E0ObjectBitsd6
{
    u8 bit0 : 4;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle3806E0Object
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x82];
    union
    {
        u8 unkd6;
        Battle3806E0ObjectBitsd6 unkd6_bits;
    };
};

void func_003806E0(Battle3806E0Object* self)
{
    self->unkd6_bits.bit4 = 1;
    self->unk50 = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00380700);

struct Battle3808A0Object
{
    s32 unk00;
};

struct Battle3808A0Object3
{
    u8 unk00[0x58];
    u8 unk58[116];
    s32 unkcc;
};

struct Battle3808A0Object2
{
    s32 unk00;
};

void func_003808A0(Battle3808A0Object3* self, s32 value, Battle3808A0Object* object)
{
    s32 state = value;
    Battle3808A0Object* target = object;

    if (state > 0xB)
    {
        state = 0xB;
    }

    Battle3808A0Object2* target2 = (Battle3808A0Object2*)self->unk58;
    s32 state2 = 0;

    while (state2 < state)
    {
        target2->unk00 = target->unk00;
        target++;
        target2++;
        state2++;
    }

    self->unkcc = state;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00380960);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00380BC0);

struct Battle380D70ObjectBitsd6
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle380D70Object
{
    s32 unk00;
    u8 unk04[0x48];
    s32 unk4c;
    u8 unk50[0x86];
    union
    {
        u8 unkd6;
        Battle380D70ObjectBitsd6 unkd6_bits;
    };
};

extern u8 D_16BFF0[];

void func_00380BC0(void* object0, s32 value1);

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00380D70(Battle380D70Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16BFF0;
        func_00380BC0(self, 1);

        if (self->unkd6_bits.bit3 == 0)
        {
            s32 value4c = self->unk4c;

            if (value4c != 0)
            {
                free((void*)value4c);
                self->unk4c = 0;
            }
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15BE60;
            lib_object_detach_owner((void*)self);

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
            operator delete((void*)self);
        }
    }

    return self;
}

struct Battle380E40Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    u8 unk14[0xC4];
    s32 unkd8;
    s32 unkdc;
};

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_15BE60[];
extern u8 D_16BFF0[];

void func_00380BC0(void* object0, s32 value1);

void func_00380960(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00380E40(Battle380E40Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_16BFF0;
    self->unkd8 = 0;
    self->unkdc = 0;
    func_00380BC0(self, 0);
    func_00380960(self);
    return self;
}

class Battle380EC0Object4;

struct Battle380EC0Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    Battle380EC0Object4* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x8];
};

struct Battle380EC0Object2Bitsd6
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle380EC0Object2
{
    u8 unk00[0x48];
    s32 unk48;
    u8 unk4c[0x8];
    Battle380EC0Object4* unk54;
    s32 unk58;
    u8 unk5c[0x7A];
    union
    {
        u8 unkd6;
        Battle380EC0Object2Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[1];
};

class Battle380EC0Object4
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

    virtual u8 func_slotC8();

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[1];
};

struct Battle380EC0Object
{
    u8 unk00[0x394];
    float unk394;
};

float func_003AD5A0(void* object0);

s32 func_003AC5F0(void* object0);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

s32 func_001F24C0(void* object0, s32 value1);

s32 func_003ACF40(void* object0, void* object1);

void func_00380EC0(Battle380EC0Object2* self)
{
    Battle380EC0Object3 data;
    FieldVec4A vector;
    data.unk20 = 0;
    data.unk1c = 0;
    data.unk14 = 0;
    data.unk18 = 0;
    data.unk00 = (s32)self->unkd8;
    data.unk0c = 0;
    data.unk04 = 1;
    data.unk08 = 2;
    vector = self->unk54->unk60;
    float result = func_003AD5A0(&vector);
    data.unk10 = (s32)&vector;
    vector.y = result;
    data.unk18 = (s32)self->unk54->unk90;
    data.unk24 = self->unk54;
    data.unk28 = self->unk58;
    data.unk30 = 0x10;
    data.unk34 = 12.0f;
    data.unk2c = 0;
    Battle380EC0Object* target = (Battle380EC0Object*)func_003AC5F0(&data);

    if (target != 0)
    {
        if (self->unkd6_bits.bit6 != 0)
        {
            target->unk394 = from_sixteenths(self->unk54->func_slotC8());
        }

        func_003C8390(target, 4, 70.0f, 135.0f);
    }

    self->unk48 = func_003ACF40(self->unk54, (void*)func_001F24C0(self->unkd8, 3));
}

struct Battle381020ObjectBitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle381020Object
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15[0x3];
    float unk18;
    u8 unk1c[0x34];
    s32 unk50;
    u8 unk54[0x82];
    union
    {
        u8 unkd6;
        Battle381020ObjectBitsd6 unkd6_bits;
    };
};

void func_00386250(void* object0, s32 value1, float value2);

void func_00380EC0(void* object0);

void func_00381020(Battle381020Object* self)
{
    BattleData_68* target = D_1B6468->unk68;

    if (target->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                if (self->unkd6_bits.bit3 == 0)
                {
                    func_00386250(self, 0, 3.0f);
                }

                func_00380EC0(self);
                self->unk14 = 1;
                break;
            case 1:
                if (self->unk18 < 180.0f)
                {
                    if (target->unk01 >= 6)
                    {
                        goto block_12;
                    }
                }
                else
                {
                block_12:
                    self->unkd6_bits.bit1 = 1;
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (!(self->unk18 < 360.0f))
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        self->unk18 += g_frame_ticks;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00381180);

void func_00381280(BattleClass16C010* self)
{
    self->unk460 = func_473390((u32)self->model, D_3E3FE8);
}

struct Battle3812C0Object;
class Battle3812C0Object2;

struct Battle3812C0Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x204];
    Battle3812C0Object2* unk274;
    u8 unk278[0x420];
    float unk698;
};

class Battle3812C0Object2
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

    virtual void func_slot60(s32 value0);

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

u32 func_002AEF10(void* object0);

u8 func_003B5CC0(void* object0);

float func_003B2750(void* object0);

float func_003B5E00(void* object0);

void func_003812C0(BattleClass16C010* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    u8 value2a4 = self->unk2a4;
    BattleData_68* target = D_1B6468->unk68;

    if (has_missing_bits(target->unk02, value2a4) || target->unk01 >= 9)
    {
        return;
    }

    Battle3812C0Object* target3 = (Battle3812C0Object*)self->unk334;
    Battle3812C0Object2* target2 = target3->unk274;

    if (target2 != 0)
    {
        if (target2->unk61 == 0)
        {
            target2->func_slot60((s32)target);
        }

        vector.x = target2->unk9c;
        vector.y = target2->unkac;
        vector.z = target2->unkbc;
        vector.w = 1.0f;
        self->position = vector;
    }
    else
    {
        vector2 = target3->unk60;
        vector2.y -= 0.85f * ((Battle3812C0Object*)(Battle3812C0Object*)self->unk334)->unk698;
        self->position = vector2;
    }

    if (func_002AEF10(&self->part_set) != 0)
    {
        if ((bool)!func_003B5CC0(&self->unk290))
        {
            self->unk39d = 1;
        }
    }
    else
    {
        func_003B2750(self);

        if (func_002AEF10(&self->part_set) != 0)
        {
            func_003B5E00(&self->unk290);
        }
    }

    self->unk368 += g_frame_ticks;
}

s32 func_00381420(void* object, s32 arg2, s32 arg3)
{
    return (u8)func_003B31B0(object, arg2, arg3) != 0;
}

/** @brief Destroy the object. */
BattleClass16C010::~BattleClass16C010()
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_003814F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00381710);

struct Battle3818D0Object;
class Battle3818D0Object6;
struct Battle3818D0Object3;

struct Battle3818D0Object5
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    Battle3818D0Object6* unk24;
    Battle3818D0Object* unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x8];
};

struct Battle3818D0Object4Bitsd6
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle3818D0Object4
{
    u8 unk00[0x48];
    Battle3818D0Object3* unk48;
    u8 unk4c[0x8];
    Battle3818D0Object6* unk54;
    Battle3818D0Object* unk58;
    u8 unk5c[0x7A];
    union
    {
        u8 unkd6;
        Battle3818D0Object4Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[1];
};

struct Battle3818D0Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

struct Battle3818D0Object2
{
    u8 unk00[0x58];
    s32 unk58;
    u8 unk5c[0x338];
    float unk394;
};

class Battle3818D0Object6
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

    virtual u8 func_slotC8();
};

struct Battle3818D0Object3
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x1EC];
    s8 unk1fc;
};

float func_003AD5A0(void* object0);

s32 func_003AC5F0(void* object0);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

s32 func_001F24C0(void* object0, s32 value1);

s32 func_003ACF40(void* object0, void* object1);

void func_003818D0(Battle3818D0Object4* self)
{
    Battle3818D0Object5 data;
    FieldVec4A vector;
    data.unk20 = 0;
    data.unk00 = (s32)self->unkd8;
    data.unk1c = 0;
    data.unk04 = 1;
    data.unk14 = 0;
    data.unk08 = 2;
    data.unk18 = 0;
    data.unk0c = 0;
    Battle3818D0Object* target3 = self->unk58;
    vector = target3->unk60;
    float result = func_003AD5A0(&vector);
    data.unk10 = (s32)&vector;
    vector.y = result;
    data.unk24 = self->unk54;
    data.unk30 = 10;
    data.unk34 = 40.0f;
    data.unk28 = target3;
    data.unk2c = 0;
    Battle3818D0Object2* target2 = (Battle3818D0Object2*)func_003AC5F0(&data);

    if (target2 != 0)
    {
        if (self->unkd6_bits.bit6 != 0)
        {
            target2->unk394 = from_sixteenths(self->unk54->func_slotC8());
        }

        func_003C8390(target2, 4, 90.0f, 320.0f);
    }

    self->unk48 = (Battle3818D0Object3*)func_003ACF40(self->unk54, (void*)func_001F24C0(self->unkd8, 3));
    Battle3818D0Object3* target = self->unk48;

    if (target != 0 && target2 != 0)
    {
        target->unk0c = target2->unk58;
        target->unk1fc = 0;
    }
}

struct Battle381A50ObjectBitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 2;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle381A50Object
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15[0x3];
    float unk18;
    u8 unk1c[0x34];
    s32 unk50;
    u8 unk54[0x82];
    union
    {
        u8 unkd6;
        Battle381A50ObjectBitsd6 unkd6_bits;
    };
};

void func_00386250(void* object0, s32 value1, float value2);

void func_003818D0(void* object0);

void func_00381A50(Battle381A50Object* self)
{
    BattleData_68* target = D_1B6468->unk68;

    if (target->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250(self, 0, 2.5f);
                func_003818D0(self);
                self->unk14 = 1;
                break;
            case 1:
                if (self->unk18 < 150.0f)
                {
                    if (target->unk01 >= 6)
                    {
                        goto block_10;
                    }
                }
                else
                {
                block_10:
                    self->unkd6_bits.bit1 = 1;
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (!(self->unk18 < 600.0f))
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        self->unk18 += g_frame_ticks;
    }
}

struct Battle381BA0Object2;

struct Battle381BA0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

float func_003B2750(void* object0);

u32 func_002AEF10(void* object0);

void func_00381BA0(BattleClass16C070* self)
{
    u8 value2a4 = self->unk2a4;
    BattleData_68* target = D_1B6468->unk68;

    if (has_missing_bits(target->unk02, value2a4) || target->unk01 >= 9)
    {
        return;
    }

    self->position = ((Battle381BA0Object2*)(Battle381BA0Object2*)self->unk334)->unk60;
    func_003B2750(self);

    if (func_002AEF10(&self->part_set) != 0)
    {
        self->unk39d = 1;
    }

    self->unk368 += g_frame_ticks;
}

struct Battle381C40Object
{
    u8 unk00[0x70];
    FieldVec4A unk70;
    u8 unk80[0x210];
    u8 unk290[1];
};

u8 func_003B31B0(void* object0, void* object1, s32 value2);

void func_003B5900(void* object0, void* object1, s32 value2);

s32 func_00381C40(Battle381C40Object* self, void* object, s32 value)
{
    FieldVec4A vector;

    if (!(func_003B31B0(self, object, value) & 0xFF))
    {
        return 0;
    }

    func_003B5900(self->unk290, &vector, 0);
    self->unk70 = vector;
    return 1;
}

/** @brief Destroy the object. */
BattleClass16C070::~BattleClass16C070()
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00381D40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00381F30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_003820F0);

/** @brief Destroy the object. */
BattleClass16C0D0::~BattleClass16C0D0()
{
}

struct Battle3822C0Object;
class Battle3822C0Object2;

struct Battle3822C0Object4
{
    u8 unk00[0x48];
    s32 unk48;
    u8 unk4c[0x8];
    void* unk54;
    Battle3822C0Object* unk58;
    u8 unk5c[0x7C];
    u8 unkd8[8];
    Battle3822C0Object2* unke0;
    s16 unke4;
    s16 unke6;
};

struct Battle3822C0Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
};

class Battle3822C0Object2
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

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    Battle3822C0Object* unk334;
    s32 unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0xEB];
    s8 unk458;
};

struct Battle3822C0Object3Base
{
    u8 unk00[0x18];
};

class Battle3822C0Object3 : public Battle3822C0Object3Base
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
};

s32 func_003B3430(void* object0);

extern u8 D_16C0D0[];
extern u8 D_16C0F4[];

s32 func_001F24C0(void* object0, s32 value1);

s32 func_00243E90(void* object0, void* object1, s32 value2, s32 value3);

float func_00298760(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

s32 func_003ACF40(void* object0, void* object1);

struct Battle3822C0Object2Layout
{
    s32 unk00;
    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    Battle3822C0Object* unk334;
    s32 unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0xEB];
    s8 unk458;
};

struct Battle3822C0Object2LayoutInit : Battle3822C0Object2Layout
{
    Battle3822C0Object2LayoutInit()
    {
        func_003B3430(this);
    }

    ~Battle3822C0Object2LayoutInit();
};

struct Battle3822C0Object2LayoutMade : Battle3822C0Object2LayoutInit
{
    Battle3822C0Object2LayoutMade()
    {
        unk00 = (s32)D_16C0D0;
        unk2a8 = (s32)D_16C0F4;
        unk36c = 0;
    }
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_003822C0(Battle3822C0Object4* self)
{
    Battle3822C0Object* target3 = self->unk58;
    FieldVec4A vector = target3->unk60;
    Battle3822C0Object2* target = (Battle3822C0Object2*)new (0) Battle3822C0Object2LayoutMade;
    Battle3822C0Object2* target2 = target;

    if (target2 != 0)
    {
        target2->unk334 = target3;
        target2->unk338 = (s32)self->unk54;
        ((Battle3822C0Object3*)&target2->unk290)->func_slot2C();
        target2->unk358 = 0;
        target2->unk35c = 0x1B;
        target2->unk458 = 0;
        bool state = 1;
        target2->unk60 = vector;
        target2->unk90 = target3->unk90;

        if (target2->func_slot54(func_001F24C0(self->unkd8, 0), func_001F24C0(self->unkd8, 1), 0, 0) & 0xFF)
        {
            s32 result = func_00243E90(D_1B6468->unk18->unkb4, target2, 1, 2);

            if (result >= 0)
            {
                self->unke4 = result;
                self->unke6 = 2;
                state = 0;
                target2->unk290 = 2;
                target2->unk294 = result;
            }
        }

        if (state)
        {
            target2->func_slot10();
            target2 = 0;
            FlushCache(0);
        }
    }

    self->unke0 = target2;

    if (target2 == 0)
    {
        func_00298760(self->unk54, target3, &vector, 0, 0x1B, 0, 0x100, 0, 0);
    }

    self->unk48 = func_003ACF40(target3, (void*)func_001F24C0(self->unkd8, 2));
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00382490);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00382610);

struct Battle382A30Object
{
    u8 unk00[0x478];
    s8 unk478;
};

void func_003B24E0(void* object0);

void func_00382A30(Battle382A30Object* self)
{
    self->unk478 = 1;
    func_003B24E0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00382A50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00382C20);

/** @brief Destroy the object. */
BattleClass16C130::~BattleClass16C130()
{
}

struct Battle382D70Object
{
    u8 unk00[0xEB];
    s8 unkeb;
    u8 unkec[0x104];
    u8 unk1f0[380];
    s8 unk36c;
};

u32 func_002AEF10(void* object0);

void func_00382D70(Battle382D70Object* self)
{
    self->unk36c = 2;

    if (func_002AEF10(self->unk1f0) != 0)
    {
        self->unkeb = 0;
    }
}

struct Battle382DB0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

struct Battle382DB0Object
{
    u8 unk00[0x338];
    void* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x30];
    s32 unk390;
    float unk394;
};

float func_00298760(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

void func_00382DB0(Battle382DB0Object* self, void* object, s32 value, Battle382DB0Object2* object2)
{
    FieldVec4A vector = object2->unk60;
    vector.y -= 0.75f * object2->unk698;
    func_00298760(self->unk338, object2, &vector, self->unk358, self->unk35c, object, self->unk394 * self->unk390, 0, 0);
}

void func_00382E30(BattleClass16C190* self)
{
    self->unk464 = (void*)func_4737E0((u32)self->model, D_3E3FF8);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00382E70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_003832B0);

class Battle383450Object;

struct Battle383450Object2
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1BC];
    Battle383450Object* unk468;
};

struct Battle383450ObjectBase
{
    u8 unk00[0xC];
};

class Battle383450Object : public Battle383450ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_16C190[];
extern u8 D_16C1B4[];
extern u8 D_16F580[];
extern u8 D_16F5A4[];

void func_003B5F70(void* object0, s32 value1);

void func_002AEB40(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00383450(Battle383450Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16C190;
        self->unk2a8 = (s32)D_16C1B4;
        Battle383450Object* target = self->unk468;

        if (target != 0)
        {
            if (target != 0)
            {
                target->func_slot08(1);
            }

            self->unk468 = 0;
            FlushCache(0);
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_16F580;
            self->unk2a8 = (s32)D_16F5A4;
            func_003B5F70(self->unk290, 0);
            func_002AEB40(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle383520Object2;
struct Battle383520Object5;

class Battle383520Object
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

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
    u8 unkc0[0x1D0];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x88];
    Battle383520Object2* unk334;
    Battle383520Object5* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0xF3];
    FieldVec4A unk460;
    s32 unk470;
    u8 unk474[0x4];
    s8 unk478;
};

struct Battle383520Object4
{
    u8 unk00[0x54];
    Battle383520Object5* unk54;
    Battle383520Object2* unk58;
    u8 unk5c[0x7C];
    u8 unkd8[16];
    Battle383520Object* unke8;
    s16 unkec;
    s16 unkee;
};

struct Battle383520Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

struct Battle383520Object3Base
{
    u8 unk00[0x18];
};

class Battle383520Object3 : public Battle383520Object3Base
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
};

struct Battle383520Object5
{
    u8 unk00[0x90];
    FieldVec4A unk90;
    u8 unka0[0x1C4];
    Battle383520Object* unk264;
};

s32 func_003B3430(void* object0);

extern u8 D_16C130[];
extern u8 D_16C154[];

s32 func_001F24C0(void* object0, s32 value1);

s32 func_00243E90(void* object0, void* object1, s32 value2, s32 value3);

struct Battle383520ObjectLayout
{
    s32 unk00;
    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
    u8 unkc0[0x1D0];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x88];
    Battle383520Object2* unk334;
    Battle383520Object5* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0xF3];
    FieldVec4A unk460;
    s32 unk470;
    u8 unk474[0x4];
    s8 unk478;
};

struct Battle383520ObjectLayoutInit : Battle383520ObjectLayout
{
    Battle383520ObjectLayoutInit()
    {
        func_003B3430(this);
    }

    ~Battle383520ObjectLayoutInit();
};

struct Battle383520ObjectLayoutMade : Battle383520ObjectLayoutInit
{
    Battle383520ObjectLayoutMade()
    {
        unk00 = (s32)D_16C130;
        unk2a8 = (s32)D_16C154;
        unk36c = 0;
        unk470 = 0x3C8EFA35;
        unk478 = 0;
    }
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_00383520(Battle383520Object4* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    Battle383520Object* target2 = (Battle383520Object*)new (0) Battle383520ObjectLayoutMade;
    Battle383520Object* target = target2;

    if (target != 0)
    {
        Battle383520Object2* target3 = self->unk58;
        target->unk334 = target3;
        target->unk338 = self->unk54;
        ((Battle383520Object3*)target->unk290)->func_slot2C();
        target->unk358 = 0;
        target->unk35c = 0xB;
        target2 = self->unk54->unk264;

        if (*(u8*)((u8*)target2 + 0x61) == 0)
        {
            target2->func_slot60();
        }

        bool state = 1;
        vector.x = target2->unk90.w;
        vector.y = target2->unkac;
        vector.z = target2->unkbc;
        vector.w = 1.0f;
        target->unk60 = vector;
        vector2 = target3->unk60;
        vector2.y = -1200.0f;
        target->unk90 = self->unk54->unk90;
        target->unk460 = vector2;

        if (target->func_slot54(func_001F24C0(self->unkd8, 5), func_001F24C0(self->unkd8, 6), 0, 0) & 0xFF)
        {
            s32 result = func_00243E90(D_1B6468->unk18->unkb4, target, 1, 2);

            if (result >= 0)
            {
                self->unkec = result;
                self->unkee = 2;
                state = 0;
            }
        }

        if (state)
        {
            target->func_slot10();
            target = 0;
            FlushCache(0);
        }
    }

    self->unke8 = target;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00383700);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00383C20);

struct Battle383CE0Object
{
    u8 unk00[0x70];
    FieldVec4A unk70;
    u8 unk80[0x210];
    u8 unk290[1];
};

u8 func_003B31B0(void* object0, void* object1, s32 value2);

void func_003B5900(void* object0, void* object1, s32 value2);

s32 func_00383CE0(Battle383CE0Object* self, void* object, s32 value)
{
    FieldVec4A vector;

    if (!(func_003B31B0(self, object, value) & 0xFF))
    {
        return 0;
    }

    func_003B5900(self->unk290, &vector, 0);
    self->unk70 = vector;
    return 1;
}

/** @brief Destroy the object. */
BattleClass16C200::~BattleClass16C200()
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00383DE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00383FD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00384190);

struct Battle384BA0Object2;

struct Battle384BA0Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x2C4];
    Battle384BA0Object2* unk334;
};

struct Battle384BA0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

u8 func_003B31B0(void* object0, void* object1, s32 value2);

s32 func_00384BA0(Battle384BA0Object* self, void* object, s32 value)
{
    if (!(func_003B31B0(self, object, value) & 0xFF))
    {
        return 0;
    }

    FieldVec4A vector = self->unk334->unk60;
    vector.y = -500.0f;
    self->unk60 = vector;
    return 1;
}

/** @brief Destroy the object. */
BattleClass16C260::~BattleClass16C260()
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00384CA0);

struct Battle384F70Object
{
    u8 unk00[0x70];
    FieldVec4A unk70;
};

u8 func_003B31B0(void* object0, void* object1, s32 value2);

s32 func_00384F70(Battle384F70Object* self, void* object, s32 value)
{
    FieldVec4A vector;

    if (func_003B31B0(self, object, value) == 0)
    {
        return 0;
    }

    vector.x = 1.15f;
    vector.w = 1.0f;
    vector.y = 1.15f;
    vector.z = 1.15f;
    self->unk70 = vector;
    return 1;
}

/** @brief Destroy the object. */
BattleClass16C2C0::~BattleClass16C2C0()
{
}

class Battle385070Object5;
struct Battle385070Object3;

class Battle385070Object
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

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x54];
    s32 unk58;
    u8 unk5c[0x234];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    Battle385070Object5* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0x2];
    s8 unk39a;
    u8 unk39b[0xBD];
    s8 unk458;
    u8 unk459[0x7];
    s32 unk460;
    s32 unk464;
};

struct Battle385070Object4Bitsd6
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle385070Object4
{
    u8 unk00[0x48];
    Battle385070Object3* unk48;
    u8 unk4c[0x8];
    Battle385070Object5* unk54;
    s32 unk58;
    u8 unk5c[0x7A];
    union
    {
        u8 unkd6;
        Battle385070Object4Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[8];
    Battle385070Object* unke0;
    s16 unke4;
    s16 unke6;
};

struct Battle385070Object2Base
{
    u8 unk00[0x18];
};

class Battle385070Object2 : public Battle385070Object2Base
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
};

class Battle385070Object5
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

    virtual u8 func_slotC8();
};

struct Battle385070Object3
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x1EC];
    s8 unk1fc;
};

s32 func_003B3430(void* object0);

extern u8 D_16C260[];
extern u8 D_16C284[];

s32 func_001F24C0(void* object0, s32 value1);

s32 func_00243E90(void* object0, void* object1, s32 value2, s32 value3);

s32 func_003ACF40(void* object0, void* object1);

struct Battle385070ObjectLayout
{
    s32 unk00;
    u8 unk04[0x54];
    s32 unk58;
    u8 unk5c[0x234];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    Battle385070Object5* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0x2];
    s8 unk39a;
    u8 unk39b[0xBD];
    s8 unk458;
    u8 unk459[0x7];
    s32 unk460;
    s32 unk464;
    u8 unk468[0x8];
};

struct Battle385070ObjectLayoutInit : Battle385070ObjectLayout
{
    Battle385070ObjectLayoutInit()
    {
        func_003B3430(this);
    }

    ~Battle385070ObjectLayoutInit();
};

struct Battle385070ObjectLayoutMade : Battle385070ObjectLayoutInit
{
    Battle385070ObjectLayoutMade()
    {
        unk00 = (s32)D_16C260;
        unk2a8 = (s32)D_16C284;
        unk36c = 0;
    }
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_00385070(Battle385070Object4* self)
{
    Battle385070Object* target2 = (Battle385070Object*)new (0) Battle385070ObjectLayoutMade;
    Battle385070Object* target3 = target2;

    if (target3 != 0)
    {
        target3->unk334 = self->unk58;
        target3->unk338 = self->unk54;
        ((Battle385070Object2*)target3->unk290)->func_slot2C();
        target3->unk358 = 0;
        target3->unk35c = 0x1D;
        bool state = 1;
        target3->unk458 = 0;

        if (target3->func_slot54(func_001F24C0(self->unkd8, 0), func_001F24C0(self->unkd8, 1), func_001F24C0(self->unkd8, 2), 0) & 0xFF)
        {
            s32 result2 = func_00243E90(D_1B6468->unk18->unkb4, target3, 1, 2);

            if (result2 >= 0)
            {
                if (self->unkd6_bits.bit6 != 0)
                {
                    target3->unk394 = from_sixteenths(self->unk54->func_slotC8());
                }

                s32 result = func_001F24C0(self->unkd8, 4);
                target3->unk460 = func_001F24C0(self->unkd8, 3);
                target3->unk464 = result;
                target3->unk39a = 2;
                state = 0;
                self->unke4 = result2;
                self->unke6 = 2;
            }
        }

        if (state)
        {
            target3->func_slot10();
            target3 = 0;
            FlushCache(0);
        }
    }

    self->unke0 = target3;
    self->unk48 = (Battle385070Object3*)func_003ACF40(self->unk54, (void*)func_001F24C0(self->unkd8, 7));
    Battle385070Object3* target = self->unk48;

    if (target != 0 && target3 != 0)
    {
        target->unk0c = target3->unk58;
        target->unk1fc = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_003852B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_003857B0);

struct Battle385F70Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x134];
    u8 unk220[160];
    s32 unk2c0;
};

extern u8 D_16C320[];
extern u8 D_16C340[];
extern u8 D_16C37C[];
extern u8 D_170260[];
extern u8 D_170280[];
extern u8 D_1702BC[];
extern u8 D_15EE20[];
extern u8 D_16F5E0[];
extern u8 D_16F600[];

void func_003B5F70(void* object0, s32 value1);

void func_002710B0(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00385F70(Battle385F70Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16C320;
        self->unke8 = (s32)D_16C340;
        self->unk2c0 = (s32)D_16C37C;

        if (self != 0)
        {
            self->unk00 = (s32)D_170260;
            self->unke8 = (s32)D_170280;
            self->unk2c0 = (s32)D_1702BC;

            if (self->unk220 != 0)
            {
                self->unk2c0 = (s32)D_15EE20;
            }

            if (self != 0)
            {
                self->unk00 = (s32)D_16F5E0;
                self->unke8 = (s32)D_16F600;
                func_003B5F70(self->unkd0, 0);
                func_002710B0(self, 0);
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

void func_00386060(void* object)
{
    func_003B41F0((u8*)object + 0xD0);
    ((u8*)object)[0x1DD] = 0;
    ((u8*)object)[0x2BC] = 1;
}

struct Battle3860A0Object2;

struct Battle3860A0Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x8];
};

struct Battle3860A0Object
{
    u8 unk00[0x58];
    s32 unk58;
    u8 unk5c[0x234];
    u8 unk290[180];
    Battle3860A0Object2* unk344;
    u8 unk348[0x4C];
    float unk394;
};

struct Battle3860A0Object2
{
    s32 unk00;
};

float func_003C9480(void* object0);

float func_003AD5A0(void* object0);

void func_00249480(void* object0, void* object1, void* object2, float value3, float value4);

s32 func_003AC5F0(void* object0);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

s32 func_003B5AC0(void* object0, s32 value1);

void func_003860A0(BattleClass16C320* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    Battle3860A0Object4 data;

    if (has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4) == 0)
    {
        func_003C9480(self);

        if (self->unk39d == 0)
        {
            vector = self->position;
            float result = func_003AD5A0(&vector);

            if (!(vector.y < result))
            {
                vector.y = result;
                self->unk39d = 1;
                vector2.x = 15.0f;
                vector2.w = 1.0f;
                vector2.y = 15.0f;
                vector2.z = 15.0f;
                func_00249480(D_1B6468->unk18->unk78, &vector2, &vector, 90.0f, 0.0f);
                data.unk20 = 0;
                data.unk1c = 0;
                data.unk14 = 0;
                data.unk18 = 0;
                data.unk00 = self->unk2d0;
                data.unk04 = 2;
                data.unk08 = 4;
                data.unk0c = 3;
                data.unk10 = (s32)&vector;
                data.unk24 = (s32)self->unk338;
                data.unk28 = (s32)self->unk334;
                data.unk2c = self->unk358;
                data.unk30 = self->unk35c;
                data.unk34 = 20.0f;
                Battle3860A0Object* target2 = (Battle3860A0Object*)func_003AC5F0(&data);

                if (target2 != 0)
                {
                    target2->unk394 = self->unk394;
                    func_003C8390(target2, 4, 0.0f, 50.0f);

                    if (func_003B5AC0(target2->unk290, 1) != 0)
                    {
                        s32 result2 = resident_sound_play_at((ResidentSound*)g_sound, 0x1BE, (ResidentSoundEmitter*)target2->unk58, 0, 0, 0x7F, 0);
                        Battle3860A0Object2* target = target2->unk344;

                        if (target != 0)
                        {
                            target->unk00 = result2;
                        }
                    }
                }
            }
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00386250);

struct Battle386730Object
{
    s32 unk00;
    u8 unk04[0x63C];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
};

extern u8 D_16C9E0[];
extern u8 D_16CA94[];
extern u8 D_16CAD8[];

void func_003976C0(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00386730(Battle386730Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16C9E0;
        self->unk640 = (s32)D_16CA94;
        self->unk838 = (s32)D_16CAD8;
        func_003976C0(self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3867B0Object
{
    s32 unk00;
    u8 unk04[0x63C];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
};

extern u8 D_16BB20[];
extern u8 D_16BBD4[];
extern u8 D_16BC18[];
extern u8 D_16C9E0[];
extern u8 D_16CA94[];
extern u8 D_16CAD8[];

void func_003976C0(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003867B0(Battle3867B0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16BB20;
        self->unk640 = (s32)D_16BBD4;
        self->unk838 = (s32)D_16BC18;

        if (self != 0)
        {
            self->unk00 = (s32)D_16C9E0;
            self->unk640 = (s32)D_16CA94;
            self->unk838 = (s32)D_16CAD8;
            func_003976C0(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00386850);

struct Battle386B50Object4;
struct Battle386B50Object2;

struct Battle386B50Object3Bitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle386B50Object3
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15[0x3];
    float unk18;
    float unk1c;
    u8 unk20[0x28];
    s32 unk48;
    u8 unk4c[0x4];
    s32 unk50;
    Battle386B50Object4* unk54;
    u8 unk58[0x7E];
    union
    {
        u8 unkd6;
        Battle386B50Object3Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x9];
    Battle386B50Object2* unke0;
    s16 unke4;
    s16 unke6;
};

struct Battle386B50Object4
{
    u8 unk00[0xB84];
    s32 unkb84;
};

struct Battle386B50Object
{
    s16 unk00;
};

struct Battle386B50Object2
{
    u8 unk00[0x70];
    u8 unk70;
};

void func_00386250(void* object0, s32 value1, float value2);

void func_00386850(void* object0);

float func_002628E0(void* object0, void* object1, s32 value2);

float func_002440D0(void* object0, s32 value1, s32 value2);

void func_00386B50(Battle386B50Object3* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                self->unk14 = 1;
                Battle386B50Object* target2 = (Battle386B50Object*)(self->unk54->unkb84 + 0);
                s32 state = target2->unk00;

                if (self->unkd6_bits.bit3 == 0 || state != 2)
                {
                    func_00386250(self, 0, 0.75f);
                }

                if (self->unkd6_bits.bit3 != 0)
                {
                    self->unkd6_bits.bit1 = 1;
                }

                func_00386850(self);
                break;
            case 1:
                if (self->unk48 != 0)
                {
                    float scale = self->unk1c + g_frame_ticks;
                    self->unk1c = scale;

                    if (!(scale < 35.0f))
                    {
                        void* value48 = (void*)self->unk48;

                        if (value48 != 0)
                        {
                            func_002628E0(D_1B6468->unk18->unkb8, value48, 20);
                            self->unk48 = 0;
                        }
                    }
                }

                Battle386B50Object2* target = self->unke0;

                if (target != 0 && target->unk70 != 0)
                {
                    func_002440D0(D_1B6468->unk18->unkb4, self->unke6, self->unke4);
                    self->unke0 = 0;
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (self->unkd6_bits.bit1 != 0)
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float scale2 = self->unk18 + g_frame_ticks;
            self->unk18 = scale2;

            if (!(scale2 < 45.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00386D60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00386FF0);

struct Battle3871B0Object2;

struct Battle3871B0Object
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3871B0Object2* unk1c;
    s32 unk20;
};

struct Battle3871B0Object2
{
    s32 unk00[1];
};

extern u8 D_16C3B0[];
extern u8 D_15ED70[];

void operator delete[](void* object);

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003871B0(Battle3871B0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16C3B0;

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 i = 0; i < self->unk20; i++)
                {
                    s32 state = self->unk1c->unk00[i];

                    if (state >= 0 && resident_sound_is_active((ResidentSound*)g_sound, state) != 0)
                    {
                        resident_sound_stop((ResidentSound*)g_sound, state, 0);
                        self->unk1c->unk00[i] = -1;
                    }
                }

                operator delete[](self->unk1c);
                self->unk1c = 0;
            }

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
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

class Battle387300Object4;

struct Battle387300Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    Battle387300Object4* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x8];
};

struct Battle387300Object2Bitsd6
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 2;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle387300Object2
{
    u8 unk00[0x48];
    s32 unk48;
    u8 unk4c[0x8];
    Battle387300Object4* unk54;
    s32 unk58;
    u8 unk5c[0x7A];
    union
    {
        u8 unkd6;
        Battle387300Object2Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[1];
};

class Battle387300Object4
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

    virtual u8 func_slotC8();

    u8 unk04[0x5C];
    u8 unk60[48];
    u8 unk90[1];
};

struct Battle387300Object
{
    u8 unk00[0x394];
    float unk394;
};

s32 func_003AC5F0(void* object0);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B2F80(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

s32 func_003ACF40(void* object0, void* object1);

void func_00387300(Battle387300Object2* self)
{
    Battle387300Object3 data;
    data.unk20 = 0;
    data.unk1c = 0;
    data.unk14 = 0;
    data.unk18 = 0;
    data.unk00 = (s32)self->unkd8;
    data.unk04 = 0;
    data.unk08 = 2;
    data.unk0c = 1;
    data.unk10 = (s32)self->unk54->unk60;
    data.unk18 = (s32)self->unk54->unk90;
    data.unk24 = self->unk54;
    data.unk28 = self->unk58;
    data.unk30 = 8;
    data.unk34 = 30.0f;
    data.unk2c = 0;
    Battle387300Object* target = (Battle387300Object*)func_003AC5F0(&data);

    if (target != 0)
    {
        if (self->unkd6_bits.bit6 != 0)
        {
            target->unk394 = from_sixteenths(self->unk54->func_slotC8());
        }

        func_003B2F80(target, 0, func_001F24C0(self->unkd8, 3), func_001F24C0(self->unkd8, 4));
        func_003C8390(target, 4, 30.0f, 210.0f);
        func_003C8390(target, 8, 32.0f, 212.0f);
        func_003C8390(target, 0x10, 39.0f, 51.0f);
        func_003C8390(target, 0x10, 130.0f, 165.0f);
    }

    if (self->unkd6_bits.bit3 == 0)
    {
        self->unk48 = func_003ACF40(self->unk54, (void*)func_001F24C0(self->unkd8, 5));
    }
}

struct Battle3874F0ObjectBitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle3874F0Object
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15[0x3];
    float unk18;
    u8 unk1c[0x34];
    s32 unk50;
    u8 unk54[0x82];
    union
    {
        u8 unkd6;
        Battle3874F0ObjectBitsd6 unkd6_bits;
    };
};

void func_00386250(void* object0, s32 value1, float value2);

void func_00387300(void* object0);

void func_003874F0(Battle3874F0Object* self)
{
    BattleData_68* target = D_1B6468->unk68;

    if (target->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                if (self->unkd6_bits.bit3 == 0)
                {
                    func_00386250(self, 0, 3.0f);
                }

                func_00387300(self);
                self->unk14 = 1;
                break;
            case 1:
                if (self->unk18 < 180.0f)
                {
                    if (target->unk01 >= 6)
                    {
                        goto block_12;
                    }
                }
                else
                {
                block_12:
                    self->unkd6_bits.bit1 = 1;
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (!(self->unk18 < 420.0f))
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        self->unk18 += g_frame_ticks;
    }
}

/** Store 0x2 at receiver offset 0x1AC. */
void func_00387650(ConstantByteSetterOwnertext_003806E0* self)
{
    self->unk1ac = 0x2;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00387660);

struct Battle3879A0Object
{
    u8 unk00[0x60];
    u8 unk60[120];
    s32 unkd8;
    u8 unkdc[0x4];
    float unke0;
    u8 unke4[0xC];
    u8 unkf0[304];
    u8 unk220[1];
};

u8 func_003B3C00(void* object0, void* object1, s32 value2, s32 value3);

extern float D_1B6568;

float func_003AD3C0(void* object0, void* object1, void* object2, s32 value3, void* object4, s32 value5, float value6, float value7);

s32 func_003879A0(Battle3879A0Object* self, void* object, s32 value, s32 value2)
{
    if (!(func_003B3C00(self, object, value, value2) & 0xFF))
    {
        return 0;
    }

    D_1B6568 = 5.0f;
    float result = func_003AD3C0(self->unk60, self->unkf0, self->unk220, 0, 0, 1, 2000.0f, 100.0f);
    *(s32*)&D_1B6568 = 0;

    if (!(result < 0.0f))
    {
        self->unke0 = 0.028571429f * result;
        self->unkd8 = 0;
    }
    else
    {
        self->unke0 = 57.142857f;
        self->unkd8 = 1;
    }

    return 1;
}

/** @brief Destroy the object. */
BattleClass16C3E0::~BattleClass16C3E0()
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00387B00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00388210);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00388630);

struct Battle3888A0ObjectBitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 2;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle3888A0Object
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15[0x3];
    float unk18;
    u8 unk1c[0x34];
    s32 unk50;
    u8 unk54[0x82];
    union
    {
        u8 unkd6;
        Battle3888A0ObjectBitsd6 unkd6_bits;
    };
};

void func_00386250(void* object0, s32 value1, float value2);

void func_00388630(void* object0);

void func_003888A0(Battle3888A0Object* self)
{
    BattleData_68* target = D_1B6468->unk68;

    if (target->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250(self, 0, 1.0f);
                func_00388630(self);
                self->unk14 = 1;
                break;
            case 1:
                if (self->unk18 < 60.0f)
                {
                    if (target->unk01 >= 6)
                    {
                        goto block_10;
                    }
                }
                else
                {
                block_10:
                    self->unkd6_bits.bit1 = 1;
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (!(self->unk18 < 240.0f))
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        self->unk18 += g_frame_ticks;
    }
}

void func_003889F0(void* object)
{
    func_003B24E0(object);

    if (((u8*)object)[0x39D] != 0) {
        ((u8*)object)[0xEB] = 0;
    }
}

struct Battle388A30Object2;

struct Battle388A30Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

float func_003B2750(void* object0);

u32 func_002AEF10(void* object0);

u8 func_003B5CC0(void* object0);

void func_00388A30(BattleClass16C440* self)
{
    u8 value2a4 = self->unk2a4;
    BattleData_68* target = D_1B6468->unk68;

    if (has_missing_bits(target->unk02, value2a4) || target->unk01 >= 9)
    {
        return;
    }

    self->position = ((Battle388A30Object2*)(Battle388A30Object2*)self->unk334)->unk60;
    func_003B2750(self);

    if (func_002AEF10(&self->part_set) && !func_003B5CC0(&self->unk290))
    {
        self->unk39d = 1;
    }
}

struct Battle388AD0Object
{
    u8 unk00[0x70];
    FieldVec4A unk70;
    u8 unk80[0x210];
    u8 unk290[1];
};

u8 func_003B31B0(void* object0, void* object1, s32 value2);

void func_003B5900(void* object0, void* object1, s32 value2);

s32 func_00388AD0(Battle388AD0Object* self, void* object, s32 value)
{
    FieldVec4A vector;

    if (!(func_003B31B0(self, object, value) & 0xFF))
    {
        return 0;
    }

    func_003B5900(self->unk290, &vector, 0);
    self->unk70 = vector;
    return 1;
}

/** @brief Destroy the object. */
BattleClass16C440::~BattleClass16C440()
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00388BD0);

struct Battle388DC0Object;

struct Battle388DC0Object2Bitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 2;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle388DC0Object3
{
    Battle388DC0Object* unk00;
    s16 unk04;
    s16 unk06;
};

struct Battle388DC0Object2
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15[0x3];
    float unk18;
    u8 unk1c[0x34];
    s32 unk50;
    u8 unk54[0x78];
    s32 unkcc;
    u8 unkd0[0x6];
    union
    {
        u8 unkd6;
        Battle388DC0Object2Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x9];
    Battle388DC0Object3 unke0[1];
};

struct Battle388DC0Object
{
    u8 unk00[0x39D];
    u8 unk39d;
};

void func_00386250(void* object0, s32 value1, float value2);

void func_00388BD0(void* object0);

float func_002440D0(void* object0, s32 value1, s32 value2);

void func_00388DC0(Battle388DC0Object2* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250(self, 0, 1.0f);
                func_00388BD0(self);
                self->unk14 = 1;
                break;
            case 1:
                s32 state = 1;
                state &= 0xFF;

                for (s32 i = 0; i < self->unkcc; i++)
                {
                    Battle388DC0Object* target = self->unke0[i].unk00;

                    if (target != 0)
                    {
                        if (target->unk39d != 0)
                        {
                            func_002440D0(D_1B6468->unk18->unkb4, self->unke0[i].unk06, self->unke0[i].unk04);
                            self->unke0[i].unk00 = 0;
                        }
                        else
                        {
                            state = 0;
                        }
                    }
                }

                if (state != 0)
                {
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (self->unkd6_bits.bit1 != 0)
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float value18 = self->unk18;
            value18 += g_frame_ticks;

            if (!(value18 < 60.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }

            self->unk18 = value18;
        }
    }
}

void func_002AE3F0(void* object0);

extern u8 D_3E40A0[];

s32 func_00473940(void* object0, void* object1);

extern u8 D_3E40A8[];

void func_00388F80(BattleClass16C4A0* self)
{
    func_002AE3F0(self);
    void* value50 = (void*)self->model;
    self->unk600 = (void*)func_00473940(value50, D_3E40A0);
    self->unk604 = func_00473940(value50, D_3E40A8);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00388FE0);

class Battle389420Object2;

struct Battle389420Object
{
    u8 unk00[0x338];
    Battle389420Object2* unk338;
    u8 unk33c[0x2DC];
    s32 unk618;
    float unk61c;
};

class Battle389420Object2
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

    virtual s32 func_slot68(s32 value0);

};

u8 func_003C8640(void* object0, void* object1, s32 value2);

void func_002AE510(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

s32 func_00389420(Battle389420Object* self, void* object, s32 value)
{
    float scale;
    s32 state2;

    if (!(func_003C8640(self, object, value) & 0xFF))
    {
        return 0;
    }

    s32 state = self->unk338->func_slot68(0x18);

    if (state < 0)
    {
        state = -state;
    }

    switch (state)
    {
        case 0:
            scale = 0.0f;
            state2 = -1;
            break;
        case 3:
        case 2:
        case 1:
            scale = 30.0f;
            state2 = 0x1FF;
            break;
        case 7:
        case 6:
        case 5:
        case 4:
            scale = 45.0f;
            state2 = 0xFF;
            break;
        default:
            state2 = 0x7F;
            scale = 60.0f;
            break;
    }

    self->unk618 = state2;
    self->unk61c = scale;
    func_002AE510(self, 9, 1, 1, 0);
    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00389510);

/** @brief Destroy the object. */
BattleClass16C4A0::~BattleClass16C4A0()
{
}

struct Battle3897E0ObjectBitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 2;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle3897E0Object
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15[0x3];
    float unk18;
    u8 unk1c[0x34];
    s32 unk50;
    u8 unk54[0x82];
    union
    {
        u8 unkd6;
        Battle3897E0ObjectBitsd6 unkd6_bits;
    };
};

void func_00386250(void* object0, s32 value1, float value2);

void func_00389510(void* object0);

void func_003897E0(Battle3897E0Object* self)
{
    BattleData_68* target = D_1B6468->unk68;

    if (target->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250(self, 0, 2.0f);
                func_00389510(self);
                self->unk14 = 1;
                break;
            case 1:
                if (self->unk18 < 120.0f)
                {
                    if (target->unk01 >= 6)
                    {
                        goto block_10;
                    }
                }
                else
                {
                block_10:
                    self->unkd6_bits.bit1 = 1;
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (!(self->unk18 < 720.0f))
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        self->unk18 += g_frame_ticks;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00389930);

struct Battle389C30ObjectBitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle389C30Object
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15;
    u8 unk16[0x2];
    float unk18;
    u8 unk1c[0x34];
    s32 unk50;
    u8 unk54[0x82];
    union
    {
        u8 unkd6;
        Battle389C30ObjectBitsd6 unkd6_bits;
    };
};

void func_00386250(void* object0, s32 value1, float value2);

void func_00389930(void* object0);

void func_00389C30(Battle389C30Object* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                if (self->unkd6_bits.bit3 == 0)
                {
                    func_00386250(self, 0, 3.0f);
                }

                func_00389930(self);
                self->unk14 = 2;
                break;
            case 2:
                if (self->unkd6_bits.bit1 != 0 && self->unk15 == 0)
                {
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
            default:
                self->unk14 = 2;
                break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float value18 = self->unk18;
            value18 += g_frame_ticks;

            if (!(value18 < 180.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }

            self->unk18 = value18;
        }
    }
}

extern u8 D_3E4100[];
extern u8 D_3E4108[];

void func_002AE3F0(void* object0);

void func_00389D60(BattleEffect* self)
{
    void* value50 = (void*)self->model;

    if (value50 != 0)
    {
        self->unk230 = (s32)lib_find_named_entry((LibEntryManager*)value50, (char*)D_3E4100);
        self->unk28c = (ResidentSoundEmitter*)lib_find_named_entry((LibEntryManager*)value50, (char*)D_3E4108);
        func_002AE3F0(self);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_00389DD0);

struct Battle38A910Object
{
    u8 unk00[0x30];
    s32 unk30;
    u8 unk34[0x10];
    s32 unk44;
};

extern u8 D_16BB00[];

void operator delete[](void* object);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0038A910(Battle38A910Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk44 = (s32)D_16BB00;
        s32 value30 = self->unk30;

        if (value30 != 0)
        {
            operator delete[]((void*)(value30 - 0x10));
        }

        self->unk30 = 0;

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038A980);

struct Battle38ACD0Object
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1B4];
    u8 unk460[48];
    s32 unk490;
    s32 unk494;
};

extern u8 D_16C510[];
extern u8 D_16C534[];
extern u8 D_16C570[];
extern u8 D_16C5F0[];

void func_003BD9A0(void* object0, u32 value1);

extern u8 D_16F580[];

extern u8 D_16F5A4[];

void func_003B5F70(void* object0, s32 value1);

void func_002AEB40(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0038ACD0(Battle38ACD0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16C510;
        self->unk2a8 = (s32)D_16C534;
        self->unk494 = (s32)D_16C570;

        if (self->unk460 != 0)
        {
            self->unk494 = (s32)D_16C5F0;
            s32 value490 = self->unk490;

            if (value490 >= 0)
            {
                BattleData_18_c0* target = D_1B6468->unk18->unkc0;

                if (target != 0)
                {
                    func_003BD9A0((void*)*(s32*)&target->unk04, value490);
                }

                self->unk490 = -1;
            }
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_16F580;
            self->unk2a8 = (s32)D_16F5A4;
            func_003B5F70(self->unk290, 0);
            func_002AEB40(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

extern u8 D_3E4100[];
extern u8 D_3E4108[];

void func_002AE3F0(void* object0);

void func_0038ADC0(BattleEffect* self)
{
    void* value50 = (void*)self->model;

    if (value50 != 0)
    {
        self->unk230 = (s32)lib_find_named_entry((LibEntryManager*)value50, (char*)D_3E4100);
        self->unk28c = (ResidentSoundEmitter*)lib_find_named_entry((LibEntryManager*)value50, (char*)D_3E4108);
        func_002AE3F0(self);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038AE30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038BBC0);

struct Battle38BFD0Object
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1B4];
    u8 unk460[48];
    s32 unk490;
    s32 unk494;
};

extern u8 D_16C580[];
extern u8 D_16C5A4[];
extern u8 D_16C5E0[];
extern u8 D_16C5F0[];

void func_003BD9A0(void* object0, u32 value1);

extern u8 D_16F580[];

extern u8 D_16F5A4[];

void func_003B5F70(void* object0, s32 value1);

void func_002AEB40(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0038BFD0(Battle38BFD0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16C580;
        self->unk2a8 = (s32)D_16C5A4;
        self->unk494 = (s32)D_16C5E0;

        if (self->unk460 != 0)
        {
            self->unk494 = (s32)D_16C5F0;
            s32 value490 = self->unk490;

            if (value490 >= 0)
            {
                BattleData_18_c0* target = D_1B6468->unk18->unkc0;

                if (target != 0)
                {
                    func_003BD9A0((void*)*(s32*)&target->unk04, value490);
                }

                self->unk490 = -1;
            }
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_16F580;
            self->unk2a8 = (s32)D_16F5A4;
            func_003B5F70(self->unk290, 0);
            func_002AEB40(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle38C0C0Object
{
    u8 unk00[0x30];
    s32 unk30;
    s32 unk34;
};

extern u8 D_16C5F0[];

void func_003BD9A0(void* object0, u32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0038C0C0(Battle38C0C0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk34 = (s32)D_16C5F0;
        s32 value30 = self->unk30;

        if (value30 >= 0)
        {
            BattleData_18_c0* target = D_1B6468->unk18->unkc0;

            if (target != 0)
            {
                func_003BD9A0((void*)*(s32*)&target->unk04, value30);
            }

            self->unk30 = -1;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038C150);

struct Battle38C660Object3;

struct Battle38C660ObjectBase
{
    u8 unk00[0x18];
};

class Battle38C660Object : public Battle38C660ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle38C660Object3
{
    u8 unk00;
};

float func_003B2750(void* object0);

float func_002AEF40(void* object0);

void func_0038C150(void* object0);

u32 func_002AEF10(void* object0);

void func_0038C660(BattleClass16C600* self)
{
    if (has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4) == 0)
    {
        func_003B2750(self);

        switch (self->unk36c)
        {
            case 0:
                if (!(func_002AEF40(&self->part_set) < 10.0f))
                {
                    self->unk36c++;
                    return;
                }

                break;
            case 1:
                float value470 = self->unk368 - g_frame_ticks;

                if (value470 <= 0.0f)
                {
                    value470 = self->unk470;
                    func_0038C150(self);
                }

                self->unk368 = value470;

                if (!(func_002AEF40(&self->part_set) < 50.0f))
                {
                    self->unk36c++;
                    return;
                }

                break;
            default:
                if (func_002AEF10(&self->part_set) != 0)
                {
                    ((Battle38C660Object*)&self->unk290)->func_slot0C();
                    ((Battle38C660Object3*)(Battle38C660Object3*)self->unk464)->unk00--;
                }

                break;
        }
    }
}

/** @brief Destroy the object. */
BattleClass16C600::~BattleClass16C600()
{
}

struct Battle38C850Object
{
    u8 unk00[0x1A8];
    float unk1a8;
    u8 unk1ac;
};

void func_0038C850(Battle38C850Object* self)
{
    if (self->unk1ac == 2)
    {
        self->unk1a8 = 200.0f;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038C870);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038D1B0);

struct Battle38D570Object2;
class Battle38D570Object4;

struct Battle38D570Object5
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x144];
    s32 unk230;
    Battle38D570Object4* unk234;
    Battle38D570Object2* unk238;
};

struct Battle38D570ObjectBase
{
    u8 unk00[0x18];
};

class Battle38D570Object : public Battle38D570ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle38D570Object2
{
    u8 unk00[0x820];
    u8 unk820[308];
    s32 unk954;
};

struct Battle38D570Object3Base
{
    u8 unk00[0x18];
};

class Battle38D570Object3 : public Battle38D570Object3Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle38D570Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_16C660[];
extern u8 D_16C680[];
extern u8 D_16F5E0[];
extern u8 D_16F600[];

void func_003B5F70(void* object0, s32 value1);

void func_002710B0(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0038D570(Battle38D570Object5* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16C660;
        self->unke8 = (s32)D_16C680;
        s32 value230 = self->unk230;

        if (value230 != 0)
        {
            ((Battle38D570Object*)(value230 + 0x820))->func_slot0C();
            self->unk230 = 0;
        }

        Battle38D570Object2* target2 = self->unk238;

        if (target2 != 0)
        {
            target2->unk954 = 0;
            ((Battle38D570Object3*)self->unk238->unk820)->func_slot0C();
            self->unk238 = 0;
        }

        Battle38D570Object4* target = self->unk234;

        if (target != 0)
        {
            target->func_slot10();
            self->unk234 = 0;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_16F5E0;
            self->unke8 = (s32)D_16F600;
            func_003B5F70(self->unkd0, 0);
            func_002710B0(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038D680);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038DB70);

struct Battle38DFF0Object
{
    u8 unk00[0x60];
    u8 unk60[724];
    void* unk334;
    void* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x4];
    float unk364;
    u8 unk368[0x4];
    u8 unk36c;
    u8 unk36d[0x23];
    s32 unk390;
    float unk394;
    u8 unk398[0x10C];
    s32 unk4a4;
};

float func_00298760(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

float func_003B5E00(void* object0);

void func_0038DFF0(Battle38DFF0Object* self)
{
    if (self->unk364 == 0.0f)
    {
        if (self->unk36c < 2)
        {
            func_00298760(self->unk338, self->unk334, self->unk60, self->unk358, self->unk35c, 0, self->unk394 * self->unk390, 0, 0);
        }

        self->unk36c = 3;
        s32 value4a4 = self->unk4a4;

        if (value4a4 != 0)
        {
            func_003B5E00((void*)(value4a4 + 0xD0));
        }
    }

    self->unk364 += g_frame_ticks;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038E0A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038EBB0);

class Battle38EF70Object7;
class Battle38EF70Object2;
struct Battle38EF70Object3;
class Battle38EF70Object5;

struct Battle38EF70Object6
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1E4];
    s32 unk490;
    Battle38EF70Object7* unk494;
    s32 unk498;
    Battle38EF70Object5* unk49c;
    Battle38EF70Object3* unk4a0;
    Battle38EF70Object2* unk4a4;
};

class Battle38EF70Object7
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
};

struct Battle38EF70ObjectBase
{
    u8 unk00[0x18];
};

class Battle38EF70Object : public Battle38EF70ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle38EF70Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle38EF70Object3
{
    u8 unk00[0x820];
    u8 unk820[308];
    s32 unk954;
};

struct Battle38EF70Object4Base
{
    u8 unk00[0x18];
};

class Battle38EF70Object4 : public Battle38EF70Object4Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle38EF70Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_16C6C0[];
extern u8 D_16C6E4[];

float func_002628E0(void* object0, void* object1, s32 value2);

extern u8 D_16F580[];

extern u8 D_16F5A4[];

void func_003B5F70(void* object0, s32 value1);

void func_002AEB40(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0038EF70(Battle38EF70Object6* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16C6C0;
        self->unk2a8 = (s32)D_16C6E4;
        self->unk494->func_slot94();
        s32 value498 = self->unk498;

        if (value498 != 0)
        {
            ((Battle38EF70Object*)(value498 + 0x820))->func_slot0C();
            self->unk498 = 0;
        }

        Battle38EF70Object2* target = self->unk4a4;

        if (target != 0)
        {
            if (target != 0)
            {
                target->func_slot10();
                self->unk4a4 = 0;
            }

            self->unk4a4 = 0;
        }

        Battle38EF70Object3* target3 = self->unk4a0;

        if (target3 != 0)
        {
            target3->unk954 = 0;
            ((Battle38EF70Object4*)self->unk4a0->unk820)->func_slot0C();
            self->unk4a0 = 0;
        }

        Battle38EF70Object5* target2 = self->unk49c;

        if (target2 != 0)
        {
            target2->func_slot10();
            self->unk49c = 0;
        }

        void* value490 = (void*)self->unk490;

        if (value490 != 0)
        {
            func_002628E0(D_1B6468->unk18->unkb8, value490, 0);
            self->unk490 = 0;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_16F580;
            self->unk2a8 = (s32)D_16F5A4;
            func_003B5F70(self->unk290, 0);
            func_002AEB40(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

class Battle38F0E0Object;

struct Battle38F0E0Object2
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0xC0];
    s8 unk36c;
    u8 unk36d[0x103];
    FieldVec4A unk470;
    u8 unk480[0x10];
    s32 unk490;
    Battle38F0E0Object* unk494;
    s32 unk498;
    s32 unk49c;
    s32 unk4a0;
    s32 unk4a4;
    u8 unk4a8[0x8];
    s8 unk4b0;
};

class Battle38F0E0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);
};

s32 func_003B3430(void* object0);

extern u8 D_16C6C0[];

extern u8 D_16C6E4[];
extern s32 D_1B6674;

s32 func_00262480(s32 value0);

void func_00262460(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0038F0E0(Battle38F0E0Object2* self)
{
    func_003B3430(self);
    self->unk00 = (s32)D_16C6C0;
    self->unk2a8 = (s32)D_16C6E4;
    self->unk36c = 0;
    self->unk490 = 0;
    self->unk498 = 0;
    self->unk49c = 0;
    self->unk4a0 = 0;
    self->unk4a4 = 0;
    clear_vector((LibVector4*)&self->unk470);
    self->unk494 = (Battle38F0E0Object*)func_00262480(D_1B6674);
    self->unk494->func_slot0C(3);
    func_00262460(self->unk494);
    self->unk4b0 = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038F170);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038F710);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038F8C0);

void func_0038FA20(BattleClass16C720* self)
{
    self->unk494 = func_473040((u32)self->model, D_3E41A8);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038FA60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003806E0", func_0038FB60);
