#include "include_asm.h"
#include "overlays/3454-00/text_00330240.h"
#include "overlays/3454-00/battle_objects.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/lib/vector.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "main/sound.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/3454-00/battle_random.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/scene.h"
#include "main/utility.h"
#include "overlays/lib/quaternion.h"
#include "overlays/3454-00/battle_vu0.h"

extern void func_003B41F0(void* object);

struct WordSetterOwnertext_00330240
{
    u8 unk00[0x2FDC];
    u32 unk2fdc;
};

class Battle330240Object;

class Battle330240Object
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

void func_00330240(BattleClass1655E0* self, u8 value, u8 value2)
{
    if ((value2 & 0xFF) == 0xC)
    {
        Battle330240Object* target = (Battle330240Object*)self->unk2f94;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2f94 = 0;
        }
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_003302C0(BattleClass1655E0* self)
{
    switch (self->record->character_id)
    {
        case 0x53:
            self->unk2f90 = 0;
            break;
        case 470:
            self->unk2f90 = 1;
            break;
        case 0x1D7:
            self->unk2f90 = 2;
            break;
        case 0x1D8:
            self->unk2f90 = 3;
            break;
        case 0x1D9:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00330370);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00330610);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00330830);

u8 func_002AEEA0(void* object0, void* object1);

void func_002AE510(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

void func_0027D8A0(void* object0);

void func_00330A50(BattleClass165730* self)
{
    float scale;
    float scale2;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            func_002AEEA0(&self->part_set, &scale);

            if (!(scale < 2.0f))
            {
                self->action_step++;
                func_002AE510(self, 6, 2, 2, 0);
                self->unk2fd0 = 10;
                self->unk2fd4 = 0;
            }

            break;
        case 1:
            FieldVec4A vector;
            clear_vector((LibVector4*)&vector);
            vector.z = 8.0f;
            vu0_dot_matrix_rows((void*)((s32)self->sound_emitter + 0x90), &vector, &self->unka0);
            func_002AEEA0(&self->part_set, &scale2);

            if (!(scale2 < 3.0f))
            {
                self->action_step++;
            }

            break;
    }

    func_0027D8A0(self);
}

u8 func_002AEEA0(void* object0, void* object1);

void func_002AE510(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

void func_0027D8A0(void* object0);

void func_00330BD0(BattleClass165730* self)
{
    float scale;
    float scale2;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            func_002AEEA0(&self->part_set, &scale);

            if (!(scale < 2.0f))
            {
                self->action_step++;
                func_002AE510(self, 6, 2, 2, 0);
                self->unk2fd0 = 10;
                self->unk2fd4 = 0;
            }

            break;
        case 1:
            FieldVec4A vector;
            clear_vector((LibVector4*)&vector);
            vector.z = -8.0f;
            vu0_dot_matrix_rows((void*)((s32)self->sound_emitter + 0x90), &vector, &self->unka0);
            func_002AEEA0(&self->part_set, &scale2);

            if (!(scale2 < 3.0f))
            {
                self->action_step++;
            }

            break;
    }

    func_0027D8A0(self);
}

u8 func_002AEEA0(void* object0, void* object1);

void func_002AE510(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

void func_0027D8A0(void* object0);

void func_00330D50(BattleClass165730* self)
{
    float scale;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            func_002AEEA0(&self->part_set, &scale);

            if (!(scale < 2.0f))
            {
                self->action_step++;
                func_002AE510(self, 3, 2, 2, 0);
                self->unk2fd0 = 3;
                self->unk2fd4 = 0;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00330E10);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u32 value1, s32 value2);

void func_003311A0(BattleClass165730* self, s32 value, s32 value2)
{
    if ((value2 & 0xFF) == 5)
    {
        BattleEffect* target = self->unk2f94.get();

        if (is_other_object(target, 0) != 0)
        {
            target->unk3a9 = 1;
            target->unk360 = 0.33333334f;
            self->unk2f94.object = 0;
        }

        s32 value2fe8 = self->unk2fe8;

        if (value2fe8 >= 0)
        {
            resident_sound_stop((ResidentSound*)g_sound, value2fe8, 0);
            self->unk2fe8 = -1;
        }
    }

    self->unk2fd0 = 0;
    func_0028BDB0(self, value, value2);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00331290);

struct Battle331740ObjectBits798
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle331740Object
{
    u8 unk00[0x798];
    union
    {
        u8 unk798;
        Battle331740ObjectBits798 unk798_bits;
    };
};

extern u8 D_3E3D80[];
extern u8 D_3E3D90[];

void func_002A1390(void* object0);

s32 func_00473940(void* object0, void* object1);

void func_00331740(BattleClass165730* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;

    switch (self->record->character_id)
    {
        case 70:
            self->unk2f90 = 0;
            break;
        case 0x1A2:
            self->unk2f90 = 1;
            break;
        case 0x1A3:
            self->unk2f90 = 2;
            break;
        case 420:
            self->unk2f90 = 3;
            break;
        case 0x1A5:
            self->unk2f90 = 4;
            break;
    }

    self->unk2fd8 = lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E3D80);
    self->unk2fdc = (s32)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E3D90);
    s32 value2fd8 = (s32)self->unk2fd8;

    if (value2fd8 != 0)
    {
        ((LibVector4*)&vector)->func_004CDA40((LibVector4*)((value2fd8 + 0x30)));
        self->unk2fe0 = vector.y;
    }

    if (self->unk2fdc != 0)
    {
        ((LibVector4*)&vector2)->func_004CDA40((LibVector4*)(((s32)self->unk2fd8 + 0x30)));
        self->unk2fe4 = vector2.y;
    }

    func_002A1390(self);
    void* value50 = self->model;
    Battle331740Object* target = (Battle331740Object*)func_00473940(value50, 0);

    while (target != 0)
    {
        target->unk798_bits.bit0 = 0;
        target = (Battle331740Object*)lib_find_next_renderable_entry((LibEntryManager*)value50, target);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_003318B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00331CD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00332200);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_003325D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00332A10);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, s32 value2);

void func_00332FD0(BattleClass165880* self, u8 value, s32 value2)
{
    BattleClass170160* target = self->unk2fdc.get();

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0.035714287f;
        self->unk2fdc.object = 0;
    }

    func_0028BDB0(self, value, value2);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00333090);

void func_002A1390(void* object0);

void func_003331D0(BattleClass165880* self)
{
    switch (self->record->character_id)
    {
        case 0x49:
            self->unk2f90 = 0;
            break;
        case 430:
            self->unk2f90 = 1;
            break;
        case 0x1AF:
            self->unk2f90 = 2;
            break;
        case 0x1B0:
            self->unk2f90 = 3;
            break;
        case 0x1B1:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00333280);

class Battle3334A0Object;
struct Battle3334A0Object2;
class Battle3334A0Object3;
struct Battle3334A0Object4;
struct Battle3334A0Object5;

class Battle3334A0Object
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

struct Battle3334A0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
};

class Battle3334A0Object3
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

struct Battle3334A0Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
};

struct Battle3334A0Object5
{
    u8 unk00[0x90];
    u8 unk90[12];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

float func_004CCBE0(void* object0, void* object1);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_00333280(void* object0, void* object1, float value2);

void func_003334A0(BattleClass1659D0* self, s32 value)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    Battle3334A0Object* target4 = (Battle3334A0Object*)self->unk268;

    if (target4->unk61 == 0)
    {
        target4->func_slot60();
    }

    vector.x = target4->unk9c;
    vector.y = target4->unkac;
    vector.z = target4->unkbc;
    vector.w = 1.0f;
    s32 state = (s32)target4->unk90;
    lib_matrix_to_quaternion((FieldVec4B*)&vector3, (LibMatrix44Value*)state);
    func_004CCBE0(&vector3, &vector2);

    Battle3334A0Object2* target = (Battle3334A0Object2*)self->unk2f94.get();

    if (is_other_object(target, 0) != 0)
    {
        target->unk60 = vector;
        ((Battle3334A0Object2*)self->unk2f94.object)->unk90 = vector3;
    }

    Battle3334A0Object3* target5 = (Battle3334A0Object3*)self->unk26c;

    if (target5->unk61 == 0)
    {
        target5->func_slot60();
    }

    vector.x = target5->unk9c;
    vector.y = target5->unkac;
    vector.z = target5->unkbc;
    vector.w = 1.0f;
    s32 state2 = (s32)target5->unk90;
    lib_matrix_to_quaternion((FieldVec4B*)&vector3, (LibMatrix44Value*)state2);
    func_004CCBE0(&vector3, &vector2);

    Battle3334A0Object4* target2 = (Battle3334A0Object4*)self->unk2fa4.get();

    if (is_other_object(target2, 0) != 0)
    {
        target2->unk60 = vector;
        ((Battle3334A0Object4*)self->unk2fa4.object)->unk90 = vector3;
    }

    lib_matrix_to_quaternion((FieldVec4B*)&vector3, (LibMatrix44Value*)((Battle3334A0Object5*)self->sound_emitter)->unk90);
    func_004CCBE0(&vector3, &vector2);
    Battle3334A0Object5* target3 = (Battle3334A0Object5*)self->sound_emitter;
    vector.x = target3->unk9c;
    vector.y = target3->unkac;
    vector.z = target3->unkbc;
    vector.w = 1.0f;

