#include "include_asm.h"
#include "types.h"

void func_003776F0(void* first, void* second, void* third, void* fourth, u32 flags);

void func_0035D2B0(void* object, s32 value);

void func_00338840(void* object, s32 value);

void func_00335240(void* object, s32 value);

void func_0032E520(void* object, s32 value);
#include "overlays/3454-00/text_00370690.h"
#include "overlays/1067-00/curve_tracks.h"
#include "overlays/3454-00/battle_objects.h"
#include "overlays/3454-00/battle_data.h"
#include "main/resident_data.h"
#include "main/main.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/object.h"
#include "main/sound.h"
#include "overlays/lib/vector.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/lib/system_settings.h"
#include "overlays/lib/grid_emitter.h"

void func_0027E740(void* object);

void func_0027EAF0(void* object);

s32 func_0027E420(void);

void func_00318860(void* object);

void func_003527E0(void* object);

void func_003B41F0(void* object);

struct Battle370690Object4
{
    u8 unk00[0x558];
    u8 unk558;
};

struct Battle370690Object3
{
    u8 unk00[0x290];
    u8 unk290[269];
    s8 unk39d;
    u8 unk39e[0x15E];
    s8 unk4fc;
    u8 unk4fd[0x13];
    s32 unk510;
    u8 unk514[0x18];
    float unk52c;
};

struct Battle370690Object
{
    float unk00;
    u8 unk04[0x2FE0];
};

struct Battle370690Object2
{
    float unk00;
};

float func_003B41F0(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

void func_00370690(Battle370690Object3* self, s32 value, s32 value2, Battle370690Object4* object, s32 value3)
{
    s32 state = object->unk558 * 4;
    Battle370690Object* target2 = (Battle370690Object*)(state + self->unk510);
    target2++;

    if (target2->unk00 <= 0.0f)
    {
        func_003B41F0(self->unk290, value, value2, (s32)object, value3);
        self->unk4fc = 1;
        self->unk39d = 0;
        Battle370690Object2* target = (Battle370690Object2*)(state + self->unk510 + 0x2FE4);
        target->unk00 = self->unk52c;
    }
}

/** @brief Destroy the object. */
BattleClass163420::~BattleClass163420()
{
}

class Battle370780Object;

struct Battle370780Object2
{
    s32 unk00;
    u8 unk04[0x2FA4];
    Battle370780Object* unk2fa8[1];
};

class Battle370780Object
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
};

extern u8 D_163570[];
extern u8 D_15F780[];

