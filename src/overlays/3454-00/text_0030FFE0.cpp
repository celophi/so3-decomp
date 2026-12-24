#include "include_asm.h"
#include "types.h"
#include "overlays/3454-00/battle_objects.h"
#include "overlays/lib/animation.h"
#include "main/resident_data.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/lib/vector.h"
#include "main/sound.h"
#include "main/main.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/3454-00/battle_checks.h"
#include "main/object.h"
#include "overlays/3454-00/battle_random.h"

void func_0031DD20(void* object, s32 value);

struct Battle30FFE0Object;

struct Battle30FFE0Object2
{
    u8 unk00[0x90];
    FieldVec4A unk90;
    u8 unka0[0x210];
    float unk2b0;
    u8 unk2b4[0x4];
    float unk2b8;
    u8 unk2bc[0x25C];
    s32 unk518;
    float unk51c;
    float unk520;
    Battle30FFE0Object* unk524;
};

struct Battle30FFE0Object
{
    u8 unk00[0x7D4];
    float unk7d4;
};

float func_004CC2D0(void* object0, float value1);

float func_003C8B30(void* object0);

void func_0030FFE0(Battle30FFE0Object2* self)
{
    FieldVec4A vector;
    BattleData_68* target2 = D_1B6468->unk68;

    if (target2->unk02 == 0 && target2->unk01 < 9)
    {
        if (self->unk518 == 0)
        {
            float value2b0 = self->unk2b0;
            float value2b8 = self->unk2b8;
            func_004CC2D0(&vector, self->unk51c);
            self->unk2b0 = value2b0 * vector.z + value2b8 * vector.w;
            self->unk2b8 = value2b0 * -vector.w + value2b8 * vector.z;
        }
        else
        {
            Battle30FFE0Object* target = self->unk524;

            if (target != 0)
            {
                target->unk7d4 = 0.033333335f * self->unk520;
                float scale = self->unk520 + g_frame_ticks;
                self->unk520 = scale;

                if (!(scale <= 30.0f))
                {
                    self->unk520 = 0.0f;
                }
            }
        }
    }

    FieldVec4A vector2 = self->unk90;
    func_003C8B30(self);
    self->unk90 = vector2;
}

struct Battle3100F0Object2;

struct Battle3100F0Object4
{
    u8 unk00[0x55E];
    u8 unk55e;
    u8 unk55f[0x2];
    u8 unk561;
    u8 unk562[0x6EA];
    Battle3100F0Object2* unkc4c;
    u8 unkc50[0x2350];
    s32 unk2fa0;
    s32 unk2fa4;
    s32 unk2fa8;
    s32 unk2fac;
};

struct Battle3100F0Object
{
    u8 unk00[0x58];
    s32 unk58;
    u8 unk5c[0x2D8];
    s32 unk334;
    u8 unk338[0x18];
    float unk350;
    u8 unk354[0x46];
    s8 unk39a;
    u8 unk39b[0x255];
    s32 unk5f0;
};

struct Battle3100F0Object2
{
    u8 unk00[0x30];
    u8 unk30[38];
    u16 unk56;
};

struct Battle3100F0Object3
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

extern u8 D_3E3340[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

void func_003C8350(void* object0, s32 value1);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_003C82D0(void* object0, s32 value1, u32 value2);

void func_003100F0(Battle3100F0Object4* self, void* object, s32 value)
{
    if (D_1B6468->unk68->unk01 <= 4 && self->unk55e == 0xC)
    {
        u8 value561 = self->unk561;
        self->unk561 = 0x15;
        Battle3100F0Object* target = (Battle3100F0Object*)func_0027BF90(self, D_3E3340, 4, object, 0, 0, 0, 20.0f);
        self->unk561 = value561;

        if (target != 0)
        {
            Battle3100F0Object2* target3 = self->unkc4c;
            Battle3100F0Object3* target2 = (Battle3100F0Object3*)target3->unk30;
            func_003C8350(target, 0);
            target->unk5f0 = 0;
            func_003C8390(target, 4, (float)(u32)target2->unk02, (float)(u32)target2->unk04);

            if (!(func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa8, self->unk2fa0, self->unk2fa4) & 0xFF))
            {
                self->unk2fa0 = -1;
                self->unk2fa4 = -1;
                self->unk2fa8 = -1;
                self->unk2fac = 0;
            }

            void* value2fac = (void*)self->unk2fac;

            if (is_other_object(value2fac, 0) != 0)
            {
                func_003C82D0(value2fac, 0, target3->unk56);
            }

            target->unk334 = value;
            target->unk350 = 20.0f;
            target->unk39a = 2;
            resident_sound_play_at((ResidentSound*)g_sound, 0x1BD, (ResidentSoundEmitter*)target->unk58, 0, 0, 0x7F, 0);
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_003102C0);

/** @brief Destroy the object. */
BattleClass163390::~BattleClass163390()
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_00310730);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_00310BD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_00311C60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_00311FD0);

struct Battle312850Object2;
struct Battle312850Object3;

struct Battle312850Object2
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x3C];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[332];
    s32 unk33c;
    u8 unk340[0x6A];
    s8 unk3aa;
};

struct Battle312850Object3
{
    u8 unk00[0x28];
    u8 unk28[44];
    u16 unk54;
};

