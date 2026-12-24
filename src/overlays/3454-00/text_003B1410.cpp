#include "include_asm.h"
#include "overlays/3454-00/text_003B1410.h"
#include "overlays/3454-00/battle_objects.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/vector.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/object.h"
#include "main/resident_data.h"
#include "main/sound.h"
#include "overlays/lib/animation.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/lib/scene.h"
#include "ee.h"
#include "overlays/lib/grid_emitter.h"

struct Battle3B1410Object2;
struct Battle3B1410Object3;

struct Battle3B1410Object
{
    s32 unk00;
    u8 unk04[0x8];
    Battle3B1410Object2* unk0c;
    u8 unk10[0x30];
    void* unk40;
    Battle3B1410Object3* unk44;
};

struct Battle3B1410Object2
{
    u8 unk00[0x1C];
    s32 unk1c;
};

struct Battle3B1410Object3
{
    s32 unk00[1];
};

extern u8 D_16F4B0[];

void operator delete[](void* object);

extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003B1410(Battle3B1410Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16F4B0;

        if (self->unk44 != 0)
        {
            s32 value1c = self->unk0c->unk1c;

            for (s32 i = 0; i < value1c; i++)
            {
                operator delete[]((void*)self->unk44->unk00[i]);
                self->unk44->unk00[i] = 0;
            }

            operator delete[](self->unk44);
            self->unk44 = 0;
        }

        operator delete[](self->unk40);
        self->unk40 = 0;
        FlushCache(0);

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

struct Battle3B1520Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x4];
    FieldVec4A unk10;
    float unk20;
    u8 unk24[0x4];
    s32 unk28;
    s32 unk2c;
    u8 unk30[0x14];
    s32 unk44;
    u8 unk48[0x8];
    s32 unk50;
    s8 unk54;
    s8 unk55;
    s8 unk56;
};

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_16F4B0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003B1520(Battle3B1520Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_16F4B0;
    clear_vector((LibVector4*)&self->unk10);
    self->unk10.w = 1.0f;
    self->unk20 = 10.0f;
    self->unk28 = 0;
    self->unk2c = 0;
    self->unk54 = 0;
    self->unk55 = 0;
    self->unk44 = 0;
    self->unk50 = 0;
    self->unk56 = 0;
    return self;
}

class Battle3B1590Object;

struct Battle3B1590Object2
{
    u8 unk00[0x14];
    Battle3B1590Object* unk14;
};

class Battle3B1590Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);

    Battle3B1590Object* unk04;
    Battle3B1590Object* unk08;
};

