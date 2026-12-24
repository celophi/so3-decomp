#include "include_asm.h"
#include "overlays/3454-00/text_00340310.h"
#include "overlays/3454-00/text_0027E060.h"

void func_0027E740(void* object);

#include "include_asm.h"
#include "overlays/3454-00/battle_objects.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/lib/vector.h"
#include "main/resident_data.h"
#include "main/sound.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/animation.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/3454-00/battle_random.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "main/main.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/3454-00/battle_vu0.h"

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00340310);

struct Battle340520Object
{
    float unk00;
    float unk04;
    float unk08;
};

extern s32 D_3DD9F4[];
extern u8 D_3DD9F0[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

extern u8 D_3E20A0[];

float func_002AEF40(void* object0);

void func_00340310(void* object0, s32 value1, float value2, float value3);

void func_0027D8A0(void* object0);

void func_00340520(BattleClass166F60* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            D_3DD9F4[0] = 0x1C;
            self->unk2fa4.object = (BattleEffect*)func_0027BD10(self, D_3DD9F0, &self->position, &self->rotation, (s32)self->model, &self->unk2fa4.slot, 0.0f);
            self->action_step++;
            break;
        case 1:
            Battle340520Object* target = (Battle340520Object*)((s32)D_3E20A0 + self->unk571 * 0x10);

            if (!(func_002AEF40(&self->part_set) < target->unk00))
            {
                func_00340310(self, 0xFF, target->unk04, target->unk08);
                self->unk571++;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00340630);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00340870);

extern s32 D_3DD9F4[];
extern u8 D_3DD9F0[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

void func_0027D8A0(void* object0);

void func_00340B00(BattleClass166F60* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            ((s32*)D_3DD9F4)[0] = 0x1B;
            self->unk2fa4.object = (BattleEffect*)func_0027BD10(self, D_3DD9F0, &self->position, &self->rotation, (s32)self->model, &self->unk2fa4.slot, 0.0f);
            self->action_step++;
            break;
    }

    func_0027D8A0(self);
}

extern s32 D_3DD9F4[];
extern u8 D_3DD9F0[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

float func_002AEF40(void* object0);

void func_00340310(void* object0, s32 value1, float value2, float value3);

void func_0027D8A0(void* object0);

void func_00340BA0(BattleClass166F60* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    s32 value561 = self->action;

    if (value561 == 0)
    {
        switch (self->action_step)
        {
            case 0:
                ((s32*)D_3DD9F4)[0] = 0x1A;
                self->unk2fa4.object = (BattleEffect*)func_0027BD10(self, D_3DD9F0, &self->position, &self->rotation, (s32)self->model, &self->unk2fa4.slot, 0.0f);
                self->action_step++;
                break;
        }
    }
    else if (value561 == 6)
    {
        switch (self->action_step)
        {
            case 0:
                BattleActionTiming* timing = &self->action_data[value561]->timings[0];

                if (!(func_002AEF40(&self->part_set) < (float)(u32)timing->start_frame))
                {
                    func_00340310(self, -1, -1.0f, -1.0f);
                    self->action_step++;
                }

                break;
        }
    }

    func_0027D8A0(self);
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_00340CF0(BattleClass166F60* self, u8 value, u8 value2)
{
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

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_00340E20(BattleClass166F60* self)
{
    switch (self->record->character_id)
    {
        case 0x2E:
            self->unk2f90 = 0;
            break;
        case 310:
            self->unk2f90 = 1;
            break;
        case 0x137:
            self->unk2f90 = 2;
            break;
        case 0x138:
            self->unk2f90 = 3;
            break;
        case 0x139:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00340ED0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00340FF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_003412C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_003414C0);

void func_002ABCA0(void* object0);

s32 func_002AEF10(void* object0);

extern u8 D_3E2010[];

void func_003414C0(void* object0, void* object1, s32 value2);

void func_0027D8A0(void* object0);

void func_00341960(BattleClass167140* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk571 = 100;
    }

    s32 value571 = self->unk571;

    if (value571 == 0)
    {
        func_002ABCA0(self);
        self->unk571++;
        goto block_8;
    }

    if (value571 == 1 && func_002AEF10(&self->part_set))
    {
        self->unk545_bits.bit2 = 1;
        self->unk545_bits.bit3 = 1;
        self->unk571++;
    block_8:
        ;
    }

    func_003414C0(self, D_3E2010, 1);
    func_0027D8A0(self);
}

extern u8 D_3E1FD0[];

void func_003414C0(void* object0, void* object1, s32 value2);

extern u8 D_3E1FF0[];

void func_0027D8A0(void* object0);

void func_00341A40(BattleClass167140* self)
{
    u8 value561 = self->action;

    if (value561 == 0)
    {
        func_003414C0(self, D_3E1FD0, 0);
    }
    else if (value561 == 6)
    {
        func_003414C0(self, D_3E1FF0, 0);
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00341AA0);

void func_002A1390(void* object0);

void func_00341B40(BattleClass167140* self)
{
    switch (self->record->character_id)
    {
        case 0x24:
            self->unk2f90 = 0;
            break;
        case 270:
            self->unk2f90 = 1;
            break;
        case 0x10F:
            self->unk2f90 = 2;
            break;
        case 0x110:
            self->unk2f90 = 3;
            break;
        case 0x111:
            self->unk2f90 = 4;
            break;
        case 0x232:
            self->unk2f90 = 5;
            break;
        case 0x255:
        case 0x271:
            self->unk2f90 = 6;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00341C20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00341F00);

float func_002AEF40(void* object0);

s32 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_002AAFE0(void* object0);

void func_003420C0(BattleClass167290* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->func_slot20(0xE8, 0, 0, 0.0f);
            self->action_step++;
            return;
        case 1:
            if (func_002AEF40(&self->part_set) < 10.0f)
            {
                return;
            }

            self->action_step++;
            self->unk2fe0 = -0.1f * self->unk6a4;
            return;
        default:
            if (!(func_002AEF40(&self->part_set) < 20.0f))
            {
                self->unk2fe0 = 0.0f;
            }

            if (func_002AEF10(&self->part_set) == 0)
            {
                clear_vector((LibVector4*)&self->unka0);
                self->unka0.w = 1.0f;
                self->unka0.y = self->unk2fe0;
                self->unk530 = 0;
                self->unk532 = 0;
                return;
            }

            func_002A0720(self, 0);
            func_002AAFE0(self);
            self->unk2fdc = 1200.0f;
            break;
    }
}

float func_002AEF40(void* object0);

void func_0027D8A0(void* object0);

void func_00342210(BattleClass167290* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[1];

            if (!(func_002AEF40(&self->part_set) < timing->start_frame - 2))
            {
                self->unk541_bits.bit6 = 1;
                self->unk542_bits.bit0 = 1;
                self->unk542_bits.bit2 = 1;
                self->unk542_bits.bit1 = 1;
                self->unk734 = 50.0f;
                self->unk738 = 50.0f;
                self->unk5c0 = (void*)0x20;
                self->unk5c8 = 0xFF;
                self->unk5c4 = 0;
                self->action_step++;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00342340);

float func_002A0720(void* object0, s32 value1);

void func_0027DDF0(s32 value0, s32 value1, s32 value2);

void func_003424B0(BattleClass167290* self, s32 value, s32 value2)
{
    if (self->action == 0x12 == ((self->unk6a8 == 0.0f) & 0xFF))
    {
        func_002A0720(self, 0);
        return;
    }

    func_0027DDF0((s32)self, value, value2);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00342510);

class Battle342890Object;

class Battle342890Object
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

struct Battle342890Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleClass167290* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

float func_002AEF40(void* object0);

s32 func_001F24C0(void* object0, s32 value1);

s32 memcpy_guess(s32 value0, s32 value1, s32 value2);

s32 func_003B62B0(void* object0, void* object1, s32 value2, s32 value3, s32 value4, float value5);

void func_003B6630(void* object0, void* object1);

void func_0027D8A0(void* object0);

void func_00342890(BattleClass167290* self)
{
    Battle342890Object5 data;
    void* state;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        Battle342890Object* target = (Battle342890Object*)self->unk2f94;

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
            BattleActionTiming* timing = &self->action_data[self->action]->timings[1];
            float result = func_002AEF40(&self->part_set);
            u16 value2 = timing->start_frame;
            float scale = (float)(u32)value2;

            if (!(result < scale))
            {
                s32 value268 = (s32)self->unk268;
                state = &self->unkcc0;

                if (value268 != 0)
                {
                    memcpy_guess((s32)&data, func_001F24C0(state, 40), 0x160);
                    data.unkb8 = func_001F24C0(state, 0x27);
                    data.unk124 = self;
                    data.unk128 = 1;
                    data.unk12c = self->action;
                    self->unk2f94 = (Battle342890Object*)func_003B62B0(self, &data, value268, 1, 1, 350.0f);

                    if ((Battle342890Object*)self->unk2f94 != 0)
                    {
                        func_003B6630((Battle342890Object*)self->unk2f94, (void*)func_001F24C0(state, 0x2B));
                    }
                }

                self->action_step++;
            }

            break;
        case 1:
            BattleActionTiming* timing2 = &self->action_data[self->action]->timings[1];
            float result2 = func_002AEF40(&self->part_set);
            u16 value4 = timing2->end_frame;
            float scale2 = (float)(u32)value4;

            if (!(result2 < scale2))
            {
                Battle342890Object* target2 = (Battle342890Object*)self->unk2f94;

                if (target2 != 0)
                {
                    target2->func_slot28();
                    self->unk2f94 = 0;
                }

                self->action_step++;
            }

            break;
    }

    func_0027D8A0(self);
}

struct Battle342AB0Object;

struct Battle342AB0Object2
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
    u8 unk571[0x2A27];
    s32 unk2f98;
    s32 unk2f9c;
    s32 unk2fa0;
    Battle342AB0Object* unk2fa4;
};

struct Battle342AB0Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x2E8];
    s32 unk33c;
    u8 unk340[0x6A];
    s8 unk3aa;
};

extern u8 D_3E1F30[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E3870[];

float func_002AEF40(void* object0);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_00342AB0(Battle342AB0Object2* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk570 = 100;
    }

    if (self->unk561 == 6)
    {
        switch (self->unk570)
        {
            case 0:
                self->unk2fa4 = (Battle342AB0Object*)func_0027BF90(self, D_3E1F30, 4, self->unk60, self->unk90, self->unk50, &self->unk2f98, 20.0f);

                if (!(func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa0, self->unk2f98, self->unk2f9c) & 0xFF))
                {
                    self->unk2f98 = -1;
                    self->unk2f9c = -1;
                    self->unk2fa0 = -1;
                    self->unk2fa4 = 0;
                }

                Battle342AB0Object* target = self->unk2fa4;

                if (is_other_object(target, 0) != 0)
                {
                    target->unk3aa = 1;
                    target->unk33c = (s32)lib_find_named_entry((LibEntryManager*)target->unk50, (char*)D_3E3870);
                }

                self->unk570++;
                break;
            case 1:
                if (!(func_002AEF40(self->unk1f0) < 40.0f))
                {
                    resident_sound_play_at((ResidentSound*)g_sound, 0x211, (ResidentSoundEmitter*)self->unk28c, 0, 0, 0x7F, 0);
                    self->unk570++;
                }

                break;
            default:
                if (func_002AEF10(self->unk1f0) != 0)
                {
                    self->unk2fa4 = 0;
                }

                break;
        }
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00342C50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00342F80);

void func_002A1390(void* object0);

void func_00343240(BattleClass167290* self)
{
    switch (self->record->character_id)
    {
        case 0x19:
            self->unk2f90 = 0;
            break;
        case 0xDA:
            self->unk2f90 = 1;
            break;
        case 0xDB:
            self->unk2f90 = 2;
            break;
        case 220:
            self->unk2f90 = 3;
            break;
        case 0xDD:
            self->unk2f90 = 4;
            break;
        case 0x25F:
        case 0x264:
            self->unk2f90 = 5;
            break;
    }

    func_002A1390(self);
}

class Battle343310Object;

class Battle343310Object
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

struct Battle343310Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleClass1673E0* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

float func_002AEF40(void* object0);

s32 func_001F24C0(void* object0, s32 value1);

s32 memcpy_guess(s32 value0, s32 value1, s32 value2);

s32 func_003B62B0(void* object0, void* object1, s32 value2, s32 value3, s32 value4, float value5);

void func_003B6630(void* object0, void* object1);

void func_0027D8A0(void* object0);

void func_00343310(BattleClass1673E0* self)
{
    Battle343310Object5 data;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        Battle343310Object* target = (Battle343310Object*)self->unk2f90;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2f90 = 0;
        }

        self->action_step = 100;
    }

    u8 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[0];
            float result = func_002AEF40(&self->part_set);
            u16 value2 = timing->start_frame;
            float scale = (float)(u32)value2;

            if (!(result < scale))
            {
                void* state = &self->unkcc0;
                self->action_step++;
                s32 value268 = (s32)self->unk268;
                memcpy_guess((s32)&data, func_001F24C0(state, 20), 0x160);
                data.unkb8 = func_001F24C0(state, 0x11);
                data.unk124 = self;
                data.unk128 = 1;
                data.unk12c = self->action;
                self->unk2f90 = (Battle343310Object*)func_003B62B0(self, &data, value268, 2, 1, 180.0f);

                if ((Battle343310Object*)self->unk2f90 != 0)
                {
                    func_003B6630((Battle343310Object*)self->unk2f90, (void*)func_001F24C0(state, 0x15));
                }
            }

            break;
        case 1:
            BattleActionTiming* timing2 = &self->action_data[self->action]->timings[0];
            float result2 = func_002AEF40(&self->part_set);
            u16 value4 = timing2->end_frame;
            float scale2 = (float)(u32)value4;

            if (!(result2 < scale2))
            {
                self->action_step++;
                Battle343310Object* target2 = (Battle343310Object*)self->unk2f90;

                if (target2 != 0)
                {
                    target2->func_slot28();
                    self->unk2f90 = 0;
                }
            }

            break;
    }

    func_0027D8A0(self);
}