struct Battle312850Object4
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E32B0[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

extern u8 D_3E3AE8[];

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

void func_003C8240(void* object0, s32 value1, u32 value2);

void func_003C8300(void* object0, s32 value1, float value2, float value3);

void func_003C82D0(void* object0, s32 value1, u32 value2);

extern u8 D_3E3B98[];

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

s32 func_003ACE50(void* object0, void* object1);

float func_002AEF40(void* object0);

float func_002A23E0(void* object0, void* object1, float value2);

extern float D_3E32C0[];

void func_0027D8A0(void* object0);

void func_00312850(BattleClass163420* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    u8 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            void* state = &self->unkcc0;

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f90.pool, self->unk2f90.slot, self->unk2f90.serial) == 0)
            {
                self->unk2f90.slot = -1;
                self->unk2f90.serial = -1;
                self->unk2f90.pool = -1;
                self->unk2f90.object = 0;
            }

            BattleEffect* target = self->unk2f90.object;

            if (is_other_object(target, 0) != 0)
            {
                target->func_slot20(2, 0, 0, 0.0f);
                self->unk2fa0.object = (BattleClass170160*)func_0027BF90(self, D_3E32B0, 4, &self->position, &self->rotation, 0, &self->unk2fa0.slot, 20.0f);

                if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa0.pool, self->unk2fa0.slot, self->unk2fa0.serial) == 0)
                {
                    self->unk2fa0.slot = -1;
                    self->unk2fa0.serial = -1;
                    self->unk2fa0.pool = -1;
                    self->unk2fa0.object = 0;
                }

                Battle312850Object2* target2 = (Battle312850Object2*)self->unk2fa0.object;

                if (is_other_object(target2, 0) != 0)
                {
                    target2->unk3aa = 1;
                    target2->unk33c = (s32)lib_find_named_entry((LibEntryManager*)target2->unk50, (char*)D_3E3AE8);
                    Battle312850Object3* target6 = (Battle312850Object3*)self->action_data[self->action];
                    Battle312850Object4* target7 = (Battle312850Object4*)target6->unk28;
                    s32 value2 = target7->unk02;
                    float scale = (float)(u32)value2;
                    s32 value4 = target7->unk04;
                    float scale2 = (float)(u32)value4;
                    s32 result = func_003C8390((Battle312850Object2*)self->unk2fa0.object, 8, scale, scale2);
                    func_003C8240((Battle312850Object2*)self->unk2fa0.object, result, 0xFF);
                    func_003C8300((Battle312850Object2*)self->unk2fa0.object, result, 20.0f, 32.0f);
                    func_003C82D0((Battle312850Object2*)self->unk2fa0.object, result, target6->unk54);
                    self->unk2fe0 = (s32)lib_find_named_entry((LibEntryManager*)((Battle312850Object2*)(Battle312850Object2*)self->unk2fa0.object)->unk50, (char*)D_3E3B98);
                    Battle312850Object2* target3 = (Battle312850Object2*)self->unk2fa0.object;
                    func_003B3060(target3, (void*)func_001F24C0(state, 0x3D), 0);
                }

                self->unk3024 = 30.0f;
                self->unk301c = 1.0f;
                self->unk3020 = 0.5f;
            }

            self->unk302c = func_003ACE50(self, (void*)func_001F24C0(state, 60));
            self->action_step++;
            self->unk571 = 0;
            break;
        case 1:
            if (!(func_002AEF40(&self->part_set) < 136.0f))
            {
                func_002A23E0(self, self->target, 0.1f);
                self->action_step++;
            }

            break;
        case 2:
            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa0.pool, self->unk2fa0.slot, self->unk2fa0.serial) == 0)
            {
                self->unk2fa0.slot = -1;
                self->unk2fa0.serial = -1;
                self->unk2fa0.pool = -1;
                self->unk2fa0.object = 0;
            }

            Battle312850Object2* target4 = (Battle312850Object2*)self->unk2fa0.object;

            if (is_other_object(target4, 0) != 0)
            {
                target4->unk90 = self->rotation;

                if (!(func_002AEF40(&self->part_set) < 144.0f))
                {
                    self->action_step++;
                }
            }
            else
            {
                self->action_step++;
            }

            break;
        case 3:
            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa0.pool, self->unk2fa0.slot, self->unk2fa0.serial) == 0)
            {
                self->unk2fa0.slot = -1;
                self->unk2fa0.serial = -1;
                self->unk2fa0.pool = -1;
                self->unk2fa0.object = 0;
            }

            Battle312850Object2* target5 = (Battle312850Object2*)self->unk2fa0.object;

            if (is_other_object(target5, 0) != 0)
            {
                if (!(func_002AEF40(target5->unk1f0) < D_3E32C0[self->unk571]))
                {
                    resident_sound_play_at((ResidentSound*)g_sound, 0x1BD, (ResidentSoundEmitter*)self->unk2fe0, 0, 0, 0x7F, 0);
                    self->unk571++;
                }
            }
            else
            {
                self->action_step++;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_00312D00);

struct Battle312E90Object;

struct Battle312E90Object4Bits545
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle312E90Object4
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x4];
    s32 unk58;
    u8 unk5c[0x4];
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[853];
    union
    {
        u8 unk545;
        Battle312E90Object4Bits545 unk545_bits;
    };
    u8 unk546[0x1B];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    Battle312E90Object* unkbf8[2282];
    s32 unk2fa0;
    s32 unk2fa4;
    s32 unk2fa8;
    void* unk2fac;
};

struct Battle312E90Object
{
    u8 unk00[0x20];
    u8 unk20[8];
    u8 unk28[44];
    u16 unk54;
};

struct Battle312E90Object2
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

struct Battle312E90Object3
{
    u8 unk00[0x2];
    u16 unk02;
};

void func_002ABCA0(void* object0);

extern u8 D_3E3270[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

void func_003C82D0(void* object0, s32 value1, u32 value2);

float func_002AEF40(void* object0);

void func_00310730(void* object0);

u8 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_00312E90(Battle312E90Object4* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk2fac = 0;
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
        case 0:
            func_002ABCA0(self);
            self->unk2fac = (void*)func_0027BF90(self, D_3E3270, 4, self->unk60, self->unk90, self->unk50, &self->unk2fa0, 30.0f);

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa8, self->unk2fa0, self->unk2fa4) == 0)
            {
                self->unk2fa0 = -1;
                self->unk2fa4 = -1;
                self->unk2fa8 = -1;
                self->unk2fac = 0;
            }

            void* value2fac = self->unk2fac;

            if (is_other_object(value2fac, 0) != 0)
            {
                Battle312E90Object* target = self->unkbf8[self->unk561];
                Battle312E90Object2* target3 = (Battle312E90Object2*)target->unk28;
                func_003C8390(value2fac, 8, (float)(u32)target3->unk02, (float)(u32)target3->unk04);
                func_003C82D0(self->unk2fac, 1, target->unk54);
            }

            self->unk570++;
            break;
        case 1:
            Battle312E90Object3* target2 = (Battle312E90Object3*)self->unkbf8[self->unk561]->unk20;

            if (!(func_002AEF40(self->unk1f0) < (float)(u32)target2->unk02))
            {
                if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa8, self->unk2fa0, self->unk2fa4) == 0)
                {
                    self->unk2fa0 = -1;
                    self->unk2fa4 = -1;
                    self->unk2fa8 = -1;
                    self->unk2fac = 0;
                }

                if (is_other_object(self->unk2fac, 0) != 0)
                {
                    resident_sound_play_at((ResidentSound*)g_sound, 520, (ResidentSoundEmitter*)self->unk58, 0, 0, 90, 0);
                    resident_sound_play_at((ResidentSound*)g_sound, 0x209, (ResidentSoundEmitter*)self->unk58, 0, 0, 0x7F, 0);
                }

                self->unk570++;
            }

            break;
        case 2:
            func_00310730(self);
            self->unk570++;
            break;
        default:
            if (func_002AEF10(self->unk1f0))
            {
                self->unk545_bits.bit2 = 1;
                self->unk545_bits.bit3 = 1;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_003131A0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0027D7E0(void* object0);

void func_003136C0(BattleClass163420* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f90.pool, self->unk2f90.slot, self->unk2f90.serial) == 0)
            {
                self->unk2f90.slot = -1;
                self->unk2f90.serial = -1;
                self->unk2f90.pool = -1;
                self->unk2f90.object = 0;
            }

            BattleEffect* target = self->unk2f90.object;

            if (is_other_object(target, 0) != 0)
            {
                target->func_slot20(6, 0, 0, 0.0f);
                self->unk3024 = 30.0f;
                self->unk301c = 1.0f;
                self->unk3020 = 0.5f;
            }

            self->action_step++;
            break;
    }

    func_0027D7E0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_003137C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_00313C80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_00313FC0);

struct Battle314260Object
{
    u8 unk00[0x2FC8];
    s32 unk2fc8[11];
    s32 unk2ff4;
};

void func_00314260(Battle314260Object* self, s32 value, s32 value2, s32 value3)
{
    if (value2 == 1 && value3 == 0)
    {
        self->unk2fc8[self->unk2ff4] = value;
        self->unk2ff4++;
    }
}

class Battle3142A0Object;

struct Battle3142A0Object5
{
    u8 unk00[0x1F0];
    u8 unk1f0[44];
    s32 unk21c;
    u8 unk220[0x6C];
    s32 unk28c;
    u8 unk290[0x2D1];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    s32 unkbf8[50];
    u8 unkcc0[8960];
    Battle3142A0Object* unk2fc0;
};

class Battle3142A0Object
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
};

