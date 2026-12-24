#include "include_asm.h"
#include "overlays/3454-00/text_002DF7D0.h"
#include "overlays/3454-00/battle_objects.h"
#include "overlays/3454-00/battle_data.h"
#include "main/resident_data.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/vector.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/lib/quaternion.h"

extern void func_002EB1B0(void* object, void* context);

extern void func_003B41F0(void* object);

extern void func_002AE3F0(void* object);

extern u32 func_473390(u32 value, const void* data);

extern const u8 D_3E0DA8[];

struct N57Owner510text_002DF7D0
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x4BC];
    u32 unk510;
};

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002DF7D0);

struct Battle2DFF70Object;

struct Battle2DFF70Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002DFF70(BattleClass161070* self)
{
    self->unkcd1 = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        Battle2DFF70Object* target = (Battle2DFF70Object*)self->unk2ec0;

        if (target != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                target->unk3a9 = 1;
                target->unk360 = 0x3D124925;
            }

            self->unk2ec0 = 0;
            self->unk2ec6 = -1;
            self->unk2ec4 = -1;
            self->unk2ec8 = -1;
        }
    }
    else
    {
        self->unk2ec0 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E0040);

struct Battle2E0450Object;

struct Battle2E0450Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002E0450(BattleClass161070* self)
{
    self->unkcd1 = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        Battle2E0450Object* target = (Battle2E0450Object*)self->unk2ec0;

        if (target != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                target->unk3a9 = 1;
                target->unk360 = 0x3D124925;
            }

            self->unk2ec0 = 0;
            self->unk2ec6 = -1;
            self->unk2ec4 = -1;
            self->unk2ec8 = -1;
        }
    }
    else
    {
        self->unk2ec0 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E0520);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E0910);

struct Battle2E0BF0Object
{
    u8 unk00[0x39A];
    s8 unk39a;
    u8 unk39b[0x259];
    s8 unk5f4;
};

u8 func_003B31B0(void* object0, void* object1, s32 value2);

s32 func_002E0BF0(Battle2E0BF0Object* self, void* object, s32 value)
{
    self->unk39a = 2;
    self->unk5f4 = 3;
    return (func_003B31B0(self, object, value) & 0xFF) != 0;
}

struct Battle2E0C20Object;

struct Battle2E0C20Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002E0C20(BattleClass161070* self)
{
    self->unkcd1 = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        Battle2E0C20Object* target = (Battle2E0C20Object*)self->unk2ec0;

        if (target != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                target->unk3a9 = 1;
                target->unk360 = 0x3D124925;
            }

            self->unk2ec0 = 0;
            self->unk2ec6 = -1;
            self->unk2ec4 = -1;
            self->unk2ec8 = -1;
        }
    }
    else
    {
        self->unk2ec0 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E0CF0);

void func_002E1590(void* object)
{
    func_003B41F0((u8*)object + 0x290);
    ((u8*)object)[0x39D] = 0;
    ((u8*)object)[0x4FC] = 1;
}

void func_002E15D0(void* receiver)
{
    N57Owner510text_002DF7D0* object = (N57Owner510text_002DF7D0*)receiver;
    func_002AE3F0(receiver);
    object->unk510 = func_473390(object->unk50, D_3E0DA8);
}

struct Battle2E1610Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xCA];
    u8 unk36f;
    u8 unk370[0x170];
    float unk4e0;
    u8 unk4e4[0x14];
    s8 unk4f8;
    u8 unk4f9[0x17];
    s32 unk510;
    float unk514;
};

struct Battle2E1610ObjectBase
{
    u8 unk00[0x18];
};

class Battle2E1610Object : public Battle2E1610ObjectBase
{
public:
    virtual void func_slot08();

    virtual float func_slot0C();
};

float func_003C8B30(void* object0);

u8 func_002AEEA0(void* object0, void* object1);

float func_002AEE70(void* object0, u8 value1);

u32 func_002AEF10(void* object0);

u8 func_003B5CC0(void* object0);

float func_003AD5A0(void* object0);

float func_003BCBE0(void* object0, void* object1, s32 value2, float value3);

void func_002E1610(Battle2E1610Object2* self)
{
    s32 state;
    FieldVec4A vector;
    FieldVec4A vector2;

    if (has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4) == 0)
    {
        s32 value510 = self->unk510;
        void* state2 = (void*)(value510 + 0x30);

        if (value510 != 0)
        {
            ((LibVector4*)&vector)->func_004CDA40((LibVector4*)state2);
            float scale = vector.z + 0.3926991f * g_frame_ticks;
            vector.z = scale;

            if (!(scale < 6.2831855f))
            {
                vector.z = scale - 6.2831855f;
            }

            lib_quaternion_from_euler((FieldVec4B*)state2, (float*)&vector);
        }

        func_003C8B30(self);

        switch (self->unk36f)
        {
            case 0:
                if (func_002AEEA0(self->unk1f0, &state))
                {
                    func_002AEE70(self->unk1f0, 1);
                    self->unk36f++;
                }

                break;
            case 1:
                if (!(self->unk4e0 < 2000.0f))
                {
                    func_002AEE70(self->unk1f0, 0);
                    self->unk4f8 = 0;
                    self->unk36f++;
                }

                break;
            default:
                if (func_002AEF10(self->unk1f0) && !func_003B5CC0(self->unk290))
                {
                    ((Battle2E1610Object*)self->unk290)->func_slot0C();
                }

                break;
        }

        self->unk514 -= g_frame_ticks;

        if (self->unk514 <= 0.0f)
        {
            self->unk514 += 4.0f;
            vector2 = self->unk60;
            vector2.y = func_003AD5A0(&vector2);
            func_003BCBE0(D_1B6468->unk18->unkf0, &vector2, 0, 50.0f);
        }
    }
}

struct Battle2E1800Object;

struct Battle2E1800Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002E1800(BattleClass161070* self)
{
    self->unkcd1 = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        Battle2E1800Object* target = (Battle2E1800Object*)self->unk2ec0;

        if (target != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                target->unk3a9 = 1;
                target->unk360 = 0x3D124925;
            }

