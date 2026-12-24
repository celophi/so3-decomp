#include "include_asm.h"
#include "types.h"
#include "overlays/lib/shadow_caster.h"
#include "vu0.h"
#include "overlays/lib/vector.h"
#include "main/object.h"
#include "main/release_queue.h"
#include "main/resident_data.h"
#include "overlays/lib/model.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "main/main.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/lib/quaternion.h"
#include "sdk/main/libm_guess_0013F3E0.h"

typedef struct ByteClearOwnertext_0024DBF0
{
    u8 unk00[0x64A];
    u8 unk64a;
} ByteClearOwnertext_0024DBF0;

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_0024DBF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_0024E280);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_0024EB80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_0024F440);

struct Battle24F580Object;

struct Battle24F580Object2
{
    s32 unk00;
    u8 unk04[0x3C];
    Battle24F580Object* unk40;
    u8 unk44[0x1C];
    s32 unk60;
    float unk64;
    float unk68;
    float unk6c;
    FieldVec4A unk70;
    FieldVec4A unk80;
    FieldVec4A unk90;
    FieldVec4A unka0;
    s32 unkb0;
    s32 unkb4;
    u8 unkb8[0x8];
    FieldVec4A unkc0;
    FieldVec4A unkd0;
    u8 unke0[0x20];
    u8 unk100[64];
    s16 unk140;
    s16 unk142;
    s16 unk144;
    s16 unk146;
    s32 unk148;
    s32 unk14c;
    u8 unk150[0x8];
    float unk158;
    float unk15c;
    u8 unk160[0x4];
    s32 unk164;
    s32 unk168;
    s32 unk16c;
    s32 unk170;
    s32 unk174;
    s32 unk178;
    s32 unk17c;
    s32 unk180;
    float unk184;
    float unk188;
    float unk18c;
    float unk190;
    s32 unk194;
    s32 unk198;
    s32 unk19c;
    float unk1a0;
    s32 unk1a4;
    s32 unk1a8;
    s32 unk1ac;
    s32 unk1b0;
    s32 unk1b4;
    s32 unk1b8;
    s32 unk1bc;
    s32 unk1c0;
    s32 unk1c4;
    s32 unk1c8;
    u8 unk1cc[0xC];
    s32 unk1d8;
    u8 unk1dc[0x18];
    float unk1f4;
    s32 unk1f8;
    u8 unk1fc[0x9];
    s8 unk205;
    s8 unk206;
    s8 unk207;
    s8 unk208;
    s8 unk209;
    s8 unk20a;
    s8 unk20b;
    s8 unk20c;
};

struct Battle24F580Object
{
    u8 unk00[0x244];
    float unk244;
    u8 unk248[0x4];
    float unk24c;
    u8 unk250[0xC];
    float unk25c;
    u8 unk260[0x14];
    float unk274;
    u8 unk278[0x18];
    float unk290;
    u8 unk294[0xC];
    float unk2a0;
    u8 unk2a4[0x12F];
    s8 unk3d3;
};

void func_00244A00(void* object0, void* object1);

extern u8 D_15E860[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0024F580(Battle24F580Object2* self, void* object)
{
    func_00244A00(self, object);
    self->unk00 = (s32)D_15E860;
    self->unk60 = 0;
    self->unk64 = -1000.0f;
    self->unk68 = -2000.0f;
    self->unk6c = 1.0f;
    clear_vector((LibVector4*)&self->unk70);
    clear_vector((LibVector4*)&self->unk80);
    clear_vector((LibVector4*)&self->unk90);
    clear_vector((LibVector4*)&self->unka0);
    clear_vector((LibVector4*)&self->unkc0);
    clear_vector((LibVector4*)&self->unkd0);
    ((LibMatrix44Value*)self->unk100)->set_identity();
    self->unk140 = 0;
    self->unk142 = 0;
    self->unk144 = 0;
    self->unk146 = 0;
    self->unk148 = 0;
    self->unk158 = 2.9f;
    Battle24F580Object* target = self->unk40;
    float scale = self->unk158;

    if (scale < 1.0f)
    {
        scale = 1.0f;
    }

    if (!(scale <= 44.0f))
    {
        scale = 44.0f;
    }

    target->unk24c = scale;
    target->unk3d3 = 1;
    target->unk244 = self->unk40->unk274;
    self->unk15c = 0.5f * (target->unk2a0 - target->unk290) / tanf(0.5f * target->unk25c);
    self->unk164 = 0;
    self->unk168 = 0;
    self->unk16c = 0;
    self->unk184 = 1.0f;
    self->unk188 = 1.0f;
    self->unk18c = 8.0f;
    self->unk190 = 8.0f;
    self->unk194 = 0;
    self->unk198 = 0;
    self->unk19c = 0;
    self->unk1a0 = 1.0f;
    self->unk1a4 = 0;
    self->unk1a8 = 0;
    self->unk1ac = 0;
    self->unk1b0 = 0;
    self->unk1b4 = 0;
    self->unk1b8 = 0;
    self->unk1bc = 0;
    self->unk170 = 0;
    self->unk174 = 0;
    self->unk178 = 0;
    self->unk1c0 = 0;
    self->unk1c4 = 0;
    self->unk1c8 = 0;
    self->unkb0 = 0;
    self->unkb4 = 0;
    self->unk17c = 0;
    self->unk1f4 = 1.0f;
    self->unk1f8 = 0;
    self->unk180 = 0;
    self->unk1d8 = 0;
    self->unk209 = 0;
    self->unk20a = 0;
    self->unk20b = 0;
    self->unk20c = 1;
    self->unk205 = 10;
    self->unk206 = 0;
    self->unk207 = 0;
    self->unk208 = 0;
    self->unk14c = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_0024F760);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_0024F900);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_0024FE90);