    if (value != 0)
    {
        vu0_move_along_xyz(&vector, &vector, &vector2, 400.0f);
        func_00333280(self, &vector, 500.0f);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_003336F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00333C10);

struct Battle333E40Object;
struct Battle333E40Object2;

struct Battle333E40Object5
{
    u8 unk00[0x58];
    s32 unk58;
    u8 unk5c[0x194];
    u8 unk1f0[881];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    s32 unkbf8[2279];
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    Battle333E40Object* unk2fa0;
    s32 unk2fa4;
    s32 unk2fa8;
    s32 unk2fac;
    Battle333E40Object2* unk2fb0;
    s32 unk2fb4;
    u8 unk2fb8[0x8];
    u8 unk2fc0[1];
};

struct Battle333E40Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle333E40Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle333E40Object3
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle333E40Object4
{
    u8 unk00[0x4];
    u16 unk04;
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

float func_002AEF40(void* object0);

extern u8 D_3E2540[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

s32 memset_guess(s32 value0, s32 value1, s32 value2);

void func_003334A0(void* object0, s32 value1);

void func_0027D8A0(void* object0);

void func_00333E40(Battle333E40Object5* value)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        if (func_00243D50(D_1B6468->unk18->unkb4, value->unk2f9c, value->unk2f94, value->unk2f98) == 0)
        {
            value->unk2f94 = -1;
            value->unk2f98 = -1;
            value->unk2f9c = -1;
            value->unk2fa0 = 0;
        }

        Battle333E40Object* target = value->unk2fa0;

        if (is_other_object(target, 0) != 0)
        {
            target->unk3a9 = 1;
            target->unk360 = 0x3EAAAAAB;
            value->unk2fa0 = 0;
        }

        if (func_00243D50(D_1B6468->unk18->unkb4, value->unk2fac, value->unk2fa4, value->unk2fa8) == 0)
        {
            value->unk2fa4 = -1;
            value->unk2fa8 = -1;
            value->unk2fac = -1;
            value->unk2fb0 = 0;
        }

        Battle333E40Object2* target2 = value->unk2fb0;

        if (is_other_object(target2, 0) != 0)
        {
            target2->unk3a9 = 1;
            target2->unk360 = 0x3EAAAAAB;
            value->unk2fb0 = 0;
        }

        value->unk570 = 100;
    }

    u8 value561 = value->unk561;

    if (value561 != 0)
    {
        if (value561 == 6)
        {
            goto block_13;
        }
    }
    else
    {
    block_13:

        switch (value->unk570)
        {
            case 0:
                Battle333E40Object3* target5 = (Battle333E40Object3*)(value->unkbf8[value561 & 0xFF] + 0x20);

                if (!(func_002AEF40(value->unk1f0) < (float)(u32)target5->unk02))
                {
                    value->unk570++;
                    value->unk2fa0 = (Battle333E40Object*)func_0027BD10(value, D_3E2540, 0, 0, 0, &value->unk2f94, -1.0f);
                    value->unk2fb0 = (Battle333E40Object2*)func_0027BD10(value, D_3E2540, 0, 0, 0, &value->unk2fa4, -1.0f);
                    value->unk2fb4 = resident_sound_play_at((ResidentSound*)g_sound, 0x1AA, (ResidentSoundEmitter*)value->unk58, 0, 0, 100, 0x7D0);
                    memset_guess((s32)value->unk2fc0, 0, 0x2C);
                case_0:
                    Battle333E40Object4* target6 = (Battle333E40Object4*)(value->unkbf8[value->unk561] + 0x20);

                    if (!(func_002AEF40(value->unk1f0) < (float)(u32)target6->unk04))
                    {
                        value->unk570++;

                        if (func_00243D50(D_1B6468->unk18->unkb4, value->unk2f9c, value->unk2f94, value->unk2f98) == 0)
                        {
                            value->unk2f94 = -1;
                            value->unk2f98 = -1;
                            value->unk2f9c = -1;
                            value->unk2fa0 = 0;
                        }

                        Battle333E40Object* target3 = value->unk2fa0;

                        if (is_other_object(target3, 0) != 0)
                        {
                            target3->unk3a9 = 1;
                            target3->unk360 = 0x3EAAAAAB;
                            value->unk2fa0 = 0;
                        }

                        if (func_00243D50(D_1B6468->unk18->unkb4, value->unk2fac, value->unk2fa4, value->unk2fa8) == 0)
                        {
                            value->unk2fa4 = -1;
                            value->unk2fa8 = -1;
                            value->unk2fac = -1;
                            value->unk2fb0 = 0;
                        }

                        Battle333E40Object2* target4 = value->unk2fb0;

                        if (is_other_object(target4, 0) != 0)
                        {
                            target4->unk3a9 = 1;
                            target4->unk360 = 0x3EAAAAAB;
                            value->unk2fb0 = 0;
                        }

                        s32 value2fb4 = value->unk2fb4;

                        if (value2fb4 >= 0)
                        {
                            resident_sound_stop((ResidentSound*)g_sound, value2fb4, 0);
                            value->unk2fb4 = -1;
                        }
                    }

                    func_003334A0(value, 1);
                }

                break;
            case 1:
                goto case_0;
        }
    }

    func_0027D8A0(value);
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_00334200(BattleClass1659D0* self, u8 value, u8 value2)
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
        target->unk360 = 0.33333334f;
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
        target2->unk360 = 0.33333334f;
        self->unk2fa4.object = 0;
    }

    if (value2 == 0xC)
    {
        self->unk541_bits.bit6 = 0;
        self->unk542_bits.bit0 = 0;
        self->unk542_bits.bit1 = 0;
        self->unk542_bits.bit2 = 0;
    }

    s32 value2fb4 = self->unk2fb4;

    if (value2fb4 >= 0)
    {
        resident_sound_stop((ResidentSound*)g_sound, value2fb4, 0);
        self->unk2fb4 = -1;
    }

    func_0028BDB0(self, value, value2);
}

class Battle3343C0Object;

class Battle3343C0Object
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

void func_0027F800(void* object0);

void func_003343C0(BattleClass1659D0* self)
{
    FieldVec4A vector;

    if (self->unk544_bits.bit5 != 0)
    {
        BattleData_68* target2 = D_1B6468->unk68;

        if (target2->unk02 == 0 && target2->unk01 <= 8 && (Battle3343C0Object*)self->unk2fb8 != 0)
        {
            float scale2 = self->unk2fbc + g_frame_ticks;
            float scale = 0.016666668f * scale2;

            if (!(scale <= 1.0f))
            {
                scale -= 1.0f;
                scale2 = 60.0f * scale;
            }

            self->unk2fbc = scale2;
            vector.x = scale;
            vector.w = 1.0f;
            vector.y = scale;
            vector.z = scale;
            Battle3343C0Object* target = (Battle3343C0Object*)self->unk2fb8;
            target->unk570 = vector;
            target->func_slot8C();
        }

        func_0027F800(self);
    }
}

extern u8 D_3E3DA0[];

s32 func_00473940(void* object0, void* object1);

void func_002A1390(void* object0);

void func_003344B0(BattleClass1659D0* self)
{
    switch (self->record->character_id)
    {
        case 70:
            self->unk2f90 = 0;
            break;
        case 0x1A2:
            self->unk2f90 = 1;
            break;
        case 0x1A3:
            self->unk2f90 = 2;
            break;
        case 420:
            self->unk2f90 = 3;
            break;
        case 0x1A5:
            self->unk2f90 = 4;
            break;
    }

    self->unk2fb8 = (void*)func_00473940(self->model, D_3E3DA0);
    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00334570);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00334790);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00334AB0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u32 value1, u8 value2);

void func_00334E70(BattleClass165B20* self, s32 value, u8 value2)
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
        target2->unk360 = 0.33333334f;
        self->unk2fa4.object = 0;
    }

    s32 value2fb4 = self->unk2fb4;

    if (value2fb4 >= 0)
    {
        resident_sound_stop((ResidentSound*)g_sound, value2fb4, 0);
        self->unk2fb4 = -1;
    }

    func_0028BDB0((void*)self, (u32)value, (u8)value2);
}

void func_002A1390(void* object0);

void func_00334FC0(BattleClass165B20* self)
{
    switch (self->record->character_id)
    {
        case 0x45:
            self->unk2f90 = 0;
            break;
        case 0x19E:
            self->unk2f90 = 1;
            break;
        case 0x19F:
            self->unk2f90 = 2;
            break;
        case 0x1A0:
            self->unk2f90 = 3;
            break;
        case 0x1A1:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00335070);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00335240);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00335A80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00336000);

float func_00270480(void* object0, s32 value1);

float func_00270810(void* object0, void* object1);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, u32 value2);

