#include "include_asm.h"
#include "overlays/3454-00/text_002EF9F0.h"
#include "overlays/3454-00/battle_objects.h"
#include "overlays/3454-00/battle_data.h"
#include "main/resident_data.h"
#include "main/sound.h"
#include "overlays/lib/vector.h"
#include "overlays/3454-00/battle_checks.h"
#include "main/utility.h"
#include "overlays/lib/animation.h"

extern void func_003C86F0(void* object);

extern void func_003B3DF0(void* object);

extern void func_003C8A10(void);

extern void func_003C90D0(void* object);

extern void func_003C9360(void);

extern void func_002AE3F0(void* object);

extern u32 func_473390(u32 value, const void* data);

extern u32 func_473940(u32 value, const void* data);

extern const u8 D_3E1008[];
extern const u8 D_3E1018[];
extern const u8 D_3E1048[];

struct N57Owner600text_002EF9F0
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x5AC];
    u32 unk600;
};

struct N57Owner460text_002EF9F0
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x40C];
    u32 unk460;
};

struct ConstantByteSetterOwnertext_002EF9F0
{
    u8 unk00[0x39D];
    u8 unk39d;
};

struct ConditionalByteUpdate2FE0text_002EF9F0
{
    u8 unk00[0xB88];
    u32 comparison;
    u8 unkB8C[0x2454];
    u8 matchFlag;
    u8 updateFlag;
};

struct ConditionalByteUpdate3010text_002EF9F0
{
    u8 unk00[0xB88];
    u32 comparison;
    u8 unkB8C[0x2484];
    u8 matchFlag;
    u8 updateFlag;
};

struct ConditionalByteUpdate3020text_002EF9F0
{
    u8 unk00[0xB88];
    u32 comparison;
    u8 unkB8C[0x2494];
    u8 matchFlag;
    u8 updateFlag;
};

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002EF9F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002EFBA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002EFD20);

void func_002EFE00(void* receiver)
{
    N57Owner600text_002EF9F0* object = (N57Owner600text_002EF9F0*)receiver;
    func_002AE3F0(receiver);
    object->unk600 = func_473390(object->unk50, D_3E1008);
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

float func_002AEF70(void* object0, float value1);

void func_002EFE40(BattleClass161B30* self)
{
    self->unk2f20.release(0.1f);

    BattleEffect* target2 = self->unk2f2c.object;

    if (target2 != 0)
    {
        bool result2 = self->unk2f2c.is_registered();

        if (result2 != 0)
        {
            func_002AEF70(&target2->part_set, 333.0f);
            target2->unk3a9 = 1;
            target2->unk360 = 0.125f;
            target2->unk36f = 100;
        }

        self->unk2f2c.clear();
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002EFF40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F00B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F0510);

void func_002F09B0(void* receiver)
{
    N57Owner600text_002EF9F0* object = (N57Owner600text_002EF9F0*)receiver;
    func_002AE3F0(receiver);
    object->unk600 = func_473940(object->unk50, D_3E1018);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F09F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F0E00);

void func_002AE3F0(void* object0);

extern u8 D_3E1028[];

s32 func_00473940(void* object0, void* object1);

extern u8 D_3E1038[];

void func_002F1340(BattleClass161A40* self)
{
    func_002AE3F0(self);
    void* value50 = (void*)self->model;
    self->unk510 = (void*)func_00473940(value50, D_3E1028);
    self->unk514 = func_00473940(value50, D_3E1038);
}

struct Battle2F13A0Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[168];
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x1C0];
    FieldVec4A unk460;
    u8 unk470[0x88];
    s8 unk4f8;
};

float func_002AEF40(void* object0);

float func_002AEE70(void* object0, u8 value1);

float func_002AEF70(void* object0, float value1);

void func_002F13A0(Battle2F13A0Object* self)
{
    self->unk4f8 = 0;

    if (func_002AEF40(self->unk1f0) <= 95.0f)
    {
        func_002AEE70(self->unk1f0, 0);
        func_002AEF70(self->unk1f0, 95.0f);
        self->unk298 = 1;
        self->unk29c = 0;
        FieldVec4A vector;
        clear_vector((LibVector4*)&vector);
        self->unk460 = vector;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F1420);

void func_002F18C0(void* receiver)
{
    N57Owner460text_002EF9F0* object = (N57Owner460text_002EF9F0*)receiver;
    func_002AE3F0(receiver);
    object->unk460 = func_473390(object->unk50, D_3E1048);
}

struct Battle2F1900Object3
{
    u8 unk00[0x8];
};

class Battle2F1900Object2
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
    void* unkb88;
    u8 unkb8c[0x145];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2F1900Object3 unkda4[1];
};

struct Battle2F1900Object
{
    void* unk00;
};

float func_002AEE70(void* object0, u8 value1);

float func_002AEF40(void* object0);

float func_002A23E0(void* object0, void* object1, float value2);

u8 func_002AEEA0(void* object0, void* object1);

s32 func_002777D0(void* object0, s32 value1);

s32 func_00264A40(void* object0, s32 value1, void* object2, s32 value3, void* object4, s32 value5);

s32 func_002647A0(s32 value0, void* object1);

void func_00264740(void* object0, s32 value1);

u8 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_002F1900(Battle2F1900Object2* self)
{
    s32 state;

    switch (self->unk570)
    {
        case 0:
            self->unkcd1 = 1;
            self->func_slot20(80, 0, 0, 0.0f);
            func_002AEE70(self->unk1f0, 0);
            self->unk570++;
            break;
        case 1:
            if (!(func_002AEF40(self->unk1f0) < 59.0f))
            {
                func_002A23E0(self, self->unkb88, 0.2f);
                self->unk570++;
            }

            break;
        case 2:
            if (func_002AEEA0(self->unk1f0, &state))
            {
                self->unk570++;
                func_002AEE70(self->unk1f0, 1);
                Battle2F1900Object* target = (Battle2F1900Object*)&self->unkda4[func_002777D0(self, self->unkcdf)];
                s32 result = func_00264A40(D_1B6468->unk18->unk68, self->unkcdf, self, (s32)self->unkb88, target->unk00, 0);

                if (result >= 0)
                {
                    self->unk571 = result;
                    return;
                }

                self->unk571 = 0xFF;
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
            if (func_002AEF10(self->unk1f0))
            {
                self->unkcd1 = 0;
                func_002A0720(self, 0);
            }

            break;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F1B10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F1CE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F21C0);

u8 func_00278710(void* object0, s32 value1);

void func_00275350(void* object0, float value1, float value2);

void func_002F1B10(void* object0);

void func_002F21C0(void* object0);

void func_002F1CE0(void* object0);

void func_00278330(void* object0);

void func_002F2600(BattleClass161B30* self)
{
    u8 value561 = self->action;

    if (0 <= value561 && value561 <= 5 && func_00278710(self, 4) != 0)
    {
        self->unkcd0 = 1;
        return;
    }

    switch (value561)
    {
        case 0xC:
            func_00275350(self, 16.0f, 18.0f);
            break;
        case 0xD:
            func_002F1B10(self);
            break;
        case 2:
            func_002F21C0(self);
            break;
        case 8:
            func_002F1CE0(self);
            break;
    }

    func_00278330(self);
}

u8 func_00278710(void* object0, s32 value1);

void func_002EF640(void* object0);

void func_002F3850(void* object0);

void func_002F3190(void* object0);

void func_002F0E00(void* object0);

void func_002F0510(void* object0);

void func_002F1900(void* object0);

void func_002F26E0(BattleClass161B30* self)
{
    if (self->unkcd0 == 0 || !func_00278710(self, 0))
    {
        switch (self->unkcdf)
        {
            case 0x6B:
                func_002EF640(self);
                return;
            case 0x6C:
                func_002F3850(self);
                return;
            case 0x6D:
                func_002F3190(self);
                return;
            case 110:
                func_002F0E00(self);
                return;
            case 0x6F:
                func_002F0510(self);
                return;
            default:
                func_002F1900(self);
                break;
        }
    }
}

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002EFE40(void* object0);

void func_002F27B0(BattleClass161B30* self)
{
    self->unkcd1 = 0;
    self->unkcda = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    self->unk2f08.release(0.035714287f);

    self->unk2f14.release(0.083333336f);

    func_002EFE40(self);
}

struct Battle2F28D0Object2;

struct Battle2F28D0Object3
{
    Battle2F28D0Object2* unk00;
    s16 unk04;
    s16 unk06;
    s32 unk08;
};

struct Battle2F28D0Object : public BattlePlayerActor
{
    Battle2F28D0Object3 unk2ec0[1];
};

struct Battle2F28D0Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x41];
    s8 unk3a5;
    s8 unk3a6;
    s8 unk3a7;
    u8 unk3a8[0x1];
    s8 unk3a9;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002F28D0(Battle2F28D0Object* self, s32 value)
{
    self->unkcd1 = 0;
    void* valuebb8 = self->unkbb8;
    Battle2F28D0Object* self2 = self;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self2->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        for (s32 i = 0; i < value; i++)
        {
            Battle2F28D0Object2* target = self2->unk2ec0[i].unk00;

            if (target != 0)
            {
                bool result = func_00243D50(D_1B6468->unk18->unkb4, self2->unk2ec0[i].unk06, self2->unk2ec0[i].unk04, self2->unk2ec0[i].unk08);

                if (result)
                {
                    target->unk3a5 = 0;
                    target->unk3a6 = 0;
                    target->unk3a7 = 0;
                    target->unk3a9 = 1;
                    target->unk360 = 0x3D124925;
                }

                self2->unk2ec0[i].unk00 = 0;
                self2->unk2ec0[i].unk06 = -1;
                self2->unk2ec0[i].unk04 = -1;
                self2->unk2ec0[i].unk08 = -1;
            }
        }
    }
    else
    {
        s32 state = 0;

        while (state < value)
        {
            self2->unk2ec0[state].unk00 = 0;
            state++;
        }
    }
}

