#include "include_asm.h"
#include "overlays/3454-00/text_002CF600.h"
#include "overlays/lib/look_at_transform.h"
#include "overlays/3454-00/battle_objects.h"
#include "main/resident_data.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/vector.h"
#include "main/sound.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/3454-00/battle_vu0.h"
#include "overlays/lib/quaternion.h"

extern void func_002DF130(void* object, void* context);

extern void func_00278EF0(void);

extern void func_00278F30(void);

extern void func_002D6DB0(void* object);

extern void func_003B41F0(void* object);

extern void func_002AE3F0(void* object);

extern u32 func_473390(u32 value, const void* data);

extern const u8 D_3E0B60[];

struct N57Owner600text_002CF600
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x5AC];
    u32 unk600;
};

extern s32 func_003B31B0(void* object, s32 arg2, s32 arg3);

extern void func_002919A0(void* object);

struct Battle2CF600Object;
struct Battle2CF600Object2;
struct Battle2CF600Object3;

struct Battle2CF600Object
{
    u8 unk00[0xEB];
    s8 unkeb;
    u8 unkec[0x280];
    s8 unk36c;
    u8 unk36d[0x113];
    u8 unk480;
};

struct Battle2CF600Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle2CF600Object3
{
    u8 unk00[0x1F0];
    u8 unk1f0[368];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

void func_002CFC70(void* object0);

void func_002CD060(void* object0);

void func_002CC5C0(void* object0);

void func_002CBCA0(void* object0);

void func_002D0DD0(void* object0);

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_002AED60(void* object0, u8 value1);

float func_002AED00(void* object0);

void func_00276C80(void* object0, s32 value1, s32 value2);

void func_002CF600(BattleClass1607B0* self, s32 value, s32 value2)
{
    if (self->unkcd1 != 0)
    {
        u32 state = value & 0xFF;

        if (state - 6 > 1 && state != 0x10)
        {
            if (self->unkcd7 != 0 && state == 0xFF)
            {
                goto block_6;
            }
        }
        else
        {
        block_6:
            u8 valuecdf = self->unkcdf;

            switch (valuecdf)
            {
                case 0x3F:
                    func_002CFC70(self);
                    break;
                case 0x40:
                    func_002CD060(self);
                    break;
                case 0x42:
                    func_002CC5C0(self);
                    break;
                case 0x43:
                    if (D_1B6468->unk68->unk01 <= 5)
                    {
                        Battle2CF600Object* target3 = (Battle2CF600Object*)self->unk2efc;

                        if (target3 != 0 && target3->unk480 == 0)
                        {
                            target3->unk36c = 2;
                            target3->unkeb = 0;
                        }
                    }

                    break;
                case 0x47:
                    func_002CBCA0(self);
                    break;
                case 0x48:
                    func_002D0DD0(self);
                    break;
                default:
                    self->unkcd1 = 0;
                    void* valuebb8 = (void*)(s32)self->unkbb8;

                    if (valuebb8 != 0)
                    {
                        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
                        self->unkbb8 = 0;
                    }

                    if (D_1B6468->unk68->unk01 <= 5)
                    {
                        Battle2CF600Object2* target = (Battle2CF600Object2*)self->unk2ec0;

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

                    break;
            }
        }
    }

    if ((value2 & 0xFF) == 5)
    {
        Battle2CF600Object3* target2 = (Battle2CF600Object3*)self->unk2f14;

        if (target2 != 0)
        {
            bool result2 = func_00243D50(D_1B6468->unk18->unkb4, self->unk2f1a, self->unk2f18, self->unk2f1c);

            if (result2 != 0)
            {
                func_002AED60(target2->unk1f0, 0);
                func_002AED00(target2->unk1f0);
                target2->unk3a9 = 1;
                target2->unk360 = 0x3D124925;
            }

            self->unk2f14 = 0;
            self->unk2f1a = -1;
            self->unk2f18 = -1;
            self->unk2f1c = -1;
        }
    }

    func_00276C80(self, value, value2);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002CF890);

struct Battle2CF9D0Object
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
};

void func_0027AE10(void* object0);

extern u8 D_1607B0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002CF9D0(Battle2CF9D0Object* self)
{
    func_0027AE10(self);
    self->unk00 = (s32)D_1607B0;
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
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002CFA60);

/** @brief Destroy the object. */
BattleClass1608D0::~BattleClass1608D0()
{
}

struct Battle2CFC70Object;

struct Battle2CFC70Object
{
    u8 unk00[0xEB];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[220];
    u8 unk36c;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

float func_003B5E00(void* object0);

void func_002CFC70(BattleClass1607B0* self)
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
        Battle2CFC70Object* target = (Battle2CFC70Object*)self->unk2ec0;

        if (target != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result && target->unk36c <= 1)
            {
                target->unkeb = 0;
                func_003B5E00(target->unk290);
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002CFD50);

struct Battle2D0080Object
{
    u8 unk00[0xEB];
    s8 unkeb;
    u8 unkec[0x278];
    float unk364;
    u8 unk368[0x4];
    s8 unk36c;
};

void func_002D0080(Battle2D0080Object* self)
{
    if (self->unk364 == 0.0f)
    {
        self->unk36c = 2;
        self->unkeb = 0;
    }

    self->unk364 += g_frame_ticks;
}

struct Battle2D00C0Object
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

void func_002D00C0(Battle2D00C0Object* self, s32 value, void* object, void* object2)
{
    func_00298760(self->unk338, object2, object, self->unk358, self->unk35c, 0, self->unk394 * self->unk390, 0, 0);
}

extern u8 D_3E0B18[];

s32 func_00473940(void* object0, void* object1);

extern u8 D_3E0B20[];

extern u8 D_3E0B28[];
extern u8 D_3E0888[];
extern u8 D_3E0B38[];

void func_002D0110(BattleClass160930* self)
{
    void* value50 = (void*)self->model;
    self->unk460 = (void*)func_00473940(value50, D_3E0B18);
    self->unk468 = (s32)lib_find_named_entry((LibEntryManager*)value50, (char*)D_3E0B20);
    self->unk46c = (s32)lib_find_named_entry((LibEntryManager*)value50, (char*)D_3E0B28);
    self->unk470 = (s32)lib_find_named_entry((LibEntryManager*)value50, (char*)D_3E0888);
    self->unk464 = (void*)func_00473940(value50, D_3E0B38);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D01A0);

/** @brief Destroy the object. */
BattleClass160930::~BattleClass160930()
{
}

struct Battle2D06A0Object;

struct Battle2D06A0Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x39];
    u8 unk39d;
    u8 unk39e[0xB];
    s8 unk3a9;
    u8 unk3aa[0xD7];
    s8 unk481;
};

