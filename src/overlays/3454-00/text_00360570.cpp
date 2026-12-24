#include "include_asm.h"
#include "overlays/3454-00/battle_objects.h"
#include "main/resident_data.h"
#include "main/sound.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/lib/vector.h"
#include "main/utility.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/lib/animation.h"
#include "ee.h"
#include "sdk/main/libm_guess_0013F3E0.h"

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00360570);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00360650);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E1610[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

u8 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_00360870(BattleClass16AE00* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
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

        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->unk2f94.object = (BattleClass170160*)((BattleClass170160*)func_0027BF90(self, D_3E1610, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2f94.slot, 20.0f));

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f94.pool, self->unk2f94.slot, self->unk2f94.serial) == 0)
            {
                self->unk2f94.slot = -1;
                self->unk2f94.serial = -1;
                self->unk2f94.pool = -1;
                self->unk2f94.object = 0;
            }

            BattleClass170160* target2 = self->unk2f94.object;

            if (is_other_object(target2, 0) != 0)
            {
                func_003B3060(target2, (void*)func_001F24C0(&self->unkcc0, 0x27), 0);
            }

            self->action_step++;
            break;
        default:
            if (func_002AEF10((void*)((s32)self + 0x1F0)))
            {
                self->unk2f94.object = 0;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00360A10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00360CA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00361220);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u32 value1, u32 value2);

void func_00361730(BattleClass16AE00* self, s32 value, s32 value2)
{
    BattleClass170160* target = self->unk2f94.get();

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0.035714287f;
        self->unk2f94.object = 0;
    }

    func_0028BDB0(self, value, value2);
}

struct Battle3617F0ObjectBits544
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle3617F0Object
{
    u8 unk00[0x60];
    u8 unk60[1252];
    union
    {
        u8 unk544;
        Battle3617F0ObjectBits544 unk544_bits;
    };
    u8 unk545[0x2];
    u8 unk547[6];
    u8 unk54d[17];
    u8 unk55e;
};

void func_00360570(void* object0, void* object1, float value2, float value3, float value4, float value5);

void func_0027F800(void* object0);

void func_003617F0(Battle3617F0Object* self)
{
    if (self->unk544_bits.bit5 != 0)
    {
        BattleData_68* target = D_1B6468->unk68;

        if (target->unk02 == 0)
        {
            u8 value1 = target->unk01;

            if (value1 < 9 && value1 == 4)
            {
                s32 state = 0;

                if (self->unk55e == 1)
                {
                    do
                    {
                        if (self->unk547[state] != 0 && self->unk54d[state] == 0)
                        {
                            func_00360570(self, self->unk60, -150.0f, -15.0f, 150.0f, 100.0f);
                        }

                        state++;
                    } while (state < 2);
                }
            }
        }

        func_0027F800(self);
    }
}

void func_002A1390(void* object0);

void func_003618D0(BattleClass16AE00* self)
{
    switch (self->record->character_id)
    {
        case 0x203:
            self->unk2f90 = 0;
            break;
        case 0x23B:
            self->unk2f90 = 1;
            break;
    }

    func_002A1390(self);
}

struct Battle361930Object
{
    u8 unk00[0x268];
    s32 unk268;
    u8 unk26c[0x2F5];
    u8 unk561;
    u8 unk562[0x75E];
    u8 unkcc0[8916];
    s32 unk2f94[1];
};

struct Battle361930Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

struct Battle361930Object3
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    Battle361930Object* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

s32 func_001F24C0(void* object0, s32 value1);

s32 memcpy_guess(s32 value0, s32 value1, s32 value2);

s32 func_003AF360(void* object0);

s32 func_003B62B0(void* object0, void* object1, s32 value2, s32 value3, s32 value4, float value5);

void func_003B6630(void* object0, void* object1);

void func_00361930(Battle361930Object* self, Battle361930Object2* object, s32 value)
{
    Battle361930Object3 data;
    void* state = self->unkcc0;
    s32 value268 = self->unk268;
    memcpy_guess((s32)&data, func_001F24C0(state, object->unk00), 0x160);

    if (value == 0)
    {
        data.unkb8 = func_001F24C0(state, object->unk04);
    }
    else
    {
        data.unkb8 = func_003AF360(D_1B6468->unk18->unke4);
    }

    data.unk124 = self;
    data.unk128 = 1;
    data.unk12c = self->unk561;
    void* result = (void*)func_003B62B0(self, &data, value268, 1, 1, 0.0f);

    if (result != 0)
    {
        s32 value8 = object->unk08;

        if (value8 >= 0)
        {
            func_003B6630(result, (void*)func_001F24C0(state, value8));
        }
    }

    self->unk2f94[value] = (s32)result;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00361A40);

class Battle362470Object;
class Battle362470Object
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

struct Battle362470Object5
{
    u8 unk00[0x10];
};

void func_002ACD40(void* object0, s32 value1);

float func_002AEF40(void* object0);

extern u8 D_3E14D0[];

void func_00361930(void* object0, void* object1, s32 value2);

extern u8 D_3E14F0[];

void func_0027C5C0(void* object0, void* object1, void* object2, void* object3);

float func_002A2590(void* object0, void* object1, float value2);

void func_0027D8A0(void* object0);

void func_00362470(BattleClass16AF50* self)
{
    Battle362470Object5 data;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        for (s32 i = 0; i < 2; i++)
        {
            Battle362470Object* target = (Battle362470Object*)self->unk2f94[i];

            if (target != 0)
            {
                target->func_slot28();
                self->unk2f94[i] = 0;
            }
        }

        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            if (self->unk2f90 >> 4 == 1)
            {
                func_002ACD40(self, 0x15A6);
            }

            self->action_step++;
            break;
        case 1:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[0];

            if (!(func_002AEF40(&self->part_set) < (float)(u32)timing->start_frame))
            {
                s32 state = (self->unk2f90 >> 4) * 0xC;
                func_00361930(self, (void*)((s32)D_3E14D0 + state), 0);
                func_00361930(self, (void*)((s32)D_3E14F0 + state), 1);
                self->action_step++;
            }

            func_0027C5C0(self, self->sound_emitter, self->target->sound_emitter, &data);
            func_002A2590(self, &data, 0.5f);
            break;
        case 2:
            BattleActionTiming* timing2 = &self->action_data[self->action]->timings[0];

            if (!(func_002AEF40(&self->part_set) < (float)(u32)timing2->end_frame))
            {
                for (s32 j = 0; j < 2; j++)
                {
                    Battle362470Object* target2 = (Battle362470Object*)self->unk2f94[j];

                    if (target2 != 0)
                    {
                        target2->func_slot28();
                        self->unk2f94[j] = 0;
                    }
                }

                self->action_step++;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_003626D0);

void func_002ABCA0(void* object0);

u8 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_00362E40(BattleClass16AF50* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            func_002ABCA0(self);
            resident_sound_play_at((ResidentSound*)g_sound, 0x248, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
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

class Battle362F20Object;

class Battle362F20Object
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

struct Battle362F20Object6
{
    u8 unk00[0xC];
};

struct Battle362F20Object3
{
    Battle362F20Object6 unk00[1];
};

float func_002AEF40(void* object0);

extern u8 D_3E14B0[];

void func_00361930(void* object0, void* object1, s32 value2);

void func_0027D8A0(void* object0);

void func_00362F20(BattleClass16AF50* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        Battle362F20Object* target = (Battle362F20Object*)self->unk2f94[0];

        if (target != 0)
        {
            target->func_slot28();
            self->unk2f94[0] = 0;
        }

        self->action_step = 100;
    }

    u8 value561 = self->action;

    if (value561 == 0)
    {
        switch (self->action_step)
        {
            case 0:
                resident_sound_play_at((ResidentSound*)g_sound, 0x248, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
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
                    func_00361930(self, (void*)((s32)((Battle362F20Object3*)D_3E14B0) + (self->unk2f90 >> 4) * 0xC), 0);
                    self->action_step++;
                }

                break;
            case 1:
                BattleActionTiming* timing2 = &self->action_data[value561]->timings[0];

                if (!(func_002AEF40(&self->part_set) < (float)(u32)timing2->end_frame))
                {
                    Battle362F20Object* target2 = (Battle362F20Object*)self->unk2f94[0];

                    if (target2 != 0)
                    {
                        target2->func_slot28();
                        self->unk2f94[0] = 0;
                    }

                    self->action_step++;
                }

                break;
        }
    }

    func_0027D8A0(self);
}

class Battle363130Object;
class Battle363130Object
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

void func_003A1B60(void* object0);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_00363130(BattleClass16AF50* self, u8 value2, u8 value3)
{
    self->unk541_bits.bit6 = 0;
    self->unk542_bits.bit0 = 0;
    self->unk542_bits.bit1 = 0;

    for (s32 i = 0; i < 2; i++)
    {
        Battle363130Object* target = (Battle363130Object*)self->unk2f94[i];

        if (target != 0)
        {
            target->func_slot28();
            self->unk2f94[i] = 0;
        }
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa4.pool, self->unk2fa4.slot, self->unk2fa4.serial) == 0)
    {
        self->unk2fa4.slot = -1;
        self->unk2fa4.serial = -1;
        self->unk2fa4.pool = -1;
        self->unk2fa4.object = 0;
    }

    BattleClass170160* target2 = self->unk2fa4.object;

    if (is_other_object(target2, 0) != 0)
    {
        target2->unk3a9 = 1;
        target2->unk360 = 0.035714287f;
        self->unk2fa4.object = 0;
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fb4.pool, self->unk2fb4.slot, self->unk2fb4.serial) == 0)
    {
        self->unk2fb4.slot = -1;
        self->unk2fb4.serial = -1;
        self->unk2fb4.pool = -1;
        self->unk2fb4.object = 0;
    }

    BattleEffect* target3 = self->unk2fb4.object;

    if (is_other_object(target3, 0) != 0)
    {
        target3->unk3a9 = 1;
        target3->unk360 = 0.035714287f;
        self->unk2fb4.object = 0;
    }

    if (self->unk2f90 >> 4 == 0 && value3 == 0xC)
    {
        void* valueba0 = (void*)self->unkba0;

        if (valueba0 != 0)
        {
            func_003A1B60(valueba0);
            self->unkba0 = 0;
        }
    }

    func_0028BDB0(self, value2, value3);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00363320);