            self->unk2ec0 = 0;
            self->unk2ec6 = -1;
            self->unk2ec4 = -1;
            self->unk2ec8 = -1;
        }
    }
    else
    {
        self->unk2ec0 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E18D0);

struct Battle2E1DE0Object;

struct Battle2E1DE0Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002E1DE0(BattleClass161070* self)
{
    self->unkcd1 = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        Battle2E1DE0Object* target = (Battle2E1DE0Object*)self->unk2ec0;

        if (target != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                target->unk3a9 = 1;
                target->unk360 = 0x3D124925;
            }

            self->unk2ec0 = 0;
            self->unk2ec6 = -1;
            self->unk2ec4 = -1;
            self->unk2ec8 = -1;
        }
    }
    else
    {
        self->unk2ec0 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E1EB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E2480);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E29B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E2E30);

struct Battle2E3120Object
{
    u8 unk00[0x364];
    float unk364;
    float unk368;
    s8 unk36c;
};

void func_002E3120(Battle2E3120Object* self)
{
    if (self->unk364 == 0.0f)
    {
        self->unk36c = 1;
        self->unk368 = 34.0f;
    }

    self->unk364 += g_frame_ticks;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E3160);

struct Battle2E3740Object
{
    u8 unk00[0x60];
    u8 unk60[568];
    s32 unk298;
    u8 unk29c[0x4];
    float unk2a0;
    u8 unk2a4[0xC];
    u8 unk2b0[432];
    u8 unk460[1];
};

u8 func_003B31B0(void* object0, void* object1, s32 value2);

float func_003AD3C0(void* object0, void* object1, void* object2, s32 value3, void* object4, s32 value5, float value6, float value7);

s32 func_002E3740(Battle2E3740Object* self, void* object, s32 value)
{
    if (!(func_003B31B0(self, object, value) & 0xFF))
    {
        return 0;
    }

    float result = func_003AD3C0(self->unk60, self->unk2b0, self->unk460, 0, 0, 1, 500.0f, 100.0f);

    if (!(result < 0.0f))
    {
        self->unk2a0 = 0.068f * result;
        self->unk298 = 0;
    }
    else
    {
        self->unk2a0 = 34.0f;
        self->unk298 = 1;
    }

    return 1;
}

class Battle2E37F0Object;

struct Battle2E37F0Object2
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1C4];
    Battle2E37F0Object* unk470;
};

struct Battle2E37F0ObjectBase
{
    u8 unk00[0xC];
};

class Battle2E37F0Object : public Battle2E37F0ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_1612F0[];
extern u8 D_161314[];
extern u8 D_16F580[];
extern u8 D_16F5A4[];

void func_003B5F70(void* object0, s32 value1);

void func_002AEB40(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002E37F0(Battle2E37F0Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1612F0;
        self->unk2a8 = (s32)D_161314;
        Battle2E37F0Object* target = self->unk470;

        if (target != 0)
        {
            if (target != 0)
            {
                target->func_slot08(1);
            }

            self->unk470 = 0;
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E38C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E3DE0);

void func_00286650(void* object0, void* object1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6);

void func_002E4090(BattleClass161350* self, void* object, s32 value, s32 value2, s32 value3, s32 value4, s32 value5)
{
    if ((s32)object == (s32)self->target && value == 1 && value2 == 8)
    {
        self->unk2f30 = 1;
    }

    func_00286650(self, object, value, value2, value3, value4, value5);
}

void* func_00278710(void* object0, s32 value1);

void func_002E6C20(void* object0);

void func_002E2E30(void* object0);

void func_002E38C0(s32 value0);

void func_002E8260(void* object0);

void func_002E29B0(void* object0);

void func_002E2480(void* object0);

void func_002E3DE0(void* object0);

void func_002E5FF0(void* object0);

void func_002E78D0(void* object0);

void func_002E71A0(s32 value0);

void func_002E40D0(BattleClass161350* self)
{
    if (self->unkcd0 == 0 || func_00278710(self, 0) == 0)
    {
        switch (self->unkcdf)
        {
            case 0x4A:
                func_002E6C20(self);
                return;
            case 0x4B:
                func_002E2E30(self);
                return;
            case 0x4C:
                func_002E38C0((s32)self);
                return;
            case 0x4D:
                func_002E8260(self);
                return;
            case 0x4E:
                func_002E29B0(self);
                return;
            case 0x4F:
                func_002E2480(self);
                return;
            case 80:
                func_002E3DE0(self);
                return;
            case 0x51:
                func_002E5FF0(self);
                return;
            case 0x52:
                func_002E78D0(self);
                return;
            case 0x53:
                func_002E71A0((s32)self);
                break;
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E41D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E4560);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E49D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E4C70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E4ED0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E50E0);

struct Battle2E52C0Object;
struct Battle2E52C0Object2;

struct Battle2E52C0Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle2E52C0Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

void func_002E5F20(void* object0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

float func_002628E0(void* object0, void* object1, s32 value2);

void func_00276C80(void* object0, s32 value1, s32 value2);

void func_002E52C0(BattleClass161350* self, s32 value, s32 value2)
{
    if (self->unkcd1 != 0)
    {
        s32 state = value & 0xFF;

        if ((u32)(state - 6) > 1 && state != 0x10)
        {
            if (self->unkcd7 != 0 && state == 0xFF)
            {
                goto block_6;
            }
        }
        else
        {
        block_6:

            switch (self->unkcdf)
            {
                case 0x51:
                    func_002E5F20(self);
                    break;
                case 0x52:
                case 0x4F:
                case 0x4E:
                case 0x4D:
                case 0x4C:
                case 0x4B:
                    if (D_1B6468->unk68->unk01 <= 5)
                    {
                        Battle2E52C0Object* target = (Battle2E52C0Object*)self->unk2ec0;

                        if (target != 0)
                        {
                            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

                            if (result)
                            {
                                target->unk3a9 = 1;
                                target->unk360 = 0x3D124925;
                            }

                            self->unk2ec0 = 0;
                            self->unk2ec6 = -1;
                            self->unk2ec4 = -1;
                            self->unk2ec8 = -1;
                        }
                    }
                    else
                    {
                        self->unk2ec0 = 0;
                    }
                default:
                    self->unkcd1 = 0;
                    void* valuebb8 = self->unkbb8;

                    if (valuebb8 != 0)
                    {
                        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
                        self->unkbb8 = 0;
                    }

                    break;
            }
        }
    }

    if ((value2 & 0xFF) == 5)
    {
        Battle2E52C0Object2* target2 = (Battle2E52C0Object2*)self->unk2ef0;

        if (target2 != 0)
        {
            bool result2 = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ef6, self->unk2ef4, self->unk2ef8);

            if (result2)
            {
                target2->unk3a9 = 1;
                target2->unk360 = 0x3D124925;
            }

            self->unk2ef0 = 0;
            self->unk2ef6 = -1;
            self->unk2ef4 = -1;
            self->unk2ef8 = -1;
        }
    }

    func_00276C80(self, value, value2);
}

void func_0027A6A0(void* object0);

float func_002AEF40(void* object0);

float func_002628E0(void* object0, void* object1, s32 value2);

void func_002E54A0(BattleClass161350* self)
{
    if (self->unk544_bits.bit5 != 0)
    {
        func_0027A6A0(self);

        if (!(D_1B6468->unk68->unk02 & 0x13) && self->unkcd1 != 0 && self->unkcdf == 80 && !(func_002AEF40(&self->part_set) < 300.0f))
        {
            self->unkcd1 = 0;
            self->unkcda = 0;
            void* valuebb8 = (void*)(s32)self->unkbb8;

            if (valuebb8 != 0)
            {
                func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
                self->unkbb8 = 0;
            }
        }
    }
}

struct Battle2E5560Object
{
    s32 unk00;
    u8 unk04[0x2EBC];
    s32 unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    s32 unk2ecc;
    s16 unk2ed0;
    s16 unk2ed2;
    s32 unk2ed4;
    s32 unk2ed8;
    s16 unk2edc;
    s16 unk2ede;
    s32 unk2ee0;
    s32 unk2ee4;
    s16 unk2ee8;
    s16 unk2eea;
    s32 unk2eec;
    u8 unk2ef0[0xC];
    s32 unk2efc;
};

void func_0027AE10(void* object0);

extern u8 D_161350[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002E5560(Battle2E5560Object* self)
{
    func_0027AE10(self);
    self->unk00 = (s32)D_161350;
    self->unk2ec0 = 0;
    self->unk2ec4 = -1;
    self->unk2ec6 = -1;
    self->unk2ec8 = -1;
    self->unk2ecc = 0;
    self->unk2ed0 = -1;
    self->unk2ed2 = -1;
    self->unk2ed4 = -1;
    self->unk2ed8 = 0;
    self->unk2edc = -1;
    self->unk2ede = -1;
    self->unk2ee0 = -1;
    self->unk2ee4 = 0;
    self->unk2ee8 = -1;
    self->unk2eea = -1;
    self->unk2eec = -1;
    self->unk2efc = 0;
    return self;
}

void func_002AE3F0(void* object0);

extern u8 D_3E0E90[];

s32 func_00473940(void* object0, void* object1);

extern u8 D_3E0EA0[];

void func_002E55E0(BattleClass161470* self)
{
    func_002AE3F0(self);
    void* value50 = (void*)self->model;
    self->unk460 = func_00473940(value50, D_3E0E90);
    self->unk464 = func_00473940(value50, D_3E0EA0);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E5640);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E5850);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E5D70);

class Battle2E5E60Object;

struct Battle2E5E60Object2
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1D4];
    Battle2E5E60Object* unk480;
};