struct Battle3142A0Object2
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle3142A0Object3
{
    u8 unk00[0x4];
    u16 unk04;
};

struct Battle3142A0Object6
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    Battle3142A0Object5* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

struct Battle3142A0Object4
{
    u8 unk00[0x2];
    u16 unk02;
};

float func_002AEF40(void* object0);

s32 func_001F24C0(void* object0, s32 value1);

s32 memcpy_guess(s32 value0, s32 value1, s32 value2);

s32 func_003B62B0(void* object0, void* object1, s32 value2, s32 value3, s32 value4, float value5);

void func_0027D8A0(void* object0);

void func_003142A0(Battle3142A0Object5* self)
{
    Battle3142A0Object6 data;
    Battle3142A0Object3* target5;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        Battle3142A0Object* target = self->unk2fc0;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2fc0 = 0;
        }

        self->unk570 = 100;
    }

    u8 value570 = self->unk570;

    switch (value570)
    {
        case 0:
            Battle3142A0Object2* target3 = (Battle3142A0Object2*)(self->unkbf8[self->unk561] + 0x20);
            float result = func_002AEF40(self->unk1f0);
            u16 value2 = target3->unk02;
            float scale2 = (float)(u32)value2;

            if (!(result < scale2 - 15.0f))
            {
                s32 value21c = self->unk21c;
                target5 = (Battle3142A0Object3*)self->unkcc0;
                memcpy_guess((s32)&data, func_001F24C0(target5, 0x20), 0x160);
                data.unkb8 = func_001F24C0(target5, 0x1D);
                data.unk124 = self;
                data.unk128 = 1;
                data.unk12c = self->unk561;
                self->unk2fc0 = (Battle3142A0Object*)func_003B62B0(self, &data, value21c, 2, 1, 0.0f);
                self->unk570++;
            }

            break;
        case 1:
            Battle3142A0Object4* target4 = (Battle3142A0Object4*)(self->unkbf8[self->unk561] + 0x20);
            float result2 = func_002AEF40(self->unk1f0);
            u16 value22 = target4->unk02;
            float scale = (float)(u32)value22;

            if (!(result2 < scale))
            {
                resident_sound_play_at((ResidentSound*)g_sound, 0x1A2, (ResidentSoundEmitter*)self->unk28c, 0, 0, 0x7F, -0x1B58);
                self->unk570++;
            }

            break;
        case 2:
            target5 = (Battle3142A0Object3*)(self->unkbf8[self->unk561] + 0x20);
            float result3 = func_002AEF40(self->unk1f0);
            u16 value4 = target5->unk04;
            float scale3 = (float)(u32)value4;

            if (!(result3 < 6.0f + scale3))
            {
                Battle3142A0Object* target2 = self->unk2fc0;

                if (target2 != 0)
                {
                    target2->func_slot28();
                    self->unk2fc0 = 0;
                }

                self->unk570++;
            }

            break;
    }

    func_0027D8A0(self);
}

extern u8 D_3E3230[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

float func_002AEF40(void* object0);

void func_0027D8A0(void* object0);

void func_00314540(BattleClass163570* self)
{
    u8 state;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk2fb0.object = 0;
        self->action_step = 100;
    }

    u8 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            self->unk2fb0.object = (BattleClass170160*)func_0027BF90(self, D_3E3230, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2fb0.slot, 60.0f);

            void* value2fbc = (void*)(s32)self->unk2fb0.get();

            if (is_other_object(value2fbc, 0) != 0)
            {
                func_003B3060(value2fbc, (void*)func_001F24C0(&self->unkcc0, 0x21), 0);
            }

            state = self->action_step + 1;
            self->action_step = state;
            break;
        case 1:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[1];
            float result = func_002AEF40(&self->part_set);
            u16 value2 = timing->start_frame;
            float scale = (float)(u32)value2;

            if (!(result < scale))
            {
                self->unk2fb0.object = 0;
                state = self->action_step + 1;
                self->action_step = state;
                break;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_003146E0);

struct Battle314910Object2
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0xC];
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[156];
    s32 unk28c;
    u8 unk290[0x2D1];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    s32 unkbf8[2286];
    u8 unk2fb0[12];
    s32 unk2fbc;
};

struct Battle314910Object
{
    u8 unk00[0x2];
    u16 unk02;
};

extern u8 D_3E3220[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

float func_002AEF40(void* object0);

void func_0027D8A0(void* object0);

void func_00314910(Battle314910Object2* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk570 = 100;
    }

    u8 value570 = self->unk570;

    switch (value570)
    {
        case 0:
            self->unk2fbc = func_0027BF90(self, D_3E3220, 4, self->unk60, self->unk90, self->unk50, self->unk2fb0, 0.0f);
            self->unk570++;
            break;
        case 1:
            Battle314910Object* target = (Battle314910Object*)(self->unkbf8[self->unk561] + 0x20);
            float result = func_002AEF40(self->unk1f0);
            u16 value2 = target->unk02;
            float scale = (float)(u32)value2;

            if (!(result <= scale))
            {
                resident_sound_play_at((ResidentSound*)g_sound, 0x1FA, (ResidentSoundEmitter*)self->unk28c, 0, 0, 0x7F, -0x1B58);
                self->unk570++;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_00314A50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_00314CB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_003150A0);

class Battle315290Object2;

class Battle315290Object2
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
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_00315290(BattleClass163570* self, u8 value, u8 value2)
{
    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fb0.pool, self->unk2fb0.slot, self->unk2fb0.serial) == 0)
    {
        self->unk2fb0.slot = -1;
        self->unk2fb0.serial = -1;
        self->unk2fb0.pool = -1;
        self->unk2fb0.object = 0;
    }

    BattleClass170160* target = self->unk2fb0.object;

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0.035714287f;
        ((BattleClass170160*)self->unk2fb0.object)->unkeb = 0;
        self->unk2fb0.object = 0;
    }

    Battle315290Object2* target2 = (Battle315290Object2*)self->unk2fc0;

    if (target2 != 0)
    {
        target2->func_slot28();
        self->unk2fc0 = 0;
    }

    func_0028BDB0(self, value, value2);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_00315370);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_00315670);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_00315DD0);

class Battle316030Object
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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
};

struct Battle316030Object2
{
    u8 unk00[0x94];
    Battle316030Object* unk94;
};

struct Battle316030Object3
{
    u8 unk00[0x8];
};

s32 func_0039DE90(void* object0);

void func_001F2520(void* object0, void* object1);

s32 func_001F24C0(void* object0, s32 value1);

s32 func_00243E90(void* object0, void* object1, s32 value2, s32 value3);

s32 func_00316030(Battle316030Object2* self)
{
    Battle316030Object3 data;
    Battle316030Object* target = (Battle316030Object*)operator new(0x240, 0);

    if (target != 0)
    {
        target = (Battle316030Object*)func_0039DE90(target);
    }

    if (target != 0)
    {
        func_001F2520(&data, D_1B6468->unk68->unk84);
        bool state = 1;

        if (target->func_slot50(func_001F24C0(&data, 0x3E), 0, 0) & 0xFF)
        {
            s32 result = func_00243E90(D_1B6468->unk18->unkb4, target, 1, 2);

            if (result >= 0)
            {
                state = 0;
                target->unkd0 = 2;
                target->unkd4 = result;
            }
        }

        if (state)
        {
            target->func_slot10();
            target = 0;
            FlushCache(0);
        }
    }

    self->unk94 = target;
    return 1;
}