float func_002AEF40(void* object0);

void func_0027D8A0(void* object0);

void func_00343530(BattleClass1673E0* self)
{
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
                resident_sound_play_at((ResidentSound*)g_sound, 0x20D, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 80, 0x1388);
            }

            break;
    }

    func_0027D8A0(self);
}

class Battle343620Object;

class Battle343620Object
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

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_00343620(BattleClass1673E0* self, u8 value, u8 value2)
{
    if ((value2 & 0xFF) == 0xC)
    {
        Battle343620Object* target = (Battle343620Object*)self->unk2f90;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2f90 = 0;
        }
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_003436A0(BattleClass1673E0* self)
{
    switch (self->record->character_id)
    {
        case 0x10:
            self->unk2f94 = 0;
            break;
        case 0xB6:
            self->unk2f94 = 1;
            break;
        case 0xB7:
            self->unk2f94 = 2;
            break;
        case 0xB8:
            self->unk2f94 = 3;
            break;
        case 0xB9:
            self->unk2f94 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00343750);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_003439F0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u32 value1, s32 value2);

void func_00343B10(BattleClass167530* self, s32 value, s32 value2)
{
    BattleClass170160* target = self->unk2f9c.get();

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0.035714287f;
        self->unk2f9c.object = 0;
    }

    func_0028BDB0(self, value, value2);
    self->unk2fac = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00343BD0);

