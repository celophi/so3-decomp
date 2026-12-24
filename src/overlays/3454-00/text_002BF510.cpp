#include "include_asm.h"
#include "overlays/3454-00/text_002BF510.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/3454-00/battle_objects.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/lib/vector.h"
#include "main/resident_data.h"
#include "overlays/lib/animation.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/3454-00/battle_random.h"
#include "overlays/lib/quaternion.h"
#include "main/sound.h"

struct ConstantByteSetterOwnertext_002BF510
{
    u8 unk00[0x39D];
    u8 unk39d;
};

struct NestedWordResultOwnertext_002BF510
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x1DC];
    u32 unk230;
    u32 unk234;
    u8 unk238[0x228];
    u32 unk460;
    u8 unk464[0x10];
    u32 unk474;
};

extern u32 func_473390(u32 value, const void* data);

extern const u8 D_3E08F0[];
extern const u8 D_3E06E0[];

struct Battle2BF510Object
{
    u8 unk00[0x5F4];
    u8 unk5f4;
};

struct Battle3C8640Object;

u8 func_003C8640(Battle3C8640Object* self, void* object, s32 value);

s32 func_002BF510(Battle2BF510Object* self, void* object, s32 value)
{
    if (!(func_003C8640((Battle3C8640Object*)self, object, value) & 0xFF))
    {
        return 0;
    }

    self->unk5f4 |= 0x80;
    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002BF560);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002BF720);

/** @brief Destroy the object. */
BattleClass160040::~BattleClass160040()
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C03B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C04B0);

/** @brief Destroy the runtime. */
FieldMenuRuntime::~FieldMenuRuntime()
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C0E00);

struct Battle2C1060Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x23C];
    u8 unk290[484];
    s32 unk474;
};

extern const u8 D_3E08F0[];

struct Battle3B5AC0Object2;

s32 func_003B5AC0(Battle3B5AC0Object2* self, s32 value);

void func_002C1060(Battle2C1060Object* self)
{
    self->unk474 = (s32)lib_find_named_entry((LibEntryManager*)self->unk50, (char*)D_3E08F0);
    func_003B5AC0((Battle3B5AC0Object2*)self->unk290, 2);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C10A0);

/** @brief Destroy the object. */
BattleClass1600B0::~BattleClass1600B0()
{
}

struct Battle2C1970Object;
class Battle2C1970Object3;

struct Battle2C1970Object2
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    FieldVec4A unk20;
    u8 unk30[0x4];
    Battle2C1970Object* unk34;
    float unk38;
};

struct Battle2C1970Object
{
    u8 unk00[0x58];
    Battle2C1970Object3* unk58;
};

class Battle2C1970Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual float func_slot20(s32 value0);

    u8 unk04[0x1C];
    FieldVec4A unk20;
};

float func_003AD5A0(void* object0);

s32 func_002C1970(Battle2C1970Object2* value)
{
    Battle2C1970Object* target = value->unk34;

    if (target != 0)
    {
        FieldVec4A vector = target->unk58->unk20;
        FieldVec4A vector2 = value->unk20;
        float scale = 0.016666668f * value->unk38;
        float scale3 = 5.0f * g_frame_ticks;
        vector.x += vector2.x * scale3;
        vector.y += 50.0f * scale * scale;
        vector.z += vector2.z * scale3;
        value->unk10 = vector;
        value->unk34->unk58->func_slot20((s32)&vector);
        value->unk38 += g_frame_ticks;
        float result = func_003AD5A0(&vector);

        if (vector.y < result)
        {
            value->unk10.y = result;
            return 0;
        }
    }

    return 1;
}

class Battle2C1A90Object;

struct Battle2C1A90Object2
{
    s32 unk00;
    u8 unk04[0x30];
    Battle2C1A90Object* unk34;
};

class Battle2C1A90Object
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_160120[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002C1A90(Battle2C1A90Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_160120;
        Battle2C1A90Object* target = self->unk34;

        if (target != 0)
        {
            target->func_slot08(1);
        }

        self->unk34 = 0;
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

void func_002C1B40(NestedWordResultOwnertext_002BF510* self)
{
    self->unk474 = func_473390(self->unk50, D_3E08F0);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C1B80);

class Battle2C2970Object;

struct Battle2C2970Object2
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1B4];
    u8 unk460[36];
    s32 unk484;
    u8 unk488[0x18];
    Battle2C2970Object* unk4a0;
};

class Battle2C2970Object
{
public:
    virtual void func_slot08(s32 value0);

    u8 unk04[0x4];
    Battle2C2970Object* unk08;
};

extern u8 D_160130[];
extern u8 D_160154[];
extern u8 D_160190[];
extern u8 D_15FA80[];
extern u8 D_16F580[];
extern u8 D_16F5A4[];