void func_002A1390(void* object0);

void func_003633A0(BattleClass16AF50* self)
{
    switch (self->record->character_id)
    {
        case 0x5B:
            self->unk2f90 = 0;
            break;
        case 0x1F6:
            self->unk2f90 = 1;
            break;
        case 0x1F7:
            self->unk2f90 = 2;
            break;
        case 0x1F8:
            self->unk2f90 = 3;
            break;
        case 0x1F9:
            self->unk2f90 = 4;
            break;
        case 0x1FC:
            self->unk2f90 = 5;
            break;
        case 510:
            self->unk2f90 = 6;
            break;
        case 0x1FD:
            self->unk2f90 = 0x10;
            break;
        case 0x21E:
            self->unk2f90 = 0x11;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_003634B0);

struct Battle363740Object;

struct Battle363740Object
{
    u8 unk00[0x28];
    u8 unk28[44];
    u16 unk54;
};

struct Battle363740Object2
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

extern u8 D_3E1460[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

void func_003C82D0(void* object0, s32 value1, u32 value2);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

void func_0027D8A0(void* object0);

void func_00363740(BattleClass16B0A0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->unk2f94.object = (BattleClass170160*)func_0027BF90(self, D_3E1460, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2f94.slot, 30.0f);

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
                Battle363740Object* target = (Battle363740Object*)self->action_data[self->action];
                Battle363740Object2* target2 = (Battle363740Object2*)target->unk28;
                s32 value2 = target2->unk02;
                float scale = (float)(u32)value2;
                s32 value4 = target2->unk04;
                float scale2 = (float)(u32)value4;
                func_003C8390(value2fa0, 0x80, scale, scale2);
                func_003C82D0(self->unk2f94.object, 1, target->unk54);
                void* value2fa02 = self->unk2f94.object;
                func_003B3060(value2fa02, (void*)func_001F24C0(&self->unkcc0, 0x33), 0);
            }

            self->action_step++;
            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_003638F0);

extern u8 D_3E1430[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E3860[];

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

void func_0027D8A0(void* object0);

void func_00363CC0(BattleClass16B0A0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->unk2f94.object = (BattleClass170160*)func_0027BF90(self, D_3E1430, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2f94.slot, 0.0f);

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
                target->unk3aa = 1;
                target->unk33c = lib_find_named_entry((LibEntryManager*)target->model, (char*)D_3E3860);
                BattleClass170160* target2 = self->unk2f94.object;
                func_003B3060(target2, (void*)func_001F24C0(&self->unkcc0, 0x31), 0);
            }

            self->action_step++;
            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00363E00);

void func_002ABCA0(void* object0);

extern u8 D_3E1420[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

u8 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_00364120(BattleClass16B0A0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            func_002ABCA0(self);
            self->unk2f94.object = (BattleClass170160*)func_0027BF90(self, D_3E1420, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2f94.slot, 30.0f);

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
                func_003B3060(value2fa0, (void*)func_001F24C0(&self->unkcc0, 0x2F), 0);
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00364290);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_003645B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00364780);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00364B30);

class Battle364DD0Object;

struct Battle364DD0Object2
{
    s32 unk00;
    u8 unk04[0x2FC4];
    Battle364DD0Object* unk2fc8;
};

class Battle364DD0Object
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

extern u8 D_16B0A0[];
extern u8 D_15F780[];