void func_002A1390(void* object0);

void func_00344030(BattleClass167530* self)
{
    s16 state = self->record->character_id;
    self->unk2f90 = 0;

    switch (state)
    {
        case 0xF:
        case 0x5D:
        case 0x5F:
            self->unk2f90 = 1;
        case 0x5C:
        case 0x5E:
        case 0x60:
            self->unk2f98 = 0;
            break;
        case 0x9E:
        case 0xA6:
        case 0xAE:
            self->unk2f90 = 1;
        case 0xA2:
        case 170:
        case 0xB2:
            self->unk2f98 = 1;
            break;
        case 0x9F:
        case 0xA7:
        case 0xAF:
            self->unk2f90 = 1;
        case 0xA3:
        case 0xAB:
        case 0xB3:
            self->unk2f98 = 2;
            break;
        case 160:
        case 0xA8:
        case 0xB0:
            self->unk2f90 = 1;
        case 0xA4:
        case 0xAC:
        case 180:
            self->unk2f98 = 3;
            break;
        case 0xA1:
        case 0xA9:
        case 0xB1:
            self->unk2f90 = 1;
        case 0xA5:
        case 0xAD:
        case 0xB5:
            self->unk2f98 = 4;
            break;
    }

    switch (state)
    {
        case 0xF:
        case 0x9E:
        case 0x9F:
        case 160:
        case 0xA1:
        case 0x5C:
        case 0xA2:
        case 0xA3:
        case 0xA4:
        case 0xA5:
            self->unk2f94 = 0;
            break;
        case 0x5D:
        case 0xA6:
        case 0xA7:
        case 0xA8:
        case 0xA9:
        case 0x5E:
        case 170:
        case 0xAB:
        case 0xAC:
        case 0xAD:
            self->unk2f94 = 1;
            break;
        case 0x5F:
        case 0xAE:
        case 0xAF:
        case 0xB0:
        case 0xB1:
        case 0x60:
        case 0xB2:
        case 0xB3:
        case 180:
        case 0xB5:
            self->unk2f94 = 2;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00344350);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00344740);

struct WrapperState003449B0
{
    u8 unk00[0x2F94];
    u32 unk2F94;
    u32 unk2F98;
};

void func_003449B0(Obj27E060* object, u8 current, u8 previous)
{
    WrapperState003449B0* receiver = (WrapperState003449B0*)object;
    receiver->unk2F98 = 0;
    receiver->unk2F94 = 0;
    func_0028BDB0(object, current, previous);
}

void func_002A1390(void* object0);

void func_003449D0(BattleClass167680* self)
{
    switch (self->record->character_id)
    {
        case 0xC:
            self->unk2f90 = 0;
            break;
        case 0x92:
            self->unk2f90 = 1;
            break;
        case 0x93:
            self->unk2f90 = 2;
            break;
        case 0x94:
            self->unk2f90 = 3;
            break;
        case 0x95:
            self->unk2f90 = 4;
            break;
    }

    self->unk2f98 = 0;
    func_002A1390(self);
}

class Battle344A80Object3;

class Battle344A80Object3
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
    u8 unk62[0x2E];
    u8 unk90[12];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle344A80Object5
{
    u8 unk00[0x10];
};

float func_002AEF40(void* object0);

void func_002ACD40(void* object0, s32 value1);

extern u8 D_3E1EF0[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

void func_0027D8A0(void* object0);

void func_00344A80(BattleClass1677D0* self)
{
    FieldVec4A vector;
    Battle344A80Object5 data;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[1];

            if (!(func_002AEF40(&self->part_set) < (float)(u32)timing->start_frame))
            {
                u32 result = battle_random();
                s32 state = 0x15D8;

                if ((result & 0xFF) <= 0x7F)
                {
                    state = 0x15D7;
                }

                func_002ACD40(self, state);
                self->unk2fd0 = resident_sound_play_at((ResidentSound*)g_sound, 0x1EE, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
                self->action_timer = 0.0f;
                self->action_step++;
            }

            break;
        case 1:
            BattleActionTiming* timing2 = &self->action_data[self->action]->timings[1];

            if (!(func_002AEF40(&self->part_set) < (float)(u32)timing2->end_frame))
            {
                s32 value2fd0 = self->unk2fd0;

                if (value2fd0 >= 0)
                {
                    resident_sound_stop((ResidentSound*)g_sound, value2fd0, 20);
                    self->unk2fd0 = -1;
                }

                self->action_step++;
            }
            else
            {
                float scale = self->action_timer - g_frame_ticks;
                self->action_timer = scale;

                if (scale <= 0.0f)
                {
                    Battle344A80Object3* target3 = (Battle344A80Object3*)self->unk268;

                    if (target3->unk61 == 0)
                    {
                        target3->func_slot60();
                    }

                    vector.x = target3->unk9c;
                    vector.y = target3->unkac;
                    vector.z = target3->unkbc;
                    vector.w = 1.0f;
                    lib_matrix_to_quaternion((FieldVec4B*)&data, (LibMatrix44Value*)target3->unk90);
                    func_0027BF90(self, D_3E1EF0, 4, &vector, &data, 0, 0, 30.0f);
                    self->action_timer = 15.0f;
                }
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00344D10);

void func_002ABCA0(void* object0);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_00344FC0(BattleClass1677D0* self)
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
            if (func_002AEF10(&self->part_set) != 0)
            {
                self->unk545_bits.bit2 = 1;
                self->unk545_bits.bit3 = 1;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00345080);

struct Battle345750Object;
struct Battle345750Object2;

struct Battle345750Object3 : public BattleEnemyActor
{
    u8 unk2f90[0x20];
    s32 unk2fb0;
    s32 unk2fb4;
    s32 unk2fb8;
    Battle345750Object* unk2fbc;
    s32 unk2fc0;
    s32 unk2fc4;
    s32 unk2fc8;
    Battle345750Object2* unk2fcc;
    s32 unk2fd0[1];
};

struct Battle345750Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle345750Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_00345750(Battle345750Object3* self, u8 value, u8 value2)
{
    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fb8, self->unk2fb0, self->unk2fb4) == 0)
    {
        self->unk2fb0 = -1;
        self->unk2fb4 = -1;
        self->unk2fb8 = -1;
        self->unk2fbc = 0;
    }

    Battle345750Object* target = self->unk2fbc;

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0x3D124925;
        self->unk2fbc = 0;
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fc8, self->unk2fc0, self->unk2fc4) == 0)
    {
        self->unk2fc0 = -1;
        self->unk2fc4 = -1;
        self->unk2fc8 = -1;
        self->unk2fcc = 0;
    }

    Battle345750Object2* target2 = self->unk2fcc;

    if (is_other_object(target2, 0) != 0)
    {
        target2->unk3a9 = 1;
        target2->unk360 = 0x3D124925;
        self->unk2fcc = 0;
    }

    for (s32 i = 0; i < 2; i++)
    {
        s32 value2fd0 = self->unk2fd0[i];

        if (value2fd0 >= 0)
        {
            resident_sound_stop((ResidentSound*)g_sound, value2fd0, 10);
            self->unk2fd0[i] = -1;
        }
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_003458C0(BattleClass1677D0* self)
{
    switch (self->record->character_id)
    {
        case 80:
            self->unk2f90 = 0;
            break;
        case 0x1CA:
            self->unk2f90 = 1;
            break;
        case 0x1CB:
            self->unk2f90 = 2;
            break;
        case 460:
            self->unk2f90 = 3;
            break;
        case 0x1CD:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00345970);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00345B10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00345D60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00345F80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_003461A0);

void func_00345970(void* object0, void* object1);

void func_0028BEC0(void* object0, void* object1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6);

void func_003464D0(void* self, void* object, s32 value, s32 value2, s32 value3, s32 value4, s32 value5)
{
    func_00345970(self, object);
    func_0028BEC0(self, object, value, value2, value3, value4, value5);
}

class Battle346560Object;

class Battle346560Object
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

void func_0028BDB0(void* object0, s32 value1, u8 value2);

void func_00346560(BattleClass167920* self, s32 value, u8 value2)
{
    Battle346560Object* target = (Battle346560Object*)self->unk2f98;

    if (target != 0)
    {
        target->func_slot28();
        self->unk2f98 = 0;
    }

    func_0028BDB0(self, value, value2);
}

extern u8 D_3E3E18[];

void func_002A1390(void* object0);

void func_003465D0(BattleClass167920* self)
{
    switch (self->record->character_id)
    {
        case 0x34:
            self->unk2f90 = 0;
            break;
        case 0x15A:
            self->unk2f90 = 1;
            break;
        case 0x15B:
            self->unk2f90 = 2;
            break;
        case 0x15C:
            self->unk2f90 = 3;
            break;
        case 0x15D:
            self->unk2f90 = 4;
            break;
    }

    self->unk2f94 = lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E3E18);
    func_002A1390(self);
}