void func_003362B0(BattleClass165C70* self, u8 value, s32 value2)
{
    s32 state = value2 & 0xFF;

    if (state == 5 || state == 0xD)
    {
        func_00270480(self, 0);
        FieldVec4A vector = self->scale;
        vector.w = 1.0f;
        func_00270810(self, &vector);
    }

    if (!(func_00243D50(D_1B6468->unk18->unkb4, self->unk2f9c, self->unk2f94, self->unk2f98) & 0xFF))
    {
        self->unk2f94 = -1;
        self->unk2f98 = -1;
        self->unk2f9c = -1;
        self->unk2fa0 = 0;
    }

    BattleEffect* target = self->unk2fa0;

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0.035714287f;
        self->unk2fa0 = 0;
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_003363B0(BattleClass165C70* self)
{
    switch (self->record->character_id)
    {
        case 0x42:
            self->unk2f90 = 0;
            break;
        case 0x192:
            self->unk2f90 = 1;
            break;
        case 0x193:
            self->unk2f90 = 2;
            break;
        case 0x194:
            self->unk2f90 = 3;
            break;
        case 0x195:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

void func_002ABCA0(void* object0);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_00336460(BattleClass165DC0* self)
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00336520);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_00336740(BattleClass165DC0* self, u8 value, u8 value2)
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

void func_00336800(BattleClass165DC0* self)
{
    switch (self->record->character_id)
    {
        case 0x29:
            self->unk2f90 = 0;
            break;
        case 290:
            self->unk2f90 = 1;
            break;
        case 0x123:
            self->unk2f90 = 2;
            break;
        case 0x124:
            self->unk2f90 = 3;
            break;
        case 0x125:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

void func_003368B0(void* object)
{
    func_003B41F0((u8*)object + 0x290);
    ((u8*)object)[0x39D] = 0;
    ((u8*)object)[0x4FC] = 1;
}

struct Battle3368F0Object;

struct Battle3368F0Object2
{
    u8 unk00[0x90];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[180];
    u8 unk2a4;
    u8 unk2a5[0xC3];
    float unk368;
    u8 unk36c[0xF4];
    FieldVec4A unk460;
    u8 unk470[0x84];
    s8 unk4f4;
    u8 unk4f5[0x1B];
    s32 unk510;
    float unk514;
    Battle3368F0Object* unk518;
};

struct Battle3368F0Object
{
    u8 unk00[0x7D0];
    float unk7d0;
    u8 unk7d4[0x4];
    float unk7d8;
};

float func_003C8B30(void* object0);
u8 func_002AEEA0(void* object0, void* object1);
s32 func_002AEF10(void* object0);
float func_00270480(void* object0, s32 value1);

void func_003368F0(Battle3368F0Object2* self)
{
    float scale;
    FieldVec4A vector;
    FieldVec4A vector2;
    u8 value2a4 = self->unk2a4;
    BattleData_68* target2 = D_1B6468->unk68;

    if (has_missing_bits(target2->unk02, value2a4) || target2->unk01 >= 9)
    {
        return;
    }

    func_003C8B30(self);
    vector2.x = 0.0f;
    vector2.w = 1.0f;
    vector2.y = 0.0f;
    vector2.z = 0.0f;
    self->unk90 = vector2;

    switch (self->unk510)
    {
        case 0:
            func_002AEEA0(self->unk1f0, &scale);

            if (!(scale < 1.0f))
            {
                vector.y = 0.0f;
                vector.w = 1.0f;
                vector.x = 10.0f;
                vector.z = 10.0f;
                self->unk460 = vector;
                self->unk510++;
            }

            break;
        case 1:
            if (func_002AEF10(self->unk1f0) != 0)
            {
                func_00270480(self, 2);
                self->unk4f4 = 1;
                self->unk510++;
            }

            break;
    }

    self->unk368 += g_frame_ticks;
    Battle3368F0Object* target = self->unk518;

    if (target != 0)
    {
        float scale3 = self->unk514 + g_frame_ticks;
        float scale2 = 0.016666668f * scale3;

        if (!(scale2 <= 1.0f))
        {
            scale2 -= 1.0f;
            scale3 = 60.0f * scale2;
        }

        self->unk514 = scale3;

        if ((s32)scale2 != 0)
        {
            target->unk7d8 = scale2;
            return;
        }

        target->unk7d0 = scale2;
    }
}

struct Battle336AA0Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x4C4];
    s32 unk518;
};

u8 func_003B31B0(void* object0, void* object1, s32 value2);

extern u8 D_3E3B38[];

s32 func_00473940(void* object0, void* object1);

s32 func_00336AA0(Battle336AA0Object* self, void* object, s32 value)
{
    s32 state = func_003B31B0(self, object, value) & 0xFF;

    if (state != 0)
    {
        self->unk518 = func_00473940(self->unk50, D_3E3B38);
    }

    return state;
}

struct Battle336AF0Object
{
    FieldVec4A unk00;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle336AF0Object2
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

void func_00336AF0(BattleClass165FA0* self, void* object)
{
    s32 result = func_0039FF00(object);
    Battle336AF0Object* target2 = (Battle336AF0Object*)func_0039FE30(object, result);
    target2->unk15 = 0;
    target2->unk00 = self->position;
    Battle336AF0Object2* target = (Battle336AF0Object2*)func_0039FE80(object, result);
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
    target->unk44 = 0x80000000;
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00336C00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00336D20);

/** @brief Destroy the object. */
BattleClass165F10::~BattleClass165F10()
{
}

class Battle3370C0Object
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

void func_003370C0(BattleClass165FA0* self)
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
            self->func_slot20(0xEA, 0, 0, 0.0f);
            self->action_step++;
            return;
        case 1:
            if (func_002AEF40(&self->part_set) < 0.0f)
            {
                return;
            }

            self->action_step++;
            self->unk2fd0 = 0.02f * (((Battle3370C0Object*)*(s32*)&(D_1B6468->unk18->unk6c)->unk78)->func_slot38((s32)&self->position, 0) - self->position.y);
            return;
        case 2:
            if (!(func_002AEF40(&self->part_set) < 50.0f))
            {
                self->action_step++;
                return;
            }

            self->unka0.y = self->unk2fd0;
            return;
        case 3:
            self->unka0.y = ((Battle3370C0Object*)*(s32*)&(D_1B6468->unk18->unk6c)->unk78)->func_slot38((s32)&self->position, 0) - self->position.y;

            if (!!func_002AEF10(&self->part_set))
            {
                func_002A0720(self, 0);
                func_002AAF70(self);
                self->unk2fcc = 1200.0f;
            }

            break;
    }
}

float func_002AEF40(void* object0);

s32 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_002AAFE0(void* object0);

void func_00337280(BattleClass165FA0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->func_slot20(0xE9, 0, 0, 0.0f);
            self->action_step++;
            return;
        case 1:
            if (func_002AEF40(&self->part_set) < 30.0f)
            {
                return;
            }

            self->action_step++;
            self->unk2fd0 = -0.05f * self->unk6a4;
            return;
        default:
            if (!(func_002AEF40(&self->part_set) < 50.0f))
            {
                self->unk2fd0 = 0.0f;
            }

            if (func_002AEF10(&self->part_set) == 0)
            {
                clear_vector((LibVector4*)&self->unka0);
                self->unka0.w = 1.0f;
                self->unka0.y = self->unk2fd0;
                self->unk530 = 0;
                self->unk532 = 0;
                return;
            }

            func_002A0720(self, 0);
            func_002AAFE0(self);
            self->unk2fcc = 1000.0f;
            break;
    }
}

struct Battle3373D0Object;

struct Battle3373D0Object
{
    u8 unk00[0x350];
    float unk350;
};

void func_002AE510(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

extern u8 D_3E24E0[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

s32 func_002AEF10(void* object0);

float func_002AEF40(void* object0);

void func_003C8350(void* object0, s32 value1);

void func_0027D8A0(void* object0);

void func_003373D0(BattleClass165FA0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            s32 state = (resident_random_below(3) + 1) & 0xFF;
            func_002AE510(self, state, 1, 1, 0);
            self->unk2fa0 = (BattleClass170160*)((Battle3373D0Object*)func_0027BF90(self, D_3E24E0, 0, &self->position, &self->rotation, (s32)self->model, &self->unk2f94, 20.0f));

            if (!(func_00243D50(D_1B6468->unk18->unkb4, self->unk2f9c, self->unk2f94, self->unk2f98) & 0xFF))
            {
                self->unk2f94 = -1;
                self->unk2f98 = -1;
                self->unk2f9c = -1;
                self->unk2fa0 = 0;
            }

            Battle3373D0Object* target = (Battle3373D0Object*)self->unk2fa0;

            if (is_other_object(target, 0) != 0)
            {
                target->unk350 = 30.0f;
                func_003C8390((Battle3373D0Object*)self->unk2fa0, 4, 45.0f, 58.0f);
                func_003C8390((Battle3373D0Object*)self->unk2fa0, 4, 102.0f, 115.0f);
                func_003C8390((Battle3373D0Object*)self->unk2fa0, 4, 135.0f, 148.0f);
                func_003C8390((Battle3373D0Object*)self->unk2fa0, 8, 85.0f, 119.0f);
                func_003C8390((Battle3373D0Object*)self->unk2fa0, 0x10, 122.0f, 147.0f);
                func_002AE510((Battle3373D0Object*)self->unk2fa0, state, 1, 1, 0);
            }

            self->action_step++;
            break;
        case 1:
            if (func_002AEF10(&self->part_set) == 0)
            {
                float result = func_002AEF40(&self->part_set);

                if (result <= self->action_timer)
                {
                    if (!(func_00243D50(D_1B6468->unk18->unkb4, self->unk2f9c, self->unk2f94, self->unk2f98) & 0xFF))
                    {
                        self->unk2f94 = -1;
                        self->unk2f98 = -1;
                        self->unk2f9c = -1;
                        self->unk2fa0 = 0;
                    }

                    Battle3373D0Object* target2 = (Battle3373D0Object*)self->unk2fa0;

                    if (is_other_object(target2, 0) != 0)
                    {
                        func_003C8350(target2, 1);
                    }
                }

                self->action_timer = result;
            }
            else
            {
                self->unk2fa0 = 0;
            }

            break;
    }

    func_0027D8A0(self);
}

struct Battle337660Object;

struct Battle337660Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E24D0[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_00337660(BattleClass165FA0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
        {
            self->unk2f94 = -1;
            self->unk2f98 = -1;
            self->unk2f9c = -1;
            self->unk2fa0 = 0;
        }

        Battle337660Object* target = (Battle337660Object*)self->unk2fa0;

        if (is_other_object(target, 0) != 0)
        {
            target->unk3a9 = 1;
            target->unk360 = 0x3D124925;
            self->unk2fa0 = 0;
        }

        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->unk2fa0 = (BattleClass170160*)((Battle337660Object*)func_0027BF90(self, D_3E24D0, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2f94, 30.0f));

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
            {
                self->unk2f94 = -1;
                self->unk2f98 = -1;
                self->unk2f9c = -1;
                self->unk2fa0 = 0;
            }

            Battle337660Object* target2 = (Battle337660Object*)self->unk2fa0;

            if (is_other_object(target2, 0) != 0)
            {
                func_003B3060(target2, (void*)func_001F24C0(&self->unkcc0, 0x34), 0);
            }

            self->action_step++;
            break;
        default:
            if (func_002AEF10((void*)((s32)self + 0x1F0)) != 0)
            {
                self->unk2fa0 = 0;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00337800);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00337C30);

struct Battle337E70Object;

struct Battle337E70Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x2E8];
    s32 unk33c;
    u8 unk340[0x10];
    float unk350;
    u8 unk354[0x56];
    s8 unk3aa;
};