struct Battle2E5E60ObjectBase
{
    u8 unk00[0xC];
};

class Battle2E5E60Object : public Battle2E5E60ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_161470[];
extern u8 D_161494[];
extern u8 D_16F580[];
extern u8 D_16F5A4[];

void func_003B5F70(void* object0, s32 value1);

void func_002AEB40(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002E5E60(Battle2E5E60Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_161470;
        self->unk2a8 = (s32)D_161494;
        Battle2E5E60Object* target = self->unk480;

        if (target != 0)
        {
            target->func_slot08(1);
        }

        self->unk480 = 0;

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

struct Battle2E5F20Object;

struct Battle2E5F20Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002E5F20(BattleClass161350* self)
{
    self->unkcd1 = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 6)
    {
        Battle2E5F20Object* target = (Battle2E5F20Object*)self->unk2ec0;

        if (target != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                target->unk3a9 = 1;
                target->unk360 = 0x3D124925;
            }

            self->unk2ec0 = 0;
            self->unk2ec6 = -1;
            self->unk2ec4 = -1;
            self->unk2ec8 = -1;
        }
    }
    else
    {
        self->unk2ec0 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E5FF0);

struct Battle2E6500Object
{
    u8 unk00[0x1A4];
    float unk1a4;
    float unk1a8;
    u8 unk1ac;
    s8 unk1ad;
};

void func_002E6500(Battle2E6500Object* self)
{
    if (self->unk1a4 == 0.0f && self->unk1ac == 0)
    {
        self->unk1a8 = 20.0f;
        self->unk1ad = 1;
    }

    self->unk1a4 += g_frame_ticks;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E6550);

struct Battle2E6A00Object3;
struct Battle2E6A00Object;

struct Battle2E6A00Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x68];
    s32 unkd8;
    u8 unkdc[0x4];
    float unke0;
    u8 unke4[0xC];
    u8 unkf0[52];
    Battle2E6A00Object3* unk124;
    u8 unk128[0xF8];
    u8 unk220[16];
    FieldVec4A unk230[1];
};

struct Battle2E6A00Object3
{
    Battle2E6A00Object* unk00[1];
};

struct Battle2E6A00Object
{
    u8 unk00[0x270];
    FieldVec4A unk270;
};

u8 func_003B3C00(void* object0, void* object1, s32 value2, s32 value3);

float func_003AD3C0(void* object0, void* object1, void* object2, s32 value3, void* object4, s32 value5, float value6, float value7);