struct Battle346690Object
{
    u8 unk00[0x298];
    s32 unk298;
    float unk29c;
    u8 unk2a0[0x1C0];
    FieldVec4A unk460;
    u8 unk470[0x88];
    s8 unk4f8;
    u8 unk4f9[0x3];
    s8 unk4fc;
    u8 unk4fd[0x33];
    s32 unk530;
    s32 unk534;
};

void func_002AE510(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

void func_00346690(Battle346690Object* self)
{
    self->unk4fc = 1;
    func_002AE510(self, 0, 1, 1, 0);
    self->unk298 = 2;
    self->unk29c = 10.0f;
    s32 state4 = 0;
    s32 state3 = 0;
    s32 state2 = 0;
    s32 state = 0;
    self->unk460 = state4;
    self->unk4f8 = 0;
    self->unk530 = 0;
    self->unk534 = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00346700);

extern u8 D_3E1E30[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

float func_002AEF40(void* object0);

void func_0027D8A0(void* object0);

void func_00346930(BattleClass167B00* self)
{
    u8 state;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk2f94.object = 0;
        self->action_step = 100;
    }

    u8 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            self->unk2f94.object = (BattleClass170160*)func_0027BF90(self, D_3E1E30, 4, &self->position, 0, (s32)self->model, &self->unk2f94.slot, 30.0f);

            void* value2fa0 = (void*)(s32)self->unk2f94.get();

            if (is_other_object(value2fa0, 0) != 0)
            {
                func_003B3060(value2fa0, (void*)func_001F24C0(&self->unkcc0, 30), 0);
            }

            state = self->action_step + 1;
            self->action_step = state;
            break;
        case 1:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[0];
            float result = func_002AEF40(&self->part_set);
            u16 value2 = timing->start_frame;
            float scale = (float)(u32)value2;

            if (!(result <= scale))
            {
                self->unk2f94.object = 0;
                state = self->action_step + 1;
                self->action_step = state;
                break;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00346AD0);

/** @brief Destroy the object. */
BattleClass167A70::~BattleClass167A70()
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00347410);

struct Battle347A70Object;
struct Battle347A70Object2;

struct Battle347A70Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle347A70Object* unk0c;
};

struct Battle347A70Object3 : public BattleEnemyActor
{
    u8 unk2f90[0x4];
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    Battle347A70Object2* unk2fa0;
    Battle347A70Object4 unk2fa4[1];
    u8 unk2fb4[0x30];
    s32 unk2fe4;
};

struct Battle347A70Object
{
    u8 unk00[0x360];
    float unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle347A70Object2
{
    u8 unk00[0x360];
    float unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

float func_002628E0(void* object0, void* object1, s32 value2);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_00347A70(Battle347A70Object3* self, u8 value, u8 value2)
{
    for (s32 i = 0; i < 4; i++)
    {
        if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa4[i].unk08, self->unk2fa4[i].unk00, self->unk2fa4[i].unk04) == 0)
        {
            self->unk2fa4[i].unk00 = -1;
            self->unk2fa4[i].unk04 = -1;
            self->unk2fa4[i].unk08 = -1;
            self->unk2fa4[i].unk0c = 0;
        }

        Battle347A70Object* target = self->unk2fa4[i].unk0c;

        if (is_other_object(target, 0) != 0)
        {
            target->unk3a9 = 1;
            target->unk360 = 0.25f;
            self->unk2fa4[i].unk0c = 0;
        }
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
    {
        self->unk2f94 = -1;
        self->unk2f98 = -1;
        self->unk2f9c = -1;
        self->unk2fa0 = 0;
    }

    Battle347A70Object2* target2 = self->unk2fa0;

    if (is_other_object(target2, 0) != 0)
    {
        target2->unk3a9 = 1;
        target2->unk360 = 0.25f;
        self->unk2fa0 = 0;
    }

    void* value2fe4 = (void*)self->unk2fe4;

    if (value2fe4 != 0 && value2fe4 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, value2fe4, 0);
        self->unk2fe4 = 0;
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_00347BF0(BattleClass167B00* self)
{
    switch (self->record->character_id)
    {
        case 0x2D:
            self->unk2f90 = 0;
            break;
        case 0x132:
            self->unk2f90 = 1;
            break;
        case 0x133:
            self->unk2f90 = 2;
            break;
        case 0x134:
            self->unk2f90 = 3;
            break;
        case 0x135:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00347CA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00347D90);

struct Battle347EC0Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[192];
    u8 unk2b0[432];
    float unk460;
    u8 unk464[0xAC];
    float unk510;
    u8 unk514;
};

float func_003C8B30(void* object0);
s32 func_002AEF10(void* object0);
void func_003C8A10(void* object0);
float func_004CF5E0(void* object0);
void func_004CCC50(void* object0, void* object1, float value2);

void func_00347EC0(Battle347EC0Object* value)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    s32 state;
    func_003C8B30(value);
    BattleData_68* target = D_1B6468->unk68;

    if (target->unk02 != 0 || (state = target->unk01 , state >= 5))
    {
        return;
    }

    if (state <= 8)
    {
        if (func_002AEF10(value->unk1f0) != 0)
        {
            func_003C8A10(value);
        }

        if (value->unk514 == 0)
        {
            vector = value->unk60;
            vector.y += value->unk510;
            value->unk510 += 0.98f;
            value->unk60 = vector;
        }

        vu0_scale_xyz(&vector2, value->unk2b0, value->unk460);
        vector2.y += value->unk510;
        func_004CF5E0(&vector2);
        func_004CCC50(&vector3, &vector2, 0.0f);
        value->unk90 = vector3;
    }
}

struct Battle347FE0Object3;

class Battle347FE0Object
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