void func_002A8300(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00364DD0(Battle364DD0Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16B0A0;
        Battle364DD0Object* target = self->unk2fc8;

        if (target != 0)
        {
            target->func_slot58();
            self->unk2fc8 = 0;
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00364E70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_003651C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_003656B0);

extern u8 D_3E1390[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E3860[];

float func_002AEF40(void* object0);

extern u8 D_3E13A0[];

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

void func_0027D8A0(void* object0);

void func_00365B40(BattleClass16B1F0* self)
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
                self->unk2ff0.object = (BattleClass170160*)func_0027BF90(self, D_3E1390, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2ff0.slot, 0.0f);

                if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2ff0.pool, self->unk2ff0.slot, self->unk2ff0.serial) == 0)
                {
                    self->unk2ff0.slot = -1;
                    self->unk2ff0.serial = -1;
                    self->unk2ff0.pool = -1;
                    self->unk2ff0.object = 0;
                }

                BattleClass170160* target = self->unk2ff0.object;

                if (is_other_object(target, 0) != 0)
                {
                    target->unk3aa = 1;
                    target->unk33c = lib_find_named_entry((LibEntryManager*)target->model, (char*)D_3E3860);
                }

                self->action_step++;
                break;
            case 1:
                BattleActionTiming* timing = &self->action_data[value561]->timings[0];

                if (!(func_002AEF40(&self->part_set) <= (float)(u32)timing->start_frame))
                {
                    resident_sound_play_at((ResidentSound*)g_sound, 0x20D, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, -0x7D0);
                    self->unk2ff0.object = 0;
                    self->action_step++;
                }

                break;
        }
    }
    else
    {
        switch (self->action_step)
        {
            case 0:
                self->unk2ff0.object = (BattleClass170160*)func_0027BF90(self, D_3E13A0, 4, &self->position, &self->rotation, 0, &self->unk2ff0.slot, 0.0f);

                if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2ff0.pool, self->unk2ff0.slot, self->unk2ff0.serial) == 0)
                {
                    self->unk2ff0.slot = -1;
                    self->unk2ff0.serial = -1;
                    self->unk2ff0.pool = -1;
                    self->unk2ff0.object = 0;
                }

                BattleClass170160* target2 = self->unk2ff0.object;

                if (is_other_object(target2, 0) != 0)
                {
                    func_003B3060(target2, (void*)func_001F24C0(&self->unkcc0, 0x1F), 0);
                }

                self->action_step++;
                break;
        }
    }

    func_0027D8A0(self);
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_00365DC0(BattleClass16B1F0* self, u8 value, u8 value2)
{
    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2ff0.pool, self->unk2ff0.slot, self->unk2ff0.serial) == 0)
    {
        self->unk2ff0.slot = -1;
        self->unk2ff0.serial = -1;
        self->unk2ff0.pool = -1;
        self->unk2ff0.object = 0;
    }

    BattleClass170160* target = self->unk2ff0.object;

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0.035714287f;
        self->unk2ff0.object = 0;
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk3000.pool, self->unk3000.slot, self->unk3000.serial) == 0)
    {
        self->unk3000.slot = -1;
        self->unk3000.serial = -1;
        self->unk3000.pool = -1;
        self->unk3000.object = 0;
    }

    BattleEffect* target2 = self->unk3000.object;

    if (is_other_object(target2, 0) != 0)
    {
        target2->unk3a9 = 1;
        target2->unk360 = 0.035714287f;
        self->unk3000.object = 0;
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk3010.pool, self->unk3010.slot, self->unk3010.serial) == 0)
    {
        self->unk3010.slot = -1;
        self->unk3010.serial = -1;
        self->unk3010.pool = -1;
        self->unk3010.object = 0;
    }

    BattleEffect* target3 = self->unk3010.object;

    if (is_other_object(target3, 0) != 0)
    {
        target3->unk3a9 = 1;
        target3->unk360 = 0.035714287f;
        self->unk3010.object = 0;
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_00365F60(BattleClass16B1F0* self)
{
    switch (self->record->character_id)
    {
        case 0x4F:
            self->unk2f90 = 0;
            break;
        case 0x1C6:
            self->unk2f90 = 1;
            break;
        case 0x1C7:
            self->unk2f90 = 2;
            break;
        case 0x1C8:
            self->unk2f90 = 3;
            break;
        case 0x1C9:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00366010);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00366230);

struct Battle366720Object;
class Battle366720Object2;
struct Battle366720Object6;

struct Battle366720Object
{
    u8 unk00[0x40];
    FieldVec4A unk40;
    u8 unk50[0x8];
    Battle366720Object6* unk58;
    u8 unk5c[0x304];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

class Battle366720Object2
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

class Battle366720Object3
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
};

struct Battle366720Object6
{
    u8 unk00[0x208];
    Battle366720Object3* unk208;
};

struct Battle366720Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleClass16B340* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

u8 func_002AEEA0(void* object0, void* object1);

extern u8 D_3E3F10[];
extern u8 D_3E1360[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

float func_00270810(void* object0, void* object1);

extern u8 D_3E3F00[];

s32 func_001F24C0(void* object0, s32 value1);

s32 memcpy_guess(s32 value0, s32 value1, s32 value2);

s32 func_003B62B0(void* object0, void* object1, s32 value2, s32 value3, s32 value4, float value5);

void func_003670C0(void* object0);

void func_0027D8A0(void* object0);

void func_00366720(BattleClass16B340* self)
{
    float scale;
    float scale2;
    FieldVec4A vector;
    Battle366720Object5 data;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        Battle366720Object* target = (Battle366720Object*)self->unk2f94.get();

        if (is_other_object(target, 0) != 0)
        {
            target->unk3a9 = 1;
            target->unk360 = 0x3D124925;
            self->unk2f94.object = 0;
        }

        Battle366720Object2* target2 = (Battle366720Object2*)self->unk2fc4;

        if (target2 != 0)
        {
            target2->func_slot28();
            self->unk2fc4 = 0;
        }

        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            func_002AEEA0((void*)((s32)self + 0x1F0), &scale);

            if (!(scale < 1.0f))
            {
                self->action_step++;
                Battle366720Object3* target6 = (Battle366720Object3*)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E3F10);

                if (target6->unk61 == 0)
                {
                    target6->func_slot60();
                }

                self->unk2f94.object = (BattleEffect*)((Battle366720Object*)func_0027BD10(self, D_3E1360, 0, 0, 0, &self->unk2f94.slot, -1.0f));

                Battle366720Object* target5 = (Battle366720Object*)self->unk2f94.get();

                if (is_other_object(target5, 0) != 0)
                {
                    target5->unk58->unk208 = target6;
                    vector = ((Battle366720Object*)self->unk2f94.object)->unk40;
                    vector.y = 0.5f;
                    vector.z = 0.5f;
                    func_00270810((Battle366720Object*)self->unk2f94.object, &vector);
                }

                resident_sound_play_at((ResidentSound*)g_sound, 0x210, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
                s32 result = (s32)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E3F00);
                void* state = &self->unkcc0;
                memcpy_guess((s32)&data, func_001F24C0(state, 0x21), 0x160);
                data.unkb8 = func_001F24C0(state, 0x1F);
                data.unk124 = self;
                data.unk128 = 1;
                data.unk12c = self->action;
                self->unk2fc4 = (Battle366720Object2*)func_003B62B0(self, &data, result, 2, 1, 50.0f);
            }

            break;
        case 1:
            func_002AEEA0((void*)((s32)self + 0x1F0), &scale2);

            if (!(scale2 < 2.0f))
            {
                self->action_step++;

                Battle366720Object* target3 = (Battle366720Object*)self->unk2f94.get();

                if (is_other_object(target3, 0) != 0)
                {
                    target3->unk3a9 = 1;
                    target3->unk360 = 0x3D124925;
                    self->unk2f94.object = 0;
                }

                Battle366720Object2* target4 = (Battle366720Object2*)self->unk2fc4;

                if (target4 != 0)
                {
                    target4->func_slot28();
                    self->unk2fc4 = 0;
                }
            }

            break;
    }

    func_003670C0(self);
    func_0027D8A0(self);
}

struct Battle366AA0Object3;
class Battle366AA0Object;
struct Battle366AA0Object6;

struct Battle366AA0Object4 : public BattleEnemyActor
{
    u8 unk2f90[0x4];
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    Battle366AA0Object3* unk2fa0;
    u8 unk2fa4[0x20];
    Battle366AA0Object* unk2fc4;
};

struct Battle366AA0Object3
{
    u8 unk00[0x40];
    FieldVec4A unk40;
    u8 unk50[0x8];
    Battle366AA0Object6* unk58;
    u8 unk5c[0x304];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

class Battle366AA0Object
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

class Battle366AA0Object2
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
};

struct Battle366AA0Object6
{
    u8 unk00[0x208];
    Battle366AA0Object2* unk208;
};

struct Battle366AA0Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    Battle366AA0Object4* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);
u8 func_002AEEA0(void* object0, void* object1);
extern u8 D_3E3F10[];
extern u8 D_3E1360[];
s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);
float func_00270810(void* object0, void* object1);
extern u8 D_3E3F00[];
s32 func_001F24C0(void* object0, s32 value1);
s32 memcpy_guess(s32 value0, s32 value1, s32 value2);
s32 func_003B62B0(void* object0, void* object1, s32 value2, s32 value3, s32 value4, float value5);
void func_003670C0(void* object0);
void func_0027D8A0(void* object0);

void func_00366AA0(Battle366AA0Object4* self)
{
    float scale;
    float scale2;
    FieldVec4A vector;
    Battle366AA0Object5 data;
    Battle366AA0Object3* target5;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        if (!(func_00243D50(D_1B6468->unk18->unkb4, self->unk2f9c, self->unk2f94, self->unk2f98) & 0xFF))
        {
            self->unk2f94 = -1;
            self->unk2f98 = -1;
            self->unk2f9c = -1;
            self->unk2fa0 = 0;
        }

        target5 = self->unk2fa0;

        if (is_other_object(target5, 0) != 0)
        {
            target5->unk3a9 = 1;
            target5->unk360 = 0x3D124925;
            self->unk2fa0 = 0;
        }

        Battle366AA0Object* target = self->unk2fc4;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2fc4 = 0;
        }

        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            func_002AEEA0((void*)((s32)self + 0x1F0), &scale);

            if (!(scale < 1.0f))
            {
                self->action_step++;
                Battle366AA0Object2* target6 = (Battle366AA0Object2*)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E3F10);

                if (target6->unk61 == 0)
                {
                    target6->func_slot60();
                }

                self->unk2fa0 = (Battle366AA0Object3*)func_0027BD10(self, D_3E1360, 0, 0, 0, &self->unk2f94, -1.0f);

                if (!(func_00243D50(D_1B6468->unk18->unkb4, self->unk2f9c, self->unk2f94, self->unk2f98) & 0xFF))
                {
                    self->unk2f94 = -1;
                    self->unk2f98 = -1;
                    self->unk2f9c = -1;
                    self->unk2fa0 = 0;
                }

                Battle366AA0Object3* target4 = self->unk2fa0;

                if (is_other_object(target4, 0) != 0)
                {
                    target4->unk58->unk208 = target6;
                    vector = self->unk2fa0->unk40;
                    vector.x = 0.5f;
                    vector.y = 0.5f;
                    func_00270810(self->unk2fa0, &vector);
                }

                resident_sound_play_at((ResidentSound*)g_sound, 0x210, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
                s32 result = (s32)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E3F00);
                target5 = (Battle366AA0Object3*)&self->unkcc0;
                memcpy_guess((s32)&data, func_001F24C0(target5, 0x20), 0x160);
                data.unkb8 = func_001F24C0(target5, 30);
                data.unk124 = self;
                data.unk128 = 1;
                data.unk12c = self->action;
                self->unk2fc4 = (Battle366AA0Object*)func_003B62B0(self, &data, result, 2, 1, 50.0f);
            }

            break;
        case 1:
            func_002AEEA0((void*)((s32)self + 0x1F0), &scale2);

            if (!(scale2 < 2.0f))
            {
                self->action_step++;

                if (!(func_00243D50(D_1B6468->unk18->unkb4, self->unk2f9c, self->unk2f94, self->unk2f98) & 0xFF))
                {
                    self->unk2f94 = -1;
                    self->unk2f98 = -1;
                    self->unk2f9c = -1;
                    self->unk2fa0 = 0;
                }

                Battle366AA0Object3* target2 = self->unk2fa0;

                if (is_other_object(target2, 0) != 0)
                {
                    target2->unk3a9 = 1;
                    target2->unk360 = 0x3D124925;
                    self->unk2fa0 = 0;
                }

                Battle366AA0Object* target3 = self->unk2fc4;

                if (target3 != 0)
                {
                    target3->func_slot28();
                    self->unk2fc4 = 0;
                }
            }

            break;
    }

    func_003670C0(self);
    func_0027D8A0(self);
}