extern u8 D_3E2490[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E3A50[];

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

void func_003C8300(void* object0, s32 value1, float value2, float value3);

void func_003C8270(void* object0, s32 value1, u32 value2);

void func_003C82A0(void* object0, s32 value1, u32 value2);

void func_003C8240(void* object0, s32 value1, u32 value2);

s32 func_002AEF10(void* object0);

float func_002AEF40(void* object0);

void func_0027D8A0(void* object0);

void func_00337E70(BattleClass165FA0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    u8 value561 = self->action;

    if (value561 == 1)
    {
        switch (self->action_step)
        {
            case 0:
                self->unk2fa0 = (BattleClass170160*)((Battle337E70Object*)func_0027BF90(self, D_3E2490, 0, &self->position, &self->rotation, (s32)self->model, &self->unk2f94, 20.0f));

                if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
                {
                    self->unk2f94 = -1;
                    self->unk2f98 = -1;
                    self->unk2f9c = -1;
                    self->unk2fa0 = 0;
                }

                Battle337E70Object* target = (Battle337E70Object*)self->unk2fa0;

                if (is_other_object(target, 0) != 0)
                {
                    target->unk3aa = 1;
                    target->unk33c = (s32)lib_find_named_entry((LibEntryManager*)target->unk50, (char*)D_3E3A50);
                    ((Battle337E70Object*)(Battle337E70Object*)self->unk2fa0)->unk350 = 18.0f;
                    func_003C8390((Battle337E70Object*)self->unk2fa0, 4, 24.0f, 42.0f);
                    func_003C8390((Battle337E70Object*)self->unk2fa0, 8, 45.0f, 67.0f);
                    func_003C8390((Battle337E70Object*)self->unk2fa0, 4, 71.0f, 89.0f);
                    func_003C8390((Battle337E70Object*)self->unk2fa0, 0x20, 89.0f, 110.0f);
                    func_003C8390((Battle337E70Object*)self->unk2fa0, 0x10, 120.0f, 164.0f);
                    s32 result = func_003C8390((Battle337E70Object*)self->unk2fa0, 0x40, 133.0f, 147.0f);
                    func_003C8300((Battle337E70Object*)self->unk2fa0, result, 30.0f, 30.0f);
                    func_003C8270((Battle337E70Object*)self->unk2fa0, result, 0);
                    func_003C82A0((Battle337E70Object*)self->unk2fa0, result, 0x30);
                    func_003C8240((Battle337E70Object*)self->unk2fa0, result, 0xFF);
                }

                self->action_step++;
                break;
            default:
                if (func_002AEF10(&self->part_set) != 0)
                {
                    self->unk2fa0 = 0;
                }

                break;
        }
    }
    else if (value561 == 6)
    {
        switch (self->action_step)
        {
            case 0:
                BattleActionTiming* timing = &self->action_data[value561]->timings[1];

                if (!(func_002AEF40(&self->part_set) < (float)(u32)timing->start_frame))
                {
                    self->unk541_bits.bit6 = 1;
                    self->unk542_bits.bit1 = 1;
                    self->unk542_bits.bit2 = 1;
                    self->unk734 = 30.0f;
                    self->unk738 = 30.0f;
                    self->unk5c0 = (void*)0x20;
                    self->unk5c8 = 0xFF;
                    self->action_step++;
                }

                break;
        }
    }

    func_0027D8A0(self);
}

void func_002A06A0(void* object0, s32 value1, s32 value2, s32 value3, float value4);

void func_003381A0(BattleClass165FA0* self, s32 value, s32 value2, s32 value3, float amount)
{
    s32 state = value;

    if (self->unk6a8 != 0.0f)
    {
        switch (state)
        {
            case 10:
                state = 0xEB;
                break;
        }
    }

    func_002A06A0(self, state, value2, value3, amount);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_003381F0);

float func_002A0720(void* object0, s32 value1);

void func_0027F800(void* object0);

void func_00338660(BattleClass165FA0* self)
{
    if (self->unk544_bits.bit5 != 0)
    {
        BattleData_68* target = D_1B6468->unk68;

        if (target->unk02 == 0)
        {
            u8 value1 = target->unk01;

            if (value1 < 9)
            {
                if (value1 == 4 && self->unk2fc8 != 0 && self->unk55e == 0 && self->unk545_bits.bit4 == 0)
                {
                    self->unk2fc8 = 0;

                    if (self->unk533 == 0)
                    {
                        self->unk2fcc = 1200.0f;
                        func_002A0720(self, 0xC);
                        self->func_slot84(0x15);
                    }
                    else if (!(self->unk6a8 < 0.5f * self->unk6a4))
                    {
                        self->unk2fcc = 1000.0f;
                        func_002A0720(self, 0xC);
                        self->func_slot84(0x16);
                    }
                }

                float value2fcc = self->unk2fcc;

                if (!(value2fcc <= 0.0f))
                {
                    self->unk2fcc = value2fcc - g_frame_ticks;
                }
            }
        }

        func_0027F800(self);
    }
}

void func_002A1390(void* object0);

void func_00338790(BattleClass165FA0* self)
{
    switch (self->record->character_id)
    {
        case 0x13:
            self->unk2f90 = 0;
            break;
        case 0xC2:
            self->unk2f90 = 1;
            break;
        case 0xC3:
            self->unk2f90 = 2;
            break;
        case 0xC4:
            self->unk2f90 = 3;
            break;
        case 0xC5:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00338840);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, u32 value2);

void func_00338CB0(BattleClass1660F0* self, u8 value, s32 value2)
{
    BattleEffect* target = self->unk2f94.get();

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0.035714287f;
        self->unk2f94.object = 0;
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_00338D70(BattleClass1660F0* self)
{
    switch (self->record->character_id)
    {
        case 6:
            self->unk2f90 = 0;
            break;
        case 0x7A:
            self->unk2f90 = 1;
            break;
        case 0x7B:
            self->unk2f90 = 2;
            break;
        case 0x7C:
            self->unk2f90 = 3;
            break;
        case 0x7D:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00338E20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00339160);

struct Battle339310Object2
{
    u8 unk00[0x1F0];
    u8 unk1f0[120];
    s32 unk268;
    u8 unk26c[0x2F5];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    s32 unkbf8[1];
};

struct Battle339310Object
{
    u8 unk00[0x2];
    u16 unk02;
};

float func_002AEF40(void* object0);

extern u8 D_3E2410[];

void func_00339160(void* object0, void* object1, float value2, float value3);

void func_0027D8A0(void* object0);

void func_00339310(Battle339310Object2* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
        case 0:
            Battle339310Object* target = (Battle339310Object*)(self->unkbf8[self->unk561] + 0x20);

            if (!(func_002AEF40(self->unk1f0) < (float)(u32)target->unk02))
            {
                s32 state = 0;
                float scale = 0.6981317f;

                do
                {
                    func_00339160(self, D_3E2410, scale, 800.0f);
                    state++;
                    scale -= 0.17453292f;
                } while (state < 9);

                resident_sound_play_at((ResidentSound*)g_sound, 530, (ResidentSoundEmitter*)self->unk268, 0, 0, 0x7F, 0x7D0);
                self->unk570++;
            }

            break;
    }

    func_0027D8A0(self);
}

struct Battle339450Object5;

struct Battle339450Object3
{
    u8 unk00[0x1F0];
    u8 unk1f0[120];
    s32 unk268;
    u8 unk26c[0x2F5];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x617];
    Battle339450Object5* unkb88;
    u8 unkb8c[0x6C];
    s32 unkbf8[1];
};

struct Battle339450Object
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle339450Object5
{
    u8 unk00[0x28C];
    void* unk28c;
};

struct Battle339450Object4
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x8];
};

struct Battle339450Object2
{
    u8 unk00[0x2];
    u16 unk02;
};

float func_002AEF40(void* object0);

void func_0027C5C0(void* object0, s32 value1, void* object2, void* object3);

float func_002A2590(void* object0, void* object1, float value2);

extern u8 D_3E2400[];

void func_00339160(void* object0, void* object1, float value2, float value3);

void func_0027D8A0(void* object0);

void func_00339450(Battle339450Object3* self)
{
    Battle339450Object4 data;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
        case 0:
            Battle339450Object* target = (Battle339450Object*)(self->unkbf8[self->unk561] + 0x20);

            if (func_002AEF40(self->unk1f0) < (float)(u32)target->unk02 - 3.0f)
            {
                func_0027C5C0(self, self->unk268, self->unkb88->unk28c, &data);
                data.unk04 = 0;
                func_002A2590(self, &data, 0.05f);
            }
            else
            {
                self->unk570++;
            }

            break;
        case 1:
            Battle339450Object2* target2 = (Battle339450Object2*)(self->unkbf8[self->unk561] + 0x20);

            if (!(func_002AEF40(self->unk1f0) < (float)(u32)target2->unk02))
            {
                func_00339160(self, D_3E2400, 0.0f, 800.0f);
                resident_sound_play_at((ResidentSound*)g_sound, 530, (ResidentSoundEmitter*)self->unk268, 0, 0, 0x7F, 0x7D0);
                self->unk570++;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00339620);

struct Battle339880Object3
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x10];
    float unk64;
    u8 unk68[0x188];
    u8 unk1f0[881];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x107];
    float unk678;
    u8 unk67c[0x57C];
    s32 unkbf8[2282];
    float unk2fa0;
    float unk2fa4;
    float unk2fa8;
    float unk2fac;
    u8 unk2fb0[1];
};

struct Battle339880Object
{
    u8 unk00[0x2];
    u16 unk02;
};

class Battle339880Object2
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

struct Battle339880Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

float func_002AEF40(void* object0);

extern u8 D_3E3C90[];

void func_00338E20(void* object0, s32 value1, void* object2, void* object3);

void func_0027D8A0(void* object0);