    virtual s32 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x10];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[160];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    BattleClass167D50* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
};

struct Battle347FE0Object2Base
{
    u8 unk00[0x18];
};

class Battle347FE0Object2 : public Battle347FE0Object2Base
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

struct Battle347FE0Object6
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

struct Battle347FE0Object3
{
    u8 unk00[0x20];
    u8 unk20[48];
    u16 unk50;
    u16 unk52;
};

struct Battle347FE0Object4
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

s32 func_003C8680(void* object0);

extern u8 D_167C50[];
extern u8 D_167C74[];

void func_004CCC50(void* object0, void* object1, float value2);

float func_002AEF70(void* object0, float value1);

s32 func_001F24C0(void* object0, s32 value1);

s32 func_003AD0A0(s32 value0, s32 value1);

s32 func_00243E90(void* object0, void* object1, s32 value2, s32 value3);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

void func_003C82D0(void* object0, s32 value1, u32 value2);

struct Battle347FE0ObjectLayout
{
    s32 unk00;
    u8 unk04[0x5C];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x10];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[160];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    BattleClass167D50* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x2A0];
};

struct Battle347FE0ObjectLayoutInit : Battle347FE0ObjectLayout
{
    Battle347FE0ObjectLayoutInit()
    {
        func_003C8680(this);
    }

    ~Battle347FE0ObjectLayoutInit();
};

struct Battle347FE0ObjectLayoutMade : Battle347FE0ObjectLayoutInit
{
    Battle347FE0ObjectLayoutMade()
    {
        unk00 = (s32)D_167C50;
        unk2a8 = (s32)D_167C74;
    }
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_00347FE0(BattleClass167D50* self, Battle347FE0Object6* object)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    Battle347FE0Object* target = (Battle347FE0Object*)new (0) Battle347FE0ObjectLayoutMade;

    if (target != 0)
    {
        target->unk334 = (s32)self->target;
        target->unk338 = self;
        ((Battle347FE0Object2*)&target->unk290)->func_slot2C();
        target->unk358 = 1;
        target->unk35c = 0x12;
        vector = self->position;
        vector.x += object->unk00;
        vector.y += object->unk04;
        vector.z += object->unk08;
        vector.w = object->unk0c;
        target->unk60 = vector;
        clear_vector((LibVector4*)&vector2);
        vector2.y = -1.0f;
        func_004CCC50(&vector3, &vector2, 0.0f);
        target->unk90 = vector3;
        vector4.x = 0.5f;
        vector4.y = 0.5f;
        vector4.z = 0.5f;
        target->unk70 = vector4;
        func_002AEF70(target->unk1f0, 10.0f);
        void* state2 = &self->unkcc0;
        s32 result = func_001F24C0(state2, 0xF);
        s32 result2 = func_003AD0A0(result, func_001F24C0(state2, 0x10) - result);
        bool state = 1;

        if (result2 != 0)
        {
            if (target->func_slot54(func_001F24C0(state2, 0xD), func_001F24C0(state2, 0xE), result2, 1) != 0)
            {
                s32 result3 = func_00243E90(D_1B6468->unk18->unkb4, target, 1, 2);

                if (result3 >= 0)
                {
                    state = 0;
                    target->unk290 = 2;
                    target->unk294 = result3;
                    Battle347FE0Object3* target2 = (Battle347FE0Object3*)self->action_data[self->action];
                    Battle347FE0Object4* target3 = (Battle347FE0Object4*)target2->unk20;
                    target->unk350 = (float)(s32)target2->unk50;
                    func_003C82D0(target, func_003C8390(target, 8, (float)(u32)target3->unk02, (float)(u32)target3->unk04), target2->unk52);
                }
            }

            if (state)
            {
                target->func_slot10();
                FlushCache(0);
            }
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_003482A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00348510);

/** @brief Destroy the object. */
BattleClass167CC0::~BattleClass167CC0()
{
}

float func_002AEF40(void* object0);

void func_003482A0(void* object0, s32 value1, s32 value2);

void func_0027D440(void* object0);

void func_00348900(BattleClass167D50* self)
{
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
                func_003482A0(self, 7, 0);
                self->action_step++;
            }

            break;
    }

    func_0027D440(self);
}

float func_002AEF40(void* object0);

void func_003482A0(void* object0, s32 value1, s32 value2);

void func_0027D690(void* object0);

void func_003489E0(BattleClass167D50* self)
{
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
                func_003482A0(self, 3, 1);
                self->action_step++;
            }

            break;
    }

    func_0027D690(self);
}

float func_002AEF40(void* object0);

void func_00348510(void* object0, s32 value1);

void func_0027D920(void* object0);

void func_00348AC0(BattleClass167D50* self)
{
    u8 value561 = self->action;

    if (value561 == 6)
    {
        switch (self->action_step)
        {
            case 0:
                BattleActionTiming* timing = &self->action_data[value561]->timings[0];
                float result = func_002AEF40(&self->part_set);
                u16 value2 = timing->start_frame;
                float scale = (float)(u32)value2;

                if (!(result < scale))
                {
                    func_00348510(self, 1);
                    self->action_step++;
                }

                break;
        }
    }

    func_0027D920(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00348B80);

float func_002AEF40(void* object0);

s32 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_002AAFE0(void* object0);

void func_00348D40(BattleClass167EA0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->func_slot20(0xE8, 0, 0, 0.0f);
            self->action_step++;
            return;
        case 1:
            if (func_002AEF40(&self->part_set) < 15.0f)
            {
                return;
            }

            self->action_step++;
            self->unk2fec = -0.06666667f * self->unk6a4;
            return;
        default:
            if (!(func_002AEF40(&self->part_set) < 30.0f))
            {
                self->unk2fec = 0.0f;
            }

            if (func_002AEF10(&self->part_set) == 0)
            {
                clear_vector((LibVector4*)&self->unka0);
                self->unka0.w = 1.0f;
                self->unka0.y = self->unk2fec;
                self->unk530 = 0;
                self->unk532 = 0;
                return;
            }

            func_002A0720(self, 0);
            func_002AAFE0(self);
            self->unk2fe8 = 600.0f;
            break;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00348E90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00349360);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_003497A0);

void func_002A06A0(void* object0, s32 value1, s32 value2, s32 value3, float value4);

void func_003499D0(BattleClass167EA0* self, s32 value, s32 value2, s32 value3, float amount)
{
    s32 state = value;

    if (self->unk6a8 != 0.0f)
    {
        switch (state)
        {
            case 8:
                state = 0xEA;
                break;
        }
    }

    func_002A06A0(self, state, value2, value3, amount);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00349A20);

struct Battle349CB0Object;
struct Battle349CB0Object2;

struct Battle349CB0Object
{
    u8 unk00[0x9C];
    float unk9c;
    u8 unka0[0x1C];
    float unkbc;
};

struct Battle349CB0Object2
{
    u8 unk00[0x9C];
    float unk9c;
    u8 unka0[0x1C];
    float unkbc;
};

float func_002A0720(void* object0, s32 value1);

void func_0027F800(void* object0);