struct Battle316140Object4;

struct Battle316140Object5
{
    s32 unk00;
    u8 unk04[0xC];
};

struct Battle316140Object3
{
    s32 unk00;
    u8 unk04[0x18];
    Battle316140Object4* unk1c;
    s32 unk20;
    u8 unk24[0x4];
    Battle316140Object5 unk28[6];
    u8 unk88[0xC];
    s32 unk94;
};

struct Battle316140ObjectBase
{
    u8 unk00[0x18];
};

class Battle316140Object : public Battle316140ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle316140Object2Base
{
    u8 unk00[0x18];
};

class Battle316140Object2 : public Battle316140Object2Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle316140Object4
{
    s32 unk00[1];
};

extern u8 D_1636C0[];
extern u8 D_15ED70[];

void operator delete[](void* object);

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00316140(Battle316140Object3* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1636C0;

        for (s32 i = 0; i < 4; i++)
        {
            s32 value28 = self->unk28[i].unk00;

            if (value28 != 0)
            {
                ((Battle316140Object*)(value28 + 0x820))->func_slot0C();
                self->unk28[i].unk00 = 0;
            }
        }

        s32 value94 = self->unk94;

        if (value94 != 0)
        {
            ((Battle316140Object2*)(value94 + 0xD0))->func_slot0C();
            self->unk94 = 0;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 j = 0; j < self->unk20; j++)
                {
                    s32 state = self->unk1c->unk00[j];

                    if (state >= 0 && resident_sound_is_active((ResidentSound*)g_sound, state) != 0)
                    {
                        resident_sound_stop((ResidentSound*)g_sound, state, 0);
                        self->unk1c->unk00[j] = -1;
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_003162F0);

struct Battle3163F0Object2;

struct Battle3163F0Object
{
    u8 unk00[0x58];
    s32 unk58;
    u8 unk5c[0x2D8];
    s32 unk334;
    u8 unk338[0x62];
    s8 unk39a;
    u8 unk39b[0x255];
    s32 unk5f0;
};

struct Battle3163F0Object2
{
    u8 unk00[0x28];
    u8 unk28[44];
    u16 unk54;
};

struct Battle3163F0Object3
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

extern u8 D_3E3120[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

void func_003C8350(void* object0, s32 value1);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

void func_003C82D0(void* object0, s32 value1, u32 value2);

void func_003163F0(BattleClass163570* self, void* object, u8 value, s32 value2)
{
    if (D_1B6468->unk68->unk01 <= 4)
    {
        u8 value561 = self->action;
        self->action = value;
        Battle3163F0Object* target = (Battle3163F0Object*)func_0027BF90(self, D_3E3120, 4, object, &self->rotation, 0, 0, 0.0f);

        if (target != 0)
        {
            Battle3163F0Object2* target3 = (Battle3163F0Object2*)self->action_data[self->action];
            Battle3163F0Object3* target2 = (Battle3163F0Object3*)target3->unk28;
            func_003C8350(target, 0);
            target->unk5f0 = 0;
            func_003C8390(target, 4, (float)(u32)target2->unk02, (float)(u32)target2->unk04);
            func_003C82D0(target, 0, target3->unk54);
            target->unk334 = value2;
            target->unk39a = 2;
            resident_sound_play_at((ResidentSound*)g_sound, 440, (ResidentSoundEmitter*)target->unk58, 0, 0, 100, 0);
        }

        self->action = value561;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_00316560);

struct Battle3168F0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x134];
    u8 unk220[160];
    s32 unk2c0;
};

extern u8 D_162160[];
extern u8 D_162180[];
extern u8 D_1621BC[];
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
void* func_003168F0(Battle3168F0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_162160;
        self->unke8 = (s32)D_162180;
        self->unk2c0 = (s32)D_1621BC;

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

struct Battle3169E0Object2
{
    u8 unk00[0x1F0];
    u8 unk1f0[36];
    s32 unk214[211];
    u8 unk560[0x1];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    s32 unkbf8[50];
    u8 unkcc0[8916];
    void* unk2f94;
};

struct Battle3169E0Object
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle3169E0Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
};

struct Battle3169E0Object4
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    Battle3169E0Object2* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

float func_002AEF40(void* object0);

s32 func_001F24C0(void* object0, s32 value1);

s32 memcpy_guess(s32 value0, s32 value1, s32 value2);

s32 func_003B62B0(void* object0, void* object1, s32 value2, s32 value3, s32 value4, float value5);

void func_003B6630(void* object0, void* object1);

void func_003169E0(Battle3169E0Object2* self, Battle3169E0Object3* object, float amount)
{
    Battle3169E0Object4 data;
    Battle3169E0Object* target = (Battle3169E0Object*)(self->unkbf8[self->unk561] + 0x20);
    float result = func_002AEF40(self->unk1f0);
    u16 value2 = target->unk02;
    float scale = (float)(u32)value2;

    if (!(result < scale))
    {
        void* state = self->unkcc0;
        self->unk570++;
        s32 value214 = self->unk214[object->unk00];
        memcpy_guess((s32)&data, func_001F24C0(state, object->unk04), 0x160);
        data.unkb8 = func_001F24C0(state, object->unk08);
        data.unk124 = self;
        data.unk128 = 1;
        data.unk12c = self->unk561;
        self->unk2f94 = (void*)func_003B62B0(self, &data, value214, 1, 1, amount);

        if (self->unk2f94 != 0)
        {
            func_003B6630(self->unk2f94, (void*)func_001F24C0(state, object->unk0c));
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_00316B20);

extern u8 D_3E31B0[];

void func_00316B20(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

void func_0027D7E0(void* object0);

void func_00316DA0(BattleClass1636F0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            func_00316B20(self, D_3E31B0, &self->position, &self->rotation, 0, 0, 0.0f);
            self->action_step++;
            break;
    }

    func_0027D7E0(self);
}

extern u8 D_3E31A0[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

u8 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_00316E30(BattleClass1636F0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->func_slot20(0xE8, 0, 0, 0.0f);
            self->unk2fe4 = (BattleEffect*)func_0027BD10(self, D_3E31A0, &self->position, &self->rotation, (s32)self->model, &self->unk2fd8, 0.0f);
            self->action_step++;
            break;
        default:
            if (func_002AEF10(&self->part_set))
            {
                func_002A0720(self, 0);
                self->unk2fe4 = 0;
            }

            break;
    }
}

class Battle316F00Object;

class Battle316F00Object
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
};

struct Battle316F00Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

extern u8 D_3E3180[];

void func_003169E0(void* object0, void* object1, float value2);

float func_002AEF40(void* object0);

void func_00316560(void* object0, void* object1, float value2);

void func_0027D8A0(void* object0);

void func_00316F00(BattleClass1636F0* self)
{
    Battle316F00Object4 data;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        Battle316F00Object* target = (Battle316F00Object*)self->unk2f94;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2f94 = 0;
        }

        self->action_step = 100;
    }

    s32 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            self->action_step = value570 + 1;
            self->action_timer = 0.0f;
            break;
        case 1:
            func_003169E0(self, D_3E3180, 400.0f);
            break;
        case 2:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[0];

            if (!(func_002AEF40(&self->part_set) < (float)(u32)timing->end_frame))
            {
                Battle316F00Object* target2 = (Battle316F00Object*)self->unk2f94;

                if (target2 != 0)
                {
                    target2->func_slot28();
                    self->unk2f94 = 0;
                }

                self->action_step++;
            }
            else
            {
                data.unk00 = 0x3DD67750;
                data.unk04 = 0xBAE4C388;
                data.unk08 = 0x3D567750;
                data.unk0c = 1.0f;
                func_00316560(self, &data, 30.0f);
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_00317090);

class Battle3173A0Object;
class Battle3173A0Object2;

class Battle3173A0Object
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
};

class Battle3173A0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    u8 unk04[0x10];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x7C];
    BattleClass1636F0* unk98;
};

