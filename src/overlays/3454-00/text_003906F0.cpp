#include "include_asm.h"
#include "overlays/3454-00/text_003806E0.h"
#include "overlays/3454-00/text_003906F0.h"
#include "overlays/1067-00/dust_effect.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/3454-00/battle_objects.h"
#include "main/resident_data.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/lib/vector.h"
#include "overlays/3454-00/battle_vu0.h"
#include "overlays/lib/system_settings.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model.h"
#include "main/main.h"
#include "overlays/3454-00/battle_checks.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/object.h"
#include "main/sound.h"
#include "ee.h"
#include "overlays/boot/boot.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/1067-00/bounds_sphere_vu0.h"

void func_003940F0(void* object);

void func_003B5E00(void* object);

void* func_00394790(void* object);

void func_00393750(void* object);

void* func_00393C80(void* object, s16 count);

void func_00393170(void* object);

void* func_00393300(void* object, s16 count);

void* func_00392CD0(void* object, s16 count);

void* func_00391FA0(void* object, s16 count);

void* func_00391CC0(void* object, s16 count);

void func_0038F8C0(void* object);

void* func_003906F0(void* object, s16 count);

void func_0038DFF0(void* object);

void func_0038C850(void* object);

void* func_0038D570(void* object, s16 count);

void* func_0038C7B0(void* object, s16 count);

void* func_0038BFD0(void* object, s16 count);

void* func_0038ACD0(void* object, s16 count);

void* func_00389720(void* object, s16 count);

void* func_00388B30(void* object, s16 count);

void* func_00387A60(void* object, s16 count);

void* func_00385F70(void* object, s16 count);

void* func_00384FD0(void* object, s16 count);

void* func_00384C00(void* object, s16 count);

void* func_00383D40(void* object, s16 count);

void func_00382D70(void* object);

void* func_00383450(void* object, s16 count);

void func_00382A30(void* object);

void* func_00382CD0(void* object, s16 count);

void* func_00382220(void* object, s16 count);

void* func_00381CA0(void* object, s16 count);

void* func_00381450(void* object, s16 count);

void* func_0037FD20(void* object, s16 count);

void* func_003750E0(void* object, s16 count);

void* func_00375180(void* object, s16 count);

void* func_003752C0(void* object, s16 count);

void* func_00375600(void* object, s16 count);

void* func_00375980(void* object, s16 count);

void* func_00374BB0(void* object, s16 count);

void* func_0026F900(void* object, s16 count);

void func_003766F0(void* object, void* source);

void func_00375F30(void* object, void* source);

s32 func_00397480(void* object);

void func_4A8E30(void* object, s32 flags);

extern u8 D_16BC50[];
extern u8 D_15D380[];
extern u8 D_16DFE0[];
extern u8 D_16BC70[];
extern u8 D_16BAE0[];
extern u8 D_16BB00[];

void func_00381180(void* object);

void func_0037DC00(void* object);

extern void func_003B24E0(void* object);

struct WordNonzeroOwnertext_003906F0
{
    u8 unk00[0x14];
    u32 unk14;
};

extern u8 D_15EDA0[];
extern u8 D_16E140[];
extern u8 D_16E590[];

struct FieldArgumentStore12
{
    u32 unk00;
    u32 unk04;
    u8 unk08;
    u8 pad09[3];
    void* unk0c;
};

struct AllocationOwner00394B70
{
    u8 unk00[0x30];
    void* allocation;
    u8 unk34[0x10];
    void* vtable;
};

struct Battle3906F0ObjectBase
{
    u8 unk00[0x18];
};

class Battle3906F0Object : public Battle3906F0ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

extern u8 D_16C720[];
extern u8 D_16C744[];

float func_002440D0(void* object0, s32 value1, s32 value2);

extern u8 D_16F580[];

extern u8 D_16F5A4[];

void func_003B5F70(void* object0, s32 value1);

void func_002AEB40(void* object0, s32 value1);

void operator delete(void* object);

BattleClass16C720::~BattleClass16C720()
{
    void* value498 = unk498;

    if (value498 != 0)
    {
        ((Battle3906F0Object*)((u8*)value498 + 0x820))->func_slot0C();
    }

    if (unk48c != 0)
    {
        func_002440D0(D_1B6468->unk18->unkb4, unk492, unk490);
        unk48c = 0;
    }
}

struct Battle3907D0Object
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0xC0];
    s8 unk36c;
    u8 unk36d[0xF3];
    s32 unk460[11];
    s32 unk48c;
    u8 unk490[0x8];
    s32 unk498;
    s32 unk49c;
    s32 unk4a0;
    s8 unk4a4;
    u8 unk4a5[0x1];
    s8 unk4a6;
};

s32 func_003B3430(void* object0);

extern u8 D_16C720[];

extern u8 D_16C744[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003907D0(Battle3907D0Object* self)
{
    func_003B3430(self);
    self->unk00 = (s32)D_16C720;
    self->unk2a8 = (s32)D_16C744;
    self->unk36c = 0;
    self->unk48c = 0;
    self->unk498 = 0;
    self->unk49c = 0;
    self->unk4a0 = 0;

    for (s32 i = 0; i < 0xB; i++)
    {
        self->unk460[i] = 0;
    }

    self->unk4a4 = 0;
    self->unk4a6 = 0;
    return self;
}

struct Battle390870Object2;
class Battle390870Object6;
struct Battle390870Object4;

class Battle390870Object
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
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x220];
    u8 unk290[164];
    Battle390870Object2* unk334;
    Battle390870Object6* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x34];
    float unk394;
    u8 unk398[0x2];
    s8 unk39a;
    u8 unk39b[0xBD];
    s8 unk458;
};

struct Battle390870Object5Bitsd6
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle390870Object5
{
    u8 unk00[0x48];
    Battle390870Object4* unk48;
    u8 unk4c[0x8];
    Battle390870Object6* unk54;
    Battle390870Object2* unk58;
    u8 unk5c[0x7A];
    union
    {
        u8 unkd6;
        Battle390870Object5Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[8];
    Battle390870Object* unke0;
    s16 unke4;
    s16 unke6;
};

struct Battle390870Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

struct Battle390870Object3Base
{
    u8 unk00[0x18];
};

class Battle390870Object3 : public Battle390870Object3Base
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

class Battle390870Object6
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

struct Battle390870Object4
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x1EC];
    s8 unk1fc;
};

s32 func_003907D0(void* object0);

float func_003AD5A0(void* object0);

s32 func_001F24C0(void* object0, s32 value1);

s32 func_003AD0A0(s32 value0, s32 value1);

s32 func_00243E90(void* object0, void* object1, s32 value2, s32 value3);

s32 func_003ACF40(void* object0, void* object1);

void func_00390870(Battle390870Object5* self)
{
    Battle390870Object* target2 = (Battle390870Object*)operator new(0x4B0, 0);

    if (target2 != 0)
    {
        target2 = (Battle390870Object*)func_003907D0(target2);
    }

    if (target2 != 0)
    {
        Battle390870Object2* target3 = self->unk58;
        target2->unk334 = target3;
        target2->unk338 = self->unk54;
        ((Battle390870Object3*)target2->unk290)->func_slot2C();
        target2->unk358 = 0;
        target2->unk35c = 0xC;
        target2->unk458 = 0;
        FieldVec4A vector = target3->unk60;
        vector.y = func_003AD5A0(&vector);
        target2->unk60 = vector;
        s32 result = func_001F24C0(self->unkd8, 0);
        s32 result2 = func_003AD0A0(result, func_001F24C0(self->unkd8, 1) - result);
        bool state = 1;

        if (target2->func_slot54(func_001F24C0(self->unkd8, 1), func_001F24C0(self->unkd8, 2), result2, 1) & 0xFF)
        {
            s32 result3 = func_00243E90(D_1B6468->unk18->unkb4, target2, 1, 2);

            if (result3 >= 0)
            {
                if (self->unkd6_bits.bit6 != 0)
                {
                    target2->unk394 = from_sixteenths(self->unk54->func_slotC8());
                }

                target2->unk39a = 2;
                state = 0;
                self->unke4 = result3;
                self->unke6 = 2;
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
    self->unk48 = (Battle390870Object4*)func_003ACF40(self->unk54, (void*)func_001F24C0(self->unkd8, 3));
    Battle390870Object4* target = self->unk48;

    if (target != 0 && target2 != 0)
    {
        target->unk0c = target2->unk58;
        target->unk1fc = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_00390AC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_00390C70);

struct Battle390E40ObjectBitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 2;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle390E40Object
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
        Battle390E40ObjectBitsd6 unkd6_bits;
    };
};

void func_00386250(void* object0, s32 value1, float value2);

void func_00390C70(void* object0);

void func_00390E40(Battle390E40Object* self)
{
    BattleData_68* target = D_1B6468->unk68;

    if (target->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250(self, 0, 1.5f);
                func_00390C70(self);
                self->unk14 = 1;
                break;
            case 1:
                if (self->unk18 < 90.0f)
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

struct Battle390F90Object;
struct Battle390F90Object2;
class Battle390F90Object6;
struct Battle390F90Object3;

struct Battle390F90Object5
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
    Battle390F90Object6* unk24;
    Battle390F90Object* unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    u8 unk3c[0x4];
};

struct Battle390F90Object4Bitsd6
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle390F90Object4
{
    u8 unk00[0x48];
    Battle390F90Object3* unk48;
    u8 unk4c[0x8];
    Battle390F90Object6* unk54;
    Battle390F90Object* unk58;
    u8 unk5c[0x7A];
    union
    {
        u8 unkd6;
        Battle390F90Object4Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[8];
    Battle390F90Object2* unke0;
    s16 unke4;
    s16 unke6;
};

struct Battle390F90Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

struct Battle390F90Object2
{
    u8 unk00[0x58];
    s32 unk58;
    u8 unk5c[0x338];
    float unk394;
    u8 unk398[0x261];
    s8 unk5f9;
};

class Battle390F90Object6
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

struct Battle390F90Object3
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

void func_00390F90(Battle390F90Object4* self)
{
    Battle390F90Object5 data;
    FieldVec4A vector;
    data.unk20 = 0;
    data.unk00 = (s32)self->unkd8;
    data.unk1c = 0;
    data.unk08 = 2;
    data.unk14 = 0;
    data.unk0c = 1;
    data.unk18 = 0;
    data.unk04 = 0;
    Battle390F90Object* target3 = self->unk58;
    vector = target3->unk60;
    float result = func_003AD5A0(&vector);
    data.unk10 = (s32)&vector;
    vector.y = result;
    data.unk24 = self->unk54;
    data.unk30 = 9;
    data.unk34 = 45.0f;
    data.unk28 = target3;
    data.unk2c = 0;
    Battle390F90Object2* target2 = (Battle390F90Object2*)func_003AC5F0(&data);

    if (target2 != 0)
    {
        if (self->unkd6_bits.bit6 != 0)
        {
            target2->unk394 = from_sixteenths(self->unk54->func_slotC8());
        }

        target2->unk5f9 = 0;
        func_003C8390(target2, 4, 95.0f, 314.0f);
        self->unke4 = data.unk38;
        self->unke6 = data.unk3a;
    }

    self->unke0 = target2;
    self->unk48 = (Battle390F90Object3*)func_003ACF40(self->unk54, (void*)func_001F24C0(self->unkd8, 3));
    Battle390F90Object3* target = self->unk48;

    if (target != 0 && target2 != 0)
    {
        target->unk0c = target2->unk58;
        target->unk1fc = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_00391120);

struct Battle3912B0Object;

struct Battle3912B0Object4
{
    u8 unk00[0x48];
    s32 unk48;
    u8 unk4c[0x8];
    void* unk54;
    Battle3912B0Object* unk58;
    u8 unk5c[0x7C];
    u8 unkd8[1];
};

struct Battle3912B0Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

struct Battle3912B0Object5
{
    s32 unk00;
    u8 unk04[0x8];
};

class Battle3912B0Object2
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
    u8 unk70[0x220];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    Battle3912B0Object* unk334;
    s32 unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x39];
    s8 unk399;
    u8 unk39a[0x266];
    s32 unk600;
    Battle3912B0Object5 unk604[11];
    s32 unk688;
};

struct Battle3912B0Object3Base
{
    u8 unk00[0x18];
};

class Battle3912B0Object3 : public Battle3912B0Object3Base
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

s32 func_003C8680(void* object0);

extern u8 D_16C790[];
extern u8 D_16C7B4[];

float func_003AD5A0(void* object0);

s32 func_001F24C0(void* object0, s32 value1);

s32 func_00243E90(void* object0, void* object1, s32 value2, s32 value3);

s32 func_003ACF40(void* object0, void* object1);

struct Battle3912B0Object2Layout
{
    s32 unk00;
    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x220];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    Battle3912B0Object* unk334;
    s32 unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x39];
    s8 unk399;
    u8 unk39a[0x266];
    s32 unk600;
    Battle3912B0Object5 unk604[11];
    s32 unk688;
};

struct Battle3912B0Object2LayoutInit : Battle3912B0Object2Layout
{
    Battle3912B0Object2LayoutInit()
    {
        func_003C8680(this);
    }

    ~Battle3912B0Object2LayoutInit();
};

struct Battle3912B0Object2LayoutMade : Battle3912B0Object2LayoutInit
{
    Battle3912B0Object2LayoutMade()
    {
        unk00 = (s32)D_16C790;
        unk2a8 = (s32)D_16C7B4;

        for (s32 i = 0; i < 0xB; i++)
        {
            unk604[i].unk00 = 0;
        }

        unk688 = 0;
    }
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_003912B0(Battle3912B0Object4* self)
{
    bool state;
    Battle3912B0Object* target2 = self->unk58;
    Battle3912B0Object2* target = (Battle3912B0Object2*)new (0) Battle3912B0Object2LayoutMade;

    if (target != 0)
    {
        target->unk334 = target2;
        target->unk338 = (s32)self->unk54;
        ((Battle3912B0Object3*)&target->unk290)->func_slot2C();
        target->unk358 = 0;
        target->unk35c = 0xE;
        target->unk399 = 8;
        target->unk600 = (s32)self->unkd8;
        FieldVec4A vector = target2->unk60;
        vector.y = func_003AD5A0(&vector);
        state = 1;
        target->unk60 = vector;

        if (target->func_slot54(func_001F24C0(self->unkd8, 0), func_001F24C0(self->unkd8, 2), 0, 0) & 0xFF)
        {
            s32 result = func_00243E90(D_1B6468->unk18->unkb4, target, 1, 2);

            if (result >= 0)
            {
                state = 0;
                target->unk290 = 2;
                target->unk294 = result;
            }
        }

        if (state)
        {
            target->func_slot10();
            FlushCache(0);
        }
    }

    self->unk48 = func_003ACF40(self->unk54, (void*)func_001F24C0(self->unkd8, 4));
}

struct Battle391480ObjectBitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 2;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle391480Object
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
        Battle391480ObjectBitsd6 unkd6_bits;
    };
};