struct Battle2F2A70Object2;

struct Battle2F2A70Object2
{
    u8 unk00[0x1F0];
    u8 unk1f0[168];
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x1C0];
    FieldVec4A unk460;
    u8 unk470[0x88];
    s8 unk4f8;
};

void func_002F28D0(void* object0, s32 value1);

void func_002EFF40(void* object0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

float func_002AEF40(void* object0);

float func_002AEE70(void* object0, u8 value1);

float func_002AEF70(void* object0, float value1);

void func_00276C80(void* object0, s32 value1, s32 value2);

void func_002F2A70(BattleClass161B30* self, s32 value, s32 value2)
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
                case 0x6D:
                    func_002F28D0(self, 2);
                    break;
                case 0x6F:
                    func_002EFF40(self);
                    break;
                default:
                    func_002F28D0(self, 1);
                    break;
            }
        }
    }
    else if ((value2 & 0xFF) == 5 && D_1B6468->unk68->unk01 <= 5)
    {
        self->unk2ef0.release(0.06666667f);

        Battle2F2A70Object2* target2 = (Battle2F2A70Object2*)self->unk2efc;

        if (target2 != 0)
        {
            bool result2 = func_00243D50(D_1B6468->unk18->unkb4, self->unk2f02, self->unk2f00, self->unk2f04);

            if (result2)
            {
                target2->unk4f8 = 0;

                if (func_002AEF40(target2->unk1f0) <= 95.0f)
                {
                    func_002AEE70(target2->unk1f0, 0);
                    func_002AEF70(target2->unk1f0, 95.0f);
                    target2->unk298 = 1;
                    target2->unk29c = 0;
                    FieldVec4A vector;
                    clear_vector((LibVector4*)&vector);
                    target2->unk460 = vector;
                }
            }

            self->unk2efc = 0;
            self->unk2f02 = -1;
            self->unk2f00 = -1;
            self->unk2f04 = -1;
        }
    }

    func_00276C80(self, value, value2);
}

struct Battle2F2C80Object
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
    u8 unk2f00[0x8];
    s32 unk2f08;
    u8 unk2f0c[0x8];
    s32 unk2f14;
    u8 unk2f18[0x8];
    s32 unk2f20;
    u8 unk2f24[0x8];
    s32 unk2f2c;
};

void func_0027AE10(void* object0);