extern u8 D_3E3190[];

void func_003169E0(void* object0, void* object1, float value2);

s32 func_003162F0(void* object0);

s32 func_00243E90(void* object0, void* object1, s32 value2, s32 value3);

void func_00315DD0(s32 value0);

float func_002AEF40(void* object0);

void func_0027D8A0(void* object0);

void func_003173A0(BattleClass1636F0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        Battle3173A0Object* target = (Battle3173A0Object*)self->unk2f94;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2f94 = 0;
        }

        self->action_step = 100;
    }

    u8 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            func_003169E0(self, D_3E3190, 0.0f);
            break;
        case 1:
            self->action_step = value570 + 1;
            self->action_timer = 0.0f;
            Battle3173A0Object2* target3 = (Battle3173A0Object2*)operator new(160, 0);

            if (target3 != 0)
            {
                target3 = (Battle3173A0Object2*)func_003162F0(target3);
            }

            if (target3 != 0)
            {
                target3->unk98 = self;
                target3->func_slot1C();
                s32 result2 = func_00243E90(D_1B6468->unk18->unkb4, target3, 1, 2);

                if (result2 >= 0)
                {
                    target3->unk14 = 2;
                    target3->unk18 = result2;
                }
                else
                {
                    target3->func_slot10();
                    target3 = 0;
                    FlushCache(0);
                }
            }

            self->unk2fe8 = (s32)target3;
        case 2:
            float scale2 = self->action_timer - g_frame_ticks;

            if (scale2 <= 0.0f)
            {
                scale2 = 22.0f;
                func_00315DD0((s32)(Battle3173A0Object2*)self->unk2fe8);
            }

            BattleActionTiming* timing = &self->action_data[self->action]->timings[0];
            float result = func_002AEF40(&self->part_set);
            u16 value4 = timing->end_frame;
            float scale = (float)(u32)value4;

            if (!(result < scale))
            {
                self->action_step++;
                Battle3173A0Object* target2 = (Battle3173A0Object*)self->unk2f94;

                if (target2 != 0)
                {
                    target2->func_slot28();
                    self->unk2f94 = 0;
                }
            }
            else
            {
                self->action_timer = scale2;
            }

            break;
    }

    func_0027D8A0(self);
}

struct Battle3175D0Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

float func_002AEF40(void* object0);

void func_00316560(void* object0, void* object1, float value2);

void func_0027D8A0(void* object0);

void func_003175D0(BattleClass1636F0* self)
{
    Battle3175D0Object4 data;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[0];

            if (!(func_002AEF40(&self->part_set) < (float)(u32)timing->start_frame))
            {
                self->action_step++;
                self->action_timer = 0.0f;
            }

            break;
        case 1:
            BattleActionTiming* timing2 = &self->action_data[self->action]->timings[0];

            if (!(func_002AEF40(&self->part_set) < (float)(u32)timing2->end_frame))
            {
                self->action_step++;
            }
            else
            {
                data.unk00 = 0x3DD67750;
                data.unk04 = 0xBA64C388;
                data.unk08 = 0x3D0EFA35;
                data.unk0c = 1.0f;
                func_00316560(self, &data, 120.0f);
            }

            break;
    }

    func_0027D8A0(self);
}

class Battle317760Object;

class Battle317760Object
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
};

extern u8 D_3E3170[];

void func_003169E0(void* object0, void* object1, float value2);

extern u8 D_3E3180[];

float func_002AEF40(void* object0);

void func_0027D8A0(void* object0);

void func_00317760(BattleClass1636F0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        Battle317760Object* target = (Battle317760Object*)self->unk2f94;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2f94 = 0;
        }

        self->action_step = 100;
    }

    u8 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            if (self->action == 0)
            {
                func_003169E0(self, D_3E3170, 200.0f);
            }
            else
            {
                func_003169E0(self, D_3E3180, 400.0f);
            }

            break;
        case 1:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[0];
            float result = func_002AEF40(&self->part_set);
            u16 value4 = timing->end_frame;
            float scale = (float)(u32)value4;

            if (!(result < scale))
            {
                self->action_step++;
                Battle317760Object* target2 = (Battle317760Object*)self->unk2f94;

                if (target2 != 0)
                {
                    target2->func_slot28();
                    self->unk2f94 = 0;
                }
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_003178C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_00317B10);

void func_002A1390(void* object0);

void func_00317D90(BattleClass1636F0* self)
{
    switch (self->record->character_id)
    {
        case 0x52:
            self->unk2f90 = 0;
            break;
        case 0x1D2:
            self->unk2f90 = 1;
            break;
        case 0x1D3:
            self->unk2f90 = 2;
            break;
        case 0x1D4:
            self->unk2f90 = 3;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_00317E20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_003180E0);

class Battle3185A0Object2;
struct Battle3185A0Object3;

class Battle3185A0Object2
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

struct Battle3185A0Object3
{
    u8 unk00[0x290];
    u8 unk290[614];
    s8 unk4f6;
};

extern u8 D_3E3060[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

float func_002AEF40(void* object0);

extern u8 D_3E3070[];
extern u8 D_3E3090[];

s32 func_0027B490(void* object0, void* object1, void* object2, void* object3, void* object4, void* object5, float value6);

s32 func_0027C2A0(void* object0, s32 value1, void* object2, void* object3, void* object4, s32 value5, void* object6);

s32 func_003B4160(void* object0, s8 value1, void* object2);

void func_00319280(void* object0);

void func_0027D8A0(void* object0);

void func_003185A0(BattleClass163840* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk2f94.object = 0;
        self->unk2fb4.object = 0;
        self->unk2fd0 = 0;
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->unk2f94.object = (BattleEffect*)func_0027BD10(self, D_3E3060, &self->position, &self->rotation, 0, &self->unk2f94.slot, 0.0f);

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f94.pool, self->unk2f94.slot, self->unk2f94.serial) == 0)
            {
                self->unk2f94.slot = -1;
                self->unk2f94.serial = -1;
                self->unk2f94.pool = -1;
                self->unk2f94.object = 0;
            }

            void* value2fa0 = (void*)self->unk2f94.object;

            if (is_other_object(value2fa0, 0) != 0)
            {
                func_003B3060(value2fa0, (void*)func_001F24C0(&self->unkcc0, 0x29), 0);
            }

            self->unk2fd4 = 0;
            self->unk2fd8 = 0;
            self->action_step++;
            break;
        case 1:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[0];

            if (!(func_002AEF40(&self->part_set) <= (float)(u32)timing->start_frame))
            {
                Battle3185A0Object2* target3 = (Battle3185A0Object2*)self->unk268;

                if (target3->unk61 == 0)
                {
                    target3->func_slot60();
                }

                vector.x = target3->unk9c;
                vector.y = target3->unkac;
                vector.z = target3->unkbc;
                vector.w = 1.0f;
                self->unk2fb4.object = (BattleEffect*)func_0027B490(self, D_3E3070, &vector, &self->rotation, D_3E3090, &self->unk2fb4.slot, 1200.0f);
                vector2.x = 1.0f;
                vector2.y = 1.0f;
                vector2.z = 1.0f;
                vector2.w = 1.0f;
                self->unk2fd0 = (void*)func_0027C2A0(self, 0x21, &vector, &self->rotation, &vector2, 0, &self->unk2fc4);

                if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fb4.pool, self->unk2fb4.slot, self->unk2fb4.serial) == 0)
                {
                    self->unk2fb4.slot = -1;
                    self->unk2fb4.serial = -1;
                    self->unk2fb4.pool = -1;
                    self->unk2fb4.object = 0;
                }

                Battle3185A0Object3* target = (Battle3185A0Object3*)self->unk2fb4.object;

                if (is_other_object(target, 0) != 0)
                {
                    func_003B4160(target->unk290, 0x11, 0);
                    ((Battle3185A0Object3*)(Battle3185A0Object3*)self->unk2fb4.object)->unk4f6 = 0;
                }

                func_00319280(self);
                self->action_step++;
            }

            break;
    }

    func_0027D8A0(self);
}