void func_00339880(Battle339880Object3* self)
{
    Battle339880Object4 data;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
        case 0:
            Battle339880Object* target = (Battle339880Object*)(self->unkbf8[self->unk561] + 0x20);

            if (!(func_002AEF40(self->unk1f0) < (float)(u32)target->unk02))
            {
                Battle339880Object2* target2 = (Battle339880Object2*)lib_find_named_entry((LibEntryManager*)self->unk50, (char*)D_3E3C90);

                if (target2->unk61 == 0)
                {
                    target2->func_slot60();
                }

                self->unk2fa0 = target2->unk9c;
                self->unk2fa4 = target2->unkac;
                self->unk2fa8 = target2->unkbc;
                self->unk2fac = 1.0f;
                self->unk2fa4 = self->unk64 - 15.0f;
                data.unk00 = 0xBFC90FDB;
                data.unk0c = 1.0f;
                data.unk04 = 0;
                data.unk08 = 0;
                lib_quaternion_from_euler((FieldVec4B*)self->unk2fb0, (float*)&data);
                func_00338E20(self, 0, &self->unk2fa0, self->unk2fb0);
                self->unk678 = 0.0f;
                self->unk570++;
            block_15:
                ;
            }

            break;
        case 1:
        case 2:
            float scale = self->unk678 + g_frame_ticks;
            self->unk678 = scale;

            if (!(scale < 8.0f))
            {
                func_00338E20(self, 0x100, &self->unk2fa0, self->unk2fb0);
                self->unk678 = 0.0f;
                self->unk570++;
                goto block_15;
            }

            break;
    }

    func_0027D8A0(self);
}

void func_002A1390(void* object0);

void func_00339A50(BattleClass166240* self)
{
    switch (self->record->character_id)
    {
        case 5:
            self->unk2f90 = 0;
            break;
        case 0x76:
            self->unk2f90 = 1;
            break;
        case 0x77:
            self->unk2f90 = 2;
            break;
        case 120:
            self->unk2f90 = 3;
            break;
        case 0x79:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_00339B00);

extern u8 D_3E23B0[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

float func_002AEF40(void* object0);

void func_0027D8A0(void* object0);

void func_00339EC0(BattleClass166390* self)
{
    u8 state;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    u8 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            self->unk2fa4.object = (BattleClass170160*)func_0027BF90(self, D_3E23B0, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2fa4.slot, 30.0f);
            self->action_timer = 0.0f;
            state = self->action_step + 1;
            self->action_step = state;
            break;
        case 1:
            float scale = self->action_timer + g_frame_ticks;
            self->action_timer = scale;

            if (!(scale < 15.0f))
            {
                resident_sound_play_at((ResidentSound*)g_sound, 0x209, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 100, 0x1000);
                state = self->action_step + 1;
                self->action_step = state;
                break;
            }

            break;
        case 2:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[0];
            float result = func_002AEF40(&self->part_set);
            u16 value4 = timing->end_frame;
            float scale2 = (float)(u32)value4;

            if (!(result < scale2))
            {
                self->unk2fa4.object = 0;
                state = self->action_step + 1;
                self->action_step = state;
                break;
            }

            break;
    }

    func_0027D8A0(self);
}

u8 func_002AEEA0(void* object0, void* object1);

void func_0027D8A0(void* object0);

void func_0033A040(BattleClass166390* self)
{
    FieldVec4A vector;
    float scale;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    u8 value561 = self->action;

    if (value561 == 6 || value561 == 7)
    {
        u8 value570 = self->action_step;

        switch (value570)
        {
            case 0:
                self->action_step = value570 + 1;
                break;
            case 1:
                func_002AEEA0(&self->part_set, &scale);

                if (!(scale < 2.0f))
                {
                    self->action_step++;
                }
                else if (!(scale < 1.0f))
                {
                    vector.x = 0.0f;
                    vector.z = 20.0f;
                    vector.y = 0.0f;
                    vector.w = 0.0f;
                    vu0_dot_matrix_rows((void*)((s32)self->sound_emitter + 0x90), &vector, &self->unka0);
                }

                break;
        }
    }

    func_0027D8A0(self);
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u32 value1, u8 value2);

void func_0033A1A0(BattleClass166390* self, s32 value, u8 value2)
{
    BattleEffect* target = self->unk2f94.get();

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0.035714287f;
        self->unk2f94.object = 0;
    }

    BattleClass170160* target2 = self->unk2fa4.get();

    if (is_other_object(target2, 0) != 0)
    {
        target2->unk3a9 = 1;
        target2->unk360 = 0.035714287f;
        self->unk2fa4.object = 0;
    }

    func_0028BDB0((void*)self, (u32)value, (u8)value2);
}

void func_002A1390(void* object0);

