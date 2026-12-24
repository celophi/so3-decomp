#include "include_asm.h"
#include "overlays/3454-00/text_0029F140.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/lib/vector.h"
#include "main/main.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/animation.h"
#include "main/object.h"
#include "main/resident_data.h"
#include "main/sound.h"
#include "vu0.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/3454-00/battle_checks.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/sound_set.h"
#include "overlays/3454-00/battle_objects.h"
#include "ee.h"
#include "overlays/lib/scene.h"
#include "main/utility.h"
#include "overlays/3454-00/battle_vu0.h"
#include "sdk/main/libm_guess_0013F3E0.h"

struct BattlePartSet;

void func_002AF060(BattlePartSet* self, s32 value, s32 value2, float amount);

struct ObjAAAA0
{
    u8 unk00[0x590];
    s16 unk590;
    u8 unk592[0x136];
    float unk6C8;
    u8 unk6CC[0x30];
    float unk6FC;
    float unk700;
    u8 unk704[0xC];
    float unk710;
};

struct ObjAE500
{
    u8 unk00[0xE8];
    u8 unkE8;
    u8 unkE9;
    u8 unkEA[2];
    u8 unkEC;
};

struct ObjAE810
{
    u8 unk00[0x1F8];
    void* unk1F8;
};

struct SelectedChildParent23
{
    void* children[8];
    u8 pad20[3];
    u8 selector;
};

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_0029F140);

void func_0029F680(void* object)
{
}

s32 func_0029F690(void* object)
{
    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_0029F6A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_0029F7F0);

void func_0029FA80(BattleEnemyActor* self)
{
    FieldVec4A vector;
    vu0_difference_xyz(&vector, &self->unkaf0, &self->unkb00);
    self->unkaac = 0.0f;
    self->unkaa8 = atan2f(vector.z, vector.x);
    self->unkab4 = self->unkab8;
    *(s32*)&self->unkac0 = 0;
    self->unkaa4 = self->unk520 - 4.0f;
    self->unk566 = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_0029FB00);

struct Battle265660Object2;

struct Battle265660Object3;

u8 func_00265660(Battle265660Object2* self, void* object, Battle265660Object3* object2);

class BattleActor;

u8 func_002A9EF0(BattleActor* self, void* object, s32 value);

s32 func_0029FBB0(BattleActor* self, float amount)
{
    float scale;
    FieldVec4A vector;
    FieldVec4A vector2;
    clear_vector((LibVector4*)&vector);
    clear_vector((LibVector4*)&vector2);

    for (s32 i = 10; i > 0; i--)
    {
        vector.x = 100.0f + amount * resident_random_fraction();
        vector.z = 100.0f + amount * resident_random_fraction();

        if ((u16)resident_next_random_word() > 0x8000)
        {
            vector.x = -vector.x;
        }

        if ((u16)resident_next_random_word() > 0x8000)
        {
            vector.z = -vector.z;
        }

        vector2 = self->position;
        vector2.x += vector.x;
        vector2.y += vector.y;
        vector2.z += vector.z;
        BattleData_18_6c* target = D_1B6468->unk18->unk6c;

        if (target != 0)
        {
            void* value78 = target->unk78;

            if (value78 != 0 && !!func_00265660((Battle265660Object2*)value78, &vector2, (Battle265660Object3*)&scale))
            {
                if (self->unk533 != 0)
                {
                    float value6a8 = self->unk6a8;

                    if (!(value6a8 <= 0.0f))
                    {
                        scale -= value6a8;
                    }
                }

                vector2.y = scale;
            }
        }

        self->unka30 = vector2;
        self->target = 0;

        if (func_002A9EF0(self, &vector2, 1))
        {
            return 1;
        }
    }

    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_0029FD90);

struct Battle2A06A0Object2;

struct Battle2A06A0Object3
{
    u8 unk00[0x220];
};

struct Battle2A06A0Object2
{
    Battle2A06A0Object3 unk00[1];
};

void func_002AF4B0(BattlePartSet* self, s32 value, s32 value2, s32 value3, float amount);

void func_002A06A0(BattleActor* self, s32 value, s32 value2, s32 value3, float amount)
{
    self->unk65c = 1.0f;

    if (self->part_index != value)
    {
        s8 valueed = self->unked[value];

        if (valueed >= 0)
        {
            func_002AF4B0(&self->part_set, (s32)&((Battle2A06A0Object2*)self->parts)->unk00[valueed], value2, value3, amount);
            self->unke8 = 0;
            self->unke9 = 0;
            self->unkec = 0;
        }
    }

    self->part_index = value;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002A0720);

void func_002A0C00(void* object)
{
}

struct Battle2A0C10Object;

struct Battle2A0C10Object
{
    u8 unk00[0x14];
    u16 unk14;
    u16 unk16;
};

void func_002A0C10(BattleActor* self, u8 value)
{
    s32 state = value & 0xFF;

    if (state <= -1 || state >= 0x24)
    {
        return;
    }

    self->unk562 = self->action;
    self->action = value;
    Battle2A0C10Object* target = (Battle2A0C10Object*)self->action_data[state];

    if (target != 0)
    {
        self->unk758 = target->unk16 * 8;
        self->unk75c = target->unk14 * 8;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002A0C90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002A1180);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002A1390);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002A1520);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002A1CA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002A2070);

struct Battle2A2190Object
{
    u8 unk00[0x14];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x40];
    s32 unk5c;
};

struct Battle2A2190Object2
{
    u8 unk00[0x52C];
    s32 unk52c;
    u8 unk530[0x66C];
    Battle2A2190Object* unkb9c;
};

s32 func_003A9850(void* object0, void* object1);

s32 func_00243E90(void* object0, void* object1, s32 value2, s32 value3);

void func_002A2190(Battle2A2190Object2* self)
{
    Battle2A2190Object* target = (Battle2A2190Object*)operator new(160, 0);

    if (target != 0)
    {
        target = (Battle2A2190Object*)func_003A9850(target, self);
    }

    if (target != 0)
    {
        s32 result = func_00243E90(D_1B6468->unk18->unkb4, target, 1, 2);

        if (result >= 0)
        {
            target->unk14 = 2;
            target->unk18 = result;
            self->unk52c = target->unk5c + 0x110;
        }
    }

    self->unkb9c = target;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002A2220);

struct Battle2A23E0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

struct Battle2A23E0Object
{
    u8 unk00[0x60];
    float unk60;
    float unk64;
    float unk68;
    u8 unk6c[0x24];
    FieldVec4A unk90;
    u8 unka0[0x5E8];
    float unk688;
    float unk68c;
    u8 unk690[0x370];
    FieldVec4A unka00;
    FieldVec4A unka10;
};

float func_004CF5E0(void* object0);

void func_004CEE30(void* object0, void* object1, float value2);

void func_002A23E0(Battle2A23E0Object* self, Battle2A23E0Object2* object, float amount)
{
    FieldVec4A vector;
    FieldVec4A vector2;

    if (object != 0 && (void*)object != (void*)self)
    {
        vector = object->unk60;
        vector.x = self->unk60 - vector.x;
        vector.y = self->unk64 - vector.y;
        vector.z = self->unk68 - vector.z;
        func_004CF5E0(&vector);
        vector.x = -vector.x;
        vector.y = 0.0f;
        vector.z = -vector.z;
        vector.w = 1.0f;
        clear_vector((LibVector4*)&vector2);
        func_004CEE30(&vector2, &vector, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&self->unka00, (float*)&vector2);

        if (amount == 0.0f)
        {
            self->unk688 = 0.0f;
            self->unk90 = self->unka00;
            return;
        }

        self->unka10 = self->unk90;
        self->unk688 = amount;
        self->unk68c = 0.0f;
    }
}