s32 func_002E6A00(Battle2E6A00Object2* self, void* object, s32 value, s32 value2)
{
    if (!(func_003B3C00(self, object, value, value2) & 0xFF))
    {
        return 0;
    }

    FieldVec4A vector = self->unk60;
    vector.y -= 25.0f;
    float result = func_003AD3C0(&vector, self->unkf0, self->unk220, 0, 0, 1, 1300.0f, 100.0f);

    if (!(result < 0.0f))
    {
        self->unke0 = 0.02f * result;
        self->unkd8 = 0;
    }
    else
    {
        self->unke0 = 26.0f;
        self->unkd8 = 1;
    }

    for (s32 i = 0; i < 3; i++)
    {
        Battle2E6A00Object* target = self->unk124->unk00[i];

        if (target != 0)
        {
            self->unk230[i] = target->unk270;
        }
    }

    return 1;
}

/** @brief Destroy the object. */
BattleClass1614D0::~BattleClass1614D0()
{
}

struct Battle2E6BB0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0xC0];
    s8 unk1ac;
};

void func_00271160(void* object0);

void func_003B60D0(void* object0);

extern u8 D_16F5E0[];

extern u8 D_16F600[];
extern u8 D_1614D0[];
extern u8 D_1614F0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002E6BB0(Battle2E6BB0Object* self)
{
    func_00271160(self);
    func_003B60D0(self->unkd0);
    self->unk00 = (s32)D_16F5E0;
    self->unke8 = (s32)D_16F600;
    self->unk00 = (s32)D_1614D0;
    self->unke8 = (s32)D_1614F0;
    self->unk1ac = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E6C20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E71A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E78D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E8260);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E86C0);

struct Battle2E8990Object4
{
    u8 unk00[0x8];
};

class Battle2E8990Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, s32 value1, s32 value2, float value3);

    u8 unk04[0x1EC];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x617];
    s32 unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2E8990Object4 unkda4[1];
};

struct Battle2E8990Object
{
    s32 unk00;
};

struct Battle2E8990Object3
{
    u8 unk00[0x8];
};

s32 func_002777D0(void* object0, s32 value1);

void func_001F2520(void* object0, void* object1);

s32 func_001F24C0(void* object0, s32 value1);

float func_002628E0(void* object0, void* object1, s32 value2);

s32 func_003ACF40(void* object0, void* object1);

s32 func_00264A40(void* object0, s32 value1, void* object2, s32 value3, void* object4, s32 value5);

u32 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_002E8990(Battle2E8990Object2* self)
{
    Battle2E8990Object3 data;

    switch (self->unk570)
    {
        case 0:
            self->unkcd1 = 1;
            self->func_slot20(func_002777D0(self, self->unkcdf) * 8 + 0xB8, 0, 0, 0.0f);
            self->unk570++;
            Battle2E8990Object* target = (Battle2E8990Object*)&self->unkda4[func_002777D0(self, self->unkcdf)];
            void* state = (void*)target->unk00;
            func_001F2520(&data, state);
            func_001F2520(&data, (void*)func_001F24C0(&data, 0));
            void* valuebb82 = (void*)self->unkbb8;

            if (valuebb82 != 0)
            {
                func_002628E0(D_1B6468->unk18->unkb8, valuebb82, 3);
                self->unkbb8 = 0;
            }

            self->unkbb8 = func_003ACF40(self, (void*)func_001F24C0(&data, 6));
            func_00264A40(D_1B6468->unk18->unk68, self->unkcdf, self, self->unkb88, state, 0);
            break;
        default:
            if (func_002AEF10(self->unk1f0) != 0)
            {
                self->unkcd1 = 0;
                func_002A0720(self, 0);
                void* valuebb8 = (void*)self->unkbb8;

                if (valuebb8 != 0)
                {
                    func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
                    self->unkbb8 = 0;
                }
            }

            break;
    }
}

struct Battle2E8B00Object
{
    void* unk00;
};

struct Battle2E8B00Object3
{
    u8 unk00[0x8];
};

s32 func_002777D0(void* object0, s32 value1);

void func_001F2520(void* object0, void* object1);

s32 func_001F24C0(void* object0, s32 value1);

float func_002628E0(void* object0, void* object1, s32 value2);

s32 func_003ACF40(void* object0, void* object1);

float func_002AEF40(void* object0);

s32 func_00264A40(void* object0, s32 value1, void* object2, s32 value3, void* object4, s32 value5);

u32 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_002E8B00(BattleClass161530* self)
{
    Battle2E8B00Object3 data;

    switch (self->action_step)
    {
        case 0:
            self->unkcd1 = 1;
            self->func_slot20(func_002777D0(self, self->unkcdf) * 8 + 0xB8, 0, 0, 0.0f);
            self->action_step++;
            Battle2E8B00Object* target = (Battle2E8B00Object*)((s32)self + func_002777D0(self, self->unkcdf) * 8 + 0xDA4);
            func_001F2520(&data, target->unk00);
            func_001F2520(&data, (void*)func_001F24C0(&data, 0));
            void* valuebb8 = (void*)(s32)self->unkbb8;

            if (valuebb8 != 0)
            {
                func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
                self->unkbb8 = 0;
            }

            self->unkbb8 = (void*)func_003ACF40(self, (void*)func_001F24C0(&data, 3));
            return;
        case 1:
            if (func_002AEF40(&self->part_set) < 110.0f)
            {
                return;
            }

            self->action_step++;
            func_00264A40(D_1B6468->unk18->unk68, self->unkcdf, self, (s32)self->target, (void*)*(s32*)((u8*)self + 8 * func_002777D0(self, self->unkcdf) + 0xDA4), 0);
            return;
        default:
            if (func_002AEF10(&self->part_set) != 0)
            {
                self->unkcd1 = 0;
                func_002A0720(self, 0);
                void* valuebb82 = (void*)(s32)self->unkbb8;

                if (valuebb82 != 0)
                {
                    func_002628E0(D_1B6468->unk18->unkb8, valuebb82, 3);
                    self->unkbb8 = 0;
                }
            }

            break;
    }
}

struct Battle2E8CB0Object4
{
    u8 unk00[0x8];
};

class Battle2E8CB0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, s32 value1, s32 value2, float value3);

    u8 unk04[0x1EC];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x617];
    s32 unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2E8CB0Object4 unkda4[1];
};

struct Battle2E8CB0Object
{
    s32 unk00;
};