struct Battle318860Object2;

struct Battle318860Object4
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0xC];
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[881];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    Battle318860Object2* unkbf8[50];
    u8 unkcc0[8932];
    s32 unk2fa4;
    s32 unk2fa8;
    s32 unk2fac;
    void* unk2fb0;
};

struct Battle318860Object2
{
    u8 unk00[0x28];
    u8 unk28[8];
    u8 unk30[36];
    u16 unk54;
};

struct Battle318860Object
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle318860Object3
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

float func_002AEF40(void* object0);

extern u8 D_3E3040[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

void func_003C82D0(void* object0, s32 value1, u32 value2);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

void func_0027D8A0(void* object0);

void func_00318860(Battle318860Object4* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk2fb0 = 0;
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
        case 0:
            Battle318860Object* target = (Battle318860Object*)self->unkbf8[self->unk561]->unk30;
            float result = func_002AEF40(self->unk1f0);
            s32 value2 = target->unk02;
            float scale3 = (float)(u32)value2;

            if (!(result <= scale3))
            {
                self->unk2fb0 = (void*)func_0027BF90(self, D_3E3040, 4, self->unk60, self->unk90, self->unk50, &self->unk2fa4, 0.0f);

                if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fac, self->unk2fa4, self->unk2fa8) == 0)
                {
                    self->unk2fa4 = -1;
                    self->unk2fa8 = -1;
                    self->unk2fac = -1;
                    self->unk2fb0 = 0;
                }

                void* value2fb0 = self->unk2fb0;

                if (is_other_object(value2fb0, 0) != 0)
                {
                    Battle318860Object2* target2 = self->unkbf8[self->unk561];
                    Battle318860Object3* target3 = (Battle318860Object3*)target2->unk28;
                    s32 value22 = target3->unk02;
                    float scale = (float)(u32)value22;
                    s32 value4 = target3->unk04;
                    float scale2 = (float)(u32)value4;
                    func_003C8390(value2fb0, 8, scale, scale2);
                    func_003C82D0(self->unk2fb0, 1, target2->unk54);
                    void* value2fb02 = self->unk2fb0;
                    func_003B3060(value2fb02, (void*)func_001F24C0(self->unkcc0, 40), 0);
                }

                self->unk570++;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_00318A70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_00319280);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_003193F0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, s32 value2);

void func_003195D0(BattleClass163840* self, u8 value, s32 value2)
{
    BattleEffect* target = self->unk2f94.get();

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0.035714287f;
        self->unk2f94.object = 0;
        self->unk2fd4 = 0;
        self->unk2fd8 = 0;
    }

    BattleClass170160* target2 = self->unk2fa4.get();

    if (is_other_object(target2, 0) != 0)
    {
        target2->unk3a9 = 1;
        target2->unk360 = 0.035714287f;
        self->unk2fa4.object = 0;
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_00319700(BattleClass163840* self)
{
    switch (self->record->character_id)
    {
        case 0x51:
            self->unk2f90 = 0;
            break;
        case 0x1CE:
            self->unk2f90 = 1;
            break;
        case 0x1CF:
            self->unk2f90 = 2;
            break;
        case 0x1D0:
            self->unk2f90 = 3;
            break;
        case 0x1D1:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

void func_003197B0(BattleClass163990* self, s32 value, s32 value2, s32 value3)
{
    if (value2 == 1 && value3 == 0x13)
    {
        if ((battle_random() & 0xFF) <= 0xD)
        {
            self->unk2fb4 = 1;
            self->unk2fc0 = (void*)value;
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_00319840);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_0031A2F0);

struct Battle31A790Object;

struct Battle31A790Object
{
    u8 unk00[0x28];
    u8 unk28[44];
    u16 unk54;
};

struct Battle31A790Object2
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

void func_002ABCA0(void* object0);

extern u8 D_3E2FC0[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

void func_003C82D0(void* object0, s32 value1, u32 value2);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

u8 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_0031A790(BattleClass163990* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk2f94.object = 0;
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            func_002ABCA0(self);
            self->unk2f94.object = (BattleClass170160*)((void*)func_0027BF90(self, D_3E2FC0, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2f94.slot, 65535.0f));

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f94.pool, self->unk2f94.slot, self->unk2f94.serial) == 0)
            {
                self->unk2f94.slot = -1;
                self->unk2f94.serial = -1;
                self->unk2f94.pool = -1;
                self->unk2f94.object = 0;
            }

            void* value2fa0 = self->unk2f94.object;

            if (is_other_object(value2fa0, 0) != 0)
            {
                Battle31A790Object* target = (Battle31A790Object*)self->action_data[self->action];
                Battle31A790Object2* target2 = (Battle31A790Object2*)target->unk28;
                s32 value2 = target2->unk02;
                float scale = (float)(u32)value2;
                s32 value4 = target2->unk04;
                float scale2 = (float)(u32)value4;
                func_003C8390(value2fa0, 8, scale, scale2);
                func_003C82D0(self->unk2f94.object, 1, target->unk54);
                void* value2fa02 = self->unk2f94.object;
                func_003B3060(value2fa02, (void*)func_001F24C0(&self->unkcc0, 0x2B), 0);
            }

            self->action_step++;
            break;
        default:
            if (func_002AEF10(&self->part_set))
            {
                self->unk545_bits.bit2 = 1;
                self->unk545_bits.bit3 = 1;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_0031A990);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_0031ABB0);

float func_00270480(void* object0, s32 value1);

float func_00270810(void* object0, void* object1);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

float func_002628E0(void* object0, void* object1, s32 value2);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_0031AC20(BattleClass163990* self, u8 value, u8 value2)
{
    FieldVec4A vector;

    if (value2 == 0xC)
    {
        func_00270480(self, 0);
        vector.x = 1.0f;
        vector.y = 1.0f;
        vector.z = 1.0f;
        vector.w = 1.0f;
        func_00270810(self, &vector);
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f94.pool, self->unk2f94.slot, self->unk2f94.serial) == 0)
    {
        self->unk2f94.slot = -1;
        self->unk2f94.serial = -1;
        self->unk2f94.pool = -1;
        self->unk2f94.object = 0;
    }

    BattleClass170160* target = self->unk2f94.object;

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0.035714287f;
        self->unk2f94.object = 0;
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa4.pool, self->unk2fa4.slot, self->unk2fa4.serial) == 0)
    {
        self->unk2fa4.slot = -1;
        self->unk2fa4.serial = -1;
        self->unk2fa4.pool = -1;
        self->unk2fa4.object = 0;
    }

    BattleEffect* target2 = self->unk2fa4.object;

    if (is_other_object(target2, 0) != 0)
    {
        target2->unk3a9 = 1;
        target2->unk360 = 0.035714287f;
        self->unk2fa4.object = 0;
    }

    void* value2fdc = (void*)self->unk2fdc;

    if (value2fdc != 0 && value2fdc != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, value2fdc, 0);
        self->unk2fdc = 0;
    }

    func_0028BDB0(self, value, value2);
}