float func_004CC2D0(void* object0, float value1);

void func_004CEE30(void* object0, void* object1, float value2);

void func_002A24F0(BattleClass167140* self, float amount, float amount2)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    func_004CC2D0(&vector2, amount);
    vector.y = 0.0f;
    FieldVec4A vector3;
    clear_vector((LibVector4*)&vector3);
    vector.x = vector2.w;
    vector.z = vector2.z;
    func_004CEE30(&vector3, &vector, 0.0f);
    lib_quaternion_from_euler((FieldVec4B*)&self->turn_target_rotation, (float*)&vector3);

    if (amount2 == 0.0f)
    {
        self->turn_ticks = 0.0f;
        self->rotation = self->turn_target_rotation;
        return;
    }

    self->turn_start_rotation = self->rotation;
    self->turn_ticks = amount2;
    self->unk68c = 0.0f;
}

void func_004CEE30(void* object0, void* object1, float value2);

void func_002A2590(BattleActor* self, void* object, float amount)
{
    FieldVec4A vector;
    clear_vector((LibVector4*)&vector);
    func_004CEE30(&vector, object, 0.0f);
    lib_quaternion_from_euler((FieldVec4B*)&self->turn_target_rotation, (float*)&vector);

    if (amount == 0.0f)
    {
        self->turn_ticks = 0.0f;
        self->rotation = self->turn_target_rotation;
        return;
    }

    self->turn_start_rotation = self->rotation;
    self->turn_ticks = amount;
    self->unk68c = 0.0f;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002A2610);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002A2D30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002A3F40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002A4430);

class Battle2A4580Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x10];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x9];
    u8 unk25;
};

float func_002440D0(void* object0, s32 value1, s32 value2);

void func_002A4580(Battle2A4580Object* self)
{
    if (self->unk25 == 0)
    {
        s32 value18 = self->unk18;

        if (value18 >= 0)
        {
            func_002440D0(D_1B6468->unk18->unkb4, self->unk14, value18);
        }
        else
        {
            self->func_slot10();
        }

        self->unk25 = 1;
    }
}

class Battle2A45F0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x10];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x11];
    u8 unk2d;
};

float func_002440D0(void* object0, s32 value1, s32 value2);