extern u8 D_161B30[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002F2C80(Battle2F2C80Object* self)
{
    func_0027AE10(self);
    self->unk00 = (s32)D_161B30;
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
    self->unk2f08 = 0;
    self->unk2f14 = 0;
    self->unk2f20 = 0;
    self->unk2f2c = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F2D10);

void func_002AE3F0(void* object0);

extern u8 D_3E1058[];

s32 func_00473940(void* object0, void* object1);

extern u8 D_3E1068[];

void func_002F2E10(BattleClass161C50* self)
{
    func_002AE3F0(self);
    void* value50 = (void*)self->model;
    self->unk460 = func_00473940(value50, D_3E1058);
    self->unk464 = (void*)func_00473940(value50, D_3E1068);
}

float func_002928D0(void* object0, void* object1, s32 value2, s32 value3);

void func_002AED60(void* object0, u8 value1);

float func_002AED00(void* object0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002F2E70(BattleClass161B30* self, float amount)
{
    FieldVec4A vector = self->unk2f50;
    vector.y = 0.0f;
    vector.x *= amount;
    vector.z *= amount;
    func_002928D0(self, &vector, 0, 1);
    func_002AED60(&self->part_set, 0);
    func_002AED00(&self->part_set);
    BattleEffect* target = self->unk2ecc.object;

    if (target != 0)
    {
        bool result = self->unk2ecc.is_registered();

        if (result != 0)
        {
            target->unk3a5 = 0;
            target->unk3a6 = 0;
            target->unk3a7 = 0;
            func_002AED60(&target->part_set, 0);
            func_002AED00(&target->part_set);
        }

        self->unk2ecc.clear();
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F2F50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F3190);

/** @brief Destroy the object. */
BattleClass161C50::~BattleClass161C50()
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F3850);

struct Battle2F3F10Object
{
    s32 unk00;
};

extern u8 D_15FA70[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002F3F10(Battle2F3F10Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15FA70;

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

/** @brief Destroy the object. */
BattleClass15FA90::~BattleClass15FA90()
{
}

/** @brief Destroy the object. */
BattleClass15FAF0::~BattleClass15FAF0()
{
}

/** @brief Destroy the object. */
BattleClass15FC70::~BattleClass15FC70()
{
}

/** @brief Destroy the object. */
BattleClass15FDD0::~BattleClass15FDD0()
{
}

void func_002F41A0(void* object)
{
}

void func_002F41B0(void* object)
{
}

void func_002F41C0(void* object)
{
}

/** Store 0x1 at receiver offset 0x39D. */
void func_002F41D0(ConstantByteSetterOwnertext_002EF9F0* self)
{
    self->unk39d = 0x1;
}

/** @brief Destroy the object. */
BattleClass160210::~BattleClass160210()
{
}

/** @brief Destroy the object. */
BattleClass160280::~BattleClass160280()
{
}

/** @brief Destroy the object. */
BattleClass160350::~BattleClass160350()
{
}

/** @brief Destroy the object. */
BattleClass1604D0::~BattleClass1604D0()
{
}

struct Battle2F4470Object
{
    u8 unk00[0x290];
    u8 unk290[1];
};

void func_003B3DF0(void* object0);

void func_003C8A10(void* object0);

void func_003C86F0(void* object0);

void func_002F4470(Battle2F4470Object* self)
{
    func_003B3DF0(((Battle2F4470Object*)self)->unk290);
    func_003C8A10(self);
    func_003C86F0(self);
}

/** Run the paired update helpers in order. */
void func_002F44B0(void* object)
{
    func_003C8A10();
    func_003C86F0(object);
}

class Battle2F44E0Object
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

    u8 unk04[0x520];
    s8 unk524;
};

void func_002F44E0(Battle2F44E0Object* self, s32 value, s32 value2)
{
    self->func_slot88(value2);
    self->unk524 = 1;
}

class Battle2F4520Object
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

void func_002F4520(Battle2F4520Object* self, s32 value, s32 value2)
{
    self->func_slot88(value2);
}

void operator delete(void* object);

BattleClass1605C0::~BattleClass1605C0()
{
}

struct Battle2F4640Object
{
    u8 unk00[0xD0];
    u8 unkd0[1];
};

void func_003B3DF0(void* object0);

void func_003C9360(void* object0);

void func_003C90D0(void* object0);

void func_002F4640(Battle2F4640Object* self)
{
    func_003B3DF0(((Battle2F4640Object*)self)->unkd0);
    func_003C9360(self);
    func_003C90D0(self);
}

/** Run the paired update helpers in order. */
void func_002F4680(void* object)
{
    func_003C9360();
    func_003C90D0(object);
}

class Battle2F46B0Object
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

void func_002F46B0(Battle2F46B0Object* self, s32 value, s32 value2)
{
    self->func_slot84(value2);
}

class Battle2F46E0Object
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

void func_002F46E0(Battle2F46E0Object* self, s32 value, s32 value2)
{
    self->func_slot84(value2);
}

/** @brief Destroy the object. */
BattleClass1607B0::~BattleClass1607B0()
{
}

/** @brief Destroy the object. */
BattleClass160AA0::~BattleClass160AA0()
{
}

class Battle2F4860Object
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

void func_002F4860(Battle2F4860Object* self, s32 value, s32 value2)
{
    self->func_slot88(value2);
}

/** @brief Destroy the object. */
BattleClass160CC0::~BattleClass160CC0()
{
}

struct Battle2F48F0Object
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

void func_002F48F0(Battle2F48F0Object* self, void* object, void* object2, void* object3)
{
    func_00298760(self->unk338, object3, object2, self->unk358, self->unk35c, object, self->unk394 * self->unk390, 0, 0);
}

/** @brief Destroy the object. */
BattleClass160EC0::~BattleClass160EC0()
{
}

/** @brief Destroy the object. */
BattleClass160F30::~BattleClass160F30()
{
}

/** @brief Destroy the object. */
BattleClass160FA0::~BattleClass160FA0()
{
}

/** @brief Destroy the object. */
BattleClass161070::~BattleClass161070()
{
}

/** @brief Destroy the object. */
BattleClass161190::~BattleClass161190()
{
}

/** @brief Destroy the object. */
BattleClass1611F0::~BattleClass1611F0()
{
}

/** @brief Destroy the object. */
BattleClass161260::~BattleClass161260()
{
}

void func_002F4E30(void* object)
{
}

void func_002F4E40(void* object)
{
}

/** @brief Destroy the object. */
BattleClass161350::~BattleClass161350()
{
}

/** @brief Destroy the object. */
BattleClass161530::~BattleClass161530()
{
}

/** @brief Destroy the object. */
BattleClass161650::~BattleClass161650()
{
}

/** @brief Destroy the object. */
BattleClass161740::~BattleClass161740()
{
}

/** @brief Destroy the object. */
BattleClass1617D0::~BattleClass1617D0()
{
}

/** @brief Destroy the object. */
BattleClass1618F0::~BattleClass1618F0()
{
}

/** @brief Destroy the object. */
BattleClass161960::~BattleClass161960()
{
}

/** @brief Destroy the object. */
BattleClass1619D0::~BattleClass1619D0()
{
}

/** @brief Destroy the object. */
BattleClass161A40::~BattleClass161A40()
{
}

void func_002F5480(void* object)
{
    func_003B3DF0((u8*)object + 0x290);
    func_003C86F0(object);
}

class Battle2F54B0Object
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

    u8 unk04[0x1EC];
    u8 unk1f0[168];
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x1C0];
    FieldVec4A unk460;
    u8 unk470[0x88];
    s8 unk4f8;
};

float func_002AEF40(void* object0);

float func_002AEE70(void* object0, u8 value1);

float func_002AEF70(void* object0, float value1);

void func_002F54B0(Battle2F54B0Object* self, s32 value, s32 value2)
{
    self->unk4f8 = 0;

    if (func_002AEF40(self->unk1f0) <= 95.0f)
    {
        func_002AEE70(self->unk1f0, 0);
        func_002AEF70(self->unk1f0, 95.0f);
        self->unk298 = 1;
        self->unk29c = 0;
        FieldVec4A vector;
        clear_vector((LibVector4*)&vector);
        self->unk460 = vector;
    }

    self->unk298 = 1;
    self->unk29c = 0;
    self->func_slot88(value2);
}

class Battle2F5560Object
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

    u8 unk04[0x1EC];
    u8 unk1f0[168];
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x1C0];
    FieldVec4A unk460;
    u8 unk470[0x88];
    s8 unk4f8;
};

float func_002AEF40(void* object0);

float func_002AEE70(void* object0, u8 value1);

float func_002AEF70(void* object0, float value1);

void func_002F5560(Battle2F5560Object* self, s32 value, s32 value2)
{
    self->unk4f8 = 0;

    if (func_002AEF40(self->unk1f0) <= 95.0f)
    {
        func_002AEE70(self->unk1f0, 0);
        func_002AEF70(self->unk1f0, 95.0f);
        self->unk298 = 1;
        self->unk29c = 0;
        FieldVec4A vector;
        clear_vector((LibVector4*)&vector);
        self->unk460 = vector;
    }

    self->unk298 = 1;
    self->unk29c = 0;
    self->func_slot88(value2);
}

struct Battle2F5610Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[168];
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x1C0];
    FieldVec4A unk460;
    u8 unk470[0x88];
    s8 unk4f8;
};

float func_002AEF40(void* object0);

float func_002AEE70(void* object0, u8 value1);

float func_002AEF70(void* object0, float value1);

void func_003C8990(void* object0, s32 value1, void* object2, void* object3);

void func_002F5610(Battle2F5610Object* self, s32 value, void* object, void* object2)
{
    self->unk4f8 = 0;

    if (func_002AEF40(self->unk1f0) <= 95.0f)
    {
        func_002AEE70(self->unk1f0, 0);
        func_002AEF70(self->unk1f0, 95.0f);
        self->unk298 = 1;
        self->unk29c = 0;
        FieldVec4A vector;
        clear_vector((LibVector4*)&vector);
        self->unk460 = vector;
    }

    self->unk298 = 1;
    self->unk29c = 0;
    func_003C8990(self, value, object, object2);
}

/** @brief Destroy the object. */
BattleClass161AD0::~BattleClass161AD0()
{
}

/** @brief Destroy the object. */
BattleClass161B30::~BattleClass161B30()
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F58A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F58D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F58E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F58F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5900);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5910);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F59A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F59B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5A10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5A20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5A30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5A40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5A50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5A60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5A70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5A80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5A90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5AA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5AB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5AC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5B10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5B20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5B30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5B40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5B50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5B60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5B70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5B80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5B90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5BA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5BB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5BC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5BD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5BE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5BF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5C70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5C80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5D10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5D20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5D30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5D80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5D90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5DA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5DB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5DC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5DD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5DE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5DF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5E00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5E10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5E20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5E30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5E40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5E50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5E60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5E70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5E80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5E90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5EA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5EB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5EC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5ED0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5EE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5EF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5F20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5F30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F5F50);

/** @brief Destroy the object. */
BattleClass161CB0::~BattleClass161CB0()
{
}

