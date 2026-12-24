#include "include_asm.h"
#include "overlays/3454-00/text_00350550.h"
#include "main/resident_data.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/vector.h"
#include "main/sound.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/lib/quaternion.h"
#include "vu0.h"
#include "overlays/3454-00/battle_objects.h"
#include "overlays/3454-00/battle_random.h"
#include "main/utility.h"
#include "overlays/lib/scene.h"

void func_0027F800(void* object);

void func_00350230(void* object0, s32 value1, s32 value2, s32 value3);

void func_0027D690(void* object0);

void func_00350550(void* self)
{
    func_00350230(self, 0x247, 0x7F, 0);
    func_0027D690(self);
}

void func_00350230(void* object0, s32 value1, s32 value2, s32 value3);

void func_0027D8A0(void* object0);

void func_00350590(BattleClass168DA0* self)
{
    u8 value561 = self->action;

    if (value561 != 0)
    {
        if (value561 == 6)
        {
            goto block_3;
        }
    }
    else
    {
    block_3:
        func_00350230(self, 0x247, 0x7F, 1);
    }

    func_0027D8A0(self);
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u32 value1, u8 value2);

void func_003505F0(BattleClass168DA0* self, s32 value, u8 value2)
{
    if ((value2 & 0xFF) == 0xC)
    {
        BattleClass170160* target = self->unk2f98.get();

        if (is_other_object(target, 0) != 0)
        {
            target->unk3a9 = 1;
            target->unk360 = 0.035714287f;
            self->unk2f98.object = 0;
        }
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_003506B0(BattleClass168DA0* self)
{
    switch (self->record->character_id)
    {
        case 0x1B:
            self->unk2f90 = 0;
            break;
        case 0xE2:
            self->unk2f90 = 1;
            break;
        case 0xE3:
            self->unk2f90 = 2;
            break;
        case 0xE4:
            self->unk2f90 = 3;
            break;
        case 0xE5:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00350760);

class Battle350920Object;

class Battle350920Object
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

struct Battle350920Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleClass168EF0* unk124;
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

void func_00350920(BattleClass168EF0* self)
{
    Battle350920Object5 data;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        Battle350920Object* target = (Battle350920Object*)self->unk2f90;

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
            BattleActionTiming* timing = &self->action_data[19]->timings[0];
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
                data.unk12c = 0x13;
                data.unk128 = 1;
                data.unk124 = self;
                self->unk2f90 = (Battle350920Object*)func_003B62B0(self, &data, value268, 2, 1, 160.0f);

                if ((Battle350920Object*)self->unk2f90 != 0)
                {
                    func_003B6630((Battle350920Object*)self->unk2f90, (void*)func_001F24C0(state, 0x17));
                }
            }

            break;
        case 1:
            BattleActionTiming* timing2 = &self->action_data[19]->timings[0];
            float result2 = func_002AEF40(&self->part_set);
            u16 value4 = timing2->end_frame;
            float scale2 = (float)(u32)value4;

            if (!(result2 < scale2))
            {
                self->action_step++;
                Battle350920Object* target2 = (Battle350920Object*)self->unk2f90;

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00350B20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00350C50);

class Battle350D80Object;

class Battle350D80Object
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

void func_00350D80(BattleClass168EF0* self, s32 value, u8 value2)
{
    if ((value2 & 0xFF) == 0xC)
    {
        Battle350D80Object* target = (Battle350D80Object*)self->unk2f90;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2f90 = 0;
        }
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_00350E00(BattleClass168EF0* self)
{
    switch (self->record->character_id)
    {
        case 9:
            self->unk2f94 = 0;
            break;
        case 0x86:
            self->unk2f94 = 1;
            break;
        case 0x87:
            self->unk2f94 = 2;
            break;
        case 0x88:
            self->unk2f94 = 3;
            break;
        case 0x89:
            self->unk2f94 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00350EB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00351350);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00351510);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_003516D0);

struct Battle351B60Object;
struct Battle351B60Object2;

struct Battle351B60Object5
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
    Battle351B60Object2* unkbf8[2280];
    s32 unk2f98;
    s32 unk2f9c;
    s32 unk2fa0;
    Battle351B60Object* unk2fa4;
};

struct Battle351B60Object
{
    u8 unk00[0x58];
    s32 unk58;
};

struct Battle351B60Object2
{
    u8 unk00[0x20];
    u8 unk20[8];
    u8 unk28[44];
    u16 unk54;
};

struct Battle351B60Object3
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

struct Battle351B60Object4
{
    u8 unk00[0x2];
    u16 unk02;
};

extern u8 D_3E1960[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

void func_003C82D0(void* object0, s32 value1, u32 value2);

float func_002AEF40(void* object0);

void func_0027D8A0(void* object0);

void func_00351B60(Battle351B60Object5* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk2fa4 = 0;
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
        case 0:
            self->unk2fa4 = (Battle351B60Object*)func_0027BF90(self, D_3E1960, 4, self->unk60, self->unk90, self->unk50, &self->unk2f98, 15.0f);

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa0, self->unk2f98, self->unk2f9c) == 0)
            {
                self->unk2f98 = -1;
                self->unk2f9c = -1;
                self->unk2fa0 = -1;
                self->unk2fa4 = 0;
            }

            Battle351B60Object* target = self->unk2fa4;

            if (is_other_object(target, 0) != 0)
            {
                Battle351B60Object2* target3 = self->unkbf8[self->unk561];
                Battle351B60Object3* target5 = (Battle351B60Object3*)target3->unk28;
                func_003C8390(target, 8, (float)(u32)target5->unk02, (float)(u32)target5->unk04);
                func_003C82D0(self->unk2fa4, 1, target3->unk54);
            }

            self->unk570++;
            break;
        case 1:
            Battle351B60Object4* target4 = (Battle351B60Object4*)self->unkbf8[self->unk561]->unk20;

            if (!(func_002AEF40(self->unk1f0) < (float)(u32)target4->unk02))
            {
                if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa0, self->unk2f98, self->unk2f9c) == 0)
                {
                    self->unk2f98 = -1;
                    self->unk2f9c = -1;
                    self->unk2fa0 = -1;
                    self->unk2fa4 = 0;
                }

                Battle351B60Object* target2 = self->unk2fa4;

                if (is_other_object(target2, 0) != 0)
                {
                    resident_sound_play_at((ResidentSound*)g_sound, 440, (ResidentSoundEmitter*)target2->unk58, 0, 0, 90, 0);
                    self->unk2fa4 = 0;
                }

                self->unk570++;
            }

            break;
    }

    func_0027D8A0(self);
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u32 value1, u8 value2);

void func_00351DF0(BattleClass169040* self, s32 value, u8 value2)
{
    BattleClass170160* target = self->unk2f98.get();

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0.25f;
        self->unk2f98.object = 0;
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

extern u8 D_3E3A30[];

void func_00351EB0(BattleClass169040* self)
{
    func_002A1390(self);
    self->unk2f94 = (s32)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E3A30);

    switch (self->record->character_id)
    {
        case 0x20F:
            self->unk2f90 = 0;
            break;
        case 0x227:
            self->unk2f90 = 1;
            break;
        case 0x228:
            self->unk2f90 = 2;
            break;
        case 0x229:
            self->unk2f90 = 3;
            break;
        case 0x20E:
            self->unk2f90 = 4;
            break;
    }
}

class Battle351F70Object;

class Battle351F70Object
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

struct Battle351F70Object3
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleClass169190* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x38];
};