void* func_003B5F70(void* object, s16 value);

struct Battle2AEB40Object;

void* func_002AEB40(Battle2AEB40Object* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002C2970(Battle2C2970Object2* self, s16 value)
{
    Battle2C2970Object* target;

    if (self != 0)
    {
        self->unk00 = (s32)D_160130;
        self->unk2a8 = (s32)D_160154;
        self->unk484 = (s32)D_160190;
        Battle2C2970Object* target2 = self->unk4a0;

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

        self->unk4a0 = 0;

        if (self->unk460 != 0)
        {
            self->unk484 = (s32)D_15FA80;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_16F580;
            self->unk2a8 = (s32)D_16F5A4;
            func_003B5F70(self->unk290, 0);
            func_002AEB40((Battle2AEB40Object*)self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C2A70);

struct Battle2C2C10Object
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    s32 unk30;
};

struct Battle2C2C10Object2
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    s32 unk30;
};

void* func_002C2C10(Battle2C2C10Object* self, Battle2C2C10Object2* object)
{
    FieldVec4A vector = self->unk00 = object->unk00;
    FieldVec4A vector2 = self->unk10 = object->unk10;
    self->unk20 = object->unk20;
    self->unk24 = object->unk24;
    self->unk28 = object->unk28;
    self->unk2c = object->unk2c;
    self->unk30 = object->unk30;
    return self;
}

void func_002C2C60(NestedWordResultOwnertext_002BF510* self)
{
    self->unk234 = func_473390(self->unk50, D_3E08F0);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C2CA0);

struct Battle2C3620Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x134];
    u8 unk220[36];
    s32 unk244;
};

extern u8 D_1601A0[];
extern u8 D_1601C0[];
extern u8 D_1601FC[];
extern u8 D_15FA80[];
extern u8 D_16F5E0[];
extern u8 D_16F600[];

void* func_003B5F70(void* object, s16 value);

void* func_002710B0(void* object, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002C3620(Battle2C3620Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1601A0;
        self->unke8 = (s32)D_1601C0;
        self->unk244 = (s32)D_1601FC;

        if (self->unk220 != 0)
        {
            self->unk244 = (s32)D_15FA80;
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C36E0);

/** Store 0x1 at receiver offset 0x39D. */
void func_002C3710(ConstantByteSetterOwnertext_002BF510* self)
{
    self->unk39d = 0x1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C3720);

struct Battle2C3BD0Object2;

struct Battle2C3BD0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
};

float func_003B2750(void* object0);

struct BattlePartSet;

float func_002AEF40(BattlePartSet* self);

void func_002C3BD0(BattleClass160280* self)
{
    u8 value2a4 = self->unk2a4;
    BattleData_68* target = D_1B6468->unk68;

    if (has_missing_bits(target->unk02, value2a4) || target->unk01 >= 9)
    {
        return;
    }

    FieldVec4A vector = ((Battle2C3BD0Object2*)(Battle2C3BD0Object2*)self->unk334)->unk60;
    self->position = vector;
    FieldVec4A vector2 = ((Battle2C3BD0Object2*)(Battle2C3BD0Object2*)self->unk334)->unk90;
    self->rotation = vector2;
    func_003B2750(self);

    if (!(func_002AEF40(&self->part_set) < 150.0f))
    {
        self->unk39d = 1;
    }
}

void func_002628E0(void* owner, void* target, s32 value);

struct Battle243D50Object;

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

void func_002AEF70(BattlePartSet* object, float value);

void func_002C3C80(BattleClass160350* self)
{
    self->unkcd1 = 0;
    self->unkcda = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        s32 value2ec0 = (s32)self->unk2ec0;

        if (value2ec0 != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                func_002AEF70((BattlePartSet*)((void*)(value2ec0 + 0x1F0)), 150.0f);
            }

            self->unk2ec0 = 0;
            self->unk2ec6 = -1;
            self->unk2ec4 = -1;
            self->unk2ec8 = -1;
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C3D50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C40C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C4560);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C4620);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C4690);

/** @brief Destroy the object. */
BattleClass1602E0::~BattleClass1602E0()
{
}

struct Battle2C4AA0Object;

struct Battle2C4AA0Object
{
    u8 unk00[0x36C];
    s8 unk36c;
};

void func_002628E0(void* owner, void* target, s32 value);

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

void func_002C4AA0(BattleClass160350* self)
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
        Battle2C4AA0Object* target = (Battle2C4AA0Object*)self->unk2ec0;

        if (target != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                target->unk36c = 3;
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C4B60);

u8 func_00278710(void* object0, s32 value1);

void func_002C6290(void* object0);

void func_002C40C0(void* object0);

void func_002C4B60(void* object0);

void func_002C9920(s32 value0);

void func_002C86F0(void* object0);

