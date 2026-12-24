#include "include_asm.h"
#include "overlays/3454-00/text_0027E060.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/3454-00/battle_objects.h"

s32 func_00291A40(void* object);

float func_002A0720(void* object0, s32 value1);

struct Obj27E060
{
    u8 unk000[0x561];
    u8 unk561;
    u8 unk562[0x27DE];
    float unk2D40[36];
    u8 unk2DD0[4];
    float unk2DD4;
    u8 unk2DD8[0x30];
    u32 unk2E08;
    u8 unk2E0C[0xC];
    u8 unk2E18;
    u8 unk2E19;
    u8 unk2E1A;
    u8 unk2E1B;
    u8 unk2E1C;
    u8 unk2E1D[3];
    u8 unk2E20;
    u8 unk2E21[0x27];
    float unk2E48[36];
    u8 unk2ED8[4];
    float unk2EDC;
    u8 unk2EE0[0x30];
    u8 unk2F10;
    u8 unk2F11;
    u8 unk2F12;
    u8 unk2F13[3];
    u8 unk2F16;
    u8 unk2F17[0x45];
    u32 unk2F5C;
};

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_0027E060);

float func_002A0720(void* object0, s32 value1);

struct Battle234420Object;

void func_00234420(Battle234420Object* self, s32 value);

void func_0027E250(BattleEnemyActor* self)
{
    u8 state2;
    u8 value55f = self->unk55f;

    switch (value55f)
    {
        case 5:
            func_002A0720(self, 5);
            u8 value543 = self->unk543;
            self->unk543_bits.bit4 = 0;
            self->func_slot128(value543);
            return;
        case 0xC:
            func_002A0720(self, 0xC);
            u8 value5433 = self->unk543;
            self->unk543_bits.bit4 = 0;
            self->func_slot12C(1, value5433);
            return;
        case 0xD:
            func_002A0720(self, 0xD);
            u8 value5432 = self->unk543;
            self->unk543_bits.bit4 = 0;
            self->func_slot130(value5432);
            return;
        default:
            if (self->unk543_bits.bit4 == 0 && value55f == 0 && ((state2 = self->unk55e , state2 == 0xD) || state2 == 5 || state2 == 0xC))
            {
                s16 state = self->record->character_id;

                if (state != 0x1FA && state != 0x235)
                {
                    void* valuef0 = D_1B6468->unk68->unkf0;

                    if (valuef0 != 0)
                    {
                        func_00234420((Battle234420Object*)valuef0, (s32)self);
                    }
                }
            }

            func_002A0720(self, self->unk55f);
            return;
    }
}

void func_0027E3E0(void* object)
{
    if (func_00291A40(object))
    {
        func_002A0720(object, 0);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_0027E420);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_0027E740);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_0027E9A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_0027EAF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_0027EF40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_0027F2D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_0027F800);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_0027FE90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_00280070);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_00280310);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_00281180);

struct Battle2817A0Object;

struct Battle2817A0Object3
{
    s32 unk00;
    Battle2817A0Object* unk04;
};

struct Battle2817A0Object2
{
    u8 unk00[0xB44];
    Battle2817A0Object3 unkb44[1];
};

struct Battle2817A0Object4
{
    void* unk00;
    u8 unk04[0x8];
    void* unk0c;
    void* unk10;
    void* unk14;
    u8 unk18[0x8];
};

struct Battle2817A0Object
{
    u8 unk00[0x8];
    Battle2817A0Object4 unk08[1];
};

void operator delete[](void* object);

void func_002817A0(Battle2817A0Object2* self)
{
    for (s32 j = 0; j < 8; j++)
    {
        Battle2817A0Object* target = self->unkb44[j].unk04;

        if (target != 0)
        {
            s32 valueb44 = self->unkb44[j].unk00;

            for (s32 i = 0; i < valueb44; i++)
            {
                operator delete[](target->unk08[i].unk00);
                target->unk08[i].unk00 = 0;
                operator delete[](target->unk08[i].unk0c);
                target->unk08[i].unk0c = 0;
                operator delete[](target->unk08[i].unk10);
                target->unk08[i].unk10 = 0;
                operator delete[](target->unk08[i].unk14);
                target->unk08[i].unk14 = 0;
            }

            operator delete[](self->unkb44[j].unk04);
            self->unkb44[j].unk04 = 0;
        }

        self->unkb44[j].unk00 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_00281870);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_00281D40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_00282100);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_002822A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_00282A00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_002837D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_00284220);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_00285480);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_00286650);