void func_00386250(void* object0, s32 value1, float value2);

void func_003912B0(void* object0);

void func_00391480(Battle391480Object* self)
{
    BattleData_68* target = D_1B6468->unk68;

    if (target->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250(self, 0, 2.0f);
                func_003912B0(self);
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_003915D0);

void func_003C83D0(void* object0);

float func_002AEF40(void* object0);

u8 func_0028FDF0(void* object0, void* object1);

u8 func_00291010(void* object0);

u8 func_00290FD0(void* object0);

u8 func_003ACB20(void* object0, s32 value1, float value2);

u8 func_00294F80(s32 value0, s32 value1);

void func_003915D0(void* object0, s32 value1);

void func_00377A40(s32 value0, s32 value1, void* object2, void* object3, s32 value4, s32 value5);

void func_00391AE0(BattleClass16C790* self)
{
    if (has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4) == 0)
    {
        func_003C83D0(self);

        switch (self->unk36f)
        {
            case 0:
                if (!(func_002AEF40(&self->part_set) < 200.0f))
                {
                    self->unk36f++;
                    return;
                }

                break;
            case 1:
                FieldVec4A vector = self->position;
                void* value338 = self->unk338;
                s32 state = func_0028FDF0(self->unk334, value338) & 0xFF;
                s32 state2 = 0;
                BattleData_18_70* target = D_1B6468->unk18->unk70;

                do
                {
                    void* value78 = target->unk78;

                    if (value78 != 0 && state == (func_0028FDF0(value78, self->unk338) & 0xFF) && !func_00291010(value78) && !func_00290FD0(value78) && func_003ACB20(&vector, (s32)value78, 1000.0f) && func_00294F80((s32)value78, (s32)value338) != 0)
                    {
                        func_003915D0(self, (s32)value78);
                        func_00377A40((s32)D_1B6468->unk18->unk114, 0x164, value78, 0, 1, 0);
                    }

                    state2++;
                    target = (BattleData_18_70*)((u8*)target + 4);
                } while (state2 < 0xB);

                if (!(func_002AEF40(&self->part_set) < 340.0f))
                {
                    self->unk36f++;
                }

                break;
        }
    }
}

struct Battle391CC0Object;

struct Battle391CC0Object3
{
    Battle391CC0Object* unk00;
    s16 unk04;
    s16 unk06;
    s32 unk08;
};

struct Battle391CC0Object2
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x358];
    Battle391CC0Object3 unk604[11];
    s32 unk688;
};

struct Battle391CC0Object
{
    u8 unk00[0x1A0];
    s32 unk1a0;
    u8 unk1a4[0x45];
    s8 unk1e9;
};

extern u8 D_16C790[];
extern u8 D_16C7B4[];

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_170160[];
extern u8 D_170184[];
extern u8 D_16F580[];
extern u8 D_16F5A4[];

void func_003B5F70(void* object0, s32 value1);

void func_002AEB40(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00391CC0(Battle391CC0Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16C790;
        self->unk2a8 = (s32)D_16C7B4;

        for (s32 i = 0; i < self->unk688; i++)
        {
            Battle391CC0Object* target = self->unk604[i].unk00;

            if (target != 0)
            {
                bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk604[i].unk06, self->unk604[i].unk04, self->unk604[i].unk08);

                if (result != 0)
                {
                    target->unk1e9 = 1;
                    target->unk1a0 = 0x3D124925;
                }

                self->unk604[i].unk00 = 0;
                self->unk604[i].unk06 = -1;
                self->unk604[i].unk04 = -1;
                self->unk604[i].unk08 = -1;
            }
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_170160;
            self->unk2a8 = (s32)D_170184;

            if (self != 0)
            {
                self->unk00 = (s32)D_16F580;
                self->unk2a8 = (s32)D_16F5A4;
                func_003B5F70(self->unk290, 0);
                func_002AEB40(self, 0);
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

void func_00391E20(void* object)
{
    func_003B24E0(object);

    if (((u8*)object)[0x39D] != 0) {
        ((u8*)object)[0xEB] = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_00391E60);

struct Battle391F40Object
{
    u8 unk00[0x70];
    FieldVec4A unk70;
    u8 unk80[0x210];
    u8 unk290[1];
};

u8 func_003B31B0(void* object0, void* object1, s32 value2);

void func_003B5900(void* object0, void* object1, s32 value2);

s32 func_00391F40(Battle391F40Object* self, void* object, s32 value)
{
    FieldVec4A vector;

    if (!(func_003B31B0(self, object, value) & 0xFF))
    {
        return 0;
    }

    func_003B5900(self->unk290, &vector, 2);
    self->unk70 = vector;
    return 1;
}

/** @brief Destroy the object. */
BattleClass16C800::~BattleClass16C800()
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_00392040);

struct Battle392230Object;

struct Battle392230Object2Bitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 2;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle392230Object3
{
    Battle392230Object* unk00;
    s16 unk04;
    s16 unk06;
};

struct Battle392230Object2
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
        Battle392230Object2Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x9];
    Battle392230Object3 unke0[1];
};

struct Battle392230Object
{
    u8 unk00[0x39D];
    u8 unk39d;
};

void func_00386250(void* object0, s32 value1, float value2);

void func_00392040(void* object0);

float func_002440D0(void* object0, s32 value1, s32 value2);

void func_00392230(Battle392230Object2* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250(self, 0, 1.0f);
                func_00392040(self);
                self->unk14 = 1;
                break;
            case 1:
                s32 state = 1;
                state &= 0xFF;

                for (s32 i = 0; i < self->unkcc; i++)
                {
                    Battle392230Object* target = self->unke0[i].unk00;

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_003923F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_003925E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_00392BE0);

class Battle392CD0Object;

struct Battle392CD0Object2
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1C4];
    Battle392CD0Object* unk470;
};

struct Battle392CD0ObjectBase
{
    u8 unk00[0xC];
};

class Battle392CD0Object : public Battle392CD0ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_16C860[];
extern u8 D_16C884[];
extern u8 D_16F580[];
extern u8 D_16F5A4[];

void func_003B5F70(void* object0, s32 value1);

void func_002AEB40(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00392CD0(Battle392CD0Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16C860;
        self->unk2a8 = (s32)D_16C884;
        Battle392CD0Object* target = self->unk470;

        if (target != 0)
        {
            target->func_slot08(1);
        }

        self->unk470 = 0;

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_00392D90);

struct Battle393010ObjectBitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle393010Object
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
        Battle393010ObjectBitsd6 unkd6_bits;
    };
};

void func_00386250(void* object0, s32 value1, float value2);

void func_00392D90(void* object0);

void func_00393010(Battle393010Object* self)
{
    BattleData_68* target = D_1B6468->unk68;

    if (target->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                if (self->unkd6_bits.bit3 == 0)
                {
                    func_00386250(self, 0, 6.0f);
                }

                func_00392D90(self);
                self->unk14 = 1;
                break;
            case 1:
                if (self->unk18 < 360.0f)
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
                if (!(self->unk18 < 570.0f))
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

struct Battle393170Object
{
    u8 unk00[0x290];
    u8 unk290[212];
    float unk364;
};

void func_003B5E00(void* object0);

float func_003B4180(void* object0);

void func_00393170(Battle393170Object* self)
{
    if (self->unk364 == 0.0f)
    {
        func_003B5E00(self->unk290);
        func_003B4180(self->unk290);
    }

    self->unk364 += g_frame_ticks;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_003931C0);

struct Battle3932A0Object
{
    u8 unk00[0x70];
    FieldVec4A unk70;
    u8 unk80[0x210];
    u8 unk290[1];
};

u8 func_003B31B0(void* object0, void* object1, s32 value2);

void func_003B5900(void* object0, void* object1, s32 value2);

s32 func_003932A0(Battle3932A0Object* self, void* object, s32 value)
{
    FieldVec4A vector;

    if (!(func_003B31B0(self, object, value) & 0xFF))
    {
        return 0;
    }

    func_003B5900(self->unk290, &vector, 2);
    self->unk70 = vector;
    return 1;
}

/** @brief Destroy the object. */
BattleClass16C8C0::~BattleClass16C8C0()
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_003933A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_00393590);

struct Battle393750Object;

struct Battle393750Object2
{
    u8 unk00[0x290];
    u8 unk290[212];
    float unk364;
    u8 unk368[0xF8];
    Battle393750Object* unk460;
};

struct Battle393750Object
{
    u8 unk00[0xA56];
    s8 unka56;
};

void func_003B5E00(void* object0);

float func_003B4180(void* object0);

void func_00393750(Battle393750Object2* self)
{
    func_003B5E00(self->unk290);

    if (self->unk364 == 0.0f)
    {
        func_003B4180(self->unk290);
        Battle393750Object* target = self->unk460;

        if (target != 0)
        {
            target->unka56 = 1;
            self->unk460 = 0;
        }
    }

    self->unk364 += g_frame_ticks;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_003937C0);

struct Battle393910Object4;
struct Battle393910Object2;

struct Battle393910Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

struct Battle393910Object
{
    u8 unk00[0x24];
    float unk24;
};

struct Battle393910Object2
{
    u8 unk00[0xA56];
    s8 unka56;
};

float func_003B2750(void* object0);

void func_002AE780(s32 value0, s32 value1, s32 value2, float value3);

void func_003937C0(void* object0);

s32 func_002AEF10(void* object0);

s32 func_003B5C90(void* object0, u8 value1);

void func_003B5E00(void* object0);

void* func_003B5CC0(void* object0);

void func_00393910(BattleClass16C920* self)
{
    u8 value2a4 = self->unk2a4;
    BattleData_68* target3 = D_1B6468->unk68;

    if (has_missing_bits(target3->unk02, value2a4) || target3->unk01 >= 9)
    {
        return;
    }

    func_003B2750(self);
    u8 value36c = self->unk36c;

    switch (value36c)
    {
        case 0:
            if (D_1B6468->unk68->unk01 >= 6)
            {
                self->unk36c = value36c + 1;
            }
            else
            {
                func_002AE780((s32)self, 0, 0, 1.0f);

                if (!(self->unk368 < 8.0f))
                {
                    func_003937C0(self);
                    self->unk368 = 0.0f;
                }

                if (func_002AEF10(&self->part_set) == 0)
                {
                    FieldVec4A vector = ((Battle393910Object4*)(Battle393910Object4*)self->unk334)->unk60;
                    Battle393910Object* target = (Battle393910Object*)func_003B5C90(&self->unk290, 0);

                    if (target != 0)
                    {
                        vector.y += target->unk24;
                    }

                    self->position = vector;
                }
                else
                {
                    func_003B5E00(&self->unk290);
                    self->unk36c++;
                    Battle393910Object2* target2 = (Battle393910Object2*)self->unk460;

                    if (target2 != 0)
                    {
                        target2->unka56 = 1;
                        self->unk460 = 0;
                    }
                }
            }

            break;
        case 1:
            if (func_003B5CC0(&self->unk290) == 0)
            {
                self->unk39d = 1;
            }

            break;
    }

    self->unk368 += g_frame_ticks;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_00393AA0);

/** @brief Destroy the object. */
BattleClass16C920::~BattleClass16C920()
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_00393D20);