extern u8 D_3E1880[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002AE510(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

u8 func_002AEEA0(void* object0, void* object1);

s32 func_001F24C0(void* object0, s32 value1);

s32 memcpy_guess(s32 value0, s32 value1, s32 value2);

s32 func_003B62B0(void* object0, void* object1, s32 value2, s32 value3, s32 value4, float value5);

void func_003B6630(void* object0, void* object1);

void func_0027D8A0(void* object0);

void func_00351F70(BattleClass169190* self)
{
    float scale;
    float scale2;
    Battle351F70Object3 data;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        Battle351F70Object* target = (Battle351F70Object*)self->unk2f94;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2f94 = 0;
        }

        self->unk2f98.object = 0;
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->unk2f98.object = (BattleEffect*)func_0027BD10(self, D_3E1880, &self->position, &self->rotation, (s32)self->model, &self->unk2f98.slot, 0.0f);

            void* value2fa4 = (void*)(s32)self->unk2f98.get();

            if (is_other_object(value2fa4, 0) != 0)
            {
                func_002AE510(value2fa4, 3, 3, 3, 0);
            }

            func_002AE510(self, 3, 3, 3, 0);
            self->action_step++;
            break;
        case 1:
            func_002AEEA0(&self->part_set, &scale);

            if (!(scale < 3.0f))
            {
                void* state = &self->unkcc0;
                self->action_step++;
                memcpy_guess((s32)&data, func_001F24C0(state, 0x16), 0x160);
                data.unkb8 = func_001F24C0(state, 0x13);
                data.unk124 = self;
                data.unk12c = 0x12;
                data.unk128 = 1;
                self->unk2f94 = (Battle351F70Object*)func_003B62B0(self, &data, (s32)self->unk268, 2, 1, 250.0f);

                if ((Battle351F70Object*)self->unk2f94 != 0)
                {
                    func_003B6630((Battle351F70Object*)self->unk2f94, (void*)func_001F24C0(state, 0x17));
                }
            }

            break;
        case 2:
            func_002AEEA0(&self->part_set, &scale2);

            if (!(scale2 < 4.0f))
            {
                self->action_step++;
                Battle351F70Object* target2 = (Battle351F70Object*)self->unk2f94;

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_003521F0);

void func_002A1390(void* object0);

void func_003522E0(BattleClass169190* self)
{
    switch (self->record->character_id)
    {
        case 0x43:
            self->unk2f90 = 0;
            break;
        case 0x196:
            self->unk2f90 = 1;
            break;
        case 0x197:
            self->unk2f90 = 2;
            break;
        case 0x198:
            self->unk2f90 = 3;
            break;
        case 0x199:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00352390);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_003525E0);

extern u8 D_3E1870[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E3938[];
extern u8 D_3E3AE8[];
extern u8 D_3E3A50[];
extern u8 D_3E39C0[];

float func_002AEF40(void* object0);

void func_003525E0(void* object0, void* object1, float value2, float value3);

extern u8 D_3E3E90[];

void func_00352390(void* object0);

void func_0027D8A0(void* object0);

void func_003527E0(BattleClass1692E0* self)
{
    s32 state2;
    float scale4;
    float scale3;
    void* state = (void*)state2;
    float scale2 = scale4;
    float scale = scale3;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            if (self->action == 0x13)
            {
                self->unk2f94.object = (BattleClass170160*)func_0027BF90(self, D_3E1870, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2f94.slot, 0.0f);

                BattleClass170160* target = self->unk2f94.get();

                if (is_other_object(target, 0) != 0)
                {
                    target->unk3aa = 1;
                    target->unk33c = lib_find_named_entry((LibEntryManager*)target->model, (char*)D_3E3938);
                }
            }

            self->action_step++;
            break;
        case 1:
            switch (self->action)
            {
                case 0:
                    scale2 = 85.0f;
                    scale = 35.0f;
                    state = D_3E3AE8;
                    break;
                case 6:
                    scale2 = 85.0f;
                    scale = 75.0f;
                    state = D_3E3A50;
                    break;
                case 0xF:
                    scale2 = 120.0f;
                    scale = 42.0f;
                    state = D_3E39C0;
                    break;
                case 0x13:
                    scale2 = 60.0f;
                    state = D_3E3A50;
                    scale = 47.0f;
                    break;
            }

            if (!(func_002AEF40(&self->part_set) < scale))
            {
                func_003525E0(self, state, scale2, 0.0f);

                if (self->action == 0x13)
                {
                    func_003525E0(self, D_3E3E90, scale2, 0.0f);
                    resident_sound_play_at((ResidentSound*)g_sound, 0x1BE, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 100, 0x800);
                }
                else
                {
                    func_00352390(self);
                }

                self->action_step++;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00352A60);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, s32 value1, s32 value2);

void func_00352D80(BattleClass1692E0* self, s32 value, s32 value2)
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

void func_002A1390(void* object0);

void func_00352E40(BattleClass1692E0* self)
{
    switch (self->record->character_id)
    {
        case 0x33:
            self->unk2f90 = 0;
            break;
        case 0x156:
            self->unk2f90 = 1;
            break;
        case 0x157:
            self->unk2f90 = 2;
            break;
        case 0x158:
            self->unk2f90 = 3;
            break;
        case 0x159:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00352EF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00353110);

struct Battle353320Object;

struct Battle353320Object
{
    u8 unk00[0x1A0];
    s32 unk1a0;
    u8 unk1a4[0x45];
    s8 unk1e9;
};

float func_002AEF40(void* object0);

void func_00353110(void* object0);

void func_00352EF0(void* object0);

void func_0027D3D0(void* object0);

void func_00353320(BattleClass169430* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        if ((Battle353320Object*)self->unk2fa0 != 0)
        {
            resident_sound_stop((ResidentSound*)g_sound, self->unk2fa8, 0);
            resident_sound_play_at((ResidentSound*)g_sound, 0x1ED, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0x5DC);
            Battle353320Object* target = (Battle353320Object*)self->unk2fa0;
            target->unk1e9 = 1;
            target->unk1a0 = 0x3EAAAAAB;
            self->unk2fa0 = 0;
        }

        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            if (!(func_002AEF40(&self->part_set) < 103.0f))
            {
                self->unk2f9c = 0;
                func_00353110(self);
                self->action_step++;
            }

            break;
        case 1:
            if (!(func_002AEF40(&self->part_set) < 153.0f))
            {
                self->action_step++;
            }

            func_00352EF0(self);
            break;
    }

    func_0027D3D0(self);
}

float func_002AEF40(void* object0);

void func_0027D440(void* object0);

void func_00353450(BattleClass169430* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            if (!(func_002AEF40((void*)((s32)self + 0x1F0)) < 53.0f))
            {
                resident_sound_play_at((ResidentSound*)g_sound, 0x20A, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0x5DC);
                self->action_step++;
            }

            break;
    }

    func_0027D440(self);
}

struct Battle353500Object;

struct Battle353500Object
{
    u8 unk00[0x1A0];
    s32 unk1a0;
    u8 unk1a4[0x45];
    s8 unk1e9;
};

void func_0028BDB0(void* object0, s32 value1, u32 value2);

void func_00353500(BattleClass169430* self, s32 value, s32 value2)
{
    if ((Battle353500Object*)self->unk2fa0 != 0)
    {
        resident_sound_stop((ResidentSound*)g_sound, self->unk2fa8, 0);
        resident_sound_play_at((ResidentSound*)g_sound, 0x1ED, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0x5DC);
        Battle353500Object* target = (Battle353500Object*)self->unk2fa0;
        target->unk1e9 = 1;
        target->unk1a0 = 0x3EAAAAAB;
        self->unk2fa0 = 0;
    }

    func_0028BDB0(self, value, value2);
}

struct Battle3535A0Object;

struct Battle3535A0Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x100];
    s32 unk1a0;
    u8 unk1a4[0x45];
    s8 unk1e9;
};

class Battle3535A0Object2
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

extern u8 D_3E3860[];

void func_0027F800(void* object0);

void func_003535A0(BattleClass169430* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;

    if (self->unk544_bits.bit5 != 0)
    {
        BattleData_68* target4 = D_1B6468->unk68;

        if (target4->unk02 == 0 && target4->unk01 <= 8 && (Battle3535A0Object*)self->unk2fa0 != 0)
        {
            s32 value2fa4 = self->unk2fa4;

            if (value2fa4 == 0)
            {
                resident_sound_stop((ResidentSound*)g_sound, self->unk2fa8, 0);
                resident_sound_play_at((ResidentSound*)g_sound, 0x1ED, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0x5DC);
                Battle3535A0Object* target = (Battle3535A0Object*)self->unk2fa0;
                target->unk1e9 = 1;
                target->unk1a0 = 0x3EAAAAAB;
                self->unk2fa0 = 0;
            }
            else
            {
                self->unk2fa4 = value2fa4 - 1;
                Battle3535A0Object* target2 = (Battle3535A0Object*)self->unk2fa0;
                Battle3535A0Object2* target3 = (Battle3535A0Object2*)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E3860);

                if (target3->unk61 == 0)
                {
                    target3->func_slot60();
                }

                vector.x = target3->unk9c;
                vector.y = target3->unkac;
                vector.z = target3->unkbc;
                vector.w = 1.0f;
                lib_matrix_to_quaternion((FieldVec4B*)&vector2, (LibMatrix44Value*)target3->unk90);
                target2->unk60 = vector;
                target2->unk90 = vector2;
            }
        }

        func_0027F800(self);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00353700);

class Battle353990Object2;

class Battle353990Object2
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

float func_002AEF40(void* object0);

extern u8 D_3E1828[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

void func_00353700(void* object0, s32 value1, s32 value2, float value3);

void func_0027D8A0(void* object0);

void func_00353990(BattleClass169580* self)
{
    FieldVec4A vector;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk2f94.object = 0;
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
                Battle353990Object2* target2 = (Battle353990Object2*)self->unk268;

                if (target2->unk61 == 0)
                {
                    target2->func_slot60();
                }

                vector.x = target2->unk9c;
                vector.y = target2->unkac;
                vector.z = target2->unkbc;
                vector.w = 1.0f;
                self->unk2f94.object = (BattleEffect*)func_0027BD10(self, D_3E1828, &vector, 0, 0, &self->unk2f94.slot, 1.0f);
                resident_sound_play_at((ResidentSound*)g_sound, 0x220, (ResidentSoundEmitter*)target2, 0, 0, 0x7F, 0);
                self->action_step++;
            }

            break;
        case 1:
            BattleActionTiming* timing2 = &self->action_data[self->action]->timings[0];
            float result2 = func_002AEF40(&self->part_set);
            u16 value4 = timing2->end_frame;
            float scale2 = (float)(u32)value4;

            if (!(result2 < scale2))
            {
                self->unk2f94.object = 0;
                self->action_step++;
            }
            else
            {
                func_00353700(self, 1, self->action, 100.0f);
            }

            break;
    }

    func_0027D8A0(self);
}

class Battle353B80Object;

class Battle353B80Object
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

struct Battle353B80Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleClass169580* unk124;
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