struct Battle31ADB0Object3;

struct Battle31ADB0Object2
{
    u8 unk00[0x1AC];
    u8 unk1ac;
    u8 unk1ad[0xAB];
    s32 unk258;
    u8 unk25c[0x24];
    Battle31ADB0Object3* unk280;
    u8 unk284[0x4];
    s32 unk288;
    s32 unk28c;
};

struct Battle31ADB0Object3
{
    u8 unk00[0x3018];
    float unk3018[1];
};

struct Battle31ADB0Object
{
    u8 unk00[0x28C];
    s32 unk28c;
};

void func_003C6D60(s32 value0);

extern s32 D_3E2F30[];

extern u8 D_3E2F48[];

s32 func_0031B480(void* object0, s32 value1, s32 value2, void* object3, s32 value4);

void func_0031AFF0(void* object0, s32 value1, s32 value2, s32 value3, float value4);

float func_0031B8F0(void* object0, s32 value1, s32 value2, void* object3, float value4, float value5);

void func_0031B310(void* object0, s32 value1);

void func_0031ADB0(Battle31ADB0Object2* value)
{
    u8 state2;
    s32 state;
    u8 value1ac = value->unk1ac;

    if (value1ac == 1 || value1ac == 2)
    {
        value->unk258 = 0x3C23D70A;
    }

    func_003C6D60((s32)value);

    if (value1ac == 0 && ((state2 = value->unk1ac , state2 == 1) || state2 == 2))
    {
        s32 value28c = value->unk28c;
        s32 value288 = value->unk288;

        if (value28c != 5)
        {
            state = value288 + D_3E2F30[value28c];

            if (value28c == 4)
            {
                state |= 0x100;
            }

            value->unk280->unk3018[value288 % 0xC] = 1.0f;
            Battle31ADB0Object* target = (Battle31ADB0Object*)func_0031B480(value->unk280, value->unk288, state, D_3E2F48, 0);

            if (target != 0)
            {
                value->unk28c++;
                target->unk28c = value->unk28c;
            }

            func_0031AFF0(value->unk280, state, 1, 0x12, 250.0f);
            func_0031B8F0(value->unk280, 0, state, 0, 100.0f, 0.0f);
            return;
        }

        func_0031B310(value->unk280, value288);
        func_0031B8F0(value->unk280, 0, value288, 0, 300.0f, 0.0f);
    }
}

struct Battle31AF40Object : public BattleEnemyActor
{
    u8 unk2f90[0x118];
    s32 unk30a8;
    s32 unk30ac;
    s32 unk30b0;
    void* unk30b4;
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);
void func_0027E740(void* object0, s32 value1, s32 value2);

void func_0031AF40(Battle31AF40Object* self, s32 value, s32 value2, s32 value3)
{
    if (value == 0x13)
    {
        if (!(func_00243D50(D_1B6468->unk18->unkb4, self->unk30b0, self->unk30a8, self->unk30ac) & 0xFF))
        {
            self->unk30a8 = -1;
            self->unk30ac = -1;
            self->unk30b0 = -1;
            self->unk30b4 = 0;
        }

        if (!(is_other_object(self->unk30b4, 0) != 0))
        {
            goto block_5;
        }
    }
    else
    {
    block_5:
        func_0027E740(self, value, value2);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_0031AFF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_0031B310);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_0031B480);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_0031B8F0);

u8 func_00290B90(void* object0);

void func_0031BAE0(BattleClass163B50* self, void* object, s32 value, s32 value2, s32 value3, s32 value4, u8 value5)
{
    if (value == 1 && value2 == 0x13)
    {
        if (func_00290B90(object) == 0)
        {
            if (value5 == 0)
            {
                if ((battle_random() & 0xFF) <= 0xC0)
                {
                    self->unk30c0 = 1;
                }
                else
                {
                    self->unk30c0 = 2;
                }

                self->unk30cc = object;
                return;
            }
        }

        self->unk30c0 = -1;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_0031BBD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_0031BF90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_0031C900);

extern u8 D_3E2EE0[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

void func_0027D8A0(void* object0);

void func_0031D1F0(BattleClass163B50* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk2f94.object = 0;
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->unk2f94.object = (BattleClass170160*)func_0027BF90(self, D_3E2EE0, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2f94.slot, 0.0f);

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f94.pool, self->unk2f94.slot, self->unk2f94.serial) == 0)
            {
                self->unk2f94.slot = -1;
                self->unk2f94.serial = -1;
                self->unk2f94.pool = -1;
                self->unk2f94.object = 0;
            }

            void* value2fa0 = (void*)(s32)self->unk2f94.object;

            if (is_other_object(value2fa0, 0) != 0)
            {
                func_003B3060(value2fa0, (void*)func_001F24C0(&self->unkcc0, 0x2B), 0);
            }

            self->action_step++;
            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_0031D310);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_0031D710);

void func_00265540(void* object0, s8 value1);

float func_00270480(void* object0, s32 value1);

float func_00270810(void* object0, void* object1);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

float func_002628E0(void* object0, void* object1, s32 value2);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_0031DB70(BattleClass163B50* self, u8 value, u8 value2)
{
    FieldVec4A vector;

    if (value2 == 0xC)
    {
        func_00265540(D_1B6468->unk18->unk6c->unk78, 0);
        func_00270480(self, 0);
        vector.x = 1.0f;
        vector.y = 1.0f;
        vector.z = 1.0f;
        vector.w = 1.0f;
        func_00270810(self, &vector);
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f94.pool, self->unk2f94.slot, self->unk2f94.serial) == 0)
    {
        self->unk2f94.slot = -1;
        self->unk2f94.serial = -1;
        self->unk2f94.pool = -1;
        self->unk2f94.object = 0;
    }

    BattleClass170160* target = self->unk2f94.object;

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0.035714287f;
        self->unk2f94.object = 0;
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa4.pool, self->unk2fa4.slot, self->unk2fa4.serial) == 0)
    {
        self->unk2fa4.slot = -1;
        self->unk2fa4.serial = -1;
        self->unk2fa4.pool = -1;
        self->unk2fa4.object = 0;
    }

    BattleEffect* target2 = self->unk2fa4.object;

    if (is_other_object(target2, 0) != 0)
    {
        target2->unk3a9 = 1;
        target2->unk360 = 0.035714287f;
        self->unk2fa4.object = 0;
    }

    void* value2fb4 = (void*)self->unk2fb4;

    if (value2fb4 != 0 && value2fb4 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, value2fb4, 0);
        self->unk2fb4 = 0;
    }

    func_0028BDB0(self, value, value2);
}

class Battle31DD20Object;

class Battle31DD20Object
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
};

struct Battle31DD20Object2
{
    s32 unk00;
    u8 unk04[0xC];
};

struct Battle31DD20Object3
{
    s32 unk00;
    u8 unk04[0xC];
};