float func_002440D0(void* object0, s32 value1, s32 value2);

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002D06A0(BattleClass1607B0* self)
{
    if (D_1B6468->unk68->unk01 <= 4)
    {
        Battle2D06A0Object* target2 = (Battle2D06A0Object*)self->unk2efc;

        if (target2 != 0)
        {
            if (target2->unk39d != 0)
            {
                self->unkcd1 = 0;
                self->unkcda = 0;
                func_002440D0(D_1B6468->unk18->unkb4, self->unk2f02, self->unk2f00);
                void* valuebb8 = (void*)(s32)self->unkbb8;

                if (valuebb8 != 0)
                {
                    func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
                    self->unkbb8 = 0;
                }
            }
        }
        else
        {
            self->unkcd1 = 0;
            self->unkcda = 0;
            void* valuebb82 = (void*)(s32)self->unkbb8;

            if (valuebb82 != 0)
            {
                func_002628E0(D_1B6468->unk18->unkb8, valuebb82, 3);
                self->unkbb8 = 0;
            }
        }
    }
    else
    {
        Battle2D06A0Object* target = (Battle2D06A0Object*)self->unk2efc;

        if (target != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2f02, self->unk2f00, self->unk2f04);

            if (result != 0)
            {
                target->unk3a9 = 1;
                target->unk360 = 0x3D124925;
                target->unk481 = 1;
            }

            self->unk2efc = 0;
            self->unk2f02 = -1;
            self->unk2f00 = -1;
            self->unk2f04 = -1;
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D07E0);

struct Battle2D0B70Object;

struct Battle2D0B70Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x210];
    FieldVec4A unk2b0;
    u8 unk2c0[0x78];
    Battle2D0B70Object* unk338;
};

struct Battle2D0B70Object
{
    u8 unk00[0x60];
    u8 unk60[48];
    FieldVec4A unk90;
};

float func_004CCBE0(void* object0, void* object1);

extern float D_3E0460[];

float func_003AD5A0(void* object0);

void func_002D0B70(Battle2D0B70Object2* self, s32 value)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    Battle2D0B70Object* target = self->unk338;
    self->unk90 = target->unk90;
    func_004CCBE0(&self->unk90, &vector);
    self->unk2b0 = vector;
    vu0_move_against_xyz(&vector2, target->unk60, &vector, D_3E0460[value]);
    vector2.y = func_003AD5A0(&vector2);
    self->unk60 = vector2;
}

struct Battle2D0C20Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[352];
    float unk350;
    u8 unk354[0x1B];
    s8 unk36f;
    u8 unk370[0x294];
    void* unk604;
};

void func_003B3060(void* object0, void* object1, s32 value2);

float func_002AEE70(void* object0, u8 value1);

float func_002AEF70(void* object0, float value1);

void func_002D0C20(Battle2D0C20Object* self)
{
    func_003B3060(self, self->unk604, 0);
    func_002AEE70(self->unk1f0, 0);
    func_002AEF70(self->unk1f0, 61.0f);
    self->unk350 = 15.0f;
    self->unk36f = 2;
}

struct Battle2D0C80Object;

struct Battle2D0C80Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
};

void func_003C83D0(void* object0);

u8 func_002AEEA0(void* object0, void* object1);

float func_002AEE70(void* object0, u8 value1);

float func_002AEF40(void* object0);

void func_002D0C80(BattleClass1609A0* self)
{
    s32 state;

    if (has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4) == 0)
    {
        func_003C83D0(self);

        switch (self->unk36f)
        {
            case 0:
                if (func_002AEEA0(&self->part_set, &state))
                {
                    func_002AEE70(&self->part_set, 1);
                    self->unk36f = 1;
                    return;
                }

                break;
            case 1:
                Battle2D0C80Object* target = (Battle2D0C80Object*)self->unk338;
                FieldVec4A vector = target->unk60;
                self->position = vector;
                FieldVec4A vector2 = target->unk90;
                self->rotation = vector2;
                break;
            case 2:
                if (!(func_002AEF40(&self->part_set) <= self->unk4d0))
                {
                    self->unk350 = 6.0f;
                    self->unk36f = 3;
                    return;
                }

                break;
            case 3:
                if (!(func_002AEF40(&self->part_set) <= self->unk4f8))
                {
                    self->unk350 = 20.0f;
                    self->unk36f = 4;
                    return;
                }

                break;
            case 4:
                if (!(func_002AEF40(&self->part_set) <= self->unk570))
                {
                    self->unk350 = 8.0f;
                    self->unk36f = 5;
                }

                break;
        }
    }
}

struct Battle2D0DD0Object;
struct Battle2D0DD0Object2;

struct Battle2D0DD0Object
{
    u8 unk00[0x1FA];
    s8 unk1fa;
};

struct Battle2D0DD0Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002D0DD0(BattleClass1607B0* self)
{
    self->unkcd1 = 0;
    Battle2D0DD0Object* target = (Battle2D0DD0Object*)self->unkbb8;

    if (target != 0)
    {
        target->unk1fa = 1;
    }

    Battle2D0DD0Object* target2 = (Battle2D0DD0Object*)self->unkbb8;