struct Battle24FFF0Object
{
    s32 unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x62];
    s32 unkd0;
    u8 unkd4[0x30];
    s32 unk104;
    s32 unk108;
    s32 unk10c;
    s32 unk110;
    u8 unk114[0x11];
    s8 unk125;
};

struct Battle1FF220Object;

void* func_001FF220(Battle1FF220Object* self);

extern u8 D_15E880[];

extern u8 D_15E8FC[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0024FFF0(Battle24FFF0Object* self)
{
    func_001FF220((Battle1FF220Object*)self);
    self->unk00 = (s32)D_15E880;
    self->unkd0 = (s32)D_15E8FC;
    self->unk110 = 0;
    self->unk10c = 0;
    self->unk108 = 0;
    self->unk104 = 0;
    self->unk125 = 10;
    self->unk6c = 0x4001;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00250050);

struct Battle250170Object
{
    u8 unk00[0x40];
    FieldVec4A unk40;
    FieldVec4A unk50;
    FieldVec4A unk60;
};

void* func_00250170(Battle250170Object* self)
{
    clear_vector((LibVector4*)&self->unk40);
    clear_vector((LibVector4*)&self->unk50);
    clear_vector((LibVector4*)&self->unk60);
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00250190);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00250900);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00250DE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_002510E0);

struct Battle2513B0Object2
{
    s32 unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x50];
    s8 unkbe;
    u8 unkbf[0x11];
    s32 unkd0;
    u8 unkd4[0xC];
    u8 unke0[8192];
    u8 unk20e0[16];
    s32 unk20f0;
};

struct Battle2513B0Object
{
    s8 unk00;
    u8 unk01[0x7F];
};

void* func_001FF220(Battle1FF220Object* self);

extern u8 D_15E910[];

extern u8 D_15E98C[];

u8 func_001FECC0(void* object0, s32 value1);

void func_001F2740(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002513B0(Battle2513B0Object2* self)
{
    func_001FF220((Battle1FF220Object*)self);
    self->unk00 = (s32)D_15E910;
    self->unkd0 = (s32)D_15E98C;
    func_001FECC0(self, 0x1800);
    Battle2513B0Object* target = (Battle2513B0Object*)self->unke0;

    for (s32 i = 0; i < 0x40; i++)
    {
        target->unk00 = 0;
        target++;
    }

    self->unk20f0 = 0;
    func_001F2740(self->unk20e0);
    self->unkbe = 1;
    self->unk6c = 0x4006;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00251450);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00251590);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00251B40);

struct Battle252070ObjectBitse8
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle252070Object
{
    u8 unk00[0xD4];
    s32 unkd4;
    u8 unkd8[0x10];
    union
    {
        u8 unke8;
        Battle252070ObjectBitse8 unke8_bits;
    };
};

void func_00251590(void* object0);

s32 func_00251B40();

void func_00252070(Battle252070Object* self)
{
    switch (self->unkd4)
    {
        case 0:
            func_00251590(self);
            self->unkd4++;
            break;
        case 1:
            if (func_00251B40() != 0)
            {
                self->unke8_bits.bit0 = 1;
                self->unkd4++;
            }

            break;
    }
}