void func_00286910(Obj27E060* object, u8 first_code, u8 second_code)
{
    if ((u32)(second_code - 1) <= 1 || second_code == 3)
    {
        object->unk2E18 = 0;
    }

    if (second_code >= 5 && first_code == 0)
    {
        object->unk2E1A = 0;
        object->unk2E20 = 0;
        object->unk2E1C = 0;
    }

    if (first_code == 5 || first_code == 10 || first_code == 12 || first_code == 13)
    {
        object->unk2DD4 = 0.0f;
    }

    if (first_code == 6 || first_code == 7)
    {
        object->unk2E1A = 0;
        object->unk2E1C = 0;
    }
}

void func_002869C0(Obj27E060* object, u32 unused, s32 enabled)
{
    if (enabled)
    {
        s32 index = object->unk561;

        if (index >= 0 && index < 36)
        {
            float previous = object->unk2D40[index];
            float value = object->unk2DD4;

            if (!(previous <= value) || previous == 0.0f)
            {
                object->unk2D40[index] = value;
            }
        }
    }

    object->unk2E20 = 0;
    object->unk2E1A = 0;
    object->unk2E1C = 0;
    object->unk2E08 = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_00286A30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_00287720);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_002884C0);

struct Battle28A6E0Object2;

struct Battle28A6E0Object
{
    u8 unk00[0xB84];
    Battle28A6E0Object2* unkb84;
    u8 unkb88[0x2295];
    s8 unk2e1d;
    u8 unk2e1e[0x22];
    s32 unk2e40;
    u8 unk2e44[0x44];
    s8 unk2e88;
    s8 unk2e89;
    s8 unk2e8a;
    s8 unk2e8b;
    s8 unk2e8c;
    u8 unk2e8d[0x7];
    s16 unk2e94;
    u8 unk2e96[0x12];
    u8 unk2ea8;
    u8 unk2ea9;
    u8 unk2eaa;
    u8 unk2eab[0x1];
    s16 unk2eac;
    s16 unk2eae;
    s8 unk2eb0;
    s8 unk2eb1;
    s8 unk2eb2;
    s8 unk2eb3;
    s8 unk2eb4;
    s8 unk2eb5;
    s8 unk2eb6;
    s8 unk2eb7;
};

struct Battle28A6E0Object2
{
    s16 unk00;
};