void func_002BF720(void* object0);

void func_002CB1B0(void* object0);

void func_002C04B0(s32 value0);

void func_002C80E0(s32 value0);

void func_002CA9D0(void* object0);

void func_002C4EF0(BattleClass160350* self)
{
    if (self->unkcd0 == 0 || !func_00278710(self, 0))
    {
        switch (self->unkcdf)
        {
            case 0x55:
                func_002C6290(self);
                return;
            case 0x56:
                func_002C40C0(self);
                return;
            case 0x57:
                func_002C4B60(self);
                return;
            case 0x58:
                func_002C9920((s32)self);
                return;
            case 0x59:
                func_002C86F0(self);
                return;
            case 90:
                func_002BF720(self);
                return;
            case 0x5B:
                func_002CB1B0(self);
                return;
            case 0x5C:
                func_002C04B0((s32)self);
                return;
            case 0x5D:
                func_002C80E0((s32)self);
                return;
            case 0x5E:
                func_002CA9D0(self);
                break;
        }
    }
}

class BattleActor;

u8 func_00291010(BattleActor* self);

struct Battle290B90Object;

u8 func_00290B90(Battle290B90Object* self);

float func_003AD460(void* object0, void* object1);

void func_002AA8D0(void* object0, float value1, float value2);

void func_00286650(void* object0, void* object1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6);

void func_002C4FF0(BattleClass160350* self, void* object, s32 value, s32 value2, s32 value3, s32 value4, s32 value5)
{
    if (self->action == 8 && value5 == 0)
    {
        if (value3 <= 0)
        {
            if (value4 > 0)
            {
                goto block_5;
            }
        }
        else
        {
        block_5:

            if (!func_00291010((BattleActor*)object) && !func_00290B90((Battle290B90Object*)object) && !(func_003AD460(object, self) < 2.3561945f) && !func_00290B90((Battle290B90Object*)object) && D_1B6468->unk68->unk01 < 5)
            {
                func_002AA8D0(object, 5.0f, 0.6981317f);
            }
        }
    }

    func_00286650(self, object, value, value2, value3, value4, value5);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C5130);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C5350);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C56D0);

struct Battle2C57E0Object;
struct Battle2C57E0Object2;

struct Battle2C57E0Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle2C57E0Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

void func_002C6170(void* object0);

class BattleClass160350;

void func_002C3C80(BattleClass160350* self);

void func_002C4AA0(BattleClass160350* self);

void func_002C97D0(BattleClass160350* self);

void func_002C8620(BattleClass160350* self);

void func_002628E0(void* owner, void* target, s32 value);

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

void func_002CB0E0(BattleClass160350* self);

void func_002C7FE0(BattleClass160350* self);

void func_00276C80(void* object0, s32 value1, s32 value2);

void func_002C57E0(BattleClass160350* self, s32 value, s32 value2)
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
                case 0x55:
                    func_002C6170(self);
                    break;
                case 0x56:
                    func_002C3C80(self);
                    break;
                case 0x57:
                    func_002C4AA0(self);
                    break;
                case 0x58:
                    func_002C97D0(self);
                    break;
                case 0x59:
                    func_002C8620(self);
                    break;
                case 90:
                    self->unkcd1 = 0;
                    void* valuebb8 = self->unkbb8;

                    if (valuebb8 != 0)
                    {
                        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
                        self->unkbb8 = 0;
                    }

                    Battle2C57E0Object* target = (Battle2C57E0Object*)self->unk2ec0;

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

                    break;
                case 0x5B:
                    func_002CB0E0(self);
                    break;
                case 0x5D:
                    func_002C7FE0(self);
                    break;
                default:
                    self->unkcd1 = 0;
                    void* valuebb82 = self->unkbb8;

                    if (valuebb82 != 0)
                    {
                        func_002628E0(D_1B6468->unk18->unkb8, valuebb82, 3);
                        self->unkbb8 = 0;
                    }

                    break;
            }
        }
    }

    if ((value2 & 0xFF) == 5)
    {
        Battle2C57E0Object2* target2 = (Battle2C57E0Object2*)self->unk2fa0;

        if (target2 != 0)
        {
            bool result2 = func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa6, self->unk2fa4, self->unk2fa8);

            if (result2)
            {
                target2->unk3a9 = 1;
                target2->unk360 = 0x3D124925;
            }

            self->unk2fa0 = 0;
            self->unk2fa6 = -1;
            self->unk2fa4 = -1;
            self->unk2fa8 = -1;
        }
    }

    func_00276C80(self, value, value2);
}

void func_0027A6A0(void* object0);

void func_002C3D50(void* object0);