void func_00353B80(BattleClass169580* self)
{
    Battle353B80Object5 data;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        Battle353B80Object* target = (Battle353B80Object*)self->unk2f90;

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
                memcpy_guess((s32)&data, func_001F24C0(state, 0x1C), 0x160);
                data.unkb8 = func_001F24C0(state, 0x13);
                data.unk124 = self;
                data.unk128 = 1;
                data.unk12c = self->action;
                self->unk2f90 = (Battle353B80Object*)func_003B62B0(self, &data, value268, 1, 1, 300.0f);

                if ((Battle353B80Object*)self->unk2f90 != 0)
                {
                    func_003B6630((Battle353B80Object*)self->unk2f90, (void*)func_001F24C0(state, 0x1D));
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
                Battle353B80Object* target2 = (Battle353B80Object*)self->unk2f90;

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

extern u8 D_3E1850[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E3870[];

float func_002AEF40(void* object0);

void func_0027D8A0(void* object0);

void func_00353DA0(BattleClass169580* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->unk2fa4.object = (BattleClass170160*)func_0027BF90(self, D_3E1850, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2fa4.slot, 0.0f);

            BattleClass170160* target = self->unk2fa4.get();

            if (is_other_object(target, 0) != 0)
            {
                target->unk3aa = 1;
                target->unk33c = lib_find_named_entry((LibEntryManager*)target->model, (char*)D_3E3870);
            }

            self->action_step++;
            break;
        case 1:
            if (!(func_002AEF40(&self->part_set) < 32.0f))
            {
                self->action_step++;
                resident_sound_play_at((ResidentSound*)g_sound, 0x210, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
            }

            break;
        case 2:
            if (!(func_002AEF40(&self->part_set) < 80.0f))
            {
                self->action_step++;
                resident_sound_play_at((ResidentSound*)g_sound, 0x210, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
            }

            break;
    }

    func_0027D8A0(self);
}

extern u8 D_3E1840[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E3870[];

float func_002AEF40(void* object0);

void func_0027D8A0(void* object0);

void func_00353F70(BattleClass169580* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    u8 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            self->unk2fa4.object = (BattleClass170160*)func_0027BF90(self, D_3E1840, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2fa4.slot, 0.0f);

            BattleClass170160* target = self->unk2fa4.get();

            if (is_other_object(target, 0) != 0)
            {
                target->unk3aa = 1;
                target->unk33c = lib_find_named_entry((LibEntryManager*)target->model, (char*)D_3E3870);
            }

            self->action_step++;
            break;
        case 1:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[0];
            float result = func_002AEF40(&self->part_set);
            u16 value2 = timing->start_frame;
            float scale = (float)(u32)value2;

            if (!(result < scale))
            {
                self->action_step++;
                resident_sound_play_at((ResidentSound*)g_sound, 0x210, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
            }

            break;
    }

    func_0027D8A0(self);
}

class Battle354120Object;
class Battle354120Object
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

void func_00354120(BattleClass169580* self, u8 value, u8 value2)
{
    Battle354120Object* target = (Battle354120Object*)self->unk2f90;

    if (target != 0)
    {
        target->func_slot28();
        self->unk2f90 = 0;
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f94.pool, self->unk2f94.slot, self->unk2f94.serial) == 0)
    {
        self->unk2f94.slot = -1;
        self->unk2f94.serial = -1;
        self->unk2f94.pool = -1;
        self->unk2f94.object = 0;
    }

    BattleEffect* target2 = self->unk2f94.object;

    if (is_other_object(target2, 0) != 0)
    {
        target2->unk3a9 = 1;
        target2->unk360 = 0.035714287f;
        self->unk2f94.object = 0;
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa4.pool, self->unk2fa4.slot, self->unk2fa4.serial) == 0)
    {
        self->unk2fa4.slot = -1;
        self->unk2fa4.serial = -1;
        self->unk2fa4.pool = -1;
        self->unk2fa4.object = 0;
    }

    BattleClass170160* target3 = self->unk2fa4.object;

    if (is_other_object(target3, 0) != 0)
    {
        target3->unk3a9 = 1;
        target3->unk360 = 0.035714287f;
        self->unk2fa4.object = 0;
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_00354270(BattleClass169580* self)
{
    switch (self->record->character_id)
    {
        case 0x17:
            self->unk2fb4 = 0;
            break;
        case 210:
            self->unk2fb4 = 1;
            break;
        case 0xD3:
            self->unk2fb4 = 2;
            break;
        case 0xD4:
            self->unk2fb4 = 3;
            break;
        case 0xD5:
            self->unk2fb4 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00354320);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00354430);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00354590);

void func_002A06A0(void* object0, s32 value1, s32 value2, s32 value3, float value4);

void func_00354870(BattleClass1696D0* self, s32 value, s32 value2, s32 value3, float amount)
{
    u32 state = value;

    if (self->unk55e == 0xF && (state - 3 <= 1 || state == 2))
    {
        state = 0xE8;
    }

    func_002A06A0(self, state, value2, value3, amount);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_003548C0);

void func_002A1390(void* object0);

void func_00354E50(BattleClass1696D0* self)
{
    switch (self->record->character_id)
    {
        case 0x1B:
            self->unk2f90 = 0;
            break;
        case 0xE2:
            self->unk2f90 = 1;
            break;
        case 0xE3:
            self->unk2f90 = 2;
            break;
        case 0xE4:
            self->unk2f90 = 3;
            break;
        case 0xE5:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

class Battle354F00Object;

class Battle354F00Object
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

struct Battle354F00Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleClass169820* unk124;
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

void func_00354F00(BattleClass169820* self)
{
    Battle354F00Object5 data;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        Battle354F00Object* target = (Battle354F00Object*)self->unk2f94;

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
            BattleActionTiming* timing = &self->action_data[self->action]->timings[0];
            float result = func_002AEF40(&self->part_set);
            u16 value2 = timing->start_frame;
            float scale = (float)(u32)value2;

            if (!(result < scale))
            {
                self->action_step++;
                s32 value268 = (s32)self->unk268;
                void* state = &self->unkcc0;

                if (value268 != 0)
                {
                    memcpy_guess((s32)&data, func_001F24C0(state, 20), 0x160);
                    data.unkb8 = func_001F24C0(state, 0x13);
                    data.unk124 = self;
                    data.unk128 = 1;
                    data.unk12c = self->action;
                    self->unk2f94 = (Battle354F00Object*)func_003B62B0(self, &data, value268, 2, 0, 300.0f);

                    if ((Battle354F00Object*)self->unk2f94 != 0)
                    {
                        func_003B6630((Battle354F00Object*)self->unk2f94, (void*)func_001F24C0(state, 0x17));
                    }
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
                Battle354F00Object* target2 = (Battle354F00Object*)self->unk2f94;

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

void func_002ABCA0(void* object0);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_00355120(BattleClass169820* self)
{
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_003551B0);

class Battle355270Object;

class Battle355270Object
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

void func_00355270(BattleClass169820* self, u8 value, u8 value2)
{
    if ((value2 & 0xFF) == 0xC)
    {
        Battle355270Object* target = (Battle355270Object*)self->unk2f94;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2f94 = 0;
        }
    }

    func_0028BDB0(self, value, value2);
    self->unk2f98 = 0;
}

s32 func_002AEF10(void* object0);

void func_0027F800(void* object0);

void func_003552F0(BattleClass169820* self)
{
    if (self->unk2f98 != 0 && func_002AEF10(&self->part_set))
    {
        self->func_slot20(0, 1, 0, 0.0f);
    }

    func_0027F800(self);
}

void func_002A1390(void* object0);

void func_00355350(BattleClass169820* self)
{
    switch (self->record->character_id)
    {
        case 0xE:
            self->unk2f90 = 0;
            break;
        case 0x9A:
            self->unk2f90 = 1;
            break;
        case 0x9B:
            self->unk2f90 = 2;
            break;
        case 0x9C:
            self->unk2f90 = 3;
            break;
        case 0x9D:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00355400);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00355AF0);

void func_002ABCA0(void* object0);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_00355D00(BattleClass169970* self)
{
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

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u32 value1, u8 value2);

void func_00355D90(BattleClass169970* self, s32 value, u8 value2)
{
    BattleClass170160* target = self->unk2f94.get();

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0.035714287f;
        self->unk2f94.object = 0;
    }

    BattleEffect* target2 = self->unk2fa4.get();

    if (is_other_object(target2, 0) != 0)
    {
        target2->unk3a9 = 1;
        target2->unk360 = 0.035714287f;
        self->unk2fa4.object = 0;
    }

    func_0028BDB0(self, value, value2);
}

extern u8 D_3E17E0[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_00355EC0(BattleClass169AC0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk2f94.object = 0;
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->unk2f94.object = (BattleEffect*)func_0027BD10(self, D_3E17E0, &self->position, &self->rotation, (s32)self->model, &self->unk2f94.slot, 0.0f);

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
                func_003B3060(value2fa0, (void*)func_001F24C0(&self->unkcc0, 0x1B), 0);
            }

            self->action_step++;
            break;
        default:
            if (func_002AEF10((void*)((s32)self + 0x1F0)) != 0)
            {
                self->unk2f94.object = 0;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00356000);

extern u8 D_3E17D0[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_00356280(BattleClass169AC0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->unk2fa4.object = (BattleClass170160*)func_0027BF90(self, D_3E17D0, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2fa4.slot, 20.0f);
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

class Battle356340Object;
class Battle356340Object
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

void func_00356340(BattleClass169AC0* self, u8 value, u8 value2)
{
    if (value2 == 0xC)
    {
        Battle356340Object* target = (Battle356340Object*)self->unk2f90;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2f90 = 0;
        }

        if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f94.pool, self->unk2f94.slot, self->unk2f94.serial) == 0)
        {
            self->unk2f94.slot = -1;
            self->unk2f94.serial = -1;
            self->unk2f94.pool = -1;
            self->unk2f94.object = 0;
        }

        BattleEffect* target2 = self->unk2f94.object;

        if (is_other_object(target2, 0) != 0)
        {
            target2->unk3a9 = 1;
            target2->unk360 = 0.035714287f;
            self->unk2f94.object = 0;
        }
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa4.pool, self->unk2fa4.slot, self->unk2fa4.serial) == 0)
    {
        self->unk2fa4.slot = -1;
        self->unk2fa4.serial = -1;
        self->unk2fa4.pool = -1;
        self->unk2fa4.object = 0;
    }

    BattleClass170160* target3 = self->unk2fa4.object;

    if (is_other_object(target3, 0) != 0)
    {
        target3->unk3a9 = 1;
        target3->unk360 = 0.035714287f;
        self->unk2fa4.object = 0;
    }

    func_0028BDB0(self, value, value2);
}

struct Battle3564A0Object8;
class Battle3564A0Object4;

struct Battle3564A0Object7
{
    u8 unk00[0xC];
};

struct Battle3564A0Object
{
    Battle3564A0Object7 unk00[1];
};

struct Battle3564A0Object8
{
    u8 unk00[0x208];
    s32 unk208;
};

struct Battle3564A0Object3
{
    u8 unk00[0x3E4];
    Battle3564A0Object4* unk3e4;
};

class Battle3564A0Object4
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

    u8 unk04[0x56C];
    FieldVec4A unk570;
};

struct Battle3564A0Object6
{
    u8 unk00[0x10];
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3DD900[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

void func_003564A0(BattleClass169C10* self, float amount)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    Battle3564A0Object6 data;
    FieldVec4A vector3;
    FieldVec4A vector4;
    BattleEffect* target2;

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f98.pool, self->unk2f98.slot, self->unk2f98.serial) == 0)
    {
        self->unk2f98.slot = -1;
        self->unk2f98.serial = -1;
        self->unk2f98.pool = -1;
        self->unk2f98.object = 0;
    }

    if (!(is_other_object((BattleEffect*)self->unk2f98.object, 0) != 0) && D_1B6468->unk68->unk01 <= 4)
    {
        clear_vector((LibVector4*)&vector);
        clear_vector((LibVector4*)&vector2);

        if (self->unk2fd0 == 0)
        {
            vector2.y = 1.5707964f;
        }
        else
        {
            vector2.y = 4.712389f;
        }

        lib_quaternion_from_euler((FieldVec4B*)&data, (float*)&vector2);

        if (amount < 0.0f)
        {
            target2 = (BattleEffect*)func_0027BD10(self, (void*)((s32)((Battle3564A0Object*)D_3DD900) + self->unk2fd0 * 0xC), &vector, &data, (s32)self->model, &self->unk2f98.slot, amount);
            self->unk2f98.object = (BattleEffect*)target2;
        }
        else
        {
            target2 = (BattleEffect*)func_0027BD10(self, (void*)((s32)((Battle3564A0Object*)D_3DD900) + self->unk2fd0 * 0xC), &vector, &data, (s32)self->model, 0, amount);
        }

        if (target2 != 0)
        {
            ((Battle3564A0Object8*)target2->sound_emitter)->unk208 = (s32)self->unk268;

            if (self->unk2fcc != 0)
            {
                Battle3564A0Object3* target = (Battle3564A0Object3*)((LibScene*)target2->model)->func_00473040(0);

                while (target != 0)
                {
                    Battle3564A0Object4* target3 = target->unk3e4;

                    if (target3 != 0)
                    {
                        if (self->unk2fcc == 1)
                        {
                            vector3.x = 1.0f;
                            vector3.y = 0.2f;
                            vector3.z = 0.2f;
                            vector3.w = 1.0f;
                            target3->unk570 = vector3;
                            target3->func_slot8C();
                        }
                        else
                        {
                            vector4.x = 0.05f;
                            vector4.y = 0.15f;
                            vector4.z = 1.0f;
                            vector4.w = 1.0f;
                            target3->unk570 = vector4;
                            target3->func_slot8C();
                        }
                    }

                    target = (Battle3564A0Object3*)((LibScene*)target2->model)->func_00472DA0(target);
                }
            }
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00356760);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00356A40);

struct Battle356CB0Object
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle356CB0Object4
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x8];
};

struct Battle356CB0Object2
{
    u8 unk00[0x2];
    u16 unk02;
};

float func_002AEF40(void* object0);

void func_0027C5C0(void* object0, void* object1, void* object2, void* object3);

float func_002A2590(void* object0, void* object1, float value2);

void func_00356760(void* object0);

void func_0027D8A0(void* object0);

void func_00356CB0(BattleClass169C10* self)
{
    Battle356CB0Object4 data;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            Battle356CB0Object* target = (Battle356CB0Object*)((s32)self->action_data[6] + 0x20);

            if (!(func_002AEF40(&self->part_set) < (float)(u32)target->unk02 - 12.0f))
            {
                func_0027C5C0(self, self->unk268, self->target->unk28c, &data);
                data.unk04 = 0;
                func_002A2590(self, &data, 0.2f);
                self->action_step++;
            block_15:
                ;
            }

            break;
        case 1:
            Battle356CB0Object2* target2 = (Battle356CB0Object2*)((s32)self->action_data[6] + 0x20);

            if (!(func_002AEF40(&self->part_set) < (float)(u32)target2->unk02))
            {
                func_00356760(self);
                self->action_step++;
                goto block_15;
            }

            break;
    }

    func_0027D8A0(self);
}

struct Battle356E20Object;
struct Battle356E20Object5;
struct Battle356E20Object2;

struct Battle356E20Object3
{
    u8 unk00[0xE9];
    u8 unke9;
    u8 unkea[0x106];
    u8 unk1f0[120];
    void* unk268;
    u8 unk26c[0x304];
    u8 unk570;
    u8 unk571[0x617];
    Battle356E20Object5* unkb88;
    u8 unkb8c[0x6C];
    Battle356E20Object* unkbf8;
    u8 unkbfc[0x23CC];
    Battle356E20Object2* unk2fc8;
};

struct Battle356E20Object
{
    u8 unk00[0x22];
    u16 unk22;
};

struct Battle356E20Object5
{
    u8 unk00[0x28C];
    void* unk28c;
};

struct Battle356E20Object4
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x10];
};