void func_00349CB0(BattleClass167EA0* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;

    if (self->unk544_bits.bit5 != 0)
    {
        BattleData_68* target2 = D_1B6468->unk68;

        if (target2->unk02 == 0)
        {
            u8 value1 = target2->unk01;

            if (value1 <= 8)
            {
                if (value1 == 4)
                {
                    if (self->unk2fe4 != 0)
                    {
                        Battle349CB0Object* target3 = (Battle349CB0Object*)self->sound_emitter;
                        Battle349CB0Object2* target = (Battle349CB0Object2*)self->target->sound_emitter;
                        float scale2 = target->unk9c - target3->unk9c;
                        float scale = target->unkbc - target3->unkbc;
                        ((LibVector4*)&vector3)->func_004CDA40((LibVector4*)&self->rotation);
                        vector = vector3;
                        vector.y = 1.5707964f - atan2f(scale, scale2);
                        vector.w = 1.0f;
                        float scale3 = vector.y;

                        if (!(scale3 < 3.1415927f))
                        {
                            vector.y = scale3 - 6.2831855f;
                        }

                        lib_quaternion_from_euler((FieldVec4B*)&vector2, (float*)&vector);
                        self->rotation = vector2;
                        self->unk2fe4 = 0;
                    }

                    if (self->unk2fe5 != 0 && self->unk55e == 0 && self->unk545_bits.bit4 == 0)
                    {
                        self->unk2fe5 = 0;

                        if (self->unk533 == 0)
                        {
                            self->unk2fe8 = 1800.0f;
                            func_002A0720(self, 0xC);
                            self->func_slot84(20);
                        }
                        else if (!(self->unk6a8 < 0.5f * self->unk6a4))
                        {
                            self->unk2fe8 = 600.0f;
                            func_002A0720(self, 0xC);
                            self->func_slot84(0x15);
                        }
                    }
                }

                float value2fe8 = self->unk2fe8;

                if (!(value2fe8 <= 0.0f))
                {
                    self->unk2fe8 = value2fe8 - g_frame_ticks;
                }
            }
        }

        func_0027F800(self);
    }
}

void func_002A1390(void* object0);

void func_00349EC0(BattleClass167EA0* self)
{
    switch (self->record->character_id)
    {
        case 8:
            self->unk2f90 = 0;
            break;
        case 130:
            self->unk2f90 = 1;
            break;
        case 0x83:
            self->unk2f90 = 2;
            break;
        case 0x84:
            self->unk2f90 = 3;
            break;
        case 0x85:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00349F70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034A1A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034A3D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034AAB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034AC70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034AFC0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_0034B600(BattleClass167FF0* self, u8 value, u8 value2)
{
    s32 state = value2;

    if (state == 5)
    {
        s32 state2 = 0;
        BattleClass167FF0* target4 = self;
        BattleClass167FF0* target3 = self;

        do
        {
            if (func_00243D50(D_1B6468->unk18->unkb4, target4->unk2f94.pool, target4->unk2f94.slot, target4->unk2f94.serial) == 0)
            {
                target4->unk2f94.slot = -1;
                target4->unk2f94.serial = -1;
                target4->unk2f94.pool = -1;
                target4->unk2f94.object = 0;
            }

            BattleEffect* target = target4->unk2f94.object;

            if (is_other_object(target, 0) != 0)
            {
                target->unk3a9 = 1;
                target->unk360 = 0.035714287f;
                target4->unk2f94.object = 0;
            }

            s32 value2ff8 = target3->unk2ff8;

            if (value2ff8 >= 0)
            {
                resident_sound_stop((ResidentSound*)g_sound, value2ff8, 0);
                target3->unk2ff8 = -1;
            }

            state2++;
            target4 = (BattleClass167FF0*)((u8*)target4 + 0x10);
            target3 = (BattleClass167FF0*)((u8*)target3 + 4);
        } while (state2 < 3);
    }
    else if (state == 0xC)
    {
        if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fc4.pool, self->unk2fc4.slot, self->unk2fc4.serial) == 0)
        {
            self->unk2fc4.slot = -1;
            self->unk2fc4.serial = -1;
            self->unk2fc4.pool = -1;
            self->unk2fc4.object = 0;
        }

        BattleClass170160* target2 = self->unk2fc4.object;

        if (is_other_object(target2, 0) != 0)
        {
            target2->unk3a9 = 1;
            target2->unk360 = 0.035714287f;
            self->unk2fc4.object = 0;
            self->unk2fe4 = 0;
            self->unk2fe8 = 0;
            self->unk2fec = 0;
        }

        s32 value2ff82 = self->unk2ff8;

        if (value2ff82 >= 0)
        {
            resident_sound_stop((ResidentSound*)g_sound, value2ff82, 0);
            self->unk2ff8 = -1;
        }
    }

    self->unk3004 = 0;
    self->unk3010 = 0;
    self->unk301c = 0;
    self->unk3028 = 0;
    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_0034B7F0(BattleClass167FF0* self)
{
    switch (self->record->character_id)
    {
        case 0x4B:
            self->unk2f90 = 0;
            break;
        case 0x1B6:
            self->unk2f90 = 1;
            break;
        case 0x1B7:
            self->unk2f90 = 2;
            break;
        case 440:
            self->unk2f90 = 3;
            break;
        case 0x1B9:
            self->unk2f90 = 4;
            break;
        case 0x25E:
        case 0x263:
            self->unk2f90 = 5;
            break;
    }

    func_002A1390(self);
}

void func_002ABCA0(void* object0);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_0034B8C0(BattleClass168140* self)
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
            if (func_002AEF10(&self->part_set) != 0)
            {
                self->unk545_bits.bit2 = 1;
                self->unk545_bits.bit3 = 1;
            }

            break;
    }

    func_0027D8A0(self);
}

void func_002A1390(void* object0);