void func_002A45F0(Battle2A45F0Object* self)
{
    if (self->unk2d == 0)
    {
        s32 value18 = self->unk18;

        if (value18 >= 0)
        {
            func_002440D0(D_1B6468->unk18->unkb4, self->unk14, value18);
        }
        else
        {
            self->func_slot10();
        }

        self->unk2d = 1;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002A4660);

s32 func_002A78E0(void* object)
{
    return 0;
}

s32 func_002A78F0(void* object)
{
    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002A7900);

class Battle2A8300Object;

struct Battle2A8300Object2
{
    s32 unk00;
    u8 unk04[0x54];
    s32 unk58;
    u8 unk5c[0xA44];
    u8 unkaa0[112];
    s32 unkb10;
    u8 unkb14[0xA8];
    Battle2A8300Object* unkbbc[1];
};

class Battle2A8300Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_15F8D0[];

struct Battle2817A0Object2;

void func_002817A0(Battle2817A0Object2* self);

extern u8 D_15F628[];

struct Battle2700B0Object2;

void* func_002700B0(Battle2700B0Object2* self, s16 value);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002A8300(Battle2A8300Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15F8D0;

        for (s32 i = 0; i < 4; i++)
        {
            Battle2A8300Object* target = self->unkbbc[i];

            if (target != 0)
            {
                lib_object_detach_owner(target);
                self->unkbbc[i]->func_slot10();
                self->unkbbc[i] = 0;
            }
        }

        func_002817A0((Battle2817A0Object2*)self);
        resident_sound_iclear_target((ResidentSound*)g_sound, (ResidentSoundEmitter*)self->unk58);

        if (self->unkaa0 != 0)
        {
            self->unkb10 = (s32)D_15F628;
        }

        func_002700B0((Battle2700B0Object2*)self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle2A83F0Object2Bits540
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle2A83F0Object2Bits541
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 2;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle2A83F0Object2Bits542
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle2A83F0Object2Bits543
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle2A83F0Object2Bits544
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle2A83F0Object2Bits545
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle2A83F0Object2Bits546
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle2A83F0Object2
{
    s32 unk00;
    u8 unk04[0xBC];
    s8 unkc0;
    u8 unkc1[0x47F];
    union
    {
        u8 unk540;
        Battle2A83F0Object2Bits540 unk540_bits;
    };
    union
    {
        u8 unk541;
        Battle2A83F0Object2Bits541 unk541_bits;
    };
    union
    {
        u8 unk542;
        Battle2A83F0Object2Bits542 unk542_bits;
    };
    union
    {
        u8 unk543;
        Battle2A83F0Object2Bits543 unk543_bits;
    };
    union
    {
        u8 unk544;
        Battle2A83F0Object2Bits544 unk544_bits;
    };
    union
    {
        u8 unk545;
        Battle2A83F0Object2Bits545 unk545_bits;
    };
    union
    {
        u8 unk546;
        Battle2A83F0Object2Bits546 unk546_bits;
    };
    s8 unk547;
    s8 unk548;
    s8 unk549;
    s8 unk54a;
    s8 unk54b;
    s8 unk54c;
    s8 unk54d;
    s8 unk54e;
    s8 unk54f;
    s8 unk550;
    s8 unk551;
    s8 unk552;
    s8 unk553;
    u8 unk554[0x1];
    s8 unk555;
    u8 unk556;
    u8 unk557;
    u8 unk558[0x2];
    s8 unk55a;
    u8 unk55b[0x1];
    s8 unk55c;
    s8 unk55d;
    s8 unk55e;
    s8 unk55f;
    u8 unk560[0x1];
    u8 unk561;
    u8 unk562;
    s8 unk563;
    u8 unk564[0x1];
    u8 unk565;
    s8 unk566;
    u8 unk567;
    s8 unk568;
    u8 unk569;
    u8 unk56a;
    s8 unk56b;
    u8 unk56c[0x1];
    s8 unk56d;
    u8 unk56e[0x2];
    s8 unk570;
    s8 unk571;
    s8 unk572;
    s8 unk573;
    s8 unk574;
    s8 unk575;
    s8 unk576;
    s8 unk577;
    s8 unk578;
    s8 unk579;
    s8 unk57a;
    s8 unk57b;
    s8 unk57c;
    s8 unk57d;
    s8 unk57e;
    u8 unk57f[0x1];
    s16 unk580;
    s16 unk582;
    s16 unk584;
    s16 unk586;
    u8 unk588[0x6];
    s16 unk58e;
    s16 unk590;
    u8 unk592[0x2];
    s16 unk594;
    s16 unk596;
    s16 unk598;
    s16 unk59a;
    s16 unk59c;
    s16 unk59e;
    s16 unk5a0;
    s16 unk5a2;
    s16 unk5a4;
    s16 unk5a6;
    s16 unk5a8;
    s16 unk5aa;
    u8 unk5ac[0x4];
    s32 unk5b0;
    s32 unk5b4;
    s32 unk5b8;
    u8 unk5bc[0x10];
    s32 unk5cc;
    s32 unk5d0;
    s32 unk5d4;
    s32 unk5d8;
    s32 unk5dc;
    s32 unk5e0;
    s32 unk5e4;
    s32 unk5e8;
    s32 unk5ec;
    s32 unk5f0;
    s32 unk5f4;
    s32 unk5f8;
    s32 unk5fc;
    u8 unk600[0x5C];
    float unk65c;
    float unk660;
    float unk664;
    float unk668;
    float unk66c;
    float unk670;
    float unk674;
    s32 unk678;
    s32 unk67c;
    s32 unk680;
    s32 unk684;
    s32 unk688;
    u8 unk68c[0xC];
    s32 unk698;
    u8 unk69c[0xC];
    s32 unk6a8;
    s32 unk6ac;
    s32 unk6b0;
    s32 unk6b4;
    s32 unk6b8;
    s32 unk6bc;
    s32 unk6c0;
    s32 unk6c4;
    s32 unk6c8;
    s32 unk6cc;
    s32 unk6d0;
    s32 unk6d4;
    s32 unk6d8;
    s32 unk6dc;
    s32 unk6e0;
    s32 unk6e4;
    s32 unk6e8;
    float unk6ec;
    float unk6f0;
    s32 unk6f4;
    s32 unk6f8;
    s32 unk6fc;
    s32 unk700;
    s32 unk704;
    s32 unk708;
    s32 unk70c;
    s32 unk710;
    s32 unk714;
    s32 unk718;
    s32 unk71c;
    s32 unk720;
    s32 unk724;
    s32 unk728;
    s32 unk72c;
    s32 unk730;
    u8 unk734[0xC];
    float unk740;
    float unk744;
    float unk748;
    float unk74c;
    float unk750;
    float unk754;
    s32 unk758;
    s32 unk75c;
    s32 unk760;
    s32 unk764;
    s32 unk768;
    s32 unk76c;
    s32 unk770;
    s32 unk774;
    u8 unk778[648];
    FieldVec4A unka00;
    FieldVec4A unka10;
    FieldVec4A unka20;
    FieldVec4A unka30;
    FieldVec4A unka40;
    FieldVec4A unka50;
    FieldVec4A unka60;
    FieldVec4A unka70;
    u8 unka80[0x30];
    s32 unkab0;
    u8 unkab4[0x4];
    float unkab8;
    float unkabc;
    u8 unkac0[0x50];
    s32 unkb10;
    u8 unkb14[0xC];
    s32 unkb20;
    u8 unkb24[0x20];
    s32 unkb44;
    s32 unkb48;
    s32 unkb4c;
    s32 unkb50;
    s32 unkb54;
    s32 unkb58;
    s32 unkb5c;
    s32 unkb60;
    s32 unkb64;
    s32 unkb68;
    s32 unkb6c;
    s32 unkb70;
    s32 unkb74;
    s32 unkb78;
    s32 unkb7c;
    s32 unkb80;
    u8 unkb84[0x4];
    s32 unkb88;
    s32 unkb8c;
    s32 unkb90;
    s32 unkb94;
    s32 unkb98;
    s32 unkb9c;
    s32 unkba0;
    s32 unkba4;
    s32 unkba8;
    s32 unkbac;
    s32 unkbb0;
    s32 unkbb4;
    s32 unkbb8;
    u8 unkbbc[0x3C];
    u8 unkbf8[144];
    s32 unkc88;
    s32 unkc8c;
    s8 unkc90;
};

struct Battle2A83F0Object
{
    s32 unk00;
};

void func_00270220(void* object0);

extern u8 D_15F8D0[];
extern u8 D_15F628[];
extern u8 D_15ED50[];
extern u8 D_15F610[];

s32 memset_guess(s32 value0, s32 value1, s32 value2);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002A83F0(Battle2A83F0Object2* self)
{
    func_00270220(self);
    self->unk00 = (s32)D_15F8D0;
    self->unkb10 = (s32)D_15F628;
    self->unkab8 = 45.0f;
    self->unkab0 = 0x3EB2B8C2;
    self->unkabc = 11.5f;
    self->unkb20 = (s32)D_15ED50;
    self->unkb20 = (s32)D_15F610;
    self->unk688 = 0;
    clear_vector((LibVector4*)&self->unka00);
    self->unka00.w = 1.0f;
    clear_vector((LibVector4*)&self->unka10);
    self->unka10.w = 1.0f;
    clear_vector((LibVector4*)&self->unka70);
    self->unka70.z = 1.0f;
    self->unka70.w = 1.0f;
    clear_vector((LibVector4*)&self->unka20);
    clear_vector((LibVector4*)&self->unka50);
    clear_vector((LibVector4*)&self->unka60);
    clear_vector((LibVector4*)&self->unka40);
    clear_vector((LibVector4*)&self->unka30);
    self->unkb88 = 0;
    self->unkb8c = 0;
    self->unk55e = 0;
    self->unk55f = 0;
    self->unk55a = 0;
    self->unk553 = 0;
    self->unk561 = 0xFF;
    self->unk562 = 0xFF;
    self->unk55c = 0;
    self->unk55d = 0;
    self->unk5b0 = 0;
    self->unk5b4 = 0;
    self->unk770 = 0;
    self->unk774 = 0;
    memset_guess((s32)self->unk778, 0, 640);
    self->unk5cc = 0;
    self->unk5b8 = 0;
    self->unk5d0 = 0;
    self->unk5d4 = 0;
    self->unk5d8 = 0;
    self->unk5dc = 0;
    self->unk5e0 = 0;
    self->unk5e4 = 0;
    self->unk5e8 = 0;
    self->unk5f0 = 0;
    self->unk5f4 = 0;
    self->unk5f8 = 0;
    self->unk5fc = 0;
    self->unk5ec = 0;
    self->unk56d = 0;
    self->unk563 = 0;
    self->unk565 = 0x80;
    self->unk555 = 0x30;
    self->unk556 = 0x80;
    self->unk557 = 0x80;
    self->unk567 = 0xFF;
    self->unk57c = 0;
    self->unk57d = 0;
    self->unk57e = 0;
    self->unk58e = 0;
    self->unk580 = 0;
    self->unk594 = 0;
    Battle2A83F0Object* target = (Battle2A83F0Object*)self->unkbf8;
    self->unk596 = 0;
    self->unk598 = 0;
    self->unk59a = 0;
    self->unk59c = 0x100;
    self->unk59e = 0x100;
    self->unk5a0 = 0x100;
    self->unk5a2 = 0;
    self->unk5a4 = 0;
    self->unk5a6 = 0;
    self->unk5a8 = 0;
    self->unk5aa = 0;
    self->unk566 = 0;
    self->unk568 = 0;
    self->unk56a = 90;
    self->unk569 = self->unk56a;
    self->unk56b = 30;
    self->unk698 = 0;
    self->unk65c = 1.0f;
    self->unk660 = 1.0f;
    self->unk664 = 1.0f;
    self->unk670 = 1.0f;
    self->unk668 = 1.0f;
    self->unk66c = 1.0f;
    self->unk758 = 0;
    self->unk75c = 0;
    self->unk6a8 = 0;
    self->unk6ac = 0;
    self->unk6b0 = 0;
    self->unk6b4 = 0;
    self->unk6b8 = 0;
    self->unk6bc = 0;
    self->unk6c0 = 0;
    self->unk6c4 = 0;
    self->unk6c8 = 0;
    self->unk6cc = 0;
    self->unk6d0 = 0;
    self->unk6d4 = 0;
    self->unk6d8 = 0;
    self->unk6dc = 0;
    self->unk6e0 = 0;
    self->unk6e4 = 0;
    self->unk6e8 = 0;
    self->unk6f0 = 200.0f;
    self->unk6ec = 200.0f;
    self->unk6f4 = 0;
    self->unk6f8 = 0;
    self->unk6fc = 0;
    self->unk700 = 0;
    self->unk704 = 0;
    self->unk708 = 0;
    self->unk70c = 0;
    self->unk710 = 0;
    self->unk714 = 0;
    self->unk718 = 0;
    self->unk71c = 0;
    self->unk720 = 0;
    self->unk724 = 0;
    self->unk728 = 0;
    self->unk72c = 0;
    self->unk730 = 0;
    self->unk768 = 0x3FB9999A;
    self->unk76c = 0;
    self->unk674 = 1.0f;
    self->unkc0 = 1;
    self->unkb44 = 0;
    self->unkb48 = 0;
    self->unkb4c = 0;
    self->unkb50 = 0;
    self->unkb54 = 0;
    self->unkb58 = 0;
    self->unkb5c = 0;
    self->unkb60 = 0;
    self->unkb64 = 0;
    self->unkb68 = 0;
    self->unkb6c = 0;
    self->unkb70 = 0;
    self->unkb74 = 0;
    self->unkb78 = 0;
    self->unkb7c = 0;
    self->unkb80 = 0;
    self->unk760 = 0;
    self->unk764 = 0;
    self->unk540_bits.bit0 = 0;
    self->unk540_bits.bit1 = 0;
    self->unk540_bits.bit2 = 0;
    self->unk540_bits.bit3 = 0;
    self->unk540_bits.bit4 = 0;
    self->unk540_bits.bit5 = 0;
    self->unk540_bits.bit6 = 0;
    self->unk540_bits.bit7 = 0;
    self->unk541_bits.bit0 = 0;
    self->unk541_bits.bit1 = 0;
    self->unk541_bits.bit2 = 0;
    self->unk541_bits.bit3 = 0;
    self->unk541_bits.bit6 = 0;
    self->unk541_bits.bit7 = 0;
    self->unk542_bits.bit0 = 0;
    self->unk542_bits.bit1 = 0;
    self->unk542_bits.bit2 = 0;
    self->unk543_bits.bit1 = 0;
    self->unk543_bits.bit2 = 0;
    self->unk543_bits.bit3 = 0;
    self->unk542_bits.bit3 = 0;
    self->unk542_bits.bit4 = 0;
    self->unk542_bits.bit6 = 0;
    self->unk542_bits.bit7 = 0;
    self->unk543_bits.bit0 = 0;
    self->unk542_bits.bit5 = 0;
    self->unk544_bits.bit4 = 0;
    self->unk544_bits.bit5 = 0;
    self->unk544_bits.bit6 = 0;
    self->unk544_bits.bit7 = 0;
    self->unk545_bits.bit0 = 0;
    self->unk545_bits.bit1 = 0;
    self->unk543_bits.bit7 = 0;
    self->unk544_bits.bit0 = 0;
    self->unk545_bits.bit2 = 0;
    self->unk545_bits.bit3 = 0;
    self->unk546_bits.bit1 = 0;
    self->unk543_bits.bit5 = 1;
    self->unk545_bits.bit4 = 0;
    self->unk545_bits.bit6 = 0;
    self->unk545_bits.bit7 = 0;
    self->unk545_bits.bit5 = 1;
    self->unk544_bits.bit1 = 0;
    self->unk544_bits.bit2 = 0;
    self->unk544_bits.bit3 = 0;
    self->unk546_bits.bit0 = 0;
    self->unkb90 = 0;
    self->unkb94 = 0;
    self->unkb98 = 0;
    self->unkb9c = 0;
    self->unkba0 = 0;
    self->unkba4 = 0;
    self->unkba8 = 0;
    self->unkbac = 0;
    self->unkbb0 = 0;
    self->unkbb4 = 0;
    self->unkbb8 = 0;
    self->unk570 = 0;
    self->unk578 = 0;
    self->unk678 = 0;
    self->unk571 = 0;
    self->unk579 = 0;
    self->unk67c = 0;
    self->unk572 = 0;
    self->unk57a = 0;
    self->unk680 = 0;
    self->unk573 = 0;
    self->unk57b = 0;
    self->unk684 = 0;

    for (s32 i = 0; i < 0x24; i++)
    {
        target->unk00 = 0;
        target++;
    }

    self->unk574 = 0;
    self->unk575 = 0;
    self->unk576 = 0;
    self->unk577 = 0;
    self->unk547 = 1;
    self->unk54d = 1;
    self->unk740 = 8.0f;
    self->unk548 = 1;
    self->unk54e = 1;
    self->unk744 = 8.0f;
    self->unk549 = 1;
    self->unk54f = 1;
    self->unk748 = 8.0f;
    self->unk54a = 1;
    self->unk550 = 1;
    self->unk74c = 8.0f;
    self->unk54b = 1;
    self->unk551 = 1;
    self->unk750 = 8.0f;
    self->unk54c = 1;
    self->unk552 = 1;
    self->unk754 = 8.0f;
    self->unk582 = 6;
    self->unk584 = -1;
    self->unk586 = -1;
    self->unk590 = 0;
    self->unkc90 = 0;
    self->unkc88 = -1;
    self->unkc8c = -1;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002A8B40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002A91D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002A9520);

void func_002A9520(s32 value0);

void func_002A9AB0(s32 value)
{
    u32 stack = ee_use_scratchpad_stack();
    func_002A9520(value);
    ee_restore_stack(stack);
}

void func_002A9AB0(s32 value0);

void func_002A9520(s32 value0);

s32 func_002A9AF0(BattleActor* self, s32 value2, s8 value3, s32 value4)
{
    u8 state;
    self->unkc9c = (void*)value2;
    self->unkcac = value3;

    if (value4 != 0 && (state = D_1B6468->unk2c , D_1B6468->unk2c_bits.bit3 == 0))
    {
        D_1B6468->unk2c_bits.bit3 = 1;
        func_002A9AB0((s32)self);
        D_1B6468->unk2c_bits.bit3 = 0;
    }
    else
    {
        func_002A9520((s32)self);
    }

    return self->unkca4;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002A9B80);

void func_002A9B80(s32 value0);

void func_002A9EB0(s32 value)
{
    u32 stack = ee_use_scratchpad_stack();
    func_002A9B80(value);
    ee_restore_stack(stack);
}

void func_002A9EB0(s32 value0);

void func_002A9B80(s32 value0);

u8 func_002A9EF0(BattleActor* self, void* object, s32 value)
{
    u8 state;
    self->unkc98 = (s32)object;

    if (value != 0 && (state = D_1B6468->unk2c , D_1B6468->unk2c_bits.bit3 == 0))
    {
        D_1B6468->unk2c_bits.bit3 = 1;
        func_002A9EB0((s32)self);
        D_1B6468->unk2c_bits.bit3 = 0;
    }
    else
    {
        func_002A9B80((s32)self);
    }

    return self->unkcad;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002A9F80);

void func_002A9F80(void* object0);

void func_002AA3B0(void* self)
{
    u32 stack = ee_use_scratchpad_stack();
    func_002A9F80(self);
    ee_restore_stack(stack);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002AA3F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002AA4B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002AA8D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002AA980);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002AAA10);

void func_002AAAA0(ObjAAAA0* object, float value)
{
    if (object->unk710 <= value)
    {
        object->unk710 = value;
    }
}

void func_002AAAC0(ObjAAAA0* object, float value)
{
    if (object->unk700 <= value)
    {
        object->unk700 = value;
    }
}

void func_002AAAE0(ObjAAAA0* object, u32 value_590, float value)
{
    if (object->unk6FC <= value || (u32)object->unk590 < value_590)
    {
        object->unk6FC = value;
        object->unk590 = value_590;
    }
}

void func_002AAB10(ObjAAAA0* object, float value)
{
    if (object->unk6C8 <= value)
    {
        object->unk6C8 = value;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002AAB30);

void func_002AAF70(BattleEnemyActor* self)
{
    if (self->unk55e == 0 && self->unk533 != 0 && !(self->unk6a8 <= 0.0f) && !(self->unk6a4 <= 0.0f))
    {
        if (self->unk545_bits.bit4 == 0)
        {
            self->unk545_bits.bit4 = 1;
        }
    }
}

float func_002A0720(void* object0, s32 value1);

void func_002AAFE0(BattleEnemyActor* self)
{
    if (self->unk55e == 0 && self->unk533 == 0 && self->unk6a8 <= 0.0f && !(self->unk6a4 <= 0.0f) && self->unk545_bits.bit4 == 0)
    {
        self->unk533 = 1;
        self->unk6a8 = self->unk6a4;
        self->unka0.y = 0.0f;
        func_002A0720(self, 0xFF);
        func_002A0720(self, 0);
    }
}

void func_002AB080(s32 value)
{
    void* value10 = D_1B6468->unk10;

    if (((LibProtectedValues*)value10)->get_large_value() >= 0x1900 && D_1B6468->unk68->unk08_bits.bit5 != 0)
    {
        ((LibProtectedValues*)value10)->set_large_value(0);
        ((LibProtectedValues*)value10)->set_small_value(0);
        ((LibProtectedValues*)value10)->set_checked_word(0);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002AB100);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002AB240);

class Battle2AB440Object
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

    virtual s32 func_slot6C(s32 value0);

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78(s32 value0);

};

void func_002AB440(Battle2AB440Object* self)
{
    if (self->func_slot6C(0x94) > 0)
    {
        self->func_slot78(0x94);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002AB490);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002AB980);

class Battle2ABCA0Object;

class Battle2ABCA0Object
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
};

float func_004CF5E0(void* object0);

void func_002ABCA0(BattleActor* self)
{
    FieldVec4A vector;
    Battle2ABCA0Object* target = (Battle2ABCA0Object*)self->unk28c;

    if (target != 0)
    {
        if (target->unk61 == 0)
        {
            target->func_slot60();
        }

        FieldVec4A vector2;
        clear_vector((LibVector4*)&vector2);
        vector2.x = 1.0f;
        vu0_dot_matrix_rows((void*)target->func_slot64(), &vector2, &vector);
        vector.y = 0.0f;
        func_004CF5E0(&vector);
        self->unka80 = vector;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002ABD90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002ABE30);

void func_002AC300(void* object)
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002AC310);

void func_002ABE30(void* object0, s32 value1);

u8 func_002AC310(void* object0, s32 value1, s32 value2, s32 value3);

void func_002AC7C0(BattlePlayerActor* self, s32 value, s32 value2)
{
    if (value == 0)
    {
        func_002ABE30(self, 1);
    }

    s32 value5f8 = self->unk5f8;
    s32 value5fc = self->unk5fc;
    s32 state = 0;

    if (value5f8 & 0x1000)
    {
        state = func_002AC310(self, 120, value2, 0) & 0xFF;
    }

    if (state == 0 && value5f8 & 0x2000)
    {
        state = func_002AC310(self, 0x251, value2, 0) & 0xFF;
    }

    if (state == 0 && value5f8 & 0x4000)
    {
        func_002AC310(self, 0x79, value2, 0);
    }

    if (value == 0)
    {
        s32 state2 = 0;

        if (value5f8 & 0x80000000)
        {
            state2 = func_002AC310(self, 0x87, 0, 0) & 0xFF;
        }

        if (state2 == 0 && value5fc & 1)
        {
            state2 = func_002AC310(self, 0x88, 0, 0) & 0xFF;
        }

        if (state2 == 0 && value5fc & 2)
        {
            func_002AC310(self, 0x89, 0, 0);
        }

        s32 state3 = 0;

        if (value5f8 & 0x400000)
        {
            state3 = func_002AC310(self, 0xC5, 0, 0) & 0xFF;
        }

        if (state3 == 0 && value5f8 & 0x800000)
        {
            state3 = func_002AC310(self, 0xC6, 0, 0) & 0xFF;
        }

        if (state3 == 0 && value5f8 & 0x1000000)
        {
            func_002AC310(self, 0xC7, 0, 0);
        }
    }
}

void func_002AC990(BattleActor* self, s32 value)
{
    switch (value)
    {
        case 0xF1:
            self->unk5ec |= 4;
            return;
        case 0xF2:
            self->unk5ec |= 8;
            return;
        case 0xF3:
            self->unk5ec |= 0x10;
            return;
        case 0xF4:
            self->unk5ec |= 0x20;
            return;
        case 0xF5:
            self->unk5ec |= 0x40;
            return;
        case 0x2B4:
        case 0x2B5:
            self->unk5ec |= 0x400;
            return;
        case 0x113:
            self->unk5ec |= 0x80;
            return;
        case 0x114:
            self->unk5ec |= 0x100;
            return;
        case 0x115:
            self->unk5ec |= 0x200;
            return;
        case 0x102:
        case 0x284:
        case 0x285:
            self->unk5ec |= 1;
            return;
        case 0x103:
            self->unk5ec |= 2;
            return;
        case 0xFC:
        case 640:
        case 0x281:
            if (!(self->unk724 <= 1800.0f))
            {
                return;
            }

            self->unk724 = 1800.0f;
            return;
        case 0xFD:
            if (self->unk724 <= 3600.0f)
            {
                self->unk724 = 3600.0f;
                return;
            }

            break;
        case 0xFE:
            if (self->unk724 <= 7200.0f)
            {
                self->unk724 = 7200.0f;
                return;
            }

            break;
        case 0xFF:
        case 0x282:
        case 0x283:
            if (self->unk728 <= 1800.0f)
            {
                self->unk728 = 1800.0f;
                return;
            }

            break;
        case 0x100:
            if (self->unk728 <= 3600.0f)
            {
                self->unk728 = 3600.0f;
                return;
            }

            break;
        case 0x101:
            if (self->unk728 <= 7200.0f)
            {
                self->unk728 = 7200.0f;
                return;
            }

            break;
        case 260:
            if (self->unk72c <= 0.0f)
            {
                self->unk72c = 3600.0f;
                return;
            }

            break;
        case 0x105:
            if (self->unk72c <= 0.0f)
            {
                self->unk72c = 7200.0f;
                return;
            }

            break;
        case 0x106:
            if (self->unk72c <= 0.0f)
            {
                self->unk72c = 10800.0f;
                return;
            }

            break;
        case 0x107:
            if (self->unk730 <= 0.0f)
            {
                self->unk730 = 1800.0f;
                return;
            }

            break;
        case 0x108:
            if (self->unk730 <= 0.0f)
            {
                self->unk730 = 3600.0f;
                return;
            }

            break;
        case 0x109:
            if (self->unk730 <= 0.0f)
            {
                self->unk730 = 7200.0f;
            }

            break;
    }
}

u8 func_00291010(BattleActor* self);

struct BattleObjectB84;

u8 func_00290FD0(const BattleObjectB84* object);

s32 func_002ACD40(BattleEnemyActor* self, s32 value)
{
    if (!func_00291010((BattleActor*)self) && !func_00290FD0((const BattleObjectB84*)self) && D_1B6468->unk04->unk24_bits.bit4 != 0)
    {
        s32 result = resident_sound_play_voice((ResidentSound*)g_sound, value, (ResidentSoundEmitter*)self->sound_emitter, 0, 0x7F, 0);
        self->unkc88[self->unkc90] = result;
        self->unkc90 ^= 1;
        return result;
    }

    return -1;
}

u8 func_00290FD0(const BattleObjectB84* object);

s32 func_002ACDF0(BattleActor* self, s32 value)
{
    if (!func_00290FD0((const BattleObjectB84*)self) && D_1B6468->unk04->unk24_bits.bit4 != 0)
    {
        s32 result = resident_sound_bank_set_play_data((void*)D_1B6468->unk18->unkbc, (u8*)value, (ResidentSoundEmitter*)self->sound_emitter, 0, 0x7F, 0, 1);
        self->unkc88[self->unkc90] = result;
        self->unkc90 ^= 1;
        return result;
    }

    return -1;
}

s32 func_002ACEA0(BattleActor* self, s32 value)
{
    if (!(character_flags(self->record) & 7) && D_1B6468->unk04->unk24_bits.bit4 != 0)
    {
        s32 result = resident_sound_bank_set_play_data((void*)D_1B6468->unk18->unkbc, (u8*)value, (ResidentSoundEmitter*)self->sound_emitter, 0, 0x7F, 0, 1);
        self->unkc88[self->unkc90] = result;
        self->unkc90 ^= 1;
        return result;
    }

    return -1;
}

s32 func_0042F160(void* object0, s32 value1);

void func_002ACF70(BattleActor* self)
{
    u32 valuea8;
    s32 state;
    valuea8 = self->record->checksum_salt;
    s32 value8 = self->record->encoded_flags;

    if (self->record->flags_experience_checksum != (valuea8 ^ (self->record->encoded_experience ^ (value8 + valuea8))))
    {
        state = 5;
    }
    else
    {
        state = value8 ^ 0x7DE3F7E3;
    }

    if (!(state & 7) && D_1B6468->unk04->unk24_bits.bit4 != 0)
    {
        self->unkc88[self->unkc90] = func_0042F160(self->sound_emitter, self->record->character_id);
        self->unkc90 ^= 1;
    }
}

u8 func_00290FD0(const BattleObjectB84* object);

s32 func_0042F210(void* object0, void* object1, s32 value2);

s32 func_002AD020(BattleActor* self, void* object)
{
    s32 state;
    LibCharacterRecord* target = self->record;
    u32 valuea8 = target->checksum_salt;
    s32 value8 = target->encoded_flags;

    if (target->flags_experience_checksum != (valuea8 ^ (target->encoded_experience ^ (value8 + valuea8))))
    {
        state = 5;
    }
    else
    {
        state = value8 ^ 0x7DE3F7E3;
    }

    if (!(state & 7) && !func_00290FD0((const BattleObjectB84*)self) && D_1B6468->unk04->unk24_bits.bit4 != 0)
    {
        s32 result = func_0042F210(self->sound_emitter, object, 1);
        self->unkc88[self->unkc90] = result;
        self->unkc90 ^= 1;
        return result;
    }

    return -1;
}

s32 func_0042F3E0(void* object0, void* object1, s32 value2);

s32 func_002AD100(BattleActor* self, void* object)
{
    if (!(character_flags(self->record) & 7) && D_1B6468->unk04->unk24_bits.bit4 != 0)
    {
        s32 result = func_0042F3E0(self->sound_emitter, object, 1);
        self->unkc88[self->unkc90] = result;
        self->unkc90 ^= 1;
        return result;
    }

    return -1;
}

u8 func_00291010(BattleActor* self);

s32 func_0042EB50(void* object0, s32 value1);

void func_002AD1C0(BattlePlayerActor* self)
{
    if (!func_00291010(self) && D_1B6468->unk04->unk24_bits.bit4 != 0)
    {
        self->unkc88[self->unkc90] = func_0042EB50(self->sound_emitter, self->record->character_id);
        self->unkc90 ^= 1;
    }
}

u8 func_00291010(BattleActor* self);

u8 func_00290FD0(const BattleObjectB84* object);

s32 func_0042EBE0(void* object0, s32 value1, s32 value2);

void func_002AD240(BattleActor* self, BattleActor* object)
{
    if (!D_1B6468->unk2c_bits.bit7 && !func_00291010((BattleActor*)self) && !func_00290FD0((const BattleObjectB84*)self))
    {
        if (!self->record->stat_limit_type && (void*)self != (void*)object && D_1B6468->unk04->unk24_bits.bit4 != 0)
        {
            LibCharacterRecord* target = object->record;

            if (target->stat_limit_type == 0)
            {
                self->unkc88[self->unkc90] = func_0042EBE0(self->sound_emitter, self->record->character_id, target->character_id);
                self->unkc90 ^= 1;
            }
        }
    }
}

s32 func_0042F550(void* object0, s32 value1, s32 value2, s32 value3);

void func_002AD320(BattleActor* self, s32 value, s32 value2)
{
    s32 state;
    LibCharacterRecord* target = self->record;
    s32 valuea8 = target->checksum_salt;
    u32 value8 = target->encoded_flags;

    if (target->flags_experience_checksum != (valuea8 ^ (target->encoded_experience ^ (value8 + valuea8))))
    {
        state = 5;
    }
    else
    {
        state = value8 ^ 0x7DE3F7E3;
    }

    if (!(state & 7))
    {
        s16 value584 = self->unk584;

        if (value584 != -1 && D_1B6468->unk04->unk24_bits.bit4 != 0)
        {
            self->unkc88[self->unkc90] = func_0042F550(self->sound_emitter, value584, value, value2 != 0);
            self->unkc90 ^= 1;
        }
    }
}

struct Battle2AD3F0Object
{
    u8 unk00[0x58];
    void* unk58;
    u8 unk5c[0xB28];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x100];
    s32 unkc88[2];
    u8 unkc90;
};