struct Battle252100Object
{
    u8 unk00[0x500];
    s32 unk500;
    s32 unk504;
};

struct Battle252100Object2
{
    s32 unk00;
};

struct Battle252100Object3
{
    s32 unk00;
};

struct Battle252100Object4
{
    s32 unk00;
};

struct Battle252100Object5
{
    s32 unk00;
};

struct Battle252100Object6
{
    s32 unk00;
};

s32 func_00402990(void* object0);

s32 func_00401780(void* object0, void* object1, void* object2);

s32 func_004005C0(void* object0, void* object1, void* object2);

s32 func_00400350(void* object0, void* object1, void* object2);

s32 func_003FFF10(void* object0, void* object1, void* object2);

void operator delete(void* object);

s32 func_00252100(s32 value, void* object, void* object2, Battle252100Object2* object3, Battle252100Object3* object4, Battle252100Object4* object5, Battle252100Object5* object6, Battle252100Object6* object7)
{
    object6 = object6;
    Battle252100Object* target = (Battle252100Object*)operator new(0x508, 0);

    if (target != 0)
    {
        target = (Battle252100Object*)func_00402990(target);
    }

    if (target == 0)
    {
        object3->unk00 = 0;
        return 0;
    }

    object3->unk00 = func_00401780(target, object, object2);
    s32 state = 0;
    object4->unk00 = target->unk500;
    object5->unk00 = target->unk504;
loop_6:
    s32 result = func_004005C0(target, object, object2);

    if (result != 0 && state < 90)
    {
        object6->unk00 = result;
        state++;
        object6++;
        goto loop_6;
    }

loop_9:
    s32 result2 = func_00400350(target, object, object2);

    if (result2 != 0 && state < 90)
    {
        object6->unk00 = result2;
        state++;
        object6++;
        goto loop_9;
    }

loop_12:
    s32 result3 = func_003FFF10(target, object, object2);

    if (result3 != 0 && state < 90)
    {
        state++;
        object6->unk00 = -result3;
        object6++;
        goto loop_12;
    }

    object7->unk00 = state;
    operator delete(target);
    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00252280);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00252870);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00252F50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_002532D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00253560);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_002537D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_002539C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00253C80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00254050);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00254260);

struct Battle254420Object3;

struct Battle254420Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0xB14];
    Battle254420Object3* unkb84;
};

struct Battle254420Object3
{
    u8 unk00[0x2];
    s16 unk02;
};

struct Battle254420Object2Bits101
{
    u8 bit0 : 4;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle254420Object2
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x45];
    union
    {
        u8 unk101;
        Battle254420Object2Bits101 unk101_bits;
    };
};

class BattleActor;

u8 func_00291010(BattleActor* self);

struct BattleObjectB84;

u8 func_00290FD0(const BattleObjectB84* object);

struct Battle265660Object2;

struct Battle265660Object3;

u8 func_00265660(Battle265660Object2* self, void* object, Battle265660Object3* object2);

void func_002AA3F0(void* object0, void* object1, s32 value2, s32 value3, s32 value4, s32 value5, float value6);

void func_002949A0(BattleActor* self, s32 value);

float func_002A0720(void* object0, s32 value1);

float func_00270480(void* object0, s32 value1);

float func_00270810(void* object0, void* object1);

class BattleEffectBody;

void func_00270440(BattleEffectBody* self, u32 value);

void func_00254420(Battle254420Object2* self)
{
    float scale;
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    void* value78 = D_1B6468->unk18->unk6c->unk78;

    for (s32 i = 0; i < 0xB; i++)
    {
        Battle254420Object* target = (Battle254420Object*)*(s32*)((u8*)D_1B6468->unk18->unk70 + i * 4 + 120);

        if (target != 0)
        {
            s32 value2 = target->unkb84->unk02;

            if (value2 == 0 && !func_00291010((BattleActor*)target))
            {
                if (!func_00290FD0((const BattleObjectB84*)target))
                {
                    vector = target->unk60;

                    if (self->unk101_bits.bit4 != 0 && D_1B6468->unk68->unk0c == 0xF6 && self->unkb8 == (s32)target)
                    {
                        vector.x = 0.0f;
                        vector.z = 0.0f;
                    }

                    if (func_00265660((Battle265660Object2*)value78, &vector, (Battle265660Object3*)&scale))
                    {
                        vector.y = scale;
                        target->unk60 = vector;
                    }

                    func_002AA3F0(target, &vector2, 1, 2, 0, 1, 50.0f);
                    target->unk60 = vector2;
                    func_002949A0((BattleActor*)target, 1);
                    func_002A0720(target, 0xE);
                    func_00270480(target, 0);
                    vector3.x = 1.0f;
                    vector3.y = 1.0f;
                    vector3.z = 1.0f;
                    vector3.w = 1.0f;
                    func_00270810(target, &vector3);
                    func_00270440((BattleEffectBody*)target, 1);
                }
                else
                {
                    func_00270440((BattleEffectBody*)target, 0);
                }
            }
            else if (value2 == 1)
            {
                func_002949A0((BattleActor*)target, 0);
            }
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00254640);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00254820);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00254AC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_002550F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00255530);