struct Battle366E20Object4;

class Battle366E20Object2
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
};

struct Battle366E20Object4
{
    u8 unk00[0x208];
    Battle366E20Object2* unk208;
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

u8 func_002AEEA0(void* object0, void* object1);

extern u8 D_3E3F10[];
extern u8 D_3E1360[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

void func_003670C0(void* object0);

void func_0027D8A0(void* object0);

void func_00366E20(BattleClass16B340* self)
{
    float scale;
    float scale2;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        BattleEffect* target = self->unk2f94.get();

        if (is_other_object(target, 0) != 0)
        {
            target->unk3a9 = 1;
            target->unk360 = 0.035714287f;
            self->unk2f94.object = 0;
        }

        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            func_002AEEA0(&self->part_set, &scale);

            if (!(scale < 1.0f))
            {
                self->action_step++;
                Battle366E20Object2* target4 = (Battle366E20Object2*)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E3F10);

                if (target4->unk61 == 0)
                {
                    target4->func_slot60();
                }

                self->unk2f94.object = (BattleEffect*)func_0027BD10(self, D_3E1360, 0, 0, 0, &self->unk2f94.slot, -1.0f);

                BattleEffect* target3 = self->unk2f94.get();

                if (is_other_object(target3, 0) != 0)
                {
                    ((Battle366E20Object4*)target3->sound_emitter)->unk208 = target4;
                }

                resident_sound_play_at((ResidentSound*)g_sound, 0x210, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
            }

            break;
        case 1:
            func_002AEEA0(&self->part_set, &scale2);

            if (!(scale2 < 2.0f))
            {
                self->action_step++;

                BattleEffect* target2 = self->unk2f94.get();

                if (is_other_object(target2, 0) != 0)
                {
                    target2->unk3a9 = 1;
                    target2->unk360 = 0.035714287f;
                    self->unk2f94.object = 0;
                }
            }

            break;
    }

    func_003670C0(self);
    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_003670C0);

class Battle3673E0Object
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

    virtual float func_slot38(s32 value0, s32 value1);
};

extern u8 D_3E1350[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

float func_002AEF40(void* object0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

u8 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_003673E0(BattleClass16B340* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            FieldVec4A vector = self->position;
            vector.y = ((Battle3673E0Object*)*(s32*)&(D_1B6468->unk18->unk6c)->unk78)->func_slot38((s32)&vector, 0);
            self->unk2fb4.object = (BattleClass170160*)func_0027BF90(self, D_3E1350, 4, &vector, &self->rotation, (s32)self->model, &self->unk2fb4.slot, 20.0f);
            self->action_step++;
            break;
        case 1:
            if (!(func_002AEF40(&self->part_set) < 70.0f))
            {
                BattleClass170160* target = self->unk2fb4.get();

                if (is_other_object(target, 0) != 0)
                {
                    target->unk3a9 = 1;
                    target->unk360 = 0.035714287f;
                    self->unk2fb4.object = 0;
                }
            }

            break;
        default:
            if (!!func_002AEF10(&self->part_set))
            {
                self->unk2fb4.object = 0;
            }

            break;
    }

    func_0027D8A0(self);
}

void func_003670C0(void* object0);

u8 func_002AEEA0(void* object0, void* object1);

void func_002AE510(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

void func_0027D8A0(void* object0);

void func_00367570(BattleClass16B340* self)
{
    float scale;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    u8 value561 = self->action;

    if (value561 == 0)
    {
        func_003670C0(self);
    }
    else if (value561 == 6)
    {
        switch (self->action_step)
        {
            case 0:
                func_002AEEA0(&self->part_set, &scale);

                if (!(scale < 1.0f))
                {
                    self->action_step++;
                    func_002AE510(self, resident_random_below(2) + 1, 1, 1, 0);
                }

                break;
        }
    }

    func_0027D8A0(self);
}

class Battle367650Object4;

class Battle367650Object4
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

void func_00367650(BattleClass16B340* self, u8 value, u8 value2)
{
    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f94.pool, self->unk2f94.slot, self->unk2f94.serial) == 0)
    {
        self->unk2f94.slot = -1;
        self->unk2f94.serial = -1;
        self->unk2f94.pool = -1;
        self->unk2f94.object = 0;
    }

    BattleEffect* target = self->unk2f94.object;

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

    BattleModelEffect* target2 = self->unk2fa4.object;

    if (is_other_object(target2, 0) != 0)
    {
        target2->unk3a9 = 1;
        target2->unk360 = 0.035714287f;
        self->unk2fa4.object = 0;
        self->unk2fc8 = 0;
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fb4.pool, self->unk2fb4.slot, self->unk2fb4.serial) == 0)
    {
        self->unk2fb4.slot = -1;
        self->unk2fb4.serial = -1;
        self->unk2fb4.pool = -1;
        self->unk2fb4.object = 0;
    }

    BattleClass170160* target3 = self->unk2fb4.object;

    if (is_other_object(target3, 0) != 0)
    {
        target3->unk3a9 = 1;
        target3->unk360 = 0.035714287f;
        self->unk2fb4.object = 0;
    }

    Battle367650Object4* target4 = (Battle367650Object4*)self->unk2fc4;

    if (target4 != 0)
    {
        target4->func_slot28();
        self->unk2fc4 = 0;
    }

    func_0028BDB0(self, value, value2);
}

class Battle367810Object;

class Battle367810Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18(s32 value0);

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

    virtual void func_slot94(float value0, float value1, float value2, float value3);

};

extern s32 D_1B6670;

s32 func_003743A0(s32 value0);

void func_002A1390(void* object0);

void func_00367810(BattleClass16B340* self)
{
    switch (self->record->character_id)
    {
        case 0x23:
            self->unk2f90 = 0;
            break;
        case 0x10A:
            self->unk2f90 = 1;
            break;
        case 0x10B:
            self->unk2f90 = 2;
            break;
        case 0x10C:
            self->unk2f90 = 3;
            break;
        case 0x10D:
            self->unk2f90 = 4;
            break;
        case 0x254:
        case 0x270:
            self->unk2f90 = 5;
            break;
    }

    Battle367810Object* target = (Battle367810Object*)func_003743A0(D_1B6670);
    target->func_slot0C(6);
    target->func_slot18(0);
    target->func_slot94(0.0f, 0.0f, 0.0f, 0.0f);
    target->func_slot94(48.0f, 0.0f, 0.0f, 0.0f);
    target->func_slot94(55.0f, -3.0f, 0.0f, 0.0f);
    target->func_slot94(126.0f, 0.0f, 0.0f, 0.0f);
    target->func_slot94(162.0f, 4.5f, 0.0f, 0.0f);
    target->func_slot94(176.0f, 0.0f, 0.0f, 0.0f);
    self->unk2fcc = target;
    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00367A10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00367BF0);