void func_002C5A30(BattleClass160350* self)
{
    if (self->unk544_bits.bit5 != 0 && (func_0027A6A0(self) , (D_1B6468->unk68->unk02 & 0x13) == 0) && self->unkcd1 != 0)
    {
        switch (self->unkcdf)
        {
            case 0x56:
                func_002C3D50(self);
                break;
            case 0x5C:
                float scale = self->unkcc0 + g_frame_ticks;
                self->unkcc0 = scale;

                if (!(scale < self->unk2fe4))
                {
                    self->unkcd1 = 0;
                    self->unkcda = 0;
                    return;
                }

                break;
            case 0x5E:
                float scale2 = self->unkcc0 + g_frame_ticks;
                self->unkcc0 = scale2;

                if (!(scale2 < 495.0f))
                {
                    self->unkcd1 = 0;
                    self->unkcda = 0;
                }

                break;
        }
    }
}

void func_002A1390(void* object0);

extern u8 D_3E0988[];

s32 func_00473940(void* object0, void* object1);

extern u8 D_3E0998[];

void func_002C5B30(BattleClass160350* self)
{
    func_002A1390(self);
    self->unk2fe8[0] = (void*)func_00473940(self->model, D_3E0988);
    self->unk2fe8[1] = (void*)func_00473940(self->model, D_3E0998);
}

struct Battle2C5B80Object2
{
    s32 unk00;
    u8 unk04[0x8];
};

struct Battle2C5B80Object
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
    s32 unk2ef4;
    Battle2C5B80Object2 unk2ef8[10];
    s32 unk2f70;
    u8 unk2f74[0x8];
    s32 unk2f7c;
    u8 unk2f80[0x8];
    s32 unk2f88;
    u8 unk2f8c[0x8];
    s32 unk2f94;
    u8 unk2f98[0x8];
    s32 unk2fa0;
    u8 unk2fa4[0x3C];
    s8 unk2fe0;
};

class Battle27AE10Object2;

void* func_0027AE10(Battle27AE10Object2* self);

extern u8 D_160350[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002C5B80(Battle2C5B80Object* self)
{
    func_0027AE10((Battle27AE10Object2*)self);
    self->unk00 = (s32)D_160350;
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

    for (s32 i = 0; i < 10; i++)
    {
        self->unk2ef8[i].unk00 = 0;
    }

    self->unk2f70 = 0;
    self->unk2f7c = 0;
    self->unk2f88 = 0;
    self->unk2f94 = 0;
    self->unk2fa0 = 0;
    self->unk2ef0 = 0;
    self->unk2ef4 = 0;
    self->unk2fe0 = 0;
    return self;
}

struct Battle2C5C50Object2;

struct Battle2C5C50Object4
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

struct Battle2C5C50Object
{
    u8 unk00[0x58];
    s32 unk58;
    u8 unk5c[0x234];
    u8 unk290[180];
    Battle2C5C50Object2* unk344;
    u8 unk348[0x48];
    s32 unk390;
    float unk394;
};

struct Battle2C5C50Object2
{
    s32 unk00;
};

s32 func_003AC5F0(void* object0);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

s32 func_003B5AC0(Battle3B5AC0Object2* self, s32 value);

void func_002C5C50(BattleClass160470* self, void* object)
{
    Battle2C5C50Object4 data;

    if (D_1B6468->unk68->unk01 <= 5)
    {
        data.unk20 = 0;
        data.unk1c = 0;
        data.unk14 = 0;
        data.unk18 = 0;
        data.unk00 = self->unk460;
        data.unk04 = 3;
        data.unk08 = 5;
        data.unk0c = 4;
        data.unk10 = (s32)object;
        data.unk24 = (s32)self->unk338;
        data.unk28 = (s32)self->unk334;
        data.unk2c = self->unk358;
        data.unk30 = self->unk35c;
        data.unk34 = 16.0f;
        Battle2C5C50Object* target2 = (Battle2C5C50Object*)func_003AC5F0(&data);

        if (target2 != 0)
        {
            target2->unk394 = self->unk394;
            target2->unk390 = 0x40;
            func_003C8390(target2, 4, 1.0f, 32.0f);

            if (func_003B5AC0((Battle3B5AC0Object2*)target2->unk290, 1) != 0)
            {
                s32 result = resident_sound_play_at((ResidentSound*)g_sound, 440, (ResidentSoundEmitter*)target2->unk58, 0, 0, 0x7F, 0);
                Battle2C5C50Object2* target = target2->unk344;

                if (target != 0)
                {
                    target->unk00 = result;
                }
            }
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C5D70);

struct Battle2C6080Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x414];
    s32 unk468;
};

u8 func_003B31B0(void* object0, void* object1, s32 value2);

extern u8 D_3E0878[];

s32 func_002C6080(Battle2C6080Object* self, void* object, s32 value)
{
    if (!(func_003B31B0(self, object, value) & 0xFF))
    {
        return 0;
    }

    self->unk468 = (s32)lib_find_named_entry((LibEntryManager*)self->unk50, (char*)D_3E0878);
    return 1;
}

/** @brief Destroy the object. */
BattleClass160470::~BattleClass160470()
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C6170);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C6290);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C68A0);