struct Battle393F30Object;

struct Battle393F30Object2Bitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 2;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle393F30Object3
{
    Battle393F30Object* unk00;
    s16 unk04;
    s16 unk06;
};

struct Battle393F30Object2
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
        Battle393F30Object2Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x9];
    Battle393F30Object3 unke0[1];
};

struct Battle393F30Object
{
    u8 unk00[0x39D];
    u8 unk39d;
};

void func_00386250(void* object0, s32 value1, float value2);

void func_00393D20(void* object0);

float func_002440D0(void* object0, s32 value1, s32 value2);

void func_00393F30(Battle393F30Object2* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250(self, 0, 1.0f);
                func_00393D20(self);
                self->unk14 = 1;
                break;
            case 1:
                s32 state = 1;
                state &= 0xFF;

                for (s32 i = 0; i < self->unkcc; i++)
                {
                    Battle393F30Object* target = self->unke0[i].unk00;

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
            float scale = self->unk18 + g_frame_ticks;
            self->unk18 = scale;

            if (!(scale < 60.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }
        }
    }
}

void func_003940F0(void* object)
{
    func_003B5E00((u8*)object + 0xD0);
    ((u8*)object)[0x1AC] = 2;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_00394120);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_00394640);

struct Battle394790Object2
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x164];
    s32 unk250;
};

struct Battle394790ObjectBase
{
    u8 unk00[0x18];
};

class Battle394790Object : public Battle394790ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

extern u8 D_16C980[];
extern u8 D_16C9A0[];
extern u8 D_16F5E0[];
extern u8 D_16F600[];

void func_003B5F70(void* object0, s32 value1);