struct Battle367D20Object
{
    s32 unk00;
};

struct Battle367D20Object2
{
    s32 unk00[4];
};

u8 func_0028FDF0(void* object0, void* object1);
u8 func_00291010(void* object0);
u8 func_00290FD0(void* object0);

s32 func_00367D20(s32 value)
{
    Battle367D20Object2 data;
    s32 state2 = 0;
    s32 state = 0;
    BattleData_18_70* target2 = D_1B6468->unk18->unk70;
    Battle367D20Object* target = (Battle367D20Object*)&data;

    do
    {
        void* value78 = target2->unk78;

        if (value78 != 0 && func_0028FDF0(value78, 0) == 0 && !func_00291010(value78) && !func_00290FD0(value78))
        {
            target->unk00 = (s32)value78;
            state2++;
            target++;
        }

        state++;
        target2 = (BattleData_18_70*)((u8*)target2 + 4);
    } while (state < 0xB);

    if (state2 == 0)
    {
        return 0;
    }

    return data.unk00[resident_random_below(state2)];
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00367E00);

struct Battle367F00Object
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    s32 unk3c;
    u8 unk40[0x4];
    s32 unk44;
    u8 unk48[0x8];
    FieldVec4A unk50;
    FieldVec4A unk60;
    u8 unk70[0x10];
    float unk80;
    float unk84;
    s32 unk88;
    s32 unk8c;
    u8 unk90[0x4];
    s32 unk94;
};

s32 func_0039FF00(void* object0);

s32 func_0039FE30(void* object0, s32 value1);

s32 func_0039FE80(void* object0, s32 value1);

float func_0039FF50(void* object0, s32 value1);

void func_00367F00(s32 value, void* object)
{
    s32 result = func_0039FF00(object);
    func_0039FE30(object, result);
    Battle367F00Object* target = (Battle367F00Object*)func_0039FE80(object, result);
    FieldVec4A vector;
    clear_vector((LibVector4*)&vector);
    FieldVec4A vector2;
    clear_vector((LibVector4*)&vector2);
    vector.y = 500.0f;
    vector.x = 500.0f;
    vector2.y = 2000.0f;
    vector2.x = 2000.0f;
    target->unk30 = -500.0f;
    target->unk34 = -120.0f;
    target->unk38 = 100.0f;
    target->unk3c = 0;
    target->unk44 = 0x70000000;
    target->unk00 = vector;
    target->unk10 = vector2;
    vector.y = 500.0f;
    vector.x = 500.0f;
    vector2.y = 1500.0f;
    vector2.x = 1500.0f;
    target->unk80 = -500.0f;
    target->unk84 = -120.0f;
    target->unk88 = 0;
    target->unk8c = 0;
    target->unk94 = 0x10000000;
    target->unk50 = vector;
    target->unk60 = vector2;
    func_0039FF50(object, result);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00368000);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00368120);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00368280);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00368500);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00368980);

extern u8 D_3E1210[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

u8 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_00368F20(BattleClass16B490* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
        self->unk2f94.object = 0;
    }

    switch (self->action_step)
    {
        case 0:
            self->unk2f94.object = (BattleClass170160*)func_0027BF90(self, D_3E1210, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2f94.slot, 20.0f);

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
                BattleActionTiming* timing = &self->action_data[self->action]->timings[1];
                s32 value2 = timing->start_frame;
                float scale = (float)(u32)value2;
                s32 value4 = timing->end_frame;
                float scale2 = (float)(u32)value4;
                func_003C8390(value2fa0, 8, scale, scale2);
                void* value2fa02 = (void*)(s32)self->unk2f94.object;
                func_003B3060(value2fa02, (void*)func_001F24C0(&self->unkcc0, 0x23), 0);
            }

            self->action_step++;
            break;
        default:
            if (func_002AEF10(&self->part_set))
            {
                self->unk2f94.object = 0;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_003690E0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E11F0[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

extern u8 D_3E3860[];

float func_002AEF40(void* object0);

extern u8 D_3E2F58[];

u8 func_002AEF10(void* object0);

extern u8 D_3E1200[];

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

void func_0027D8A0(void* object0);

void func_00369480(BattleClass16B490* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;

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
    }

    if (self->action == 0)
    {
        switch (self->action_step)
        {
            case 0:
                self->unk2f94.object = (BattleClass170160*)((BattleClass170160*)func_0027BF90(self, D_3E11F0, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2f94.slot, 20.0f));

                if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f94.pool, self->unk2f94.slot, self->unk2f94.serial) == 0)
                {
                    self->unk2f94.slot = -1;
                    self->unk2f94.serial = -1;
                    self->unk2f94.pool = -1;
                    self->unk2f94.object = 0;
                }

                BattleClass170160* target2 = self->unk2f94.object;

                if (is_other_object(target2, 0) != 0)
                {
                    target2->unk3aa = 1;
                    target2->unk33c = lib_find_named_entry((LibEntryManager*)target2->model, (char*)D_3E3860);
                }

                self->action_step++;
                break;
            case 1:
                if (!(func_002AEF40((void*)((s32)self + 0x1F0)) < 28.0f))
                {
                    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f94.pool, self->unk2f94.slot, self->unk2f94.serial) == 0)
                    {
                        self->unk2f94.slot = -1;
                        self->unk2f94.serial = -1;
                        self->unk2f94.pool = -1;
                        self->unk2f94.object = 0;
                    }

                    BattleClass170160* target4 = self->unk2f94.object;

                    if (is_other_object(target4, 0) != 0)
                    {
                        s32 result = (s32)lib_find_named_entry((LibEntryManager*)target4->model, (char*)D_3E2F58);

                        if (result != 0)
                        {
                            resident_sound_play_at((ResidentSound*)g_sound, 0x1D8, (ResidentSoundEmitter*)result, 0, 0, 0x7F, 0);
                        }
                    }

                    self->action_step++;
                }

                break;
            default:
                if (func_002AEF10((void*)((s32)self + 0x1F0)))
                {
                    self->unk2f94.object = 0;
                }

                break;
        }
    }

    if (self->action == 6)
    {
        switch (self->action_step)
        {
            case 0:
                self->unk2f94.object = (BattleClass170160*)((BattleClass170160*)func_0027BF90(self, D_3E1200, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2f94.slot, 20.0f));

                if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f94.pool, self->unk2f94.slot, self->unk2f94.serial) == 0)
                {
                    self->unk2f94.slot = -1;
                    self->unk2f94.serial = -1;
                    self->unk2f94.pool = -1;
                    self->unk2f94.object = 0;
                }

                BattleClass170160* target3 = self->unk2f94.object;

                if (is_other_object(target3, 0) != 0)
                {
                    func_003B3060(target3, (void*)func_001F24C0(&self->unkcc0, 0x22), 0);
                }

                self->action_step++;
                break;
            default:
                if (func_002AEF10((void*)((s32)self + 0x1F0)))
                {
                    self->unk2f94.object = 0;
                }

                break;
        }
    }

    func_0027D8A0(self);
}

struct Battle369800Object2;

struct Battle369800Object2
{
    u8 unk00[0xA56];
    s8 unka56;
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

float func_002628E0(void* object0, void* object1, s32 value2);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_00369800(BattleClass16B490* self, u8 value, u8 value2)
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

    s32 state = value2;

    if (state == 0xD)
    {
        if (self->unk2fe8 == 0 && self->unk2fac != 1.0f)
        {
            self->unk2fac = 1.0f;
            self->unk2fb0 = ee_abs(1.0f - self->unk2fa8) / 15.0f;
        }
    }
    else if (state == 0xC)
    {
        Battle369800Object2* target2 = (Battle369800Object2*)self->unk2fa4;

        if (target2 != 0)
        {
            target2->unka56 = 1;
            self->unk2fa4 = 0;
        }

        if (self->unk2fac != 1.0f)
        {
            self->unk2fac = 1.0f;
            self->unk2fb0 = ee_abs(1.0f - self->unk2fa8) / 10.0f;
        }

        void* value2fb8 = (void*)self->unk2fb8;

        if (value2fb8 != 0)
        {
            func_002628E0(D_1B6468->unk18->unkb8, value2fb8, 0);
            self->unk2fb8 = 0;
        }
    }

    func_0028BDB0(self, value, value2);
}

float func_00270810(void* object0, void* object1);

float func_00270480(void* object0, s32 value1);