struct Battle2C6C80Object
{
    u8 unk00[0x36C];
    s8 unk36c;
};

void func_003B24E0(void* object0);

void func_002C6C80(Battle2C6C80Object* self)
{
    func_003B24E0(self);
    self->unk36c = 4;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C6CB0);

struct Battle2C73F0Object
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1B4];
    u8 unk460[160];
    s32 unk500;
};

extern u8 D_1701D0[];
extern u8 D_1701F4[];
extern u8 D_170230[];
extern u8 D_15EE20[];
extern u8 D_16F580[];
extern u8 D_16F5A4[];

void* func_003B5F70(void* object, s16 value);

void* func_002AEB40(Battle2AEB40Object* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002C73F0(Battle2C73F0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1701D0;
        self->unk2a8 = (s32)D_1701F4;
        self->unk500 = (s32)D_170230;

        if (self->unk460 != 0)
        {
            self->unk500 = (s32)D_15EE20;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_16F580;
            self->unk2a8 = (s32)D_16F5A4;
            func_003B5F70(self->unk290, 0);
            func_002AEB40((Battle2AEB40Object*)self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle2C74B0Object;
struct Battle2C74B0Object2;

struct Battle2C74B0Object3
{
    u8 unk00[0x1F0];
    u8 unk1f0[380];
    s8 unk36c;
    u8 unk36d[0x11F];
    Battle2C74B0Object* unk48c;
    Battle2C74B0Object2* unk490;
};

struct Battle2C74B0Object
{
    u8 unk00[0x1DD];
    s8 unk1dd;
};

struct Battle2C74B0Object2
{
    u8 unk00[0x1DD];
    s8 unk1dd;
};

void func_002AEF70(BattlePartSet* object, float value);

void func_002C74B0(Battle2C74B0Object3* self)
{
    func_002AEF70((BattlePartSet*)self->unk1f0, 120.0f);
    self->unk36c = 3;
    Battle2C74B0Object* target = self->unk48c;

    if (target != 0)
    {
        target->unk1dd = 1;
        self->unk48c = 0;
    }

    Battle2C74B0Object2* target2 = self->unk490;

    if (target2 != 0)
    {
        target2->unk1dd = 1;
        self->unk490 = 0;
    }
}

struct Battle2C7520Object
{
    u8 unk00[0x36F];
    s8 unk36f;
};

void func_002C7520(Battle2C7520Object* self, u32 value)
{
    u8 state;

    switch (value)
    {
        case 0:
            state = 0;
            break;
        case 3:
        case 2:
        case 1:
            state = 0;
            break;
        case 7:
        case 6:
        case 5:
        case 4:
            state = 1;
            break;
        default:
            state = 2;
            break;
    }

    self->unk36f = state;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C7570);

/** @brief Destroy the object. */
BattleClass160560::~BattleClass160560()
{
}

struct Battle2C7F70Object
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0xC0];
    s8 unk36c;
    u8 unk36d[0x11F];
    s32 unk48c;
    s32 unk490;
    s32 unk494[1];
};

void* func_003B3430(void* object);

extern u8 D_160560[];

extern u8 D_160584[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002C7F70(Battle2C7F70Object* self)
{
    func_003B3430(self);
    self->unk00 = (s32)D_160560;
    self->unk2a8 = (s32)D_160584;
    self->unk36c = 0;
    self->unk48c = 0;
    self->unk490 = 0;

    for (s32 i = 0; i < 9; i++)
    {
        self->unk494[i] = 0;
    }

    return self;
}

struct Battle2C7FE0Object;
struct Battle2C7FE0Object2;
struct Battle2C7FE0Object3;

struct Battle2C7FE0Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[380];
    s8 unk36c;
    u8 unk36d[0x11F];
    Battle2C7FE0Object2* unk48c;
    Battle2C7FE0Object3* unk490;
};

struct Battle2C7FE0Object2
{
    u8 unk00[0x1DD];
    s8 unk1dd;
};

struct Battle2C7FE0Object3
{
    u8 unk00[0x1DD];
    s8 unk1dd;
};

void func_002628E0(void* owner, void* target, s32 value);

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

void func_002AEF70(BattlePartSet* object, float value);

void func_002C7FE0(BattleClass160350* self)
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
        Battle2C7FE0Object* target3 = (Battle2C7FE0Object*)self->unk2ec0;

        if (target3 != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                func_002AEF70((BattlePartSet*)target3->unk1f0, 120.0f);
                target3->unk36c = 3;
                Battle2C7FE0Object2* target = target3->unk48c;

                if (target != 0)
                {
                    target->unk1dd = 1;
                    target3->unk48c = 0;
                }

                Battle2C7FE0Object3* target2 = target3->unk490;

                if (target2 != 0)
                {
                    target2->unk1dd = 1;
                    target3->unk490 = 0;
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C80E0);

struct Battle2C8620Object;

struct Battle2C8620Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

void func_002628E0(void* owner, void* target, s32 value);

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

void func_002C8620(BattleClass160350* self)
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
        Battle2C8620Object* target = (Battle2C8620Object*)self->unk2ec0;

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C86F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C8A10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C8C60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C8E60);

struct Battle2C9710Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x134];
    u8 unk220[160];
    s32 unk2c0;
};