void func_003B1590(Battle3B1590Object2* self, Battle3B1590Object* object)
{
    Battle3B1590Object* target = self->unk14;

    if (target != 0)
    {
        target->unk04 = object;
        object->unk08 = self->unk14;
    }

    self->unk14 = object;
    object->func_slot0C((s32)self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B15E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B19C0);

class Battle3B1AA0Object;

struct Battle3B1AA0Object2
{
    s32 unk00;
    u8 unk04[0x10];
    Battle3B1AA0Object* unk14;
    s32 unk18;
    u8 unk1c[0x4];
    void* unk20;
    void* unk24;
    void* unk28;
};

class Battle3B1AA0Object
{
public:
    virtual void func_slot08(s32 value0);

    u8 unk04[0x4];
    Battle3B1AA0Object* unk08;
};

extern u8 D_16F4D0[];
struct Battle3B2210Object;

void* func_003B2210(Battle3B2210Object* self, s16 value);

void func_00142C10(s32 value0, void* object1);

void operator delete[](void* object);

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003B1AA0(Battle3B1AA0Object2* self, s16 value)
{
    Battle3B1AA0Object* target;

    if (self != 0)
    {
        self->unk00 = (s32)D_16F4D0;
        Battle3B1AA0Object* target2 = self->unk14;

        if (target2 != 0)
        {
            do
            {
                target = target2->unk08;

                if (target2 != 0)
                {
                    target2->func_slot08(1);
                }

                target2 = target;
            } while (target != 0);
        }

        func_00142C10(self->unk18, (void*)func_003B2210);
        self->unk18 = 0;
        operator delete[](self->unk20);
        self->unk20 = 0;
        operator delete[](self->unk28);
        self->unk28 = 0;
        operator delete[](self->unk24);
        self->unk24 = 0;
        FlushCache(0);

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B1BB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B1FF0);

struct Battle3B2210Object
{
    s32 unk00;
    u8 unk04[0x30];
    void* unk34;
    void* unk38;
};

extern u8 D_16F4F0[];

void operator delete[](void* object);

extern u8 D_15D380[];

void func_004A8E30(s32 value0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003B2210(Battle3B2210Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16F4F0;
        operator delete[](self->unk34);
        self->unk34 = 0;
        operator delete[](self->unk38);
        self->unk38 = 0;
        FlushCache(0);

        if (self != 0)
        {
            self->unk00 = (s32)D_15D380;
            func_004A8E30((s32)self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3B22B0Object
{
    s32 unk00;
    u8 unk04[0xB];
    u8 unk0f;
    u8 unk10[0x9];
    s8 unk19;
    u8 unk1a[0x1A];
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s32 unk40;
    s8 unk44;
};

void func_004ABA60(void* object0);

extern u8 D_16F4F0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003B22B0(Battle3B22B0Object* self)
{
    func_004ABA60(self);
    self->unk00 = (s32)D_16F4F0;
    self->unk19 = 1;
    self->unk0f = 0x88;
    self->unk34 = 0;
    self->unk38 = 0;
    self->unk3c = 0;
    self->unk40 = 0;
    self->unk44 = 1;
    return self;
}

class Battle3B2310Object;

class Battle3B2310Object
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

    virtual float func_slot60();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

float func_003B2750(void* object0);

void func_003B2310(BattleClass16F520* self)
{
    FieldVec4A vector;

    if (has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4) == 0)
    {
        func_003B2750(self);
        Battle3B2310Object* target = (Battle3B2310Object*)self->unk460;

        if (target != 0)
        {
            if (target->unk61 == 0)
            {
                target->func_slot60();
            }

            vector.x = target->unk9c;
            vector.y = target->unkac;
            vector.z = target->unkbc;
            vector.w = 1.0f;
            self->position = vector;
        }
    }
}

struct Battle3B23C0Object2;

struct Battle3B23C0Object3
{
    u8 unk00[0x290];
    s32 unk290;
    s32 unk294;
    u8 unk298[0xD];
    u8 unk2a5;
    u8 unk2a6[0x13A];
    u8 unk3e0[122];
    u8 unk45a;
};

struct Battle3B23C0Object
{
    Battle3B23C0Object2* unk00;
    s32 unk04;
    u8 unk08[0xC];
    s16 unk14;
    s16 unk16;
    s32 unk18;
};

struct Battle3B23C0Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
    u8 unk3aa[0xB6];
    s32 unk460;
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

float func_002440D0(void* object0, s32 value1, s32 value2);

void operator delete(void* object);

void func_003B23C0(Battle3B23C0Object3* self)
{
    if (self->unk2a5 == 0)
    {
        Battle3B23C0Object* target2 = (Battle3B23C0Object*)self->unk3e0;

        if (self->unk45a != 0)
        {
            s32 state = 0;

            do
            {
                if (target2->unk00 != 0)
                {
                    target2->unk04 = 0;
                    bool result = func_00243D50(D_1B6468->unk18->unkb4, target2->unk16, target2->unk14, target2->unk18);

                    if (result != 0)
                    {
                        Battle3B23C0Object2* target = target2->unk00;
                        target->unk3a9 = 1;
                        target->unk360 = 0x3DCCCCCD;
                        target2->unk00->unk460 = 0;
                    }

                    target2->unk00 = 0;
                    target2->unk16 = -1;
                    target2->unk14 = -1;
                    target2->unk18 = -1;
                }

                state++;
                target2++;
            } while (state < 4);
        }

        if (self->unk2a5 == 0)
        {
            s32 value294 = self->unk294;

            if (value294 >= 0)
            {
                func_002440D0(D_1B6468->unk18->unkb4, self->unk290, value294);
            }
            else
            {
                operator delete(&self->unk290);
                FlushCache(0);
            }

            self->unk2a5 = 1;
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B24E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B2750);

/** @brief Destroy the object. */
BattleClass16F520::~BattleClass16F520()
{
}

struct Battle3B2F80Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    u8 unk10[0xC];
};

struct Battle3B2F80Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x19C];
    u8 unk1f0[500];
    Battle3B2F80Object3 unk3e4[4];
    u8 unk454[0x6];
    s8 unk45a;
};

struct Battle3B2F80Object2
{
    u8 unk00[0x10];
};

extern u8 D_3E4B98[];

s32 sprintf_guess(s32 value0, s32 value1, s32 value2);

s32 func_002AEE40(void* object0);

void func_003B2F80(Battle3B2F80Object* self, s32 value, s32 value2, s32 value3)
{
    Battle3B2F80Object2 data;
    sprintf_guess((s32)&data, (s32)D_3E4B98, value);
    void* result = lib_find_named_entry((LibEntryManager*)self->unk50, (char*)&data);

    if (result != 0)
    {
        self->unk3e4[value].unk00 = (s32)result;
        self->unk3e4[value].unk04 = (s32)lib_animation_find_channel((LibAnimation*)func_002AEE40(self->unk1f0), result, 10, 0);
    }

    self->unk3e4[value].unk08 = value2;
    self->unk3e4[value].unk0c = value3;
    self->unk45a = 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B3060);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B31B0);

struct Battle3B3430Object
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x134];
    s32 unk3e0;
    s32 unk3e4;
    u8 unk3e8[0x14];
    s32 unk3fc;
    s32 unk400;
    u8 unk404[0x14];
    s32 unk418;
    s32 unk41c;
    u8 unk420[0x14];
    s32 unk434;
    s32 unk438;
    u8 unk43c[0x1C];
    s8 unk458;
    s8 unk459;
    s8 unk45a;
};

void func_002AEC20(void* object0);

void func_003B60D0(void* object0);

extern u8 D_16F580[];

extern u8 D_16F5A4[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003B3430(Battle3B3430Object* self)
{
    func_002AEC20(self);
    func_003B60D0(self->unk290);
    self->unk00 = (s32)D_16F580;
    self->unk2a8 = (s32)D_16F5A4;
    self->unk458 = 1;
    self->unk459 = 1;
    self->unk45a = 0;
    self->unk3e0 = 0;
    self->unk3e4 = 0;
    self->unk3fc = 0;
    self->unk400 = 0;
    self->unk418 = 0;
    self->unk41c = 0;
    self->unk434 = 0;
    self->unk438 = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B34B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B3710);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B3AB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B3C00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B3DF0);

struct Battle3B4160Object
{
    u8 unk00[0x30];
    FieldVec4A unk30;
    u8 unk40[0xCB];
    s8 unk10b;
};

struct Battle3B4160Object2
{
    FieldVec4A unk00;
};

void func_003B4160(Battle3B4160Object* self, s8 value, Battle3B4160Object2* object)
{
    self->unk10b = value;

    if (object != 0)
    {
        self->unk30 = object->unk00;
    }
}

struct Battle3B4180Object;
struct Battle3B4180Object2;

struct Battle3B4180Object3
{
    u8 unk00[0x54];
    Battle3B4180Object* unk54;
    u8 unk58[0x7C];
    float unkd4;
    u8 unkd8[0x31];
    u8 unk109;
};

struct Battle3B4180Object
{
    Battle3B4180Object2* unk00[1];
};

struct Battle3B4180Object2
{
    u8 unk00[0x29C];
    float unk29c;
    u8 unk2a0[0x1C];
    float unk2bc;
};

void func_003B4180(Battle3B4180Object3* self)
{
    s32 value109;

    if (self->unkd4 == 0.0f)
    {
        Battle3B4180Object* target = self->unk54;
        value109 = self->unk109;

        if (target != 0)
        {
            for (s32 i = 0; i < value109; i++)
            {
                Battle3B4180Object2* target2 = target->unk00[i];

                if (target2 != 0)
                {
                    target2->unk29c = -256.0f;
                    target->unk00[i]->unk2bc = -128.0f;
                }
            }
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B41F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B4460);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B46E0);

void func_003B46E0(void* object0);

void func_003B4C10(void* self)
{
    u32 stack = ee_use_scratchpad_stack();
    func_003B46E0(self);
    ee_restore_stack(stack);
}

struct Battle3B4C50Object
{
    u8 unk00[0x11B];
    u8 unk11b;
    u8 unk11c[0x14];
    s32 unk130;
    s32 unk134;
    s32 unk138;
    float unk13c;
    s8 unk140;
};

void func_003B4C10(void* object0);

void func_003B46E0(void* object0);

void func_003B4C50(Battle3B4C50Object* self, void* object, void* object2, void* object3, s8 value, float amount)
{
    self->unk130 = (s32)object;
    self->unk134 = (s32)object2;
    self->unk138 = (s32)object3;
    self->unk13c = amount;
    self->unk140 = value;

    if (self->unk11b != 0)
    {
        if (D_1B6468->unk2c_bits.bit3 == 0)
        {
            D_1B6468->unk2c_bits.bit3 = 1;
            func_003B4C10(self);
            D_1B6468->unk2c_bits.bit3 = 0;
            return;
        }
    }

    func_003B46E0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B4CF0);

void func_003B4CF0(s32 value0);

void func_003B51D0(s32 value)
{
    u32 stack = ee_use_scratchpad_stack();
    func_003B4CF0(value);
    ee_restore_stack(stack);
}

struct Battle3B5210Object
{
    u8 unk00[0x11B];
    u8 unk11b;
    u8 unk11c[0xC];
    s32 unk128;
    s32 unk12c;
};

void func_003B51D0(s32 value0);

void func_003B4CF0(s32 value0);

s32 func_003B5210(Battle3B5210Object* value, s32 value2)
{
    u8 state;
    value->unk128 = value2;

    if (value->unk11b != 0 && (state = D_1B6468->unk2c , D_1B6468->unk2c_bits.bit3 == 0))
    {
        D_1B6468->unk2c_bits.bit3 = 1;
        func_003B51D0((s32)value);
        D_1B6468->unk2c_bits.bit3 = 0;
    }
    else
    {
        func_003B4CF0((s32)value);
    }

    return value->unk12c;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B52A0);

void func_003B52A0(void* object0);

void func_003B5830(void* self)
{
    u32 stack = ee_use_scratchpad_stack();
    func_003B52A0(self);
    ee_restore_stack(stack);
}

struct Battle3B5870Object
{
    u8 unk00[0x11B];
    u8 unk11b;
    u8 unk11c[0x4];
    s32 unk120;
    s8 unk124;
    s8 unk125;
};

void func_003B5830(void* object0);

void func_003B52A0(void* object0);

void func_003B5870(Battle3B5870Object* self, void* object, s8 value, s8 value2)
{
    self->unk120 = (s32)object;
    self->unk124 = value;
    self->unk125 = value2;

    if (self->unk11b != 0)
    {
        if (D_1B6468->unk2c_bits.bit3 == 0)
        {
            D_1B6468->unk2c_bits.bit3 = 1;
            func_003B5830(self);
            D_1B6468->unk2c_bits.bit3 = 0;
            return;
        }
    }

    func_003B52A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B5900);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B5A00);

struct Battle3B5AC0Object;

struct Battle3B5AC0Object2
{
    u8 unk00[0xB4];
    Battle3B5AC0Object* unkb4;
    s32 unkb8;
};

struct Battle3B5AC0Object
{
    s32 unk00[1];
};

void* operator new[](u32 size, s32 value);

s32 func_003B5AC0(Battle3B5AC0Object2* self, s32 value)
{
    self->unkb4 = (Battle3B5AC0Object*)operator new[](value * 4, 0);

    if (self->unkb4 != 0)
    {
        s32 state = 0;

        while (state < value)
        {
            self->unkb4->unk00[state] = -1;
            state++;
        }

        self->unkb8 = value;
        return 1;
    }

    return 0;
}

struct Battle3B5BE0Object;
class Battle3B5BE0Object2;

struct Battle3B5BE0Object3
{
    u8 unk00[0x54];
    Battle3B5BE0Object* unk54;
};

struct Battle3B5BE0Object
{
    Battle3B5BE0Object2* unk00[1];
};

class Battle3B5BE0Object2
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

struct Battle3B5BE0Object4
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

u8 func_003B5BE0(Battle3B5BE0Object3* self, Battle3B5BE0Object4* object, u8 value)
{
    Battle3B5BE0Object* target = self->unk54;

    if (target == 0)
    {
        return 0;
    }

    Battle3B5BE0Object2* target2 = target->unk00[value];

    if (target2 != 0)
    {
        if (target2->unk61 == 0)
        {
            target2->func_slot60();
        }

        object->unk00 = target2->unk9c;
        object->unk04 = target2->unkac;
        object->unk08 = target2->unkbc;
        object->unk0c = 1.0f;
        return 1;
    }

    return 0;
}

u32 func_003B5C90(u8* object, u8 index)
{
    u32* entries = *(u32**)(object + 0x54);

    if (entries != 0)
    {
        return entries[index];
    }

    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B5CC0);

s32 func_003B5DF0(void* object)
{
    return -1;
}

struct Battle3B5E00Object;
struct Battle3B5E00Object2;

struct Battle3B5E00Object3
{
    u8 unk00[0x54];
    Battle3B5E00Object* unk54;
    u8 unk58[0xB1];
    u8 unk109;
};

struct Battle3B5E00Object
{
    Battle3B5E00Object2* unk00[1];
};

struct Battle3B5E00Object2
{
    u8 unk00[0x3EC];
    s32 unk3ec;
};

void func_003B5E00(void* object)
{
    s32 value109;
    Battle3B5E00Object3* self = (Battle3B5E00Object3*)object;
    Battle3B5E00Object* target = self->unk54;

    if (target != 0)
    {
        value109 = self->unk109;

        for (s32 i = 0; i < value109; i++)
        {
            Battle3B5E00Object2* target2 = target->unk00[i];

            if (target2 != 0)
            {
                target2->unk3ec = 0;
            }
        }
    }
}

struct Battle3B5E50Object
{
    u8 unk00[0x78];
    float unk78[1];
};

void func_003B5E50(Battle3B5E50Object* self, void* object, float amount)
{
    s32 state = 0;
    BattleData_18_70* target = D_1B6468->unk18->unk70;

    if (target != 0)
    {
        do
        {
            if ((s32)object == *(s32*)&target->unk78)
            {
                self->unk78[state] = amount;
                return;
            }

            state++;
            target = (BattleData_18_70*)((u8*)target + 4);
        } while (state < 0xB);
    }
}

struct Battle3B5EA0Object2;

struct Battle3B5EA0Object
{
    u8 unk00[0xB0];
    s32 unkb0;
    Battle3B5EA0Object2* unkb4;
    s32 unkb8;
    s32 unkbc;
};

struct Battle3B5EA0Object2
{
    s32 unk00[1];
};

float func_002628E0(void* object0, void* object1, s32 value2);

void operator delete[](void* object);

void func_003B5EA0(Battle3B5EA0Object* self)
{
    void* valueb0 = (void*)self->unkb0;

    if (valueb0 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valueb0, 0);
        self->unkb0 = 0;
    }

    if (self->unkb4 != 0)
    {
        for (s32 i = 0; i < self->unkb8; i++)
        {
            s32 state = self->unkb4->unk00[i];

            if (state >= 0)
            {
                resident_sound_stop((ResidentSound*)g_sound, state, self->unkbc);
                self->unkb4->unk00[i] = -1;
            }
        }

        operator delete[](self->unkb4);
        self->unkb4 = 0;
    }
}