void func_0027F800(void* object0);

void func_003699D0(BattleClass16B490* self)
{
    s32 state2;

    if (self->unk544_bits.bit5 != 0)
    {
        BattleData_68* target = D_1B6468->unk68;

        if (target->unk02 == 0 && target->unk01 < 9)
        {
            float scale = self->unk2fa8;
            float value2fac = self->unk2fac;

            if (scale != value2fac)
            {
                if (!(value2fac <= scale))
                {
                    scale += self->unk2fb0 * g_frame_ticks;
                    scale = ee_min(scale, value2fac);
                }
                else if (value2fac < scale)
                {
                    scale -= self->unk2fb0 * g_frame_ticks;
                    scale = ee_max(scale, value2fac);
                }

                self->unk2fa8 = scale;
                FieldVec4A vector = self->scale;
                vector.w = scale;
                func_00270810(self, &vector);

                if (!(scale < 1.0f))
                {
                    state2 = 0;
                }
                else
                {
                    state2 = 2;
                }

                s32 state = state2 & 0xFF;

                if (state != self->unk2fe9)
                {
                    func_00270480(self, state);
                    self->unk2fe9 = state;
                }
            }
        }

        func_0027F800(self);
    }
}

void func_002A1390(void* object0);

void func_00369B10(BattleClass16B490* self)
{
    switch (self->record->character_id)
    {
        case 0x18:
            self->unk2f90 = 0;
            break;
        case 0xD6:
            self->unk2f90 = 1;
            break;
        case 0xD7:
            self->unk2f90 = 2;
            break;
        case 0xD8:
            self->unk2f90 = 3;
            break;
        case 0xD9:
            self->unk2f90 = 4;
            break;
        case 0x25D:
            self->unk2f90 = 5;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00369BD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00369D00);

u8 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_00369F10(BattleClass16B5E0* self)
{
    switch (self->action_step)
    {
        case 0:
            self->func_slot20(0xE8, 0, 0, 0.0f);
            self->action_step++;
            break;
        default:
            if (func_002AEF10(&self->part_set))
            {
                func_002A0720(self, 0);
            }

            break;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_00369F90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036A360);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036A580);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036A880);

float func_002AEF40(void* object0);

void func_0027D8A0(void* object0);

void func_0036AA90(BattleClass16B5E0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            if (!(func_002AEF40((void*)((s32)self + 0x1F0)) < 98.0f))
            {
                self->action_step++;
                resident_sound_play_at((ResidentSound*)g_sound, 0x257, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036AB40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036AD60);

extern u8 D_3E1170[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

float func_002AEF40(void* object0);

void func_0027D8A0(void* object0);

void func_0036AF50(BattleClass16B5E0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    u8 value561 = self->action;

    if (value561 == 6)
    {
        u8 value570 = self->action_step;

        switch (value570)
        {
            case 0:
                self->unk2fb8 = (BattleClass170160*)func_0027BF90(self, D_3E1170, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2fac, 20.0f);
                self->action_step++;
                break;
            case 1:
                BattleActionTiming* timing = &self->action_data[value561]->timings[0];
                float result = func_002AEF40(&self->part_set);
                u16 value2 = timing->start_frame;
                float scale = (float)(u32)value2;

                if (!(result < scale))
                {
                    self->action_step++;
                    s32 value248 = self->unk248;
                    resident_sound_play_at((ResidentSound*)g_sound, 0x156, (ResidentSoundEmitter*)value248, 0, 0, 0x7F, 0);
                    resident_sound_play_at((ResidentSound*)g_sound, 0x1B7, (ResidentSoundEmitter*)value248, 0, 0, 0x7F, 0);
                }

                break;
        }
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036B0C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036B3F0);

struct Battle36B540Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x27C];
    s32 unk2d0;
    s32 unk2d4;
};

u8 func_003C9A00(void* object0, void* object1, s32 value2, s32 value3);

extern u8 D_3E3F20[];

s32 func_00473940(void* object0, void* object1);

extern u8 D_3E3F28[];

s32 func_0036B540(Battle36B540Object* self, void* object, s32 value, s32 value2)
{
    s32 state = func_003C9A00(self, object, value, value2) & 0xFF;

    if (state != 0)
    {
        self->unk2d0 = func_00473940(self->unk50, D_3E3F20);
        self->unk2d4 = func_00473940(self->unk50, D_3E3F28);
    }

    return state;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036B5B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036B840);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036BA60);

struct Battle36BDD0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x134];
    u8 unk220[160];
    s32 unk2c0;
};

extern u8 D_16B730[];
extern u8 D_16B750[];
extern u8 D_16B78C[];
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
void* func_0036BDD0(Battle36BDD0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16B730;
        self->unke8 = (s32)D_16B750;
        self->unk2c0 = (s32)D_16B78C;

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036BEC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036C1A0);

struct Battle36C480Object3
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0xC];
    u8 unk60[400];
    u8 unk1f0[156];
    s32 unk28c;
    u8 unk290[0x2D1];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    s32 unkbf8[2279];
    u8 unk2f94[12];
    s32 unk2fa0;
    u8 unk2fa4[0x4C];
    s32 unk2ff0;
};

struct Battle36C480Object
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle36C480Object2
{
    u8 unk00[0x4];
    u16 unk04;
};

extern u8 D_3E1110[];

s32 func_0036B5B0(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

float func_002AEF40(void* object0);

void func_0036B840(void* object0, void* object1, float value2);

void func_0027D8A0(void* object0);

void func_0036C480(Battle36C480Object3* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk570 = 100;
        self->unk2fa0 = 0;
    }

    u8 value570 = self->unk570;

    switch (value570)
    {
        case 0:
            self->unk2fa0 = func_0036B5B0(self, D_3E1110, self->unk60, 0, self->unk50, self->unk2f94, 0.0f);
            self->unk570++;
            break;
        case 1:
            if (!(func_002AEF40(self->unk1f0) < 65.0f))
            {
                resident_sound_play_at((ResidentSound*)g_sound, 0x1D0, (ResidentSoundEmitter*)self->unk28c, 0, 0, 0x7F, 0);
                self->unk570++;
            }

            break;
        case 2:
            Battle36C480Object* target = (Battle36C480Object*)(self->unkbf8[self->unk561] + 0x20);
            float result = func_002AEF40(self->unk1f0);
            u16 value2 = target->unk02;
            float scale = (float)(u32)value2;

            if (!(result < scale))
            {
                self->unk570++;
                self->unk2ff0 = 0;
            }

            break;
        case 3:
            Battle36C480Object2* target2 = (Battle36C480Object2*)(self->unkbf8[self->unk561] + 0x20);
            float result2 = func_002AEF40(self->unk1f0);
            u16 value4 = target2->unk04;
            float scale2 = (float)(u32)value4;

            if (!(result2 < scale2))
            {
                self->unk570++;
            }

            func_0036B840(self, self->unk60, 300.0f);
            break;
    }

    func_0027D8A0(self);
}

struct Battle36C690Object2Bits545
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle36C690Object2
{
    u8 unk00[0x60];
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[156];
    s32 unk28c;
    u8 unk290[0x2B5];
    union
    {
        u8 unk545;
        Battle36C690Object2Bits545 unk545_bits;
    };
    u8 unk546[0x1B];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    s32 unkbf8[2283];
    s32 unk2fa4;
    s32 unk2fa8;
    s32 unk2fac;
    s32 unk2fb0;
};

struct Battle36C690Object
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

void func_002ABCA0(void* object0);