struct Battle31DD20Object7
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleClass163CA0* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x38];
};

struct Battle31DD20Object4
{
    s32 unk00;
    u8 unk04[0xC];
};

struct Battle31DD20Object5
{
    s32 unk00;
    u8 unk04[0xC];
};

u8 func_002AEEA0(void* object0, void* object1);

extern u8 D_3E2E9C[];

void func_002ACD40(void* object0, s32 value1);

extern u8 D_3E2E90[];

s32 func_001F24C0(void* object0, s32 value1);

s32 memcpy_guess(s32 value0, s32 value1, s32 value2);

extern u8 D_3E2E94[];

s32 func_003B62B0(void* object0, void* object1, s32 value2, s32 value3, s32 value4, float value5);

extern u8 D_3E2E98[];

void func_003B6630(void* object0, void* object1);

u8 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_0031DD20(BattleClass163CA0* self, s32 value)
{
    s32 state;
    Battle31DD20Object7 data;
    float scale;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        Battle31DD20Object* target = (Battle31DD20Object*)self->unk2fa0;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2fa0 = 0;
        }

        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            if (func_002AEEA0((void*)((s32)self + 0x1F0), &state))
            {
                self->action_step++;
                func_002ACD40(self, ((Battle31DD20Object2*)D_3E2E9C)[value].unk00);
                void* state2 = &self->unkcc0;
                s32 value268 = (s32)self->unk268;
                memcpy_guess((s32)&data, func_001F24C0(state2, ((Battle31DD20Object3*)D_3E2E90)[value].unk00), 0x160);
                data.unkb8 = func_001F24C0(state2, ((Battle31DD20Object4*)D_3E2E94)[value].unk00);
                data.unk124 = self;
                data.unk128 = 1;
                data.unk12c = self->action;
                self->unk2fa0 = (Battle31DD20Object*)func_003B62B0(self, &data, value268, 2, 1, 600.0f);

                if ((Battle31DD20Object*)self->unk2fa0 != 0)
                {
                    func_003B6630((Battle31DD20Object*)self->unk2fa0, (void*)func_001F24C0(state2, ((Battle31DD20Object5*)D_3E2E98)[value].unk00));
                }

                self->unk2f9c = 0;
            }

            break;
        case 1:
            func_002AEEA0((void*)((s32)self + 0x1F0), &scale);

            if (!(scale < 2.0f))
            {
                self->action_step++;
                Battle31DD20Object* target2 = (Battle31DD20Object*)self->unk2fa0;

                if (target2 != 0)
                {
                    target2->func_slot28();
                    self->unk2fa0 = 0;
                    return;
                }
            }

            break;
        default:
            if (func_002AEF10((void*)((s32)self + 0x1F0)))
            {
                func_002A0720(self, 0);
            }

            break;
    }
}

void func_0031DF30(void* object)
{
    func_0031DD20(object, 2);
}

void func_0031DF50(void* object)
{
    func_0031DD20(object, 1);
}

void func_0031DF70(void* object)
{
    func_0031DD20(object, 0);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_0031DF90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_0031E5F0);

class Battle31E870Object;

class Battle31E870Object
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

};

void func_0028BDB0(void* object0, u8 value1, s32 value2);

void func_0031E870(BattleClass163CA0* self, u8 value, s32 value2)
{
    if ((value2 & 0xFF) == 0xC)
    {
        Battle31E870Object* target = (Battle31E870Object*)self->unk2fa0;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2fa0 = 0;
        }
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

extern u8 D_3E3C90[];

extern u8 D_3E3CA0[];

void func_0031E8F0(BattleClass163CA0* self)
{
    switch (self->record->character_id)
    {
        case 0x4C:
            self->unk2f90 = 0;
            break;
        case 0x1BA:
            self->unk2f90 = 1;
            break;
        case 0x1BB:
            self->unk2f90 = 2;
            break;
        case 0x1BC:
            self->unk2f90 = 3;
            break;
    }

    func_002A1390(self);
    self->unk2fa4 = (s32)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E3C90);
    self->unk2fa8 = (s32)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E3CA0);
}

void func_002A06A0(void* object0, s32 value1, s32 value2, s32 value3, float value4);

void func_002AE510(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

void func_0031E9B0(BattleClass163CA0* self, s32 value, s32 value2, s32 value3, float amount)
{
    s32 state = value;
    float scale = amount;
    bool state2 = 0;

    switch (state)
    {
        case 0:
            if (self->unk2f94 != 0)
            {
                state = 0xE8;
            }

            break;
        case 2:
            if (self->unk2f94 != 0)
            {
                state = 0xE9;
            }

            break;
        case 3:
            if (self->unk2f98 == 0xE9)
            {
                state++;
                self->unk55c++;
                self->unk2f94 = 0;
            }
            else
            {
                self->unk2f94 = 1;
            }

            break;
        case 4:
            if (self->unk2f98 == 2)
            {
                state--;
                self->unk55c--;
                self->unk2f94 = 1;
            }
            else
            {
                self->unk2f94 = 0;
            }

            break;
        case 5:
            self->unk2f94 = 1;
            scale = 8.0f;
            break;
        case 6:
            scale = 8.0f;
            self->unk2f94 = 0;
            break;
        case 7:
            if (self->unk2f94 != 0)
            {
                state = 0xEA;
            }

            break;
        case 8:
            if (self->unk2f94 != 0)
            {
                state = 0xEB;
            }

            break;
        case 9:
            if (self->unk2f94 != 0)
            {
                state = 0xEC;
            }

            break;
        case 10:
            if (self->unk2f94 != 0)
            {
                state = 0xED;
            }

            break;
        case 190:
        case 0xC4:
        case 0xCA:
            state2 = 1;

            if (self->unk2f94 != 0)
            {
                state = 0xEE;
            }
            else
            {
                state = 190;
            }

            break;
    }

    self->unk2f98 = state;
    func_002A06A0(self, state, value2, value3, scale);

    if (state2)
    {
        func_002AE510(self, 2, 1, 1, 0);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_0031EBE0);

float func_002AEF40(void* object0);

void func_0027D8A0(void* object0);

void func_0031ED20(BattleClass163DF0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[0];

            if (!(func_002AEF40(&self->part_set) <= (float)(u32)timing->start_frame))
            {
                self->action_step++;
            }

            break;
    }

    func_0027D8A0(self);
}

float func_002AEF40(void* object0);

void func_0027D8A0(void* object0);

void func_0031EDF0(BattleClass163DF0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[0];

            if (!(func_002AEF40(&self->part_set) <= (float)(u32)timing->start_frame))
            {
                self->action_step++;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_0031EEC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_0031F270);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_0031F440);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_0031F6D0);

void func_002ABCA0(void* object0);

u8 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_0031F960(BattleClass163DF0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            func_002ABCA0(self);
            self->action_step++;
            break;
        default:
            if (!!func_002AEF10(&self->part_set))
            {
                self->unk545_bits.bit2 = 1;
                self->unk545_bits.bit3 = 1;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0030FFE0", func_0031FA20);

void func_002A1390(void* object0);

void func_0031FF80(BattleClass163DF0* self)
{
    switch (self->record->character_id)
    {
        case 0x2A:
            self->unk2f90 = 0;
            break;
        case 0x126:
            self->unk2f90 = 1;
            break;
        case 0x127:
            self->unk2f90 = 2;
            break;
        case 0x128:
            self->unk2f90 = 3;
            break;
        case 0x129:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