class Battle256BF0Object;

struct Battle256BF0Object2
{
    s32 unk00;
    u8 unk04[0xB0];
    Battle256BF0Object* unkb4;
    u8 unkb8[0x40];
    void* unkf8;
};

class Battle256BF0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_15E9C0[];

void operator delete(void* object);

extern u8 D_15BE60[];

extern u8 D_15BE50[];
extern u8 D_15BE40[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00256BF0(Battle256BF0Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15E9C0;
        Battle256BF0Object* target = self->unkb4;

        if (target != 0)
        {
            lib_object_detach_owner(target);
            self->unkb4->func_slot10();
            self->unkb4 = 0;
        }

        operator delete(self->unkf8);
        self->unkf8 = 0;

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00256CC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00257730);

struct Battle257A30Object2
{
    u8 unk00[0x14];
    u8 unk14[2112];
    s32 unk854;
};

struct Battle257A30ObjectBits0
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 2;
    u8 bit4 : 2;
    u8 bit6 : 2;
};

struct Battle257A30Object
{
    union
    {
        u8 unk00;
        Battle257A30ObjectBits0 unk00_bits;
    };
    u8 unk01[0xB];
    u32 unk0c;
    u8 unk10[0x1C];
};

void func_00257A30(Battle257A30Object2* self)
{
    s32 state3 = 0;

    do
    {
        Battle257A30Object* target = (Battle257A30Object*)self->unk14;
        s32 state2 = 0;
        s32 state = -1;
        u32 state4 = 0x7FFFFF6C;

        do
        {
            s32 state5 = target->unk00;

            if (target->unk00_bits.bit4 == state3 && state5 & 1 && target->unk00_bits.bit1 == 0)
            {
                u32 valuec = target->unk0c;

                if (valuec < state4)
                {
                    state4 = valuec;
                    state = state2;
                }
            }

            state2++;
            target++;
        } while (state2 < 0x30);

        if (state >= 0)
        {
            self->unk854 = state;
            return;
        }

        state3++;
    } while (state3 < 3);

    self->unk854 = -1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00257AD0);

struct Battle257B30ObjectBits0
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle257B30Object
{
    union
    {
        u8 unk00;
        Battle257B30ObjectBits0 unk00_bits;
    };
    u8 unk01[0x7];
    s32 unk08;
};

s32 func_00257B30(s32 value, s32 value2)
{
    if (value2 >= 0x30 || value2 < 0)
    {
        return 1;
    }

    s32 state = value + value2 * 0x2C;
    Battle257B30Object* target = (Battle257B30Object*)(state + 20);

    if (!(target->unk00 & 1))
    {
        return 2;
    }

    if (target->unk00_bits.bit1 == 0)
    {
        return 3;
    }

    if (target->unk00_bits.bit2 != 0 && target->unk08 == 0)
    {
        return 4;
    }

    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00257BE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00257D70);

struct Battle257E10Object3
{
    u8 unk00[0x2C];
};

struct Battle257E10Object2
{
    s32 unk00;
    u8 unk04[0x10];
    Battle257E10Object3 unk14[1];
};

struct Battle257E10ObjectBits0
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle257E10Object
{
    union
    {
        u8 unk00;
        Battle257E10ObjectBits0 unk00_bits;
    };
    u8 unk01[0x7];
    s32 unk08;
};