extern u8 D_3E1100[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

float func_002AEF40(void* object0);

u8 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_0036C690(Battle36C690Object2* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
        case 0:
            func_002ABCA0(self);
            self->unk2fb0 = func_0027BF90(self, D_3E1100, 4, self->unk60, self->unk90, 0, &self->unk2fa4, 20.0f);

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fac, self->unk2fa4, self->unk2fa8) == 0)
            {
                self->unk2fa4 = -1;
                self->unk2fa8 = -1;
                self->unk2fac = -1;
                self->unk2fb0 = 0;
            }

            void* value2fb0 = (void*)self->unk2fb0;

            if (is_other_object(value2fb0, 0) != 0)
            {
                Battle36C690Object* target = (Battle36C690Object*)(self->unkbf8[self->unk561] + 40);
                func_003C8390(value2fb0, 8, (float)(u32)target->unk02, (float)(u32)target->unk04);
            }

            resident_sound_play_at((ResidentSound*)g_sound, 0x206, (ResidentSoundEmitter*)self->unk28c, 0, 0, 0x7F, 0);
            self->unk570++;
            break;
        case 1:
            if (!(func_002AEF40(self->unk1f0) < 56.0f))
            {
                resident_sound_play_at((ResidentSound*)g_sound, 0x209, (ResidentSoundEmitter*)self->unk28c, 0, 0, 0x7F, 0);
                self->unk570++;
            }

            break;
        case 2:
            if (!(func_002AEF40(self->unk1f0) < 68.0f))
            {
                resident_sound_play_at((ResidentSound*)g_sound, 0x1BD, (ResidentSoundEmitter*)self->unk28c, 0, 0, 0x7F, 0);
                self->unk570++;
            }

            break;
        default:
            if (func_002AEF10(self->unk1f0))
            {
                self->unk545_bits.bit2 = 1;
                self->unk545_bits.bit3 = 1;
                self->unk2fb0 = 0;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036C930);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036CD40);

struct Battle36D030Object2;
struct Battle36D030Object4;

struct Battle36D030ObjectBits544
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle36D030Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle36D030Object4* unk0c;
};

class Battle36D030Object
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

    virtual float func_slot84(s32 value0);

    u8 unk04[0x540];
    union
    {
        u8 unk544;
        Battle36D030ObjectBits544 unk544_bits;
    };
    u8 unk545[0x19];
    u8 unk55e;
    u8 unk55f[0x2A55];
    Battle36D030Object2* unk2fb4[3];
    Battle36D030Object3 unk2fc0[1];
    u8 unk2fd0[0x24];
    u8 unk2ff4;
    u8 unk2ff5[0x3];
    float unk2ff8;
};

struct Battle36D030Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

struct Battle36D030Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

float func_002A0720(void* object0, s32 value1);

void func_0027F800(void* object0);

void func_0036D030(Battle36D030Object* self)
{
    if (self->unk544_bits.bit5 != 0)
    {
        BattleData_68* target = D_1B6468->unk68;

        if (target->unk02 == 0)
        {
            u8 value1 = target->unk01;

            if (value1 <= 8)
            {
                if (value1 == 4)
                {
                    for (s32 i = 0; i < 3; i++)
                    {
                        if (!(func_00243D50(D_1B6468->unk18->unkb4, self->unk2fc0[i].unk08, self->unk2fc0[i].unk00, self->unk2fc0[i].unk04) & 0xFF))
                        {
                            self->unk2fc0[i].unk00 = -1;
                            self->unk2fc0[i].unk04 = -1;
                            self->unk2fc0[i].unk08 = -1;
                            self->unk2fc0[i].unk0c = 0;
                        }

                        if (is_other_object(self->unk2fc0[i].unk0c, 0) != 0)
                        {
                            FieldVec4A vector = self->unk2fb4[i]->unk60;
                            vector.y -= 0.5f * self->unk2fb4[i]->unk698;
                            self->unk2fc0[i].unk0c->unk60 = vector;
                        }
                    }

                    if (self->unk2ff4 != 0 && self->unk55e == 0)
                    {
                        self->unk2ff4 = 0;
                        self->unk2ff8 = 1200.0f;
                        func_002A0720(self, 0xC);
                        self->func_slot84(20);
                    }
                }

                float value2ff8 = self->unk2ff8;

                if (!(value2ff8 <= 0.0f))
                {
                    self->unk2ff8 = value2ff8 - g_frame_ticks;
                }
            }
        }

        func_0027F800(self);
    }
}

void func_002A1390(void* object0);