struct Battle356E20Object2
{
    u8 unk00[0x1DD];
    s8 unk1dd;
};

u8 func_002AEEA0(void* object0, void* object1);

void func_002AE510(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

float func_002AEF40(void* object0);

void func_0027C5C0(void* object0, void* object1, void* object2, void* object3);

float func_002A2590(void* object0, void* object1, float value2);

void func_00356A40(void* object0);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_00356E20(Battle356E20Object3* value)
{
    float scale;
    s32 state;
    Battle356E20Object4 data;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        value->unk570 = 100;
    }

    s32 value570 = value->unk570;
    Battle356E20Object* target = value->unkbf8;

    switch (value570)
    {
        case 0:
            func_002AEEA0(value->unk1f0, &scale);

            if (!(scale < 1.0f))
            {
                func_002AE510(value, 2, 1, 1, 0);
                value->unk570++;
            }

            break;
        case 1:
            if (!(func_002AEF40(value->unk1f0) < (float)(u32)target->unk22 - 12.0f))
            {
                func_0027C5C0(value, value->unk268, value->unkb88->unk28c, &data);
                data.unk04 = 0;
                func_002A2590(value, &data, 0.2f);
                value->unk570++;
            }

            break;
        case 2:
            if (!(func_002AEF40(value->unk1f0) < (float)(u32)target->unk22))
            {
                func_00356A40(value);
                value->unk570++;
            }

            break;
        default:
            if (func_002AEF10(value->unk1f0) == 0)
            {
                if (func_002AEEA0(value->unk1f0, &state) && value->unke9 == 0)
                {
                    value->unk570--;
                }
            }
            else
            {
                Battle356E20Object2* target2 = value->unk2fc8;

                if (target2 != 0)
                {
                    target2->unk1dd = 1;
                    value->unk2fc8 = 0;
                }
            }

            break;
    }

    func_0027D8A0(value);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00357040);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00357200);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00357270);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00357630);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00357AA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00357B10);

struct Battle357B70Object5
{
    u8 unk00[0x10];
};

struct Battle357B70Object
{
    Battle357B70Object5 unk00[1];
};

extern u8 D_3DD930[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

float func_002AEF40(void* object0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0027D8A0(void* object0);

void func_00357B70(BattleClass169C10* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk2fb8.object = 0;
        self->action_step = 100;
    }

    u8 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            self->action_step = value570 + 1;
            self->unk2fb8.object = (BattleClass170160*)func_0027BF90(self, (void*)((s32)((Battle357B70Object*)D_3DD930) + self->unk2fd0 * 0x10), 4, &self->position, &self->rotation, (s32)self->model, &self->unk2fb8.slot, 15.0f);
            break;
        case 1:
            BattleActionTiming* timing = &self->action_data[15]->timings[0];
            float result = func_002AEF40(&self->part_set);
            u16 value2 = timing->start_frame;
            float scale = (float)(u32)value2;

            if (!(result < scale))
            {
                BattleClass170160* target = self->unk2fb8.get();

                if (is_other_object(target, 0) != 0)
                {
                    resident_sound_play_at((ResidentSound*)g_sound, 0x209, (ResidentSoundEmitter*)target->sound_emitter, 0, 0, 0x7F, 0);
                    self->unk2fb8.object = 0;
                }

                self->action_step++;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00357D10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00357D80);

void func_002A1390(void* object0);

extern u8 D_3E3A30[];

void func_00358040(BattleClass169C10* self)
{
    func_002A1390(self);
    self->unk2f90 = (s32)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E3A30);

    switch (self->record->character_id)
    {
        case 0x1FA:
        case 0x235:
            self->unk2fd0 = 0;
            break;
        case 0x1FF:
        case 0x237:
            self->unk2fd0 = 1;
            break;
        default:
            self->unk2fd0 = 2;
            break;
    }

    self->unk2fcc = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_003580E0);

class Battle358250Object;

class Battle358250Object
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

    virtual s32 func_slot64();

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle358250Object3
{
    u8 unk00[0x10];
};

float func_004CF5E0(void* object0);

void func_004CEE30(void* object0, void* object1, float value2);

extern u8 D_3E1770[];

s32 func_0027B1F0(void* object0, s32 value1, void* object2, void* object3, void* object4, s32 value5, void* object6);

void func_00358250(BattleClass169D60* self)
{
    FieldVec4A vector;
    Battle358250Object3 data;
    FieldVec4A vector2;
    FieldVec4A vector3;

    if (D_1B6468->unk68->unk01 <= 4)
    {
        Battle358250Object* target = (Battle358250Object*)self->unk268;

        if (target->unk61 == 0)
        {
            target->func_slot60();
        }

        vector.x = target->unk9c;
        vector.y = target->unkac;
        vector.z = target->unkbc;
        vector.w = 1.0f;
        clear_vector((LibVector4*)&vector2);
        vector2.y = -1.0f;
        vu0_dot_matrix_rows((void*)target->func_slot64(), &vector2, &vector3);
        func_004CF5E0(&vector3);
        clear_vector((LibVector4*)&vector2);
        func_004CEE30(&vector2, &vector3, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&data, (float*)&vector2);

        if (func_0027B1F0(self, 0x1B, D_3E1770, &vector, &data, 0x11, 0) != 0)
        {
            resident_sound_play_at((ResidentSound*)g_sound, 0x1A7, (ResidentSoundEmitter*)target, 0, 0, 0x7F, 0x3E8);
        }
    }
}

float func_002AEF40(void* object0);

void func_00358250(void* object0);

void func_0027D8A0(void* object0);

void func_003583D0(BattleClass169D60* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            if (!(func_002AEF40((void*)((s32)self + 0x1F0)) < 145.0f))
            {
                self->action_timer = 0.0f;
                self->action_step++;
            block_15:
                ;
            }

            break;
        case 1:
            float scale = self->action_timer - g_frame_ticks;

            if (scale <= 0.0f)
            {
                func_00358250(self);
                scale = 10.0f;
            }
            else if (scale <= 6.0f)
            {
                if ((battle_random() & 0xFF) <= 0x1F)
                {
                    func_00358250(self);
                    scale = 10.0f;
                }
            }

            self->action_timer = scale;

            if (!(func_002AEF40((void*)((s32)self + 0x1F0)) < 230.0f))
            {
                self->action_step++;
                goto block_15;
            }

            break;
    }

    func_0027D8A0(self);
}

float func_002AEF40(void* object0);

extern u8 D_3E1760[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

void func_0027D8A0(void* object0);

void func_00358560(BattleClass169D60* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    u8 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            if (!(func_002AEF40(&self->part_set) < 68.0f))
            {
                self->action_step++;
                self->unk2fa0.object = (BattleClass170160*)((BattleClass170160*)func_0027BF90(self, D_3E1760, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2fa0.slot, 12.0f));

                if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa0.pool, self->unk2fa0.slot, self->unk2fa0.serial) == 0)
                {
                    self->unk2fa0.slot = -1;
                    self->unk2fa0.serial = -1;
                    self->unk2fa0.pool = -1;
                    self->unk2fa0.object = 0;
                }

                BattleClass170160* target = self->unk2fa0.object;

                if (is_other_object(target, 0) != 0)
                {
                    BattleActionTiming* timing = &self->action_data[self->action]->timings[1];
                    s32 value2 = timing->start_frame;
                    float scale = (float)(u32)value2;
                    s32 value4 = timing->end_frame;
                    float scale2 = (float)(u32)value4;
                    func_003C8390(target, 8, scale, scale2);
                    BattleClass170160* target2 = self->unk2fa0.object;
                    func_003B3060(target2, (void*)func_001F24C0(&self->unkcc0, 0x1F), 0);
                }
            }

            break;
        case 1:
            if (!(func_002AEF40(&self->part_set) < 129.0f))
            {
                if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa0.pool, self->unk2fa0.slot, self->unk2fa0.serial) == 0)
                {
                    self->unk2fa0.slot = -1;
                    self->unk2fa0.serial = -1;
                    self->unk2fa0.pool = -1;
                    self->unk2fa0.object = 0;
                }

                BattleClass170160* target3 = self->unk2fa0.object;

                if (is_other_object(target3, 0) != 0)
                {
                    target3->unk350 = 250.0f;
                    self->unk2fa0.object = 0;
                }

                self->action_step++;
            }

            break;
    }

    func_0027D8A0(self);
}

float func_002AEF40(void* object0);