void func_002A8300(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00370780(Battle370780Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_163570;

        for (s32 i = 0; i < 2; i++)
        {
            Battle370780Object* target = self->unk2fa8[i];

            if (target != 0)
            {
                target->func_slot58();
                self->unk2fa8[i] = 0;
            }
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15F780;
            func_002A8300(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** @brief Destroy the object. */
BattleClass1636F0::~BattleClass1636F0()
{
}

/** @brief Destroy the object. */
BattleClass163840::~BattleClass163840()
{
}

void func_00370920(void* object)
{
    func_00318860(object);
}

void func_00370940(void* object)
{
    func_00318860(object);
}

/** @brief Destroy the object. */
BattleClass163990::~BattleClass163990()
{
}

/** @brief Destroy the object. */
BattleClass163AE0::~BattleClass163AE0()
{
}

void func_00370A40(void* object)
{
}

void func_00370A50(void* object)
{
    u8* state = static_cast<u8*>(object);

    if (*(u32*)(state + 0x284) == 0)
    {
        func_003B41F0(state + 0xD0);
        state[0x1DD] = 0;
        (*(u32*)(state + 0x284))++;
    }
}

FieldPooledSlerpQuaternionTrack::~FieldPooledSlerpQuaternionTrack()
{
}

/** @brief Destroy the object. */
BattleClass163CA0::~BattleClass163CA0()
{
}

/** @brief Destroy the object. */
BattleClass163DF0::~BattleClass163DF0()
{
}

/** @brief Destroy the object. */
BattleClass163F40::~BattleClass163F40()
{
}

/** @brief Destroy the object. */
BattleClass164090::~BattleClass164090()
{
}

/** @brief Destroy the object. */
BattleClass1641E0::~BattleClass1641E0()
{
}

/** @brief Destroy the object. */
BattleClass164330::~BattleClass164330()
{
}

/** @brief Destroy the object. */
BattleClass164480::~BattleClass164480()
{
}

/** @brief Destroy the object. */
BattleClass1645D0::~BattleClass1645D0()
{
}

/** @brief Destroy the object. */
BattleClass164720::~BattleClass164720()
{
}

/** @brief Destroy the object. */
BattleClass1649C0::~BattleClass1649C0()
{
}

/** @brief Destroy the object. */
BattleClass164B10::~BattleClass164B10()
{
}

/** @brief Destroy the object. */
BattleClass164C60::~BattleClass164C60()
{
}

/** @brief Destroy the object. */
BattleClass164E60::~BattleClass164E60()
{
}

/** @brief Destroy the object. */
BattleClass164FB0::~BattleClass164FB0()
{
}

/** @brief Destroy the object. */
BattleClass165160::~BattleClass165160()
{
}

class Battle371190Object;

struct Battle371190Object2
{
    s32 unk00;
    u8 unk04[0x2FAC];
    Battle371190Object* unk2fb0[1];
};

class Battle371190Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_1652B0[];
extern u8 D_15F780[];

void func_002A8300(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00371190(Battle371190Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1652B0;

        for (s32 i = 0; i < 3; i++)
        {
            Battle371190Object* target = self->unk2fb0[i];

            if (target != 0)
            {
                target->func_slot10();
                self->unk2fb0[i] = 0;
            }
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15F780;
            func_002A8300(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** @brief Destroy the object. */
BattleClass165400::~BattleClass165400()
{
}

void func_003712C0(void* object)
{
    func_0032E520(object, 0);
}

void func_003712E0(void* object)
{
    func_0032E520(object, 1);
}

extern u8 D_16F5E0[];
extern u8 D_16F600[];

void func_003B5F70(void* object0, s32 value1);

void func_002710B0(void* object0, s32 value1);

void operator delete(void* object);

BattleClass165550::~BattleClass165550()
{
}

/** @brief Destroy the object. */
BattleClass1655E0::~BattleClass1655E0()
{
}

/** @brief Destroy the object. */
BattleClass165730::~BattleClass165730()
{
}

/** @brief Destroy the object. */
BattleClass165880::~BattleClass165880()
{
}

/** @brief Destroy the object. */
BattleClass1659D0::~BattleClass1659D0()
{
}

/** @brief Destroy the object. */
BattleClass165B20::~BattleClass165B20()
{
}

/** @brief Destroy the object. */
BattleClass165C70::~BattleClass165C70()
{
}

void func_00335A80(void* object0, s32 value1);

void func_0027D8A0(void* object0);

void func_00371690(BattleClass165C70* self)
{
    if (self->action == 6)
    {
        self->unk2fa4 = 20.0f;
        self->unk2fa8 = 10.0f;
        self->unk2fac = 10.0f;
        self->unk2fb0 = 10.0f;
        func_00335A80(self, 0);
        return;
    }

    func_0027D8A0(self);
}

void func_00335A80(void* object0, s32 value1);

void func_003716F0(BattleClass165C70* self)
{
    self->unk2fa4 = 20.0f;
    self->unk2fa8 = 10.0f;
    self->unk2fac = 10.0f;
    self->unk2fb0 = 10.0f;
    func_00335A80(self, 1);
}

void func_00371730(void* object)
{
    func_00335240(object, 0);
}

void func_00371750(void* object)
{
    func_00335240(object, 1);
}

/** @brief Destroy the object. */
BattleClass165DC0::~BattleClass165DC0()
{
}

/** @brief Destroy the object. */
BattleClass165FA0::~BattleClass165FA0()
{
}

struct FloatField6A8_00370690 { u8 pad[0x6A8]; float value; };

void func_00371850(void* object)
{
    if (((FloatField6A8_00370690*)object)->value == 0.0f)
    {
        func_0027EAF0(object);
    }
}

void func_00371890(void* object)
{
    if (((FloatField6A8_00370690*)object)->value == 0.0f)
    {
        func_0027E740(object);
    }
}

s32 func_003718D0(void* object)
{
    if (((FloatField6A8_00370690*)object)->value != 0.0f)
    {
        return 0;
    }

    return func_0027E420();
}

float func_002A0720(void* object0, s32 value1);

void func_0027E060();

void func_00371910(BattleClass165FA0* self)
{
    if (self->unk6a8 != 0.0f)
    {
        func_002A0720(self, 0);
        return;
    }

    func_0027E060();
}

float func_002A0720(void* object0, s32 value1);

void func_0027DDF0(s32 value0, s32 value1, s32 value2);

void func_00371960(BattleClass165FA0* self, s32 value, s32 value2)
{
    if (self->unk6a8 != 0.0f)
    {
        func_002A0720(self, 0);
        return;
    }

    func_0027DDF0((s32)self, value, value2);
}

float func_002A0720(void* object0, s32 value1);

void func_0027DCE0();

void func_003719B0(BattleClass165FA0* self)
{
    if (self->unk6a8 != 0.0f)
    {
        func_002A0720(self, 0);
        return;
    }

    func_0027DCE0();
}

/** @brief Destroy the object. */
BattleClass1660F0::~BattleClass1660F0()
{
}

void func_00371A70(void* object)
{
    func_00338840(object, 2);
}

void func_00371A90(void* object)
{
    func_00338840(object, 5);
}

/** @brief Destroy the object. */
BattleClass166240::~BattleClass166240()
{
}

/** @brief Destroy the object. */
BattleClass166390::~BattleClass166390()
{
}

/** @brief Destroy the object. */
BattleClass1664E0::~BattleClass1664E0()
{
}

/** @brief Destroy the object. */
BattleClass166630::~BattleClass166630()
{
}

/** @brief Destroy the object. */
BattleClass166780::~BattleClass166780()
{
}

/** @brief Destroy the object. */
BattleClass1668D0::~BattleClass1668D0()
{
}

/** @brief Destroy the object. */
BattleClass166A20::~BattleClass166A20()
{
}

/** @brief Destroy the object. */
BattleClass166B70::~BattleClass166B70()
{
}

/** @brief Destroy the object. */
BattleClass166CC0::~BattleClass166CC0()
{
}

/** @brief Destroy the object. */
BattleClass166E10::~BattleClass166E10()
{
}

s32 func_0033FAA0(void* object0, s32 value1);

void func_0027DDF0(void* object0, s32 value1);

float func_002A0720(void* object0, s32 value1);

void func_00371F10(void* self, s32 value)
{
    if (func_0033FAA0(self, 0) == 0)
    {
        func_0027DDF0(self, value);
        return;
    }

    func_002A0720(self, 0);
}

/** @brief Destroy the object. */
BattleClass166F60::~BattleClass166F60()
{
}

/** @brief Destroy the object. */
BattleClass167140::~BattleClass167140()
{
}

/** @brief Destroy the object. */
BattleClass167290::~BattleClass167290()
{
}

void func_003720C0(void* object)
{
    if (((FloatField6A8_00370690*)object)->value == 0.0f)
    {
        func_0027EAF0(object);
    }
}

void func_0027E740(void* object0, s32 value1, s32 value2);

void func_00372100(BattleClass167290* self, s32 value, s32 value2)
{
    if (value == 0x12 != ((self->unk6a8 == 0.0f) & 0xFF))
    {
        func_0027E740(self, value, value2);
    }
}

s32 func_00372150(void* object)
{
    if (((FloatField6A8_00370690*)object)->value != 0.0f)
    {
        return 0;
    }

    return func_0027E420();
}

float func_002A0720(void* object0, s32 value1);

void func_0027E060();

void func_00372190(BattleClass167290* self)
{
    if (self->unk6a8 != 0.0f)
    {
        func_002A0720(self, 0);
        return;
    }

    func_0027E060();
}

float func_002A0720(void* object0, s32 value1);

void func_0027DCE0();

void func_003721E0(BattleClass167290* self)
{
    if (self->unk6a8 != 0.0f)
    {
        func_002A0720(self, 0);
        return;
    }

    func_0027DCE0();
}

/** @brief Destroy the object. */
BattleClass1673E0::~BattleClass1673E0()
{
}

/** @brief Destroy the object. */
BattleClass167530::~BattleClass167530()
{
}

/** @brief Destroy the object. */
BattleClass167680::~BattleClass167680()
{
}

/** @brief Destroy the object. */
BattleClass1677D0::~BattleClass1677D0()
{
}

/** @brief Destroy the object. */
BattleClass167920::~BattleClass167920()
{
}

class Battle372460Object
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

    virtual void func_slot80(s32 value0, s32 value1);

    u8 unk04[0x28C];
    u8 unk290[1];
};

void func_003B41F0(void* object0);

void func_00372460(Battle372460Object* self, s32 value, s32 value2)
{
    func_003B41F0(self->unk290);
    self->func_slot80(value, value2);
}

/** @brief Destroy the object. */
BattleClass167B00::~BattleClass167B00()
{
}

/** @brief Destroy the object. */
BattleClass167C50::~BattleClass167C50()
{
}

struct Battle3725F0Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[624];
    FieldVec4A unk460;
    u8 unk470[0xA4];
    u8 unk514;
};

s32 func_002AED60(void* object0, u8 value1);

float func_002AED00(void* object0);

void func_003725F0(Battle3725F0Object* self)
{
    FieldVec4A vector;

    if (self->unk514 == 0)
    {
        func_002AED60(self->unk1f0, 0);
        func_002AED00(self->unk1f0);
        vector.x = 0.0f;
        vector.w = 1.0f;
        vector.y = 0.0f;
        vector.z = 0.0f;
        self->unk460 = vector;
        self->unk514 = 1;
    }
}

/** @brief Destroy the object. */
BattleClass167D50::~BattleClass167D50()
{
}

/** @brief Destroy the object. */
BattleClass167EA0::~BattleClass167EA0()
{
}

void func_00372730(void* object)
{
    if (((FloatField6A8_00370690*)object)->value == 0.0f)
    {
        func_0027EAF0(object);
    }
}

void func_00372770(void* object)
{
    if (((FloatField6A8_00370690*)object)->value == 0.0f)
    {
        func_0027E740(object);
    }
}

s32 func_003727B0(void* object)
{
    if (((FloatField6A8_00370690*)object)->value != 0.0f)
    {
        return 0;
    }

    return func_0027E420();
}

float func_002A0720(void* object0, s32 value1);

void func_0027E060();

void func_003727F0(BattleClass167EA0* self)
{
    if (self->unk6a8 != 0.0f)
    {
        func_002A0720(self, 0);
        return;
    }

    func_0027E060();
}

float func_002A0720(void* object0, s32 value1);

void func_0027DDF0(s32 value0, s32 value1);

void func_00372840(BattleClass167EA0* self, s32 value)
{
    if (self->unk6a8 != 0.0f)
    {
        func_002A0720(self, 0);
        return;
    }

    func_0027DDF0((s32)self, value);
}

float func_002A0720(void* object0, s32 value1);

void func_0027DCE0();

void func_00372890(BattleClass167EA0* self)
{
    if (self->unk6a8 != 0.0f)
    {
        func_002A0720(self, 0);
        return;
    }

    func_0027DCE0();
}

/** @brief Destroy the object. */
BattleClass167FF0::~BattleClass167FF0()
{
}

/** @brief Destroy the object. */
BattleClass168140::~BattleClass168140()
{
}

/** @brief Destroy the object. */
BattleClass168290::~BattleClass168290()
{
}

void func_0034BA30(void* object0);

void func_0034BCD0();

void func_00372A30(BattleClass168290* self)
{
    if (self->unk2f90 >> 4 != 0)
    {
        func_0034BA30(self);
        return;
    }

    func_0034BCD0();
}

void func_0034BA30(void* object0);

void func_0027D8A0(void* object0);

void func_00372A70(BattleClass168290* self)
{
    if (self->unk2f90 >> 4 == 0)
    {
        func_0034BA30(self);
        return;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00372AB0);

/** @brief Destroy the object. */
BattleClass168470::~BattleClass168470()
{
}

void func_0028BEC0(void* object0, void* object1, s32 value2, s32 value3, s32 value4, s32 value5);

void func_00372BB0(BattleClass168470* self, void* object, s32 value, s32 value2, s32 value3, s32 value4)
{
    if (value2 & 2 && self->unk2f94 == 0.0f)
    {
        self->unk2f94 = 1.0f;
    }

    func_0028BEC0(self, object, value, value2, value3, value4);
}

/** @brief Destroy the object. */
BattleClass1685C0::~BattleClass1685C0()
{
}

/** @brief Destroy the object. */
BattleClass168710::~BattleClass168710()
{
}

/** @brief Destroy the object. */
BattleClass168860::~BattleClass168860()
{
}

/** @brief Destroy the object. */
BattleClass1689B0::~BattleClass1689B0()
{
}

/** @brief Destroy the object. */
BattleClass168B00::~BattleClass168B00()
{
}

/** @brief Destroy the object. */
BattleClass168C50::~BattleClass168C50()
{
}

/** @brief Destroy the object. */
BattleClass168DA0::~BattleClass168DA0()
{
}

/** @brief Destroy the object. */
BattleClass168EF0::~BattleClass168EF0()
{
}

/** @brief Destroy the object. */
BattleClass169040::~BattleClass169040()
{
}

/** @brief Destroy the object. */
BattleClass169190::~BattleClass169190()
{
}

/** @brief Destroy the object. */
BattleClass1692E0::~BattleClass1692E0()
{
}

void func_003730D0(void* object)
{
    func_003527E0(object);
}

void func_003730F0(void* object)
{
    func_003527E0(object);
}

void func_00373110(void* object)
{
    func_003527E0(object);
}

/** @brief Destroy the object. */
BattleClass169430::~BattleClass169430()
{
}

/** @brief Destroy the object. */
BattleClass169580::~BattleClass169580()
{
}

/** @brief Destroy the object. */
BattleClass1696D0::~BattleClass1696D0()
{
}

/** @brief Destroy the object. */
BattleClass169820::~BattleClass169820()
{
}

/** @brief Destroy the object. */
BattleClass169970::~BattleClass169970()
{
}

/** @brief Destroy the object. */
BattleClass169AC0::~BattleClass169AC0()
{
}

/** @brief Destroy the object. */
BattleClass169C10::~BattleClass169C10()
{
}

/** @brief Destroy the object. */
BattleClass169D60::~BattleClass169D60()
{
}

/** @brief Destroy the object. */
BattleClass169EB0::~BattleClass169EB0()
{
}

/** @brief Destroy the object. */
BattleClass169F20::~BattleClass169F20()
{
}

/** @brief Destroy the object. */
BattleClass16A070::~BattleClass16A070()
{
}

/** @brief Destroy the object. */
BattleClass16A0E0::~BattleClass16A0E0()
{
}

/** @brief Destroy the object. */
BattleClass16A230::~BattleClass16A230()
{
}

/** @brief Destroy the object. */
BattleClass16A380::~BattleClass16A380()
{
}

void func_003737F0(void* object)
{
    func_0035D2B0(object, 0);
}

void func_00373810(void* object)
{
    func_0035D2B0(object, 1);
}

void func_00373830(void* object)
{
    if (((FloatField6A8_00370690*)object)->value == 0.0f)
    {
        func_0027EAF0(object);
    }
}

void func_0027E740(void* object0);

void func_00373870(BattleClass16A380* self, s32 value)
{
    if (self->unk6a8 == 0.0f)
    {
        if (value == 0x13)
        {
            return;
        }

        goto block_6;
    }

    if (value == 0x13)
    {
    block_6:
        func_0027E740(self);
    }
}

s32 func_003738D0(void* object)
{
    if (((FloatField6A8_00370690*)object)->value != 0.0f)
    {
        return 0;
    }

    return func_0027E420();
}

float func_002A0720(void* object0, s32 value1);

void func_0027E060();

void func_00373910(BattleClass16A380* self)
{
    if (self->unk6a8 != 0.0f)
    {
        func_002A0720(self, 0);
        return;
    }

    func_0027E060();
}

float func_002A0720(void* object0, s32 value1);

void func_0027DDF0(s32 value0, s32 value1, s32 value2, s32 value3);

void func_00373960(BattleClass16A380* self, s32 value, s32 value2, s32 value3)
{
    if (self->unk6a8 == 0.0f)
    {
        if (self->action == 0x13)
        {
            func_002A0720(self, 0);
            return;
        }

        goto block_6;
    }

    if (self->action != 0x13)
    {
        func_002A0720(self, 0);
        return;
    }

block_6:
    func_0027DDF0((s32)self, value, value2, value3);
}

float func_002A0720(void* object0, s32 value1);

void func_0027DCE0();

void func_003739E0(BattleClass16A380* self)
{
    if (self->unk6a8 != 0.0f)
    {
        func_002A0720(self, 0);
        return;
    }

    func_0027DCE0();
}

/** @brief Destroy the object. */
BattleClass16A4D0::~BattleClass16A4D0()
{
}

/** @brief Destroy the object. */
BattleClass16A620::~BattleClass16A620()
{
}

/** @brief Destroy the object. */
BattleClass16A8C0::~BattleClass16A8C0()
{
}

/** @brief Destroy the object. */
BattleClass16AA10::~BattleClass16AA10()
{
}

/** @brief Destroy the object. */
BattleClass16AB60::~BattleClass16AB60()
{
}

/** @brief Destroy the object. */
BattleClass16ACB0::~BattleClass16ACB0()
{
}

/** @brief Destroy the object. */
BattleClass16AE00::~BattleClass16AE00()
{
}

/** @brief Destroy the object. */
BattleClass16AF50::~BattleClass16AF50()
{
}

struct Func00373DC0Object
{
    u8 unk00[0x2F9C];
    u32 unk2F9C;
};

void func_00373DC0(void* object)
{
    ((Func00373DC0Object*)object)->unk2F9C = 1;
}

/** @brief Destroy the object. */
BattleClass16B1F0::~BattleClass16B1F0()
{
}

class Battle373E40Object;

struct Battle373E40Object2
{
    s32 unk00;
    u8 unk04[0x2FC8];
    Battle373E40Object* unk2fcc;
};

class Battle373E40Object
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
};

extern u8 D_16B340[];
extern u8 D_15F780[];

void func_002A8300(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00373E40(Battle373E40Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16B340;
        Battle373E40Object* target = self->unk2fcc;

        if (target != 0)
        {
            target->func_slot58();
            self->unk2fcc = 0;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15F780;
            func_002A8300(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** @brief Destroy the object. */
BattleClass16B490::~BattleClass16B490()
{
}

/** @brief Destroy the object. */
BattleClass16B5E0::~BattleClass16B5E0()
{
}

/** @brief Destroy the object. */
BattleClass16B7C0::~BattleClass16B7C0()
{
}

/** @brief Destroy the object. */
BattleClass16B910::~BattleClass16B910()
{
}

struct Battle3740A0Object
{
    u8 unk00[0x4];
    u8 unk04;
    u8 unk05[0x1B];
    u8 unk20[1];
};

void func_00349F70(void* object0, void* object1);

void func_003C92E0(void* object0, s32 value1, void* object2, s32 value3);

void func_003740A0(Battle3740A0Object* self, s32 value, void* object, s32 value2)
{
    if (self->unk04 != 0)
    {
        func_00349F70(self, object);
    }

    func_003C92E0(self->unk20, value, object, value2);
}

struct Battle374110Object2
{
    u8 unk00[0x5];
    u8 unk05;
    u8 unk06[0x1A];
    u8 unk20[1];
};

class Battle374110Object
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

    virtual void func_slot84(s32 value0);

};

void func_00349F70(void* object0, void* object1);

void func_00374110(Battle374110Object2* self, s32 value, void* object)
{
    if (self->unk05 != 0)
    {
        func_00349F70(self, object);
    }

    ((Battle374110Object*)self->unk20)->func_slot84((s32)object);
}

struct Battle374160Object2
{
    u8 unk00[0x6];
    u8 unk06;
    u8 unk07[0x19];
    u8 unk20[1];
};

class Battle374160Object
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

    virtual void func_slot84(s32 value0);

};

void func_00349F70(void* object0, void* object1);

void func_00374160(Battle374160Object2* self, s32 value, void* object)
{
    if (self->unk06 != 0)
    {
        func_00349F70(self, object);
    }

    ((Battle374160Object*)self->unk20)->func_slot84((s32)object);
}

struct Battle3741B0Object3
{
    u8 unk00[0x290];
    u8 unk290[164];
    s32 unk334;
    s32 unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
};

struct Battle3741B0Object2
{
    u8 unk00[0x194];
    s32 unk194;
    s32 unk198;
    u8 unk19c[0x1C];
    s32 unk1b8;
    s32 unk1bc;
};

struct Battle3741B0ObjectBase
{
    u8 unk00[0x18];
};

class Battle3741B0Object : public Battle3741B0ObjectBase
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

s32 func_003741B0(Battle3741B0Object2* self, Battle3741B0Object3* object)
{
    object->unk334 = self->unk194;
    object->unk338 = self->unk198;
    ((Battle3741B0Object*)object->unk290)->func_slot2C();
    s32 value1bc = self->unk1bc;
    object->unk358 = self->unk1b8;
    object->unk35c = value1bc;
    return self->unk198 + 0xCC0;
}

struct Battle374220Object
{
    u8 unk00[0x4];
    u8 unk04;
    u8 unk05[0x1B];
    u8 unk20[1];
};

void func_00349F70(void* object0, void* object1);

void func_003C8990(void* object0, s32 value1, void* object2, void* object3);

void func_00374220(Battle374220Object* self, s32 value, void* object, void* object2)
{
    if (self->unk04 != 0)
    {
        func_00349F70(self, object);
    }

    func_003C8990(self->unk20, value, object, object2);
}

struct Battle374290Object2
{
    u8 unk00[0x5];
    u8 unk05;
    u8 unk06[0x1A];
    u8 unk20[1];
};

class Battle374290Object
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

    virtual void func_slot88(s32 value0);

};

void func_00349F70(void* object0, void* object1);

void func_00374290(Battle374290Object2* self, s32 value, void* object)
{
    if (self->unk05 != 0)
    {
        func_00349F70(self, object);
    }

    ((Battle374290Object*)self->unk20)->func_slot88((s32)object);
}

struct Battle3742E0Object2
{
    u8 unk00[0x6];
    u8 unk06;
    u8 unk07[0x19];
    u8 unk20[1];
};

class Battle3742E0Object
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

    virtual void func_slot88(s32 value0);

};

void func_00349F70(void* object0, void* object1);

void func_003742E0(Battle3742E0Object2* self, s32 value, void* object)
{
    if (self->unk06 != 0)
    {
        func_00349F70(self, object);
    }

    ((Battle3742E0Object*)self->unk20)->func_slot88((s32)object);
}

struct Battle374330Object3
{
    u8 unk00[0x290];
    u8 unk290[164];
    s32 unk334;
    s32 unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
};

struct Battle374330Object2
{
    u8 unk00[0x354];
    s32 unk354;
    s32 unk358;
    u8 unk35c[0x1C];
    s32 unk378;
    s32 unk37c;
};

struct Battle374330ObjectBase
{
    u8 unk00[0x18];
};

class Battle374330Object : public Battle374330ObjectBase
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

s32 func_00374330(Battle374330Object2* self, Battle374330Object3* object)
{
    object->unk334 = self->unk354;
    object->unk338 = self->unk358;
    ((Battle374330Object*)object->unk290)->func_slot2C();
    s32 value37c = self->unk37c;
    object->unk358 = self->unk378;
    object->unk35c = value37c;
    return self->unk358 + 0xCC0;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledFloatCurveTrack* float_curve_track_pool_allocate(LibTrackPool<LibPooledFloatCurveTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledVectorTrack* vector_track_pool_allocate(LibTrackPool<LibPooledVectorTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/**
 * @brief Take a free track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
LibPooledFloatTrack* float_track_pool_allocate(LibTrackPool<LibPooledFloatTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}
#pragma pop

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_003746F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374700);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374740);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374750);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374760);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374770);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374780);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374790);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_003747A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_003747D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_003747E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_003747F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374800);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374810);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374820);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374830);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374840);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374850);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374890);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_003748A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_003748B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_003748C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_003748D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374910);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374920);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374930);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374940);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374950);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374960);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374970);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374980);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374990);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_003749A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_003749B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_003749E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_003749F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374A00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374A10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374A20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374A30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374A40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374A50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374A60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374A70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374A80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374A90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374AA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374AB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374AC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374AD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374AE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374AF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374B00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374B10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374B20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374B30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374B40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374B50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374B60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374B70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374B80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374B90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374BA0);

struct Battle374BB0Object
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1F0];
    s32 unk49c;
};

extern u8 D_16BA60[];
extern u8 D_16BA84[];
extern u8 D_16BAC8[];
extern u8 D_16BE80[];
extern u8 D_16BEA4[];
extern u8 D_16F580[];
extern u8 D_16F5A4[];

void func_003B5F70(void* object0, s32 value1);

void func_002AEB40(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00374BB0(Battle374BB0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16BA60;
        self->unk2a8 = (s32)D_16BA84;
        self->unk49c = (s32)D_16BAC8;

        if (self != 0)
        {
            self->unk00 = (s32)D_16BE80;
            self->unk2a8 = (s32)D_16BEA4;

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374C70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00374E50);

struct Battle3750E0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
};

extern u8 D_16BEF0[];
extern u8 D_16BF10[];
extern u8 D_16F5E0[];
extern u8 D_16F600[];

void func_003B5F70(void* object0, s32 value1);

void func_002710B0(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003750E0(Battle3750E0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16BEF0;
        self->unke8 = (s32)D_16BF10;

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

/** @brief Destroy the object. */
BattleClass16BE10::~BattleClass16BE10()
{
}

struct Battle375240ObjectBase
{
    u8 unk00[0xD0];
};

struct Battle375240ObjectBased0
{
    u8 unkd0[0x150];
    u8 unk220[1];
};

struct Battle375240Object : public Battle375240ObjectBase, public Battle375240ObjectBased0
{
};

void func_003776F0(void* object0, void* object1, void* object2, void* object3, u32 value4);

void func_00375240(Battle375240Object* self, void* object, void* object2)
{
    func_003776F0(self->unk220, (Battle375240ObjectBased0*)self, object, object2, 0);
}

void func_00375280(u8* receiver, void* value1, void* value2, void* value3)
{
    u8* adjusted = receiver;

    if (adjusted != 0) {
        adjusted = adjusted + 0xD0;
    }

    func_003776F0(receiver + 0x220, adjusted, value1, value2, 1);
}

/** @brief Destroy the object. */
BattleClass16BDA0::~BattleClass16BDA0()
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00375380);

struct Battle375600Object
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1F0];
    s32 unk49c;
};

extern u8 D_16BD20[];
extern u8 D_16BD44[];
extern u8 D_16BD88[];
extern u8 D_16BE80[];
extern u8 D_16BEA4[];
extern u8 D_16F580[];
extern u8 D_16F5A4[];

void func_003B5F70(void* object0, s32 value1);

void func_002AEB40(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00375600(Battle375600Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16BD20;
        self->unk2a8 = (s32)D_16BD44;
        self->unk49c = (s32)D_16BD88;

        if (self != 0)
        {
            self->unk00 = (s32)D_16BE80;
            self->unk2a8 = (s32)D_16BEA4;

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_003756C0);

struct Battle375980Object
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1F0];
    s32 unk49c;
};

extern u8 D_16BCA0[];
extern u8 D_16BCC4[];
extern u8 D_16BD08[];
extern u8 D_16BD20[];
extern u8 D_16BD44[];
extern u8 D_16BD88[];
extern u8 D_16BE80[];
extern u8 D_16BEA4[];
extern u8 D_16F580[];
extern u8 D_16F5A4[];

void func_003B5F70(void* object0, s32 value1);

void func_002AEB40(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00375980(Battle375980Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16BCA0;
        self->unk2a8 = (s32)D_16BCC4;
        self->unk49c = (s32)D_16BD08;

        if (self != 0)
        {
            self->unk00 = (s32)D_16BD20;
            self->unk2a8 = (s32)D_16BD44;
            self->unk49c = (s32)D_16BD88;

            if (self != 0)
            {
                self->unk00 = (s32)D_16BE80;
                self->unk2a8 = (s32)D_16BEA4;

                if (self != 0)
                {
                    self->unk00 = (s32)D_16F580;
                    self->unk2a8 = (s32)D_16F5A4;
                    func_003B5F70(self->unk290, 0);
                    func_002AEB40(self, 0);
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00375A70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00375C80);

struct Battle375F30Object
{
    u8 unk00[0x4A4];
    s32 unk4a4;
};

void func_00292EA0(void* object0, s32 value1);

void func_0037BD80(void* object0, s32 value1);

void func_00294AA0(void* object0, s32 value1, s32 value2);

void func_00375F30(Battle375F30Object* self, void* object)
{
    if (self->unk4a4 == 0)
    {
        func_00292EA0(object, 0);
        BattleData_18_114* target = D_1B6468->unk18->unk114;
        *(s32*)&target->unk04 = (s32)object;
        func_0037BD80(target, 0);
        return;
    }

    func_00294AA0(object, 0, 0);
}

struct Battle375FA0ObjectBase
{
    u8 unk00[0x290];
};

struct Battle375FA0ObjectBase290
{
    u8 unk290[0xD8];
    float unk368;
    u8 unk36c[0x3D];
    u8 unk3a9;
    u8 unk3aa[0xB6];
    u8 unk460[32];
    u8 unk480[32];
    u8 unk4a0;
};

struct Battle375FA0Object : public Battle375FA0ObjectBase, public Battle375FA0ObjectBase290
{
};

float func_003B2750(void* object0);

void func_00377550(void* object0, void* object1);

void func_00374C70(void* object0);

void func_00375FA0(Battle375FA0Object* self)
{
    func_003B2750(self);

    if (D_1B6468->unk68->unk02 == 0)
    {
        if (self->unk3a9 == 0)
        {
            func_00377550(self->unk460, (Battle375FA0ObjectBase290*)self);
        }
    }

    if (D_1B6468->unk68->unk02 == 0 && self->unk3a9 == 0 && self->unk4a0 == 0 && !(self->unk368 <= 12.0f))
    {
        self->unk4a0 = 1;
        func_00374C70(self->unk480);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00376050);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00376410);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_003766F0);

struct Battle3768E0ObjectBase
{
    u8 unk00[0x290];
};

struct Battle3768E0ObjectBase290
{
    u8 unk290[0xD8];
    float unk368;
    u8 unk36c[0x3D];
    u8 unk3a9;
    u8 unk3aa[0xB6];
    u8 unk460[32];
    u8 unk480[32];
    u8 unk4a0;
};

struct Battle3768E0Object : public Battle3768E0ObjectBase, public Battle3768E0ObjectBase290
{
};

float func_003B2750(void* object0);

void func_00377550(void* object0, void* object1);

void func_00374C70(void* object0);

void func_003768E0(Battle3768E0Object* self)
{
    func_003B2750(self);

    if (D_1B6468->unk68->unk02 == 0)
    {
        if (self->unk3a9 == 0)
        {
            func_00377550(self->unk460, (Battle3768E0ObjectBase290*)self);
        }
    }

    if (D_1B6468->unk68->unk02 == 0 && self->unk3a9 == 0 && self->unk4a0 == 0 && !(self->unk368 <= 12.0f))
    {
        self->unk4a0 = 1;
        func_00374C70(self->unk480);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00376990);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00376C90);

struct Battle376FF0Object2
{
    u8 unk00[0xD0];
    u8 unkd0[8];
    s32 unkd8;
    s32 unkdc;
    u8 unke0[0x160];
    s32 unk240;
    float unk244;
};

struct Battle376FF0Object
{
    u8 unk00[0x3EC];
    float unk3ec;
};

u8 func_003772A0(void* object0, void* object1, void* object2);

s32 func_003B5C90(void* object0, u8 value1);

s32 func_00376FF0(Battle376FF0Object2* self, void* object, void* object2, s32 value)
{
    if (!(func_003772A0(self, object, object2) & 0xFF))
    {
        return 0;
    }

    self->unkd8 = 1;
    self->unkdc = 0x3F666666;
    self->unk240 = value;
    Battle376FF0Object* target = (Battle376FF0Object*)func_003B5C90(self->unkd0, 0);

    if (target != 0)
    {
        self->unk244 = target->unk3ec;
    }

    return 1;
}

struct Battle377080Object
{
    u8 unk00[0xD8];
    s32 unkd8;
    s32 unkdc;
};

u8 func_003772A0(void* object0, void* object1, void* object2);

s32 func_00377080(Battle377080Object* self, void* object, void* object2)
{
    if (!(func_003772A0(self, object, object2) & 0xFF))
    {
        return 0;
    }

    self->unkd8 = 1;
    self->unkdc = 0x3F4CCCCD;
    return 1;
}

struct Battle3770D0Object
{
    u8 unk00[0x3A9];
    u8 unk3a9[183];
    u8 unk460[1];
};

struct Battle3770D0Object2
{
    u8 unk00;
};

float func_003B2750(void* object0);

void func_00377550(void* object0, void* object1);

void func_003770D0(Battle3770D0Object* self)
{
    func_003B2750(self);

    if (D_1B6468->unk68->unk02 == 0)
    {
        void* state = self;
        Battle3770D0Object2* target = (Battle3770D0Object2*)((Battle3770D0Object*)self)->unk3a9;

        if (target->unk00 == 0)
        {
            if (self != 0)
            {
                state = (Battle3770D0Object*)((u8*)state + 0x290);
            }

            func_00377550(self->unk460, state);
        }
    }
}

struct Battle377130Object
{
    u8 unk00[0x1E9];
    u8 unk1e9[55];
    u8 unk220[1];
};

struct Battle377130Object2
{
    u8 unk00;
};

float func_003B3710(void* object0);

void func_00377550(void* object0, void* object1);

void func_00377130(Battle377130Object* self)
{
    func_003B3710(self);

    if (D_1B6468->unk68->unk02 == 0)
    {
        void* state = self;
        Battle377130Object2* target = (Battle377130Object2*)((Battle377130Object*)self)->unk1e9;

        if (target->unk00 == 0)
        {
            if (self != 0)
            {
                state = (Battle377130Object*)((u8*)state + 0xD0);
            }

            func_00377550(self->unk220, state);
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00377190);

struct Battle3772A0Object2;

struct Battle3772A0ObjectBase
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x60];
};

struct Battle3772A0ObjectBased0
{
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x9C];
    Battle3772A0Object2* unk174;
    Battle3772A0Object2* unk178;
    u8 unk17c[0x63];
    s8 unk1df;
    u8 unk1e0[0x1];
    s8 unk1e1;
    u8 unk1e2[0x3];
    s8 unk1e5;
    s8 unk1e6;
    s8 unk1e7;
    u8 unk1e8[0x38];
    u8 unk220[1];
};

struct Battle3772A0Object : public Battle3772A0ObjectBase, public Battle3772A0ObjectBased0
{
};

struct Battle3772A0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

u8 func_003B3C00(void* object0, void* object1, s32 value2, s32 value3);

s32 func_00243E90(void* object0, void* object1, s32 value2, s32 value3);

void func_00377630(void* object0, void* object1);

void func_003773A0(void* object0, s32 value1, void* object2);

u8 func_003772A0(Battle3772A0Object* self, void* object, Battle3772A0Object2* object2)
{
    self->unk174 = object2;
    self->unk178 = object2;
    FieldVec4A vector = object2->unk60;
    self->unk60 = vector;
    self->unk1e5 = 1;
    self->unk1e6 = 0;
    self->unk1e7 = 0;

    if (func_003B3C00(self, object, 0, 0) == 0)
    {
        return 0;
    }

    s32 result = func_00243E90(D_1B6468->unk18->unkb4, self, 1, 2);

    if (result < 0)
    {
        return 0;
    }

    self->unkd0 = 2;
    self->unkd4 = result;
    self->unk1df = 1;
    self->unk1e1 = 1;
    func_00377630(self->unk220, (Battle3772A0ObjectBased0*)self);
    func_003773A0(self->unk220, (s32)(Battle3772A0ObjectBased0*)self, object2);
    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_003773A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00377550);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00377630);

struct Battle3776F0Object;

struct Battle3776F0Object3
{
    u32 unk00[1];
    s32 unk04;
};

struct Battle3776F0Object2
{
    u8 unk00[0x68];
    Battle3776F0Object* unk68;
};

struct Battle3776F0Object
{
    u8 unk00[0x220];
    float unk220;
    float unk224;
    float unk228;
};

s32 func_003B5C90(void* object0, u8 value1);

extern u8 D_3DDD20[];

void func_003776F0(void* self, Battle3776F0Object2* object, u32 value, void* object2, u32 value2)
{
    Battle3776F0Object3 data;
    FieldVec4A vector;
    data.unk04 = (s32)object2;
    *(u32*)((u8*)&data) = value;

    for (s32 i = 0; i < 2; i++)
    {
        void* result = (void*)func_003B5C90(object, i & 0xFF);

        if (result != 0)
        {
            u32 state7 = *(u32*)((u8*)&data + i * 4);

            if (state7 != 0)
            {
                s32 state4 = (state7 >> 0x10) & 0xFF;
                float scale = (float)(u32)state4;
                vector.x = scale;
                s32 state5 = (*(u32*)((u8*)&data + i * 4) >> 8) & 0xFF;
                float scale2 = (float)(u32)state5;
                vector.y = scale2;
                u8 state8 = *(u32*)((u8*)&data + i * 4);
                float scale3 = (float)(u32)state8;
                vector.z = scale3;
                s32 state6 = (*(u32*)((u8*)&data + i * 4) >> 0x18) & 0xFF;
                float scale4 = (float)(u32)state6;
                vector.w = scale4;

                if (value2 != 0)
                {
                    func_0043AC80((void*)result, (unsigned __int128*)&vector, (unsigned __int128*)D_3DDD20);
                }
                else
                {
                    func_0043ACA0(result, (unsigned __int128*)&vector);
                }
            }
        }
    }

    if (value != 0)
    {
        Battle3776F0Object* target = object->unk68;
        s32 state3 = (value >> 0x10) & 0xFF;
        s32 state2 = (value >> 8) & 0xFF;
        s32 state = value & 0xFF;

        if (target != 0)
        {
            float scale5 = (float)(u32)state3;
            target->unk220 = scale5 / 255.0f;
            float scale6 = (float)(u32)state2;
            target->unk224 = scale6 / 255.0f;
            float scale7 = (float)(u32)state;
            target->unk228 = scale7 / 255.0f;
        }
    }
}

struct Battle3779B0Object
{
    void* unk00;
};

void operator delete(void* object);

void func_003779B0(Battle3779B0Object* self)
{
    operator delete(self->unk00);
    self->unk00 = 0;
}

struct Battle3779E0Object
{
    s32 unk00;
};

void func_001F2520(void* object0, void* object1);

void func_003779E0(Battle3779E0Object* self, void* object)
{
    void* result = operator new(8, 0);

    if (result != 0)
    {
        func_001F2520(result, object);
    }

    self->unk00 = (s32)result;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00377A40);

struct Battle37B590Object2
{
    void* unk00;
    BattleActor* unk04;
};

class Battle37B590Object
{
public:
    virtual void func_slot08(s32 value0);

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

    virtual s32 func_slot5C(s32 value0, s32 value1);

    u8 unk04[0xCC];
    u8 unkd0[8];
    s32 unkd8;
    float unkdc;
    u8 unke0[0x8];
    s32 unke8;
    u8 unkec[0x14C];
    s8 unk238;
    s8 unk239;
};

s32 func_001F24C0(void* object0, s32 value1);

void func_00271160(void* object0);

void func_003B60D0(void* object0);

extern u8 D_16F5E0[];
extern u8 D_16F600[];
extern u8 D_16BEF0[];
extern u8 D_16BF10[];
extern u8 D_16BE10[];
extern u8 D_16BE30[];

struct Battle37B590ObjectLayout
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[8];
    s32 unkd8;
    float unkdc;
    u8 unke0[0x8];
    s32 unke8;
    u8 unkec[0x14C];
    s8 unk238;
    s8 unk239;
    u8 unk23a[0x6];
};

struct Battle37B590ObjectLayoutInit : Battle37B590ObjectLayout
{
    Battle37B590ObjectLayoutInit()
    {
        func_00271160(this);
    }

    ~Battle37B590ObjectLayoutInit();
};

struct Battle37B590ObjectLayoutMade : Battle37B590ObjectLayoutInit
{
    Battle37B590ObjectLayoutMade()
    {
        func_003B60D0(unkd0);
        unk00 = (s32)D_16F5E0;
        unke8 = (s32)D_16F600;
        unk238 = 1;
        unk239 = 1;
        unk00 = (s32)D_16BEF0;
        unke8 = (s32)D_16BF10;
        unk00 = (s32)D_16BE10;
        unke8 = (s32)D_16BE30;
    }
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_0037B590(Battle37B590Object2* self, BattleActor* object)
{
    self->unk04 = object;
    resident_sound_play_at((ResidentSound*)g_sound, 0x1E2, (ResidentSoundEmitter*)self->unk04->sound_emitter, 0, 0, 0x7F, 0);
    s32 result = func_001F24C0(self->unk00, 0xF);
    Battle37B590Object* target = (Battle37B590Object*)new (0) Battle37B590ObjectLayoutMade;

    if (target != 0)
    {
        if (target->func_slot5C(result, (s32)self->unk04) != 0)
        {
            target->unkd8 = 1;
            target->unkdc = 0.375f;
            return;
        }

        if (target != 0)
        {
            target->func_slot08(1);
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_0037B6D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_0037B8C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_0037BB30);

struct Battle37BD80Object;
struct Battle37BD80Object3;

struct Battle37BD80Object2
{
    u8 unk00[0x4];
    Battle37BD80Object* unk04;
};

struct Battle37BD80Object
{
    u8 unk00[0x553];
    u8 unk553;
    u8 unk554[0x4];
    u8 unk558;
    u8 unk559[0x62B];
    Battle37BD80Object3* unkb84;
};

struct Battle37BD80Object3
{
    u8 unk00[0x2];
    s16 unk02;
};

s32 func_001DD4F0(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5);

void func_002ADD30(void* object0, s32 value1);

void func_0037BD80(Battle37BD80Object2* self, s32 value)
{
    if (value >= 0)
    {
        s32 state = 0;

        if (D_1B6468->unk2c_bits.bit7 == 0)
        {
            if (D_1B6468->unk68->unk00 == self->unk04->unk558)
            {
                state = 1;
            }
        }
        else
        {
            u8 value553 = self->unk04->unk553;

            if (value553 == 0)
            {
                state = 1;
            }
            else if (value553 == 1)
            {
                state = 2;
            }
        }

        if (state != 0)
        {
            func_001DD4F0(*(s32*)&D_1B6468->unk00, state - 1, 1, 0xFF, 0, 10);
        }

        Battle37BD80Object* target = self->unk04;

        if (target->unkb84->unk02 == 0)
        {
            func_002ADD30(target, value);
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_0037BE60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_0037CB90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_0037CE00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_0037CFD0);

class Battle37D290Object;
struct Battle37D290Object3;

struct Battle37D290Object2
{
    s32 unk00;
    u8 unk04[0x18];
    Battle37D290Object3* unk1c;
    s32 unk20;
    u8 unk24[0xE8];
    Battle37D290Object* unk10c;
};

class Battle37D290Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle37D290Object3
{
    s32 unk00[1];
};

extern u8 D_16BF60[];
extern u8 D_15ED70[];

void operator delete[](void* object);

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0037D290(Battle37D290Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16BF60;
        Battle37D290Object* target = self->unk10c;

        if (target != 0)
        {
            target->func_slot10();
            self->unk10c = 0;
        }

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_0037D400);

struct Battle37D8E0Object;
class Battle37D8E0Object5;

struct Battle37D8E0Object4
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
    Battle37D8E0Object5* unk24;
    Battle37D8E0Object* unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x8];
};

struct Battle37D8E0Object3Bitsd6
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle37D8E0Object3
{
    u8 unk00[0x48];
    s32 unk48;
    u8 unk4c[0x8];
    Battle37D8E0Object5* unk54;
    Battle37D8E0Object* unk58;
    u8 unk5c[0x7A];
    union
    {
        u8 unkd6;
        Battle37D8E0Object3Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[1];
};

struct Battle37D8E0Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[1];
};

struct Battle37D8E0Object2
{
    u8 unk00[0x394];
    float unk394;
};

class Battle37D8E0Object5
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

float func_003AD5A0(void* object0);

s32 func_003AC5F0(void* object0);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

s32 func_001F24C0(void* object0, s32 value1);

s32 func_003ACF40(void* object0, void* object1);

void func_0037D8E0(Battle37D8E0Object3* self)
{
    Battle37D8E0Object4 data;
    FieldVec4A vector;
    data.unk20 = 0;
    data.unk1c = 0;
    data.unk14 = 0;
    data.unk18 = 0;
    data.unk00 = (s32)self->unkd8;
    data.unk04 = 0;
    data.unk08 = 1;
    data.unk0c = 2;
    Battle37D8E0Object* target2 = self->unk58;
    vector = target2->unk60;
    float result = func_003AD5A0(&vector);
    data.unk10 = (s32)&vector;
    vector.y = result;
    data.unk18 = (s32)target2->unk90;
    data.unk24 = self->unk54;
    data.unk30 = 0xD;
    data.unk34 = 25.0f;
    data.unk28 = target2;
    data.unk2c = 0;
    Battle37D8E0Object2* target = (Battle37D8E0Object2*)func_003AC5F0(&data);

    if (target != 0)
    {
        if (self->unkd6_bits.bit6 != 0)
        {
            target->unk394 = from_sixteenths(self->unk54->func_slotC8());
        }

        func_003C8390(target, 4, 3.0f, 5.0f);
        func_003C8390(target, 4, 17.0f, 20.0f);
        func_003C8390(target, 4, 40.0f, 45.0f);
        func_003C8390(target, 4, 75.0f, 200.0f);
    }

    self->unk48 = func_003ACF40(target2, (void*)func_001F24C0(self->unkd8, 3));
}

struct Battle37DAA0ObjectBitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle37DAA0Object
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
        Battle37DAA0ObjectBitsd6 unkd6_bits;
    };
};

void func_00386250(void* object0, s32 value1, float value2);

void func_0037D8E0(void* object0);

void func_0037DAA0(Battle37DAA0Object* self)
{
    BattleData_68* target = D_1B6468->unk68;

    if (target->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                if (self->unkd6_bits.bit3 == 0)
                {
                    func_00386250(self, 0, 4.0f);
                }

                func_0037D8E0(self);
                self->unk14 = 1;
                break;
            case 1:
                if (self->unk18 < 240.0f)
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

struct Battle37DC00Object
{
    u8 unk00[0x364];
    float unk364;
    u8 unk368[0x4];
    u8 unk36c;
    s8 unk36d;
};

void func_0037DC00(Battle37DC00Object* self)
{
    if (self->unk364 == 0.0f)
    {
        u8 value36c = self->unk36c;

        if (value36c < 2)
        {
            self->unk36c = 2;
            self->unk36d = 1;
        }
        else if (value36c < 4)
        {
            self->unk36d = 1;
        }
    }

    self->unk364 += g_frame_ticks;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_0037DC70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_0037DEE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_0037E2E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_0037E480);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_0037E5E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_0037F930);

class Battle37FD20Object2;
class Battle37FD20Object3;
class Battle37FD20Object4;
class Battle37FD20Object5;

struct Battle37FD20Object6
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1C4];
    s32 unk470;
    Battle37FD20Object5* unk474;
    Battle37FD20Object2* unk478;
    Battle37FD20Object3* unk47c;
    Battle37FD20Object4* unk480;
};

struct Battle37FD20ObjectBase
{
    u8 unk00[0x18];
};

class Battle37FD20Object : public Battle37FD20ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle37FD20Object2Base
{
    u8 unk00[0xC];
};

class Battle37FD20Object2 : public Battle37FD20Object2Base
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle37FD20Object3Base
{
    u8 unk00[0xC];
};

class Battle37FD20Object3 : public Battle37FD20Object3Base
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle37FD20Object4Base
{
    u8 unk00[0xC];
};

class Battle37FD20Object4 : public Battle37FD20Object4Base
{
public:
    virtual void func_slot08(s32 value0);
};

class Battle37FD20Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_16BF90[];
extern u8 D_16BFB4[];
extern u8 D_16F580[];
extern u8 D_16F5A4[];

void func_003B5F70(void* object0, s32 value1);

void func_002AEB40(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0037FD20(Battle37FD20Object6* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16BF90;
        self->unk2a8 = (s32)D_16BFB4;
        s32 value470 = self->unk470;

        if (value470 != 0)
        {
            ((Battle37FD20Object*)(value470 + 0x820))->func_slot0C();
            self->unk470 = 0;
        }

        Battle37FD20Object2* target = self->unk478;

        if (target != 0)
        {
            target->func_slot08(1);
        }

        self->unk478 = 0;
        Battle37FD20Object3* target2 = self->unk47c;

        if (target2 != 0)
        {
            target2->func_slot08(1);
        }

        self->unk47c = 0;
        Battle37FD20Object4* target3 = self->unk480;

        if (target3 != 0)
        {
            target3->func_slot08(1);
        }

        self->unk480 = 0;
        Battle37FD20Object5* target4 = self->unk474;

        if (target4 != 0)
        {
            target4->func_slot10();
            self->unk474 = 0;
        }

        FlushCache(0);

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

class Battle37FE70Object4;

class Battle37FE70Object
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

    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    Battle37FE70Object4* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0xD8];
    s32 unk470;
    s32 unk474;
    s32 unk478;
    s32 unk47c;
    s32 unk480;
    s32 unk484;
    u8 unk488[0x4];
    u8 unk48c[8];
    s8 unk494;
};

struct Battle37FE70Object3Bitsd6
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle37FE70Object3
{
    u8 unk00[0x48];
    s32 unk48;
    u8 unk4c[0x8];
    Battle37FE70Object4* unk54;
    void* unk58;
    u8 unk5c[0x7A];
    union
    {
        u8 unkd6;
        Battle37FE70Object3Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[8];
    Battle37FE70Object* unke0;
    s16 unke4;
    s16 unke6;
};

struct Battle37FE70Object2Base
{
    u8 unk00[0x18];
};

class Battle37FE70Object2 : public Battle37FE70Object2Base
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

class Battle37FE70Object4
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

s32 func_003B3430(void* object0);

extern u8 D_16BF90[];
extern u8 D_16BFB4[];

s32 func_001F24C0(void* object0, s32 value1);

s32 func_003AD0A0(s32 value0, s32 value1);

s32 func_00243E90(void* object0, void* object1, s32 value2, s32 value3);

s32 func_003ACF40(void* object0, void* object1);

struct Battle37FE70ObjectLayout
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    Battle37FE70Object4* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xC];
    s8 unk36c;
    u8 unk36d[0x27];
    float unk394;
    u8 unk398[0xD8];
    s32 unk470;
    s32 unk474;
    s32 unk478;
    s32 unk47c;
    s32 unk480;
    s32 unk484;
    u8 unk488[0x4];
    u8 unk48c[8];
    s8 unk494;
    u8 unk495[0xB];
};

struct Battle37FE70ObjectLayoutInit : Battle37FE70ObjectLayout
{
    Battle37FE70ObjectLayoutInit()
    {
        func_003B3430(this);
    }

    ~Battle37FE70ObjectLayoutInit();
};

struct Battle37FE70ObjectLayoutMade : Battle37FE70ObjectLayoutInit
{
    Battle37FE70ObjectLayoutMade()
    {
        unk00 = (s32)D_16BF90;
        unk2a8 = (s32)D_16BFB4;
        unk470 = 0;
        unk474 = 0;
        unk478 = 0;
        unk47c = 0;
        unk480 = 0;
        unk494 = 0;
        unk36c = 0;
    }
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_0037FE70(Battle37FE70Object3* self)
{
    Battle37FE70Object* target = (Battle37FE70Object*)new (0) Battle37FE70ObjectLayoutMade;
    Battle37FE70Object* target2 = target;

    if (target2 != 0)
    {
        target2->unk334 = (s32)self->unk58;
        target2->unk338 = self->unk54;
        ((Battle37FE70Object2*)target2->unk290)->func_slot2C();
        target2->unk358 = 0;
        target2->unk35c = 2;
        s32 result = func_001F24C0(self->unkd8, 2);
        s32 result3 = func_003AD0A0(result, func_001F24C0(self->unkd8, 3) - result);
        bool state = 1;

        if (target2->func_slot54(func_001F24C0(self->unkd8, 0), func_001F24C0(self->unkd8, 1), result3, 1) & 0xFF)
        {
            void* result2 = (void*)func_001F24C0(self->unkd8, 4);
            target2->unk484 = func_001F24C0(self->unkd8, 3);
            ((LibChunkData*)target2->unk48c)->func_00456D60((LibResourceChunkHeader*)result2);
            s32 result4 = func_00243E90(D_1B6468->unk18->unkb4, target2, 1, 2);

            if (result4 >= 0)
            {
                if (self->unkd6_bits.bit6 != 0)
                {
                    target2->unk394 = from_sixteenths(self->unk54->func_slotC8());
                }

                self->unke4 = result4;
                state = 0;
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
    self->unk48 = func_003ACF40(self->unk58, (void*)func_001F24C0(self->unkd8, 5));
}

struct Battle3800C0Object;

struct Battle3800C0Object2Bitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 2;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle3800C0Object2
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
        Battle3800C0Object2Bitsd6 unkd6_bits;
    };
    u8 unkd7[0x9];
    Battle3800C0Object* unke0;
    s16 unke4;
    s16 unke6;
};

struct Battle3800C0Object
{
    u8 unk00[0x39D];
    u8 unk39d;
};

void func_00386250(void* object0, s32 value1, float value2);

void func_0037FE70(void* object0);

float func_002440D0(void* object0, s32 value1, s32 value2);

void func_003800C0(Battle3800C0Object2* self)
{
    if (D_1B6468->unk68->unk02 == 0)
    {
        switch (self->unk14)
        {
            case 0:
                func_00386250(self, 0, 2.5f);
                func_0037FE70(self);
                self->unk14 = 1;
                break;
            case 1:
                Battle3800C0Object* target = self->unke0;

                if (target != 0)
                {
                    if (target->unk39d != 0 || D_1B6468->unk68->unk01 >= 6)
                    {
                        func_002440D0(D_1B6468->unk18->unkb4, self->unke6, self->unke4);
                        self->unke0 = 0;
                        self->unk14 = 2;
                    }
                }
                else
                {
                    self->unk14 = 2;
                }

                break;
            case 2:
                if (self->unkd6_bits.bit1 == 0)
                {
                    if (D_1B6468->unk68->unk01 >= 6)
                    {
                        goto block_16;
                    }
                }
                else
                {
                block_16:
                    self->unkd6_bits.bit4 = 1;
                    self->unk50 = 0;
                    self->unkd6_bits.bit0 = 0;
                }

                break;
        }

        if (self->unkd6_bits.bit1 == 0)
        {
            float scale = self->unk18 + g_frame_ticks;
            self->unk18 = scale;

            if (!(scale < 150.0f))
            {
                self->unkd6_bits.bit1 = 1;
            }
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00380250);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00370690", func_00380530);