struct Battle2E8CB0Object3
{
    u8 unk00[0x8];
};

s32 func_002777D0(void* object0, s32 value1);

void func_001F2520(void* object0, void* object1);

s32 func_001F24C0(void* object0, s32 value1);

float func_002628E0(void* object0, void* object1, s32 value2);

s32 func_003ACF40(void* object0, void* object1);

s32 func_00264A40(void* object0, s32 value1, void* object2, s32 value3, void* object4, s32 value5);

u32 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_002E8CB0(Battle2E8CB0Object2* self)
{
    Battle2E8CB0Object3 data;

    switch (self->unk570)
    {
        case 0:
            self->unkcd1 = 1;
            self->func_slot20(func_002777D0(self, self->unkcdf) * 8 + 0xB8, 0, 0, 0.0f);
            self->unk570++;
            Battle2E8CB0Object* target = (Battle2E8CB0Object*)&self->unkda4[func_002777D0(self, self->unkcdf)];
            void* state = (void*)target->unk00;
            func_001F2520(&data, state);
            func_001F2520(&data, (void*)func_001F24C0(&data, 0));
            void* valuebb82 = (void*)self->unkbb8;

            if (valuebb82 != 0)
            {
                func_002628E0(D_1B6468->unk18->unkb8, valuebb82, 3);
                self->unkbb8 = 0;
            }

            self->unkbb8 = func_003ACF40(self, (void*)func_001F24C0(&data, 5));
            func_00264A40(D_1B6468->unk18->unk68, self->unkcdf, self, self->unkb88, state, 0);
            break;
        default:
            if (func_002AEF10(self->unk1f0) != 0)
            {
                self->unkcd1 = 0;
                func_002A0720(self, 0);
                void* valuebb8 = (void*)self->unkbb8;

                if (valuebb8 != 0)
                {
                    func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
                    self->unkbb8 = 0;
                }
            }

            break;
    }
}

struct Battle2E8E20Object
{
    u8 unk00[0xDA4];
    void* unkda4;
};

float func_002AEE70(void* object0, u8 value1);

float func_002AEF40(void* object0);

float func_002AEF70(void* object0, float value1);

float func_002A23E0(void* object0, void* object1, float value2);

s32 func_002777D0(void* object0, s32 value1);

s32 func_00264A40(void* object0, s32 value1, void* object2, s32 value3, void* object4, s32 value5);

s32 func_002647A0(s32 value0, void* object1);

void func_00264740(void* object0, s32 value1);

u32 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_002E8E20(BattleClass161530* self)
{
    switch (self->action_step)
    {
        case 0:
            self->unkcd1 = 1;
            self->func_slot20(80, 0, 0, 0.0f);
            func_002AEE70(&self->part_set, 0);
            self->action_step++;
            break;
        case 1:
            if (!(func_002AEF40(&self->part_set) < 41.0f))
            {
                func_002AEF70(&self->part_set, 72.0f);
                self->action_step++;
            }

            break;
        case 2:
            if (!(func_002AEF40(&self->part_set) < 82.0f))
            {
                func_002A23E0(self, self->target, 0.2f);
                self->action_step++;
                return;
            }

            break;
        case 3:
            if (!(func_002AEF40(&self->part_set) < 102.0f))
            {
                self->action_step++;
                func_002AEE70(&self->part_set, 1);
                Battle2E8E20Object* target = (Battle2E8E20Object*)((s32)self + func_002777D0(self, self->unkcdf) * 8);
                s32 result = func_00264A40(D_1B6468->unk18->unk68, self->unkcdf, self, (s32)self->target, target->unkda4, 0);

                if (result >= 0)
                {
                    self->unk571 = result;
                    return;
                }

                self->unk571 = 0xFF;
                return;
            }

            break;
        case 4:
            void* value571 = (void*)self->unk571;

            if ((s32)value571 != 0xFF)
            {
                if (func_002647A0((s32)D_1B6468->unk18->unk68, value571) != 0)
                {
                    func_00264740(D_1B6468->unk18->unk68, (s32)value571);
                    func_002AEE70(&self->part_set, 0);
                    self->action_step++;
                    return;
                }
            }
            else
            {
                func_002AEE70(&self->part_set, 0);
                self->action_step++;
                return;
            }

            break;
        default:
            if (func_002AEF10(&self->part_set) != 0)
            {
                self->unkcd1 = 0;
                func_002A0720(self, 0);
            }

            break;
    }
}

void* func_00278710(void* object0, s32 value1);

void func_002E9ED0(void* object0);

void func_002E9CA0(void* object0);

void func_002E8B00(void* object0);

void func_002E8CB0(void* object0);

void func_002E8990(void* object0);

void func_002EA1D0(void* object0);

void func_002E86C0(void* object0);

void func_002E8E20(void* object0);

void func_002E9080(BattleClass161530* self)
{
    if (self->unkcd0 == 0 || func_00278710(self, 0) == 0)
    {
        switch (self->unkcdf)
        {
            case 4:
                func_002E9ED0(self);
                return;
            case 0xB:
                func_002E9CA0(self);
                return;
            case 0xC:
                func_002E8B00(self);
                return;
            case 8:
                func_002E8CB0(self);
                return;
            case 0xF:
                func_002E8990(self);
                return;
            case 7:
                func_002EA1D0(self);
                return;
            case 0x11:
                func_002E86C0(self);
                return;
            default:
                func_002E8E20(self);
                break;
        }
    }
}

struct Battle2E9190Object;

struct Battle2E9190Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x1C];
    FieldVec4A unk70;
};

void* func_00278710(void* object0, s32 value1);

float func_002AEF40(void* object0);

void func_00275090(void* object0, s32 value1);

void func_00275000(void* object0);

u32 func_002AEF10(void* object0);