extern u8 D_3E1750[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

void func_003C8270(void* object0, s32 value1, u32 value2);

void func_003C8240(void* object0, s32 value1, u32 value2);

void func_003C8300(void* object0, s32 value1, float value2, float value3);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

void func_0027D8A0(void* object0);

void func_003587C0(BattleClass169D60* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    u8 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            if (!(func_002AEF40(&self->part_set) < 59.0f))
            {
                self->action_step++;
                self->unk2fa0.object = (BattleClass170160*)((void*)func_0027BF90(self, D_3E1750, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2fa0.slot, 12.0f));

                if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa0.pool, self->unk2fa0.slot, self->unk2fa0.serial) == 0)
                {
                    self->unk2fa0.slot = -1;
                    self->unk2fa0.serial = -1;
                    self->unk2fa0.pool = -1;
                    self->unk2fa0.object = 0;
                }

                void* value2fac = self->unk2fa0.object;

                if (is_other_object(value2fac, 0) != 0)
                {
                    BattleActionTiming* timing = &self->action_data[self->action]->timings[1];
                    s32 value2 = timing->start_frame;
                    float scale = (float)(u32)value2;
                    s32 value4 = timing->end_frame;
                    float scale2 = (float)(u32)value4;
                    s32 result = func_003C8390(value2fac, 8, scale, scale2);
                    func_003C8270(self->unk2fa0.object, result, 0x20);
                    func_003C8240(self->unk2fa0.object, result, 0xFF);
                    func_003C8300(self->unk2fa0.object, result, 15.0f, 25.0f);
                    void* value2fac2 = self->unk2fa0.object;
                    func_003B3060(value2fac2, (void*)func_001F24C0(&self->unkcc0, 30), 0);
                }
            }

            break;
        case 1:
            if (!(func_002AEF40(&self->part_set) < 129.0f))
            {
                self->unk2fa0.object = 0;
                self->action_step++;
            }

            break;
    }

    func_0027D8A0(self);
}

extern u8 D_3E1730[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

float func_002AEF40(void* object0);

void func_003580E0(void* object0, s32 value1);

extern u8 D_3E1740[];

void func_0027D920(void* object0);

void func_00358A00(BattleClass169D60* self)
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
                self->unk2f9c = (BattleEffect*)func_0027BD10(self, D_3E1730, 0, 0, (s32)self->model, &self->unk2f90, 0.0f);
                self->action_step++;
                break;
            case 1:
                if (!(func_002AEF40(&self->part_set) < 36.0f))
                {
                    self->action_step++;
                    func_003580E0(self, 2);
                }

                break;
        }
    }
    else if (value561 == 6)
    {
        switch (self->action_step)
        {
            case 0:
                self->unk2f9c = (BattleEffect*)func_0027BD10(self, D_3E1740, 0, 0, (s32)self->model, &self->unk2f90, 0.0f);
                self->action_step++;
                break;
            case 1:
                if (!(func_002AEF40(&self->part_set) < 110.0f))
                {
                    self->action_step++;
                    func_003580E0(self, 2);
                    func_003580E0(self, 1);
                }

                break;
        }
    }

    func_0027D920(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00358BA0);

extern u8 D_3E3ED0[];

s32 func_00473940(void* object0, void* object1);

extern u8 D_3E3ED8[];

void func_00358CC0(BattleClass169EB0* self)
{
    void* value50 = (void*)self->model;
    self->unk600 = (void*)func_00473940(value50, D_3E3ED0);
    self->unk604 = (s32)lib_find_named_entry((LibEntryManager*)value50, (char*)D_3E3ED8);
}

struct Battle358D20Object;

struct Battle358D20Object
{
    u8 unk00[0x7D0];
    float unk7d0;
};

void func_003C83D0(void* object0);

void func_00358D20(BattleClass169EB0* self)
{
    FieldVec4A vector;
    u8 value2a4 = self->unk2a4;
    BattleData_68* target2 = D_1B6468->unk68;

    if (has_missing_bits(target2->unk02, value2a4) || target2->unk01 >= 9)
    {
        return;
    }

    func_003C83D0(self);
    Battle358D20Object* target = (Battle358D20Object*)self->unk600;

    if (target != 0)
    {
        float scale3 = self->unk608 + g_frame_ticks;
        float scale2 = 0.025f * scale3;

        if (!(scale2 <= 1.0f))
        {
            scale2 -= 1.0f;
            scale3 = 40.0f * scale2;
        }

        self->unk608 = scale3;
        target->unk7d0 = scale2;
    }

    s32 value604 = self->unk604;

    if (value604 != 0)
    {
        void* state = (void*)(value604 + 0x30);
        ((LibVector4*)&vector)->func_004CDA40((LibVector4*)state);
        float scale = vector.y + 0.2617994f * g_frame_ticks;
        vector.y = scale;

        if (!(scale < 6.2831855f))
        {
            vector.y = scale - 6.2831855f;
        }

        lib_quaternion_from_euler((FieldVec4B*)state, (float*)&vector);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00358E50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00359170);

struct Battle359370Object;

class Battle359370Object2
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

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot10C();

    virtual void func_slot110();

    virtual void func_slot114();

    virtual void func_slot118();

    virtual void func_slot11C();

    virtual void func_slot120();

    virtual void func_slot124();

    virtual void func_slot128();

    virtual void func_slot12C(s32 value0);

    u8 unk04[0x4C];
    s32 unk50;
    u8 unk54[0xC];
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[40];
    s32 unk218;
    u8 unk21c[0x354];
    u8 unk570;
    u8 unk571[0x2A2F];
    s32 unk2fa0;
    s32 unk2fa4;
    s32 unk2fa8;
    Battle359370Object* unk2fac;
    u8 unk2fb0[0xC];
    u8 unk2fbc;
};

struct Battle359370Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x4];
    s32 unk58;
    u8 unk5c[0x2E0];
    s32 unk33c;
    u8 unk340[0x6A];
    s8 unk3aa;
    u8 unk3ab[0x24B];
    u8 unk5f6;
};

extern u8 D_3E1720[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E3860[];

float func_002AEF40(void* object0);

s32 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_0027D8A0(void* object0);

void func_00359370(Battle359370Object2* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk2fac = 0;
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
        case 0:
            self->unk2fac = (Battle359370Object*)func_0027BF90(self, D_3E1720, 4, self->unk60, self->unk90, self->unk50, &self->unk2fa0, 20.0f);

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa8, self->unk2fa0, self->unk2fa4) == 0)
            {
                self->unk2fa0 = -1;
                self->unk2fa4 = -1;
                self->unk2fa8 = -1;
                self->unk2fac = 0;
            }

            Battle359370Object* target = self->unk2fac;

            if (is_other_object(target, 0) != 0)
            {
                target->unk3aa = 1;
                target->unk33c = (s32)lib_find_named_entry((LibEntryManager*)target->unk50, (char*)D_3E3860);
            }

            self->unk570++;
            break;
        case 1:
            if (!(func_002AEF40(self->unk1f0) < 68.0f))
            {
                self->unk570++;
                resident_sound_play_at((ResidentSound*)g_sound, 0x1E2, (ResidentSoundEmitter*)self->unk2fac->unk58, 0, 0, 0x7F, 0x9C4);
                resident_sound_play_at((ResidentSound*)g_sound, 0x257, (ResidentSoundEmitter*)self->unk218, 0, 0, 90, 0xBB8);
            }

            break;
        default:
            if (func_002AEF10(self->unk1f0) != 0)
            {
                bool state = 0;

                if (self->unk2fbc != 0)
                {
                    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa8, self->unk2fa0, self->unk2fa4) == 0)
                    {
                        self->unk2fa0 = -1;
                        self->unk2fa4 = -1;
                        self->unk2fa8 = -1;
                        self->unk2fac = 0;
                    }

                    Battle359370Object* target2 = self->unk2fac;

                    if (is_other_object(target2, 0) != 0 && target2->unk5f6 != 0)
                    {
                        state = 1;
                    }
                }

                self->unk2fac = 0;

                if (state)
                {
                    self->unk570 = 0;
                    self->func_slot84(20);
                    self->func_slot12C(0);
                    self->unk2fbc = 0;
                }
                else
                {
                    func_002A0720(self, 0);
                }
            }

            break;
    }

    func_0027D8A0(self);
}

struct Battle3595F0Object;

class Battle3595F0Object2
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

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot10C();

    virtual void func_slot110();

    virtual void func_slot114();

    virtual void func_slot118();

    virtual void func_slot11C();

    virtual void func_slot120();

    virtual void func_slot124();

    virtual void func_slot128();

    virtual void func_slot12C(s32 value0);

    u8 unk04[0x4C];
    s32 unk50;
    u8 unk54[0xC];
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[44];
    s32 unk21c;
    u8 unk220[0x350];
    u8 unk570;
    u8 unk571[0x2A2F];
    s32 unk2fa0;
    s32 unk2fa4;
    s32 unk2fa8;
    Battle3595F0Object* unk2fac;
    u8 unk2fb0[0xC];
    u8 unk2fbc;
};

struct Battle3595F0Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x4];
    s32 unk58;
    u8 unk5c[0x2E0];
    s32 unk33c;
    u8 unk340[0x6A];
    s8 unk3aa;
    u8 unk3ab[0x24B];
    u8 unk5f6;
};

extern u8 D_3E1700[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E3860[];

float func_002AEF40(void* object0);

s32 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_0027D8A0(void* object0);

void func_003595F0(Battle3595F0Object2* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk2fac = 0;
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
        case 0:
            self->unk2fac = (Battle3595F0Object*)func_0027BF90(self, D_3E1700, 4, self->unk60, self->unk90, self->unk50, &self->unk2fa0, 20.0f);

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa8, self->unk2fa0, self->unk2fa4) == 0)
            {
                self->unk2fa0 = -1;
                self->unk2fa4 = -1;
                self->unk2fa8 = -1;
                self->unk2fac = 0;
            }

            Battle3595F0Object* target = self->unk2fac;

            if (is_other_object(target, 0) != 0)
            {
                target->unk3aa = 1;
                target->unk33c = (s32)lib_find_named_entry((LibEntryManager*)target->unk50, (char*)D_3E3860);
            }

            self->unk570++;
            break;
        case 1:
            if (!(func_002AEF40(self->unk1f0) < 68.0f))
            {
                self->unk570++;
                resident_sound_play_at((ResidentSound*)g_sound, 0x1E2, (ResidentSoundEmitter*)self->unk2fac->unk58, 0, 0, 0x7F, 0x9C4);
                resident_sound_play_at((ResidentSound*)g_sound, 0x257, (ResidentSoundEmitter*)self->unk21c, 0, 0, 90, 0xBB8);
            }

            break;
        default:
            if (func_002AEF10(self->unk1f0) != 0)
            {
                bool state = 0;

                if (self->unk2fbc != 0)
                {
                    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa8, self->unk2fa0, self->unk2fa4) == 0)
                    {
                        self->unk2fa0 = -1;
                        self->unk2fa4 = -1;
                        self->unk2fa8 = -1;
                        self->unk2fac = 0;
                    }

                    Battle3595F0Object* target2 = self->unk2fac;

                    if (is_other_object(target2, 0) != 0 && target2->unk5f6 != 0)
                    {
                        state = 1;
                    }
                }

                self->unk2fac = 0;

                if (state)
                {
                    self->unk570 = 0;
                    self->func_slot84(0x16);
                    self->func_slot12C(0);
                    self->unk2fbc = 0;
                }
                else
                {
                    func_002A0720(self, 0);
                }
            }

            break;
    }

    func_0027D8A0(self);
}