    if (target2 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, target2, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        Battle2D0DD0Object2* target3 = (Battle2D0DD0Object2*)self->unk2ec0;

        if (target3 != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result != 0)
            {
                target3->unk3a9 = 1;
                target3->unk360 = 0x3D124925;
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D0EB0);

/** @brief Destroy the object. */
BattleClass1609A0::~BattleClass1609A0()
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D1AA0);

struct Battle2D1D20Object;
class Battle2D1D20Object3;

struct Battle2D1D20Object2
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x134];
    u8 unk220[160];
    s32 unk2c0;
    u8 unk2c4[0xC];
    Battle2D1D20Object* unk2d0;
    Battle2D1D20Object3* unk2d4;
    s32 unk2d8;
};

struct Battle2D1D20Object
{
    u8 unk00[0x1DD];
    s8 unk1dd;
    u8 unk1de[0x4E];
    s32 unk22c;
};

class Battle2D1D20Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_160A10[];
extern u8 D_160A30[];
extern u8 D_160A6C[];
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
void* func_002D1D20(Battle2D1D20Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_160A10;
        self->unke8 = (s32)D_160A30;
        self->unk2c0 = (s32)D_160A6C;
        Battle2D1D20Object* target = self->unk2d0;

        if (target != 0)
        {
            target->unk22c--;

            if (target->unk22c <= 0)
            {
                target->unk1dd = 1;
            }

            self->unk2d0 = 0;
        }

        if (self->unk2d4 != 0)
        {
            resident_sound_stop((ResidentSound*)g_sound, self->unk2d8, 0);
            self->unk2d4->func_slot10();
            self->unk2d4 = 0;
        }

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D1E70);

void func_002D25E0(void* object)
{
    func_003B41F0((u8*)object + 0x290);
    ((u8*)object)[0x39D] = 0;
    ((u8*)object)[0x4FC] = 1;
}

struct Battle2D2620Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x49C];
    s8 unk4f0;
    u8 unk4f1[0x1F];
    s32 unk510;
};

extern u8 D_3E0888[];

void func_002D2620(Battle2D2620Object* self)
{
    self->unk510 = (s32)lib_find_named_entry((LibEntryManager*)self->unk50, (char*)D_3E0888);
    self->unk4f0 = 3;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D2660);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D2B30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D30A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D3390);

/** @brief Destroy the object. */
BattleClass160B30::~BattleClass160B30()
{
}

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002D4000(BattleClass160CC0* self)
{
    if (D_1B6468->unk68->unk01 <= 5 && self->unkcc0 < 29.0f)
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
            self->unk2ec0.release(0.035714287f);
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D4100);

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002D4790(BattleClass160CC0* self)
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
        self->unk2ec0.release(0.035714287f);
    }
    else
    {
        self->unk2ec0.object = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D4860);

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

float func_002AEF40(void* object0);

void func_002D4C80(BattleClass160CC0* self)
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
        BattleEffect* target = self->unk2ec0.object;

        if (target != 0)
        {
            bool result = self->unk2ec0.is_registered();

            if (result && func_002AEF40(&target->part_set) < 50.0f)
            {
                target->unk3a9 = 1;
                target->unk360 = 0.035714287f;
            }

            self->unk2ec0.clear();
        }
    }
    else
    {
        self->unk2ec0.object = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D4D70);

extern u8 D_3E0BB0[];

s32 func_00473940(void* object0, void* object1);

extern u8 D_3E0BC0[];

extern u8 D_3E0BD0[];

void func_002D4FB0(BattleClass160B90* self)
{
    void* value50 = (void*)self->model;
    self->unk460 = (void*)func_00473940(value50, D_3E0BB0);
    self->unk464 = lib_find_named_entry((LibEntryManager*)value50, (char*)D_3E0BC0);
    self->unk468 = lib_find_named_entry((LibEntryManager*)value50, (char*)D_3E0BD0);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D5020);

s32 func_002D51E0(void* object, s32 arg2, s32 arg3)
{
    return (u8)func_003B31B0(object, arg2, arg3) != 0;
}

/** @brief Destroy the object. */
BattleClass160B90::~BattleClass160B90()
{
}

struct Battle2D52B0Object
{
    u8 unk00[0xEB];
    s8 unkeb;
    u8 unkec[0x104];
    u8 unk1f0[380];
    s8 unk36c;
    u8 unk36d[0x30];
    u8 unk39d;
    u8 unk39e;
};

void func_003B24E0(void* object0);

float func_002AEE70(void* object0, u8 value1);

void func_002D52B0(Battle2D52B0Object* self)
{
    func_003B24E0(self);

    if (self->unk39e != 0)
    {
        func_002AEE70(self->unk1f0, 0);
        self->unk36c = 2;
    }

    if (self->unk39d != 0)
    {
        self->unkeb = 0;
        self->unk36c = 3;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D5310);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D5500);

/** @brief Destroy the object. */
BattleClass160BF0::~BattleClass160BF0()
{
}

struct Battle2D5790Object;
struct Battle2D5790Object2;

struct Battle2D5790Object
{
    u8 unk00[0x1FA];
    s8 unk1fa;
};

struct Battle2D5790Object2
{
    u8 unk00[0x479];
    s8 unk479;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002D5790(BattleClass160CC0* self)
{
    self->unkcd1 = 0;
    Battle2D5790Object* target = (Battle2D5790Object*)self->unkbb8;

    if (target != 0)
    {
        target->unk1fa = 1;
    }

    Battle2D5790Object* target2 = (Battle2D5790Object*)self->unkbb8;

    if (target2 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, target2, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        Battle2D5790Object2* target3 = (Battle2D5790Object2*)self->unk2ec0.object;

        if (target3 != 0)
        {
            bool result = self->unk2ec0.is_registered();

            if (result != 0)
            {
                target3->unk479 = 1;
            }

            self->unk2ec0.clear();
        }
    }
    else
    {
        self->unk2ec0.object = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D5870);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D5D20);

/** @brief Destroy the object. */
BattleClass160C60::~BattleClass160C60()
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D6A10);