u8 func_00290FD0(const BattleObjectB84* object);

s32 func_0042EF30(void* object0, s32 value1, s32 value2);

s32 func_002AD3F0(Battle2AD3F0Object* self, BattleActor* object)
{
    if (!D_1B6468->unk2c_bits.bit7)
    {
        if (!(character_flags(self->unkb84) & 7) && !func_00290FD0((const BattleObjectB84*)self) && (void*)self != (void*)object && D_1B6468->unk04->unk24_bits.bit4 != 0)
        {
            s32 result = func_0042EF30(self->unk58, self->unkb84->character_id, object->record->character_id);

            if (result != 0)
            {
                self->unkc88[self->unkc90] = result;
                self->unkc90 ^= 1;
                return 1;
            }
        }
    }

    return 0;
}

u8 func_00290FD0(const BattleObjectB84* object);

s32 func_0042F0D0(void* object0, s32 value1);

void func_002AD500(BattleActor* self)
{
    if (!D_1B6468->unk2c_bits.bit7)
    {
        if (!(character_flags(self->record) & 7) && !func_00290FD0((const BattleObjectB84*)self) && D_1B6468->unk04->unk24_bits.bit4 != 0)
        {
            self->unkc88[self->unkc90] = func_0042F0D0(self->sound_emitter, self->record->character_id);
            self->unkc90 ^= 1;
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002AD5D0);

u8 func_00291010(BattleActor* self);

s32 func_002ADC80(BattleActor* self, s32 value)
{
    if (!func_00291010(self) && D_1B6468->unk04->unk24_bits.bit4 != 0)
    {
        s32 result = resident_sound_bank_set_play_data((void*)D_1B6468->unk18->unkbc, (u8*)value, (ResidentSoundEmitter*)self->sound_emitter, 0, 0x7F, 0, 1);
        self->unkc88[self->unkc90] = result;
        self->unkc90 ^= 1;
        return result;
    }

    return -1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002ADD30);

struct Battle2AE230Object
{
    s32 unk00;
};

u8 func_00291010(BattleActor* self);

s32 func_00430CA0(void* object0, s32 value1, s32 value2);

void func_002AE230(BattleActor* self, s32 value)
{
    s32 result;
    s32 value55b = self->unk55b;

    if (!func_00291010(self) && D_1B6468->unk04->unk24_bits.bit4 != 0)
    {
        s32 value584 = self->unk584;

        if (value584 != -1)
        {
            self->unkc88[self->unkc90] = func_00430CA0(self->sound_emitter, value584, value);
            self->unkc90 ^= 1;
            return;
        }

        if (value55b >= 50)
        {
            if (value55b != 0x4C && value55b != 0x60 && value55b != 0x4A)
            {
                if (value55b == D_1B6468->unk2f)
                {
                    goto block_11;
                }
            }
            else
            {
            block_11:

                if (value == 0)
                {
                    if ((resident_next_random_word() & 0xFFFF) < 0xA028)
                    {
                        result = resident_random_below(2);
                    }
                    else
                    {
                        result = resident_random_below(3);
                    }
                }
                else if ((resident_next_random_word() & 0xFFFF) < 0xA028)
                {
                    result = 2;
                }
                else
                {
                    result = resident_random_below(3);
                }

                if (value55b == 0x4C || value55b == 0x60 || value55b == 0x4A)
                {
                    result += 6;
                }

                Battle2AE230Object* target = (Battle2AE230Object*)&self->sound_emitter;
                self->unkc88[self->unkc90] = resident_sound_play_at((ResidentSound*)g_sound, result, (ResidentSoundEmitter*)target->unk00, 7, 0, 0x7F, 0);
                self->unkc90 ^= 1;
            }
        }
    }
}

extern u8 D_3E00B8[];

void func_002AE3F0(BattleEffectBody* self)
{
    void* value50 = (void*)self->model;

    if (value50 != 0)
    {
        self->unk238 = (s32)lib_find_named_entry((LibEntryManager*)value50, (char*)D_3E00B8);
    }
}

class Battle2AE430Object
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

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual s32 func_slotB0();
};

struct Battle2AE430Object2
{
    u8 unk00[0x8];
    Battle2AE430Object2* unk08;
    u8 unk0c[0x30];
    s32 unk3c;
    u8 unk40;
};

s32 func_00473940(void* object0, void* object1);

void* func_002AE430(BattleEnemyActor* self, s32 value, s32 value2)
{
    Battle2AE430Object* target3 = (Battle2AE430Object*)func_00473940(self->model, 0);

    if (target3 != 0)
    {
        do
        {
            Battle2AE430Object2* target = (Battle2AE430Object2*)target3->func_slotB0();
            Battle2AE430Object2* target2 = target;
        loop_3:
            target2 = target2->unk08;

            if (target != target2)
            {
                if (value == target2->unk3c && value2 == target2->unk40)
                {
                    return target2;
                }

                goto loop_3;
            }

            target3 = (Battle2AE430Object*)lib_find_next_renderable_entry((LibEntryManager*)self->model, target3);
        } while (target3 != 0);
    }

    return 0;
}

void func_002AE500(ObjAE500* object)
{
    object->unkE8 = 0;
    object->unkE9 = 0;
    object->unkEC = 0;
}

struct Battle2AE510Object2
{
    float unk00;
};

struct Battle2AE510Object3
{
    u8 unk00[0x4];
    float unk04;
};

void func_002AE510(BattleActor* self, s32 value, s32 value2, s32 value3, s32 value4)
{
    Battle2AE510Object2* target;
    Battle2AE510Object3* target6;
    self->unkdc = value;
    BattleBodyPart* target3 = self->part_set.parts[self->part_set.index];

    if (value2 >= target3->unka4 || value2 < 0)
    {
        target = 0;
    }
    else
    {
        target = (Battle2AE510Object2*)(target3->unk0c + value2 * 8);
    }

    self->unke0 = target->unk00;
    BattleBodyPart* target4 = self->part_set.parts[self->part_set.index];

    if (value3 >= target4->unka4 || value3 < 0)
    {
        target6 = 0;
    }
    else
    {
        target6 = (Battle2AE510Object3*)(target4->unk0c + value3 * 8);
    }

    self->unke4 = target6->unk04;
    self->unke8 = 1;
    self->unke9 = 0;
    self->unkea = value4;

    if (value4 != 0 && value <= 0)
    {
        BattleBodyPart* target5 = self->part_set.parts[self->part_set.index];

        if (target5 != 0)
        {
            target5->unk204 = 0;
        }

        BattleBodyPart* target2 = self->part_set.parts[self->part_set.index];

        if (target2 != 0)
        {
            target2->unk209 = 1;
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002AE610);

void func_002AE780(void* object, s32 value, s32 value2, float amount)
{
    func_002AF060((BattlePartSet*)((u8*)object + 0x1F0), value, value2, amount);
}

struct Battle2AE7A0Object2;

struct Battle2AE7A0Object3
{
    u8 unk00[0x220];
};

struct Battle2AE7A0Object2
{
    Battle2AE7A0Object3 unk00[1];
};

void func_002AF4B0(BattlePartSet* self, s32 value, s32 value2, s32 value3, float amount);

void func_002AE7A0(BattleEffectBody* self, s32 value, s32 value2, s32 value3, float amount)
{
    if (self->part_index != value)
    {
        s8 valueed = self->unked[value];

        if (valueed >= 0)
        {
            func_002AF4B0(&self->part_set, (s32)&((Battle2AE7A0Object2*)self->parts)->unk00[valueed], value2, value3, amount);
            self->unke8 = 0;
            self->unke9 = 0;
            self->unkec = 0;
        }
    }

    self->part_index = value;
}

void func_002AE810(ObjAE810* object, void* value)
{
    object->unk1F8 = value;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002AE820);

struct Battle2AEAA0Object
{
    u8 unk00[0xD0];
    s32 unkd0;
    u8 unkd4[0x4];
    s32 unkd8;
};

void* operator new[](u32 size, s32 value);

struct Battle2B0140Object3;

void* func_002B0140(Battle2B0140Object3* self);

struct Battle2B0020Object2;

void* func_002B0020(Battle2B0020Object2* self, s16 value);

s32 func_00142F10(s32 value0, void* object1, void* object2, s32 value3, s32 value4);

u8 func_002AEAA0(Battle2AEAA0Object* self, s32 value)
{
    if (value > 0x30)
    {
        return 0;
    }

    self->unkd0 = func_00142F10((s32)operator new[](value * 0x220 + 0x10, 0), (void*)func_002B0140, (void*)func_002B0020, 0x220, value);

    if (self->unkd0 == 0)
    {
        return 0;
    }

    self->unkd8 = value;
    return 1;
}

struct Battle2AEB40Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
};

extern u8 D_15F9B0[];

void* func_002B0020(Battle2B0020Object2* self, s16 value);

void func_00142C10(s32 value0, void* object1);

extern u8 D_15F5F0[];

class BattleModelObject;

void func_00271050(BattleModelObject* self);

extern u8 D_15EEF0[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002AEB40(Battle2AEB40Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15F9B0;
        func_00142C10(self->unkd0, (void*)func_002B0020);
        self->unkd0 = 0;
        FlushCache(0);

        if (self != 0)
        {
            self->unk00 = (s32)D_15F5F0;
            func_00271050((BattleModelObject*)self);

            if (self != 0)
            {
                self->unk00 = (s32)D_15EEF0;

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
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle2AEC20Object3
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s8 unke8;
    s8 unke9;
    u8 unkea[0x1];
    s8 unkeb;
    s8 unkec;
    u8 unked[259];
    s32 unk1f0;
    s32 unk1f4;
    u8 unk1f8[0x1A];
    s8 unk212;
    s8 unk213;
    u8 unk214[1];
};

struct Battle2AEC20Object
{
    s32 unk00;
};

struct Battle2AEC20Object2
{
    s8 unk00;
};

void* func_00271160(void* object);

extern u8 D_15F9B0[];

void func_002AF540(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002AEC20(Battle2AEC20Object3* self)
{
    func_00271160(self);
    self->unk00 = (s32)D_15F9B0;
    self->unk212 = 1;
    self->unk213 = 0;
    self->unk1f0 = 0;
    self->unk1f4 = 0;
    func_002AF540(&self->unk1f0);
    self->unkd0 = 0;
    self->unkd4 = -1;
    Battle2AEC20Object* target = (Battle2AEC20Object*)self->unk214;
    self->unke8 = 0;
    self->unke9 = 0;
    self->unkec = 0;
    self->unkeb = 0;

    for (s32 j = 0; j < 0x1F; j++)
    {
        target->unk00 = 0;
        target++;
    }

    Battle2AEC20Object2* target2 = (Battle2AEC20Object2*)self->unked;

    for (s32 i = 0; i < 0x100; i++)
    {
        target2->unk00 = -1;
        target2++;
    }

    return self;
}

void func_002AED00(BattlePartSet* object)
{
    BattleBodyPart* child = object->parts[object->index];

    if (child)
    {
        child->unk204 = 0;
    }
}

s32 func_002AED30(BattlePartSet* object)
{
    BattleBodyPart* child = object->parts[object->index];

    if (child == 0)
    {
        return 0;
    }

    return child->unk204;
}

void func_002AED60(BattlePartSet* object, u8 value)
{
    BattleBodyPart* child = object->parts[object->index];

    if (child)
    {
        child->unk209 = value;
    }
}

void func_002AED90(BattlePartSet* object)
{
    BattleBodyPart* child = object->parts[object->index];

    if (child)
    {
        child->unk20b = 1;
    }
}

class Battle2AEDC0Object2;

class Battle2AEDC0Object2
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

    virtual void func_slot50(s32 value0, float value1);

};

float func_002AEDC0(BattlePartSet* self, s32 value)
{
    BattleBodyPart* target2 = self->parts[self->index];

    if (target2 == 0)
    {
        return 0.0f;
    }

    float scale = 0.0f;

    if (value < 0x10 && value >= 0)
    {
        Battle2AEDC0Object2* target = (Battle2AEDC0Object2*)target2->unk50[value];

        if (target != 0)
        {
            target->func_slot50((s32)&scale, target2->frame);
        }
    }

    return scale;
}

s32 func_002AEE40(BattlePartSet* self)
{
    s32 state = (s32)self->parts[self->index];

    if (state == 0)
    {
        return 0;
    }

    return state + 0xB0;
}

void func_002AEE70(BattlePartSet* object, u8 value)
{
    BattleBodyPart* child = object->parts[object->index];

    if (child)
    {
        child->unk208 = value;
    }
}

u8 func_002AEEA0(BattlePartSet* self, float* object)
{
    BattleBodyPart* target = self->parts[self->index];

    if (target == 0)
    {
        return 0;
    }

    *object = target->unk98;
    return target->unk207;
}

s32 func_002AEEE0(BattlePartSet* object)
{
    BattleBodyPart* child = object->parts[object->index];

    if (child == 0)
    {
        return 0;
    }

    return child->unk206;
}

u8 func_002AEF10(BattlePartSet* self)
{
    BattleBodyPart* target = self->parts[self->index];

    if (target == 0)
    {
        return 1;
    }

    return target->unk203;
}

float func_002AEF40(BattlePartSet* self)
{
    BattleBodyPart* target = self->parts[self->index];

    if (target == 0)
    {
        return 0.0f;
    }

    return target->frame;
}

void func_002AEF70(BattlePartSet* object, float value)
{
    BattleBodyPart* child = object->parts[object->index];

    if (child)
    {
        child->frame = value;
    }
}

struct Battle2AEFA0Object;
struct Battle2AEFA0Object2;

struct Battle2AEFA0Object
{
    FieldVec4A unk00;
};

struct Battle2AEFA0Object2
{
    FieldVec4A unk00;
};

void func_002AFB00(void* object0, void* object1, void* object2, float value3);

void func_002AEFA0(BattlePartSet* self)
{
    void* state = (void*)(s32)self->parts[self->index];
    Battle2AEFA0Object* target = (Battle2AEFA0Object*)self->unk0c;
    Battle2AEFA0Object2* target2 = (Battle2AEFA0Object2*)self->unk10;

    if (state == 0)
    {
        if (target != 0)
        {
            clear_vector((LibVector4*)&target->unk00);
            target->unk00.w = 1.0f;
        }

        if (target2 != 0)
        {
            clear_vector((LibVector4*)&target2->unk00);
            target2->unk00.w = 1.0f;
        }

        return;
    }

    func_002AFB00(state, target, target2, self->unk1c);
}

void func_002AEFA0(BattlePartSet* self);

void func_002AF020(void* self)
{
    u32 stack = ee_use_scratchpad_stack();
    func_002AEFA0((BattlePartSet*)self);
    ee_restore_stack(stack);
}

void func_002AF020(void* object0);

void func_002AEFA0(BattlePartSet* self);

void func_002AF060(BattlePartSet* self, s32 value, s32 value2, float amount)
{
    self->unk1c = amount;
    self->unk0c = (FieldVec4A*)value;
    self->unk10 = (FieldVec4A*)value2;

    if (self->unk22 != 0)
    {
        if (D_1B6468->unk2c_bits.bit3 == 0)
        {
            D_1B6468->unk2c_bits.bit3 = 1;
            func_002AF020(self);
            D_1B6468->unk2c_bits.bit3 = 0;
            return;
        }
    }

    func_002AEFA0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0029F140", func_002AF0F0);