void func_0028A6E0(Battle28A6E0Object* self)
{
    s32 state = self->unkb84->unk00;

    if (state == 2 || state == 9)
    {
        switch (self->unk2ea8)
        {
            case 0:
                self->unk2eb4 = 1;
                self->unk2eb5 = 1;
                self->unk2eb6 = 1;
                self->unk2eb7 = 0;
                self->unk2e94 = 10;
                break;
            case 1:
                self->unk2eb4 = 1;
                self->unk2eb5 = 0;
                self->unk2eb6 = 0;
                self->unk2eb7 = 0;
                self->unk2e94 = 10;
                break;
            case 2:
                self->unk2eb4 = 0;
                self->unk2eb5 = 0;
                self->unk2eb6 = 1;
                self->unk2eb7 = 0;
                self->unk2e94 = 10;
                break;
            case 3:
                self->unk2eb4 = 0;
                self->unk2eb5 = 1;
                self->unk2eb6 = 0;
                self->unk2eb7 = 0;
                self->unk2e94 = 10;
                break;
            case 4:
                self->unk2eb4 = 0;
                self->unk2eb5 = 0;
                self->unk2eb6 = 0;
                self->unk2eb7 = 1;
                self->unk2e94 = 30;
                break;
        }
    }
    else
    {
        switch (self->unk2ea8)
        {
            case 0:
                self->unk2eb0 = 0;
                self->unk2eb1 = 0;
                self->unk2eb2 = 0;
                self->unk2eb3 = 0;
                self->unk2e94 = 60;
                break;
            case 1:
                self->unk2eb0 = 1;
                self->unk2eb1 = 0;
                self->unk2eb2 = 1;
                self->unk2eb3 = 0;
                self->unk2e94 = 0x23;
                break;
            case 2:
                self->unk2eb0 = 2;
                self->unk2eb1 = 0;
                self->unk2eb2 = 1;
                self->unk2eb3 = 0;
                self->unk2e94 = 0x1B;
                break;
            case 3:
                self->unk2eb0 = 1;
                self->unk2eb1 = 0;
                self->unk2eb2 = 1;
                self->unk2eb3 = 1;
                self->unk2e94 = 40;
                break;
            case 4:
                self->unk2eb0 = 1;
                self->unk2eb1 = 1;
                self->unk2eb2 = 1;
                self->unk2eb3 = 0;
                self->unk2e94 = 0x23;
                break;
        }
    }

    self->unk2e88 = 0;
    self->unk2e89 = 0;
    self->unk2e8a = 0;
    self->unk2e8b = 0;
    self->unk2e8c = 0;
    self->unk2eac = 10;
    self->unk2eae = 10;

    switch (self->unk2ea9)
    {
        case 1:
        case 0:
            self->unk2e89 = 0;
            self->unk2e8b = 0;
            self->unk2e8c = 0;
            self->unk2e94 += 5;
            break;
        case 2:
            self->unk2e89 = 1;
            self->unk2e8b = 1;
            self->unk2e8c = 0;
            self->unk2e94 += 3;
            break;
        case 10:
        case 9:
        case 8:
        case 7:
        case 6:
        case 5:
        case 4:
        case 3:
            self->unk2e89 = 1;
            self->unk2e8b = 1;
            self->unk2e8c = 1;
            self->unk2eac = (self->unk2ea9 - 3) * 0xC + 20;
            break;
    }

    switch (self->unk2eaa)
    {
        case 1:
        case 0:
            self->unk2e88 = 0;
            self->unk2e8a = 0;
            break;
        case 2:
            self->unk2e88 = 1;
            self->unk2e8a = 0;
            break;
        case 10:
        case 9:
        case 8:
        case 7:
        case 6:
        case 5:
        case 4:
        case 3:
            self->unk2e88 = 1;
            self->unk2e8a = 1;
            self->unk2eae = (self->unk2ea9 - 3) * 0xC + 20;
            break;
    }

    if (D_1B6468->unk2c_bits.bit7 != 0)
    {
        self->unk2eb6 = 0;
        self->unk2eb5 = 0;
        self->unk2eb4 = 0;
    }

    self->unk2e1d = 0;
    self->unk2e40 = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_0028AA20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_0028AC40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_0028AE20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_0028B4F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_0028BBD0);

void func_0028BDB0(Obj27E060* object, u8 first_code, u8 second_code)
{
    if (second_code == 1)
    {
        object->unk2F10 = 0;
    }

    if (second_code >= 5 && first_code == 0)
    {
        object->unk2F12 = 0;
        object->unk2F16 = 0;
    }

    if (first_code == 5 || first_code == 10 || first_code == 12 || first_code == 13)
    {
        object->unk2EDC = 0.0f;
    }

    if (first_code == 6 || first_code == 7)
    {
        object->unk2F12 = 0;
    }
}

void func_0028BE50(Obj27E060* object, u32 unused, s32 enabled)
{
    if (enabled)
    {
        s32 index = object->unk561;

        if (index >= 0 && index < 36)
        {
            float previous = object->unk2E48[index];
            float value = object->unk2EDC;

            if (!(previous <= value) || previous == 0.0f)
            {
                object->unk2E48[index] = value;
            }
        }
    }

    object->unk2F16 = 0;
    object->unk2F12 = 0;
    object->unk2F5C = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_0028BEC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_0028C440);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_0028C690);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_0028CC60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_0028D2C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0027E060", func_0028DAA0);