struct Battle3B5F70Object2;

struct Battle3B5F70Object
{
    u8 unk00[0x18];
    s32 unk18;
    u8 unk1c[0x24];
    u8 unk40[4];
    void* unk44;
    u8 unk48;
    u8 unk49[0x3];
    s32 unk4c;
    void* unk50;
    void* unk54;
    u8 unk58[0x58];
    s32 unkb0;
    Battle3B5F70Object2* unkb4;
    s32 unkb8;
    s32 unkbc;
    u8 unkc0[0x54];
    u8 unk114;
};

struct Battle3B5F70Object2
{
    s32 unk00[1];
};

extern u8 D_16F640[];

void operator delete[](void* object);

float func_002628E0(void* object0, void* object1, s32 value2);

extern u8 D_15EF10[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003B5F70(Battle3B5F70Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk18 = (s32)D_16F640;

        if (self->unk114 != 0)
        {
            operator delete[](self->unk50);
            self->unk50 = 0;
        }

        operator delete[](self->unk54);
        self->unk54 = 0;
        FlushCache(0);
        void* valueb0 = (void*)self->unkb0;

        if (valueb0 != 0)
        {
            func_002628E0(D_1B6468->unk18->unkb8, valueb0, 0);
            self->unkb0 = 0;
        }

        if (self->unkb4 != 0)
        {
            for (s32 i = 0; i < self->unkb8; i++)
            {
                s32 state = self->unkb4->unk00[i];

                if (state >= 0)
                {
                    resident_sound_stop((ResidentSound*)g_sound, state, self->unkbc);
                    self->unkb4->unk00[i] = -1;
                }
            }

            operator delete[](self->unkb4);
            self->unkb4 = 0;
        }

        if (self->unk40 != 0)
        {
            self->unk4c = (s32)D_15EF10;

            if (self->unk48 == 0)
            {
                operator delete(self->unk44);
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B60D0);

struct Battle3B6240Object
{
    s32 unk00;
    s32 unk04;
    u8 unk08[0xD];
    u8 unk15;
};

float func_002440D0(void* object0, s32 value1, s32 value2);

void operator delete(void* object);

void func_003B6240(Battle3B6240Object* self)
{
    if (self->unk15 == 0)
    {
        s32 value4 = self->unk04;

        if (value4 >= 0)
        {
            func_002440D0(D_1B6468->unk18->unkb4, self->unk00, value4);
        }
        else
        {
            operator delete(self);
            FlushCache(0);
        }

        self->unk15 = 1;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B62B0);

struct Battle3B65D0Object;

struct Battle3B65D0Object2
{
    u8 unk00[0x2E];
    s8 unk2e;
    u8 unk2f[0x11];
    Battle3B65D0Object* unk40;
};

struct Battle3B65D0Object
{
    u8 unk00[0x1FB];
    s8 unk1fb;
};

float func_002628E0(void* object0, void* object1, s32 value2);

void func_003B65D0(Battle3B65D0Object2* self)
{
    self->unk2e = 1;
    Battle3B65D0Object* target = self->unk40;

    if (target != 0)
    {
        target->unk1fb = 1;
        Battle3B65D0Object* target2 = self->unk40;

        if (target2 != 0)
        {
            func_002628E0(D_1B6468->unk18->unkb8, target2, 20);
            self->unk40 = 0;
        }
    }
}

struct Battle3B6630Object
{
    u8 unk00[0x40];
    s32 unk40;
    void* unk44;
};

s32 func_003ACD10(void* object0, void* object1, s32 value2);

void func_003B6630(Battle3B6630Object* self, void* object)
{
    self->unk40 = func_003ACD10(self->unk44, object, 0);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B6660);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B6750);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B6B80);

struct Battle3B7530Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16CD40[];
extern u8 D_16CE04[];
extern u8 D_16CE20[];
extern u8 D_16CEE4[];

void func_003D3510(s32 value0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003B7530(Battle3B7530Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16CD40;
        self->unk40 = (s32)D_16CE04;

        if (self != 0)
        {
            self->unk00 = (s32)D_16CE20;
            self->unk40 = (s32)D_16CEE4;
            func_003D3510((s32)self, 0);
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

struct Battle3B75C0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16CE20[];
extern u8 D_16CEE4[];

void func_003D3510(s32 value0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003B75C0(Battle3B75C0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16CE20;
        self->unk40 = (s32)D_16CEE4;
        func_003D3510((s32)self, 0);

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

s32 func_003B7630(u8* object)
{
    return *(u32*)(object + 0x14) != 0;
}

struct Battle3B7640Object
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

extern u8 D_16F7B0[];
extern u8 D_16F850[];
extern u8 D_16F860[];
extern u8 D_16F878[];
extern u8 D_16F898[];
extern u8 D_16DD20[];
extern u8 D_16DDC0[];
extern u8 D_16DDD0[];
extern u8 D_16DDE8[];
extern u8 D_16DE08[];

void func_0046B4A0(void* object0, s16 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003B7640(Battle3B7640Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16F7B0;
        self->unk5a0 = (s32)D_16F850;
        self->unk5a8 = (s32)D_16F860;
        self->unk5ac = (s32)D_16F878;
        self->unkb08 = (s32)D_16F898;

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

class Battle3B7710Object;
class Battle3B7710Object3;

struct Battle3B7710Object4
{
    s32 unk00;
    u8 unk04[0x2C];
    s32 unk30;
    Battle3B7710Object3* unk34;
    u8 unk38[0x4];
    s32 unk3c;
    u8 unk40[0x8];
    Battle3B7710Object* unk48;
};

class Battle3B7710Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle3B7710Object2Base
{
    u8 unk00[0x18];
};

class Battle3B7710Object2 : public Battle3B7710Object2Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle3B7710Object3
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_16F680[];
extern u8 D_16F6AC[];
extern u8 D_15EDA0[];
extern u8 D_15EE90[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003B7710(Battle3B7710Object4* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16F680;
        self->unk3c = (s32)D_16F6AC;
        Battle3B7710Object* target = self->unk48;

        if (target != 0)
        {
            target->func_slot10();
            self->unk48 = 0;
        }

        void* value30 = (void*)self->unk30;

        if (value30 != 0)
        {
            lib_image_model_release((LibImageModel*)value30);
            ((Battle3B7710Object2*)(self->unk30 + 0xAF0))->func_slot0C();
        }

        Battle3B7710Object3* target2 = self->unk34;

        if (target2 != 0)
        {
            target2->func_slot08(1);
        }

        self->unk34 = 0;
        FlushCache(0);

        if (&self->unk30 != 0)
        {
            self->unk3c = (s32)D_15EDA0;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15EE90;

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B7850);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B79D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B7A90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B7B00);

u32 func_003B7BE0(u8* object)
{
    return *(u32*)(object + 0x1C);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B7BF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B8B60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B8C20);

struct Battle3B8FD0Object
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
extern u8 D_16CD28[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003B8FD0(Battle3B8FD0Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_16DCE8;
    self->unk00 = (s32)D_16DCF8;
    self->unk00 = (s32)D_16DCD8;
    self->unk30 = 0;
    self->unk34 = 0;
    self->unk38 = 0;
    self->unk00 = (s32)D_16CD28;
    return self;
}

struct Battle3B9020Object
{
    s32 unk00;
};

extern u8 D_16CD28[];
extern u8 D_16DCD8[];
extern u8 D_16DCF8[];
extern u8 D_16DCE8[];
extern u8 D_15BE40[];

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003B9020(Battle3B9020Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16CD28;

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

struct Battle3B90B0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
    u8 unk44[0xC0];
    s32 unk104;
    u8 unk108[0x74];
    u8 unk17c;
    u8 unk17d;
};

extern u8 D_16F6D0[];
extern u8 D_16F794[];

float func_00234420(void* object0, s32 value1);

extern u8 D_16CD40[];

extern u8 D_16CE04[];
extern u8 D_16CE20[];
extern u8 D_16CEE4[];

void func_003D3510(s32 value0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003B90B0(Battle3B90B0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16F6D0;
        self->unk40 = (s32)D_16F794;

        if (self->unk17c != 0 && self->unk17d == 0)
        {
            void* valuef0 = D_1B6468->unk68->unkf0;

            if (valuef0 != 0)
            {
                func_00234420(valuef0, self->unk104);
            }

            self->unk17c = 0;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_16CD40;
            self->unk40 = (s32)D_16CE04;

            if (self != 0)
            {
                self->unk00 = (s32)D_16CE20;
                self->unk40 = (s32)D_16CEE4;
                func_003D3510((s32)self, 0);
            }
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B91A0);

void func_003B91A0(void* object0);

void func_003B98E0(void* self)
{
    u32 stack = ee_use_scratchpad_stack();
    func_003B91A0(self);
    ee_restore_stack(stack);
}

class Battle3B9920Object;

struct Battle3B9920Object2
{
    u8 unk00[0xA80];
    Battle3B9920Object* unka80;
};

class Battle3B9920Object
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

void func_003B98E0(void* object0);

void func_003B91A0(void* object0);

void func_003B9920(Battle3B9920Object2* self)
{
    Battle3B9920Object* target = self->unka80;

    if (target != 0 && target->func_slotC0() != 0)
    {
        if (D_1B6468->unk2c_bits.bit3 == 0)
        {
            D_1B6468->unk2c_bits.bit3 = 1;
            func_003B98E0(self);
            D_1B6468->unk2c_bits.bit3 = 0;
            return;
        }

        func_003B91A0(self);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B99D0);

struct Battle3B9A40Object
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
    u8 unkb30[0x10];
    FieldVec4A unkb40;
    u8 unkb50[0x24];
    s32 unkb74;
    s32 unkb78;
    s32 unkb7c;
    u8 unkb80[0x8];
    s8 unkb88;
    s8 unkb89;
    s8 unkb8a;
    s8 unkb8b;
    s8 unkb8c;
    s8 unkb8d;
    s8 unkb8e;
};

void func_0046B620(void* object0);

extern u8 D_16F670[];
extern u8 D_16DD20[];
extern u8 D_16DDC0[];
extern u8 D_16DDD0[];
extern u8 D_16DDE8[];
extern u8 D_16DE08[];
extern u8 D_16F7B0[];
extern u8 D_16F850[];
extern u8 D_16F860[];
extern u8 D_16F878[];
extern u8 D_16F898[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003B9A40(Battle3B9A40Object* self)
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
    self->unk00 = (s32)D_16F7B0;
    self->unk5a0 = (s32)D_16F850;
    self->unk5a8 = (s32)D_16F860;
    self->unk5ac = (s32)D_16F878;
    self->unkb08 = (s32)D_16F898;
    clear_vector((LibVector4*)&self->unkb40);
    self->unkb40.w = 1.0f;
    self->unkb74 = 0;
    self->unkb78 = 0;
    self->unkb7c = 0;
    self->unkb88 = 0;
    self->unkb89 = 0;
    self->unkb8a = 0;
    self->unkb8b = 0;
    self->unkb8c = 0;
    self->unkb8d = 0;
    self->unkb8e = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003B9B70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BA0D0);

void func_003C8A10(void* object0);

float func_003C8B30(void* object0);

float func_003AD5A0(void* object0);

float func_004CF5E0(void* object0);

void func_003BA3F0(BattleClass16F8E0* self)
{
    if (D_1B6468->unk68->unk01 >= 7)
    {
        func_003C8A10(self);
        return;
    }

    func_003C8B30(self);
    FieldVec4A vector = self->position;

    if (!(vector.y <= func_003AD5A0(&vector)))
    {
        FieldVec4A vector2 = self->unk2b0;

        if (!(vector2.y < 0.0f))
        {
            vector2.y = -0.01f;
            func_004CF5E0(&vector2);
            self->unk2b0 = vector2;
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BA4A0);

class Battle3BAA30Object;
struct Battle3BAA30Object3;

class Battle3BAA30Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual float func_slot1C(s32 value0);

    virtual s32 func_slot20();

    virtual void func_slot24();

    u8 unk04[0x18];
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    u8 unk2c;
    u8 unk2d[0x1];
    u8 unk2e;
    u8 unk2f[0x1];
    Battle3BAA30Object* unk30;
    u8 unk34[0xC];
    Battle3BAA30Object3* unk40;
};

class Battle3BAA30Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);
};

struct Battle3BAA30Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

void func_003BAA30(Battle3BAA30Object2* self)
{
    if (has_missing_bits(D_1B6468->unk68->unk02, self->unk2c) == 0)
    {
        Battle3BAA30Object* target = self->unk30;

        if (target != 0)
        {
            FieldVec4A vector = self->unk40->unk60;
            vector.y -= self->unk40->unk698;
            target->func_slot20((s32)&vector);
        }

        u8 value2c = self->unk2c;
        BattleData_68* target2 = D_1B6468->unk68;

        if (has_missing_bits(target2->unk02, value2c) == 0)
        {
            if (self->unk2e == 0)
            {
                if (target2->unk01 <= 4)
                {
                    float scale = self->unk28 - g_frame_ticks;
                    self->unk28 = scale;

                    if (scale <= 0.0f)
                    {
                        self->unk28 = scale + self->unk24;
                        self->func_slot1C((s32)target2);
                    }

                    if (!(self->unk1c < 0.0f))
                    {
                        float scale2 = self->unk20 + g_frame_ticks;
                        self->unk20 = scale2;

                        if (!(scale2 < self->unk1c))
                        {
                            self->unk2e = 1;
                        }
                    }
                }
                else
                {
                    self->unk2e = 1;
                }
            }
            else if (self->func_slot20() != 0)
            {
                self->func_slot24();
            }
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BABC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BADF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BAFB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BBBB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BBDC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BBF90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BC1D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BC3C0);

struct Battle3BC5C0Object;
struct Battle3BC5C0Object2;
struct Battle3BC5C0Object3;

struct Battle3BC5C0Object4
{
    u8 unk00[0x2C];
    Battle3BC5C0Object* unk2c;
    s8 unk30;
};

struct Battle3BC5C0Object
{
    Battle3BC5C0Object2* unk00;
};

struct Battle3BC5C0Object2
{
    u8 unk00[0xA80];
    Battle3BC5C0Object3* unka80;
    u8 unka84[0x88];
    s32 unkb0c;
};

struct Battle3BC5C0Object5
{
    float unk00;
    float unk04;
    float unk08;
    u8 unk0c[0x4];
};

struct Battle3BC5C0Object3
{
    u8 unk00[0x80];
    float unk80;
    float unk84;
    float unk88;
    float unk8c;
};

void func_0039C3A0(s32 value0, void* object1, void* object2, s32 value3);

void func_003CD880(s32 value0, void* object1);

void func_003CF6A0(s32 value0, void* object1);

void func_003BC5C0(Battle3BC5C0Object4* self)
{
    Battle3BC5C0Object5 data;
    FieldVec4A vector;
    FieldVec4A vector2;
    self->unk30 = 1;
    Battle3BC5C0Object* target = self->unk2c;

    if (target != 0)
    {
        Battle3BC5C0Object2* target3 = target->unk00;
        data.unk00 = 100.0f;
        data.unk08 = 100.0f;
        data.unk04 = 250.0f;
        clear_vector((LibVector4*)&vector);
        func_0039C3A0((s32)target3, &data, &vector, 1);
        clear_vector((LibVector4*)&vector2);
        vector2.y = -1.5f;

        if (target3->unkb0c != 0)
        {
            func_003CD880((s32)target3->unka80, &vector2);
        }
        else
        {
            func_003CF6A0((s32)target3->unka80, &vector2);
        }

        Battle3BC5C0Object3* target2 = target3->unka80;
        target2->unk80 = -150.0f;
        target2->unk84 = -125.0f;
        target2->unk88 = -1.0f;
        target2->unk8c = 490.0f;
    }
}

struct Battle3BC680Object3;
class Battle3BC680Object;
class Battle3BC680Object4;

class Battle3BC680Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    u8 unk04[0x24];
    Battle3BC680Object3* unk28;
    Battle3BC680Object* unk2c;
    u8 unk30;
};

struct Battle3BC680Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

struct Battle3BC680ObjectBase
{
    Battle3BC680Object4* unk00;
    u8 unk04[0x8];
};

class Battle3BC680Object : public Battle3BC680ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual s32 func_slot18();

};

class Battle3BC680Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

};

void func_003BC680(Battle3BC680Object2* self)
{
    if (self->unk30 == 0)
    {
        if (self->unk2c != 0)
        {
            FieldVec4A vector = self->unk28->unk60;
            vector.y -= 25.0f + self->unk28->unk698;
            self->unk2c->unk00->func_slot20((s32)&vector);
        }
    }
    else
    {
        Battle3BC680Object* target = self->unk2c;

        if (target != 0)
        {
            if (target->func_slot18() == 0)
            {
                goto block_6;
            }
        }
        else
        {
        block_6:
            self->func_slot20();
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BC740);

class Battle3BCA60Object;
struct Battle3BCA60Object3;

struct Battle3BCA60Object2
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3BCA60Object3* unk1c;
    s32 unk20;
    u8 unk24[0x8];
    Battle3BCA60Object* unk2c;
};

struct Battle3BCA60ObjectBase
{
    u8 unk00[0xC];
};

class Battle3BCA60Object : public Battle3BCA60ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle3BCA60Object3
{
    s32 unk00[1];
};

extern u8 D_16FAD0[];
extern u8 D_15ED70[];

void operator delete[](void* object);

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003BCA60(Battle3BCA60Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16FAD0;
        Battle3BCA60Object* target = self->unk2c;

        if (target != 0)
        {
            target->func_slot08(1);
        }

        self->unk2c = 0;
        FlushCache(0);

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BCBE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BCE80);

struct Battle3BD000Object
{
    s32 unk00;
};

extern u8 D_16CD18[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003BD000(Battle3BD000Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16CD18;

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

struct Battle3BD070Object;

struct Battle3BD070Object2
{
    u8 unk00[0xF];
    u8 unk0f;
    u8 unk10[0x40];
    void* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x60];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x14C];
    Battle3BD070Object* unk224;
};

struct Battle3BD070Object
{
    u8 unk00[0x270];
    FieldVec4A unk270;
};

struct Battle3BD070Object3
{
    FieldVec4A unk00;
};

struct Battle3BD070Object4
{
    u8 unk00[0x8];
};

void func_001F2520(void* object0, void* object1);

s32 func_001F24C0(void* object0, s32 value1);

u8 func_003B3C00(void* object0, void* object1, s32 value2, s32 value3);

extern u8 D_3E4B60[];

s32 func_00243E70(void* object0, void* object1, s32 value2, s32 value3);

s32 func_003BD070(Battle3BD070Object2* self, Battle3BD070Object3* object)
{
    Battle3BD070Object4 data;
    bool state;
    func_001F2520(&data, D_1B6468->unk68->unk84);

    if (func_003B3C00(self, (void*)func_001F24C0(&data, 0x2E), 0, 0) == 0)
    {
        state = 0;
    }
    else
    {
        FieldVec4A vector;
        clear_vector((LibVector4*)&vector);
        vector.w = 1.0f;
        self->unk60 = vector;
        self->unk224 = (Battle3BD070Object*)((LibScene*)self->unk50)->func_00473040((char*)D_3E4B60);
        state = 1;
    }

    if (state)
    {
        s32 result = func_00243E70(D_1B6468->unk18->unkb4, self, 1, 2);

        if (result >= 0)
        {
            self->unkd0 = 2;
            self->unkd4 = result;
            Battle3BD070Object* target = self->unk224;

            if (target != 0)
            {
                target->unk270 = object->unk00;
            }
        }
    }

    self->unk0f |= 4;
    return 1;
}

class Battle3BD170Object2;

struct Battle3BD170Object
{
    s32 unk00;
    u8 unk04[0xE4];
    s32 unke8;
    u8 unkec[0x154];
    Battle3BD170Object2* unk240;
};

class Battle3BD170Object2
{
public:
    virtual void func_slot08(s32 value0);

    u8 unk04[0x4];
    Battle3BD170Object2* unk08;
};

extern u8 D_16FB00[];
extern u8 D_16FB20[];

void func_0039DD40(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003BD170(Battle3BD170Object* self, s16 value)
{
    Battle3BD170Object2* target2;
    s32 state;
    Battle3BD170Object2* target;

    if (self != 0)
    {
        self->unk00 = (s32)D_16FB00;
        self->unke8 = (s32)D_16FB20;
        target2 = self->unk240;
        state = 0;

        if (target2 != 0)
        {
            do
            {
                target = target2->unk08;

                if (target2 != 0)
                {
                    target2->func_slot08(1);
                }

                target2 = target;
                state++;
            } while (target != 0);
        }

        if (state > 0)
        {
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BD240);

struct Battle3BD5F0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16CB60[];
extern u8 D_16CC24[];
extern u8 D_16CC40[];
extern u8 D_16CD04[];

void func_003D3C60(void* object0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003BD5F0(Battle3BD5F0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16CB60;
        self->unk40 = (s32)D_16CC24;

        if (self != 0)
        {
            self->unk00 = (s32)D_16CC40;
            self->unk40 = (s32)D_16CD04;
            func_003D3C60(self, 0);
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

struct Battle3BD680Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16CC40[];
extern u8 D_16CD04[];

void func_003D3C60(void* object0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003BD680(Battle3BD680Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16CC40;
        self->unk40 = (s32)D_16CD04;
        func_003D3C60(self, 0);

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

struct Battle3BD6F0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16FB80[];
extern u8 D_16FC44[];
extern u8 D_16CB60[];
extern u8 D_16CC24[];
extern u8 D_16CC40[];
extern u8 D_16CD04[];

void func_003D3C60(void* object0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003BD6F0(Battle3BD6F0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16FB80;
        self->unk40 = (s32)D_16FC44;

        if (self != 0)
        {
            self->unk00 = (s32)D_16CB60;
            self->unk40 = (s32)D_16CC24;

            if (self != 0)
            {
                self->unk00 = (s32)D_16CC40;
                self->unk40 = (s32)D_16CD04;
                func_003D3C60(self, 0);
            }
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

s32 func_003BD7A0(u8* object)
{
    return *(u32*)(object + 0x14) != 0;
}

struct Battle3BD7B0Object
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

extern u8 D_16FC60[];
extern u8 D_16FD00[];
extern u8 D_16FD10[];
extern u8 D_16FD28[];
extern u8 D_16FD48[];
extern u8 D_16DD20[];
extern u8 D_16DDC0[];
extern u8 D_16DDD0[];
extern u8 D_16DDE8[];
extern u8 D_16DE08[];

void func_0046B4A0(void* object0, s16 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003BD7B0(Battle3BD7B0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16FC60;
        self->unk5a0 = (s32)D_16FD00;
        self->unk5a8 = (s32)D_16FD10;
        self->unk5ac = (s32)D_16FD28;
        self->unkb08 = (s32)D_16FD48;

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

class Battle3BD880Object2;

struct Battle3BD880Object3
{
    s32 unk00;
    Battle3BD880Object2* unk04;
    u8 unk08[0x4];
    s32 unk0c;
};

struct Battle3BD880ObjectBase
{
    u8 unk00[0x18];
};

class Battle3BD880Object : public Battle3BD880ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle3BD880Object2
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_16FB60[];
extern u8 D_15EDA0[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003BD880(Battle3BD880Object3* self, s16 value)
{
    if (self != 0)
    {
        self->unk0c = (s32)D_16FB60;
        void* state = (void*)self->unk00;

        if (state != 0)
        {
            lib_image_model_release((LibImageModel*)state);
            ((Battle3BD880Object*)(self->unk00 + 0xAF0))->func_slot0C();
        }

        Battle3BD880Object2* target = self->unk04;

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

struct Battle3BD940ObjectBase
{
    s32 unk00;
    s32 unk04;
    s8 unk08;
    u8 unk09[0x3];
};

class Battle3BD940Object : public Battle3BD940ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);
};

extern u8 D_15EDA0[];
extern u8 D_16FB60[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003BD940(Battle3BD940Object* self)
{
    *(s32*)((u8*)self + 0xC) = (s32)D_15EDA0;
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    *(s32*)((u8*)self + 0xC) = (s32)D_16FB60;
    self->func_slot0C(0);
    return self;
}

void func_003BD9A0(u8* object, u32 index)
{
    u8* entry = *(u8**)(object + 0x14) + (index << 7);
    entry[0x7C] = 1;
    *(u32*)(entry + 0x78) = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BD9C0);

u32 func_003BDC70(u8* object)
{
    return *(u32*)(object + 0x1C);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BDC80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BDF80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BE0A0);

struct Battle3BE550Object
{
    s32 unk00;
    u8 unk04[0x2C];
    s32 unk30;
    s32 unk34;
    s8 unk38;
    u8 unk39[0x37];
    s32 unk70;
};

extern u8 D_15BE40[];
extern u8 D_16DCE8[];
extern u8 D_16DCF8[];
extern u8 D_16DCD8[];
extern u8 D_16CB48[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003BE550(Battle3BE550Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_16DCE8;
    self->unk00 = (s32)D_16DCF8;
    self->unk00 = (s32)D_16DCD8;
    self->unk30 = 0;
    self->unk34 = 0;
    self->unk38 = 0;
    self->unk00 = (s32)D_16CB48;
    self->unk70 = 0;
    return self;
}

class Battle3BE5B0Object;

struct Battle3BE5B0Object2
{
    s32 unk00;
    u8 unk04[0x6C];
    Battle3BE5B0Object* unk70;
};

struct Battle3BE5B0ObjectBase
{
    u8 unk00[0x44];
};

class Battle3BE5B0Object : public Battle3BE5B0ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_16CB48[];
extern u8 D_16DCD8[];
extern u8 D_16DCF8[];
extern u8 D_16DCE8[];
extern u8 D_15BE40[];

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003BE5B0(Battle3BE5B0Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16CB48;
        Battle3BE5B0Object* target = self->unk70;

        if (target != 0)
        {
            target->func_slot08(1);
        }

        self->unk70 = 0;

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BE670);

struct Battle3BE760Object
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
};

void func_003BE760(Battle3BE760Object* self)
{
    self->unk6c = 0x5106;
    ((LibImageModel*)self)->set_primitive(4, 0, 1, 0.5f);
    self->unkadf = 0;
    self->unkabc = 0;
    self->unkae0 = 1;
    self->unkaa4 = 50.0f;
    ((LibImageModel*)self)->set_image((LibResourceChunkHeader*)((void*)*(s32*)&((BattleData_18_e4_0*)*(s32*)&(D_1B6468->unk18->unke4)->unk00)->unk220), 0x25);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BE7E0);

struct Battle3BEAE0Object
{
    u8 unk00[0x70];
    FieldVec4A unk70;
    u8 unk80[0x210];
    u8 unk290[168];
    s32 unk338;
    u8 unk33c[0x33];
    s8 unk36f;
    u8 unk370[0x100];
    float unk470;
    s8 unk474;
};

u8 func_003B31B0(void* object0, void* object1, s32 value2);

void func_003B5900(void* object0, void* object1, s32 value2);

u8 func_0028FDF0(void* object0, void* object1);

s32 func_003BEAE0(Battle3BEAE0Object* self, void* object, s32 value)
{
    FieldVec4A vector;

    if (!(func_003B31B0(self, object, value) & 0xFF))
    {
        return 0;
    }

    func_003B5900(self->unk290, &vector, 0);
    self->unk70 = vector;
    self->unk470 = 85.0f * *(float*)&self->unk70;
    void* value338 = (void*)self->unk338;

    if (!(func_0028FDF0(value338, value338) & 0xFF))
    {
        self->unk474 = 1;
    }
    else
    {
        self->unk474 = 0;
    }

    self->unk36f = 0;
    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BEB80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BEDD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BF4A0);

struct Battle3BF6D0Object
{
    float unk00;
};

struct Battle3BF6D0Object2Base
{
    u8 unk00[0x18];
};

class Battle3BF6D0Object2 : public Battle3BF6D0Object2Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

float func_003B2750(void* object0);

float func_003AD5A0(void* object0);

float func_002AEE70(void* object0, u8 value1);

u8 func_002AEF10(void* object0);

void func_003BF6D0(BattleClass16FE20* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;

    if (has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4) == 0)
    {
        func_003B2750(self);

        switch (self->unk36c)
        {
            case 0:
                float scale = self->unk368 + g_frame_ticks;
                self->unk368 = scale;
                vector = self->position;
                vector2 = self->unk2b0;
                vector.x += g_frame_ticks * (vector2.x * self->unk460);
                vector.y += -10.0f + 60.0f * (0.016666668f * scale);
                vector.z += g_frame_ticks * (vector2.z * self->unk460);
                Battle3BF6D0Object* target = (Battle3BF6D0Object*)&D_1B6468->unk60;

                if (!(vector.y < target->unk00))
                {
                    float result = func_003AD5A0(&vector);

                    if (!(vector.y < result))
                    {
                        vector.y = result;
                        func_002AEE70(&self->part_set, 0);
                        resident_sound_play_at((ResidentSound*)g_sound, 0x25D, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
                        self->unk36c++;
                    }
                }

                self->position = vector;
                break;
            default:
                if (func_002AEF10(&self->part_set))
                {
                    resident_sound_play_at((ResidentSound*)g_sound, 6, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
                    ((Battle3BF6D0Object2*)&self->unk290)->func_slot0C();
                }

                break;
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BF890);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003BFB60);

struct Battle3C0550Object2
{
    u8 unk00[0xD0];
    u8 unkd0[20];
    u8 unke4;
    u8 unke5[0xF8];
    u8 unk1dd;
    u8 unk1de[0x62];
    u8 unk240[53];
    u8 unk275;
};

struct Battle3C0550ObjectBase
{
    u8 unk00[0x18];
};

class Battle3C0550Object : public Battle3C0550ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle3C0550Object3
{
    u8 unk00[0x34];
    u8 unk34;
};

float func_003B3710(void* object0);

void func_003BFB60(void* object0, s32 value1, s32 value2);

u8 func_003B5CC0(void* object0);

void func_003C0550(Battle3C0550Object2* self)
{
    if (has_missing_bits(D_1B6468->unk68->unk02, self->unke4) == 0)
    {
        func_003B3710(self);

        if (self->unk1dd != 0)
        {
            ((Battle3C0550Object*)self->unkd0)->func_slot0C();
            return;
        }

        bool state2 = 1;
        s32 state = 0;
        Battle3C0550Object2* target2 = self;

        do
        {
            Battle3C0550Object3* target = (Battle3C0550Object3*)target2->unk240;

            if (target2->unk275 != 0)
            {
                if (D_1B6468->unk68->unk01 >= 6 && target->unk34 < 3)
                {
                    target->unk34 = 100;
                }

                state2 = 0;
                func_003BFB60(self, (s32)target, state);
            }

            state++;
            target2 = (Battle3C0550Object2*)((u8*)target2 + 0x40);
        } while (state < 3);

        if (state2 && !func_003B5CC0(self->unkd0))
        {
            ((Battle3C0550Object*)self->unkd0)->func_slot0C();
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003C0670);

class Battle3C0ED0Object;

struct Battle3C0ED0Object3
{
    Battle3C0ED0Object* unk00;
    u8 unk04[0x3C];
};

struct Battle3C0ED0Object2
{
    s32 unk00;
    u8 unk04[0xE4];
    s32 unke8;
    u8 unkec[0x174];
    Battle3C0ED0Object3 unk260[1];
};

class Battle3C0ED0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_16FE80[];
extern u8 D_16FEA0[];
extern u8 D_15EDC0[];
extern u8 D_15EDE0[];

void func_0027BC40(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C0ED0(Battle3C0ED0Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16FE80;
        self->unke8 = (s32)D_16FEA0;

        for (s32 i = 0; i < 3; i++)
        {
            Battle3C0ED0Object* target = self->unk260[i].unk00;

            if (target != 0)
            {
                target->func_slot10();
                self->unk260[i].unk00 = 0;
            }
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15EDC0;
            self->unke8 = (s32)D_15EDE0;
            func_0027BC40(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3C0FB0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x150];
    s32 unk23c;
    u8 unk240[0x20];
    s32 unk260;
    s32 unk264;
    u8 unk268[0xD];
    s8 unk275;
    u8 unk276[0x2A];
    s32 unk2a0;
    s32 unk2a4;
    u8 unk2a8[0xD];
    s8 unk2b5;
    u8 unk2b6[0x2A];
    s32 unk2e0;
    s32 unk2e4;
    u8 unk2e8[0xD];
    s8 unk2f5;
};

void func_00271160(void* object0);

void func_003B60D0(void* object0);

extern u8 D_16F5E0[];

extern u8 D_16F600[];
extern u8 D_15EDC0[];
extern u8 D_15EDE0[];
extern u8 D_16FE80[];
extern u8 D_16FEA0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C0FB0(Battle3C0FB0Object* self)
{
    func_00271160(self);
    func_003B60D0(self->unkd0);
    self->unk00 = (s32)D_16F5E0;
    self->unke8 = (s32)D_16F600;
    self->unk00 = (s32)D_15EDC0;
    self->unke8 = (s32)D_15EDE0;
    self->unk23c = 0x22;
    self->unk00 = (s32)D_16FE80;
    self->unke8 = (s32)D_16FEA0;
    self->unk260 = 0;
    self->unk264 = 0;
    self->unk275 = 0;
    self->unk2a0 = 0;
    self->unk2a4 = 0;
    self->unk2b5 = 0;
    self->unk2e0 = 0;
    self->unk2e4 = 0;
    self->unk2f5 = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003C1060);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003B1410", func_003C1200);