void func_0033A2D0(BattleClass166390* self)
{
    switch (self->record->character_id)
    {
        case 4:
            self->unk2f90 = 0;
            break;
        case 0x72:
            self->unk2f90 = 1;
            break;
        case 0x73:
            self->unk2f90 = 2;
            break;
        case 0x74:
            self->unk2f90 = 3;
            break;
        case 0x75:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

struct Battle33A380Object : public BattleEnemyActor
{
    u8 unk2f90[0x4];
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    void* unk2fa0;
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);
void func_0027E740(s32 value0, s32 value1, s32 value2);

void func_0033A380(Battle33A380Object* self, s32 value, s32 value2)
{
    if (value == 20)
    {
        if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
        {
            self->unk2f94 = -1;
            self->unk2f98 = -1;
            self->unk2f9c = -1;
            self->unk2fa0 = 0;
        }

        if (is_other_object(self->unk2fa0, 0) != 0)
        {
            return;
        }
    }

    func_0027E740((s32)self, value, value2);
}

struct Battle33A430Object2;

struct Battle33A430Object5
{
    u8 unk00[0x10];
};

struct Battle33A430Object
{
    Battle33A430Object5 unk00[1];
};

struct Battle33A430Object2
{
    u8 unk00[0x28];
    u8 unk28[44];
    u16 unk54;
};

struct Battle33A430Object3
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

float func_002A0720(void* object0, s32 value1);

extern u8 D_3E2360[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

void func_003C82D0(void* object0, s32 value1, u32 value2);

void func_0033A430(BattleClass1664E0* self)
{
    if (D_1B6468->unk68->unk01 <= 4)
    {
        func_002A0720(self, 0);
        self->unk2f94.object = (BattleClass170160*)((void*)func_0027BF90(self, (void*)((s32)((Battle33A430Object*)D_3E2360) + self->unk2f90 * 0x10), 4, &self->position, 0, (s32)self->model, &self->unk2f94.slot, 15.0f));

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
            Battle33A430Object2* target = (Battle33A430Object2*)self->action_data[20];
            Battle33A430Object3* target2 = (Battle33A430Object3*)target->unk28;
            func_003C8390(value2fa0, 8, (float)(u32)target2->unk02, (float)(u32)target2->unk04);
            func_003C82D0(self->unk2f94.object, 1, target->unk54);
        }
    }
}

struct Battle33A590Object4
{
    u8 unk00[0x10];
};

struct Battle33A590Object
{
    Battle33A590Object4 unk00[1];
};

extern u8 D_3E2310[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

float func_002AEF40(void* object0);

void func_0027D8A0(void* object0);

void func_0033A590(BattleClass1664E0* self)
{
    u8 state;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    u8 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            self->unk2fa4.object = (BattleClass170160*)func_0027BF90(self, (void*)((s32)((Battle33A590Object*)D_3E2310) + self->unk2f90 * 0x10), 4, &self->position, &self->rotation, (s32)self->model, &self->unk2fa4.slot, 15.0f);
            state = self->action_step + 1;
            self->action_step = state;
            break;
        case 1:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[0];
            float result = func_002AEF40(&self->part_set);
            u16 value2 = timing->start_frame;
            float scale = (float)(u32)value2;

            if (!(result < scale))
            {
                self->unk2fa4.object = 0;
                resident_sound_play_at((ResidentSound*)g_sound, 0x207, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 90, 0);
                resident_sound_play_at((ResidentSound*)g_sound, 0x20C, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 60, 0);
                state = self->action_step + 1;
                self->action_step = state;
                break;
            }

            break;
    }

    func_0027D8A0(self);
}

struct Battle33A700Object5
{
    u8 unk00[0x10];
};

struct Battle33A700Object
{
    Battle33A700Object5 unk00[1];
};

extern u8 D_3E22C0[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

float func_002AEF40(void* object0);

void func_0027D8A0(void* object0);

void func_0033A700(BattleClass1664E0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    u8 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            self->unk2fa4.object = (BattleClass170160*)func_0027BF90(self, (void*)((s32)((Battle33A700Object*)D_3E22C0) + self->unk2f90 * 0x10), 4, &self->position, &self->rotation, (s32)self->model, &self->unk2fa4.slot, 15.0f);
            self->action_step++;
            break;
        case 1:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[0];
            float result = func_002AEF40(&self->part_set);
            u16 value2 = timing->start_frame;
            float scale = (float)(u32)value2;

            if (!(result < scale))
            {
                self->unk2fb4 = resident_sound_play_at((ResidentSound*)g_sound, 0x1EC, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 100, 0xBB8);
                self->action_step++;
            }

            break;
        case 2:
            BattleActionTiming* timing2 = &self->action_data[self->action]->timings[0];
            float result2 = func_002AEF40(&self->part_set);
            u16 value4 = timing2->end_frame;
            float scale2 = (float)(u32)value4;

            if (!(result2 < scale2))
            {
                s32 value2fb4 = self->unk2fb4;

                if (value2fb4 >= 0)
                {
                    resident_sound_stop((ResidentSound*)g_sound, value2fb4, 20);
                    self->unk2fb4 = -1;
                }

                self->action_step++;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_0033A8E0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0033AAD0(BattleClass1664E0* self)
{
    BattleClass170160* target = self->unk2fa4.get();

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0.25f;
        self->unk2fa4.object = 0;
    }

    s32 value2fb4 = self->unk2fb4;

    if (value2fb4 >= 0)
    {
        resident_sound_stop((ResidentSound*)g_sound, value2fb4, 10);
        self->unk2fb4 = -1;
    }
}

void func_002A1390(void* object0);

void func_0033AB80(BattleClass1664E0* self)
{
    switch (self->record->character_id)
    {
        case 0x58:
            self->unk2f90 = 0;
            break;
        case 490:
            self->unk2f90 = 1;
            break;
        case 0x1EB:
            self->unk2f90 = 2;
            break;
        case 0x1EC:
            self->unk2f90 = 3;
            break;
        case 0x1ED:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_0033AC30);

void func_002ABCA0(void* object0);

float func_002AEF40(void* object0);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_0033B0A0(BattleClass166630* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    u8 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            func_002ABCA0(self);
            self->unk541_bits.bit6 = 1;
            self->unk542_bits.bit0 = 1;
            self->unk542_bits.bit1 = 1;
            self->unk734 = 30.0f;
            self->unk738 = 105.0f;
            self->unk5c0 = (void*)0x20;
            self->unk5c4 = 0;
            self->action_step++;
            break;
        case 1:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[0];
            float result = func_002AEF40(&self->part_set);
            u16 value4 = timing->end_frame;
            float scale = (float)(u32)value4;

            if (!(result < scale))
            {
                self->unk734 = 100.0f;
                *(s32*)&self->unk738 = 0;
                self->unk5c0 = (void*)0x20;
                self->unk5c4 = 0;
                self->action_step++;
            }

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_0033B250);

struct Battle33B9F0ObjectBits546
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

class Battle33B9F0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, s32 value1, s32 value2, float value3);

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

    u8 unk04[0x1EC];
    u8 unk1f0[854];
    union
    {
        u8 unk546;
        Battle33B9F0ObjectBits546 unk546_bits;
    };
    u8 unk547[0x16D];
    float unk6b4;
    u8 unk6b8[0x4D0];
    s32 unkb88;
    u8 unkb8c[0x2408];
    s32 unk2f94;
    u8 unk2f98[0x40];
    s32 unk2fd8;
    u8 unk2fdc[0xC];
    u8 unk2fe8;
};

float func_002A0720(void* object0, s32 value1);

s32 func_002AEF10(void* object0);

void func_0027F800(void* object0);

void func_0033B9F0(Battle33B9F0Object* self)
{
    if (self->unk2f94 == 1)
    {
        self->unkb88 = self->unk2fd8;
        self->func_slot84(0);
        func_002A0720(self, 5);
        self->func_slot128();

        if (self->unk6b4 < 40.0f)
        {
            self->unk6b4 = 40.0f;
            self->unk546_bits.bit1 = 0;
        }

        self->unk2f94 = 2;
    }

    if (self->unk2fe8 != 0 && func_002AEF10(self->unk1f0) != 0)
    {
        self->func_slot20(0, 1, 0, 0.0f);
    }

    func_0027F800(self);
}

void func_002A06A0(void* object0, s32 value1, s32 value2, s32 value3, float value4);

void func_0033BAE0(BattleClass166630* self, s32 value, s32 value2, s32 value3, float amount)
{
    s32 state = value;
    s32 state2 = value2;
    u8 state3 = 0;

    if (state == 0 && self->unk2fe8 == 0)
    {
        if (battle_random_fraction() <= 0.3f)
        {
            state = 0x12;
            state2 = 0;
            state3 = 1;
        }
    }

    func_002A06A0(self, state, state2, value3, amount);
    self->unk2fe8 = state3;
}

/** Store the word at receiver offset 0x2FDC. */
void func_0033BBC0(BattleClass166630* self, u32 value)
{
    self->unk2fdc = value;
}

struct Battle33BBD0Object : public BattleEnemyActor
{
    u8 unk2f90[0x4];
    s32 unk2f94;
    u8 unk2f98[0x40];
    s32 unk2fd8;
};

void func_0028BEC0(void* object0, void* object1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6);

void func_0033BBD0(Battle33BBD0Object* self, void* object, s32 value, s32 value2, s32 value3, s32 value4, s32 value5)
{
    if (value3 > 0 || value4 > 0)
    {
        if (value5 != 0 && (resident_next_random_word() & 0xFF) <= 0x4F)
        {
            self->unk2fd8 = (s32)object;
            self->unk2f94 = 1;
        }
    }

    func_0028BEC0(self, object, value, value2, value3, value4, value5);
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_0033BCA0(BattleClass166630* self, u8 value, u8 value2)
{
    s32 state = value2;

    if (state == 0xD || state == 5)
    {
        self->unk541_bits.bit6 = 0;
        self->unk542_bits.bit0 = 0;
        self->unk542_bits.bit1 = 0;
    }

    for (s32 i = 0; i < 3; i++)
    {
        if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f98[i].pool, self->unk2f98[i].slot, self->unk2f98[i].serial) == 0)
        {
            self->unk2f98[i].slot = -1;
            self->unk2f98[i].serial = -1;
            self->unk2f98[i].pool = -1;
            self->unk2f98[i].object = 0;
        }

        BattleEffect* target = self->unk2f98[i].object;

        if (is_other_object(target, 0) != 0)
        {
            target->unk3a9 = 1;
            target->unk360 = 0.035714287f;
            self->unk2f98[i].object = 0;
        }
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fc8.pool, self->unk2fc8.slot, self->unk2fc8.serial) == 0)
    {
        self->unk2fc8.slot = -1;
        self->unk2fc8.serial = -1;
        self->unk2fc8.pool = -1;
        self->unk2fc8.object = 0;
    }

    BattleClass170160* target2 = self->unk2fc8.object;

    if (is_other_object(target2, 0) != 0)
    {
        target2->unk3a9 = 1;
        target2->unk360 = 0.33333334f;
        self->unk2fc8.object = 0;
    }

    for (s32 j = 0; j < 2; j++)
    {
        s32 value2fe0 = self->unk2fe0[j];

        if (value2fe0 >= 0)
        {
            resident_sound_stop((ResidentSound*)g_sound, value2fe0, 10);
            self->unk2fe0[j] = -1;
        }
    }

    func_0028BDB0(self, value, value2);
    self->unk2fe8 = 0;
}

void func_002A1390(void* object0);

void func_0033BE90(BattleClass166630* self)
{
    switch (self->record->character_id)
    {
        case 60:
            self->unk2f90 = 0;
            break;
        case 0x17A:
            self->unk2f90 = 1;
            break;
        case 0x17B:
            self->unk2f90 = 2;
            break;
        case 380:
            self->unk2f90 = 3;
            break;
        case 0x17D:
            self->unk2f90 = 4;
            break;
        case 0x25C:
        case 0x261:
            self->unk2f90 = 5;
            break;
    }

    func_002A1390(self);
}

struct Battle33BF60Object : public BattleEnemyActor
{
    u8 unk2f90[0x14];
    s32 unk2fa4;
    s32 unk2fa8;
    s32 unk2fac;
    void* unk2fb0;
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);
void func_0027E740(s32 value0, s32 value1, s32 value2);

void func_0033BF60(Battle33BF60Object* self, s32 value, s32 value2)
{
    if (value == 0x13)
    {
        if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fac, self->unk2fa4, self->unk2fa8) == 0)
        {
            self->unk2fa4 = -1;
            self->unk2fa8 = -1;
            self->unk2fac = -1;
            self->unk2fb0 = 0;
        }

        if (is_other_object(self->unk2fb0, 0) != 0)
        {
            return;
        }
    }

    func_0027E740((s32)self, value, value2);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_0033C010);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_0033C360);

struct Battle33C660Object;

struct Battle33C660Object2Bits545
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle33C660Object2
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0xC];
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[120];
    s32 unk268;
    u8 unk26c[0x2D9];
    union
    {
        u8 unk545;
        Battle33C660Object2Bits545 unk545_bits;
    };
    u8 unk546[0x2A];
    u8 unk570;
    u8 unk571[0x2A23];
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    Battle33C660Object* unk2fa0;
};

struct Battle33C660Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x2E8];
    s32 unk33c;
    u8 unk340[0x6A];
    s8 unk3aa;
};

extern u8 D_3E2220[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E3860[];

void func_002ABCA0(void* object0);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_0033C660(Battle33C660Object2* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
        case 0:
            self->unk2fa0 = (Battle33C660Object*)func_0027BF90(self, D_3E2220, 4, self->unk60, self->unk90, self->unk50, &self->unk2f94, 30.0f);

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
            {
                self->unk2f94 = -1;
                self->unk2f98 = -1;
                self->unk2f9c = -1;
                self->unk2fa0 = 0;
            }

            Battle33C660Object* target = self->unk2fa0;

            if (is_other_object(target, 0) != 0)
            {
                target->unk3aa = 1;
                target->unk33c = (s32)lib_find_named_entry((LibEntryManager*)target->unk50, (char*)D_3E3860);
            }

            resident_sound_play_at((ResidentSound*)g_sound, 0x1EF, (ResidentSoundEmitter*)self->unk268, 0, 0, 0x7F, 0);
            func_002ABCA0(self);
            self->unk570++;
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_0033C7F0);

struct Battle33CC30Object2;

struct Battle33CC30Object2
{
    u8 unk00[0x58];
    s32 unk58;
    u8 unk5c[0x194];
    u8 unk1f0[1];
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

u8 func_00291010(void* object0);

u8 func_002AEEA0(void* object0, void* object1);

void func_002AAA10(void* object0);

void func_0027F800(void* object0);

void func_0033CC30(BattleClass166780* self)
{
    float scale;

    if (self->unk544_bits.bit5 != 0)
    {
        if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa4.pool, self->unk2fa4.slot, self->unk2fa4.serial) == 0)
        {
            self->unk2fa4.slot = -1;
            self->unk2fa4.serial = -1;
            self->unk2fa4.pool = -1;
            self->unk2fa4.object = 0;
        }

        if (is_other_object((Battle33CC30Object2*)self->unk2fa4.object, 0) != 0 && !func_00291010((void*)self->unk2fb4))
        {
            func_002AEEA0(((Battle33CC30Object2*)(Battle33CC30Object2*)self->unk2fa4.object)->unk1f0, &scale);

            if (!(scale < 2.0f))
            {
                resident_sound_play_at((ResidentSound*)g_sound, 0x1E2, (ResidentSoundEmitter*)((Battle33CC30Object2*)(Battle33CC30Object2*)self->unk2fa4.object)->unk58, 0, 0, 0x7F, 0);
                self->unk2fa4.object = 0;
            }
            else
            {
                func_002AAA10((void*)self->unk2fb4);
            }
        }

        func_0027F800(self);
    }
}