void func_002A1390(void* object0);

extern u8 D_3E0BE0[];

extern u8 D_3E0BF0[];

void func_002D6D60(BattleClass160CC0* self)
{
    func_002A1390(self);
    self->unk2f80 = lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E0BE0);
    self->unk2f84 = (s32)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E0BF0);
}

s32 func_002785B0(void* object0, s32 value1, s32 value2, s32 value3);

float func_002AEF40(void* object0);

s32 func_00277C90(void* object0, s32 value1, s32 value2);

float func_002A0720(void* object0, s32 value1);

float func_004CF5E0(void* object0);

float func_002928D0(void* object0, void* object1, s32 value2, s32 value3);

float func_002AEF70(void* object0, float value1);

float func_002A23E0(void* object0, void* object1, float value2);

void func_002D6DB0(BattleClass160CC0* self)
{
    if (self->unk572 == 0 && func_002785B0(self, 4, 0, 1) != 0)
    {
        self->unk572 = 1;
    }

    if (!(func_002AEF40(&self->part_set) < 21.0f) && self->unk572 != 0)
    {
        self->action = 4;

        if (func_00277C90(self, (s32)self->unkd50, 4) != 0)
        {
            self->action_step = 0;
            self->unk571 = 0;
            self->unk572 = 0;
            self->unk573 = 0;
            func_002A0720(self, 5);
            FieldVec4A vector = self->unka90;
            vector.y = 0.0f;
            func_004CF5E0(&vector);
            vector.x *= 20.0f;
            vector.z *= 20.0f;
            func_002928D0(self, &vector, 0, 1);
            func_002AEF70(&self->part_set, 12.0f);
            func_002A23E0(self, self->unkd50, 0.1f);
        }
    }
}

/** Run the paired update helpers in order. */
void func_002D6ED0(void* object)
{
    func_00278EF0();
    func_002D6DB0(object);
}

/** Run the paired update helpers in order. */
void func_002D6F00(void* object)
{
    func_00278F30();
    func_002D6DB0(object);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D6F30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D7110);

void* func_00278710(s32 value0, s32 value1);

void func_002D9A30(void* object0);

void func_002D9E70(void* object0);

void func_002D8AD0(void* object0);

void func_002D4D70(void* object0);

void func_002DA6B0(void* object0);

void func_002D6A10(void* object0);

void func_002D4860(void* object0);

void func_002D9570(s32 value0);

void func_002D5870(void* object0);

void func_002D4100(s32 value0);

void func_002D7440(BattleClass160CC0* self)
{
    if (self->unkcd0 == 0 || func_00278710((s32)self, 0) == 0)
    {
        switch (self->unkcdf)
        {
            case 0x29:
                func_002D9A30(self);
                return;
            case 0x2A:
                func_002D9E70(self);
                return;
            case 0x2B:
                func_002D8AD0(self);
                return;
            case 0x2C:
                func_002D4D70(self);
                return;
            case 0x2D:
                func_002DA6B0(self);
                return;
            case 0x2E:
                func_002D6A10(self);
                return;
            case 0x2F:
                func_002D4860(self);
                return;
            case 0x30:
                func_002D9570((s32)self);
                return;
            case 0x31:
                func_002D5870(self);
                return;
            case 50:
                func_002D4100((s32)self);
                break;
        }
    }
}

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

float func_002AEF70(void* object0, float value1);

float func_002AEE70(void* object0, u8 value1);

void func_002D7540(BattleClass160CC0* self)
{
    self->unkcd1 = 0;
    self->unkcda = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;
    BattleClass160CC0* self2 = self;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self2->unkbb8 = 0;
    }

    self2->unk2f28.release(0.035714287f);

    self2->unk2f34.release(0.035714287f);

    for (s32 i = 0; i < 4; i++)
    {
        BattleEffect* target3 = self2->unk2f40[i].object;

        if (target3 != 0)
        {
            bool result3 = self2->unk2f40[i].is_registered();

            if (result3 && target3->unk36c <= 1)
            {
                target3->unk36c = 2;
                func_002AEF70(&target3->part_set, 82.0f);
                func_002AEE70(&target3->part_set, 0);
            }

            self2->unk2f40[i].clear();
        }
    }
}

struct FieldByte2F88
{
    u8 unk00[0x2F88];
    u8 value;
};

void func_002D76F0(void* receiver)
{
    FieldByte2F88* object = (FieldByte2F88*)receiver;
    func_002919A0(receiver);
    object->value = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D7720);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D7B00);

u8 func_00278710(void* object0, s32 value1);

void func_00275790(void* object0, float value1);

void* func_002AEF10(void* object0);

void func_002D7B00(void* object0, s32 value1);

s32 func_00277C90(void* object0, s32 value1, s32 value2);

void func_00278330(void* object0);

void func_002D7E00(BattleClass160CC0* self)
{
    u8 value561 = self->action;

    if (0 <= value561 && value561 <= 5 && func_00278710(self, 4) & 0xFF)
    {
        self->unkcd0 = 1;
        return;
    }

    switch (value561)
    {
        case 0xC:
            func_00275790(self, 15.0f);

            if (func_002AEF10(&self->part_set) == 0)
            {
                return;
            }

            self->func_slot28();
            return;
        case 0xD:
            func_002D7B00(self, 2);
            return;
        case 3:
            if (self->unk571 == 0)
            {
                self->unk571 = 3;
            }

            func_002D7B00(self, self->unk571);

            if (self->unk2f88 != 0 && self->unk571 <= 5)
            {
                self->action_step = 0;
                self->unk571++;
                self->unk2f88 = 0;
                return;
            }

            break;
        case 4:
            self->action = 2;
            self->unk573 = 1;
            self->unk2f8b = 1;
        case 2:
            if (self->unk573 == 0)
            {
                FieldVec4A vector = self->position;
                FieldVec4A vector2 = self->target->position;

                if (!(vector.y - vector2.y < 150.0f))
                {
                    self->action = 3;
                    func_00277C90(self, (s32)self->target, 3);
                    return;
                }

                self->unk573++;
            }

            func_002D7B00(self, 0);
            return;
        case 8:
            func_002D7B00(self, 1);
            return;
        default:
            func_00278330(self);
            break;
    }
}