extern u8 D_3E3840[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

float func_002AEF40(void* object0);

extern u8 D_3E3850[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

void func_0027D8A0(void* object0);

void func_002F5FD0(BattleClass161CB0* self)
{
    switch (self->action_step)
    {
        case 0:
            self->unk2fac = (BattleEffect*)func_0027BD10(self, D_3E3840, &self->position, &self->rotation, 0, &self->unk2fa0, 0.0f);
            self->action_step++;
            break;
        case 1:
            if (!(func_002AEF40(&self->part_set) < 60.0f))
            {
                self->unk2fc0 = resident_sound_play_at((ResidentSound*)g_sound, 0x1EE, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
                self->action_step++;
            }

            break;
        case 2:
            if (!(func_002AEF40(&self->part_set) < 150.0f))
            {
                s32 value2fc0 = self->unk2fc0;

                if (value2fc0 >= 0)
                {
                    resident_sound_stop((ResidentSound*)g_sound, value2fc0, 0);
                    self->unk2fc0 = -1;
                }

                func_0027BF90(self, D_3E3850, 4, &self->target->position, &self->rotation, 0, 0, 0.0f);
                resident_sound_play_at((ResidentSound*)g_sound, 0x1F0, (ResidentSoundEmitter*)self->target->sound_emitter, 0, 0, 0x7F, 0);
                self->action_step++;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F6150);

struct Battle2F6620Object
{
    u8 unk00[0x60];
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[120];
    s32 unk268;
    u8 unk26c[0x304];
    u8 unk570;
};

float func_002AEF40(void* object0);

extern u8 D_3E3820[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

void func_0027D8A0(void* object0);

void func_002F6620(Battle2F6620Object* self)
{
    switch (self->unk570)
    {
        case 0:
            if (!(func_002AEF40(self->unk1f0) < 70.0f))
            {
                func_0027BF90(self, D_3E3820, 4, self->unk60, self->unk90, 0, 0, 60.0f);
                resident_sound_play_at((ResidentSound*)g_sound, 440, (ResidentSoundEmitter*)self->unk268, 0, 0, 0x7F, 0);
                self->unk570++;
            }

            break;
    }

    func_0027D8A0(self);
}

extern u8 D_3E3810[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E3860[];

float func_002AEF40(void* object0);

void func_002F66D0(BattleClass161CB0* self)
{
    switch (self->action_step)
    {
        case 0:
            self->unk2f90.object = (BattleClass170160*)((BattleClass170160*)func_0027BF90(self, D_3E3810, 4, &self->position, &self->rotation, 0, &self->unk2f90.slot, 22.0f));

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f90.pool, self->unk2f90.slot, self->unk2f90.serial) == 0)
            {
                self->unk2f90.slot = -1;
                self->unk2f90.serial = -1;
                self->unk2f90.pool = -1;
                self->unk2f90.object = 0;
            }

            BattleClass170160* target = self->unk2f90.object;

            if (is_other_object(target, 0) != 0)
            {
                target->unk3aa = 1;
                target->unk33c = lib_find_named_entry((LibEntryManager*)target->model, (char*)D_3E3860);
            }

            self->action_step++;
            break;
        case 1:
            if (!(func_002AEF40(&self->part_set) < 70.0f))
            {
                resident_sound_play_at((ResidentSound*)g_sound, 440, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0xBB8);
                resident_sound_play_at((ResidentSound*)g_sound, 0x211, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0xBB8);
                self->action_step++;
            }

            break;
    }
}

extern u8 D_3E3800[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

void func_003C82D0(void* object0, s32 value1, u32 value2);

void func_003C8240(void* object0, s32 value1, u32 value2);

void func_003C8300(void* object0, s32 value1, float value2, float value3);

float func_002AEF40(void* object0);

void func_002F6840(BattleClass161CB0* self)
{
    switch (self->action_step)
    {
        case 0:
            self->unk2f90.object = (BattleClass170160*)((BattleClass170160*)func_0027BF90(self, D_3E3800, 0, &self->position, &self->rotation, (s32)self->model, &self->unk2f90.slot, 0.0f));

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f90.pool, self->unk2f90.slot, self->unk2f90.serial) == 0)
            {
                self->unk2f90.slot = -1;
                self->unk2f90.serial = -1;
                self->unk2f90.pool = -1;
                self->unk2f90.object = 0;
            }

            BattleClass170160* target = self->unk2f90.object;

            if (is_other_object(target, 0) != 0)
            {
                target->unk350 = 20.0f;
                s32 result2 = func_003C8390((BattleClass170160*)self->unk2f90.object, 4, 65.0f, 81.0f);
                s32 result = func_003C8390((BattleClass170160*)self->unk2f90.object, 8, 102.0f, 116.0f);
                s32 result4 = func_003C8390((BattleClass170160*)self->unk2f90.object, 4, 142.0f, 154.0f);
                s32 result3 = func_003C8390((BattleClass170160*)self->unk2f90.object, 8, 142.0f, 154.0f);
                func_003C82D0((BattleClass170160*)self->unk2f90.object, result2, 0x185);
                func_003C82D0((BattleClass170160*)self->unk2f90.object, result, 0x185);
                func_003C82D0((BattleClass170160*)self->unk2f90.object, result4, 0x187);
                func_003C82D0((BattleClass170160*)self->unk2f90.object, result3, 0x187);
                func_003C8240((BattleClass170160*)self->unk2f90.object, result4, 0xFF);
                func_003C8300((BattleClass170160*)self->unk2f90.object, result4, 50.0f, 30.0f);
                func_003C8240((BattleClass170160*)self->unk2f90.object, result3, 0xFF);
                func_003C8300((BattleClass170160*)self->unk2f90.object, result3, 50.0f, 30.0f);
            }

            self->action_step++;
            break;
        case 1:
            if (!(func_002AEF40((void*)((s32)self + 0x1F0)) < 65.0f))
            {
                resident_sound_play_at((ResidentSound*)g_sound, 0x209, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
                self->action_step++;
            }

            break;
        case 2:
            if (!(func_002AEF40((void*)((s32)self + 0x1F0)) < 102.0f))
            {
                resident_sound_play_at((ResidentSound*)g_sound, 0x209, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
                self->action_step++;
                return;
            }

            break;
        case 3:
            if (!(func_002AEF40((void*)((s32)self + 0x1F0)) < 142.0f))
            {
                resident_sound_play_at((ResidentSound*)g_sound, 0x20C, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
                self->action_step++;
            }

            break;
    }
}

void func_002F6840(void* object0);

void func_002F66D0();

void func_0027D920(void* object0);

void func_002F6B50(BattleClass161CB0* self)
{
    switch (self->action)
    {
        case 6:
            func_002F6840(self);
            break;
        case 7:
            func_002F66D0();
            break;
    }

    func_0027D920(self);
}

struct Battle2F6BB0Object;
struct Battle2F6BB0Object2;

struct Battle2F6BB0Object3 : public BattleEnemyActor
{
    s32 unk2f90;
    s32 unk2f94;
    s32 unk2f98;
    Battle2F6BB0Object* unk2f9c;
    s32 unk2fa0;
    s32 unk2fa4;
    s32 unk2fa8;
    Battle2F6BB0Object2* unk2fac;
    u8 unk2fb0[0x10];
    s32 unk2fc0[1];
};

struct Battle2F6BB0Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle2F6BB0Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_002F6BB0(Battle2F6BB0Object3* self, u8 value, u8 value2)
{
    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f98, self->unk2f90, self->unk2f94) == 0)
    {
        self->unk2f90 = -1;
        self->unk2f94 = -1;
        self->unk2f98 = -1;
        self->unk2f9c = 0;
    }

    Battle2F6BB0Object* target = self->unk2f9c;

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0x3D124925;
        self->unk2f9c = 0;
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa8, self->unk2fa0, self->unk2fa4) == 0)
    {
        self->unk2fa0 = -1;
        self->unk2fa4 = -1;
        self->unk2fa8 = -1;
        self->unk2fac = 0;
    }

    Battle2F6BB0Object2* target2 = self->unk2fac;

    if (is_other_object(target2, 0) != 0)
    {
        target2->unk3a9 = 1;
        target2->unk360 = 0x3D124925;
        self->unk2fac = 0;
    }

    for (s32 i = 0; i < 3; i++)
    {
        s32 value2fc0 = self->unk2fc0[i];

        if (value2fc0 >= 0)
        {
            if (i != 2)
            {
                resident_sound_stop((ResidentSound*)g_sound, value2fc0, 0);
            }
            else
            {
                resident_sound_stop((ResidentSound*)g_sound, value2fc0, 60);
            }

            self->unk2fc0[i] = -1;
        }
    }

    func_0028BDB0(self, value, value2);
}

struct Battle2F6D40Object
{
    s32 unk00;
    u8 unk04[0x2F8C];
    s32 unk2f90;
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    s32 unk2fa0;
    s32 unk2fa4;
    s32 unk2fa8;
    s32 unk2fac;
    u8 unk2fb0[0x10];
    s32 unk2fc0;
    s32 unk2fc4;
    s32 unk2fc8;
};

void func_0027FE90(void* object0);

extern u8 D_161CB0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002F6D40(Battle2F6D40Object* self)
{
    func_0027FE90(self);
    self->unk00 = (s32)D_161CB0;
    self->unk2f90 = -1;
    self->unk2f94 = -1;
    self->unk2f98 = -1;
    self->unk2f9c = 0;
    self->unk2fa0 = -1;
    self->unk2fa4 = -1;
    self->unk2fa8 = -1;
    self->unk2fac = 0;
    self->unk2f9c = 0;
    self->unk2fac = 0;
    self->unk2fc0 = -1;
    self->unk2fc4 = -1;
    self->unk2fc8 = -1;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F6DB0);

void func_002F6F20(BattleClass162280* self, u32 value)
{
    self->unk2fe1 = 1;

    if (value == (u32)self->target)
    {
        self->unk2fe0 = 1;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F6F40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F8070);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F8870);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F89F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F8B70);

struct Battle2F8DF0Object;

struct Battle2F8DF0Object
{
    u8 unk00[0x1C];
    s16 unk1c;
    s16 unk1e;
};

float func_002A0720(void* object0, s32 value1);

float func_002709E0(void* object0, s32 value1, s32 value2);

float func_002AEF40(void* object0);

void func_002F8DF0(BattleClass162280* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;

    switch (self->action_step)
    {
        case 0:
            vector = self->position;
            vector2 = self->target->position;

            if (vector.y - vector2.y < 150.0f && resident_random_fraction() <= 0.8f)
            {
                self->action = 1;
                func_002A0720(self, 5);
                s32 value543 = self->unk543;
                self->unk543_bits.bit4 = 0;
                self->func_slot5C(value543);
                self->func_slot20(self->action * 8 + 40, 0, 0, 0.0f);
                self->unk55f = 0;
                func_002709E0(self, 0, 0);
                return;
            }

            self->action_step++;
            break;
        case 1:
            Battle2F8DF0Object* target = (Battle2F8DF0Object*)self->action_data[self->action];
            target->unk1c = 0xF;
            target->unk1e = 0x2D;
            self->action_step++;
            break;
        case 2:
            if (!(func_002AEF40(&self->part_set) < 15.0f))
            {
                Battle2F8DF0Object* target2 = (Battle2F8DF0Object*)self->action_data[self->action];
                target2->unk1c = 40;
                target2->unk1e = 60;
                self->action_step++;
            }

            break;
    }
}

float func_002A0720(void* object0, s32 value1);

float func_002A23E0(void* object0, void* object1, float value2);

float func_002709E0(void* object0, s32 value1, s32 value2);

void func_002F8FB0(BattleClass162280* self)
{
    if (self->action_step == 0)
    {
        FieldVec4A vector = self->position;
        FieldVec4A vector2 = self->target->position;

        if (!(vector.y - vector2.y < 150.0f))
        {
            self->action = 3;
            func_002A0720(self, 5);
            u8 value543 = self->unk543;
            self->unk543_bits.bit4 = 0;
            self->func_slot5C(value543);
            func_002A23E0(self, self->target, 0.0f);
            self->func_slot20(self->action * 8 + 40, 0, 0, 0.0f);
            self->unk55f = 0;
            func_002709E0(self, 0, 0);
            return;
        }

        if (self->action == 3)
        {
            self->action = 1;
            func_002A0720(self, 5);
            u8 value5432 = self->unk543;
            self->unk543_bits.bit4 = 0;
            self->func_slot5C(value5432);
            self->func_slot20(self->action * 8 + 40, 0, 0, 0.0f);
            self->unk55f = 0;
            func_002709E0(self, 0, 0);
        }

        self->action_step++;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F9140);

struct Battle2F9280Object;
struct Battle2F9280Object2;
struct Battle2F9280Object
{
    u8 unk00[0x1FA];
    s8 unk1fa;
};

struct Battle2F9280Object2
{
    u8 unk00[0x1DD];
    s8 unk1dd;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002F9280(BattleClass162280* self)
{
    Battle2F9280Object* target = (Battle2F9280Object*)self->unkbb8;

    if (target != 0)
    {
        target->unk1fa = 1;
    }

    Battle2F9280Object* target2 = (Battle2F9280Object*)self->unkbb8;

    if (target2 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, target2, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        Battle2F9280Object2* target3 = (Battle2F9280Object2*)self->unk2f90.object;

        if (target3 != 0)
        {
            bool result = self->unk2f90.is_registered();

            if (result != 0)
            {
                target3->unk1dd = 1;
            }

            self->unk2f90.clear();
        }
    }
    else
    {
        self->unk2f90.object = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        self->unk2fa8.release(0.035714287f);
    }
    else
    {
        self->unk2fa8.object = 0;
    }
}

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002F93D0(BattleClass162280* self)
{
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        self->unk2f90.release(0.035714287f);
    }
    else
    {
        self->unk2f90.object = 0;
    }
}

void func_002F9280(void* object0);

void func_002F93D0(void* object0);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_002F94A0(BattleClass162280* value, u8 value2, u8 value3)
{
    u8 value561 = value->action;

    if (value561 >= 0x12 && ((u32)(value2 - 6) <= 1 || value2 == 0x10))
    {
        switch (value561)
        {
            case 0x15:
                func_002F9280(value);
                break;
            default:
                func_002F93D0(value);
                break;
        }
    }

    func_0028BDB0(value, value2, value3);
}

struct Battle2F9540Object
{
    s32 unk00;
    u8 unk04[0x2F8C];
    s32 unk2f90;
    s16 unk2f94;
    s16 unk2f96;
    s32 unk2f98;
    s32 unk2f9c;
    s16 unk2fa0;
    s16 unk2fa2;
    s32 unk2fa4;
    s32 unk2fa8;
    s16 unk2fac;
    s16 unk2fae;
    s32 unk2fb0;
    s32 unk2fb4;
    s16 unk2fb8;
    s16 unk2fba;
    s32 unk2fbc;
};

void func_0027FE90(void* object0);

extern u8 D_162280[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002F9540(Battle2F9540Object* self)
{
    func_0027FE90(self);
    self->unk00 = (s32)D_162280;
    self->unk2f90 = 0;
    self->unk2f94 = -1;
    self->unk2f96 = -1;
    self->unk2f98 = -1;
    self->unk2f9c = 0;
    self->unk2fa0 = -1;
    self->unk2fa2 = -1;
    self->unk2fa4 = -1;
    self->unk2fa8 = 0;
    self->unk2fac = -1;
    self->unk2fae = -1;
    self->unk2fb0 = -1;
    self->unk2fb4 = 0;
    self->unk2fb8 = -1;
    self->unk2fba = -1;
    self->unk2fbc = -1;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F95C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F9920);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002F9DA0);

float func_002928D0(void* object0, void* object1, s32 value2, s32 value3);

void func_002AED60(void* object0, u8 value1);

float func_002AED00(void* object0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002FA230(BattleClass1623D0* self, float amount)
{
    FieldVec4A vector = self->unk3000;
    vector.y = 0.0f;
    vector.x *= amount;
    vector.z *= amount;
    func_002928D0(self, &vector, 0, 1);
    func_002AED60(&self->part_set, 0);
    func_002AED00(&self->part_set);
    BattleEffect* target = self->unk2f9c.object;

    if (target != 0)
    {
        bool result = self->unk2f9c.is_registered();

        if (result != 0)
        {
            target->unk3a5 = 0;
            target->unk3a6 = 0;
            target->unk3a7 = 0;
            func_002AED60(&target->part_set, 0);
            func_002AED00(&target->part_set);
        }

        self->unk2f9c.clear();
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FA310);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FA500);

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002FAAC0(BattleClass1623D0* self)
{
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    self->unk2fd8.release(0.035714287f);

    self->unk2fe4.release(0.083333336f);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FABD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FB0C0);

void func_002FB0C0(void* object0);

void func_002FABD0();

void func_0027D920(void* object0);

void func_002FB500(BattleClass1623D0* self)
{
    switch (self->action)
    {
        case 1:
            func_002FB0C0(self);
            break;
        case 8:
            func_002FABD0();
            break;
    }

    func_0027D920(self);
}

struct Battle2FB560Object2;

struct Battle2FB560Object3
{
    Battle2FB560Object2* unk00;
    s16 unk04;
    s16 unk06;
    s32 unk08;
};

struct Battle2FB560Object : public BattleEnemyActor
{
    Battle2FB560Object3 unk2f90[1];
};

struct Battle2FB560Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x41];
    s8 unk3a5;
    s8 unk3a6;
    s8 unk3a7;
    u8 unk3a8[0x1];
    s8 unk3a9;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002FB560(Battle2FB560Object* self, s32 value)
{
    void* valuebb8 = self->unkbb8;
    Battle2FB560Object* self2 = self;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self2->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        for (s32 i = 0; i < value; i++)
        {
            Battle2FB560Object2* target = self2->unk2f90[i].unk00;

            if (target != 0)
            {
                bool result = func_00243D50(D_1B6468->unk18->unkb4, self2->unk2f90[i].unk06, self2->unk2f90[i].unk04, self2->unk2f90[i].unk08);

                if (result)
                {
                    target->unk3a5 = 0;
                    target->unk3a6 = 0;
                    target->unk3a7 = 0;
                    target->unk3a9 = 1;
                    target->unk360 = 0x3D124925;
                }

                self2->unk2f90[i].unk00 = 0;
                self2->unk2f90[i].unk06 = -1;
                self2->unk2f90[i].unk04 = -1;
                self2->unk2f90[i].unk08 = -1;
            }
        }
    }
    else
    {
        s32 state = 0;

        while (state < value)
        {
            self2->unk2f90[state].unk00 = 0;
            state++;
        }
    }
}

void func_002FB560(void* object0, s32 value1);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002F13A0(void* object0);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_002FB6F0(BattleClass1623D0* self, u8 value, u8 value2)
{
    u8 value561 = self->action;

    if (value561 >= 0x12)
    {
        s32 state = value;

        if ((u32)(state - 6) > 1)
        {
            if (state == 0x10)
            {
                goto block_4;
            }

            goto block_11;
        }

    block_4:

        switch (value561)
        {
            case 0x12:
                func_002FB560(self, 2);
                break;
            default:
                func_002FB560(self, 1);
                break;
        }
    }
    else
    {
    block_11:

        if (value2 == 5 && D_1B6468->unk68->unk01 <= 5)
        {
            self->unk2fc0.release(0.06666667f);

            void* value2fcc = (void*)self->unk2fcc.object;

            if (value2fcc != 0)
            {
                bool result2 = self->unk2fcc.is_registered();

                if (result2)
                {
                    func_002F13A0(value2fcc);
                }

                self->unk2fcc.clear();
            }
        }
    }

    func_0028BDB0(self, value, value2);
}

struct Battle2FB890Object
{
    s32 unk00;
    u8 unk04[0x2F8C];
    s32 unk2f90;
    s16 unk2f94;
    s16 unk2f96;
    s32 unk2f98;
    s32 unk2f9c;
    s16 unk2fa0;
    s16 unk2fa2;
    s32 unk2fa4;
    s32 unk2fa8;
    s16 unk2fac;
    s16 unk2fae;
    s32 unk2fb0;
    s32 unk2fb4;
    s16 unk2fb8;
    s16 unk2fba;
    s32 unk2fbc;
    s32 unk2fc0;
    u8 unk2fc4[0x8];
    s32 unk2fcc;
    u8 unk2fd0[0x8];
    s32 unk2fd8;
    u8 unk2fdc[0x8];
    s32 unk2fe4;
};

void func_0027FE90(void* object0);

extern u8 D_1623D0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002FB890(Battle2FB890Object* self)
{
    func_0027FE90(self);
    self->unk00 = (s32)D_1623D0;
    self->unk2f90 = 0;
    self->unk2f94 = -1;
    self->unk2f96 = -1;
    self->unk2f98 = -1;
    self->unk2f9c = 0;
    self->unk2fa0 = -1;
    self->unk2fa2 = -1;
    self->unk2fa4 = -1;
    self->unk2fa8 = 0;
    self->unk2fac = -1;
    self->unk2fae = -1;
    self->unk2fb0 = -1;
    self->unk2fb4 = 0;
    self->unk2fb8 = -1;
    self->unk2fba = -1;
    self->unk2fbc = -1;
    self->unk2fc0 = 0;
    self->unk2fcc = 0;
    self->unk2fd8 = 0;
    self->unk2fe4 = 0;
    return self;
}

void func_002FB920(BattleClass162520* self, s32 value)
{
    self->unk2fd5 = 1;
    self->unk2fd0 = value;

    if (value == (s32)self->target)
    {
        self->unk2fd4 = 1;
    }
}

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

float func_002BDF60(void* object0);

void func_002FB950(BattleClass162520* self)
{
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        void* value2f90 = self->unk2f90.object;

        if (value2f90 != 0)
        {
            bool result = self->unk2f90.is_registered();

            if (result != 0)
            {
                func_002BDF60(value2f90);
            }

            self->unk2f90.clear();
        }
    }
    else
    {
        self->unk2f90.object = 0;
    }
}

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002BCCD0(void* object0);

void func_002FBA10(BattleClass162520* self)
{
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        void* value2f90 = self->unk2f90.object;

        if (value2f90 != 0)
        {
            bool result = self->unk2f90.is_registered();

            if (result != 0)
            {
                func_002BCCD0(value2f90);
            }

            self->unk2f90.clear();
        }
    }
    else
    {
        self->unk2f90.object = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FBAD0);

struct Battle2FBFF0Object;

struct Battle2FBFF0Object3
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
    BattleClass162520* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

struct Battle2FBFF0Object
{
    u8 unk00[0x350];
    float unk350;
};

s32 func_001F24C0(void* object0, s32 value1);

s32 func_003ACF40(void* object0, void* object1);

s32 func_003AC5F0(void* object0);

void func_003B2F80(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

void func_003C8270(void* object0, s32 value1, u32 value2);

void func_003C8240(void* object0, s32 value1, u32 value2);

void func_003C8300(void* object0, s32 value1, float value2, float value3);

void func_003C82D0(void* object0, s32 value1, u32 value2);

float func_002AEF40(void* object0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

u8 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

float func_002628E0(void* object0, void* object1, s32 value2);

void func_002FBFF0(BattleClass162520* self)
{
    Battle2FBFF0Object3 data;

    if (D_1B6468->unk68->unk01 >= 6)
    {
        self->unk2f90.object = 0;
    }

    s32 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            void* state = &self->unkcc0;
            self->action_step = value570 + 1;
            self->unkbb8 = (void*)func_003ACF40(self, (void*)func_001F24C0(state, 40));
            data.unk20 = 0;
            data.unk1c = 0;
            data.unk14 = 0;
            data.unk18 = 0;
            data.unk04 = 0x1C;
            data.unk08 = 30;
            data.unk0c = 0x1D;
            data.unk10 = (s32)&self->position;
            data.unk00 = (s32)state;
            data.unk18 = (s32)&self->rotation;
            data.unk24 = self;
            data.unk28 = (s32)self->target;
            data.unk2c = 1;
            data.unk30 = self->action;
            data.unk34 = 10.0f;
            Battle2FBFF0Object* target2 = (Battle2FBFF0Object*)func_003AC5F0(&data);

            if (target2 != 0)
            {
                func_003B2F80(target2, 0, func_001F24C0(state, 0x1F), func_001F24C0(state, 0x20));
                func_003C8390(target2, 4, 46.0f, 105.0f);
                s32 result = func_003C8390(target2, 8, 101.0f, 150.0f);
                func_003C8270(target2, result, 0x20);
                func_003C8240(target2, result, 0xFF);
                func_003C8300(target2, result, 50.0f, 30.0f);
                func_003C82D0(target2, result, 0x177);
                self->unk2f90.pool = data.unk3a;
                self->unk2f90.slot = data.unk38;
                self->unk2f90.serial = data.unk3c;
            }

            self->unk2f90.object = (BattleEffect*)target2;
            break;
        case 1:
            if (!(func_002AEF40((void*)((s32)self + 0x1F0)) < 105.0f))
            {
                Battle2FBFF0Object* target = (Battle2FBFF0Object*)self->unk2f90.object;

                if (target != 0)
                {
                    bool result2 = self->unk2f90.is_registered();

                    if (result2)
                    {
                        target->unk350 = 5.0f;
                    }
                    else
                    {
                        self->unk2f90.object = 0;
                    }
                }

                self->action_step++;
            }

            break;
        case 2:
            if (!(func_002AEF40((void*)((s32)self + 0x1F0)) < 150.0f))
            {
                self->unk2f90.object = 0;
                self->action_step++;
                return;
            }

            break;
        default:
            if (func_002AEF10((void*)((s32)self + 0x1F0)))
            {
                func_002A0720(self, 0);
                void* valuebb8 = self->unkbb8;

                if (valuebb8 != 0)
                {
                    func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
                    self->unkbb8 = 0;
                }
            }

            break;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FC2D0);

struct Battle2FC4C0Object2
{
    u8 unk00[0x10];
};

s32 func_001F24C0(void* object0, s32 value1);

s32 func_003ACF40(void* object0, void* object1);

float func_002AEF40(void* object0);

float func_002A23E0(void* object0, void* object1, float value2);

u8 func_00291010(void* object0);

u8 func_00290FD0(void* object0);

void func_002FC2D0(void* object0, s32 value1, void* object2);

u8 func_0028FDF0(void* object0, void* object1);

u8 func_003ACC50(void* object0, s32 value1, float value2);

u8 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

float func_002628E0(void* object0, void* object1, s32 value2);

void func_002FC4C0(BattleClass162520* self)
{
    Battle2FC4C0Object2 data;
    u8 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            self->action_step = value570 + 1;
            self->unkbb8 = (void*)func_003ACF40(self, (void*)func_001F24C0(&self->unkcc0, 0x27));
            break;
        case 1:
            if (!(func_002AEF40(&self->part_set) < 40.0f))
            {
                func_002A23E0(self, self->target, 0.2f);
                self->action_step++;
            }

            break;
        case 2:
            if (D_1B6468->unk68->unk01 >= 6)
            {
                self->action_step = value570 + 1;
                return;
            }

            if (!(func_002AEF40(&self->part_set) < 55.0f))
            {
                self->action_step++;
                bool state2 = 0;

                if (!func_00291010(self->target) && !func_00290FD0(self->target))
                {
                    func_002FC2D0(self, (s32)self->target, &data);
                    state2 = 1;
                }

                if (state2)
                {
                    s32 state = func_0028FDF0(self->target, 0) & 0xFF;
                    s32 state3 = 0;
                    BattleData_18_70* target = D_1B6468->unk18->unk70;

                    do
                    {
                        void* value78 = target->unk78;

                        if (value78 != 0 && value78 != self->target && state == (func_0028FDF0(value78, 0) & 0xFF) && !func_00291010(value78) && !func_00290FD0(value78) && func_003ACC50(&data, (s32)value78, 500.0f) != 0)
                        {
                            func_002FC2D0(self, (s32)value78, 0);
                        }

                        state3++;
                        target = (BattleData_18_70*)((u8*)target + 4);
                    } while (state3 < 0xB);

                    return;
                }
            }

            break;
        default:
            if (func_002AEF10(&self->part_set))
            {
                func_002A0720(self, 0);
                void* valuebb8 = (void*)(s32)self->unkbb8;

                if (valuebb8 != 0)
                {
                    func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
                    self->unkbb8 = 0;
                }
            }

            break;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FC720);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FC950);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FCB60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FCD90);

void func_002FCB60(void* object0);

void func_002FCD90(void* object0);

void func_002FC950(void* object0);

void func_0027D920(void* object0);

void func_002FCF20(BattleClass162520* self)
{
    switch (self->action)
    {
        case 1:
            func_002FCB60(self);
            break;
        case 0:
        case 6:
            func_002FCD90(self);
            break;
        case 2:
        case 8:
            func_002FC950(self);
            break;
    }

    func_0027D920(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FCFB0);

struct Battle2FD100Object
{
    s32 unk00;
    u8 unk04[0x2F8C];
    s32 unk2f90;
    s16 unk2f94;
    s16 unk2f96;
    s32 unk2f98;
    s32 unk2f9c;
    s16 unk2fa0;
    s16 unk2fa2;
    s32 unk2fa4;
    s32 unk2fa8;
    s16 unk2fac;
    s16 unk2fae;
    s32 unk2fb0;
    s32 unk2fb4;
    s16 unk2fb8;
    s16 unk2fba;
    s32 unk2fbc;
};

void func_0027FE90(void* object0);

extern u8 D_162520[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002FD100(Battle2FD100Object* self)
{
    func_0027FE90(self);
    self->unk00 = (s32)D_162520;
    self->unk2f90 = 0;
    self->unk2f94 = -1;
    self->unk2f96 = -1;
    self->unk2f98 = -1;
    self->unk2f9c = 0;
    self->unk2fa0 = -1;
    self->unk2fa2 = -1;
    self->unk2fa4 = -1;
    self->unk2fa8 = 0;
    self->unk2fac = -1;
    self->unk2fae = -1;
    self->unk2fb0 = -1;
    self->unk2fb4 = 0;
    self->unk2fb8 = -1;
    self->unk2fba = -1;
    self->unk2fbc = -1;
    return self;
}

void func_002A1390(void* object0);

extern u8 D_3E38D8[];

s32 func_00473940(void* object0, void* object1);

extern u8 D_3E38E8[];

void func_002FD180(BattleClass162670* self)
{
    func_002A1390(self);
    self->unk2fd8[0] = (void*)func_00473940(self->model, D_3E38D8);
    self->unk2fd8[1] = (void*)func_00473940(self->model, D_3E38E8);
}

void func_002FD1D0(BattleClass162670* self, u32 value)
{
    self->unk3011 = 1;

    if (value == (u32)self->target)
    {
        self->unk3010 = 1;
    }
}

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002FD1F0(BattleClass162670* self)
{
    void* value2fe0 = (void*)self->unk2fe0;

    if (value2fe0 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, value2fe0, 3);
        self->unk2fe0 = 0;
    }

    void* value2fe4 = (void*)self->unk2fe4;

    if (value2fe4 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, value2fe4, 3);
        self->unk2fe4 = 0;
    }

    self->unk2fcc.release(0.035714287f);
}

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002C74B0(void* object0);

void func_002FD2D0(BattleClass162670* self)
{
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        void* value2f90 = self->unk2f90.object;

        if (value2f90 != 0)
        {
            bool result = self->unk2f90.is_registered();

            if (result != 0)
            {
                func_002C74B0(value2f90);
            }

            self->unk2f90.clear();
        }
    }
    else
    {
        self->unk2f90.object = 0;
    }
}

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002FD390(BattleClass162670* self)
{
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        self->unk2f90.release(0.035714287f);
    }
    else
    {
        self->unk2f90.object = 0;
    }
}