void func_002E9190(BattleClass161530* self)
{
    if (self->unkcd0 == 0 || func_00278710(self, 0) == 0)
    {
        switch (self->action_step)
        {
            case 0:
                if (!(func_002AEF40(&self->part_set) < 40.0f))
                {
                    func_00275090(self, 0);
                    self->action_step++;
                    Battle2E9190Object* target = (Battle2E9190Object*)self->unkde0;

                    if (target != 0)
                    {
                        FieldVec4A vector = target->unk70;
                        vector.z = 0.4f;
                        target->unk70 = vector;
                        lib_scene_set_hidden((LibEntryManager*)target->unk50, 1);
                        return;
                    }
                }

                break;
            case 1:
                Battle2E9190Object* target2 = (Battle2E9190Object*)self->unkde0;

                if (target2 != 0)
                {
                    lib_scene_set_hidden((LibEntryManager*)target2->unk50, 0);
                }

                self->action_step++;
                return;
            case 2:
                if (!(func_002AEF40(&self->part_set) < 52.0f))
                {
                    func_00275000(self);
                    self->action_step++;
                    return;
                }

                break;
            default:
                if (func_002AEF10(&self->part_set) != 0)
                {
                    self->func_slot28();
                }

                break;
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E92E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E94A0);

/** @brief Destroy the object. */
BattleClass1616E0::~BattleClass1616E0()
{
}

u8 func_00278710(s32 value0, s32 value1);

void func_002E9190(void* object0);

void func_002E94A0(void* object0);

void func_002E92E0(void* object0);

void func_00278330(void* object0);

void func_002E9870(BattleClass161530* self)
{
    u8 value561 = self->action;

    if (0 <= value561 && value561 < 6)
    {
        s32 result = func_00278710((s32)self, 4);

        if (result != 0)
        {
            self->unkcd0 = 1;
            return;
        }
    }

    switch (value561)
    {
        case 0xC:
            func_002E9190(self);
            return;
        case 2:
        case 8:
        case 0xD:
            func_002E94A0(self);
            return;
        case 6:
            func_002E92E0(self);
            return;
        default:
            func_00278330(self);
            return;
    }
}

struct Battle2E9950Object;

struct Battle2E9950Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x39];
    s8 unk39d;
    u8 unk39e[0xA];
    s8 unk3a8;
    s8 unk3a9;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002E9950(BattleClass161530* self, u8 value)
{
    self->unkcd1 = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        Battle2E9950Object* target = (Battle2E9950Object*)self->unk2ec0;

        if (target != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                if (value == 0)
                {
                    target->unk39d = 1;
                    target->unk3a8 = 1;
                }
                else
                {
                    target->unk3a9 = 1;
                    target->unk360 = 0x3D888889;
                }
            }

            self->unk2ec0 = 0;
            self->unk2ec6 = -1;
            self->unk2ec4 = -1;
            self->unk2ec8 = -1;
        }
    }
    else
    {
        self->unk2ec0 = 0;
    }
}

struct Battle2E9A40Object;
struct Battle2E9A40Object2;

struct Battle2E9A40Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle2E9A40Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

void func_002E9950(void* object0, u8 value1);

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_00276C80(void* object0, s32 value1, s32 value2);

void func_002E9A40(BattleClass161530* self, s32 value, s32 value2)
{
    if (self->unkcd1 != 0)
    {
        s32 state = value & 0xFF;

        if (state == 6 || state == 7 || state == 0x10)
        {
            switch (self->unkcdf)
            {
                case 4:
                    func_002E9950(self, 0);
                    break;
                case 0x11:
                    func_002E9950(self, 1);
                    break;
                default:
                    self->unkcd1 = 0;
                    void* valuebb8 = (void*)(s32)self->unkbb8;

                    if (valuebb8 != 0)
                    {
                        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
                        self->unkbb8 = 0;
                    }

                    break;
            }
        }
    }
    else if ((value2 & 0xFF) == 5 && D_1B6468->unk68->unk01 <= 5)
    {
        Battle2E9A40Object* target = (Battle2E9A40Object*)self->unk2efc;

        if (target != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2f02, self->unk2f00, self->unk2f04);

            if (result != 0)
            {
                target->unk3a9 = 1;
                target->unk360 = 0x3D124925;
            }

            self->unk2efc = 0;
            self->unk2f02 = -1;
            self->unk2f00 = -1;
            self->unk2f04 = -1;
        }

        Battle2E9A40Object2* target2 = (Battle2E9A40Object2*)self->unk2ef0;

        if (target2 != 0)
        {
            bool result2 = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ef6, self->unk2ef4, self->unk2ef8);

            if (result2 != 0)
            {
                target2->unk3a9 = 1;
                target2->unk360 = 0x3D124925;
            }

            self->unk2ef0 = 0;
            self->unk2ef6 = -1;
            self->unk2ef4 = -1;
            self->unk2ef8 = -1;
        }
    }

    func_00276C80(self, value, value2);
}

struct Battle2E9C20Object
{
    s32 unk00;
    u8 unk04[0x2EBC];
    s32 unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    s32 unk2ecc;
    s16 unk2ed0;
    s16 unk2ed2;
    s32 unk2ed4;
    s32 unk2ed8;
    s16 unk2edc;
    s16 unk2ede;
    s32 unk2ee0;
    s32 unk2ee4;
    s16 unk2ee8;
    s16 unk2eea;
    s32 unk2eec;
    s32 unk2ef0;
    u8 unk2ef4[0x8];
    s32 unk2efc;
};

void func_0027AE10(void* object0);

extern u8 D_161530[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002E9C20(Battle2E9C20Object* self)
{
    func_0027AE10(self);
    self->unk00 = (s32)D_161530;
    self->unk2ec0 = 0;
    self->unk2ec4 = -1;
    self->unk2ec6 = -1;
    self->unk2ec8 = -1;
    self->unk2ecc = 0;
    self->unk2ed0 = -1;
    self->unk2ed2 = -1;
    self->unk2ed4 = -1;
    self->unk2ed8 = 0;
    self->unk2edc = -1;
    self->unk2ede = -1;
    self->unk2ee0 = -1;
    self->unk2ee4 = 0;
    self->unk2ee8 = -1;
    self->unk2eea = -1;
    self->unk2eec = -1;
    self->unk2ef0 = 0;
    self->unk2efc = 0;
    return self;
}

struct Battle2E9CA0Object3
{
    u8 unk00[0x8];
};

class Battle2E9CA0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, s32 value1, s32 value2, float value3);

    u8 unk04[0x1EC];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x616];
    s32 unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2E9CA0Object3 unkda4[1];
};