extern u8 D_170260[];
extern u8 D_170280[];
extern u8 D_1702BC[];
extern u8 D_15EE20[];
extern u8 D_16F5E0[];
extern u8 D_16F600[];

void* func_003B5F70(void* object, s16 value);

void* func_002710B0(void* object, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002C9710(Battle2C9710Object* self, s16 value)
{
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

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

class Battle2C97D0Object;
struct Battle2C97D0Object2;

class Battle2C97D0Object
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

struct Battle2C97D0Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

void func_002628E0(void* owner, void* target, s32 value);

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

void func_002C97D0(BattleClass160350* self)
{
    self->unkcd1 = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    for (s32 i = 0; i < 2; i++)
    {
        Battle2C97D0Object* target = (Battle2C97D0Object*)self->unk2fe8[i];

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
        Battle2C97D0Object2* target2 = (Battle2C97D0Object2*)self->unk2ec0;

        if (target2 != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                target2->unk3a9 = 1;
                target2->unk360 = 0x3D124925;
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002C9920);

/** @brief Destroy the object. */
BattleClass160650::~BattleClass160650()
{
}

struct Battle2CA8F0Object;

struct Battle2CA8F0Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

void func_002628E0(void* owner, void* target, s32 value);

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

void func_002CA8F0(BattleClass160350* self)
{
    void* value2ef0 = (void*)self->unk2ef0;

    if (value2ef0 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, value2ef0, 3);
        self->unk2ef0 = 0;
    }

    void* value2ef4 = (void*)self->unk2ef4;

    if (value2ef4 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, value2ef4, 3);
        self->unk2ef4 = 0;
    }

    Battle2CA8F0Object* target = (Battle2CA8F0Object*)self->unk2f94;

    if (target != 0)
    {
        bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2f9a, self->unk2f98, self->unk2f9c);

        if (result != 0)
        {
            target->unk3a9 = 1;
            target->unk360 = 0x3D124925;
        }

        self->unk2f94 = 0;
        self->unk2f9a = -1;
        self->unk2f98 = -1;
        self->unk2f9c = -1;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002CA9D0);

struct Battle2CB0E0Object;

struct Battle2CB0E0Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

void func_002628E0(void* owner, void* target, s32 value);

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

void func_002CB0E0(BattleClass160350* self)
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
        Battle2CB0E0Object* target = (Battle2CB0E0Object*)self->unk2ec0;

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002CB1B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002CB4B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002CBA20);

struct Battle2CBCA0Object;

struct Battle2CBCA0Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[368];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

void func_002628E0(void* owner, void* target, s32 value);

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

void func_002AEE70(BattlePartSet* object, u8 value);

void func_002CBCA0(BattleClass1607B0* self)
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
        Battle2CBCA0Object* target = (Battle2CBCA0Object*)self->unk2ec0;

        if (target != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                func_002AEE70((BattlePartSet*)target->unk1f0, 0);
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002CBD80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002CC190);

struct Battle2CC3A0Object
{
    u8 unk00[0xD0];
    u8 unkd0[164];
    s32 unk174;
    u8 unk178[0x65];
    s8 unk1dd;
    u8 unk1de[0xDE];
    s8 unk2bc;
};

void func_003B41F0(void* object0, s32 value1, void* object2, void* object3);

void func_002CC190(void* object0);

void func_002CC3A0(Battle2CC3A0Object* self, s32 value, void* object, s32 value2)
{
    func_003B41F0(self->unkd0, value, object, (void*)value2);
    self->unk1dd = 0;
    self->unk2bc = 1;

    if (value2 == self->unk174)
    {
        func_002CC190(self);
    }
}

struct Battle2CC400Object2;

struct Battle2CC400Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[84];
    u8 unke4;
    u8 unke5[0xB];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    s32 unk174;
    u8 unk178[0x8];
    Battle2CC400Object2* unk180;
    u8 unk184[0x59];
    u8 unk1dd;
    u8 unk1de[0xD5];
    u8 unk2b3;
};