extern u8 D_15E9E0[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00257E10(Battle257E10Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15E9E0;

        for (s32 i = 0; i < 0x30; i++)
        {
            Battle257E10Object* target2 = (Battle257E10Object*)&self->unk14[i];
            Battle257E10Object* target = target2;

            if (target2->unk00_bits.bit2 != 0)
            {
                s32 value8 = target->unk08;

                if (value8 != 0)
                {
                    free((void*)value8);
                    FlushCache(0);
                    target->unk08 = 0;
                    target2->unk00_bits.bit2 = 0;
                    target2->unk00_bits.bit3 = 0;
                }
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

struct Battle257F40Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    u8 unk14[2112];
    s32 unk854;
    s32 unk858;
    s32 unk85c;
};

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_15BE60[];
extern u8 D_15E9E0[];

s32 memset_guess(s32 value0, s32 value1, s32 value2);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00257F40(Battle257F40Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15E9E0;
    memset_guess((s32)self->unk14, 0, 0x840);
    self->unk854 = -1;
    self->unk85c = 0;
    self->unk858 = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00257FD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_002584D0);

struct Battle258730Object2
{
    u8 unk00[0x18];
    u8 unk18[1580];
    s32 unk644;
};

struct Battle258730ObjectBits0
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle258730Object
{
    union
    {
        u8 unk00;
        Battle258730ObjectBits0 unk00_bits;
    };
    u8 unk01;
    u8 unk02[0x6];
    u32 unk08;
    u8 unk0c[0x10];
};

void func_00258730(Battle258730Object2* self)
{
    for (s32 i = 0; i < 3; i++)
    {
        Battle258730Object* target = (Battle258730Object*)self->unk18;
        s32 state2 = 0;
        s32 state = -1;
        u32 state3 = 0x7FFFFF6C;

        do
        {
            if ((target->unk01 & 3) == i)
            {
                if (target->unk00 & 1 && target->unk00_bits.bit1 == 0 && target->unk00_bits.bit2 == 0)
                {
                    u32 value8 = target->unk08;

                    if (value8 < state3)
                    {
                        state3 = value8;
                        state = state2;
                    }
                }
            }

            state2++;
            target++;
        } while (state2 < 0x38);

        if (state >= 0)
        {
            self->unk644 = state;
            return;
        }
    }

    self->unk644 = -1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_002587E0);

void func_00258880(void* object)
{
    ByteClearOwnertext_0024DBF0* receiver = (ByteClearOwnertext_0024DBF0*)object;
    receiver->unk64a = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00258890);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00258A30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00258B00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00258B80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00258DB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00258F80);

struct Battle2591A0Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    u8 unk18[1568];
    s32 unk638;
    s32 unk63c;
    u8 unk640[0x4];
    s32 unk644;
    u8 unk648[0x1];
    s8 unk649;
    s8 unk64a;
};

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_15BE60[];
extern u8 D_15BCA0[];
extern u8 D_15EA00[];
extern u8 D_15EA1C[];

s32 memset_guess(s32 value0, s32 value1, s32 value2, s32 value3);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002591A0(Battle2591A0Object* self, s32 value)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk14 = (s32)D_15BCA0;
    self->unk00 = (s32)D_15EA00;
    self->unk14 = (s32)D_15EA1C;
    memset_guess((s32)self->unk18, 0, 0x620, (s32)D_15BCA0);
    self->unk644 = -1;
    self->unk63c = 0;
    self->unk64a = 0;
    self->unk649 = 0;
    self->unk638 = value;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00259260);

struct Battle2594B0Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    u8 unk14[0xC];
    FieldVec4A unk20;
};

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_15BE60[];
extern u8 D_15EA30[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002594B0(Battle2594B0Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15EA30;
    clear_vector((LibVector4*)&self->unk20);
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00259500);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00259730);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00259840);

class Battle2598D0Object;

struct Battle2598D0Object2
{
    s32 unk00;
    u8 unk04[0x510];
    Battle2598D0Object* unk514[1];
};

class Battle2598D0Object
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

extern u8 D_15EA50[];
extern u8 D_15D380[];