struct Battle2E9CA0Object
{
    void* unk00;
};

s32 func_002777D0(void* object0, s32 value1);

float func_002AEF40(void* object0);

s32 func_00264A40(void* object0, s32 value1, void* object2, s32 value3, void* object4, s32 value5);

u8 func_002AEEA0(void* object0, void* object1);

float func_002AEE70(void* object0, u8 value1);

s32 func_002647A0(s32 value0, void* object1);

void func_00264740(void* object0, s32 value1);

u32 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

float func_002628E0(void* object0, void* object1, s32 value2);

void func_002E9CA0(Battle2E9CA0Object2* self)
{
    float scale;

    switch (self->unk570)
    {
        case 0:
            self->unkcd1 = 1;
            self->func_slot20(func_002777D0(self, self->unkcdf) * 8 + 0xB8, 0, 0, 0.0f);
            self->unk570++;
            break;
        case 1:
            if (!(func_002AEF40(self->unk1f0) < 97.0f))
            {
                self->unk570++;
                Battle2E9CA0Object* target = (Battle2E9CA0Object*)&self->unkda4[func_002777D0(self, self->unkcdf)];
                s32 result = func_00264A40(D_1B6468->unk18->unk68, self->unkcdf, self, self->unkb88, target->unk00, 0);

                if (result >= 0)
                {
                    self->unk571 = result;
                    return;
                }

                self->unk571 = 0xFF;
            }

            break;
        case 2:
            func_002AEEA0(self->unk1f0, &scale);

            if (!(scale < 3.0f))
            {
                func_002AEE70(self->unk1f0, 1);
                self->unk570++;
                return;
            }

            break;
        case 3:
            void* value571 = (void*)self->unk571;

            if ((s32)value571 != 0xFF)
            {
                if (func_002647A0((s32)D_1B6468->unk18->unk68, value571) != 0)
                {
                    func_00264740(D_1B6468->unk18->unk68, (s32)value571);
                    func_002AEE70(self->unk1f0, 0);
                    self->unk570++;
                    return;
                }
            }
            else
            {
                func_002AEE70(self->unk1f0, 0);
                self->unk570++;
                return;
            }

            break;
        default:
            if (func_002AEF10(self->unk1f0) != 0)
            {
                self->unkcd1 = 0;
                func_002A0720(self, 0);
                void* valuebb8 = (void*)self->unkbb8;

                if (valuebb8 != 0)
                {
                    func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
                    self->unkbb8 = 0;
                }
            }

            break;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002E9ED0);

s32 func_002777D0(void* object0, s32 value1);

float func_002AEF40(void* object0);

s32 func_00264A40(void* object0, s32 value1, void* object2, s32 value3, void* object4, s32 value5);

u32 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_002EA1D0(BattleClass161530* self)
{
    switch (self->action_step)
    {
        case 0:
            self->unkcd1 = 1;
            self->func_slot20(func_002777D0(self, self->unkcdf) * 8 + 0xB8, 0, 0, 0.0f);
            self->action_step++;
            break;
        case 1:
            if (!(func_002AEF40(&self->part_set) < 90.0f))
            {
                func_00264A40(D_1B6468->unk18->unk68, self->unkcdf, self, (s32)self->target, (void*)*(s32*)((u8*)self + 8 * func_002777D0(self, self->unkcdf) + 0xDA4), 0);
                self->action_step++;
            }

            break;
        default:
            if (func_002AEF10(&self->part_set) != 0)
            {
                self->unkcd1 = 0;
                func_002A0720(self, 0);
            }

            break;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002EA2E0);

struct Battle2EA580Object
{
    u8 unk00[0x510];
    float unk510;
};

u8 func_003C90A0(void* object0, void* object1, s32 value2);

s32 func_002EA580(Battle2EA580Object* self, void* object, s32 value)
{
    if (!(func_003C90A0(self, object, value) & 0xFF))
    {
        return 0;
    }

    self->unk510 = 5.0f;
    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002EA5D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002EAB50);

struct Battle2EB120Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[168];
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x1C0];
    FieldVec4A unk460;
};

float func_002AEE70(void* object0, u8 value1);

void func_003C9A30(void* object0, s32 value1, void* object2, float value3);

void func_003C8990(void* object0, s32 value1, void* object2, void* object3);

void func_002EB120(Battle2EB120Object* self, s32 value, void* object, void* object2)
{
    func_002AEE70(self->unk1f0, 0);
    func_003C9A30(&self->unk460, 0, 0, 0.0f);
    FieldVec4A vector;
    clear_vector((LibVector4*)&vector);
    self->unk460 = vector;
    self->unk298 = 1;
    self->unk29c = 0;
    func_003C8990(self, value, object, object2);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002EB1B0);

struct Battle2EB320Object;
struct Battle2EB320Object2;
struct Battle2EB320Object3;

struct Battle2EB320Object
{
    u8 unk00[0x1FA];
    s8 unk1fa;
};

struct Battle2EB320Object2
{
    u8 unk00[0x1DD];
    s8 unk1dd;
};

struct Battle2EB320Object3
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002EB320(BattleClass1617D0* self)
{
    self->unkcd1 = 0;
    Battle2EB320Object* target = (Battle2EB320Object*)self->unkbb8;

    if (target != 0)
    {
        target->unk1fa = 1;
    }

    Battle2EB320Object* target2 = (Battle2EB320Object*)self->unkbb8;

    if (target2 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, target2, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        Battle2EB320Object2* target3 = (Battle2EB320Object2*)self->unk2ec0;

        if (target3 != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                target3->unk1dd = 1;
            }

            self->unk2ec0 = 0;
            self->unk2ec6 = -1;
            self->unk2ec4 = -1;
            self->unk2ec8 = -1;
        }
    }
    else
    {
        self->unk2ec0 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        Battle2EB320Object3* target4 = (Battle2EB320Object3*)self->unk2ed8;

        if (target4 != 0)
        {
            bool result2 = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ede, self->unk2edc, self->unk2ee0);

            if (result2 != 0)
            {
                target4->unk3a9 = 1;
                target4->unk360 = 0x3D124925;
            }

            self->unk2ed8 = 0;
            self->unk2ede = -1;
            self->unk2edc = -1;
            self->unk2ee0 = -1;
        }
    }
    else
    {
        self->unk2ed8 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002EB470);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002EC680);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002ECF30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002ED490);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002ED8F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002EDAA0);