struct Battle2D7FF0Object;
struct Battle2D7FF0Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
    u8 unk3aa[0xC2];
    u8 unk46c;
};

void func_002D8A00(void* object0);

void func_002D4C80(void* object0);

void func_002DA5F0(void* object0);

float func_002628E0(void* object0, void* object1, s32 value2);

void func_002D4790(void* object0);

void func_002D5790(void* object0);

void func_002D4000(void* object0);

void func_00276C80(void* object0, s32 value1, s32 value2);

void func_002D7FF0(BattleClass160CC0* self, s32 value, s32 value2)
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
                case 0x2B:
                    func_002D8A00(self);
                    break;
                case 0x2C:
                    func_002D4C80(self);
                    break;
                case 0x2D:
                    func_002DA5F0(self);
                    break;
                case 0x2E:
                    if (D_1B6468->unk68->unk01 <= 5)
                    {
                        Battle2D7FF0Object* target = (Battle2D7FF0Object*)self->unk2f28.object;

                        if (target != 0 && target->unk46c == 0)
                        {
                            self->unkcd1 = 0;
                            self->unkcda = 0;
                            void* valuebb8 = self->unkbb8;

                            if (valuebb8 != 0)
                            {
                                func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
                                self->unkbb8 = 0;
                            }

                            target->unk3a9 = 1;
                            target->unk360 = 0x3EAAAAAB;
                            self->unk2f28.object = 0;
                        }
                    }

                    break;
                case 0x2F:
                    func_002D4790(self);
                    break;
                case 0x30:
                    self->unkcd1 = 0;
                    self->unkcda = 0;
                    void* valuebb82 = self->unkbb8;

                    if (valuebb82 != 0)
                    {
                        func_002628E0(D_1B6468->unk18->unkb8, valuebb82, 3);
                        self->unkbb8 = 0;
                    }

                    if (D_1B6468->unk68->unk01 <= 5 && self->action_step <= 1)
                    {
                        BattleEffect* target2 = self->unk2f34.object;

                        if (target2 != 0)
                        {
                            target2->unkeb = 0;
                            target2->unk39d = 1;
                            self->unk2f34.object = 0;
                        }
                    }

                    break;
                case 0x31:
                    func_002D5790(self);
                    break;
                case 50:
                    func_002D4000(self);
                    break;
                default:
                    self->unkcd1 = 0;
                    void* valuebb83 = self->unkbb8;

                    if (valuebb83 != 0)
                    {
                        func_002628E0(D_1B6468->unk18->unkb8, valuebb83, 3);
                        self->unkbb8 = 0;
                    }

                    break;
            }
        }
    }

    self->unk2f8b = 0;
    func_00276C80(self, value, value2);
}

float func_002D7720(void* object0);

void func_0027A6A0(void* object0);

void func_002D8230(BattleClass160CC0* self)
{
    if (self->unk544_bits.bit5 != 0)
    {
        if (self->unk2f89 != 0)
        {
            func_002D7720(self);
        }

        s32 state = (D_1B6468->unk68->unk02 & 0x13) != 0;

        if (state == 0)
        {
            self->unk2f89 = 0;
        }

        func_0027A6A0(self);

        if (state == 0 && self->unkcd1 != 0)
        {
            switch (self->unkcdf)
            {
                case 0x2E:
                    float scale = self->unkcc0 + g_frame_ticks;
                    self->unkcc0 = scale;

                    if (!(scale < 263.0f))
                    {
                        self->unkcd1 = 0;
                        self->unkcda = 0;
                        return;
                    }

                    break;
                case 0x30:
                    float scale2 = self->unkcc0 + g_frame_ticks;
                    self->unkcc0 = scale2;

                    if (!(scale2 < 145.0f))
                    {
                        self->unkcd1 = 0;
                        self->unkcda = 0;
                        return;
                    }

                    break;
                case 50:
                    float scale3 = self->unkcc0 + g_frame_ticks;
                    self->unkcc0 = scale3;

                    if (!(scale3 < self->unk2f24))
                    {
                        self->unkcd1 = 0;
                        self->unkcda = 0;
                    }

                    break;
            }
        }
    }
}

struct Battle2D8380Object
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
    u8 unk2ef0[0x38];
    s32 unk2f28;
    u8 unk2f2c[0x8];
    s32 unk2f34;
    u8 unk2f38[0x8];
    s32 unk2f40;
    u8 unk2f44[0x8];
    s32 unk2f4c;
    u8 unk2f50[0x8];
    s32 unk2f58;
    u8 unk2f5c[0x8];
    s32 unk2f64;
    u8 unk2f68[0x21];
    s8 unk2f89;
    u8 unk2f8a[0x1];
    s8 unk2f8b;
};

void func_0027AE10(void* object0);

extern u8 D_160CC0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002D8380(Battle2D8380Object* self)
{
    func_0027AE10(self);
    self->unk00 = (s32)D_160CC0;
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
    self->unk2f28 = 0;
    self->unk2f34 = 0;
    self->unk2f40 = 0;
    self->unk2f4c = 0;
    self->unk2f58 = 0;
    self->unk2f64 = 0;
    self->unk2f89 = 0;
    self->unk2f8b = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D8420);

struct Battle2D84D0Object
{
    u8 unk00[0x338];
    void* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x34];
    float unk394;
};