struct Battle2CC400Object
{
    float unk00;
};

struct Battle2CC400Object2
{
    u8 unk00[0x1FB];
    s8 unk1fb;
};

float func_003C9480(void* object0);

float func_003AD5A0(void* object0);

float func_004CF5E0(void* object0);

void func_004CEE30(void* object0, void* object1, float value2);

u8 func_00291010(BattleActor* self);

struct BattleObjectB84;

u8 func_00290FD0(const BattleObjectB84* object);

void func_002CC190(void* object0);

void func_002CC400(Battle2CC400Object3* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;

    if (has_missing_bits(D_1B6468->unk68->unk02, self->unke4) == 0)
    {
        func_003C9480(self);
        vector = self->unk60;
        Battle2CC400Object* target2 = (Battle2CC400Object*)&D_1B6468->unk60;

        if (!(vector.y < target2->unk00))
        {
            float result = func_003AD5A0(&vector);

            if (!(vector.y < result))
            {
                vector.y = result;
                vector2 = self->unkf0;
                vector2.y = -battle_random_fraction();
                func_004CF5E0(&vector2);
                self->unkf0 = vector2;
                clear_vector((LibVector4*)&vector3);
                func_004CEE30(&vector3, &vector2, 0.0f);
                lib_quaternion_from_euler((FieldVec4B*)self->unk90, (float*)&vector3);
            }
        }

        if (self->unk2b3 != 0)
        {
            void* value174 = (void*)self->unk174;

            if (func_00291010((BattleActor*)value174) || func_00290FD0((const BattleObjectB84*)value174))
            {
                func_002CC190(self);
            }
        }
        else
        {
            if (self->unk1dd == 0)
            {
                Battle2CC400Object2* target = self->unk180;

                if (target != 0)
                {
                    target->unk1fb = 1;
                }
            }

            self->unk1dd = 1;
        }
    }
}

struct Battle2CC5C0Object;

struct Battle2CC5C0Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

void func_002628E0(void* owner, void* target, s32 value);

void func_002CC5C0(BattleClass1607B0* self)
{
    if (D_1B6468->unk68->unk01 <= 5 && self->unk2f40 < 0.0f)
    {
        Battle2CC5C0Object* target = (Battle2CC5C0Object*)self->unk2ec0;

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002CC6B0);

struct Battle2CCCB0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x134];
    u8 unk220[160];
    s32 unk2c0;
};

extern u8 D_1606C0[];
extern u8 D_1606E0[];
extern u8 D_16071C[];
extern u8 D_170260[];
extern u8 D_170280[];
extern u8 D_1702BC[];
extern u8 D_15EE20[];
extern u8 D_16F5E0[];
extern u8 D_16F600[];

void* func_003B5F70(void* object, s16 value);