void* func_00278710(void* object0, s32 value1);

void func_002EF010(void* object0);

void func_002EEC10(void* object0);

void func_002EC680(void* object0);

void func_002ECF30(void* object0);

void func_002EE2E0(void* object0);

void func_002EB470(s32 value0);

void func_002ED490(void* object0);

void func_002EAB50(void* object0);

void func_002EE910(void* object0);

void func_002EF230(void* object0);

void func_002EDE00(BattleClass1617D0* self)
{
    if (self->unkcd0 == 0 || func_00278710(self, 0) == 0)
    {
        switch (self->unkcdf)
        {
            case 0x76:
                func_002EF010(self);
                return;
            case 0x77:
                func_002EEC10(self);
                return;
            case 120:
                func_002EC680(self);
                return;
            case 0x79:
                func_002ECF30(self);
                return;
            case 0x7A:
                func_002EE2E0(self);
                return;
            case 0x7B:
                func_002EB470((s32)self);
                return;
            case 0x7C:
                func_002ED490(self);
                return;
            case 0x7D:
                func_002EAB50(self);
                return;
            case 0x7E:
                func_002EE910(self);
                return;
            case 0x7F:
                func_002EF230(self);
                break;
        }
    }
}

struct Battle2EDF00Object;

struct Battle2EDF00Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[368];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

float func_002AEF40(void* object0);

void func_002EDF00(BattleClass1617D0* self, float amount)
{
    self->unkcd1 = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        Battle2EDF00Object* target = (Battle2EDF00Object*)self->unk2ec0;

        if (target != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                if (!(amount < 0.0f))
                {
                    if (func_002AEF40(target->unk1f0) < amount)
                    {
                        target->unk3a9 = 1;
                        target->unk360 = 0x3D124925;
                    }
                }
                else
                {
                    target->unk3a9 = 1;
                    target->unk360 = 0x3D124925;
                }
            }

            self->unk2ec0 = 0;
            self->unk2ec6 = -1;
            self->unk2ec4 = -1;
            self->unk2ec8 = -1;
        }
    }
    else
    {
        self->unk2ec0 = 0;
    }
}

void func_002EEB40(void* object0);

void func_002EDF00(void* object0, float value1);

void func_002EE210(void* object0);

void func_002EB320(void* object0);

void func_00276C80(void* object0, s32 value1, s32 value2);

void func_002EE020(BattleClass1617D0* value, s32 value2, s32 value3)
{
    if (value->unkcd1 != 0 && ((u32)((value2 & 0xFF) - 6) <= 1 || (value2 & 0xFF) == 0x10 || (value->unkcd7 != 0 && (value2 & 0xFF) == 0xFF)))
    {
        switch (value->unkcdf)
        {
            case 0x77:
                func_002EEB40(value);
                break;
            case 0x79:
                func_002EDF00(value, 77.0f);
                break;
            case 0x7A:
                func_002EE210(value);
                break;
            case 0x7B:
                func_002EB320(value);
                break;
            case 0x7E:
                func_002EDF00(value, 50.0f);
                break;
            default:
                func_002EDF00(value, -1.0f);
                break;
        }
    }

    func_00276C80(value, value2, value3);
}

void func_002EE150(u8* object, void* context)
{
    if (object[0xCD1] != 0) {
        if (object[0xCDF] == 0x7B) {
            func_002EB1B0(object, context);
        }
    }
}

struct Battle2EE190Object
{
    s32 unk00;
    u8 unk04[0x2EBC];
    s32 unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    s32 unk2ecc;
    s16 unk2ed0;
    s16 unk2ed2;
    s32 unk2ed4;
    s32 unk2ed8;
    s16 unk2edc;
    s16 unk2ede;
    s32 unk2ee0;
    s32 unk2ee4;
    s16 unk2ee8;
    s16 unk2eea;
    s32 unk2eec;
};

void func_0027AE10(void* object0);

extern u8 D_1617D0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002EE190(Battle2EE190Object* self)
{
    func_0027AE10(self);
    self->unk00 = (s32)D_1617D0;
    self->unk2ec0 = 0;
    self->unk2ec4 = -1;
    self->unk2ec6 = -1;
    self->unk2ec8 = -1;
    self->unk2ecc = 0;
    self->unk2ed0 = -1;
    self->unk2ed2 = -1;
    self->unk2ed4 = -1;
    self->unk2ed8 = 0;
    self->unk2edc = -1;
    self->unk2ede = -1;
    self->unk2ee0 = -1;
    self->unk2ee4 = 0;
    self->unk2ee8 = -1;
    self->unk2eea = -1;
    self->unk2eec = -1;
    return self;
}

struct Battle2EE210Object;

struct Battle2EE210Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002EE210(BattleClass1617D0* self)
{
    self->unkcd1 = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        Battle2EE210Object* target = (Battle2EE210Object*)self->unk2ec0;

        if (target != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                target->unk3a9 = 1;
                target->unk360 = 0x3D124925;
            }

            self->unk2ec0 = 0;
            self->unk2ec6 = -1;
            self->unk2ec4 = -1;
            self->unk2ec8 = -1;
        }
    }
    else
    {
        self->unk2ec0 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002EE2E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002EE910);

struct Battle2EEB40Object;

struct Battle2EEB40Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002EEB40(BattleClass1617D0* self)
{
    self->unkcd1 = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        Battle2EEB40Object* target = (Battle2EEB40Object*)self->unk2ec0;

        if (target != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                target->unk3a9 = 1;
                target->unk360 = 0x3D124925;
            }

            self->unk2ec0 = 0;
            self->unk2ec6 = -1;
            self->unk2ec4 = -1;
            self->unk2ec8 = -1;
        }
    }
    else
    {
        self->unk2ec0 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002EEC10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002EF010);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002EF230);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002DF7D0", func_002EF640);