struct Battle33CD40Object;
struct Battle33CD40Object2;

struct Battle33CD40Object3 : public BattleEnemyActor
{
    u8 unk2f90[0x14];
    s32 unk2fa4;
    s32 unk2fa8;
    s32 unk2fac;
    Battle33CD40Object2* unk2fb0;
    Battle33CD40Object* unk2fb4;
};

struct Battle33CD40Object
{
    u8 unk00[0x60];
    u8 unk60[1];
};

struct Battle33CD40Object2
{
    u8 unk00[0x58];
    s32 unk58;
};

u8 func_00290B90(void* object0);
extern u8 D_3E2278[];
s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);
u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);
void func_002AE510(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

void func_0033CD40(Battle33CD40Object3* self, Battle33CD40Object* object, s32 value, s32 value2, s32 value3, s32 value4, u8 value5)
{
    if (value == 1 && value2 == 0x13 && !(func_00290B90(object) & 0xFF) && value5 == 0 && (value3 != 0 || value4 != 0))
    {
        self->unk2fb0 = (Battle33CD40Object2*)func_0027BD10(self, D_3E2278, object->unk60, 0, 0, &self->unk2fa4, 0.0f);
        self->unk2fb4 = object;

        if (!(func_00243D50(D_1B6468->unk18->unkb4, self->unk2fac, self->unk2fa4, self->unk2fa8) & 0xFF))
        {
            self->unk2fa4 = -1;
            self->unk2fa8 = -1;
            self->unk2fac = -1;
            self->unk2fb0 = 0;
        }

        Battle33CD40Object2* target = self->unk2fb0;

        if (is_other_object(target, 0) != 0)
        {
            func_002AE510(target, 1, 1, 1, 0);
            resident_sound_play_at((ResidentSound*)g_sound, 0x1CF, (ResidentSoundEmitter*)self->unk2fb0->unk58, 0, 0, 0x7F, 0);
        }
    }
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u32 value1, s32 value2);

void func_0033CE90(BattleClass166780* self, s32 value, s32 value2)
{
    BattleClass170160* target = self->unk2f94.get();

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0.25f;
        self->unk2f94.object = 0;
    }

    func_0028BDB0((void*)self, (u32)value, (s32)value2);
}

void func_002A1390(void* object0);