void* func_002710B0(void* object, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002CCCB0(Battle2CCCB0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1606C0;
        self->unke8 = (s32)D_1606E0;
        self->unk2c0 = (s32)D_16071C;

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

struct Battle2CCDA0Object
{
    u8 unk00[0xEB];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[212];
    float unk364;
    u8 unk368[0xFC];
    s8 unk464;
};

void func_003B5E00(void* object);

void func_002CCDA0(Battle2CCDA0Object* self)
{
    if (self->unk364 == 0.0f)
    {
        self->unk464 = 1;
        func_003B5E00(self->unk290);
        self->unkeb = 0;
    }

    self->unk364 += g_frame_ticks;
}

void func_002CCE00(BattleClass160750* self)
{
    self->unk460 = (void*)func_473390((u32)self->model, D_3E06E0);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002CCE40);

/** @brief Destroy the object. */
BattleClass160750::~BattleClass160750()
{
}

struct Battle2CD060Object;

struct Battle2CD060Object
{
    u8 unk00[0xEB];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[468];
    s8 unk464;
};

void func_002628E0(void* owner, void* target, s32 value);

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

void func_003B5E00(void* object);

void func_002CD060(BattleClass1607B0* self)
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
        Battle2CD060Object* target = (Battle2CD060Object*)self->unk2ec0;

        if (target != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                target->unk464 = 1;
                func_003B5E00(target->unk290);
                target->unkeb = 0;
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002CD130);

void func_00286650(void* object0, void* object1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6);

void func_002CD480(BattleClass1607B0* self, void* object, s32 value, s32 value2, s32 value3, s32 value4, s32 value5)
{
    self->unk2f55 = 1;

    if ((s32)object == (s32)self->target)
    {
        self->unk2f54 = 1;
    }

    func_00286650(self, object, value, value2, value3, value4, value5);
}

u8 func_00278710(void* object0, s32 value1);

void func_002CFD50(void* object0);

void func_002CD130(void* object0);

void func_002CBA20(void* object0);

void func_002CC6B0(s32 value0);

void func_002D07E0(void* object0);

void func_002D1E70(s32 value0);

void func_002D2B30(s32 value0);

void func_002CB4B0(void* object0);

void func_002CBD80(void* object0);

void func_002D0EB0(s32 value0);

void func_002CD4C0(BattleClass1607B0* self)
{
    if (self->unkcd0 == 0 || !func_00278710(self, 0))
    {
        switch (self->unkcdf)
        {
            case 0x3F:
                func_002CFD50(self);
                return;
            case 0x40:
                func_002CD130(self);
                return;
            case 0x41:
                func_002CBA20(self);
                return;
            case 0x42:
                func_002CC6B0((s32)self);
                return;
            case 0x43:
                func_002D07E0(self);
                return;
            case 0x44:
                func_002D1E70((s32)self);
                return;
            case 0x45:
                func_002D2B30((s32)self);
                return;
            case 70:
                func_002CB4B0(self);
                return;
            case 0x47:
                func_002CBD80(self);
                return;
            case 0x48:
                func_002D0EB0((s32)self);
                break;
        }
    }
}

struct Battle2CD5C0Object;
struct Battle2CD5C0Object2;
struct Battle2CD5C0Object3;

struct Battle2CD5C0Object
{
    u8 unk00[0x1DD];
    s8 unk1dd;
    u8 unk1de[0xD5];
    s8 unk2b3;
};

struct Battle2CD5C0Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
    u8 unk3aa[0xD7];
    s8 unk481;
};

struct Battle2CD5C0Object3
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

void func_002628E0(void* owner, void* target, s32 value);

u8 func_00243D50(Battle243D50Object* self, s32 value, s32 value2, s32 value3);

void func_002CD5C0(BattleClass1607B0* self)
{
    self->unkcd1 = 0;
    self->unkcda = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    Battle2CD5C0Object* target = (Battle2CD5C0Object*)self->unk2ef0;

    if (target != 0)
    {
        bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ef6, self->unk2ef4, self->unk2ef8);

        if (result != 0)
        {
            target->unk2b3 = 0;
            target->unk1dd = 1;
        }

        self->unk2ef0 = 0;
        self->unk2ef6 = -1;
        self->unk2ef4 = -1;
        self->unk2ef8 = -1;
    }

    Battle2CD5C0Object2* target2 = (Battle2CD5C0Object2*)self->unk2efc;

    if (target2 != 0)
    {
        bool result2 = func_00243D50(D_1B6468->unk18->unkb4, self->unk2f02, self->unk2f00, self->unk2f04);

        if (result2 != 0)
        {
            target2->unk3a9 = 1;
            target2->unk360 = 0x3D124925;
            target2->unk481 = 1;
        }

        self->unk2efc = 0;
        self->unk2f02 = -1;
        self->unk2f00 = -1;
        self->unk2f04 = -1;
    }

    Battle2CD5C0Object3* target3 = (Battle2CD5C0Object3*)self->unk2f08;

    if (target3 != 0)
    {
        bool result3 = func_00243D50(D_1B6468->unk18->unkb4, self->unk2f0e, self->unk2f0c, self->unk2f10);

        if (result3 != 0)
        {
            target3->unk3a9 = 1;
            target3->unk360 = 0x3D124925;
        }

        self->unk2f08 = 0;
        self->unk2f0e = -1;
        self->unk2f0c = -1;
        self->unk2f10 = -1;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002CD730);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002CDCA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002CE680);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002CE840);

u8 func_002AEEA0(BattlePartSet* self, float* object);

float func_004CCBE0(void* object0, void* object1);

float func_002928D0(void* object0, void* object1, s32 value2, s32 value3);

void func_002AEF70(BattlePartSet* object, float value);

float func_002AEF40(BattlePartSet* self);

float func_003BCBE0(void* object0, void* object1, s32 value2, float value3);

void func_002CEEC0(BattleClass1607B0* self)
{
    FieldVec4A vector;
    s32 state;

    switch (self->action_step)
    {
        case 0:
            if (!func_002AEEA0((BattlePartSet*)&self->part_set, (float*)&state))
            {
                return;
            }

            self->action_step++;
            func_004CCBE0(&self->rotation, &vector);
            vector.y = 0.0f;
            vector.x *= 40.0f;
            vector.z *= 40.0f;
            func_002928D0(self, &vector, 0, 1);
            func_002AEF70(&self->part_set, 26.0f);
            return;
        case 1:
            if (func_002AEF40(&self->part_set) <= 50.0f)
            {
                func_003BCBE0(D_1B6468->unk18->unkf0, &self->position, 2, self->unk520);
                return;
            }

            self->action_step++;
            break;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002CEFE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002CF100);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002BF510", func_002CF490);