class Battle2FD460Object;
class Battle2FD460Object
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

    virtual void func_slot88();

    virtual void func_slot8C();

    u8 unk04[0x56C];
    FieldVec4A unk570;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002FD460(BattleClass162670* self)
{
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    for (s32 i = 0; i < 2; i++)
    {
        Battle2FD460Object* target = (Battle2FD460Object*)self->unk2fd8[i];

        if (target != 0)
        {
            target->func_slot84(0);
            FieldVec4A vector = target->unk570;
            vector.w = 128.0f;
            target->unk570 = vector;
            target->func_slot8C();
        }
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        self->unk2f90.release(0.035714287f);
    }
    else
    {
        self->unk2f90.object = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FD5A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FDB80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FDEA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FE010);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FED60);

struct Battle2FEF80Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleClass162670* unk20;
    BattleClass162670* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xF];
};

s32 func_003AC3F0(void* object0);

void func_0029FA80(void* object0);

float func_002A0720(void* object0, s32 value1);

s32 func_002FEF80(BattleClass162670* self)
{
    Battle2FEF80Object2 data;

    if (self->action == 0)
    {
        u8 value570 = self->action_step;

        if (value570 == 0)
        {
            self->action_step = value570 + 1;
            data.unk1c = 0;
            data.unk18 = 0;
            data.unk10 = 0;
            data.unk14 = 0;
            data.unk00 = (s32)&self->unkcc0;
            data.unk04 = 0x16;
            data.unk08 = 0x17;
            data.unk0c = (s32)&self->position;
            data.unk30 = 0;
            data.unk14 = (s32)&self->rotation;
            data.unk20 = self;
            data.unk24 = self;
            s32 result = func_003AC3F0(&data);

            if (result != 0)
            {
                self->unk2fc0.pool = data.unk2a;
                self->unk2fc0.slot = data.unk28;
                self->unk2fc0.serial = data.unk2c;
            }

            self->unk2fc0.object = (BattleEffect*)result;
        }
    }

    if (self->unk3010 != 0 && resident_random_fraction() <= 0.4f)
    {
        clear_vector((LibVector4*)&self->unka30);
        self->unkabc = 8.0f + 3.0f * resident_random_fraction();
        self->func_slot84(0);
        func_0029FA80(self);
        func_002A0720(self, 1);
        self->unk55f = 5;
        return 1;
    }

    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FF0D0);