class Battle359870Object;

class Battle359870Object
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

struct Battle359870Object3
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleClass169F20* unk124;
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

void func_00359870(BattleClass169F20* self)
{
    Battle359870Object3 data;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        Battle359870Object* target = (Battle359870Object*)self->unk2fb0;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2fb0 = 0;
        }

        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            if (!(func_002AEF40(&self->part_set) < 50.0f))
            {
                void* state = &self->unkcc0;
                self->action_step++;
                s32 value268 = (s32)self->unk268;
                memcpy_guess((s32)&data, func_001F24C0(state, 0x26), 0x160);
                data.unkb8 = func_001F24C0(state, 0x1C);
                data.unk12c = 0x13;
                data.unk128 = 1;
                data.unk124 = self;
                self->unk2fb0 = (Battle359870Object*)func_003B62B0(self, &data, value268, 1, 1, 350.0f);

                if ((Battle359870Object*)self->unk2fb0 != 0)
                {
                    func_003B6630((Battle359870Object*)self->unk2fb0, (void*)func_001F24C0(state, 0x29));
                }
            }

            break;
        case 1:
            if (!(func_002AEF40(&self->part_set) < 127.0f))
            {
                self->action_step++;
                Battle359870Object* target2 = (Battle359870Object*)self->unk2fb0;

                if (target2 != 0)
                {
                    target2->func_slot28();
                    self->unk2fb0 = 0;
                }
            }

            break;
    }

    func_0027D8A0(self);
}

struct Battle359A20Object;
struct Battle359A20Object2;

struct Battle359A20Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[160];
    u8 unk290[176];
    Battle359A20Object2* unk340;
};

struct Battle359A20Object2
{
    u8 unk00[0x1FB];
    s8 unk1fb;
};

struct Battle359A20Object3
{
    u8 unk00[0xB0];
    s32 unkb0;
};

s32 func_002AED60(void* object0, u8 value1);

float func_002AED00(void* object0);

extern u8 D_3E16F0[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

float func_002AEF40(void* object0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

s32 func_002AED30(void* object0);

float func_002AEF70(void* object0, float value1);

void func_003C8350(void* object0, s32 value1);

float func_002628E0(void* object0, void* object1, s32 value2);

void func_0027D8A0(void* object0);

void func_00359A20(BattleClass169F20* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
        func_002AED60(&self->part_set, 0);
        func_002AED00(&self->part_set);
        self->unk2fa0.object = 0;
    }

    switch (self->action_step)
    {
        case 0:
            self->unk2fa0.object = (BattleClass170160*)func_0027BF90(self, D_3E16F0, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2fa0.slot, 6.0f);
            self->action_step++;
            break;
        case 1:
            if (!(func_002AEF40(&self->part_set) < 57.0f))
            {
                self->action_step++;
                func_002AED60(&self->part_set, 1);

                if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa0.pool, self->unk2fa0.slot, self->unk2fa0.serial) == 0)
                {
                    self->unk2fa0.slot = -1;
                    self->unk2fa0.serial = -1;
                    self->unk2fa0.pool = -1;
                    self->unk2fa0.object = 0;
                }

                Battle359A20Object* target = (Battle359A20Object*)self->unk2fa0.object;

                if (is_other_object(target, 0) != 0)
                {
                    func_003B3060(target, (void*)func_001F24C0(&self->unkcc0, 0x2A), 0);
                }
            }

            break;
        case 2:
            if (func_002AED30(&self->part_set) != 0)
            {
                if ((battle_random() & 0xFF) <= 0x80)
                {
                    func_002AEF70(&self->part_set, 57.0f);

                    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa0.pool, self->unk2fa0.slot, self->unk2fa0.serial) == 0)
                    {
                        self->unk2fa0.slot = -1;
                        self->unk2fa0.serial = -1;
                        self->unk2fa0.pool = -1;
                        self->unk2fa0.object = 0;
                    }

                    Battle359A20Object* target3 = (Battle359A20Object*)self->unk2fa0.object;

                    if (is_other_object(target3, 0) != 0)
                    {
                        func_002AEF70(target3->unk1f0, 57.0f);
                        func_003C8350((Battle359A20Object*)self->unk2fa0.object, 1);
                    }
                }
                else
                {
                    func_002AED60(&self->part_set, 0);

                    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa0.pool, self->unk2fa0.slot, self->unk2fa0.serial) == 0)
                    {
                        self->unk2fa0.slot = -1;
                        self->unk2fa0.serial = -1;
                        self->unk2fa0.pool = -1;
                        self->unk2fa0.object = 0;
                    }

                    Battle359A20Object* target4 = (Battle359A20Object*)self->unk2fa0.object;

                    if (is_other_object(target4, 0) != 0)
                    {
                        Battle359A20Object2* target5 = target4->unk340;

                        if (target5 != 0)
                        {
                            target5->unk1fb = 1;
                        }

                        Battle359A20Object3* target2 = (Battle359A20Object3*)((Battle359A20Object*)(Battle359A20Object*)self->unk2fa0.object)->unk290;
                        void* valueb0 = (void*)target2->unkb0;

                        if (valueb0 != 0)
                        {
                            func_002628E0(D_1B6468->unk18->unkb8, valueb0, 20);
                            target2->unkb0 = 0;
                        }

                        self->unk2fa0.object = 0;
                    }

                    self->action_step++;
                }

                func_002AED00(&self->part_set);
            }

            break;
    }

    func_0027D8A0(self);
}

extern u8 D_3E16E0[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

u8 func_002AEEA0(void* object0, void* object1);

float func_002AEE70(void* object0, u8 value1);

s32 func_002AEF10(void* object0);

extern float D_1B6160[2];

void func_0027D8A0(void* object0);

void func_00359D60(BattleClass169F20* self)
{
    s32 state;
    s32 state2;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->unk2f9c = (BattleEffect*)func_0027BD10(self, D_3E16E0, &self->position, &self->rotation, (s32)self->model, &self->unk2f90, 0.0f);
            self->action_step++;
            break;
        case 1:
            if (func_002AEEA0(&self->part_set, &state))
            {
                self->action_step++;
                func_002AEE70(&self->part_set, 1);
            }

            break;
        case 2:
            if (func_002AEEA0(&self->part_set, &state2))
            {
                self->action_step++;
                func_002AEE70(&self->part_set, 0);
            }

            break;
        default:
            if (func_002AEF10(&self->part_set) != 0)
            {
                self->unk2f9c = 0;
            }

            break;
    }

    self->action_timer += g_frame_ticks;
    u8 value571 = self->unk571;

    if (value571 <= 1 && !(self->action_timer < D_1B6160[value571]))
    {
        self->unk571 = value571 + 1;
        resident_sound_play_at((ResidentSound*)g_sound, 0x209, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, -0x1770);
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_00359EF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035A0E0);

struct Battle35A270Object;
struct Battle35A270Object2;
class Battle35A270Object3;

struct Battle35A270Object4 : public BattleEnemyActor
{
    s32 unk2f90;
    s32 unk2f94;
    s32 unk2f98;
    Battle35A270Object* unk2f9c;
    s32 unk2fa0;
    s32 unk2fa4;
    s32 unk2fa8;
    Battle35A270Object2* unk2fac;
    Battle35A270Object3* unk2fb0;
    s32 unk2fb4[2];
    s8 unk2fbc;
};

struct Battle35A270Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle35A270Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

class Battle35A270Object3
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

void func_0035A270(Battle35A270Object4* self, u8 value, u8 value2)
{
    if (value == 0xC)
    {
        self->unk2fbc = 1;
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f98, self->unk2f90, self->unk2f94) == 0)
    {
        self->unk2f90 = -1;
        self->unk2f94 = -1;
        self->unk2f98 = -1;
        self->unk2f9c = 0;
    }

    Battle35A270Object* target = self->unk2f9c;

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

    Battle35A270Object2* target2 = self->unk2fac;

    if (is_other_object(target2, 0) != 0)
    {
        target2->unk3a9 = 1;
        target2->unk360 = 0x3D124925;
        self->unk2fac = 0;
    }

    if (value2 == 0xC)
    {
        Battle35A270Object3* target3 = self->unk2fb0;

        if (target3 != 0)
        {
            target3->func_slot28();
            self->unk2fb0 = 0;
        }

        for (s32 i = 0; i < 2; i++)
        {
            s32 value2fb4 = self->unk2fb4[i];

            if (value2fb4 >= 0)
            {
                resident_sound_stop((ResidentSound*)g_sound, value2fb4, 10);
                self->unk2fb4[i] = -1;
            }
        }
    }

    func_0028BDB0(self, value, value2);
}

struct Battle35A430Object
{
    u8 unk00[0x601];
    u8 unk601;
    u8 unk602[0x2];
    s32 unk604;
};

u8 func_00291010(void* object0);

u8 func_00290FD0(void* object0);

s32 func_00290C30(void* object0);

u8 func_00290B90(void* object0);

void func_003C7E70(void* object0, void* object1, void* object2, void* object3);

void func_0035A430(Battle35A430Object* self, void* object, void* object2, void* object3)
{
    if (self->unk601 == 0 && !func_00291010(object3) && !func_00290FD0(object3) && func_00290C30(object3) == 0 && !func_00290B90(object3))
    {
        self->unk604 = (s32)object3;
    }

    func_003C7E70(self, object, object2, object3);
}

struct Battle35A4E0Object
{
    u8 unk00[0x58];
    s32 unk58;
    u8 unk5c[0x194];
    u8 unk1f0[426];
    s8 unk39a;
    u8 unk39b[0x265];
    u8 unk600;
    u8 unk601;
    u8 unk602[0x2];
    s32 unk604;
    s32 unk608;
};

void func_0035A4E0(u32 value0, s32 value1);
float func_002AEF40(void* object0);
float func_002AEF70(void* object0, float value1);