void func_004A8E30(s32 value0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002598D0(Battle2598D0Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15EA50;

        for (s32 i = 0; i < 2; i++)
        {
            Battle2598D0Object* target = self->unk514[i];

            if (target != 0)
            {
                target->func_slot94();
            }
        }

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00259990);

struct Battle259AE0Object
{
    s32 unk00;
};

extern u8 D_15D380[];

void func_004A8E30(s32 value0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00259AE0(Battle259AE0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15D380;
        func_004A8E30((s32)self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00259B40);

/**
 * @brief Recompute the RGBA factor from the stored base and modulation factors.
 */
void LibTextBufferState::lib_update_color_factor()
{
    vu0_multiply_xyzw(&combined_color_factor, &base_color_factor, &color_modulation);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00259CB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_00259E20);

struct Battle25A600Object
{
    u8 unk00[0x28];
    s32 unk28;
};

void func_0025A600(Battle25A600Object* self)
{
    void* value28 = (void*)self->unk28;

    if (value28 != 0)
    {
        lib_object_detach_owner(value28);
    }

    resident_enqueue_object((ResidentReleaseQueues*)g_resident_release_queues, self);
}

class Battle25A650Object;
class Battle25A650Object2;

struct Battle25A650Object3
{
    s32 unk00;
    u8 unk04[0x24];
    Battle25A650Object* unk28;
    Battle25A650Object2* unk2c;
};

class Battle25A650Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

class Battle25A650Object2
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_15EA80[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0025A650(Battle25A650Object3* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15EA80;
        Battle25A650Object* target = self->unk28;

        if (target != 0)
        {
            ((LibModelBase*)target)->release_resource();
        }

        Battle25A650Object2* target2 = self->unk2c;

        if (target2 != 0)
        {
            target2->func_slot08(1);
        }

        self->unk2c = 0;
        Battle25A650Object* target3 = self->unk28;

        if (target3 != 0)
        {
            target3->func_slot10();
            self->unk28 = 0;
        }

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

struct Battle25A750Object
{
    u8 unk00[0x5A0];
    u8 unk5a0;
    u8 unk5a1[0x93];
    s32 unk634;
};

void func_0025A750(Battle25A750Object* self)
{
    if (self->unk5a0 != 0)
    {
        void* value634 = (void*)self->unk634;

        if (value634 != 0)
        {
            ((LibResourceBuffer*)value634)->unregister();
        }
    }

    ((LibColorModel*)self)->LibColorModel::destroy();
}

struct Battle25A7A0Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s8 unk14;
    s8 unk15;
    s8 unk16;
    s8 unk17;
    u8 unk18[0x1];
    s8 unk19;
    u8 unk1a[0x2];
    s32 unk1c;
    float unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    u8 unk34[0xC];
    FieldVec4A unk40;
    FieldVec4A unk50;
    FieldVec4A unk60;
    s32 unk70;
};

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_15BE60[];
extern u8 D_15EA80[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0025A7A0(Battle25A7A0Object* self, void* object)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15EA80;
    self->unk30 = (s32)object;
    self->unk24 = 0;
    self->unk28 = 0;
    self->unk2c = 0;
    self->unk14 = 0;
    self->unk15 = 0;
    self->unk16 = 0;
    self->unk17 = 0;
    self->unk19 = 0;
    self->unk1c = 0;
    self->unk20 = 1.0f;
    clear_vector((LibVector4*)&self->unk40);
    clear_vector((LibVector4*)&self->unk50);
    clear_vector((LibVector4*)&self->unk60);
    self->unk70 = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_0025A830);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_0025B420);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_0025B640);

struct Battle25BFA0Object
{
    s32 unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x4A];
    float unkb8;
    u8 unkbc[0x2];
    s8 unkbe;
    u8 unkbf[0x11];
    s32 unkd0;
    u8 unkd4[0xC];
    u8 unke0[16];
    u8 unkf0[16];
    s32 unk100;
    s32 unk104;
    s32 unk108;
    s32 unk10c;
    s8 unk110;
    s8 unk111;
    s8 unk112;
    s8 unk113;
    s8 unk114;
    s8 unk115;
    s16 unk116;
    s8 unk118;
    u8 unk119[0x3];
    u8 unk11c[1];
};

void* func_001FF220(Battle1FF220Object* self);

extern u8 D_15EAA0[];

extern u8 D_15EB1C[];

u8 func_001FECC0(void* object0, s32 value1);

s32 memset_guess(s32 value0, s32 value1, s32 value2);

void func_001F27E0(void* object0);

void func_001F2740(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0025BFA0(Battle25BFA0Object* self)
{
    func_001FF220((Battle1FF220Object*)self);
    self->unk00 = (s32)D_15EAA0;
    self->unkd0 = (s32)D_15EB1C;
    self->unk6c = 0x4009;
    func_001FECC0(self, 0x90);
    self->unk100 = 0;
    self->unk110 = 0;
    self->unk104 = 5;
    self->unk111 = 0;
    self->unk108 = 0xB;
    self->unk112 = 0;
    self->unk10c = 0x10;
    self->unk113 = 0;
    self->unkb8 = 1.0f;
    self->unk114 = 0;
    self->unk115 = 0;
    self->unk116 = 0x80;
    memset_guess((s32)self->unk11c, 0, 60);
    self->unkbe = 1;
    self->unk118 = 0;
    func_001F27E0(self->unke0);
    func_001F2740(self->unkf0);
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0024DBF0", func_0025C070);