void func_0033CF50(BattleClass166780* self)
{
    switch (self->record->character_id)
    {
        case 0x200:
            self->unk2f90 = 0;
            break;
        case 0x238:
            self->unk2f90 = 1;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_0033CFB0);

class Battle33D180Object3;

struct Battle33D180Object4
{
    u8 unk00[0x1F0];
    u8 unk1f0[120];
    Battle33D180Object3* unk268;
    u8 unk26c[0x20];
    s32 unk28c;
    u8 unk290[0x2D1];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    s32 unkbf8[1];
};

struct Battle33D180Object
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle33D180Object2
{
    u8 unk00[0x4];
    u16 unk04;
};

class Battle33D180Object3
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

struct Battle33D180Object5
{
    s32 unk00;
    float unk04;
    float unk08;
    s32 unk0c;
};

struct Battle33D180Object6
{
    u8 unk00[0x10];
};

float func_002AEF40(void* object0);
extern u8 D_3E21D0[];
s32 func_0027B490(void* object0, void* object1, void* object2, void* object3, void* object4, void* object5, float value6);
void func_0033CFB0(void* object0, void* object1, s32 value2, float value3);
void func_0027D8A0(void* object0);

void func_0033D180(Battle33D180Object4* self)
{
    FieldVec4A vector;
    Battle33D180Object5 data;
    Battle33D180Object6 data2;
    FieldVec4A vector2;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
        case 0:
            Battle33D180Object* target = (Battle33D180Object*)(self->unkbf8[self->unk561] + 40);

            if (!(func_002AEF40(self->unk1f0) < (float)(u32)target->unk02))
            {
                resident_sound_play_at((ResidentSound*)g_sound, 0x1A2, (ResidentSoundEmitter*)self->unk28c, 0, 0, 0x7F, -0x2000);
                self->unk570++;
            }

            break;
        case 1:
            Battle33D180Object2* target2 = (Battle33D180Object2*)(self->unkbf8[self->unk561] + 40);

            if (!(func_002AEF40(self->unk1f0) < (float)(u32)target2->unk04))
            {
                self->unk570++;
                Battle33D180Object3* target3 = self->unk268;

                if (target3->unk61 == 0)
                {
                    target3->func_slot60();
                }

                vector.x = target3->unk9c;
                vector.y = target3->unkac;
                vector.z = target3->unkbc;
                vector.w = 1.0f;
                clear_vector((LibVector4*)&vector2);
                vector2.w = 1.0f;
                vector2.x = 1.5707964f;
                lib_quaternion_from_euler((FieldVec4B*)&data2, (float*)&vector2);
                data.unk04 = 2.0f;
                data.unk08 = 15.0f;
                data.unk00 = 0;
                data.unk0c = 0;
                func_0027B490(self, D_3E21D0, &vector, &data2, &data, 0, 8.0f);
                func_0033CFB0(self, &vector, 0, 80.0f);
                resident_sound_play_at((ResidentSound*)g_sound, 0x20C, (ResidentSoundEmitter*)target3, 0, 0, 0x7F, 0);
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_0033D3C0);

class Battle33D5D0Object3;

struct Battle33D5D0Object4
{
    u8 unk00[0x1F0];
    u8 unk1f0[120];
    Battle33D5D0Object3* unk268;
    u8 unk26c[0x20];
    s32 unk28c;
    u8 unk290[0x2D1];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    s32 unkbf8[1];
};

struct Battle33D5D0Object
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle33D5D0Object2
{
    u8 unk00[0x4];
    u16 unk04;
};

class Battle33D5D0Object3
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

void func_0033CFB0(void* object0, void* object1, s32 value2, float value3);

void func_0027D8A0(void* object0);

void func_0033D5D0(Battle33D5D0Object4* self)
{
    FieldVec4A vector;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk570 = 100;
    }

    u8 value570 = self->unk570;

    switch (value570)
    {
        case 0:
            Battle33D5D0Object* target = (Battle33D5D0Object*)(self->unkbf8[self->unk561] + 0x20);
            float result = func_002AEF40(self->unk1f0);
            u16 value2 = target->unk02;
            float scale = (float)(u32)value2;

            if (!(result < scale))
            {
                resident_sound_play_at((ResidentSound*)g_sound, 0x1A2, (ResidentSoundEmitter*)self->unk28c, 0, 0, 0x7F, -0x2710);
                self->unk570++;
            }

            break;
        case 1:
            Battle33D5D0Object2* target2 = (Battle33D5D0Object2*)(self->unkbf8[self->unk561] + 0x20);
            float result2 = func_002AEF40(self->unk1f0);
            u16 value4 = target2->unk04;
            float scale2 = (float)(u32)value4;

            if (!(result2 < scale2))
            {
                Battle33D5D0Object3* target3 = self->unk268;

                if (target3->unk61 == 0)
                {
                    target3->func_slot60();
                }

                vector.x = target3->unk9c;
                vector.y = target3->unkac;
                vector.z = target3->unkbc;
                vector.w = 1.0f;
                func_0033CFB0(self, &vector, 1, 40.0f);
                self->unk570++;
            }

            break;
    }

    func_0027D8A0(self);
}

void func_002A1390(void* object0);

void func_0033D790(BattleClass1668D0* self)
{
    switch (self->record->character_id)
    {
        case 100:
            self->unk2f90 = 0;
            break;
        case 0x14E:
            self->unk2f90 = 1;
            break;
        case 0x14F:
            self->unk2f90 = 2;
            break;
        case 0x150:
            self->unk2f90 = 3;
            break;
        case 0x151:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E21C0[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

extern u8 D_3E3A50[];

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

s32 func_002AEF10(void* object0);

void func_0027D3D0(void* object0);

void func_0033D840(BattleClass166A20* self)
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
            self->unk2f94.object = (BattleClass170160*)((BattleClass170160*)func_0027BF90(self, D_3E21C0, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2f94.slot, 20.0f));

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
                target2->unk33c = lib_find_named_entry((LibEntryManager*)target2->model, (char*)D_3E3A50);
                BattleClass170160* target3 = self->unk2f94.object;
                func_003B3060(target3, (void*)func_001F24C0(&self->unkcc0, 0x1D), 0);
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

    func_0027D3D0(self);
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E21B0[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_0033DA00(BattleClass166A20* self)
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
            self->unk2f94.object = (BattleClass170160*)((BattleClass170160*)func_0027BF90(self, D_3E21B0, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2f94.slot, 20.0f));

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
                BattleActionTiming* timing = &self->action_data[self->action]->timings[1];
                s32 value2 = timing->start_frame;
                float scale = (float)(u32)value2;
                s32 value4 = timing->end_frame;
                float scale2 = (float)(u32)value4;
                func_003C8390(target2, 4, scale, scale2);
                BattleClass170160* target3 = self->unk2f94.object;
                func_003B3060(target3, (void*)func_001F24C0(&self->unkcc0, 0x1C), 0);
            }

            self->action_step++;
            break;
        default:
            if (func_002AEF10(&self->part_set) != 0)
            {
                self->unk2f94.object = 0;
            }

            break;
    }

    func_0027D8A0(self);
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E21A0[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

extern u8 D_3E3A50[];

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_0033DC20(BattleClass166A20* self)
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

    if (self->action == 6)
    {
        switch (self->action_step)
        {
            case 0:
                self->unk2f94.object = (BattleClass170160*)((BattleClass170160*)func_0027BF90(self, D_3E21A0, 4, &self->position, &self->rotation, 0, &self->unk2f94.slot, 20.0f));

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
                    target2->unk33c = lib_find_named_entry((LibEntryManager*)target2->model, (char*)D_3E3A50);
                    BattleClass170160* target3 = self->unk2f94.object;
                    func_003B3060(target3, (void*)func_001F24C0(&self->unkcc0, 0x1B), 0);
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
    }

    func_0027D8A0(self);
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, s32 value1, u8 value2);

void func_0033DDF0(BattleClass166A20* self, s32 value, u8 value2)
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

void func_0033DEB0(BattleClass166A20* self)
{
    switch (self->record->character_id)
    {
        case 0x48:
            self->unk2f90 = 0;
            break;
        case 0x1AA:
            self->unk2f90 = 1;
            break;
        case 0x1AB:
            self->unk2f90 = 2;
            break;
        case 0x1AC:
            self->unk2f90 = 3;
            break;
        case 0x1AD:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_0033DF60);

extern u8 D_3E2160[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_0033E7C0(BattleClass166B70* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    if (self->action == 6)
    {
        switch (self->action_step)
        {
            case 0:
                self->unk2f94.object = (BattleClass170160*)func_0027BF90(self, D_3E2160, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2f94.slot, 20.0f);
                self->action_step++;
                break;
            default:
                if (!!func_002AEF10((void*)((s32)self + 0x1F0)))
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

void func_0033E890(BattleClass166B70* self, u8 value, s32 value2)
{
    for (s32 i = 0; i < 4; i++)
    {
        BattleEffect* target = self->unk2fa4[i].get();

        if (is_other_object(target, 0) != 0)
        {
            target->unk3a9 = 1;
            target->unk360 = 0.035714287f;
            self->unk2fa4[i].object = 0;
            self->unk2fe4[i] = 0;
        }
    }

    BattleClass170160* target2 = self->unk2f94.get();

    if (is_other_object(target2, 0) != 0)
    {
        target2->unk3a9 = 1;
        target2->unk360 = 0.035714287f;
        self->unk2f94.object = 0;
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_0033EA00(BattleClass166B70* self)
{
    switch (self->record->character_id)
    {
        case 0x41:
            self->unk2f90 = 0;
            break;
        case 0x18E:
            self->unk2f90 = 1;
            break;
        case 0x18F:
            self->unk2f90 = 2;
            break;
        case 400:
            self->unk2f90 = 3;
            break;
        case 0x191:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_0033EAB0);

/** @brief Destroy the object. */
BattleClass161E60::~BattleClass161E60()
{
}

extern u8 D_3E2140[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

void func_0027D8A0(void* object0);

void func_0033EED0(BattleClass166CC0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk2f9c.object = 0;
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->unk2f9c.object = (BattleClass170160*)func_0027BF90(self, D_3E2140, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2f9c.slot, 15.0f);

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f9c.pool, self->unk2f9c.slot, self->unk2f9c.serial) == 0)
            {
                self->unk2f9c.slot = -1;
                self->unk2f9c.serial = -1;
                self->unk2f9c.pool = -1;
                self->unk2f9c.object = 0;
            }

            void* value2fa8 = (void*)(s32)self->unk2f9c.object;

            if (is_other_object(value2fa8, 0) != 0)
            {
                func_003B3060(value2fa8, (void*)func_001F24C0(&self->unkcc0, 0x21), 0);
            }

            self->action_step++;
            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_0033F000);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_0033F3F0);

class Battle33F660Object;

class Battle33F660Object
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

struct Battle33F660Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleClass166CC0* unk124;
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

void func_0033F660(BattleClass166CC0* self)
{
    Battle33F660Object5 data;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        Battle33F660Object* target = (Battle33F660Object*)self->unk2f94;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2f94 = 0;
        }

        self->action_step = 100;
    }

    u8 value561 = self->action;

    if (value561 == 6)
    {
        u8 value570 = self->action_step;

        switch (value570)
        {
            case 0:
                BattleActionTiming* timing = &self->action_data[value561]->timings[0];
                float result = func_002AEF40(&self->part_set);
                u16 value2 = timing->start_frame;
                float scale = (float)(u32)value2;

                if (!(result < scale))
                {
                    s32 value268 = (s32)self->unk268;
                    void* state = &self->unkcc0;
                    memcpy_guess((s32)&data, func_001F24C0(state, 30), 0x160);
                    data.unkb8 = func_001F24C0(state, 0x1B);
                    data.unk124 = self;
                    data.unk128 = 1;
                    data.unk12c = self->action;
                    Battle33F660Object* target3 = (Battle33F660Object*)func_003B62B0(self, &data, value268, 2, 1, 300.0f);

                    if (target3 != 0)
                    {
                        func_003B6630(target3, (void*)func_001F24C0(state, 0x20));
                    }

                    self->unk2f94 = target3;
                    self->action_step++;
                }

                break;
            case 1:
                BattleActionTiming* timing2 = &self->action_data[value561]->timings[0];
                float result2 = func_002AEF40(&self->part_set);
                u16 value4 = timing2->end_frame;
                float scale2 = (float)(u32)value4;

                if (!(result2 < scale2))
                {
                    Battle33F660Object* target2 = (Battle33F660Object*)self->unk2f94;

                    if (target2 != 0)
                    {
                        target2->func_slot28();
                        self->unk2f94 = 0;
                    }

                    self->action_step++;
                }

                break;
        }
    }

    func_0027D8A0(self);
}

class Battle33F880Object;
struct Battle33F880Object2;
struct Battle33F880Object3;

struct Battle33F880Object4 : public BattleEnemyActor
{
    u8 unk2f90[0x4];
    Battle33F880Object* unk2f94[2];
    s32 unk2f9c;
    s32 unk2fa0;
    s32 unk2fa4;
    Battle33F880Object3* unk2fa8;
    s32 unk2fac;
    s32 unk2fb0;
    s32 unk2fb4;
    Battle33F880Object2* unk2fb8;
};

class Battle33F880Object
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

struct Battle33F880Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle33F880Object3
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_0033F880(Battle33F880Object4* self, u8 value, u8 value2)
{
    for (s32 i = 0; i < 2; i++)
    {
        Battle33F880Object* target = self->unk2f94[i];

        if (target != 0)
        {
            target->func_slot28();
            self->unk2f94[i] = 0;
        }
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fb4, self->unk2fac, self->unk2fb0) == 0)
    {
        self->unk2fac = -1;
        self->unk2fb0 = -1;
        self->unk2fb4 = -1;
        self->unk2fb8 = 0;
    }

    Battle33F880Object2* target2 = self->unk2fb8;

    if (is_other_object(target2, 0) != 0)
    {
        target2->unk3a9 = 1;
        target2->unk360 = 0x3D124925;
        self->unk2fb8 = 0;
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa4, self->unk2f9c, self->unk2fa0) == 0)
    {
        self->unk2f9c = -1;
        self->unk2fa0 = -1;
        self->unk2fa4 = -1;
        self->unk2fa8 = 0;
    }

    Battle33F880Object3* target3 = self->unk2fa8;

    if (is_other_object(target3, 0) != 0)
    {
        target3->unk3a9 = 1;
        target3->unk360 = 0x3D124925;
        self->unk2fa8 = 0;
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_0033F9F0(BattleClass166CC0* self)
{
    switch (self->record->character_id)
    {
        case 0x39:
            self->unk2f90 = 0;
            break;
        case 0x16E:
            self->unk2f90 = 1;
            break;
        case 0x16F:
            self->unk2f90 = 2;
            break;
        case 0x170:
            self->unk2f90 = 3;
            break;
        case 0x171:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_0033FAA0);

struct Battle33FC10Object;

struct Battle33FC10Object
{
    u8 unk00[0x58];
    s32 unk58;
};

float func_002AEF40(void* object0);

extern u8 D_3E2120[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0027D8A0(void* object0);

void func_0033FC10(BattleClass166E10* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk2f94.object = 0;
        self->unk2fa4.object = 0;
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->unk2fc0 = self->position;
            self->action_step++;
            break;
        case 1:
            if (!(func_002AEF40(&self->part_set) < 25.0f))
            {
                self->unk2f94.object = (BattleClass170160*)func_0027BF90(self, D_3E2120, 4, &self->unk2fc0, &self->rotation, 0, &self->unk2f94.slot, 60.0f);

                Battle33FC10Object* target = (Battle33FC10Object*)self->unk2f94.get();

                if (is_other_object(target, 0) != 0)
                {
                    resident_sound_play_at((ResidentSound*)g_sound, 520, (ResidentSoundEmitter*)target->unk58, 0, 0, 100, 0);
                    resident_sound_play_at((ResidentSound*)g_sound, 0x20E, (ResidentSoundEmitter*)((Battle33FC10Object*)(Battle33FC10Object*)self->unk2f94.object)->unk58, 0, 0, 0x7F, 0);
                }

                self->action_step++;
            }

            break;
    }

    func_0027D8A0(self);
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_0033FD90(BattleClass166E10* self, u8 value, u8 value2)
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

void func_0033FEC0(BattleClass166E10* self)
{
    switch (self->record->character_id)
    {
        case 0x31:
            self->unk2f90 = 0;
            break;
        case 0x146:
            self->unk2f90 = 1;
            break;
        case 0x147:
            self->unk2f90 = 2;
            break;
        case 0x148:
            self->unk2f90 = 3;
            break;
        case 0x149:
            self->unk2f90 = 4;
            break;
    }

    self->unk2f94.object = 0;
    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00330240", func_0033FF70);