void func_002FD460(void* object0);

void func_002FD390(void* object0);

void func_002FD2D0(void* object0);

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_002FF140(BattleClass162670* self, u8 value, u8 value2)
{
    self->unk3010 = 0;
    self->unk3011 = 0;
    u8 value561 = self->action;

    if (value561 >= 0x12)
    {
        s32 state = value;

        if (state == 6 || state == 7 || state == 0x10)
        {
            switch (value561)
            {
                case 0x12:
                    func_002FD460(self);
                    break;
                case 0x13:
                    func_002FD390(self);
                    break;
                case 20:
                    func_002FD2D0(self);
                    break;
                default:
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

    if (value2 == 5)
    {
        self->unk2fc0.release(0.035714287f);
    }

    func_0028BDB0(self, value, value2);
}

struct Battle2FF2C0Object
{
    s32 unk00;
    u8 unk04[0x2F8C];
    s32 unk2f90;
    s16 unk2f94;
    s16 unk2f96;
    s32 unk2f98;
    s32 unk2f9c;
    s16 unk2fa0;
    s16 unk2fa2;
    s32 unk2fa4;
    s32 unk2fa8;
    s16 unk2fac;
    s16 unk2fae;
    s32 unk2fb0;
    s32 unk2fb4;
    s16 unk2fb8;
    s16 unk2fba;
    s32 unk2fbc;
    s32 unk2fc0;
    u8 unk2fc4[0x8];
    s32 unk2fcc;
    u8 unk2fd0[0x10];
    s32 unk2fe0;
    s32 unk2fe4;
    u8 unk2fe8[0x28];
    s8 unk3010;
    s8 unk3011;
};

void func_0027FE90(void* object0);

extern u8 D_162670[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002FF2C0(Battle2FF2C0Object* self)
{
    func_0027FE90(self);
    self->unk00 = (s32)D_162670;
    self->unk2f90 = 0;
    self->unk2f94 = -1;
    self->unk2f96 = -1;
    self->unk2f98 = -1;
    self->unk2f9c = 0;
    self->unk2fa0 = -1;
    self->unk2fa2 = -1;
    self->unk2fa4 = -1;
    self->unk2fa8 = 0;
    self->unk2fac = -1;
    self->unk2fae = -1;
    self->unk2fb0 = -1;
    self->unk2fb4 = 0;
    self->unk2fb8 = -1;
    self->unk2fba = -1;
    self->unk2fbc = -1;
    self->unk2fe0 = 0;
    self->unk2fe4 = 0;
    self->unk2fc0 = 0;
    self->unk2fcc = 0;
    self->unk3010 = 0;
    self->unk3011 = 0;
    return self;
}

void func_002FF350(BattleClass1627C0* self, u32 value)
{
    self->unk3021 = 1;

    if (value == (u32)self->target)
    {
        self->unk3020 = 1;
    }
}

struct Battle2FF370Object;
struct Battle2FF370Object2;

struct Battle2FF370Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle2FF370Object2
{
    u8 unk00[0x1DD];
    s8 unk1dd;
    u8 unk1de[0xD5];
    s8 unk2b3;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002FF370(BattleClass1627C0* self)
{
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    Battle2FF370Object* target = (Battle2FF370Object*)self->unk2fe4;

    if (target != 0)
    {
        bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2fea, self->unk2fe8, self->unk2fec);

        if (result != 0)
        {
            target->unk3a9 = 1;
            target->unk360 = 0x3D124925;
        }

        self->unk2fe4 = 0;
        self->unk2fea = -1;
        self->unk2fe8 = -1;
        self->unk2fec = -1;
    }

    Battle2FF370Object2* target2 = (Battle2FF370Object2*)self->unk2fd8;

    if (target2 != 0)
    {
        bool result2 = func_00243D50(D_1B6468->unk18->unkb4, self->unk2fde, self->unk2fdc, self->unk2fe0);

        if (result2 != 0)
        {
            target2->unk2b3 = 0;
            target2->unk1dd = 1;
        }

        self->unk2fd8 = 0;
        self->unk2fde = -1;
        self->unk2fdc = -1;
        self->unk2fe0 = -1;
    }
}

struct Battle2FF480Object;
struct Battle2FF480Object2;

struct Battle2FF480Object
{
    u8 unk00[0x1FA];
    s8 unk1fa;
};

struct Battle2FF480Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002FF480(BattleClass1627C0* self)
{
    Battle2FF480Object* target = (Battle2FF480Object*)self->unkbb8;

    if (target != 0)
    {
        target->unk1fa = 1;
    }

    Battle2FF480Object* target2 = (Battle2FF480Object*)self->unkbb8;

    if (target2 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, target2, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        Battle2FF480Object2* target3 = (Battle2FF480Object2*)self->unk2f90;

        if (target3 != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2f96, self->unk2f94, self->unk2f98);

            if (result != 0)
            {
                target3->unk3a9 = 1;
                target3->unk360 = 0x3D124925;
            }

            self->unk2f90 = 0;
            self->unk2f96 = -1;
            self->unk2f94 = -1;
            self->unk2f98 = -1;
        }
    }
    else
    {
        self->unk2f90 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002EF9F0", func_002FF560);