void func_0035A4E0(Battle35A4E0Object* value, s32 value2)
{
    switch (value2 & 0xFF)
    {
        case 1:
            value->unk39a = 0;

            if (value->unk604 == 0)
            {
                func_0035A4E0((u32)value, 2);
                return;
            }

            if (value->unk601 != 1)
            {
                resident_sound_play_at((ResidentSound*)g_sound, 0x1E1, (ResidentSoundEmitter*)value->unk58, 0, 0, 0x7F, 0);
            }
        default:
            break;
        case 2:
            value->unk39a = 0;

            if (func_002AEF40(value->unk1f0) < 356.0f)
            {
                func_002AEF70(value->unk1f0, 356.0f);
            }

            s32 value604 = value->unk604;

            if (value604 != 0 && value->unk600 != 0)
            {
                value->unk608 = value604;
            }

            value->unk604 = 0;

            if (value->unk601 != 2)
            {
                resident_sound_play_at((ResidentSound*)g_sound, 0x1E2, (ResidentSoundEmitter*)value->unk58, 0, 0, 0x7F, 0x7D0);
            }

            break;
    }

    value->unk601 = value2;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035A620);

struct Battle35AAC0Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x5B8];
    s32 unk60c;
    u8 unk610[0x4];
    s32 unk614;
};

u8 func_003C8640(void* object0, void* object1, s32 value2);

extern u8 D_3E3EE8[];

s32 func_0035AAC0(Battle35AAC0Object* self, void* object, s32 value)
{
    s32 state = func_003C8640(self, object, value) & 0xFF;

    if (state != 0)
    {
        self->unk60c = (s32)lib_find_named_entry((LibEntryManager*)self->unk50, (char*)D_3E3EE8);
        self->unk614 = 0x3CD67750;
    }

    return state;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035AB20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035AE20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035B060);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035B280);

void func_0027E740(void* object0, s32 value1, s32 value2);

void func_0035B480(BattleClass16A230* self, s32 value, s32 value2)
{
    if (self->unk2f90 != 4)
    {
        func_0027E740(self, value, value2);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035B4B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035B6D0);

s32 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_0035B950(BattleClass16A230* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->func_slot20(resident_random_below(3) + 0xC, 0, 0, 0.0f);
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035BA00);

void func_002ABCA0(void* object0);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_0035BE50(BattleClass16A230* self)
{
    if (D_1B6468->unk68->unk01 >= 6)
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035BF10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035C220);

float func_002A0720(void* object0, s32 value1);

void func_0027F800(void* object0);

void func_0035C540(BattleClass16A230* self)
{
    if (self->unk544_bits.bit5 != 0)
    {
        BattleData_68* target = D_1B6468->unk68;

        if (target->unk02 == 0)
        {
            u8 value1 = target->unk01;

            if (value1 < 9 && self->unk2f90 != 4)
            {
                if (value1 == 4 && self->unk2fd8 != 0 && self->unk55e == 0)
                {
                    self->unk2fd8 = 0;
                    self->unk2fdc = 600.0f;
                    func_002A0720(self, 0xC);
                    self->func_slot84(0x13);
                }

                float value2fdc = self->unk2fdc;

                if (!(value2fdc <= 0.0f))
                {
                    self->unk2fdc = value2fdc - g_frame_ticks;
                }
            }
        }

        func_0027F800(self);
    }
}

void func_002A1390(void* object0);

void func_0035C620(BattleClass16A230* self)
{
    switch (self->record->character_id)
    {
        case 3:
            self->unk2f90 = 0;
            break;
        case 110:
            self->unk2f90 = 1;
            break;
        case 0x6F:
            self->unk2f90 = 2;
            break;
        case 0x70:
            self->unk2f90 = 3;
            break;
        case 0x71:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

class Battle35C6D0Object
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

float func_002AEF40(void* object0);

s32 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_002AAF70(void* object0);

void func_0035C6D0(BattleClass16A380* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    clear_vector((LibVector4*)&self->unka0);
    self->unka0.w = 1.0f;

    switch (self->action_step)
    {
        case 0:
            self->func_slot20(0xE9, 0, 0, 0.0f);
            self->action_step++;
            return;
        case 1:
            if (func_002AEF40(&self->part_set) < 25.0f)
            {
                return;
            }

            self->action_step++;
            self->unk2fd8 = 0.05882353f * (((Battle35C6D0Object*)*(s32*)&(D_1B6468->unk18->unk6c)->unk78)->func_slot38((s32)&self->position, 0) - self->position.y);
            return;
        case 2:
            if (!(func_002AEF40(&self->part_set) < 42.0f))
            {
                self->action_step++;
                return;
            }

            self->unka0.y = self->unk2fd8;
            return;
        case 3:
            self->unka0.y = ((Battle35C6D0Object*)*(s32*)&(D_1B6468->unk18->unk6c)->unk78)->func_slot38((s32)&self->position, 0) - self->position.y;

            if (func_002AEF10(&self->part_set) != 0)
            {
                func_002A0720(self, 0);
                func_002AAF70(self);
                self->unk2fd4 = 1800.0f;
            }

            break;
    }
}

float func_002AEF40(void* object0);

s32 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_002AAFE0(void* object0);

void func_0035C890(BattleClass16A380* self)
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
            if (func_002AEF40(&self->part_set) < 55.0f)
            {
                return;
            }

            self->action_step++;
            self->unk2fd8 = -0.033333335f * (30.0f + self->unk6a4);
            return;
        default:
            if (!(func_002AEF40(&self->part_set) < 85.0f))
            {
                self->unk2fd8 = 0.0f;
            }

            if (func_002AEF10(&self->part_set) == 0)
            {
                clear_vector((LibVector4*)&self->unka0);
                self->unka0.w = 1.0f;
                self->unka0.y = self->unk2fd8;
                self->unk530 = 0;
                self->unk532 = 0;
                return;
            }

            func_002A0720(self, 0);
            func_002AAFE0(self);
            self->unk2fd4 = 600.0f;
            break;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035C9F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035CC10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035CE90);

class Battle35D2B0Object;

class Battle35D2B0Object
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

struct Battle35D2B0Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleClass16A380* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

extern u8 D_3E1690[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

float func_002AEF40(void* object0);

s32 func_001F24C0(void* object0, s32 value1);

s32 memcpy_guess(s32 value0, s32 value1, s32 value2);

s32 func_003B62B0(void* object0, void* object1, s32 value2, s32 value3, s32 value4, float value5);

void func_003B6630(void* object0, void* object1);

void func_0027D8A0(void* object0);

void func_0035D2B0(BattleClass16A380* self, s32 value)
{
    Battle35D2B0Object5 data;
    s32 result3;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        Battle35D2B0Object* target = (Battle35D2B0Object*)self->unk2fa0;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2fa0 = 0;
        }

        self->unk2f9c = 0;
        self->action_step = 100;
    }

    u8 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            if (self->action == 0x12)
            {
                self->unk2f9c = (void*)func_0027BD10(self, D_3E1690, &self->position, 0, (s32)self->model, &self->unk2f90, 0.0f);
            }

            self->action_step++;
            break;
        case 1:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[0];
            float result = func_002AEF40(&self->part_set);
            u16 value2 = timing->start_frame;
            float scale = (float)(u32)value2;

            if (!(result < scale))
            {
                self->action_step++;
                s32 value268 = (s32)self->unk268;
                void* state = &self->unkcc0;

                if (value == 0)
                {
                    result3 = func_001F24C0(state, 0x23);
                }
                else
                {
                    result3 = func_001F24C0(state, 0x24);
                }

                memcpy_guess((s32)&data, result3, 0x160);
                data.unkb8 = func_001F24C0(state, 30);
                data.unk124 = self;
                data.unk128 = 1;
                data.unk12c = self->action;
                self->unk2fa0 = (Battle35D2B0Object*)func_003B62B0(self, &data, value268, 2, 1, 300.0f);

                if ((Battle35D2B0Object*)self->unk2fa0 != 0)
                {
                    func_003B6630((Battle35D2B0Object*)self->unk2fa0, (void*)func_001F24C0(state, 0x27));
                }
            }

            break;
        case 2:
            BattleActionTiming* timing2 = &self->action_data[self->action]->timings[0];
            float result2 = func_002AEF40(&self->part_set);
            u16 value4 = timing2->end_frame;
            float scale2 = (float)(u32)value4;

            if (!(result2 < scale2))
            {
                self->action_step++;
                Battle35D2B0Object* target2 = (Battle35D2B0Object*)self->unk2fa0;

                if (target2 != 0)
                {
                    target2->func_slot28();
                    self->unk2fa0 = 0;
                }

                self->unk2f9c = 0;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035D550);

float func_002A0720(void* object0, s32 value1);

void func_0027F800(void* object0);

void func_0035D880(BattleClass16A380* self)
{
    if (self->unk544_bits.bit5 != 0)
    {
        BattleData_68* target = D_1B6468->unk68;

        if (target->unk02 == 0)
        {
            u8 value1 = target->unk01;

            if (value1 < 9)
            {
                if (value1 == 4 && self->unk2fd0 != 0 && self->unk55e == 0 && self->unk545_bits.bit4 == 0)
                {
                    self->unk2fd0 = 0;

                    if (self->unk533 == 0)
                    {
                        self->unk2fd4 = 1800.0f;
                        func_002A0720(self, 0xC);
                        self->func_slot84(0x15);
                    }
                    else if (!(self->unk6a8 < 0.5f * self->unk6a4))
                    {
                        self->unk2fd4 = 600.0f;
                        func_002A0720(self, 0xC);
                        self->func_slot84(0x16);
                    }
                }

                float value2fd4 = self->unk2fd4;

                if (!(value2fd4 <= 0.0f))
                {
                    self->unk2fd4 = value2fd4 - g_frame_ticks;
                }
            }
        }

        func_0027F800(self);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035D9B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035DB90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035DC70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035DD60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035E4E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035E780);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035E930);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035EC80);

class Battle35EDF0Object;
class Battle35EDF0Object2;
struct Battle35EDF0Object3;

class Battle35EDF0Object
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

class Battle35EDF0Object2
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

struct Battle35EDF0Object3
{
    u8 unk00[0x360];
    float unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_0035EDF0(BattleClass16A620* self, u8 value, u8 value2)
{
    if ((value2 & 0xFF) == 0xC)
    {
        Battle35EDF0Object* target = (Battle35EDF0Object*)self->unk2f90;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2f90 = 0;
        }

        Battle35EDF0Object2* target2 = (Battle35EDF0Object2*)self->unk2f94;

        if (target2 != 0)
        {
            target2->func_slot28();
            self->unk2f94 = 0;
        }

        Battle35EDF0Object3* target3 = (Battle35EDF0Object3*)self->unk2f98;

        if (target3 != 0)
        {
            target3->unk3a9 = 1;
            target3->unk360 = 0.25f;
            self->unk2f98 = 0;
        }
    }

    func_0028BDB0(self, value, value2);
}

class Battle35EEB0Object2;

class Battle35EEB0Object2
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

void func_002ACD40(void* object0, s32 value1);

float func_002AEF40(void* object0);

extern u8 D_3E1680[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

float func_003BCBE0(void* object0, void* object1, s32 value2, float value3);

void func_0027D8A0(void* object0);

void func_0035EEB0(BattleClass16A770* self)
{
    FieldVec4A vector;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    u8 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            func_002ACD40(self, 0x168B);
            self->action_step++;
            break;
        case 1:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[1];
            float result = func_002AEF40(&self->part_set);
            u16 value2 = timing->start_frame;
            float scale = (float)(u32)value2;

            if (!(result < scale))
            {
                self->action_step++;
                Battle35EEB0Object2* target2 = (Battle35EEB0Object2*)self->unk22c;

                if (target2->unk61 == 0)
                {
                    target2->func_slot60();
                }

                vector.x = target2->unk9c;
                vector.y = target2->unkac;
                vector.z = target2->unkbc;
                vector.w = 1.0f;
                func_0027BF90(self, D_3E1680, 4, &vector, &self->rotation, (s32)self->model, 0, 20.0f);
            }

            break;
        case 2:
            BattleActionTiming* timing2 = &self->action_data[self->action]->timings[1];
            float result2 = func_002AEF40(&self->part_set);
            u16 value4 = timing2->end_frame;
            float scale2 = (float)(u32)value4;

            if (!(result2 < scale2))
            {
                self->action_step++;
                func_003BCBE0(D_1B6468->unk18->unkf0, &self->position, 0, 100.0f);
                resident_sound_play_at((ResidentSound*)g_sound, 0x199, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, -0x5DC);
            }

            break;
    }

    func_0027D8A0(self);
}

void func_002ACD40(void* object0, s32 value1);

void func_0027D8A0(void* object0);

void func_0035F0D0(BattleClass16A770* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            func_002ACD40(self, 0x168C);
            self->action_step++;
            break;
    }

    func_0027D8A0(self);
}