float func_00298760(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

void func_002D84D0(Battle2D84D0Object* self, void* object, void* object2, void* object3)
{
    func_00298760(self->unk338, object3, object2, self->unk358, self->unk35c, object, 256.0f * self->unk394, 0, 0);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D8520);

struct Battle2D85C0Object
{
    u8 unk00[0x368];
    s32 unk368;
    u8 unk36c;
};

void func_002D85C0(Battle2D85C0Object* self)
{
    if (self->unk36c < 2)
    {
        self->unk36c = 6;
        self->unk368 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D85E0);

/** @brief Destroy the object. */
BattleClass160DE0::~BattleClass160DE0()
{
}

struct Battle2D89B0Object
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0xC0];
    s8 unk36c;
};

s32 func_003B3430(void* object0);

extern u8 D_160DE0[];

extern u8 D_160E04[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002D89B0(Battle2D89B0Object* self)
{
    func_003B3430(self);
    self->unk00 = (s32)D_160DE0;
    self->unk2a8 = (s32)D_160E04;
    self->unk36c = 0;
    return self;
}

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002D8A00(BattleClass160CC0* self)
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
        BattleEffect* target = self->unk2ec0.object;

        if (target != 0)
        {
            bool result = self->unk2ec0.is_registered();

            if (result && target->unk36c <= 1)
            {
                target->unk36c = 6;
                target->unk368 = 0.0f;
            }

            self->unk2ec0.clear();
        }
    }
    else
    {
        self->unk2ec0.object = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D8AD0);

struct Battle2D8E10Object;

struct Battle2D8E10Object2
{
    u8 unk00[0x1F0];
    u8 unk1f0[372];
    float unk364;
    u8 unk368[0x5];
    s8 unk36d;
    u8 unk36e[0xF6];
    Battle2D8E10Object* unk464;
    u8 unk468[0x10];
    s8 unk478;
};

struct Battle2D8E10Object
{
    u8 unk00[0xEB];
    s8 unkeb;
};

float func_002AEF70(void* object0, float value1);

void func_002D8E10(Battle2D8E10Object2* self)
{
    if (self->unk364 == 0.0f)
    {
        func_002AEF70(self->unk1f0, 168.0f);
        self->unk36d = 2;
        Battle2D8E10Object* target = self->unk464;

        if (target != 0)
        {
            target->unkeb = 0;
            self->unk478 = 0;
        }
    }

    self->unk364 += g_frame_ticks;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D8E80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D90D0);

struct Battle2D9350Object;

struct Battle2D9350Object3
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
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xF];
};

struct Battle2D9350Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x240];
    u8 unk2b0[132];
    s32 unk334;
    s32 unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x46];
    s8 unk39a;
    u8 unk39b[0xC9];
    Battle2D9350Object* unk464;
    s16 unk468;
    s16 unk46a;
    s32 unk46c;
    s32 unk470;
    s32 unk474;
};

struct Battle2D9350Object
{
    u8 unk00[0x298];
    s32 unk298;
    s32 unk29c;
};

struct Battle2D9350Object4
{
    u8 unk00[0x10];
};

u8 func_003B31B0(void* object0, void* object1, s32 value2);

float func_003AD5A0(void* object0);

void func_004CEE30(void* object0, void* object1, float value2);

s32 func_003AC3F0(void* object0);

s32 func_002D9350(Battle2D9350Object2* self, void* object, s32 value)
{
    Battle2D9350Object3 data;
    FieldVec4A vector;
    FieldVec4A vector2;
    Battle2D9350Object4 data2;

    if (func_003B31B0(self, object, value) == 0)
    {
        return 0;
    }

    data.unk1c = 0;
    data.unk18 = 0;
    data.unk10 = 0;
    data.unk14 = 0;
    data.unk30 = 0;
    data.unk00 = 0;
    data.unk04 = self->unk470;
    data.unk08 = self->unk474;
    vector = self->unk60;
    float result = func_003AD5A0(&vector);
    data.unk0c = (s32)&vector;
    vector.y = result;
    clear_vector((LibVector4*)&vector2);
    func_004CEE30(&vector2, self->unk2b0, 0.0f);
    lib_quaternion_from_euler((FieldVec4B*)&data2, (float*)&vector2);
    data.unk14 = (s32)&data2;
    data.unk20 = self->unk338;
    data.unk24 = self->unk334;
    data.unk30 = 1;
    Battle2D9350Object* target = (Battle2D9350Object*)func_003AC3F0(&data);

    if (target != 0)
    {
        target->unk298 = 0;
        target->unk29c = 0;
        self->unk468 = data.unk28;
        self->unk46a = data.unk2a;
        self->unk46c = data.unk2c;
    }

    self->unk464 = target;
    self->unk350 = 6.0f;
    self->unk39a = 2;
    return 1;
}

/** @brief Destroy the object. */
BattleClass160E50::~BattleClass160E50()
{
}

struct Battle2D9510Object
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1B4];
    s32 unk460;
    s32 unk464;
    u8 unk468[0x10];
    s8 unk478;
};

s32 func_003B3430(void* object0);

extern u8 D_160E50[];

extern u8 D_160E74[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002D9510(Battle2D9510Object* self)
{
    func_003B3430(self);
    self->unk00 = (s32)D_160E50;
    self->unk2a8 = (s32)D_160E74;
    self->unk464 = 0;
    self->unk460 = 0x401A7B96;
    self->unk478 = 1;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D9570);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D9A30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002D9E70);

struct Battle2DA5F0Object;

struct Battle2DA5F0Object
{
    u8 unk00[0x1DD];
    s8 unk1dd;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002DA5F0(BattleClass160CC0* self)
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
        Battle2DA5F0Object* target = (Battle2DA5F0Object*)self->unk2ec0.object;

        if (target != 0)
        {
            bool result = self->unk2ec0.is_registered();

            if (result != 0)
            {
                target->unk1dd = 1;
            }

            self->unk2ec0.clear();
        }
    }
    else
    {
        self->unk2ec0.object = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DA6B0);

struct Battle2DB080Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[192];
    u8 unk2b0[136];
    s32 unk338;
    u8 unk33c[0x33];
    s8 unk36f;
    u8 unk370[0x116];
    s8 unk486;
    u8 unk487[0x27];
    s8 unk4ae;
};