void func_002710B0(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00394790(Battle394790Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16C980;
        self->unke8 = (s32)D_16C9A0;
        s32 value250 = self->unk250;

        if (value250 != 0)
        {
            ((Battle394790Object*)(value250 + 0xD0))->func_slot0C();
            self->unk250 = 0;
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_00394850);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_00394A00);

void* func_00394B70(void* object, s16 count)
{
    AllocationOwner00394B70* receiver = (AllocationOwner00394B70*)object;

    if (receiver != 0) {
        receiver->vtable = D_16BAE0;

        if (receiver != 0) {
            receiver->vtable = D_16BB00;

            if (receiver->allocation != 0) {
                operator delete[]((u8*)receiver->allocation - 0x10);
            }

            receiver->allocation = 0;
        }

        if (count > 0) {
            operator delete(object);
        }
    }

    return object;
}

class Battle394C00Object;

struct Battle394C00Object2
{
    u8 unk00[0x50];
    Battle394C00Object* unk50;
    u8 unk54[0xC];
    float unk60;
    float unk64;
    float unk68;
    float unk6c;
};

class Battle394C00Object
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

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

void* func_00394C00(Battle394C00Object2* self)
{
    Battle394C00Object* target = self->unk50;

    if (target->unk61 == 0)
    {
        target->func_slot60();
    }

    Battle394C00Object* target2 = self->unk50;
    self->unk60 = target2->unk9c;
    self->unk64 = target2->unkac;
    self->unk68 = target2->unkbc;
    self->unk6c = 1.0f;
    return &self->unk60;
}

float func_00394C70(void* object)
{
    return 1.0f;
}

struct Battle394C80Object
{
    s32 unk00;
    u8 unk04[0xB];
    u8 unk0f;
    u8 unk10[0x34];
};

struct Battle394C80Object2
{
    u8 unk00[0x920];
    Battle394C80Object* unk920;
};

void func_00396210(void* object0, void* object1);

extern u8 D_16BC70[];

struct Battle394C80ObjectInit : Battle394C80Object
{
    Battle394C80ObjectInit(Battle394C80Object2* self)
    {
        func_00396210(this, self);
    }

    ~Battle394C80ObjectInit();
};

struct Battle394C80ObjectMade : Battle394C80ObjectInit
{
    Battle394C80ObjectMade(Battle394C80Object2* self) : Battle394C80ObjectInit(self)
    {
        unk00 = (s32)D_16BC70;
        unk0f = 130;
    }
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_00394C80(Battle394C80Object2* self)
{
    Battle394C80Object* target = new (0) Battle394C80ObjectMade(self);

    self->unk920 = target;
}

void* func_00394CE0(void* object, s16 count)
{
    if (object != 0) {
        *(void**)object = D_16DFE0;

        if (object != 0) {
            *(void**)object = D_16BC50;

            if (object != 0) {
                *(void**)object = D_15D380;
                func_4A8E30(object, 0);
            }
        }

        if (count > 0) {
            operator delete(object);
        }
    }

    return object;
}

s32 func_00394D60(void* object)
{
    return 0;
}

s16 func_00394D70(void* object)
{
    return ((u8*)object)[0x949] != 0 ? 9 : 3;
}

void* func_00394D90(void* object, s16 count)
{
    if (object != 0) {
        *(void**)object = D_16BC50;

        if (object != 0) {
            *(void**)object = D_15D380;
            func_4A8E30(object, 0);
        }

        if (count > 0) {
            operator delete(object);
        }
    }

    return object;
}

void* func_00394E00(void* object, s16 count)
{
    if (object != 0) {
        *(void**)object = D_16BC70;

        if (object != 0) {
            *(void**)object = D_16DFE0;

            if (object != 0) {
                *(void**)object = D_16BC50;

                if (object != 0) {
                    *(void**)object = D_15D380;
                    func_4A8E30(object, 0);
                }
            }
        }

        if (count > 0) {
            operator delete(object);
        }
    }

    return object;
}

void func_00394E90(void* object)
{
}

s32 func_00394EA0(void* object)
{
    return 1;
}

s32 func_00394EB0(void* object)
{
    return 5;
}

s32 func_00394EC0(void* object)
{
    return 1;
}

// TODO: These look like compiler this-adjusting thunks written out by hand. With C++ exceptions on they get a
// stack frame instead of the original tail jump, so they only match with exceptions off.
#pragma exceptions off

/** Call func_003940F0 with the object adjusted backward by 0xD0. */
void func_00394ED0(void* object)
{
    func_003940F0((u8*)object - 0xD0);
}

/** Return func_00394790's result for the object adjusted by -0xD0. */
void* func_00394EE0(void* object)
{
    return func_00394790((u8*)object - 0xD0);
}

/** Call func_00393750 with the object adjusted backward by 0x290. */
void func_00394EF0(void* object)
{
    func_00393750((u8*)object - 0x290);
}

/** Return func_00393C80's result for the adjusted object and count. */
void* func_00394F00(void* object, s16 count)
{
    return func_00393C80((u8*)object - 0x290, count);
}

/** Call func_00393170 with the object adjusted backward by 0x290. */
void func_00394F10(void* object)
{
    func_00393170((u8*)object - 0x290);
}

/** Return func_00393300's result for the adjusted object and count. */
void* func_00394F20(void* object, s16 count)
{
    return func_00393300((u8*)object - 0x290, count);
}

/** Return func_00392CD0's result for the adjusted object and count. */
void* func_00394F30(void* object, s16 count)
{
    return func_00392CD0((u8*)object - 0x290, count);
}

/** Call func_00391E20 with the object adjusted backward by 0x290. */
void func_00394F40(void* object)
{
    func_00391E20((u8*)object - 0x290);
}

/** Return func_00391FA0's result for the adjusted object and count. */
void* func_00394F50(void* object, s16 count)
{
    return func_00391FA0((u8*)object - 0x290, count);
}

/** Return func_00391CC0's result for the adjusted object and count. */
void* func_00394F60(void* object, s16 count)
{
    return func_00391CC0((u8*)object - 0x290, count);
}

/** Call func_0038F8C0 with the object adjusted backward by 0x290. */
void func_00394F70(void* object)
{
    func_0038F8C0((u8*)object - 0x290);
}

/** Return func_003906F0's result for the adjusted object and count. */
void* func_00394F90(void* object, s16 count)
{
    return func_003906F0((u8*)object - 0x290, count);
}

/** Call func_0038DFF0 with the object adjusted backward by 0x290. */
void func_00394FA0(void* object)
{
    func_0038DFF0((u8*)object - 0x290);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_00394FB0);

/** Call func_0038C850 with the object adjusted backward by 0xD0. */
void func_00394FC0(void* object)
{
    func_0038C850((u8*)object - 0xD0);
}

/** Return func_0038D570's result for the adjusted object and count. */
void* func_00394FD0(void* object, s16 count)
{
    return func_0038D570((u8*)object - 0xD0, count);
}

/** Return func_0038C7B0's result for the adjusted object and count. */
void* func_00394FE0(void* object, s16 count)
{
    return func_0038C7B0((u8*)object - 0x290, count);
}

/** Return func_0038BFD0's result for the adjusted object and count. */
void* func_00394FF0(void* object, s16 count)
{
    return func_0038BFD0((u8*)object - 0x290, count);
}

/** Return func_0038BFD0's result for the adjusted object and count. */
void* func_00395000(void* object, s16 count)
{
    return func_0038BFD0((u8*)object - 0x460, count);
}

/** Return func_0038ACD0's result for the adjusted object and count. */
void* func_00395010(void* object, s16 count)
{
    return func_0038ACD0((u8*)object - 0x290, count);
}

/** Return func_0038ACD0's result for the adjusted object and count. */
void* func_00395020(void* object, s16 count)
{
    return func_0038ACD0((u8*)object - 0x460, count);
}

/** Return func_00389720's result for the adjusted object and count. */
void* func_00395030(void* object, s16 count)
{
    return func_00389720((u8*)object - 0x290, count);
}

/** Call func_003889F0 with the object adjusted backward by 0x290. */
void func_00395040(void* object)
{
    func_003889F0((u8*)object - 0x290);
}

/** Return func_00388B30's result for the adjusted object and count. */
void* func_00395050(void* object, s16 count)
{
    return func_00388B30((u8*)object - 0x290, count);
}

/** Call func_00387650 with the object adjusted backward by 0xD0. */
void func_00395060(void* object)
{
    func_00387650((u8*)object - 0xD0);
}

/** Return func_00387A60's result for the adjusted object and count. */
void* func_00395070(void* object, s16 count)
{
    return func_00387A60((u8*)object - 0xD0, count);
}

/** Call func_00386060 with the object adjusted backward by 0xD0. */
void func_00395080(void* object)
{
    func_00386060((u8*)object - 0xD0);
}

/** Return func_00385F70's result for the adjusted object and count. */
void* func_00395090(void* object, s16 count)
{
    return func_00385F70((u8*)object - 0xD0, count);
}

/** Return func_00385F70's result for the object adjusted backward by 0x220. */
void* func_003950A0(void* object, s16 count)
{
    return func_00385F70((u8*)object - 0x220, count);
}

/** Return func_00384FD0's result for the adjusted object and count. */
void* func_003950B0(void* object, s16 count)
{
    return func_00384FD0((u8*)object - 0x290, count);
}

/** Return func_00384C00's result for the adjusted object and count. */
void* func_003950C0(void* object, s16 count)
{
    return func_00384C00((u8*)object - 0x290, count);
}

/** Return func_00383D40's result for the adjusted object and count. */
void* func_003950D0(void* object, s16 count)
{
    return func_00383D40((u8*)object - 0x290, count);
}

/** Call func_00382D70 with the object adjusted backward by 0x290. */
void func_003950E0(void* object)
{
    func_00382D70((u8*)object - 0x290);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_003950F0);

/** Return func_00383450's result for the adjusted object and count. */
void* func_00395100(void* object, s16 count)
{
    return func_00383450((u8*)object - 0x290, count);
}

/** Call func_00382A30 with the object adjusted backward by 0x290. */
void func_00395110(void* object)
{
    func_00382A30((u8*)object - 0x290);
}

/** Return func_00382CD0's result for the adjusted object and count. */
void* func_00395120(void* object, s16 count)
{
    return func_00382CD0((u8*)object - 0x290, count);
}

/** Return func_00382220's result for the adjusted object and count. */
void* func_00395130(void* object, s16 count)
{
    return func_00382220((u8*)object - 0x290, count);
}

/** Return func_00381CA0's result for the adjusted object and count. */
void* func_00395140(void* object, s16 count)
{
    return func_00381CA0((u8*)object - 0x290, count);
}

/** Call func_00381180 with the object adjusted backward by 0x290. */
void func_00395150(void* object)
{
    func_00381180((u8*)object - 0x290);
}

/** Return func_00381450's result for the adjusted object and count. */
void* func_00395160(void* object, s16 count)
{
    return func_00381450((u8*)object - 0x290, count);
}

/** Call func_0037DC00 with the object adjusted backward by 0x290. */
void func_00395170(void* object)
{
    func_0037DC00((u8*)object - 0x290);
}

/** Return func_0037FD20's result for the adjusted object and count. */
void* func_00395180(void* object, s16 count)
{
    return func_0037FD20((u8*)object - 0x290, count);
}

/** Return func_003750E0's result for the object adjusted backward by 0xD0. */
void* func_00395190(void* object, s16 count)
{
    return func_003750E0((u8*)object - 0xD0, count);
}

/** Return func_0026F900's result for the adjusted object and count. */
void* func_003951A0(void* object, s16 count)
{
    return func_0026F900((u8*)object - 0x290, count);
}

/** Return func_00375180's result for the object adjusted backward by 0xD0. */
void* func_003951B0(void* object, s16 count)
{
    return func_00375180((u8*)object - 0xD0, count);
}

/** Return func_003752C0's result for the object adjusted backward by 0xD0. */
void* func_003951C0(void* object, s16 count)
{
    return func_003752C0((u8*)object - 0xD0, count);
}

/** Return func_00375600's result for the adjusted object and count. */
void* func_003951D0(void* object, s16 count)
{
    return func_00375600((u8*)object - 0x290, count);
}

/** Return func_00375980's result for the adjusted object and count. */
void* func_003951E0(void* object, s16 count)
{
    return func_00375980((u8*)object - 0x290, count);
}

/** Call func_003766F0 with the adjusted object and source object. */
void func_003951F0(void* object, void* source)
{
    func_003766F0((u8*)object - 0x480, source);
}

/** Return func_00397480's result for the object adjusted backward by 0x820. */
s32 func_00395200(void* object)
{
    return func_00397480((u8*)object - 0x820);
}

/** Return func_00374BB0's result for the adjusted object and count. */
void* func_00395210(void* object, s16 count)
{
    return func_00374BB0((u8*)object - 0x290, count);
}

/** Call func_00375F30 with the adjusted object and source object. */
void func_00395220(void* object, void* source)
{
    func_00375F30((u8*)object - 0x480, source);
}

#pragma exceptions reset

struct Battle395230Object2;

struct Battle395230Object
{
    s32 unk00;
    u8 unk04[0xB];
    u8 unk0f;
    u8 unk10[0x9];
    s8 unk19;
    u8 unk1a[0x16];
    Battle395230Object2* unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s8 unk40;
    s8 unk41;
    s8 unk42;
};

struct Battle395230Object2
{
    u8 unk00[0x920];
    Battle395230Object* unk920;
};

void func_004ABA60(void* object0);

extern u8 D_16BC50[];
extern u8 D_16DFE0[];

struct Battle395230ObjectInit : Battle395230Object
{
    Battle395230ObjectInit()
    {
        func_004ABA60(this);
    }

    ~Battle395230ObjectInit();
};

struct Battle395230ObjectMade : Battle395230ObjectInit
{
    Battle395230ObjectMade(Battle395230Object2* self)
    {
        unk00 = (s32)D_16BC50;
        unk00 = (s32)D_16DFE0;
        unk19 = 1;
        unk0f = 0x80;
        unk30 = self;
        unk3c = 0;
        unk38 = 0;
        unk34 = 0;
        unk40 = 0;
        unk41 = 0;
        unk42 = 1;
    }
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_00395230(Battle395230Object2* self)
{
    Battle395230Object* target = new (0) Battle395230ObjectMade(self);

    self->unk920 = target;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_003952C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_00395A40);

struct Battle396210Object
{
    s32 unk00;
    u8 unk04[0xB];
    u8 unk0f;
    u8 unk10[0x9];
    s8 unk19;
    u8 unk1a[0x16];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s8 unk40;
    s8 unk41;
    s8 unk42;
};

void func_004ABA60(void* object0);

extern u8 D_16BC50[];
extern u8 D_16DFE0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00396210(Battle396210Object* self, void* object)
{
    func_004ABA60(self);
    self->unk00 = (s32)D_16BC50;
    self->unk00 = (s32)D_16DFE0;
    self->unk19 = 1;
    self->unk0f = 0x80;
    self->unk30 = (s32)object;
    self->unk3c = 0;
    self->unk38 = 0;
    self->unk34 = 0;
    self->unk40 = 0;
    self->unk41 = 0;
    self->unk42 = 1;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_00396290);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_003962C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_003966A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_003968D0);

struct Battle3971A0Object2
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

struct Battle3971A0Object
{
    float unk00;
    float unk04;
    float unk08;
    u8 unk0c[0x4];
    float unk10;
    float unk14;
    float unk18;
};

void func_003971A0(Battle3971A0Object* self, Battle3971A0Object2* object)
{
    object->unk00 = 0.5f * (self->unk10 - self->unk00);
    object->unk04 = 0.5f * (self->unk14 - self->unk04);
    object->unk08 = 0.5f * (self->unk18 - self->unk08);
    object->unk0c = 1.0f;
}

struct Battle3971F0Object2
{
    float unk00;
    float unk04;
    float unk08;
};

struct Battle3971F0Object
{
    float unk00;
    float unk04;
    float unk08;
    u8 unk0c[0x4];
    float unk10;
    float unk14;
    float unk18;
};

void func_003971F0(Battle3971F0Object* self, Battle3971F0Object2* object)
{
    FieldVec4A vector;
    vector.x = 0.5f;
    object->unk00 = 0.5f * (self->unk00 + self->unk10);
    object->unk04 = 0.5f * (self->unk04 + self->unk14);
    object->unk08 = 0.5f * (self->unk08 + self->unk18);
    vu0_bounds_sphere(object, self, &self->unk10, &vector);
}

void func_00397290(unsigned __int128* first, unsigned __int128* second, const unsigned __int128* source)
{
    unsigned __int128 value = *source;
    *second = value;
    *first = value;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_003972A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_00397480);

class Battle3976C0Object;

struct Battle3976C0Object2
{
    s32 unk00;
    u8 unk04[0x63C];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
    u8 unk83c[228];
    Battle3976C0Object* unk920;
};

class Battle3976C0Object
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_16E010[];
extern u8 D_16E0C4[];
extern u8 D_16E108[];
extern u8 D_16F0B0[];
extern u8 D_16F164[];
extern u8 D_16F1A8[];
extern u8 D_16E480[];
extern u8 D_16E534[];
extern u8 D_16E578[];

void func_00456010(void* object0, s32 value1);

void func_004A8450(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003976C0(Battle3976C0Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16E010;
        self->unk640 = (s32)D_16E0C4;
        self->unk838 = (s32)D_16E108;

        if (self != 0)
        {
            self->unk00 = (s32)D_16F0B0;
            self->unk640 = (s32)D_16F164;
            self->unk838 = (s32)D_16F1A8;

            if (self != 0)
            {
                self->unk00 = (s32)D_16E480;
                self->unk640 = (s32)D_16E534;
                self->unk838 = (s32)D_16E578;
                Battle3976C0Object* target = self->unk920;

                if (target != 0)
                {
                    if (target != 0)
                    {
                        target->func_slot08(1);
                    }

                    self->unk920 = 0;
                    FlushCache(0);
                }

                func_00456010(self->unk83c, -1);
                func_004A8450(self, 0);
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3977D0Object
{
    s32 unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x5D2];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
    u8 unk83c[0x134];
    FieldVec4A unk970;
    FieldVec4A unk980;
    FieldVec4A unk990;
    s32 unk9a0;
    s32 unk9a4;
    u8 unk9a8[0x8];
    FieldVec4A unk9b0;
    FieldVec4A unk9c0;
    FieldVec4A unk9d0;
    s32 unk9e0;
    s32 unk9e4;
    u8 unk9e8[0x8];
    FieldVec4A unk9f0;
    FieldVec4A unka00;
    u8 unka10[0x9C];
    s32 unkaac;
    u8 unkab0[0x4];
    s8 unkab4;
    s8 unkab5;
    s8 unkab6;
    s8 unkab7;
    s8 unkab8;
};

void func_003AF200(void* object0);

extern u8 D_16E010[];

extern u8 D_16E0C4[];
extern u8 D_16E108[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003977D0(Battle3977D0Object* self)
{
    func_003AF200(self);
    self->unk00 = (s32)D_16E010;
    self->unk640 = (s32)D_16E0C4;
    self->unk838 = (s32)D_16E108;
    self->unk6c = 0x5000;
    clear_vector((LibVector4*)&self->unk9f0);
    clear_vector((LibVector4*)&self->unka00);
    self->unkaac = 0;
    self->unkab6 = 0;
    self->unkab4 = 0;
    self->unkab5 = 0;
    self->unkab7 = 0;
    self->unkab8 = 0;
    clear_vector((LibVector4*)&self->unk970);
    clear_vector((LibVector4*)&self->unk980);
    clear_vector((LibVector4*)&self->unk990);
    self->unk9a0 = 0;
    self->unk9a4 = 0;
    clear_vector((LibVector4*)&self->unk9b0);
    clear_vector((LibVector4*)&self->unk9c0);
    clear_vector((LibVector4*)&self->unk9d0);
    self->unk9e0 = 0;
    self->unk9e4 = 0;
    return self;
}

struct Battle397870Object
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    FieldVec4A unk30;
    float unk40;
    float unk44;
    float unk48;
    float unk4c;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    float unk5c;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6c;
    s32 unk70;
    s32 unk74;
    s32 unk78;
    s32 unk7c;
    s32 unk80;
    float unk84;
    s32 unk88;
    float unk8c;
    s32 unk90;
    s32 unk94;
    s32 unk98;
    float unk9c;
    s32 unka0;
    s32 unka4;
    s32 unka8;
    s8 unkac;
};

void func_00397870(s32 value, Battle397870Object* object)
{
    clear_vector((LibVector4*)&object->unk00);
    object->unk58 = 0;
    object->unk5c = 1.0f;
    object->unk60 = 2;
    object->unk64 = 0;
    object->unk50 = 0;
    object->unk54 = 0;
    object->unkac = 0;
    clear_vector((LibVector4*)&object->unk20);
    object->unk68 = 0;
    clear_vector((LibVector4*)&object->unk30);
    object->unk6c = 0;
    object->unk70 = 0;
    object->unk74 = 0;
    object->unk78 = 0;
    object->unk40 = 128.0f;
    object->unk44 = 128.0f;
    object->unk48 = 128.0f;
    object->unk4c = 128.0f;
    object->unk7c = 0;
    object->unk80 = 0;
    object->unk84 = 128.0f;
    object->unk88 = 1;
    object->unk8c = 10.0f;
    object->unk90 = 0;
    object->unk94 = 0;
    object->unk98 = 0;
    object->unk9c = 1.0f;
    object->unka0 = 0;
    object->unka4 = 1;
    clear_vector((LibVector4*)&object->unk10);
    object->unka8 = 100;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_00397910);

struct Battle397D80Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16DE20[];
extern u8 D_16DEE4[];
extern u8 D_16DF00[];
extern u8 D_16DFC4[];

void func_003D2410(void* object0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00397D80(Battle397D80Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16DE20;
        self->unk40 = (s32)D_16DEE4;

        if (self != 0)
        {
            self->unk00 = (s32)D_16DF00;
            self->unk40 = (s32)D_16DFC4;
            func_003D2410(self, 0);
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

struct Battle397E10Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16DF00[];
extern u8 D_16DFC4[];

void func_003D2410(void* object0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00397E10(Battle397E10Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16DF00;
        self->unk40 = (s32)D_16DFC4;
        func_003D2410(self, 0);

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

struct Battle397E80Object
{
    s32 unk00;
    u8 unk04[0x59C];
    s32 unk5a0;
    u8 unk5a4[0x4];
    s32 unk5a8;
    s32 unk5ac;
    u8 unk5b0[0x558];
    s32 unkb08;
};

extern u8 D_16DD20[];
extern u8 D_16DDC0[];
extern u8 D_16DDD0[];
extern u8 D_16DDE8[];
extern u8 D_16DE08[];

void func_0046B4A0(void* object0, s16 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00397E80(Battle397E80Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16DD20;
        self->unk5a0 = (s32)D_16DDC0;
        self->unk5a8 = (s32)D_16DDD0;
        self->unk5ac = (s32)D_16DDE8;
        self->unkb08 = (s32)D_16DE08;
        func_0046B4A0(self, 0);

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

struct Battle397F10Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16E160[];
extern u8 D_16E224[];
extern u8 D_16DE20[];
extern u8 D_16DEE4[];
extern u8 D_16DF00[];
extern u8 D_16DFC4[];

void func_003D2410(void* object0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00397F10(Battle397F10Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16E160;
        self->unk40 = (s32)D_16E224;

        if (self != 0)
        {
            self->unk00 = (s32)D_16DE20;
            self->unk40 = (s32)D_16DEE4;

            if (self != 0)
            {
                self->unk00 = (s32)D_16DF00;
                self->unk40 = (s32)D_16DFC4;
                func_003D2410(self, 0);
            }
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

s32 func_00397FC0(WordNonzeroOwnertext_003906F0* self)
{
    return self->unk14 != 0;
}

struct Battle397FD0Object
{
    s32 unk00;
    u8 unk04[0x59C];
    s32 unk5a0;
    u8 unk5a4[0x4];
    s32 unk5a8;
    s32 unk5ac;
    u8 unk5b0[0x558];
    s32 unkb08;
};

extern u8 D_16E240[];
extern u8 D_16E2E0[];
extern u8 D_16E2F0[];
extern u8 D_16E308[];
extern u8 D_16E328[];
extern u8 D_16DD20[];
extern u8 D_16DDC0[];
extern u8 D_16DDD0[];
extern u8 D_16DDE8[];
extern u8 D_16DE08[];

void func_0046B4A0(void* object0, s16 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00397FD0(Battle397FD0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16E240;
        self->unk5a0 = (s32)D_16E2E0;
        self->unk5a8 = (s32)D_16E2F0;
        self->unk5ac = (s32)D_16E308;
        self->unkb08 = (s32)D_16E328;

        if (self != 0)
        {
            self->unk00 = (s32)D_16DD20;
            self->unk5a0 = (s32)D_16DDC0;
            self->unk5a8 = (s32)D_16DDD0;
            self->unk5ac = (s32)D_16DDE8;
            self->unkb08 = (s32)D_16DE08;
            func_0046B4A0(self, 0);
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

void func_003980A0(void* object)
{
    *(unsigned __int128*)object = 0;
}

struct Battle3980B0Object
{
    s32 unk00;
    u8 unk04[0x59C];
    s32 unk5a0;
    u8 unk5a4[0x4];
    s32 unk5a8;
    s32 unk5ac;
    u8 unk5b0[0x540];
    s32 unkaf0;
    s32 unkaf4;
    s32 unkaf8;
    s32 unkafc;
    float unkb00;
    s8 unkb04;
    s8 unkb05;
    u8 unkb06[0x2];
    s32 unkb08;
    s32 unkb0c;
    s32 unkb10;
    s32 unkb14;
    s32 unkb18;
    float unkb1c;
    s32 unkb20;
    s32 unkb24;
    s32 unkb28;
    s32 unkb2c;
};

void func_0046B620(void* object0);

extern u8 D_16F670[];
extern u8 D_16DD20[];
extern u8 D_16DDC0[];
extern u8 D_16DDD0[];
extern u8 D_16DDE8[];
extern u8 D_16DE08[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003980B0(Battle3980B0Object* self)
{
    func_0046B620(self);
    self->unkb08 = (s32)D_16F670;
    self->unkaf0 = -1;
    self->unkaf4 = -1;
    self->unkaf8 = 0;
    self->unkafc = 0;
    self->unkb00 = -1.0f;
    self->unkb04 = 0;
    self->unkb05 = 0;
    self->unk00 = (s32)D_16DD20;
    self->unk5a0 = (s32)D_16DDC0;
    self->unk5a8 = (s32)D_16DDD0;
    self->unk5ac = (s32)D_16DDE8;
    self->unkb08 = (s32)D_16DE08;
    self->unkb14 = 0;
    self->unkb18 = 0;
    self->unkb1c = 1.0f;
    self->unkb20 = 0;
    self->unkb24 = 0;
    self->unkb28 = 2;
    self->unkb2c = 0;
    self->unkb0c = 0;
    self->unkb10 = 0;
    return self;
}

class Battle398170Object2;

struct Battle398170Object3
{
    s32 unk00;
    Battle398170Object2* unk04;
    u8 unk08[0x4];
    s32 unk0c;
};

struct Battle398170ObjectBase
{
    u8 unk00[0x18];
};

class Battle398170Object : public Battle398170ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle398170Object2
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_16E140[];
extern u8 D_15EDA0[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00398170(Battle398170Object3* self, s16 value)
{
    if (self != 0)
    {
        self->unk0c = (s32)D_16E140;
        void* state = (void*)self->unk00;

        if (state != 0)
        {
            lib_image_model_release((LibImageModel*)state);
            ((Battle398170Object*)(self->unk00 + 0xAF0))->func_slot0C();
        }

        Battle398170Object2* target = self->unk04;

        if (target != 0)
        {
            target->func_slot08(1);
        }

        self->unk04 = 0;
        FlushCache(0);

        if (self != 0)
        {
            self->unk0c = (s32)D_15EDA0;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

void* func_00398230(FieldArgumentStore12* self)
{
    self->unk0c = D_15EDA0;
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = D_16E140;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_00398260);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_00398340);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_003984E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_003986D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_003989B0);

FieldFootstepDustParticle::~FieldFootstepDustParticle()
{
}

struct Battle398DE0Object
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
extern u8 D_16DCC8[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00398DE0(Battle398DE0Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_16DCE8;
    self->unk00 = (s32)D_16DCF8;
    self->unk00 = (s32)D_16DCD8;
    self->unk30 = 0;
    self->unk34 = 0;
    self->unk38 = 0;
    self->unk00 = (s32)D_16DCC8;
    return self;
}

#pragma push
#pragma inline_depth(7)
FieldGridCell90::~FieldGridCell90()
{
}
#pragma pop

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_00399010);

struct Battle399320Object
{
    u8 unk00[0xB30];
    FieldVec4A unkb30;
    u8 unkb40[0x20];
    float unkb60;
};

float func_004CF5E0(void* object0);

void func_00399320(Battle399320Object* self, void* object, void* object2)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    vu0_difference_and_distance_xyz(&vector2, &vector, object, object2);
    self->unkb60 = vector.x;
    func_004CF5E0(&vector2);
    self->unkb30 = vector2;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_003993A0);

void func_003993A0(void* object0);

void func_0039A1E0(void* self)
{
    u32 stack = ee_use_scratchpad_stack();
    func_003993A0(self);
    ee_restore_stack(stack);
}

class Battle39A220Object;

struct Battle39A220Object2
{
    u8 unk00[0xA80];
    Battle39A220Object* unka80;
};

class Battle39A220Object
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

    virtual s32 func_slotC0();
};

void func_0039A1E0(void* object0);

void func_003993A0(void* object0);

void func_0039A220(Battle39A220Object2* self)
{
    Battle39A220Object* target = self->unka80;

    if (target != 0 && target->func_slotC0() != 0)
    {
        if (D_1B6468->unk2c_bits.bit3 == 0)
        {
            D_1B6468->unk2c_bits.bit3 = 1;
            func_0039A1E0(self);
            D_1B6468->unk2c_bits.bit3 = 0;
            return;
        }

        func_003993A0(self);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_0039A2D0);

u32 func_0039A340(const u8* object)
{
    u32 flags = 0;

    if (object[0x38] != 0)
    {
        flags |= 1;
    }

    if (object[0x39] != 0)
    {
        flags |= 4;
    }

    return flags;
}

struct Battle39A370Object;
struct Battle39A370Object2;

struct Battle39A370Object4
{
    s32 unk00;
    Battle39A370Object* unk04;
    u8 unk08[0x8];
    Battle39A370Object2* unk10;
};

struct Battle39A370Object
{
    u8 unk00[0x10];
    float unk10;
    float unk14;
    u8 unk18[0x8];
    float unk20;
    float unk24;
    u8 unk28[0x8];
};

struct Battle39A370Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

struct Battle39A370Object3
{
    u8 unk00[0x30];
    float unk30;
    s32 unk34;
    s8 unk38;
    s8 unk39;
};

void func_0039A370(Battle39A370Object3* self, Battle39A370Object4* object)
{
    Battle39A370Object* target2 = object->unk04;
    Battle39A370Object2* target = object->unk10;

    if (target2 == 0)
    {
        if (target != 0)
        {
            goto block_3;
        }
    }
    else
    {
    block_3:
        s32 state = object->unk00;
        float value30 = self->unk30;
        s32 value34 = self->unk34;

        for (s32 i = 0; i < state; i += 3)
        {
            if (target2 != 0)
            {
                target2->unk10 *= value30;
                target2->unk14 *= value30;
                target2->unk20 *= value30;
                target2->unk24 *= value30;
                target2++;
            }

            if (target != 0)
            {
                target->unk00 = value34;
                target->unk04 = value34;
                target->unk08 = value34;
                target++;
            }
        }

        self->unk38 = 0;
        self->unk39 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_0039A420);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_0039A550);

struct Battle39ADB0Object;

struct Battle39ADB0Object2Bits59d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle39ADB0Object2
{
    u8 unk00[0x590];
    s32 unk590;
    u8 unk594[0x9];
    union
    {
        u8 unk59d;
        Battle39ADB0Object2Bits59d unk59d_bits;
    };
    u8 unk59e[0x29E];
    u8 unk83c[228];
    Battle39ADB0Object* unk920;
};

struct Battle39ADB0Object
{
    s32 unk00;
    u8 unk04[0xB];
    u8 unk0f;
    u8 unk10[0x9];
    s8 unk19;
    u8 unk1a[0x1E];
    s8 unk38;
    s8 unk39;
};

u8 func_0039A550(void* object0);

void func_004ABA60(void* object0);

extern u8 D_16BC50[];
extern u8 D_16E340[];

struct Battle39ADB0ObjectInit : Battle39ADB0Object
{
    Battle39ADB0ObjectInit()
    {
        func_004ABA60(this);
    }

    ~Battle39ADB0ObjectInit();
};

struct Battle39ADB0ObjectMade : Battle39ADB0ObjectInit
{
    Battle39ADB0ObjectMade()
    {
        unk00 = (s32)D_16BC50;
        unk00 = (s32)D_16E340;
        unk19 = 1;
        unk0f = 0x87;
        unk38 = 0;
        unk39 = 0;
    }
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
s32 func_0039ADB0(Battle39ADB0Object2* self)
{
    self->unk59d_bits.bit1 = 1;
    self->unk59d_bits.bit0 = 1;

    if (self->unk590 == 0)
    {
        self->unk590 = 4;
    }

    if (!(((LibModelBase*)self)->set_resource((LibResourceBuffer*)self->unk83c) & 0xFF))
    {
        return 0;
    }

    if (!(func_0039A550(self) & 0xFF))
    {
        return 0;
    }

    Battle39ADB0Object* target2 = new (0) Battle39ADB0ObjectMade;

    self->unk920 = target2;
    Battle39ADB0Object* target = self->unk920;

    if (target == 0)
    {
        return 0;
    }

    ((LibModelEntry*)target)->attach((class LibModel*)self, (LibUpdateList*)g_update_list);
    return 1;
}

class Battle39AEE0Object;

struct Battle39AEE0Object2
{
    s32 unk00;
    u8 unk04[0x63C];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
    u8 unk83c[228];
    Battle39AEE0Object* unk920;
};

class Battle39AEE0Object
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_16E370[];
extern u8 D_16E424[];
extern u8 D_16E468[];
extern u8 D_16E480[];
extern u8 D_16E534[];
extern u8 D_16E578[];

void func_00456010(void* object0, s32 value1);

void func_004A8450(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039AEE0(Battle39AEE0Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16E370;
        self->unk640 = (s32)D_16E424;
        self->unk838 = (s32)D_16E468;

        if (self != 0)
        {
            self->unk00 = (s32)D_16E480;
            self->unk640 = (s32)D_16E534;
            self->unk838 = (s32)D_16E578;
            Battle39AEE0Object* target = self->unk920;

            if (target != 0)
            {
                if (target != 0)
                {
                    target->func_slot08(1);
                }

                self->unk920 = 0;
                FlushCache(0);
            }

            func_00456010(self->unk83c, -1);
            func_004A8450(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle39AFD0Object
{
    s32 unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x5D2];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
    u8 unk83c[0x11C];
    s32 unk958;
    s32 unk95c;
    s8 unk960;
    s8 unk961;
    u8 unk962[0x1];
    s8 unk963;
};

void func_0039B340(void* object0);

extern u8 D_16E370[];

extern u8 D_16E424[];
extern u8 D_16E468[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039AFD0(Battle39AFD0Object* self)
{
    func_0039B340(self);
    self->unk00 = (s32)D_16E370;
    self->unk640 = (s32)D_16E424;
    self->unk838 = (s32)D_16E468;
    self->unk6c = 0x5009;
    self->unk958 = 0;
    self->unk95c = 0;
    self->unk960 = 0x10;
    self->unk961 = 6;
    self->unk963 = 0;
    return self;
}

struct Battle39B040Object2
{
    u8 unk00[0x924];
    s32 unk924;
    u8 unk928[0x14];
    s32 unk93c;
    s32 unk940;
    u8 unk944[0x2];
    u8 unk946;
};

struct Battle39B040Object4
{
    u8 unk00[0x4];
    s32 unk04;
};

struct Battle39B040Object
{
    s32 unk00;
    s32 unk04;
    u8 unk08[0x4];
    u8 unk0c;
};

struct Battle39B040Object3
{
    u8 unk00[0x8];
};

void func_001F2520(void* object0, void* object1);

s32 func_001F24C0(void* object0, s32 value1);

void func_0039B040(Battle39B040Object2* self, s16 value, s32 value2)
{
    Battle39B040Object3 data;
    Battle39B040Object4 data2;
    self->unk924 = *(s32*)&((BattleData_18_e4_0*)*(s32*)&(D_1B6468->unk18->unke4)->unk00)->unk220;
    func_001F2520(&data, D_1B6468->unk68->unk84);
    ((LibChunkData*)&data2)->func_00456D60((LibResourceChunkHeader*)func_001F24C0(&data, 3));
    Battle39B040Object* target = (Battle39B040Object*)(data2.unk04 + value * 0x10);
    self->unk93c = target->unk00;
    self->unk940 = target->unk04;

    if ((s16)value2 >= 0)
    {
        self->unk946 = value2;
        return;
    }

    self->unk946 = target->unk0c;
}

struct Battle39B100Object
{
    u8 unk00[0x924];
    s32 unk924;
    u8 unk928[0x14];
    s32 unk93c;
    s32 unk940;
    u8 unk944[0x2];
    s8 unk946;
};

void func_0039B100(Battle39B100Object* self, s32 value, s32 value2, s32 value3, s8 value4)
{
    self->unk924 = value;
    self->unk93c = value2;
    self->unk940 = value3;
    self->unk946 = value4;
}

struct Battle39B120ObjectBits59d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle39B120Object
{
    u8 unk00[0x590];
    s32 unk590;
    u8 unk594[0x9];
    union
    {
        u8 unk59d;
        Battle39B120ObjectBits59d unk59d_bits;
    };
    u8 unk59e[0x29E];
    u8 unk83c[1];
};

void func_0039B120(Battle39B120Object* self)
{
    self->unk59d_bits.bit1 = 1;
    self->unk59d_bits.bit0 = 1;

    if (self->unk590 == 0)
    {
        self->unk590 = 4;
    }

    ((LibModelBase*)self)->set_resource((LibResourceBuffer*)self->unk83c);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_0039B180);

class Battle39B280Object;

struct Battle39B280Object2
{
    s32 unk00;
    u8 unk04[0x63C];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
    u8 unk83c[228];
    Battle39B280Object* unk920;
};

class Battle39B280Object
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_16E480[];
extern u8 D_16E534[];
extern u8 D_16E578[];

void func_00456010(void* object0, s32 value1);

void func_004A8450(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039B280(Battle39B280Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16E480;
        self->unk640 = (s32)D_16E534;
        self->unk838 = (s32)D_16E578;
        Battle39B280Object* target = self->unk920;

        if (target != 0)
        {
            if (target != 0)
            {
                target->func_slot08(1);
            }

            self->unk920 = 0;
            FlushCache(0);
        }

        func_00456010(self->unk83c, -1);
        func_004A8450(self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle39B340Object
{
    s32 unk00;
    u8 unk04[0x63C];
    s32 unk640;
    u8 unk644[0x1DC];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    s32 unk82c;
    float unk830;
    s8 unk834;
    s8 unk835;
    u8 unk836[0x2];
    s32 unk838;
    u8 unk83c[212];
    FieldVec4A unk910;
    s32 unk920;
    s32 unk924;
    s32 unk928;
    float unk92c;
    s32 unk930;
    s32 unk934;
    s32 unk938;
    u8 unk93c[0x8];
    s8 unk944;
    s8 unk945;
    u8 unk946[0x1];
    s8 unk947;
    s8 unk948;
    s8 unk949;
    s8 unk94a;
};

s32 func_004A85B0(void* object0);

extern u8 D_16F670[];
extern u8 D_16E480[];
extern u8 D_16E534[];
extern u8 D_16E578[];

s32 func_004560A0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039B340(Battle39B340Object* self)
{
    func_004A85B0(self);
    self->unk838 = (s32)D_16F670;
    self->unk820 = -1;
    self->unk824 = -1;
    self->unk828 = 0;
    self->unk82c = 0;
    self->unk830 = -1.0f;
    self->unk834 = 0;
    self->unk835 = 0;
    self->unk00 = (s32)D_16E480;
    self->unk640 = (s32)D_16E534;
    self->unk838 = (s32)D_16E578;
    func_004560A0(self->unk83c);
    clear_vector((LibVector4*)&self->unk910);
    self->unk910.w = 1.0f;
    self->unk910.y = -1.0f;
    self->unk920 = 0;
    self->unk924 = 0;
    self->unk928 = 0;
    self->unk92c = 500.0f;
    self->unk930 = 0;
    self->unk934 = 0;
    self->unk938 = 2;
    self->unk944 = 0;
    self->unk945 = 0;
    self->unk947 = 0;
    self->unk948 = 0;
    self->unk949 = 0;
    self->unk94a = 1;
    return self;
}

struct Battle39B420Object
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    FieldVec4A unk30;
    FieldVec4A unk40;
    FieldVec4A unk50;
    FieldVec4A unk60;
    FieldVec4A unk70;
    s32 unk80;
    s32 unk84;
    s32 unk88;
    float unk8c;
    s32 unk90;
    s32 unk94;
    s32 unk98;
    s32 unk9c;
    s32 unka0;
    s32 unka4;
    s32 unka8;
    s32 unkac;
    s32 unkb0;
    s32 unkb4;
    s32 unkb8;
    float unkbc;
    float unkc0;
    s32 unkc4;
    s32 unkc8;
    float unkcc;
    s32 unkd0;
    s32 unkd4;
    float unkd8;
    s32 unkdc;
    s32 unke0;
    s32 unke4;
    u8 unke8[0x38];
    s8 unk120;
    s8 unk121;
    s8 unk122;
    s8 unk123;
    s8 unk124;
    s8 unk125;
    s8 unk126;
    s8 unk127;
};

void func_0039B420(s32 value, Battle39B420Object* object)
{
    clear_vector((LibVector4*)&object->unk00);
    object->unk88 = 0;
    object->unk8c = 1.0f;
    object->unk90 = 0;
    object->unk94 = 0;
    object->unk98 = 2;
    object->unk9c = 0;
    object->unk80 = 0;
    object->unka0 = 0;
    object->unk84 = 7;
    clear_vector((LibVector4*)&object->unk10);
    object->unka4 = 0;
    object->unka8 = 0;
    object->unkac = 0;
    object->unkb0 = 0;
    clear_vector((LibVector4*)&object->unk30);
    clear_vector((LibVector4*)&object->unk40);
    object->unkb4 = 0;
    object->unkb8 = 0;
    clear_vector((LibVector4*)&object->unk50);
    clear_vector((LibVector4*)&object->unk60);
    clear_vector((LibVector4*)&object->unk70);
    object->unk20 = 128.0f;
    object->unk24 = 128.0f;
    object->unk28 = 128.0f;
    object->unk2c = 128.0f;
    object->unkbc = 1.0f;
    object->unkc0 = 1.0f;
    object->unkc4 = 0;
    object->unkc8 = 0;
    object->unkd8 = -1.0f;
    object->unkd0 = 0;
    object->unkd4 = 0;
    object->unkcc = 1.0f;
    object->unkdc = 100;
    object->unke0 = 1;
    object->unke4 = 0;
    object->unk120 = 0;
    object->unk121 = 0;
    object->unk122 = 1;
    object->unk123 = 0;
    object->unk124 = 0;
    object->unk125 = 0;
    object->unk126 = 0;
    object->unk127 = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_0039B500);

struct Battle39BC80Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16D790[];
extern u8 D_16D854[];
extern u8 D_16D870[];
extern u8 D_16D934[];

void func_003D44C0(void* object0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039BC80(Battle39BC80Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16D790;
        self->unk40 = (s32)D_16D854;

        if (self != 0)
        {
            self->unk00 = (s32)D_16D870;
            self->unk40 = (s32)D_16D934;
            func_003D44C0(self, 0);
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

struct Battle39BD10Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16D870[];
extern u8 D_16D934[];

void func_003D44C0(void* object0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039BD10(Battle39BD10Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16D870;
        self->unk40 = (s32)D_16D934;
        func_003D44C0(self, 0);

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

struct Battle39BD80Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16DA30[];
extern u8 D_16DAF4[];
extern u8 D_16DB10[];
extern u8 D_16DBD4[];
extern u8 D_16DBF0[];
extern u8 D_16DCB4[];

void func_003D5280(void* object0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039BD80(Battle39BD80Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16DA30;
        self->unk40 = (s32)D_16DAF4;

        if (self != 0)
        {
            self->unk00 = (s32)D_16DB10;
            self->unk40 = (s32)D_16DBD4;

            if (self != 0)
            {
                self->unk00 = (s32)D_16DBF0;
                self->unk40 = (s32)D_16DCB4;
                func_003D5280(self, 0);
            }
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

struct Battle39BE30Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16DB10[];
extern u8 D_16DBD4[];
extern u8 D_16DBF0[];
extern u8 D_16DCB4[];

void func_003D5280(void* object0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039BE30(Battle39BE30Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16DB10;
        self->unk40 = (s32)D_16DBD4;

        if (self != 0)
        {
            self->unk00 = (s32)D_16DBF0;
            self->unk40 = (s32)D_16DCB4;
            func_003D5280(self, 0);
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

struct Battle39BEC0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16DBF0[];
extern u8 D_16DCB4[];

void func_003D5280(void* object0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039BEC0(Battle39BEC0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16DBF0;
        self->unk40 = (s32)D_16DCB4;
        func_003D5280(self, 0);

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

struct Battle39BF30Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16D6B0[];
extern u8 D_16D774[];
extern u8 D_16D790[];
extern u8 D_16D854[];
extern u8 D_16D870[];
extern u8 D_16D934[];

void func_003D44C0(void* object0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039BF30(Battle39BF30Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16D6B0;
        self->unk40 = (s32)D_16D774;

        if (self != 0)
        {
            self->unk00 = (s32)D_16D790;
            self->unk40 = (s32)D_16D854;

            if (self != 0)
            {
                self->unk00 = (s32)D_16D870;
                self->unk40 = (s32)D_16D934;
                func_003D44C0(self, 0);
            }
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

struct Battle39BFE0Object
{
    u8 unk00[0xBA0];
    float unkba0;
    float unkba4;
    float unkba8;
};

void func_0039BFE0(Battle39BFE0Object* self, float amount, float amount2, float amount3)
{
    self->unkba0 = amount;
    self->unkba4 = amount2;
    self->unkba8 = amount3;
}

s32 func_0039BFF0(WordNonzeroOwnertext_003906F0* self)
{
    return self->unk14 != 0;
}

struct Battle39C000Object
{
    s32 unk00;
    u8 unk04[0x59C];
    s32 unk5a0;
    u8 unk5a4[0x4];
    s32 unk5a8;
    s32 unk5ac;
    u8 unk5b0[0x558];
    s32 unkb08;
};

extern u8 D_16E5C0[];
extern u8 D_16E660[];
extern u8 D_16E670[];
extern u8 D_16E688[];
extern u8 D_16E6A8[];
extern u8 D_16DD20[];
extern u8 D_16DDC0[];
extern u8 D_16DDD0[];
extern u8 D_16DDE8[];
extern u8 D_16DE08[];

void func_0046B4A0(void* object0, s16 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039C000(Battle39C000Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16E5C0;
        self->unk5a0 = (s32)D_16E660;
        self->unk5a8 = (s32)D_16E670;
        self->unk5ac = (s32)D_16E688;
        self->unkb08 = (s32)D_16E6A8;

        if (self != 0)
        {
            self->unk00 = (s32)D_16DD20;
            self->unk5a0 = (s32)D_16DDC0;
            self->unk5a8 = (s32)D_16DDD0;
            self->unk5ac = (s32)D_16DDE8;
            self->unkb08 = (s32)D_16DE08;
            func_0046B4A0(self, 0);
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

void* func_0039C0D0(void* value)
{
    return value;
}

class Battle39C0E0Object2;

struct Battle39C0E0Object3
{
    s32 unk00;
    Battle39C0E0Object2* unk04;
    u8 unk08;
    u8 unk09[0x3];
    s32 unk0c;
};

struct Battle39C0E0ObjectBase
{
    u8 unk00[0x18];
};

class Battle39C0E0Object : public Battle39C0E0ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle39C0E0Object2
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_16E590[];
extern u8 D_15EDA0[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039C0E0(Battle39C0E0Object3* self, s16 value)
{
    if (self != 0)
    {
        self->unk0c = (s32)D_16E590;
        void* state = (void*)self->unk00;

        if (state != 0)
        {
            lib_image_model_release((LibImageModel*)state);
            ((Battle39C0E0Object*)(self->unk00 + 0xAF0))->func_slot0C();
        }

        if (self->unk08 != 0)
        {
            Battle39C0E0Object2* target = self->unk04;

            if (target != 0)
            {
                target->func_slot08(1);
            }

            self->unk04 = 0;
        }
        else
        {
            Battle39C0E0Object2* target2 = self->unk04;

            if (target2 != 0)
            {
                target2->func_slot08(1);
            }

            self->unk04 = 0;
        }

        FlushCache(0);

        if (self != 0)
        {
            self->unk0c = (s32)D_15EDA0;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle39C1D0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16D950[];
extern u8 D_16DA14[];
extern u8 D_16DA30[];
extern u8 D_16DAF4[];
extern u8 D_16DB10[];
extern u8 D_16DBD4[];
extern u8 D_16DBF0[];
extern u8 D_16DCB4[];

void func_003D5280(void* object0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039C1D0(Battle39C1D0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16D950;
        self->unk40 = (s32)D_16DA14;

        if (self != 0)
        {
            self->unk00 = (s32)D_16DA30;
            self->unk40 = (s32)D_16DAF4;

            if (self != 0)
            {
                self->unk00 = (s32)D_16DB10;
                self->unk40 = (s32)D_16DBD4;

                if (self != 0)
                {
                    self->unk00 = (s32)D_16DBF0;
                    self->unk40 = (s32)D_16DCB4;
                    func_003D5280(self, 0);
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

void* func_0039C290(FieldArgumentStore12* self)
{
    self->unk0c = D_15EDA0;
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = D_16E590;
    return self;
}

struct Battle39C2C0Object2
{
    s32 unk00;
    u8 unk04[0xC4];
    s32 unkc8;
};

struct Battle39C2C0Object
{
    u8 unk00[0x78];
    s32 unk78;
    s8 unk7c;
};

extern u8 D_16E5B0[];
extern u8 D_16DCD8[];
extern u8 D_16DCF8[];
extern u8 D_16DCE8[];
extern u8 D_15BE40[];

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039C2C0(Battle39C2C0Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16E5B0;
        s32 valuec8 = self->unkc8;

        if (valuec8 >= 0)
        {
            BattleData_18_c0* target = D_1B6468->unk18->unkc0;

            if (target != 0)
            {
                Battle39C2C0Object* target2 = (Battle39C2C0Object*)(((BattleData_18_c0_4*)*(s32*)&target->unk04)->unk14 + (valuec8 << 7));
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

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_0039C3A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_0039C420);

void func_0039C420(void* object0);

void func_0039CEA0(void* self)
{
    u32 stack = ee_use_scratchpad_stack();
    func_0039C420(self);
    ee_restore_stack(stack);
}

class Battle39CEE0Object;

struct Battle39CEE0Object2
{
    u8 unk00[0xA80];
    Battle39CEE0Object* unka80;
};

class Battle39CEE0Object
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

    virtual s32 func_slotC0();
};

void func_0039CEA0(void* object0);

void func_0039C420(void* object0);

void func_0039CEE0(Battle39CEE0Object2* self)
{
    Battle39CEE0Object* target = self->unka80;

    if (target != 0 && target->func_slotC0() != 0)
    {
        if (D_1B6468->unk2c_bits.bit3 == 0)
        {
            D_1B6468->unk2c_bits.bit3 = 1;
            func_0039CEA0(self);
            D_1B6468->unk2c_bits.bit3 = 0;
            return;
        }

        func_0039C420(self);
    }
}

struct Battle39CF90Object
{
    u8 unk00[0x6C];
    s16 unk6c;
    u8 unk6e[0xA36];
    float unkaa4;
    u8 unkaa8[0x14];
    s32 unkabc;
    u8 unkac0[0x1F];
    s8 unkadf;
    s8 unkae0;
    u8 unkae1[0x2B];
    s32 unkb0c;
    u32 unkb10;
    u8 unkb14[0x10];
    s32 unkb24;
    s32 unkb28;
};

void func_0039CF90(Battle39CF90Object* self)
{
    self->unk6c = 0x5102;
    ((LibImageModel*)self)->set_primitive(self->unkb24, 0, self->unkb28, 0.5f);
    self->unkadf = 0;
    self->unkabc = 0;
    self->unkae0 = 1;
    self->unkaa4 = 50.0f;
    void* valueb0c = (void*)self->unkb0c;

    if (valueb0c != 0)
    {
        ((LibImageModel*)self)->set_image((LibResourceChunkHeader*)valueb0c, (s32)self->unkb10);
    }
}

struct Battle39D000Object;

struct Battle39D000Object2
{
    u8 unk00[0x220];
    Battle39D000Object* unk220;
    s32 unk224;
    u8 unk228[0x48];
    u8 unk270;
};

struct Battle39D000Object
{
    s32 unk00;
    s32 unk04;
    Battle39D000Object* unk08;
    u8 unk0c[0x4];
    FieldVec4A unk10;
    s8 unk20;
    u8 unk21;
};

struct Battle39D000Object3
{
    FieldVec4A unk00;
};

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_16D678[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_0039D000(Battle39D000Object2* self, Battle39D000Object3* object, s8 value)
{
    if (self->unk224 != 0)
    {
        Battle39D000Object* target = (Battle39D000Object*)operator new(0x30, 0);

        if (target != 0)
        {
            target->unk00 = (s32)D_15BE40;
            target->unk00 = (s32)D_15BE50;
            target->unk04 = 0;
            target->unk08 = 0;
            target->unk00 = (s32)D_16D678;
        }

        if (target != 0)
        {
            target->unk10 = object->unk00;
            target->unk20 = value;
            target->unk21 = self->unk270;
            target->unk08 = self->unk220;
            self->unk220 = target;
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_0039D0B0);

/** Fixed-capacity list of pointers, with vtable D_175380 in main data; its data comes before the vptr. */
class LibPointerList
{
public:
    s16 capacity;
    s16 count;
    void** items;

    /**
     * @brief Allocate room for a number of pointers.
     * @param size Capacity to allocate.
     */
    LibPointerList(s32 size);

    /** @brief Free the pointer array. */
    virtual ~LibPointerList()
    {
        delete[] items;
    }

    /**
     * @brief Append an item; a full list ignores it.
     * @param item Item to append.
     */
    virtual void append(void* item);

    /**
     * @brief Replace the pointer array with an empty one of a new capacity.
     * @param size Capacity to allocate; stays zero when allocation fails.
     */
    void reserve(s32 size)
    {
        delete[] items;
        items = new (0) void*[size];

        if (items)
        {
            capacity = size;
        }

        count = 0;
    }
};

/** Node of a scene's object list, with vtable D_175390 in main data. */
class LibClass175390 : public LibListSentinel
{
public:
    LibClass175390(void* owner, LibPointerList* items, s32 kind) : owner(owner), items(items), kind(kind)
    {
    }

    /** @brief Destroy the node. */
    virtual ~LibClass175390();

    void* owner;
    LibPointerList* items;
    s32 kind;
};

#pragma push
#pragma optimization_level 4
/** @brief Destroy the node. */
LibClass175390::~LibClass175390()
{
}
#pragma pop

struct Battle39D660Object3;
class Battle39D660Object;

struct Battle39D660Object2
{
    s32 unk00;
    u8 unk04[0xE4];
    s32 unke8;
    u8 unkec[0x154];
    Battle39D660Object3* unk240;
    u8 unk244[0x1C];
    s32 unk260;
};

struct Battle39D660Object3
{
    Battle39D660Object* unk00[1];
};

class Battle39D660Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_16E6C0[];
extern u8 D_16E6E0[];

void operator delete[](void* object);

void func_0039DD40(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039D660(Battle39D660Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16E6C0;
        self->unke8 = (s32)D_16E6E0;

        if (self->unk240 != 0)
        {
            s32 value260 = self->unk260;

            for (s32 i = 0; i < value260; i++)
            {
                Battle39D660Object* target = self->unk240->unk00[i];

                if (target != 0)
                {
                    target->func_slot10();
                    self->unk240->unk00[i] = 0;
                }
            }

            operator delete[](self->unk240);
            self->unk240 = 0;
            FlushCache(0);
        }

        func_0039DD40(self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle39D770Object;

struct Battle39D770Object2
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x134];
    s32 unk220;
    s32 unk224;
    s32 unk228;
    s32 unk22c;
    s32 unk230;
    u8 unk234[0xC];
    Battle39D770Object* unk240;
    u8 unk244[0x1C];
    s32 unk260;
    u8 unk264[0xC];
    s8 unk270;
};

struct Battle39D770Object
{
    s32 unk00[1];
};

void func_00271160(void* object0);

void func_003B60D0(void* object0);

extern u8 D_16F5E0[];
extern u8 D_16F600[];
extern u8 D_16E720[];
extern u8 D_16E740[];
extern u8 D_16E6C0[];
extern u8 D_16E6E0[];

void* operator new[](u32 size, s32 value);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039D770(Battle39D770Object2* self, s32 value)
{
    func_00271160(self);
    func_003B60D0(self->unkd0);
    self->unk00 = (s32)D_16F5E0;
    self->unke8 = (s32)D_16F600;
    self->unk00 = (s32)D_16E720;
    self->unke8 = (s32)D_16E740;
    self->unk224 = 0;
    self->unk220 = 0;
    self->unk228 = 0;
    self->unk22c = 0;
    self->unk230 = 0;
    self->unk00 = (s32)D_16E6C0;
    self->unke8 = (s32)D_16E6E0;
    self->unk260 = value;
    self->unk270 = 1;
    self->unk240 = (Battle39D770Object*)operator new[](value * 4, 0);

    if (self->unk240 != 0)
    {
        s32 state = 0;

        while (state < value)
        {
            self->unk240->unk00[state] = 0;
            state++;
        }
    }

    return self;
}

struct Battle39D8F0Object;

struct Battle39D8F0Object2
{
    u8 unk00[0x220];
    Battle39D8F0Object* unk220;
    s32 unk224;
};

struct Battle39D8F0Object
{
    s32 unk00;
    s32 unk04;
    Battle39D8F0Object* unk08;
    u8 unk0c[0x4];
    FieldVec4A unk10;
    s8 unk20;
};

struct Battle39D8F0Object3
{
    FieldVec4A unk00;
};

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_16D678[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_0039D8F0(Battle39D8F0Object2* self, Battle39D8F0Object3* object, s8 value)
{
    if (self->unk224 != 0)
    {
        Battle39D8F0Object* target = (Battle39D8F0Object*)operator new(0x30, 0);

        if (target != 0)
        {
            target->unk00 = (s32)D_15BE40;
            target->unk00 = (s32)D_15BE50;
            target->unk04 = 0;
            target->unk08 = 0;
            target->unk00 = (s32)D_16D678;
        }

        if (target != 0)
        {
            target->unk10 = object->unk00;
            target->unk20 = value;
            target->unk08 = self->unk220;
            self->unk220 = target;
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_0039D990);

struct Battle39DC60Object
{
    s32 unk00;
};

extern u8 D_16D668[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039DC60(Battle39DC60Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16D668;

        if (self != 0)
        {
            self->unk00 = (s32)D_15BE50;

            if (self != 0)
            {
                self->unk00 = (s32)D_15BE40;
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle39DCD0Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x1B4];
    s32 unk224;
};

u8 func_003B3C00(void* object0, void* object1, s32 value2, s32 value3);

extern u8 D_3E4B60[];

s32 func_0039DCD0(Battle39DCD0Object* self, void* object, s32 value, s32 value2)
{
    if (!(func_003B3C00(self, object, value, value2) & 0xFF))
    {
        return 0;
    }

    FieldVec4A vector;
    clear_vector((LibVector4*)&vector);
    vector.w = 1.0f;
    self->unk60 = vector;
    self->unk224 = (s32)((LibScene*)self->unk50)->func_00473040((char*)D_3E4B60);
    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_0039DD40);

struct Battle39DE90Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x134];
    s32 unk220;
    s32 unk224;
    s32 unk228;
    s32 unk22c;
    s32 unk230;
};

void func_00271160(void* object0);

void func_003B60D0(void* object0);

extern u8 D_16F5E0[];

extern u8 D_16F600[];
extern u8 D_16E720[];
extern u8 D_16E740[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039DE90(Battle39DE90Object* self)
{
    func_00271160(self);
    func_003B60D0(self->unkd0);
    self->unk00 = (s32)D_16F5E0;
    self->unke8 = (s32)D_16F600;
    self->unk00 = (s32)D_16E720;
    self->unke8 = (s32)D_16E740;
    self->unk224 = 0;
    self->unk220 = 0;
    self->unk228 = 0;
    self->unk22c = 0;
    self->unk230 = 0;
    return self;
}

struct Battle39DF10Object
{
    u8 unk00[0x6A];
    u16 unk6a;
    u8 unk6c[0x7C8];
    u8 unk834;
    u8 unk835[0x12B];
    float unk960;
    float unk964;
    u8 unk968[0x4];
    float unk96c;
    u8 unk970[0x1];
    u8 unk971;
    u8 unk972[0x1];
    s8 unk973;
    u8 unk974;
};

void func_0039B180(void* object0);

void func_0039E3B0(void* object0);

void func_0039DF10(Battle39DF10Object* self)
{
    if (!(self->unk6a & 1))
    {
        u8 value834 = self->unk834;

        if (has_missing_bits(D_1B6468->unk68->unk02, value834) == 0)
        {
            func_0039B180(self);
            func_0039E3B0(self);

            if (self->unk974 != 0)
            {
                self->unk96c += g_frame_ticks * self->unk964;
                float value96c = self->unk96c;
                s32 value971 = self->unk971;
                s32 state = (u32)value96c;

                if ((state & 0xFF) < (value971 & 0xFF))
                {
                    self->unk973 = 0;
                }
                else
                {
                    float scale = (float)(u32)value971;
                    self->unk96c -= scale;
                    self->unk973 = 1;
                }
            }

            if (self->unk960 == 0.0f)
            {
                self->unk6a |= 1;
            }
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_0039E060);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_0039E3B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_0039EAE0);

class Battle39ED90Object;

struct Battle39ED90Object2
{
    s32 unk00;
    u8 unk04[0x63C];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
    u8 unk83c[228];
    Battle39ED90Object* unk920;
    u8 unk924[0x2C];
    s32 unk950;
    void* unk954;
    void* unk958;
};

class Battle39ED90Object
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_16E780[];
extern u8 D_16E834[];
extern u8 D_16E878[];

void operator delete[](void* object);

extern u8 D_16E480[];
extern u8 D_16E534[];
extern u8 D_16E578[];

void func_00456010(void* object0, s32 value1);

void func_004A8450(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039ED90(Battle39ED90Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16E780;
        self->unk640 = (s32)D_16E834;
        self->unk838 = (s32)D_16E878;
        s32 value950 = self->unk950;

        if (value950 != 0)
        {
            operator delete[]((void*)(value950 - 0x10));
        }

        self->unk950 = 0;
        operator delete[](self->unk954);
        self->unk954 = 0;
        operator delete[](self->unk958);
        self->unk958 = 0;
        FlushCache(0);

        if (self != 0)
        {
            self->unk00 = (s32)D_16E480;
            self->unk640 = (s32)D_16E534;
            self->unk838 = (s32)D_16E578;
            Battle39ED90Object* target = self->unk920;

            if (target != 0)
            {
                if (target != 0)
                {
                    target->func_slot08(1);
                }

                self->unk920 = 0;
                FlushCache(0);
            }

            func_00456010(self->unk83c, -1);
            func_004A8450(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle39EEB0Object
{
    s32 unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x5D2];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
    u8 unk83c[0x114];
    s32 unk950;
    s32 unk954;
    s32 unk958;
    float unk95c;
    s32 unk960;
    s32 unk964;
    s32 unk968;
    float unk96c;
    s8 unk970;
    s8 unk971;
    s8 unk972;
    u8 unk973[0x1];
    s8 unk974;
};

void func_0039B340(void* object0);

extern u8 D_16E780[];

extern u8 D_16E834[];
extern u8 D_16E878[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039EEB0(Battle39EEB0Object* self)
{
    func_0039B340(self);
    self->unk00 = (s32)D_16E780;
    self->unk640 = (s32)D_16E834;
    self->unk838 = (s32)D_16E878;
    self->unk6c = 0x5008;
    self->unk950 = 0;
    self->unk954 = 0;
    self->unk958 = 0;
    self->unk95c = 5.0f;
    self->unk960 = 0;
    self->unk964 = 0x3ECCCCCD;
    self->unk968 = 0;
    self->unk970 = 30;
    self->unk971 = 0xF;
    self->unk972 = 1;
    self->unk974 = 1;
    self->unk96c = 15.0f;
    return self;
}

struct Battle39EF50Object;

struct Battle39EF50Object2
{
    u8 unk00[0x40];
    Battle39EF50Object* unk40;
    u8 unk44[0x10];
    s32 unk54;
};

struct Battle39EF50Object
{
    u8 unk00[0x968];
    s32 unk968;
};

void func_0039EF50(Battle39EF50Object2* self, s32 value)
{
    if (self->unk54 != value)
    {
        self->unk54 = value;
        Battle39EF50Object* target = self->unk40;

        if (target != 0)
        {
            target->unk968 = value;
        }
    }
}

struct Battle39EF80Object;

struct Battle39EF80Object2
{
    u8 unk00[0x40];
    Battle39EF80Object* unk40;
    u8 unk44[0xC];
    float unk50;
    u8 unk54[0x8];
    float unk5c;
};

struct Battle39EF80Object
{
    u8 unk00[0x964];
    float unk964;
};

void func_0039EF80(Battle39EF80Object2* self, float amount)
{
    float scale = amount;

    if (self->unk50 != scale)
    {
        if (scale == 0.0f)
        {
            scale = 0.01f;
        }

        self->unk50 = scale;
        self->unk5c = 12.0f / scale;
        Battle39EF80Object* target = self->unk40;

        if (target != 0)
        {
            target->unk964 = scale;
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_0039EFE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_0039F140);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_0039F2E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_0039F5E0);

struct Battle39F8A0Object2;

struct Battle39F8A0Object
{
    s32 unk00;
    u8 unk04[0x18];
    Battle39F8A0Object2* unk1c;
    s32 unk20;
};

struct Battle39F8A0Object2
{
    s32 unk00[1];
};

extern u8 D_16E890[];
extern u8 D_15ED70[];

void operator delete[](void* object);

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039F8A0(Battle39F8A0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16E890;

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

struct Battle39F9F0Object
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
    u8 unk24[0x1];
    s8 unk25;
    u8 unk26[0xA];
    FieldVec4A unk30;
    s32 unk40;
    s32 unk44;
    float unk48;
    float unk4c;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    float unk5c;
    s8 unk60;
    s8 unk61;
    s8 unk62;
    s8 unk63;
    s8 unk64;
};

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_15BE60[];
extern u8 D_15ED70[];
extern u8 D_16E890[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0039F9F0(Battle39F9F0Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15ED70;
    self->unk14 = -1;
    self->unk18 = -1;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk25 = 0;
    self->unk00 = (s32)D_16E890;
    clear_vector((LibVector4*)&self->unk30);
    self->unk30.w = 1.0f;
    self->unk40 = 0;
    self->unk44 = 0;
    self->unk48 = 12.0f;
    self->unk4c = 500.0f;
    self->unk50 = 0x3ECCCCCD;
    self->unk54 = 0x804060FF;
    self->unk58 = 0;
    self->unk5c = 30.0f;
    self->unk60 = 0x18;
    self->unk61 = 10;
    self->unk62 = 0;
    self->unk63 = 1;
    self->unk64 = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_0039FAD0);

struct Battle39FE30Object2
{
    u8 unk00[0xA40];
    s32 unka40;
};

struct Battle39FE30Object
{
    FieldVec4A unk00;
    s32 unk10;
    s8 unk14;
    s8 unk15;
};

void* func_0039FE30(Battle39FE30Object2* self, s32 value)
{
    Battle39FE30Object* target = (Battle39FE30Object*)(self->unka40 + (value << 5));

    if (target != 0)
    {
        clear_vector((LibVector4*)&target->unk00);
        target->unk00.w = 1.0f;
        target->unk10 = 0;
        target->unk14 = 0;
        target->unk15 = 1;
        return target;
    }

    return 0;
}

struct Battle39FE80Object2
{
    u8 unk00[0xA3C];
    s32 unka3c;
};

struct Battle39FE80Object
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s32 unk40;
    s32 unk44;
    u8 unk48[0x8];
    FieldVec4A unk50;
    FieldVec4A unk60;
    FieldVec4A unk70;
    s32 unk80;
    s32 unk84;
    s32 unk88;
    s32 unk8c;
    s32 unk90;
    s32 unk94;
};

void* func_0039FE80(Battle39FE80Object2* self, s32 value)
{
    Battle39FE80Object* target = (Battle39FE80Object*)(self->unka3c + value * 160);

    if (target != 0)
    {
        clear_vector((LibVector4*)&target->unk00);
        clear_vector((LibVector4*)&target->unk10);
        clear_vector((LibVector4*)&target->unk20);
        target->unk30 = 0;
        target->unk34 = 0;
        target->unk38 = 0;
        target->unk3c = 0;
        target->unk40 = 0;
        target->unk44 = 0;
        clear_vector((LibVector4*)&target->unk50);
        clear_vector((LibVector4*)&target->unk60);
        clear_vector((LibVector4*)&target->unk70);
        target->unk80 = 0;
        target->unk84 = 0;
        target->unk88 = 0;
        target->unk8c = 0;
        target->unk90 = 0;
        target->unk94 = 0;
        return target;
    }

    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_0039FF00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_0039FF50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_003A0000);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_003A0330);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003906F0", func_003A05E0);