void func_0034B980(BattleClass168140* self)
{
    switch (self->record->character_id)
    {
        case 0x3F:
            self->unk2f90 = 0;
            break;
        case 390:
            self->unk2f90 = 1;
            break;
        case 0x187:
            self->unk2f90 = 2;
            break;
        case 0x188:
            self->unk2f90 = 3;
            break;
        case 0x189:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034BA30);

struct Battle34BCD0Object2
{
    u8 unk00[0x10];
};

float func_002AEF40(void* object0);

float func_004CCBE0(void* object0, void* object1);

float func_003AE190(void* object0, void* object1, void* object2, float value3, float value4);

void func_004CEE30(void* object0, void* object1, float value2);

void func_0027D8A0(void* object0);

void func_0034BCD0(BattleClass168290* self)
{
    Battle34BCD0Object2 data;

    switch (self->action_step)
    {
        case 0:
            if (!(func_002AEF40(&self->part_set) < 48.0f))
            {
                resident_sound_play_at((ResidentSound*)g_sound, 0x210, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
                self->action_step++;
            }

            break;
        case 1:
            func_004CCBE0(&self->rotation, &data);
            func_003AE190(&self->position, (void*)((s32)self->target + 0x60), &data, 0.12217305f, 0.0f);
            FieldVec4A vector;
            clear_vector((LibVector4*)&vector);
            func_004CEE30(&vector, &data, 0.0f);
            lib_quaternion_from_euler((FieldVec4B*)&self->rotation, (float*)&vector);

            if (!(func_002AEF40(&self->part_set) < 82.0f))
            {
                self->action_step++;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034BDF0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, s32 value1, s32 value2);

void func_0034BEA0(BattleClass168290* self, s32 value, s32 value2)
{
    if (!(func_00243D50(D_1B6468->unk18->unkb4, self->unk2f9c, self->unk2f94, self->unk2f98) & 0xFF))
    {
        self->unk2f94 = -1;
        self->unk2f98 = -1;
        self->unk2f9c = -1;
        self->unk2fa0 = 0;
    }

    BattleClass170160* target = self->unk2fa0;

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0.035714287f;
        self->unk2fa0 = 0;
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_0034BF60(BattleClass168290* self)
{
    switch (self->record->character_id)
    {
        case 0x3E:
            self->unk2f90 = 0;
            break;
        case 0x182:
            self->unk2f90 = 1;
            break;
        case 0x183:
            self->unk2f90 = 2;
            break;
        case 0x184:
            self->unk2f90 = 3;
            break;
        case 0x185:
            self->unk2f90 = 4;
            break;
        case 0x251:
            self->unk2f90 = 5;
            break;
        case 0x11:
            self->unk2f90 = 0x10;
            break;
        case 0xBA:
            self->unk2f90 = 0x11;
            break;
        case 0xBB:
            self->unk2f90 = 0x12;
            break;
        case 0xBC:
            self->unk2f90 = 0x13;
            break;
        case 0xBD:
            self->unk2f90 = 20;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034C0A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034C1A0);

struct Battle34C4F0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x134];
    u8 unk220[160];
    s32 unk2c0;
};

extern u8 D_1683E0[];
extern u8 D_168400[];
extern u8 D_16843C[];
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
void* func_0034C4F0(Battle34C4F0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1683E0;
        self->unke8 = (s32)D_168400;
        self->unk2c0 = (s32)D_16843C;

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

struct FloatField2F94_00340310 { u8 pad[0x2F94]; float value; };

void func_0034C5E0(void* object)
{
    if (((FloatField2F94_00340310*)object)->value == 0.0f)
    {
        func_0027E740(object);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034C620);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034C830);

void func_0034C9C0(Obj27E060* object, u8 first_code, u8 second_code)
{
    func_0028BDB0(object, first_code, second_code);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034C9E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034CB90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034CCA0);

class Battle34CEC0Object;

class Battle34CEC0Object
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

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_0034CEC0(BattleClass1685C0* self, u8 value, u8 value2)
{
    if ((value2 & 0xFF) == 0xC)
    {
        Battle34CEC0Object* target = (Battle34CEC0Object*)self->unk2f94;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2f94 = 0;
        }
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_0034CF40(BattleClass1685C0* self)
{
    switch (self->record->character_id)
    {
        case 0x30:
            self->unk2f90 = 0;
            break;
        case 0x142:
            self->unk2f90 = 1;
            break;
        case 0x143:
            self->unk2f90 = 2;
            break;
        case 0x144:
            self->unk2f90 = 3;
            break;
        case 0x145:
            self->unk2f90 = 4;
            break;
        case 0x257:
        case 0x273:
            self->unk2f90 = 5;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034D010);

extern u8 D_3E1B78[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

float func_002AEF40(void* object0);

extern u8 D_3E1B60[];
extern u8 D_3E1B90[];

s32 func_0034D010(void* object0, void* object1, void* object2, float value3, float value4);

s32 func_002AEF10(void* object0);

extern u8 D_3E1BB8[];
extern u8 D_3E1BA0[];
extern u8 D_3E1BD0[];

s32 func_003B4160(void* object0, s8 value1, void* object2);

void func_0027D8A0(void* object0);

void func_0034D170(BattleClass168710* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    u8 value561 = self->action;

    if (value561 == 0)
    {
        switch (self->action_step)
        {
            case 0:
                self->unk2f94.object = (BattleEffect*)func_0027BD10(self, D_3E1B78, &self->position, &self->rotation, (s32)self->model, &self->unk2f94.slot, 0.0f);
                self->action_step++;
                break;
            case 1:
                BattleActionTiming* timing = &self->action_data[value561]->timings[0];

                if (!(func_002AEF40(&self->part_set) < (float)(u32)timing->start_frame))
                {
                    self->action_step++;
                    func_0034D010(self, D_3E1B60, D_3E1B90, 700.0f, 20.0f);
                }

                break;
            default:
                if (func_002AEF10(&self->part_set) != 0)
                {
                    self->unk2f94.object = 0;
                }

                break;
        }
    }

    u8 value5612 = self->action;

    if (value5612 == 6)
    {
        switch (self->action_step)
        {
            case 0:
                self->unk2f94.object = (BattleEffect*)func_0027BD10(self, D_3E1BB8, &self->position, &self->rotation, (s32)self->model, &self->unk2f94.slot, 0.0f);
                self->action_step++;
                break;
            case 1:
                BattleActionTiming* timing2 = &self->action_data[value5612]->timings[0];

                if (!(func_002AEF40(&self->part_set) < (float)(u32)timing2->start_frame))
                {
                    self->action_step++;
                    s32 result = func_0034D010(self, D_3E1BA0, D_3E1BD0, 700.0f, 20.0f);

                    if (result != 0)
                    {
                        func_003B4160((void*)(result + 0x290), 6, 0);
                    }
                }

                break;
            default:
                if (func_002AEF10(&self->part_set) != 0)
                {
                    self->unk2f94.object = 0;
                }

                break;
        }
    }

    func_0027D8A0(self);
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, s32 value2);

void func_0034D3F0(BattleClass168710* self, u8 value, s32 value2)
{
    if ((value2 & 0xFF) == 5)
    {
        BattleEffect* target = self->unk2f94.get();

        if (is_other_object(target, 0) != 0)
        {
            target->unk3a9 = 1;
            target->unk360 = 0.035714287f;
            self->unk2f94.object = 0;
        }
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_0034D4B0(BattleClass168710* self)
{
    switch (self->record->character_id)
    {
        case 0x2B:
            self->unk2f90 = 0;
            break;
        case 0x12A:
            self->unk2f90 = 1;
            break;
        case 0x12B:
            self->unk2f90 = 2;
            break;
        case 300:
            self->unk2f90 = 3;
            break;
        case 0x12D:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

s32 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_0034D560(BattleClass168860* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->func_slot20(0xED, 0, 0, 0.0f);
            self->action_step++;
            break;
        default:
            if (func_002AEF10(&self->part_set) != 0)
            {
                func_002A0720(self, 0);
            }

            break;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034D600);

extern u8 D_3E1B50[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E3860[];

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_0034D810(BattleClass168860* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->unk2fa4.object = (BattleClass170160*)((BattleClass170160*)func_0027BF90(self, D_3E1B50, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2fa4.slot, 0.0f));

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa4.pool, self->unk2fa4.slot, self->unk2fa4.serial) == 0)
            {
                self->unk2fa4.slot = -1;
                self->unk2fa4.serial = -1;
                self->unk2fa4.pool = -1;
                self->unk2fa4.object = 0;
            }

            BattleClass170160* target = self->unk2fa4.object;

            if (is_other_object(target, 0) != 0)
            {
                target->unk3aa = 1;
                target->unk33c = lib_find_named_entry((LibEntryManager*)target->model, (char*)D_3E3860);
            }

            self->action_step++;
            break;
        default:
            if (func_002AEF10((void*)((s32)self + 0x1F0)) != 0)
            {
                self->unk2fa4.object = 0;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034D940);

extern u8 D_3E1B40[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E3860[];

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_0034DB60(BattleClass168860* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->unk2fa4.object = (BattleClass170160*)((BattleClass170160*)func_0027BF90(self, D_3E1B40, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2fa4.slot, 0.0f));

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa4.pool, self->unk2fa4.slot, self->unk2fa4.serial) == 0)
            {
                self->unk2fa4.slot = -1;
                self->unk2fa4.serial = -1;
                self->unk2fa4.pool = -1;
                self->unk2fa4.object = 0;
            }

            BattleClass170160* target = self->unk2fa4.object;

            if (is_other_object(target, 0) != 0)
            {
                target->unk3aa = 1;
                target->unk33c = lib_find_named_entry((LibEntryManager*)target->model, (char*)D_3E3860);
            }

            self->action_step++;
            break;
        default:
            if (func_002AEF10((void*)((s32)self + 0x1F0)) != 0)
            {
                self->unk2fa4.object = 0;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034DC90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034DFD0);

void func_002A1390(void* object0);

void func_0034E1D0(BattleClass168860* self)
{
    switch (self->record->character_id)
    {
        case 0x22:
            self->unk2f90 = 0;
            break;
        case 0x106:
            self->unk2f90 = 1;
            break;
        case 0x107:
            self->unk2f90 = 2;
            break;
        case 0x108:
            self->unk2f90 = 3;
            break;
        case 0x109:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034E280);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034E5C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034E6F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034E880);

void func_002A1390(void* object0);

void func_0034E980(BattleClass1689B0* self)
{
    switch (self->record->character_id)
    {
        case 0x21:
            self->unk2fa0 = 1;
            self->unk2f9c = 0;
            break;
        case 0xFE:
            self->unk2fa0 = 1;
            self->unk2f9c = 1;
            break;
        case 0xFF:
            self->unk2fa0 = 1;
            self->unk2f9c = 2;
            break;
        case 0x100:
            self->unk2fa0 = 1;
            self->unk2f9c = 3;
            break;
        case 0x101:
            self->unk2fa0 = 1;
            self->unk2f9c = 4;
            break;
        case 0x259:
        case 0x275:
            self->unk2fa0 = 1;
            self->unk2f9c = 5;
            break;
        case 0x62:
            self->unk2fa0 = 0;
            self->unk2f9c = 0;
            break;
        case 0x102:
            self->unk2fa0 = 0;
            self->unk2f9c = 1;
            break;
        case 0x103:
            self->unk2fa0 = 0;
            self->unk2f9c = 2;
            break;
        case 260:
            self->unk2fa0 = 0;
            self->unk2f9c = 3;
            break;
        case 0x105:
            self->unk2fa0 = 0;
            self->unk2f9c = 4;
            break;
    }

    self->unk2f90 = 0;
    self->unk2f94 = 0;
    self->unk2f98 = 0;
    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034EB00);

void func_002AE510(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

void func_0027D8A0(void* object0);

void func_0034EEB0(BattleClass168B00* self)
{
    if (D_1B6468->unk68->unk01 > 4 || self->unk2f94 == 0)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            func_002AE510(self, battle_random() % 10 + 9, 1, 1, 0);
            self->action_step++;
            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034EFA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034F290);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_0034F760(BattleClass168B00* self, u8 value, u8 value2)
{
    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa0.pool, self->unk2fa0.slot, self->unk2fa0.serial) == 0)
    {
        self->unk2fa0.slot = -1;
        self->unk2fa0.serial = -1;
        self->unk2fa0.pool = -1;
        self->unk2fa0.object = 0;
    }

    BattleEffect* target = self->unk2fa0.object;

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0.035714287f;
        self->unk2fa0.object = 0;
    }

    s32 value2fb0 = self->unk2fb0;

    if (value2fb0 >= 0)
    {
        resident_sound_stop((ResidentSound*)g_sound, value2fb0, 10);
        self->unk2fb0 = -1;
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_0034F840(BattleClass168B00* self)
{
    switch (self->record->character_id)
    {
        case 30:
            self->unk2f94 = 1;
            self->unk2f90 = 0;
            break;
        case 0xEE:
            self->unk2f94 = 1;
            self->unk2f90 = 1;
            break;
        case 0xEF:
            self->unk2f94 = 1;
            self->unk2f90 = 2;
            break;
        case 240:
            self->unk2f94 = 1;
            self->unk2f90 = 3;
            break;
        case 0xF1:
            self->unk2f94 = 1;
            self->unk2f90 = 4;
            break;
        case 0x61:
            self->unk2f94 = 0;
            self->unk2f90 = 0;
            break;
        case 0xF2:
            self->unk2f94 = 0;
            self->unk2f90 = 1;
            break;
        case 0xF3:
            self->unk2f94 = 0;
            self->unk2f90 = 2;
            break;
        case 0xF4:
            self->unk2f94 = 0;
            self->unk2f90 = 3;
            break;
        case 0xF5:
            self->unk2f94 = 0;
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

void func_002ABCA0(void* object0);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_0034F990(BattleClass168C50* self)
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
            if (func_002AEF10(&self->part_set) != 0)
            {
                self->unk545_bits.bit2 = 1;
                self->unk545_bits.bit3 = 1;
            }

            break;
    }

    func_0027D8A0(self);
}

float func_002AEF40(void* object0);

void func_0027D8A0(void* object0);

void func_0034FA50(BattleClass168C50* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    u8 value561 = self->action;

    if (value561 == 6 && self->unk2f90 == 1)
    {
        switch (self->action_step)
        {
            case 0:
                BattleActionTiming* timing = &self->action_data[value561]->timings[0];
                float result = func_002AEF40(&self->part_set);
                u16 value4 = timing->end_frame;
                float scale = (float)(u32)value4;

                if (!(result < scale))
                {
                    resident_sound_play_at((ResidentSound*)g_sound, 0x198, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, -0x5DC);
                    self->action_step++;
                }

                break;
        }
    }

    func_0027D8A0(self);
}

void func_002A1390(void* object0);

void func_0034FB60(BattleClass168C50* self)
{
    switch (self->record->character_id)
    {
        case 0x23E:
            self->unk2f90 = 1;
            break;
        default:
            self->unk2f90 = 0;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_0034FBC0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_00350230(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E1A30[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_0034FE90(BattleClass168DA0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk571 = 100;

        if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f98.pool, self->unk2f98.slot, self->unk2f98.serial) == 0)
        {
            self->unk2f98.slot = -1;
            self->unk2f98.serial = -1;
            self->unk2f98.pool = -1;
            self->unk2f98.object = 0;
        }

        BattleClass170160* target = self->unk2f98.object;

        if (is_other_object(target, 0) != 0)
        {
            target->unk3a9 = 1;
            target->unk360 = 0.035714287f;
            self->unk2f98.object = 0;
        }
    }

    func_00350230(self, 0x209, 100, 0);

    switch (self->unk571)
    {
        case 0:
            self->unk2f98.object = (BattleClass170160*)((BattleClass170160*)func_0027BF90(self, D_3E1A30, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2f98.slot, 20.0f));

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f98.pool, self->unk2f98.slot, self->unk2f98.serial) == 0)
            {
                self->unk2f98.slot = -1;
                self->unk2f98.serial = -1;
                self->unk2f98.pool = -1;
                self->unk2f98.object = 0;
            }

            BattleClass170160* target2 = self->unk2f98.object;

            if (is_other_object(target2, 0) != 0)
            {
                target2->unk3a5 = 1;
                target2->unk3a6 = 0;
                target2->unk3a7 = 0;
            }

            self->unk571++;
            break;
        default:
            if (func_002AEF10((void*)((s32)self + 0x1F0)) != 0)
            {
                self->unk2f98.object = 0;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00350030);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00340310", func_00350230);