s32 func_002AED60(void* object0, u8 value1);

float func_002AEF70(void* object0, float value1);

float func_003AD5A0(void* object0);

void func_002DB080(Battle2DB080Object* self, s8 value, float amount)
{
    FieldVec4A vector;
    self->unk36f = value;

    if ((u8)value == 10)
    {
        func_002AED60(self->unk1f0, 1);
        self->unk486 = 1;
    }
    else
    {
        func_002AEF70(self->unk1f0, 155.0f);
        self->unk4ae = 1;
    }

    vu0_move_against_xyz(&vector, (void*)(self->unk338 + 0x60), self->unk2b0, amount);
    vector.y = func_003AD5A0(&vector);
    self->unk60 = vector;
}

struct Battle2DB130Object2
{
    u8 unk00[0xEB];
    s8 unkeb;
    u8 unkec[0x104];
    u8 unk1f0[160];
    u8 unk290[20];
    u8 unk2a4;
    u8 unk2a5[0xCA];
    u8 unk36f;
    u8 unk370[0x2D];
    s8 unk39d;
};

struct Battle2DB130ObjectBase
{
    u8 unk00[0x18];
};

class Battle2DB130Object : public Battle2DB130ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

void func_003C83D0(void* object0);

s32 func_002AED30(void* object0);

float func_003B5E00(void* object0);

u32 func_003B5CC0(void* object0);

void func_002DB130(Battle2DB130Object2* self)
{
    if (has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4) == 0)
    {
        func_003C83D0(self);

        switch (self->unk36f)
        {
            case 10:
                if (func_002AED30(self->unk1f0) != 0)
                {
                    self->unkeb = 0;
                    func_003B5E00(self->unk290);
                    self->unk36f++;
                    return;
                }

                break;
            case 0xB:
                if (func_003B5CC0(self->unk290) == 0)
                {
                    self->unk39d = 1;
                    ((Battle2DB130Object*)self->unk290)->func_slot0C();
                }

                break;
        }
    }
}

struct Battle2DB1F0Object;

struct Battle2DB1F0Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002DB1F0(BattleClass161070* self)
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
        Battle2DB1F0Object* target = (Battle2DB1F0Object*)self->unk2ec0;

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DB2C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DB8F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DBCD0);

struct Battle2DBFB0Object;

struct Battle2DBFB0Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002DBFB0(BattleClass161070* self)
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
        Battle2DBFB0Object* target = (Battle2DBFB0Object*)self->unk2ec0;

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DC080);

void func_002DC4E0(void* receiver)
{
    N57Owner600text_002CF600* object = (N57Owner600text_002CF600*)receiver;
    func_002AE3F0(receiver);
    object->unk600 = func_473390(object->unk50, D_3E0B60);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DC520);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DC9C0);

struct Battle2DCBC0Object;

struct Battle2DCBC0Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

float func_002628E0(void* object0, void* object1, s32 value2);

float func_002AEF40(void* object0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002DCBC0(BattleClass161070* self)
{
    self->unkcd1 = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    Battle2DCBC0Object* target = (Battle2DCBC0Object*)self->unk2ec0;

    if (target != 0)
    {
        if (func_002AEF40(&self->part_set) < 77.0f)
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
            return;
        }

        self->unk2ec0 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DCCA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DD200);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DD310);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DD690);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DDC90);

#pragma push
#pragma optimization_level 4
/** @brief Destroy the look-at transform and its transform base. */
LibLookAtTransform::~LibLookAtTransform()
{
}
#pragma pop

/** Packed four-component value initialized to the identity quaternion. */
union BattleQuaternionView
{
    unsigned __int128 packed;
    u32 components[4];
};

void func_002DE140(BattleQuaternionView* value);

void func_002DE140(BattleQuaternionView* value)
{
    value->packed = 0;
    value->components[3] = 0x3F800000;
}

struct BattleVector4View
{
    float x;
    float y;
    float z;
    float w;
};

BattleVector4View* func_002DE150(BattleVector4View* value, float component)
{
    value->x = component;
    value->y = component;
    value->z = component;
    value->w = component;
    return value;
}

#pragma push
#pragma optimization_level 4
/** @brief Initialize the transform without a look-at target or roll. */
LibLookAtTransform::LibLookAtTransform()
{
    look_at_target = 0;
    roll_angle = 0.0f;
}
#pragma pop

class Battle2DE1B0Object2;

struct Battle2DE1B0Object3
{
    s32 unk00;
    u8 unk04[0x28C];
    u8 unk290[24];
    s32 unk2a8;
    u8 unk2ac[0x1B8];
    s32 unk464[2];
    Battle2DE1B0Object2* unk46c;
};

struct Battle2DE1B0ObjectBase
{
    u8 unk00[0x18];
};

class Battle2DE1B0Object : public Battle2DE1B0ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle2DE1B0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_161010[];
extern u8 D_161034[];
extern u8 D_16F580[];
extern u8 D_16F5A4[];

void func_003B5F70(void* object0, s32 value1);