void func_002ABCA0(void* object0);

extern u8 D_3E1670[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_0035F150(BattleClass16A770* self)
{
    switch (self->action_step)
    {
        case 0:
            func_002ABCA0(self);
            self->unk2f90.object = (BattleClass170160*)func_0027BF90(self, D_3E1670, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2f90.slot, 0.0f);

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f90.pool, self->unk2f90.slot, self->unk2f90.serial) == 0)
            {
                self->unk2f90.slot = -1;
                self->unk2f90.serial = -1;
                self->unk2f90.pool = -1;
                self->unk2f90.object = 0;
            }

            void* value2f9c = (void*)self->unk2f90.object;

            if (is_other_object(value2f9c, 0) != 0)
            {
                BattleActionTiming* timing = &self->action_data[self->action]->timings[1];
                func_003C8390(value2f9c, 8, (float)(u32)timing->start_frame, (float)(u32)timing->end_frame);
            }

            self->action_step++;
            break;
    }

    if (func_002AEF10(&self->part_set) != 0)
    {
        self->unk545_bits.bit2 = 1;
        self->unk545_bits.bit3 = 1;
        self->unk2f90.object = 0;
    }

    func_0027D8A0(self);
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, s32 value1, u32 value2);

void func_0035F2F0(BattleClass16A770* self, s32 value, s32 value2)
{
    BattleClass170160* target = self->unk2f90.get();

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0.035714287f;
        self->unk2f90.object = 0;
    }

    func_0028BDB0(self, value, value2);
}

struct Battle35F3B0Object2 : public BattleEnemyActor
{
    float unk2f90;
    float unk2f94;
    float unk2f98;
    float unk2f9c;
};

class Battle35F3B0Object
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

struct Battle35F3B0Object3
{
    float unk00;
    float unk04;
    s32 unk08;
    float unk0c;
};

extern u8 D_3E3EF8[];
extern u8 D_3E1660[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

float func_00249560(void* object0, void* object1, void* object2, float value3, float value4);

float func_003BCBE0(void* object0, void* object1, s32 value2, float value3);

void func_0035F3B0(Battle35F3B0Object2* self)
{
    Battle35F3B0Object3 data;
    Battle35F3B0Object* target = (Battle35F3B0Object*)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E3EF8);

    if (target->unk61 == 0)
    {
        target->func_slot60();
    }

    self->unk2f90 = target->unk9c;
    self->unk2f94 = target->unkac;
    self->unk2f98 = target->unkbc;
    self->unk2f9c = 1.0f;
    func_0027BF90(self, D_3E1660, 4, &self->unk2f90, &self->rotation, (s32)self->model, 0, 60.0f);
    resident_sound_play_at((ResidentSound*)g_sound, 520, (ResidentSoundEmitter*)target, 0, 0, 0x7F, -0x3E8);
    resident_sound_play_at((ResidentSound*)g_sound, 0x20C, (ResidentSoundEmitter*)target, 0, 0, 0x7F, 0);
    data.unk0c = 1.0f;
    data.unk08 = 0;
    data.unk00 = 20.0f;
    data.unk04 = 20.0f;
    func_00249560(D_1B6468->unk18->unk78, &data, target, 30.0f, 0.0f);
    func_003BCBE0(D_1B6468->unk18->unkf0, &self->unk2f90, 0, 150.0f);
}

float func_002AEF40(void* object0);

void func_0035F3B0(void* object0);

void func_0027D440(void* object0);

void func_0035F500(BattleClass16A8C0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[2];
            float result = func_002AEF40(&self->part_set);
            u16 value2 = timing->start_frame;
            float scale = (float)(u32)value2;

            if (!(result < scale))
            {
                func_0035F3B0(self);
                self->action_step++;
            }

            break;
    }

    func_0027D440(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035F5E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035F7E0);

float func_002AEF40(void* object0);

void func_0035F7E0(void* object0);

void func_0035F5E0(void* object0);

void func_0027D8A0(void* object0);

void func_0035F9E0(BattleClass16AA10* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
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
                func_0035F7E0(self);
                self->unk2fbc = 0;
                self->action_step++;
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
            }
            else
            {
                func_0035F5E0(self);
            }

            break;
    }

    func_0027D8A0(self);
}

void func_002A1390(void* object0);

void func_0035FB40(BattleClass16AA10* self)
{
    switch (self->record->character_id)
    {
        case 0x25:
            self->unk2f90 = 0;
            break;
        case 0x112:
            self->unk2f90 = 1;
            break;
        case 0x113:
            self->unk2f90 = 2;
            break;
        case 0x114:
            self->unk2f90 = 3;
            break;
        case 0x115:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

void func_0029FA80(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_0035FBF0(BattleClass16AB60* self)
{
    BattleData_18* target2 = D_1B6468->unk18;
    BattleData_18_108* target = (BattleData_18_108*)*(s32*)&target2->unk108;
    BattleData_18_70* target3 = (BattleData_18_70*)*(s32*)&target2->unk70;

    if (target3 != 0)
    {
        s32 value78 = *(s32*)&target3->unk78;

        if (value78 != 0)
        {
            if (target->unk16 == 6)
            {
                clear_vector((LibVector4*)&self->unka30);
                self->target = (BattleActor*)value78;
                self->unkabc = 10.0f;
                self->func_slot84(0);
                func_0029FA80(self);
                func_002A0720(self, 1);
                self->unk55f = 5;
                target->unk16 = 0;
            }

            if (target->unk16 == 8)
            {
                clear_vector((LibVector4*)&self->unka30);
                self->target = (BattleActor*)value78;
                self->unkabc = 10.0f;
                self->func_slot84(6);
                func_0029FA80(self);
                func_002A0720(self, 1);
                self->unk55f = 5;
                target->unk16 = 0;
            }
        }
    }
}

void func_0035FCF0(void* object)
{
    func_0027F800(object);
}

struct Battle35FD10Object;

struct Battle35FD10Object4Bits545
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle35FD10Object4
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
        Battle35FD10Object4Bits545 unk545_bits;
    };
    u8 unk546[0x1B];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    Battle35FD10Object* unkbf8[2278];
    s32 unk2f90;
    s32 unk2f94;
    s32 unk2f98;
    void* unk2f9c;
};

struct Battle35FD10Object
{
    u8 unk00[0x20];
    u8 unk20[8];
    u8 unk28[44];
    u16 unk54;
};

struct Battle35FD10Object2
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

struct Battle35FD10Object3
{
    u8 unk00[0x2];
    u16 unk02;
};

void func_002ABCA0(void* object0);

extern u8 D_3E1650[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

void func_003C82D0(void* object0, s32 value1, u32 value2);

float func_002AEF40(void* object0);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_0035FD10(Battle35FD10Object4* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
        case 0:
            func_002ABCA0(self);
            self->unk2f9c = (void*)func_0027BF90(self, D_3E1650, 4, self->unk60, self->unk90, self->unk50, &self->unk2f90, 30.0f);

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f98, self->unk2f90, self->unk2f94) == 0)
            {
                self->unk2f90 = -1;
                self->unk2f94 = -1;
                self->unk2f98 = -1;
                self->unk2f9c = 0;
            }

            void* value2f9c = self->unk2f9c;

            if (is_other_object(value2f9c, 0) != 0)
            {
                Battle35FD10Object* target = self->unkbf8[self->unk561];
                Battle35FD10Object2* target3 = (Battle35FD10Object2*)target->unk28;
                func_003C8390(value2f9c, 8, (float)(u32)target3->unk02, (float)(u32)target3->unk04);
                func_003C82D0(self->unk2f9c, 1, target->unk54);
            }

            self->unk570++;
            break;
        case 1:
            Battle35FD10Object3* target2 = (Battle35FD10Object3*)self->unkbf8[self->unk561]->unk20;

            if (!(func_002AEF40(self->unk1f0) < (float)(u32)target2->unk02))
            {
                if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f98, self->unk2f90, self->unk2f94) == 0)
                {
                    self->unk2f90 = -1;
                    self->unk2f94 = -1;
                    self->unk2f98 = -1;
                    self->unk2f9c = 0;
                }

                if (is_other_object(self->unk2f9c, 0) != 0)
                {
                    resident_sound_play_at((ResidentSound*)g_sound, 0x209, (ResidentSoundEmitter*)self->unk58, 0, 0, 0x7F, 0);
                }

                self->unk570++;
            }

            break;
        default:
            if (func_002AEF10(self->unk1f0) != 0)
            {
                self->unk545_bits.bit2 = 1;
                self->unk545_bits.bit3 = 1;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00350550", func_0035FFE0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_00360490(BattleClass16ACB0* self, u8 value, u8 value2)
{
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
        target->unk3a9 = 1;
        target->unk360 = 0.035714287f;
        self->unk2f90.object = 0;
    }

    s32 value2fa0 = self->unk2fa0;

    if (value2fa0 >= 0)
    {
        resident_sound_stop((ResidentSound*)g_sound, value2fa0, 10);
        self->unk2fa0 = -1;
    }

    func_0028BDB0(self, value, value2);
}