void func_0036D1E0(BattleClass16B7C0* self)
{
    switch (self->record->character_id)
    {
        case 20:
            self->unk2f90 = 0;
            break;
        case 0xC6:
            self->unk2f90 = 1;
            break;
        case 0xC7:
            self->unk2f90 = 2;
            break;
        case 200:
            self->unk2f90 = 3;
            break;
        case 0xC9:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

void func_0036D290(BattleClass16B910* self, s32 value)
{
    self->unk2ff0 = value;
    self->unk2ff7 = 1;

    if (value == (s32)self->target)
    {
        self->unk2ff6 = 1;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036D2C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036D5D0);

struct Battle36D9A0Object;

struct Battle36D9A0Object3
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
    BattleClass16B910* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

struct Battle36D9A0Object
{
    u8 unk00[0x90];
    FieldVec4A unk90;
};

void func_002AE510(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

s32 func_001F24C0(void* object0, s32 value1);

s32 func_003ACF40(void* object0, void* object1);

s32 func_003AC5F0(void* object0);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

void func_003C8150(void* object0, s32 value1);

float func_002AEF40(void* object0);

float func_002A23E0(void* object0, void* object1, float value2);

u8 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

float func_002628E0(void* object0, void* object1, s32 value2);

void func_0036D9A0(BattleClass16B910* self)
{
    Battle36D9A0Object3 data;

    if (D_1B6468->unk68->unk01 >= 6)
    {
        self->unk2f90 = 0;
    }

    switch (self->action_step)
    {
        case 0:
            func_002AE510(self, 6, 3, 3, 0);
            void* state = &self->unkcc0;
            self->action_step++;
            self->unkbb8 = (void*)func_003ACF40(self, (void*)func_001F24C0(state, 0x2C));
            data.unk20 = 0;
            data.unk1c = 0;
            data.unk14 = 0;
            data.unk18 = 0;
            data.unk04 = 0x20;
            data.unk00 = (s32)state;
            data.unk08 = 0x22;
            data.unk0c = 0x21;
            data.unk10 = (s32)&self->position;
            data.unk18 = (s32)&self->rotation;
            data.unk24 = self;
            data.unk28 = (s32)self->target;
            data.unk2c = 1;
            data.unk30 = self->action;
            data.unk34 = 8.0f;
            Battle36D9A0Object* target2 = (Battle36D9A0Object*)func_003AC5F0(&data);

            if (target2 != 0)
            {
                func_003C8390(target2, 8, 115.0f, 149.0f);
                func_003C8390(target2, 0x10, 136.0f, 163.0f);
                func_003C8390(target2, 8, 163.0f, 192.0f);
                func_003C8390(target2, 0x10, 176.0f, 207.0f);
                func_003C8390(target2, 8, 203.0f, 231.0f);
                func_003C8390(target2, 0x10, 215.0f, 244.0f);
                func_003C8390(target2, 4, 145.0f, 175.0f);
                func_003C8390(target2, 4, 185.0f, 220.0f);
                func_003C8390(target2, 4, 226.0f, 260.0f);
                func_003C8150(target2, 0x20);
                self->unk2f96 = data.unk3a;
                self->unk2f94 = data.unk38;
                self->unk2f98 = data.unk3c;
            }

            self->unk2f90 = target2;
            break;
        case 1:
            if (!(func_002AEF40((void*)((s32)self + 0x1F0)) < 93.0f))
            {
                func_002A23E0(self, self->target, 0.16666667f);
                self->action_step++;
            }

            break;
        case 2:
            if (!(func_002AEF40((void*)((s32)self + 0x1F0)) < 105.0f))
            {
                Battle36D9A0Object* target = (Battle36D9A0Object*)self->unk2f90;

                if (target != 0)
                {
                    target->unk90 = self->rotation;
                }

                self->action_step++;
                return;
            }

            break;
        default:
            if (func_002AEF10((void*)((s32)self + 0x1F0)))
            {
                self->unk2f90 = 0;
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036DCC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036DF70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036E270);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036E620);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036E800);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036EC70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036EE80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036F0E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036F3E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036F550);

struct Battle36F790Object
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

extern u8 D_16B910[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0036F790(Battle36F790Object* self)
{
    func_0027FE90(self);
    self->unk00 = (s32)D_16B910;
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

/** @brief Destroy the object. */
BattleClass161E00::~BattleClass161E00()
{
}

struct Battle36F8B0Object;

struct Battle36F8B0Object2
{
    u8 unk00[0x2E8];
    Battle36F8B0Object* unk2e8;
    u8 unk2ec[0xB4];
    u8 unk3a0;
};

struct Battle36F8B0Object
{
    u8 unk00[0x290];
    s32 unk290;
};

void func_003B24E0(void* object0);

void func_0036F8B0(Battle36F8B0Object2* self)
{
    func_003B24E0(self);

    if (self->unk3a0 != 0)
    {
        Battle36F8B0Object* target = self->unk2e8;

        if (target != 0)
        {
            target->unk290 &= 0xFFFFFF;
        }
    }
}

struct Battle36F900Object3;

class Battle36F900Object2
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

    u8 unk04[0x330];
    s32 unk334;
    u8 unk338[0x1D8];
    Battle36F900Object3* unk510;
};

struct Battle36F900Object3
{
    u8 unk00[0x90];
    u8 unk90[1233];
    u8 unk561;
};

struct Battle36F900Object
{
    u8 unk00[0x58];
    s32 unk58;
    u8 unk5c[0x14];
    float unk70;
    float unk74;
    float unk78;
    u8 unk7c[0x2B8];
    s32 unk334;
    u8 unk338[0x62];
    s8 unk39a;
};

extern u8 D_3E2150[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

void func_0036F900(Battle36F900Object2* self, s32 value, void* object)
{
    Battle36F900Object3* target2;
    s32 value334 = self->unk334;
    target2 = self->unk510;

    if (D_1B6468->unk68->unk01 < 5)
    {
        u8 value561 = target2->unk561;
        target2->unk561 = 0x12;
        Battle36F900Object* target = (Battle36F900Object*)func_0027BF90(target2, D_3E2150, 4, object, target2->unk90, 0, 0, 65535.0f);
        target2->unk561 = value561;

        if (target != 0)
        {
            target->unk334 = value334;
            target->unk39a = 2;
            target->unk70 = 1.5f;
            target->unk74 = 1.5f;
            target->unk78 = 1.5f;
            resident_sound_play_at((ResidentSound*)g_sound, 440, (ResidentSoundEmitter*)target->unk58, 0, 0, 0x7F, 0);
        }
    }

    self->func_slot88((s32)object);
}

struct Battle36FA00Object
{
    u8 unk00[0x290];
    u8 unk290[269];
    s8 unk39d;
    u8 unk39e[0x15E];
    s8 unk4fc;
    u8 unk4fd[0x17];
    s32 unk514;
};

float func_003B41F0(void* object0);

void func_0036FA00(Battle36FA00Object* self)
{
    if (self->unk514 == 0)
    {
        func_003B41F0(self->unk290);
        self->unk4fc = 1;
        self->unk39d = 0;
        self->unk514++;
    }
}

/** @brief Destroy the object. */
BattleClass162060::~BattleClass162060()
{
}

float func_003C8B30(void* object0);

void func_0036FB40(BattleClass162060* self)
{
    u8 value2a4 = self->unk2a4;
    BattleData_68* target = D_1B6468->unk68;
    bool result = has_missing_bits(target->unk02, value2a4);

    if (!result && target->unk01 <= 8)
    {
        float value510 = self->unk510;

        if (!(value510 <= 0.0f))
        {
            self->unk510 = value510 - g_frame_ticks;
        }
    }

    func_003C8B30(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_0036FBC0);

/** @brief Destroy the object. */
BattleClass1620F0::~BattleClass1620F0()
{
}

struct Battle36FC70Object;

struct Battle36FC70Object2
{
    u8 unk00[0xD0];
    u8 unkd0[21];
    u8 unke5;
    u8 unke6[0x162];
    Battle36FC70Object* unk248;
};

struct Battle36FC70Object
{
    u8 unk00[0x22C];
    s32 unk22c;
};

void func_003B6240(void* object0);

void func_0036FC70(Battle36FC70Object2* self)
{
    if (self->unke5 == 0)
    {
        Battle36FC70Object* target = self->unk248;

        if (target != 0)
        {
            target->unk22c--;
        }

        func_003B6240(self->unkd0);
    }
}

struct Battle36FCC0Object2
{
    u8 unk00[0x174];
    s32 unk174;
    u8 unk178[0x108];
    Battle36FCC0Object2* unk280;
    u8 unk284[0x2DD];
    u8 unk561;
};

extern u8 D_3E3050[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

void func_0036FCC0(Battle36FCC0Object2* self, s32 value, void* object)
{
    s32 value174 = self->unk174;
    self = self->unk280;

    if (D_1B6468->unk68->unk01 < 5)
    {
        u8 value561 = self->unk561;
        self->unk561 = 6;
        BattleClass170160* target = (BattleClass170160*)func_0027BF90(self, D_3E3050, 4, object, 0, 0, 0, 0.0f);
        self->unk561 = value561;

        if (target != 0)
        {
            target->unk334 = (void*)value174;
            target->unk39a = 2;
            resident_sound_play_at((ResidentSound*)g_sound, 440, (ResidentSoundEmitter*)target->sound_emitter, 0, 0, 80, 0);
        }
    }
}

class Battle36FD70Object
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

    u8 unk04[0x170];
    s32 unk174;
    u8 unk178[0x158];
    void* unk2d0;
    s32 unk2d4;
};

void func_003163F0(void* object0, void* object1, s32 value2, s32 value3);

void func_0036FD70(Battle36FD70Object* self, s32 value, void* object)
{
    func_003163F0(self->unk2d0, object, self->unk2d4, self->unk174);
    self->func_slot84((s32)object);
}

struct Battle36FDD0Object3;

class Battle36FDD0Object2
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

    u8 unk04[0x170];
    s32 unk174;
    u8 unk178[0x158];
    Battle36FDD0Object3* unk2d0;
};

struct Battle36FDD0Object3
{
    u8 unk00[0x561];
    u8 unk561;
};

struct Battle36FDD0Object
{
    u8 unk00[0x58];
    s32 unk58;
    u8 unk5c[0x2D8];
    s32 unk334;
    u8 unk338[0x62];
    s8 unk39a;
};

extern u8 D_3E3540[];
s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

void func_0036FDD0(Battle36FDD0Object2* self, s32 value, void* object)
{
    Battle36FDD0Object3* target2;
    s32 value174 = self->unk174;
    target2 = self->unk2d0;

    if (D_1B6468->unk68->unk01 <= 4)
    {
        s32 value561 = target2->unk561;
        target2->unk561 = 0;
        Battle36FDD0Object* target = (Battle36FDD0Object*)func_0027BF90(target2, D_3E3540, 4, object, 0, 0, 0, 65535.0f);
        target2->unk561 = value561;

        if (target != 0)
        {
            target->unk39a = 2;
            target->unk334 = value174;
            resident_sound_play_at((ResidentSound*)g_sound, 0x1B7, (ResidentSoundEmitter*)target->unk58, 0, 0, 80, 0);
        }
    }

    self->func_slot84((s32)object);
}

struct Battle36FEC0Object
{
    u8 unk00[0xD0];
    u8 unkd0[269];
    s8 unk1dd;
    u8 unk1de[0xDE];
    s8 unk2bc;
    u8 unk2bd[0x17];
    s32 unk2d4;
};

float func_003B41F0(void* object0);

void func_0036FEC0(Battle36FEC0Object* self)
{
    if (self->unk2d4 == 0)
    {
        func_003B41F0(self->unkd0);
        self->unk2bc = 1;
        self->unk1dd = 0;
        self->unk2d4++;
    }
}

/** @brief Destroy the object. */
BattleClass162280::~BattleClass162280()
{
}

/** @brief Destroy the object. */
BattleClass1623D0::~BattleClass1623D0()
{
}

/** @brief Destroy the object. */
BattleClass162520::~BattleClass162520()
{
}

/** @brief Destroy the object. */
BattleClass162670::~BattleClass162670()
{
}

/** @brief Destroy the object. */
BattleClass1627C0::~BattleClass1627C0()
{
}

/** @brief Destroy the object. */
BattleClass162910::~BattleClass162910()
{
}

/** @brief Destroy the object. */
BattleClass162A60::~BattleClass162A60()
{
}

/** @brief Destroy the object. */
BattleClass162BB0::~BattleClass162BB0()
{
}

/** @brief Destroy the object. */
BattleClass162D00::~BattleClass162D00()
{
}

/** @brief Destroy the object. */
BattleClass162E50::~BattleClass162E50()
{
}

/** @brief Destroy the object. */
BattleClass162FA0::~BattleClass162FA0()
{
}

/** @brief Destroy the object. */
BattleClass1630F0::~BattleClass1630F0()
{
}

/** @brief Destroy the object. */
BattleClass163240::~BattleClass163240()
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00360570", func_003704C0);