void func_002AEB40(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002DE1B0(Battle2DE1B0Object3* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_161010;
        self->unk2a8 = (s32)D_161034;

        for (s32 i = 0; i < 2; i++)
        {
            s32 value464 = self->unk464[i];

            if (value464 != 0)
            {
                ((Battle2DE1B0Object*)(value464 + 0x820))->func_slot0C();
                self->unk464[i] = 0;
            }
        }

        Battle2DE1B0Object2* target = self->unk46c;

        if (target != 0)
        {
            target->func_slot10();
            self->unk46c = 0;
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

struct Battle2DE2C0Object;

struct Battle2DE2C0Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x97];
    s8 unkeb;
    u8 unkec[0x1A4];
    u8 unk290[216];
    float unk368;
    u8 unk36c;
    u8 unk36d[0x1];
    s8 unk36e;
    u8 unk36f[0x101];
    s32 unk470;
};

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

float func_003B5E00(void* object0);

extern u8 D_3E0D28[];

void func_002DE2C0(BattleClass161070* self)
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
        Battle2DE2C0Object* target = (Battle2DE2C0Object*)self->unk2ec0;

        if (target != 0)
        {
            bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

            if (result && target->unk36c == 0)
            {
                target->unk36e = 1;
                target->unkeb = 0;
                func_003B5E00(target->unk290);

                if (!(target->unk368 < 14.0f))
                {
                    target->unk470 = (s32)lib_find_named_entry((LibEntryManager*)target->unk50, (char*)D_3E0D28);
                }

                target->unk368 = 0.0f;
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DE3D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DE6F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DE8A0);

u8 func_00278710(void* object0, s32 value1);

void func_002DE3D0(void* object0);

void func_002E0040(void* object0);

void func_002DF7D0(s32 value0);

void func_002DCCA0(void* object0);

void func_002DB2C0(void* object0);

void func_002E0520(void* object0);

void func_002E0CF0(void* object0);

void func_002DC080(void* object0);

void func_002E1EB0(void* object0);

void func_002E18D0(s32 value0);

void func_002DEB60(BattleClass161070* self)
{
    if (self->unkcd0 == 0 || !func_00278710(self, 0))
    {
        switch (self->unkcdf)
        {
            case 0x34:
                func_002DE3D0(self);
                return;
            case 0x35:
                func_002E0040(self);
                return;
            case 0x36:
                func_002DF7D0((s32)self);
                return;
            case 0x37:
                func_002DCCA0(self);
                return;
            case 0x38:
                func_002DB2C0(self);
                return;
            case 0x39:
                func_002E0520(self);
                return;
            case 0x3A:
                func_002E0CF0(self);
                return;
            case 0x3B:
                func_002DC080(self);
                return;
            case 60:
                func_002E1EB0(self);
                return;
            case 0x3D:
                func_002E18D0((s32)self);
                break;
        }
    }
}

struct Battle2DEC60Object;

struct Battle2DEC60Object
{
    u8 unk00[0xEB];
    s8 unkeb;
    u8 unkec[0x104];
    u8 unk1f0[1];
};

void func_002DE2C0(void* object0);

void func_002DFF70(void* object0);

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

float func_002AEF70(void* object0, float value1);

void func_002DCBC0(void* object0);

void func_002DB1F0(void* object0);

void func_002E0450(void* object0);

void func_002E0C20(void* object0);

void func_002DBFB0(void* object0);

void func_002E1DE0(void* object0);

void func_002E1800(void* object0);

void func_00276C80(void* object0, s32 value1, s32 value2);

void func_002DEC60(BattleClass161070* self, s32 value, s32 value2)
{
    if (self->unkcd1 != 0)
    {
        u32 state = value & 0xFF;

        if (state - 6 > 1 && state != 0x10)
        {
            if (self->unkcd7 != 0 && state == 0xFF)
            {
                goto block_6;
            }
        }
        else
        {
        block_6:
            u8 valuecdf = self->unkcdf;

            switch (valuecdf)
            {
                case 0x34:
                    func_002DE2C0(self);
                    break;
                case 0x35:
                    func_002DFF70(self);
                    break;
                case 0x36:
                    self->unkcd1 = 0;
                    void* valuebb8 = (void*)(s32)self->unkbb8;

                    if (valuebb8 != 0)
                    {
                        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
                        self->unkbb8 = 0;
                    }

                    Battle2DEC60Object* target = (Battle2DEC60Object*)self->unk2ec0;

                    if (target != 0)
                    {
                        bool result = func_00243D50(D_1B6468->unk18->unkb4, self->unk2ec6, self->unk2ec4, self->unk2ec8);

                        if (result != 0)
                        {
                            target->unkeb = 1;
                            func_002AEF70(target->unk1f0, 27.0f);
                        }

                        self->unk2ec0 = 0;
                    }

                    break;
                case 0x37:
                    func_002DCBC0(self);
                    break;
                case 0x38:
                    func_002DB1F0(self);
                    break;
                case 0x39:
                    func_002E0450(self);
                    break;
                case 0x3A:
                    func_002E0C20(self);
                    break;
                case 0x3B:
                    func_002DBFB0(self);
                    break;
                case 60:
                    func_002E1DE0(self);
                    break;
                case 0x3D:
                    func_002E1800(self);
                    break;
                default:
                    self->unkcd1 = 0;
                    void* valuebb82 = (void*)(s32)self->unkbb8;

                    if (valuebb82 != 0)
                    {
                        func_002628E0(D_1B6468->unk18->unkb8, valuebb82, 3);
                        self->unkbb8 = 0;
                    }

                    break;
            }
        }
    }

    func_00276C80(self, value, value2);
}

void func_002DEE60(u8* object, void* context)
{
    if (object[0xCD1] != 0) {
        if (object[0xCDF] == 0x36) {
            func_002DF130(object, context);
        }
    }
}

struct Battle2DEEA0Object
{
    s32 unk00;
    u8 unk04[0x660];
    float unk664;
    u8 unk668[0x34];
    float unk69c;
    u8 unk6a0[0x2820];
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

extern u8 D_161070[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002DEEA0(Battle2DEEA0Object* self)
{
    func_0027AE10(self);
    self->unk00 = (s32)D_161070;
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
    self->unk69c = 10.0f;
    self->unk664 = 0.75f;
    return self;
}

void func_002AE3F0(void* object0);

extern u8 D_3E0D98[];

s32 func_00473940(void* object0, void* object1);

extern u8 D_3E0DA0[];

void func_002DEF30(BattleClass161190* self)
{
    func_002AE3F0(self);
    self->unk460 = (void*)func_00473940(self->model, D_3E0D98);
    self->unk464 = (void*)func_00473940(self->model, D_3E0DA0);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DEF80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DF130);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DF310);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002CF600", func_002DF5C0);
