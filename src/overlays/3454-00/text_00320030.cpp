#include "include_asm.h"
#include "overlays/3454-00/battle_objects.h"
#include "overlays/lib/animation.h"
#include "main/resident_data.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/scene.h"
#include "main/sound.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/3454-00/battle_random.h"
#include "overlays/lib/quaternion.h"

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00320030);

struct Battle3203E0Object;

class Battle3203E0Object2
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

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x4C];
    s32 unk50;
    u8 unk54[0xC];
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x13A];
    float unk6ac;
    u8 unk6b0[0x28F4];
    s32 unk2fa4;
    s32 unk2fa8;
    s32 unk2fac;
    Battle3203E0Object* unk2fb0;
    u8 unk2fb4[0x8];
    float unk2fbc;
};

struct Battle3203E0Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

extern u8 D_3E2E20[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

void func_002ACD40(void* object0, s32 value1);

s32 func_002AEF10(void* object0);

extern u8 D_3E2E30[];

float func_002AEF40(void* object0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

float func_002A0720(void* object0, s32 value1);

s32 func_002916B0(s32 value0);

void func_003203E0(Battle3203E0Object2* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk570 = 100;
        self->unk2fb0 = 0;
    }

    switch (self->unk570)
    {
        case 0:
            self->unk2fb0 = (Battle3203E0Object*)func_0027BD10(self, D_3E2E20, self->unk60, self->unk90, self->unk50, &self->unk2fa4, 0.0f);
            func_002ACD40(self, 0x162E);
            self->unk570++;
            break;
        case 1:
            if (func_002AEF10(self->unk1f0) != 0)
            {
                self->func_slot20(0xB9, 1, 0, 0);
                self->unk2fb0 = (Battle3203E0Object*)func_0027BD10(self, D_3E2E30, self->unk60, self->unk90, self->unk50, &self->unk2fa4, 0.0f);
                self->unk2fbc = 0.0f;
                self->unk570++;
                self->unk571 = 0;
            }

            break;
        case 2:
            if (func_002AEF40(self->unk1f0) < self->unk2fbc)
            {
                if (self->unk571 == 3)
                {
                    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fac, self->unk2fa4, self->unk2fa8) == 0)
                    {
                        self->unk2fa4 = -1;
                        self->unk2fa8 = -1;
                        self->unk2fac = -1;
                        self->unk2fb0 = 0;
                    }

                    Battle3203E0Object* target = self->unk2fb0;

                    if (is_other_object(target, 0) != 0)
                    {
                        target->unk3a9 = 1;
                        target->unk360 = 0x3D124925;
                        self->unk2fb0 = 0;
                    }

                    self->func_slot20(0xBA, 0, 0, 0.0f);
                    self->unk570++;
                }
                else
                {
                    self->unk2fb0 = (Battle3203E0Object*)func_0027BD10(self, D_3E2E30, self->unk60, self->unk90, self->unk50, &self->unk2fa4, 0.0f);
                    self->unk571++;
                }
            }

            self->unk2fbc = func_002AEF40(self->unk1f0);
            break;
        case 3:
            if (!(func_002AEF40(self->unk1f0) <= 90.0f))
            {
                self->func_slot8C(1, 1, 0);
                self->unk570++;
            }

            break;
        case 4:
            if (func_002AEF10(self->unk1f0) != 0)
            {
                func_002A0720(self, 0xF);
                self->unk6ac = 60.0f;
                self->unk570++;
            }

            break;
    }

    func_002916B0((s32)self);
}

void func_0027D8A0(void* object0);

void func_003206B0(BattleClass163F40* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    u8 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            self->action_step = value570 + 1;
            break;
    }

    func_0027D8A0(self);
}

struct Battle320710Object;
struct Battle320710Object
{
    u8 unk00[0x1A0];
    s32 unk1a0;
    u8 unk1a4[0x45];
    s8 unk1e9;
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_00291410(void* object0);

void func_001E4D40(void* object0, u32 value1);

s32 func_001E5400(void* object0, s32 value1);

void func_001E4C40(void* object0, u32 value1);

float func_002A0720(void* object0, s32 value1);

void func_0027F800(void* object0);

void func_00320710(BattleClass163F40* self)
{
    if (self->unk544_bits.bit5 != 0)
    {
        if (D_1B6468->unk68->unk02 == 0 && D_1B6468->unk68->unk01 <= 8)
        {
            Battle320710Object* target = (Battle320710Object*)self->unk2f94.get();

            if (is_other_object(target, 0) != 0)
            {
                if (self->unk2fb8 <= 0.0f)
                {
                    target->unk1e9 = 1;
                    target->unk1a0 = 0x3D124925;
                    self->unk2f94.object = 0;
                }

                self->unk2fb8 -= g_frame_ticks;
            }

            if (self->unk55e == 0xF && func_00291410(self) != 0)
            {
                LibCharacterRecord* target2 = self->record;

                if (target2->hp_checksum != (target2->checksum_salt ^ (target2->encoded_hp ^ (target2->encoded_base_hp + target2->encoded_max_hp))))
                {
                    func_001E4D40(target2, 1);
                }
                else
                {
                    s32 state2 = func_001E5400(target2, 0);
                    s32 state = target2->encoded_max_hp ^ 0x7DE3F7E3;

                    if (state < state2)
                    {
                        state2 = state;
                    }

                    if (state2 == 0)
                    {
                        func_001E4D40(target2, 1);
                    }

                    if (state2 != 0 && (target2->encoded_mp ^ 0x7DE3F7E3) != 0)
                    {
                        func_001E4C40(target2, -2);
                    }

                    target2->encoded_hp = state2 ^ 0x7DE3F7E3;
                    target2->hp_checksum = target2->checksum_salt ^ (target2->encoded_hp ^ (target2->encoded_base_hp + target2->encoded_max_hp));
                }

                self->unkf16 = 1;
                func_002A0720(self, 0xFF);
                self->func_slot20(0, 0, 0, 0.0f);
            }
        }

        func_0027F800(self);
    }
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u32 value1, s32 value2);

void func_00320940(BattleClass163F40* self, s32 value, s32 value2)
{
    BattleEffect* target = self->unk2fa4.get();

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0.33333334f;
        self->unk2fa4.object = 0;
    }

    func_0028BDB0((void*)self, (s32)value, (u32)value2);
}

void func_002A1390(void* object0);

void func_00320A00(BattleClass163F40* self)
{
    switch (self->record->character_id)
    {
        case 40:
            self->unk2f90 = 0;
            break;
        case 0x11E:
            self->unk2f90 = 1;
            break;
        case 0x11F:
            self->unk2f90 = 2;
            break;
        case 0x120:
            self->unk2f90 = 3;
            break;
        case 0x121:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00320AB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00320DA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00321480);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_003217E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00321930);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_00321B10(BattleClass164090* self, u8 value, u8 value2)
{
    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa8.pool, self->unk2fa8.slot, self->unk2fa8.serial) == 0)
    {
        self->unk2fa8.slot = -1;
        self->unk2fa8.serial = -1;
        self->unk2fa8.pool = -1;
        self->unk2fa8.object = 0;
    }

    BattleEffect* target = self->unk2fa8.object;

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0.035714287f;
        self->unk2fa8.object = 0;
        self->unk2f98 = 0;
        self->unk2f9c = 0;
        self->unk2fa0 = 0;
        self->unk2fa4 = 0;
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_00321BE0(BattleClass164090* self)
{
    switch (self->record->character_id)
    {
        case 7:
            self->unk2f90 = 0;
            break;
        case 0x7E:
            self->unk2f90 = 1;
            break;
        case 0x7F:
            self->unk2f90 = 2;
            break;
        case 0x80:
            self->unk2f90 = 3;
            break;
        case 0x81:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00321C90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00321F10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00322150);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_003226B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_003229D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00322D90);

struct Battle323560Object;
struct Battle323560Object2;
struct Battle323560Object3;
struct Battle323560Object4;

struct Battle323560Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle323560Object* unk0c;
};

struct Battle323560Object5 : public BattleEnemyActor
{
    u8 unk2f90[0xC];
    Battle323560Object6 unk2f9c[1];
    u8 unk2fac[0x4C];
    s32 unk2ff8;
    s32 unk2ffc;
    s32 unk3000;
    Battle323560Object2* unk3004;
    s32 unk3008;
    s32 unk300c;
    s32 unk3010;
    Battle323560Object3* unk3014;
    s32 unk3018;
    s32 unk301c;
    s32 unk3020;
    Battle323560Object4* unk3024;
    s32 unk3028;
    u8 unk302c;
    u8 unk302d[0x3];
    s32 unk3030;
};

struct Battle323560Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle323560Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle323560Object3
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle323560Object4
{
    u8 unk00[0x1A0];
    float unk1a0;
    u8 unk1a4[0x45];
    s8 unk1e9;
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

float func_002628E0(void* object0, void* object1, s32 value2);

float func_00270810(void* object0, void* object1);

float func_00270480(void* object0, s32 value1);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_00323560(Battle323560Object5* self, u8 value, u8 value2)
{
    FieldVec4A vector;
    s32 state = value2;

    if (state == 0xC)
    {
        for (s32 i = 0; i < 3; i++)
        {
            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f9c[i].unk08, self->unk2f9c[i].unk00, self->unk2f9c[i].unk04) == 0)
            {
                self->unk2f9c[i].unk00 = -1;
                self->unk2f9c[i].unk04 = -1;
                self->unk2f9c[i].unk08 = -1;
                self->unk2f9c[i].unk0c = 0;
            }

            Battle323560Object* target = self->unk2f9c[i].unk0c;

            if (is_other_object(target, 0) != 0)
            {
                target->unk3a9 = 1;
                target->unk360 = 0x3D124925;
                self->unk2f9c[i].unk0c = 0;
            }
        }

        s32 state2 = 0;

        if (self->unk302c == 0)
        {
            self->unk302c = 0;
            state2 = 150;
        }

        void* value3030 = (void*)self->unk3030;

        if (value3030 != 0)
        {
            func_002628E0(D_1B6468->unk18->unkb8, value3030, state2);
            self->unk3030 = 0;
        }
    }
    else if (state == 0xD)
    {
        vector.x = 1.0f;
        vector.y = 1.0f;
        vector.z = 1.0f;
        vector.w = 1.0f;
        func_00270810(self, &vector);
        func_00270480(self, 0);
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk3000, self->unk2ff8, self->unk2ffc) == 0)
    {
        self->unk2ff8 = -1;
        self->unk2ffc = -1;
        self->unk3000 = -1;
        self->unk3004 = 0;
    }

    Battle323560Object2* target2 = self->unk3004;

    if (is_other_object(target2, 0) != 0)
    {
        target2->unk3a9 = 1;
        target2->unk360 = 0x3D124925;
        self->unk3004 = 0;
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk3010, self->unk3008, self->unk300c) == 0)
    {
        self->unk3008 = -1;
        self->unk300c = -1;
        self->unk3010 = -1;
        self->unk3014 = 0;
    }

    Battle323560Object3* target3 = self->unk3014;

    if (is_other_object(target3, 0) != 0)
    {
        target3->unk3a9 = 1;
        target3->unk360 = 0x3D124925;
        self->unk3014 = 0;
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk3020, self->unk3018, self->unk301c) == 0)
    {
        self->unk3018 = -1;
        self->unk301c = -1;
        self->unk3020 = -1;
        self->unk3024 = 0;
    }

    Battle323560Object4* target4 = self->unk3024;

    if (is_other_object(target4, 0) != 0)
    {
        target4->unk1e9 = 1;
        target4->unk1a0 = 0.25f;
        self->unk3024 = 0;
    }

    s32 value3028 = self->unk3028;

    if (value3028 >= 0)
    {
        resident_sound_stop((ResidentSound*)g_sound, value3028, 0);
        self->unk3028 = -1;
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_00323830(BattleClass1641E0* self)
{
    switch (self->record->character_id)
    {
        case 0x3B:
            self->unk2f90 = 0;
            break;
        case 0x176:
            self->unk2f90 = 1;
            break;
        case 0x177:
            self->unk2f90 = 2;
            break;
        case 0x178:
            self->unk2f90 = 3;
            break;
        case 0x179:
            self->unk2f90 = 4;
            break;
        case 0x25A:
        case 630:
            self->unk2f90 = 5;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00323900);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00323C80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00323F00);

struct Battle3241F0Object4;

struct Battle3241F0Object3
{
    u8 unk00[0x1F0];
    u8 unk1f0[48];
    s32 unk220;
    u8 unk224[0x33D];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x617];
    Battle3241F0Object4* unkb88;
    u8 unkb8c[0x6C];
    s32 unkbf8[2290];
    FieldVec4A unk2fc0;
};

struct Battle3241F0Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

struct Battle3241F0Object
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle3241F0Object2
{
    u8 unk00[0x2];
    u16 unk02;
};

float func_002AEF40(void* object0);

extern u8 D_3E2C28[];

void func_00323900(void* object0, void* object1, float value2, float value3);

extern u8 D_3E2C30[];

void func_0027D8A0(void* object0);

void func_003241F0(Battle3241F0Object3* self)
{
    u8 state;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk570 = 100;
    }

    u8 value561 = self->unk561;

    if (value561 == 0)
    {
        u8 value570 = self->unk570;

        switch (value570)
        {
            case 0:
                self->unk2fc0 = self->unkb88->unk60;
                self->unk2fc0.y -= 0.5f * self->unkb88->unk698;
                self->unk570++;
                break;
            case 1:
                if (!(func_002AEF40(self->unk1f0) < 12.0f))
                {
                    resident_sound_play_at((ResidentSound*)g_sound, 420, (ResidentSoundEmitter*)self->unk220, 0, 0, 0x7F, 0);
                    self->unk570++;
                }

                break;
            case 2:
                Battle3241F0Object* target = (Battle3241F0Object*)(self->unkbf8[value561] + 0x20);
                float result = func_002AEF40(self->unk1f0);
                u16 value2 = target->unk02;
                float scale = (float)(u32)value2;

                if (!(result < scale) && self->unkb88 != 0)
                {
                    func_00323900(self, D_3E2C28, 0.0f, 700.0f);
                    self->unk570++;
                }

                break;
        }
    }

    u8 value5612 = self->unk561;

    if (value5612 == 6)
    {
        u8 value5702 = self->unk570;

        switch (value5702)
        {
            case 0:
                self->unk2fc0 = self->unkb88->unk60;
                self->unk2fc0.y -= 0.5f * self->unkb88->unk698;
                state = self->unk570 + 1;
                self->unk570 = state;
                break;
            case 1:
                if (!(func_002AEF40(self->unk1f0) < 60.0f))
                {
                    resident_sound_play_at((ResidentSound*)g_sound, 420, (ResidentSoundEmitter*)self->unk220, 0, 0, 0x7F, 0);
                    state = self->unk570 + 1;
                    self->unk570 = state;
                    break;
                }

                break;
            case 2:
                Battle3241F0Object2* target2 = (Battle3241F0Object2*)(self->unkbf8[value5612] + 0x20);
                float result2 = func_002AEF40(self->unk1f0);
                u16 value22 = target2->unk02;
                float scale2 = (float)(u32)value22;

                if (!(result2 < scale2))
                {
                    func_00323900(self, D_3E2C30, 0.0f, 700.0f);
                    state = self->unk570 + 1;
                    self->unk570 = state;
                    break;
                }

                break;
        }
    }

    func_0027D8A0(self);
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_003244D0(BattleClass164330* self, u8 value, u8 value2)
{
    if (value2 == 0xC)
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

        if (self->unk2fd4 != 0)
        {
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
        }
    }

    func_0028BDB0(self, value, value2);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00324610);

void func_002A1390(void* object0);

void func_003246E0(BattleClass164330* self)
{
    switch (self->record->character_id)
    {
        case 0x38:
            self->unk2f90 = 0;
            break;
        case 0x16A:
            self->unk2f90 = 1;
            break;
        case 0x16B:
            self->unk2f90 = 2;
            break;
        case 0x16C:
            self->unk2f90 = 3;
            break;
        case 0x16D:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

void func_002ABCA0(void* object0);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_00324790(BattleClass164480* self)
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
            if (func_002AEF10(&self->part_set) != 0)
            {
                self->unk545_bits.bit2 = 1;
                self->unk545_bits.bit3 = 1;
            }

            break;
    }

    func_0027D8A0(self);
}

class Battle324870Object;
struct Battle324870Object2;

class Battle324870Object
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

struct Battle324870Object2
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle324870Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

struct Battle324870Object6
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleClass164480* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

struct Battle324870Object4
{
    u8 unk00[0x4];
    u16 unk04;
};

float func_002AEF40(void* object0);

extern u8 D_3E2C00[];

s32 func_001F24C0(void* object0, s32 value1);

s32 memcpy_guess(s32 value0, s32 value1, s32 value2);

s32 func_003B62B0(void* object0, void* object1, s32 value2, s32 value3, s32 value4, float value5);

void func_003B6630(void* object0, void* object1);

void func_0027D8A0(void* object0);

void func_00324870(BattleClass164480* self)
{
    Battle324870Object6 data;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        Battle324870Object* target = (Battle324870Object*)self->unk2f94;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2f94 = 0;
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
                Battle324870Object2* target3 = (Battle324870Object2*)((s32)self->action_data[value561] + 0x20);

                if (!(func_002AEF40(&self->part_set) < (float)(u32)target3->unk02))
                {
                    void* state = &self->unkcc0;
                    self->action_step++;
                    target3 = (Battle324870Object2*)self->unk268;
                    Battle324870Object3* target5 = (Battle324870Object3*)((s32)D_3E2C00 + self->unk2f90 * 0xC);
                    memcpy_guess((s32)&data, func_001F24C0(state, target5->unk00), 0x160);
                    data.unkb8 = func_001F24C0(state, target5->unk04);
                    data.unk124 = self;
                    data.unk128 = 1;
                    data.unk12c = self->action;
                    self->unk2f94 = (Battle324870Object*)func_003B62B0(self, &data, (s32)target3, 1, 1, 300.0f);

                    if ((Battle324870Object*)self->unk2f94 != 0)
                    {
                        func_003B6630((Battle324870Object*)self->unk2f94, (void*)func_001F24C0(state, target5->unk08));
                    }
                }

                break;
            case 1:
                Battle324870Object4* target4 = (Battle324870Object4*)((s32)self->action_data[value561] + 0x20);

                if (!(func_002AEF40(&self->part_set) < (float)(u32)target4->unk04))
                {
                    self->action_step++;
                    Battle324870Object* target2 = (Battle324870Object*)self->unk2f94;

                    if (target2 != 0)
                    {
                        target2->func_slot28();
                        self->unk2f94 = 0;
                    }
                }

                break;
        }
    }

    func_0027D8A0(self);
}

class Battle324B00Object;

class Battle324B00Object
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

void func_00324B00(BattleClass164480* self, u8 value, u8 value2)
{
    Battle324B00Object* target = (Battle324B00Object*)self->unk2f94;

    if (target != 0)
    {
        target->func_slot28();
        self->unk2f94 = 0;
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_00324B70(BattleClass164480* self)
{
    switch (self->record->character_id)
    {
        case 0x20B:
            self->unk2f90 = 0;
            break;
        case 0x233:
            self->unk2f90 = 1;
            break;
        case 0x234:
            self->unk2f90 = 2;
            break;
    }

    func_002A1390(self);
}

struct Battle324BE0Object;

struct Battle324BE0Object3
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
    u8 unk571;
    u8 unk572[0x686];
    s32 unkbf8[2279];
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    Battle324BE0Object* unk2fa0;
};

struct Battle324BE0Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle324BE0Object2
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

float func_002AEF40(void* object0);

extern u8 D_3E2BF0[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_002AEEA0(void* object0, void* object1);

s32 func_002AED60(void* object0, u8 value1);

s32 func_002AED30(void* object0);

float func_002AEF70(void* object0, float value1);

float func_002AED00(void* object0);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_00324BE0(Battle324BE0Object3* self)
{
    float scale;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
        {
            self->unk2f94 = -1;
            self->unk2f98 = -1;
            self->unk2f9c = -1;
            self->unk2fa0 = 0;
        }

        Battle324BE0Object* target = self->unk2fa0;

        if (is_other_object(target, 0) != 0)
        {
            target->unk3a9 = 1;
            target->unk360 = 0x3D124925;
            self->unk2fa0 = 0;
        }

        self->unk570 = 100;
    }

    switch (self->unk570)
    {
        case 0:
            Battle324BE0Object2* target2 = (Battle324BE0Object2*)(self->unkbf8[self->unk561] + 40);

            if (!(func_002AEF40(self->unk1f0) < (float)(u32)target2->unk02))
            {
                self->unk571 = target2->unk04;
                self->unk2fa0 = (Battle324BE0Object*)func_0027BF90(self, D_3E2BF0, 4, self->unk60, self->unk90, self->unk50, &self->unk2f94, 20.0f);
                resident_sound_play_at((ResidentSound*)g_sound, 0x206, (ResidentSoundEmitter*)self->unk28c, 0, 0, 0x7F, 0);
                resident_sound_play_at((ResidentSound*)g_sound, 0x20D, (ResidentSoundEmitter*)self->unk28c, 0, 0, 0x7F, 0);
                self->unk570++;
            }

            break;
        case 1:
            func_002AEEA0(self->unk1f0, &scale);

            if (!(scale < 1.0f))
            {
                self->unk570++;
                func_002AED60(self->unk1f0, 1);
            }

            break;
        case 2:
            if (D_1B6468->unk68->unk01 < 5)
            {
                if (func_002AED30(self->unk1f0) != 0)
                {
                    self->unk571--;

                    if (self->unk571 > 0)
                    {
                        func_002AEF70(self->unk1f0, 61.0f);
                    }
                    else
                    {
                        func_002AED60(self->unk1f0, 0);
                        self->unk570++;
                    }

                    func_002AED00(self->unk1f0);
                }
            }
            else
            {
                func_002AED60(self->unk1f0, 0);
                func_002AED00(self->unk1f0);
                self->unk570++;
            }

            break;
        default:
            if (func_002AEF10(self->unk1f0) != 0)
            {
                self->unk2fa0 = 0;
            }

            break;
    }

    func_0027D8A0(self);
}

void func_002ABCA0(void* object0);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_00324EB0(BattleClass1645D0* self)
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00324F70);

void func_002A1390(void* object0);

void func_00325030(BattleClass1645D0* self)
{
    switch (self->record->character_id)
    {
        case 0x65:
            self->unk2f90 = 0;
            break;
        case 0x152:
            self->unk2f90 = 1;
            break;
        case 0x153:
            self->unk2f90 = 2;
            break;
        case 340:
            self->unk2f90 = 3;
            break;
        case 0x155:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_003250E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00325300);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00325520);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00325660);

class Battle3258E0Object2;

struct Battle3258E0Object4
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[881];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    s32 unkbf8[50];
    u8 unkcc0[8916];
    Battle3258E0Object2* unk2f94;
    u8 unk2f98[1];
};

struct Battle3258E0Object
{
    u8 unk00[0x2];
    u16 unk02;
};

class Battle3258E0Object2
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

struct Battle3258E0Object3
{
    u8 unk00[0x4];
    u16 unk04;
};

struct Battle3258E0Object5
{
    u8 unk00[0x10];
};

float func_002AEF40(void* object0);

extern u8 D_3E2BE0[];

s32 func_00325660(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

void func_00325520(void* object0, s32 value1, void* object2, float value3, float value4, float value5);

s32 memset_guess(s32 value0, s32 value1, s32 value2);

void func_003250E0(void* object0, void* object1, float value2);

void func_002AAAE0(void* object0, u32 value1, float value2);

void func_0027D8A0(void* object0);

void func_003258E0(Battle3258E0Object4* self)
{
    FieldVec4A vector;
    Battle3258E0Object5 data;
    FieldVec4A vector2;
    FieldVec4A vector3;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
        case 0:
            Battle3258E0Object* target4 = (Battle3258E0Object*)(self->unkbf8[self->unk561] + 0x20);

            if (!(func_002AEF40(self->unk1f0) < (float)(u32)target4->unk02))
            {
                clear_vector((LibVector4*)&vector);
                vector.z = 1.0f;
                lib_quaternion_from_euler((FieldVec4B*)&data, (float*)&vector);
                Battle3258E0Object2* target = self->unk2f94;

                if (target != 0)
                {
                    if (target->unk61 == 0)
                    {
                        target->func_slot60();
                    }

                    Battle3258E0Object2* target6 = self->unk2f94;
                    vector2.x = target6->unk9c;
                    vector2.y = target6->unkac;
                    vector2.z = target6->unkbc;
                    vector2.w = 1.0f;
                }
                else
                {
                    vector2 = self->unk60;
                }

                void* result = (void*)func_00325660(self, D_3E2BE0, &vector2, &data, self->unk50, 0, 0.0f);

                if (result != 0)
                {
                    func_003B3060(result, (void*)func_001F24C0(self->unkcc0, 0x1D), 1);
                }

                func_00325520(self, 0x28706080, &vector2, 20.0f, 0.25f, 100.0f);
                memset_guess((s32)self->unk2f98, 0, 0x2C);
                self->unk570++;
            }

            break;
        case 1:
            if (!(func_002AEF40(self->unk1f0) < 130.0f))
            {
                self->unk570++;
            }

            Battle3258E0Object2* target2 = self->unk2f94;

            if (target2 != 0)
            {
                if (target2->unk61 == 0)
                {
                    target2->func_slot60();
                }

                Battle3258E0Object2* target3 = self->unk2f94;
                vector3.x = target3->unk9c;
                vector3.y = target3->unkac;
                vector3.z = target3->unkbc;
                vector3.w = 1.0f;
                func_003250E0(self, &vector3, 300.0f);
            }

            break;
        case 2:
            Battle3258E0Object3* target5 = (Battle3258E0Object3*)(self->unkbf8[self->unk561] + 0x20);

            if (!(func_002AEF40(self->unk1f0) < (float)(u32)target5->unk04))
            {
                self->unk570++;
                func_002AAAE0(self, 0x180, 1200.0f);
            }

            break;
    }

    func_0027D8A0(self);
}

struct Battle325BD0Object4
{
    u8 unk00[0x10];
};

struct Battle325BD0Object5
{
    u8 unk00[0x10];
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E2BB0[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

float func_002AEF40(void* object0);

float func_004CCBE0(void* object0, void* object1);

extern u8 D_3E2BC0[];

void func_00325300(void* object0, void* object1, void* object2, void* object3, void* object4, float value5);

void func_0027D8A0(void* object0);

void func_00325BD0(BattleClass164720* self)
{
    FieldVec4A vector;
    Battle325BD0Object4 data;
    Battle325BD0Object5 data2;
    u8 state;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;

        BattleEffect* target = self->unk2fc4.get();

        if (is_other_object(target, 0) != 0)
        {
            target->unk3a9 = 1;
            target->unk360 = 0.035714287f;
            self->unk2fc4.object = 0;
        }
    }

    u8 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            self->unk2fc4.object = (BattleEffect*)((BattleEffect*)func_0027BD10(self, D_3E2BB0, &self->position, &self->rotation, (s32)self->model, &self->unk2fc4.slot, 0.0f));
            state = self->action_step + 1;
            self->action_step = state;
            break;
        case 1:
            if (!(func_002AEF40(&self->part_set) < 75.0f))
            {
                resident_sound_play_at((ResidentSound*)g_sound, 0x214, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
                state = self->action_step + 1;
                self->action_step = state;
                break;
            }

            break;
        case 2:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[0];
            float result = func_002AEF40(&self->part_set);
            u16 value2 = timing->start_frame;
            float scale = (float)(u32)value2;

            if (!(result < scale))
            {
                lib_matrix_to_quaternion((FieldVec4B*)&data2, (LibMatrix44Value*)(((s32)self->sound_emitter + 0x90)));
                func_004CCBE0(&data2, &data);
                vector = self->position;
                vector.y -= 50.0f;
                func_00325300(self, D_3E2BC0, &vector, &data, &self->rotation, 700.0f);
                resident_sound_play_at((ResidentSound*)g_sound, 0x20D, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
                state = self->action_step + 1;
                self->action_step = state;
                break;
            }

            break;
    }

    func_0027D8A0(self);
}

void func_0027D8A0(void* object0);

void func_00325E20(BattleClass164720* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    u8 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            self->action_step = value570 + 1;
            break;
    }

    func_0027D8A0(self);
}

extern u8 D_3E2BA0[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E3860[];

float func_002AEF40(void* object0);

void func_002AAAC0(void* object0, float value1);

void func_0027D8A0(void* object0);

void func_00325E80(BattleClass164720* self)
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
                self->unk2fd4.object = (BattleClass170160*)func_0027BF90(self, D_3E2BA0, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2fd4.slot, 0.0f);

                BattleClass170160* target = self->unk2fd4.get();

                if (is_other_object(target, 0) != 0)
                {
                    target->unk3aa = 1;
                    target->unk33c = lib_find_named_entry((LibEntryManager*)target->model, (char*)D_3E3860);
                }

                self->action_step++;
                break;
            case 1:
                BattleActionTiming* timing = &self->action_data[value561]->timings[1];
                float result = func_002AEF40(&self->part_set);
                u16 value2 = timing->start_frame;

                if (!(result < (float)(u32)value2))
                {
                    func_002AAAC0(self, timing->end_frame - (value2 & 0xFFFF));
                    self->action_step++;
                }

                break;
        }
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00326030);

extern u8 D_3E3CE0[];

void func_002A1390(void* object0);

void func_00326160(BattleClass164720* self)
{
    switch (self->record->character_id)
    {
        case 0x40:
            self->unk2f90 = 0;
            break;
        case 0x18A:
            self->unk2f90 = 1;
            break;
        case 0x18B:
            self->unk2f90 = 2;
            break;
        case 0x18C:
            self->unk2f90 = 3;
            break;
        case 0x18D:
            self->unk2f90 = 4;
            break;
        case 0x25B:
        case 0x277:
            self->unk2f90 = 5;
            break;
    }

    self->unk2f94 = lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E3CE0);
    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00326250);

extern u8 D_3E29B0[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

float func_002AEF40(void* object0);

void func_0027D8A0(void* object0);

void func_003264E0(BattleClass164870* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    u8 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            func_0027BF90(self, D_3E29B0, 4, &self->position, &self->rotation, (s32)self->model, 0, 30.0f);
            self->action_step++;
            break;
        case 1:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[0];
            float result = func_002AEF40(&self->part_set);
            u16 value2 = timing->start_frame;
            float scale = (float)(u32)value2;

            if (!(result <= scale))
            {
                resident_sound_play_at((ResidentSound*)g_sound, 0x206, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
                resident_sound_play_at((ResidentSound*)g_sound, 0x1CD, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
                self->action_step++;
            }

            break;
    }

    func_0027D8A0(self);
}

struct Battle326640Object2;

struct Battle326640Object2
{
    u8 unk00[0x1F0];
    u8 unk1f0[426];
    s8 unk39a;
};

void func_002AE510(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

float func_002AEF40(void* object0);

extern u8 D_3E29A0[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0027D8A0(void* object0);

void func_00326640(BattleClass164870* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk2fb4.object = 0;
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            func_002AE510(self, 5, 1, 1, 0);
            self->action_step++;
            break;
        case 1:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[1];

            if (!(func_002AEF40(&self->part_set) < (float)(u32)timing->start_frame - 31.0f))
            {
                FieldVec4A vector = self->position;
                vector.y += 50.0f;
                self->unk2fb4.object = (BattleClass170160*)func_0027BF90(self, D_3E29A0, 4, &vector, &self->rotation, (s32)self->model, &self->unk2fb4.slot, 45.0f);

                if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fb4.pool, self->unk2fb4.slot, self->unk2fb4.serial) == 0)
                {
                    self->unk2fb4.slot = -1;
                    self->unk2fb4.serial = -1;
                    self->unk2fb4.pool = -1;
                    self->unk2fb4.object = 0;
                }

                Battle326640Object2* target = (Battle326640Object2*)self->unk2fb4.object;

                if (is_other_object(target, 0) != 0)
                {
                    func_002AE510(target, 3, 1, 1, 0);
                    ((Battle326640Object2*)(Battle326640Object2*)self->unk2fb4.object)->unk39a = 2;
                }

                self->action_step++;
            }

            break;
        case 2:
            BattleActionTiming* timing2 = &self->action_data[self->action]->timings[1];

            if (!(func_002AEF40(&self->part_set) < (float)(u32)timing2->start_frame))
            {
                if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fb4.pool, self->unk2fb4.slot, self->unk2fb4.serial) == 0)
                {
                    self->unk2fb4.slot = -1;
                    self->unk2fb4.serial = -1;
                    self->unk2fb4.pool = -1;
                    self->unk2fb4.object = 0;
                }

                if (is_other_object((Battle326640Object2*)self->unk2fb4.object, 0) != 0)
                {
                    *(s32*)((u8*)self + 0x2FEC) = resident_sound_play_at((ResidentSound*)g_sound, 0x1EE, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x40, 0);
                    self->unk2fec[1] = resident_sound_play_at((ResidentSound*)g_sound, 0x201, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x40, 0xE10);
                }

                self->action_step++;
            }

            break;
        case 3:
            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fb4.pool, self->unk2fb4.slot, self->unk2fb4.serial) == 0)
            {
                self->unk2fb4.slot = -1;
                self->unk2fb4.serial = -1;
                self->unk2fb4.pool = -1;
                self->unk2fb4.object = 0;
            }

            Battle326640Object2* target2 = (Battle326640Object2*)self->unk2fb4.object;

            if (is_other_object(target2, 0) != 0)
            {
                BattleActionTiming* timing3 = &self->action_data[self->action]->timings[0];

                if (!(func_002AEF40(target2->unk1f0) < (float)(u32)timing3->end_frame))
                {
                    for (s32 i = 0; i < 2; i++)
                    {
                        s32 value2fec = *(s32*)((u8*)self + i * 4 + 0x2FEC);

                        if (value2fec >= 0)
                        {
                            resident_sound_stop((ResidentSound*)g_sound, value2fec, 0xF);
                            *(s32*)((u8*)self + i * 4 + 0x2FEC) = -1;
                        }
                    }

                    self->action_step++;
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00326A40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00326ED0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_00327120(BattleClass164870* self, u8 value)
{
    BattleClass164870* self2 = self;

    if (value == 8)
    {
        BattleModelEffect* target = self2->unk2f94.get();

        if (is_other_object(target, 0) != 0)
        {
            target->unk3a9 = 1;
            target->unk360 = 0.25f;
            self2->unk2f94.object = 0;
            self2->unk2fdc = 0;
            self2->unk2fe0 = 0;
        }
    }

    BattleClass170160* target2 = self2->unk2fb4.get();

    if (is_other_object(target2, 0) != 0)
    {
        target2->unk3a9 = 1;
        target2->unk360 = 0.25f;
        self2->unk2fb4.object = 0;
    }

    BattleModelEffect* target3 = self2->unk2fa4.get();

    if (is_other_object(target3, 0) != 0)
    {
        target3->unk3a9 = 1;
        target3->unk360 = 0.25f;
        self2->unk2fa4.object = 0;
    }

    for (s32 i = 0; i < 2; i++)
    {
        s32 value2fec = self2->unk2fec[i];

        if (value2fec >= 0)
        {
            resident_sound_stop((ResidentSound*)g_sound, value2fec, 10);
            self2->unk2fec[i] = -1;
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_003272E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_003274C0);

class Battle327690Object;

struct Battle327690Object2
{
    s32 unk00;
    u8 unk04[0x2FC0];
    Battle327690Object* unk2fc4[1];
};

class Battle327690Object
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

extern u8 D_164870[];
extern u8 D_15F780[];

void func_002A8300(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00327690(Battle327690Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_164870;

        for (s32 i = 0; i < 4; i++)
        {
            Battle327690Object* target = self->unk2fc4[i];

            if (target != 0)
            {
                target->func_slot58();
                self->unk2fc4[i] = 0;
            }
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00327750);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00327A20);

struct Battle327D40Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x134];
    u8 unk220[160];
    s32 unk2c0;
};

extern u8 D_1670B0[];
extern u8 D_1670D0[];
extern u8 D_16710C[];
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
void* func_00327D40(Battle327D40Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1670B0;
        self->unke8 = (s32)D_1670D0;
        self->unk2c0 = (s32)D_16710C;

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00327E30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00328270);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_003284A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_003285B0);

float func_00327750(void* object0, s32 value1, u8 value2, float value3);

void func_0027F800(void* object0);

void func_00328860(BattleClass1649C0* self)
{
    float scale;

    if (self->unk544_bits.bit5 != 0)
    {
        BattleData_68* target = D_1B6468->unk68;

        if (target->unk02 == 0 && target->unk01 < 9 && !(self->unk2f94 <= 0.0f))
        {
            if (self->unk2f90 >> 4 == 0)
            {
                scale = 200.0f;
            }
            else
            {
                scale = 100.0f;
            }

            func_00327750(self, 1, self->action, scale);
            self->unk2f94 -= g_frame_ticks;
        }

        func_0027F800(self);
    }
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_00328920(BattleClass1649C0* self)
{
    BattleEffect* target = self->unk2f98.get();

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0.25f;
        self->unk2f98.object = 0;
    }
}

void func_002A1390(void* object0);

void func_003289B0(BattleClass1649C0* self)
{
    switch (self->record->character_id)
    {
        case 0x2F:
            self->unk2f90 = 0;
            break;
        case 0x13A:
            self->unk2f90 = 1;
            break;
        case 0x13B:
            self->unk2f90 = 2;
            break;
        case 0x13C:
            self->unk2f90 = 3;
            break;
        case 0x13D:
            self->unk2f90 = 4;
            break;
        case 0x256:
        case 0x272:
            self->unk2f90 = 5;
            break;
        case 0x63:
            self->unk2f90 = 0x10;
            break;
        case 0x13E:
            self->unk2f90 = 0x11;
            break;
        case 0x13F:
            self->unk2f90 = 0x12;
            break;
        case 320:
            self->unk2f90 = 0x13;
            break;
        case 0x141:
            self->unk2f90 = 20;
            break;
    }

    func_002A1390(self);
}

struct Battle328B00Object2;
class Battle328B00Object3;

struct Battle328B00Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

class Battle328B00Object3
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

extern u8 D_3E2820[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

s32 func_002AEF10(void* object0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0027D8A0(void* object0);

void func_00328B00(BattleClass164B10* self)
{
    FieldVec4A vector;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk2fa0.object = 0;
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[1];

            if (!(func_002AEF40(&self->part_set) < (float)(u32)timing->start_frame))
            {
                self->action_step++;

                if ((Battle328B00Object3*)self->unk2f98 != 0)
                {
                    self->unk2fa0.object = (BattleClass170160*)((Battle328B00Object2*)func_0027BF90(self, D_3E2820, 4, 0, &self->rotation, (s32)self->model, &self->unk2fa0.slot, 20.0f));
                }
            }

            break;
        case 1:
            if (!(func_002AEF40(&self->part_set) < 35.0f))
            {
                self->unk2fb4 = resident_sound_play_at((ResidentSound*)g_sound, 0x203, (ResidentSoundEmitter*)(Battle328B00Object3*)self->unk2f98, 0, 0, 90, -0xBB8);
                self->action_step++;
            }

            break;
        case 2:
            if (!(func_002AEF40(&self->part_set) < 72.0f))
            {
                s32 value2fb4 = self->unk2fb4;

                if (value2fb4 >= 0)
                {
                    resident_sound_stop((ResidentSound*)g_sound, value2fb4, 0);
                    self->unk2fb4 = -1;
                }
            }

            if (func_002AEF10(&self->part_set) != 0)
            {
                self->unk2fa0.object = 0;
            }

            break;
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa0.pool, self->unk2fa0.slot, self->unk2fa0.serial) == 0)
    {
        self->unk2fa0.slot = -1;
        self->unk2fa0.serial = -1;
        self->unk2fa0.pool = -1;
        self->unk2fa0.object = 0;
    }

    if (is_other_object((Battle328B00Object2*)self->unk2fa0.object, 0) != 0)
    {
        Battle328B00Object3* target = (Battle328B00Object3*)self->unk2f98;

        if (target->unk61 == 0)
        {
            target->func_slot60();
        }

        Battle328B00Object3* target2 = (Battle328B00Object3*)self->unk2f98;
        vector.x = target2->unk9c;
        vector.y = target2->unkac;
        vector.z = target2->unkbc;
        vector.w = 1.0f;
        vector.y += 135.0f;
        ((Battle328B00Object2*)(Battle328B00Object2*)self->unk2fa0.object)->unk60 = vector;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00328DA0);

s32 func_001F24C0(void* object0, s32 value1);

s32 func_003ACE50(void* object0, void* object1);

void func_002ABCA0(void* object0);

float func_002AEF40(void* object0);

extern u8 D_3E2810[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_00328F90(BattleClass164B10* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
        self->unk2fa0.object = 0;
    }

    u8 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            self->unk2fb0 = func_003ACE50(self, (void*)func_001F24C0(&self->unkcc0, 0x1B));
            func_002ABCA0(self);
            self->action_step++;
            break;
        case 1:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[1];
            float result = func_002AEF40(&self->part_set);
            u16 value2 = timing->start_frame;
            float scale = (float)(u32)value2;

            if (!(result < scale))
            {
                self->unk2fa0.object = (BattleClass170160*)func_0027BF90(self, D_3E2810, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2fa0.slot, 20.0f);
                self->action_step++;
            }

            break;
        default:
            if (!!func_002AEF10(&self->part_set))
            {
                self->unk545_bits.bit2 = 1;
                self->unk545_bits.bit3 = 1;
                self->unk2fa0.object = 0;
            }

            break;
    }

    func_0027D8A0(self);
}

class Battle329120Object;
class Battle329120Object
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

float func_002628E0(void* object0, void* object1, s32 value2);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_00329120(BattleClass164B10* self, u8 value, u8 value2)
{
    s32 state = value2;

    if (state == 0xC)
    {
        Battle329120Object* target = (Battle329120Object*)self->unk2f94;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2f94 = 0;
        }
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fa0.pool, self->unk2fa0.slot, self->unk2fa0.serial) == 0)
    {
        self->unk2fa0.slot = -1;
        self->unk2fa0.serial = -1;
        self->unk2fa0.pool = -1;
        self->unk2fa0.object = 0;
    }

    BattleClass170160* target2 = self->unk2fa0.object;

    if (is_other_object(target2, 0) != 0)
    {
        target2->unk3a9 = 1;
        target2->unk360 = 0.035714287f;
        self->unk2fa0.object = 0;
    }

    if (state == 0xD)
    {
        void* value2fb0 = (void*)self->unk2fb0;

        if (value2fb0 != 0)
        {
            func_002628E0(D_1B6468->unk18->unkb8, value2fb0, 0);
            self->unk2fb0 = 0;
        }
    }

    s32 value2fb4 = self->unk2fb4;

    if (value2fb4 >= 0)
    {
        resident_sound_stop((ResidentSound*)g_sound, value2fb4, 0);
    }

    func_0028BDB0(self, value, value2);
}

extern u8 D_3E1DC0[];
extern u8 D_3E3D60[];

void func_002A1390(void* object0);

void func_00329260(BattleClass164B10* self)
{
    switch (self->record->character_id)
    {
        case 0x20:
            self->unk2f90 = 0;
            break;
        case 250:
            self->unk2f90 = 1;
            break;
        case 0xFB:
            self->unk2f90 = 2;
            break;
        case 0xFC:
            self->unk2f90 = 3;
            break;
        case 0xFD:
            self->unk2f90 = 4;
            break;
    }

    self->unk2f98 = lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E1DC0);
    self->unk2f9c = (s32)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E3D60);
    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00329330);

class Battle329610Object;
struct Battle329610Object7;
struct Battle329610Object4;

class Battle329610Object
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

    u8 unk04[0x2C];
    Battle329610Object7* unk30;
    Battle329610Object4* unk34;
};

struct Battle329610Object6
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleClass164C60* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

struct Battle329610Object7
{
    u8 unk00[0xB88];
    s8 unkb88;
};

struct Battle329610Object4
{
    u8 unk00[0x90];
    FieldVec4A unk90;
    FieldVec4A unka0;
    FieldVec4A unkb0;
};

void func_002AE510(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

float func_002AEF40(void* object0);

s32 func_001F24C0(void* object0, s32 value1);

s32 memcpy_guess(s32 value0, s32 value1, s32 value2);

s32 func_003B62B0(void* object0, void* object1, s32 value2, s32 value3, s32 value4, float value5);

void func_003B6630(void* object0, void* object1);

void func_0027D8A0(void* object0);

void func_00329610(BattleClass164C60* self)
{
    Battle329610Object6 data;
    FieldVec4A vector;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        Battle329610Object* target = (Battle329610Object*)self->unk2f94;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2f94 = 0;
        }

        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            func_002AE510(self, 2, 1, 1, 0);
            self->action_step++;
            break;
        case 1:
            BattleActionTiming* timing = &self->action_data[self->action]->timings[0];

            if (!(func_002AEF40(&self->part_set) < (float)(u32)timing->start_frame))
            {
                void* state = &self->unkcc0;
                self->action_step++;
                s32 value268 = (s32)self->unk268;
                memcpy_guess((s32)&data, func_001F24C0(state, 0x1B), 0x160);
                data.unkb8 = func_001F24C0(state, 0x13);
                data.unk124 = self;
                data.unk128 = 1;
                data.unk12c = self->action;
                self->unk2f94 = (Battle329610Object*)func_003B62B0(self, &data, value268, 2, 1, 180.0f);

                if ((Battle329610Object*)self->unk2f94 != 0)
                {
                    func_003B6630((Battle329610Object*)self->unk2f94, (void*)func_001F24C0(state, 0x1C));
                    ((Battle329610Object*)(Battle329610Object*)self->unk2f94)->unk30->unkb88 = 3;
                }
            }

            break;
        case 2:
            BattleActionTiming* timing2 = &self->action_data[self->action]->timings[0];

            if (!(func_002AEF40(&self->part_set) <= (float)(u32)timing2->end_frame))
            {
                self->action_step++;
                Battle329610Object* target2 = (Battle329610Object*)self->unk2f94;

                if (target2 != 0)
                {
                    target2->func_slot28();
                    self->unk2f94 = 0;
                }
            }

            if ((Battle329610Object*)self->unk2f94 != 0)
            {
                for (s32 i = 0; i < 3; i++)
                {
                    if ((battle_random() & 0xFF) <= 0x7F)
                    {
                        *(s32*)((u8*)&vector + i * 4) = 0;
                    }
                    else
                    {
                        *(float*)((u8*)&vector + i * 4) = 255.0f;
                    }
                }

                Battle329610Object4* target3 = ((Battle329610Object*)(Battle329610Object*)self->unk2f94)->unk34;
                target3->unk90 = vector;
                target3->unka0 = vector;
                target3->unkb0 = vector;
                target3->unk90.w = 1.0f / vector.w;
                float scale = vector.w;
                float scale2 = scale - scale;

                if (scale2 == 0.0f)
                {
                    scale2 = 1.0f;
                }

                target3->unkb0.w = 1.0f / scale2;
            }

            break;
    }

    func_0027D8A0(self);
}

extern u8 D_3E27F0[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

extern u8 D_3E3860[];

float func_00270810(void* object0, void* object1);

float func_002A0720(void* object0, s32 value1);

void func_00329960(BattleClass164C60* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->action_timer = 1.0f;
            self->unk2fb0 = self->target->position;
            self->action_step++;
            break;
        case 1:
            float scale2 = self->action_timer;
            scale2 -= 0.05f;

            if (scale2 <= 0.0f)
            {
                scale2 = 0.0f;
                BattleClass170160* target = (BattleClass170160*)func_0027BF90(self, D_3E27F0, 4, &self->unk2fb0, &self->rotation, 0, 0, 30.0f);

                if (target != 0)
                {
                    target->unk3aa = 1;
                    target->unk33c = lib_find_named_entry((LibEntryManager*)target->model, (char*)D_3E3860);
                    resident_sound_play_at((ResidentSound*)g_sound, 520, (ResidentSoundEmitter*)target->sound_emitter, 0, 0, 100, 0x7D0);
                }

                self->unk67c = 0.0f;
                self->action_step++;
            }

            vector.w = self->scale.w;
            vector.x = scale2;
            vector.y = scale2;
            vector.z = scale2;
            func_00270810(self, &vector);
            self->action_timer = scale2;
            break;
        case 2:
            float scale = self->unk67c + g_frame_ticks;
            self->unk67c = scale;

            if (!(scale < 40.0f))
            {
                self->action_step++;
            }

            break;
        case 3:
            float scale3 = self->action_timer;
            scale3 += 0.05f;

            if (!(scale3 < 1.0f))
            {
                scale3 = 1.0f;
                func_002A0720(self, 0);
                self->action_step++;
            }

            vector2.w = self->scale.w;
            vector2.x = scale3;
            vector2.y = scale3;
            vector2.z = scale3;
            func_00270810(self, &vector2);
            self->action_timer = scale3;
            break;
    }

    u8 value570 = self->action_step;

    if (value570 > 0 && value570 <= 3 && self->unk6b8 < 10.0f)
    {
        self->unk6b8 = 10.0f;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_00329BD0);

class Battle32A130Object;
class Battle32A130Object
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

float func_00270810(void* object0, void* object1);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_0032A130(BattleClass164C60* self, u8 value, u8 value2)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    s32 state = value2;

    if (state == 0xC)
    {
        Battle32A130Object* target = (Battle32A130Object*)self->unk2f94;

        if (target != 0)
        {
            target->func_slot28();
            self->unk2f94 = 0;
        }

        vector.x = 1.0f;
        vector.y = 1.0f;
        vector.z = 1.0f;
        vector.w = 1.0f;
        func_00270810(self, &vector);
    }

    if (state == 0xD)
    {
        vector2.x = 1.0f;
        vector2.y = 1.0f;
        vector2.z = 1.0f;
        vector2.w = 1.0f;
        func_00270810(self, &vector2);
    }

    if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f98.pool, self->unk2f98.slot, self->unk2f98.serial) == 0)
    {
        self->unk2f98.slot = -1;
        self->unk2f98.serial = -1;
        self->unk2f98.pool = -1;
        self->unk2f98.object = 0;
    }

    BattleEffect* target2 = self->unk2f98.object;

    if (is_other_object(target2, 0) != 0)
    {
        target2->unk3a9 = 1;
        target2->unk360 = 0.33333334f;
        self->unk2f98.object = 0;
    }

    func_0028BDB0(self, value, value2);
}

void func_002A1390(void* object0);

void func_0032A270(BattleClass164C60* self)
{
    switch (self->record->character_id)
    {
        case 0x1C:
            self->unk2f90 = 0;
            break;
        case 230:
            self->unk2f90 = 1;
            break;
        case 0xE7:
            self->unk2f90 = 2;
            break;
        case 0xE8:
            self->unk2f90 = 3;
            break;
        case 0xE9:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

struct Battle32A320Object
{
    u8 unk00[0x20];
    u8 unk20[96];
    FieldVec4A unk80;
    u8 unk90[0x20];
    FieldVec4A unkb0;
    u8 unkc0[0x50];
    FieldVec4A unk110;
    u8 unk120[0x120];
    float unk240;
    u8 unk244[0xAC];
    float unk2f0;
};

float func_004CF5E0(void* object0);

void func_004CCC50(void* object0, void* object1, float value2);

float func_003C9480(void* object0);

void func_0032A320(Battle32A320Object* value)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    float value240;
    FieldVec4A vector3;
    BattleData_68* target;
    target = D_1B6468->unk68;

    if (target->unk02 == 0 && target->unk01 < 9)
    {
        vector = value->unk80;
        vector.y += value->unk2f0;
        value->unk2f0 += 0.98f * g_frame_ticks;
        value->unk80 = vector;
        vector = value->unk110;
        value240 = value->unk240;
        vector.x *= value240;
        vector.y *= value240;
        vector.z *= value240;
        vector.w *= value240;
        vector3 = vector;
        vector.y += value->unk2f0;
        func_004CF5E0(&vector);
        func_004CCC50(&vector2, &vector, 0.0f);
        value->unkb0 = vector2;
    }

    func_003C9480(value->unk20);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_0032A420);

struct Battle32A730Object
{
    u8 unk00[0x1C];
    s32 unk1c;
    s32 unk20;
    u8 unk24[0xCC];
    u8 unkf0[24];
    s32 unk108;
    u8 unk10c[0x134];
    u8 unk240[160];
    s32 unk2e0;
};

extern u8 D_161FA0[];
extern u8 D_161FAC[];
extern u8 D_161FCC[];
extern u8 D_162008[];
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
void* func_0032A730(Battle32A730Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk1c = (s32)D_161FA0;
        self->unk20 = (s32)D_161FAC;
        self->unk108 = (s32)D_161FCC;
        self->unk2e0 = (s32)D_162008;

        if (&self->unk20 != 0)
        {
            self->unk20 = (s32)D_170260;
            self->unk108 = (s32)D_170280;
            self->unk2e0 = (s32)D_1702BC;

            if (self->unk240 != 0)
            {
                self->unk2e0 = (s32)D_15EE20;
            }

            if (&self->unk20 != 0)
            {
                self->unk20 = (s32)D_16F5E0;
                self->unk108 = (s32)D_16F600;
                func_003B5F70(self->unkf0, 0);
                func_002710B0(&self->unk20, 0);
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle32A830Object
{
    u8 unk00[0x1C];
    s32 unk1c;
    s32 unk20;
    u8 unk24[0xCC];
    u8 unkf0[24];
    s32 unk108;
    u8 unk10c[0x134];
    u8 unk240[160];
    s32 unk2e0;
};

extern u8 D_164DB0[];
extern u8 D_164DBC[];
extern u8 D_164DDC[];
extern u8 D_164E18[];
extern u8 D_161FA0[];
extern u8 D_161FAC[];
extern u8 D_161FCC[];
extern u8 D_162008[];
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
void* func_0032A830(Battle32A830Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk1c = (s32)D_164DB0;
        self->unk20 = (s32)D_164DBC;
        self->unk108 = (s32)D_164DDC;
        self->unk2e0 = (s32)D_164E18;

        if (self != 0)
        {
            self->unk1c = (s32)D_161FA0;
            self->unk20 = (s32)D_161FAC;
            self->unk108 = (s32)D_161FCC;
            self->unk2e0 = (s32)D_162008;

            if (&self->unk20 != 0)
            {
                self->unk20 = (s32)D_170260;
                self->unk108 = (s32)D_170280;
                self->unk2e0 = (s32)D_1702BC;

                if (self->unk240 != 0)
                {
                    self->unk2e0 = (s32)D_15EE20;
                }

                if (&self->unk20 != 0)
                {
                    self->unk20 = (s32)D_16F5E0;
                    self->unk108 = (s32)D_16F600;
                    func_003B5F70(self->unkf0, 0);
                    func_002710B0(&self->unk20, 0);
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_0032A960);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_0032ACC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_0032AF80);

class Battle32B250Object;

class Battle32B250Object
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

void func_0028BDB0(void* object0, u32 value1, s32 value2);

void func_0032B250(BattleClass164E60* self, s32 value, s32 value2)
{
    if ((value2 & 0xFF) == 0xC)
    {
        for (s32 i = 0; i < 3; i++)
        {
            Battle32B250Object* target = (Battle32B250Object*)self->unk2f94[i];

            if (target != 0)
            {
                target->func_slot28();
                self->unk2f94[i] = 0;
            }
        }
    }

    func_0028BDB0(self, value, value2);
}

class Battle32B2F0Object;

struct Battle32B2F0Object2Bits544
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle32B2F0Object2
{
    u8 unk00[0x214];
    Battle32B2F0Object* unk214[204];
    union
    {
        u8 unk544;
        Battle32B2F0Object2Bits544 unk544_bits;
    };
    u8 unk545[0x2A5B];
    float unk2fa0;
};

class Battle32B2F0Object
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

};

extern s32 D_3E27B0[];

void func_0027F800(void* object0);

void func_0032B2F0(Battle32B2F0Object2* self)
{
    if (self->unk544_bits.bit5 != 0)
    {
        BattleData_68* target2 = D_1B6468->unk68;

        if (target2->unk02 == 0 && target2->unk01 < 9 && 0.0f < self->unk2fa0)
        {
            for (s32 i = 0; i < 3; i++)
            {
                Battle32B2F0Object* target = self->unk214[D_3E27B0[i]];

                if (target != 0)
                {
                    target->func_slot60();
                }
            }

            self->unk2fa0 -= g_frame_ticks;
        }

        func_0027F800(self);
    }
}

void func_002A1390(void* object0);

void func_0032B3D0(BattleClass164E60* self)
{
    switch (self->record->character_id)
    {
        case 0x1A:
            self->unk2f90 = 0;
            break;
        case 0xDE:
            self->unk2f90 = 1;
            break;
        case 0xDF:
            self->unk2f90 = 2;
            break;
        case 0xE0:
            self->unk2f90 = 3;
            break;
        case 0xE1:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_0032B480);

extern u8 D_3E2790[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E2F58[];

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_0032B770(BattleClass164FB0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->unk2fa0.object = (BattleEffect*)((BattleEffect*)func_0027BD10(self, D_3E2790, 0, 0, (s32)self->model, &self->unk2fa0.slot, 0.0f));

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
                self->unk2f9c = (s32)((LibScene*)target->model)->func_00473040((char*)D_3E2F58);
            }

            resident_sound_play_at((ResidentSound*)g_sound, 0x247, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
            self->action_step++;
            break;
        default:
            if (func_002AEF10((void*)((s32)self + 0x1F0)) != 0)
            {
                self->unk2fa0.object = 0;
                self->unk2f9c = 0;
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_0032B8B0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_0032BB60(BattleClass164FB0* self, u8 value, u8 value2)
{
    if (value2 == 0xC)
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
            self->unk2f9c = 0;
        }
    }

    func_0028BDB0(self, value, value2);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_0032BC30);

void func_002A1390(void* object0);

extern u8 D_3E2F58[];

extern u8 D_3E3CE8[];

void func_0032BF90(BattleClass164FB0* self)
{
    switch (self->record->character_id)
    {
        case 0xB:
            self->unk2f90 = 0;
            break;
        case 0x8E:
            self->unk2f90 = 1;
            break;
        case 0x8F:
            self->unk2f90 = 2;
            break;
        case 0x90:
            self->unk2f90 = 3;
            break;
        case 0x91:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
    self->unk2f94 = (s32)((LibScene*)self->model)->func_00473040((char*)D_3E2F58);
    self->unk2f98 = (s32)((LibScene*)self->model)->func_00473040((char*)D_3E3CE8);
    self->unk2f9c = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_0032C070);

struct Battle32C3D0Object
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x228];
    s32 unk298;
    u8 unk29c[0x4];
    float unk2a0;
    u8 unk2a4[0xC];
    u8 unk2b0[432];
    u8 unk460[1];
};

u8 func_003B31B0(void* object0, void* object1, s32 value2);

float func_003AD3C0(void* object0, void* object1, void* object2, s32 value3, void* object4, s32 value5, float value6, float value7);

s32 func_0032C3D0(Battle32C3D0Object* self, void* object, s32 value)
{
    if (func_003B31B0(self, object, value) == 0)
    {
        return 0;
    }

    FieldVec4A vector = self->unk60;
    float result = func_003AD3C0(&vector, self->unk2b0, self->unk460, 0, 0, 1, 1300.0f, 100.0f);

    if (!(result < 0.0f))
    {
        self->unk2a0 = 0.02f * result;
        self->unk298 = 0;
    }
    else
    {
        self->unk2a0 = 26.0f;
        self->unk298 = 1;
    }

    return 1;
}

void func_002ABCA0(void* object0);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_0032C490(BattleClass165160* self)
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_0032C550);

/** @brief Destroy the object. */
BattleClass165100::~BattleClass165100()
{
}

float func_002AEF40(void* object0);

extern u8 D_3E2750[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E3CE8[];

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_0032C910(BattleClass165160* self)
{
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
                self->unk2f90.object = (BattleClass170160*)func_0027BF90(self, D_3E2750, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2f90.slot, 10.0f);
                self->action_step++;
            }

            break;
        case 1:
            if (!(func_002AEF40(&self->part_set) < 40.0f))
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
                    resident_sound_play_at((ResidentSound*)g_sound, 0x206, (ResidentSoundEmitter*)(lib_find_named_entry((LibEntryManager*)target->model, (char*)D_3E3CE8)), 0, 0, 0x7F, 0);
                }

                self->action_step++;
            }

            break;
        case 2:
            if (!(func_002AEF40(&self->part_set) < 96.0f))
            {
                if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f90.pool, self->unk2f90.slot, self->unk2f90.serial) == 0)
                {
                    self->unk2f90.slot = -1;
                    self->unk2f90.serial = -1;
                    self->unk2f90.pool = -1;
                    self->unk2f90.object = 0;
                }

                BattleClass170160* target2 = self->unk2f90.object;

                if (is_other_object(target2, 0) != 0)
                {
                    resident_sound_play_at((ResidentSound*)g_sound, 490, (ResidentSoundEmitter*)(lib_find_named_entry((LibEntryManager*)target2->model, (char*)D_3E3CE8)), 0, 0, 110, -0xDAC);
                }

                self->action_step++;
            }

            break;
        default:
            if (func_002AEF10(&self->part_set) != 0)
            {
                self->unk2f90.object = 0;
            }

            break;
    }

    func_0027D8A0(self);
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, s32 value2);

void func_0032CBC0(BattleClass165160* self, u8 value, s32 value2)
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_0032CC80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_0032D070);

struct Battle32D740Object
{
    u8 unk00[0x1C];
    s32 unk1c;
    s32 unk20;
    u8 unk24[0x28C];
    u8 unk2b0[24];
    s32 unk2c8;
    u8 unk2cc[0x1B4];
    u8 unk480[160];
    s32 unk520;
};

extern u8 D_161EF0[];
extern u8 D_161EFC[];
extern u8 D_161F20[];
extern u8 D_161F5C[];
extern u8 D_1701D0[];
extern u8 D_1701F4[];
extern u8 D_170230[];
extern u8 D_15EE20[];
extern u8 D_16F580[];
extern u8 D_16F5A4[];

void func_003B5F70(void* object0, s32 value1);

void func_002AEB40(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0032D740(Battle32D740Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk1c = (s32)D_161EF0;
        self->unk20 = (s32)D_161EFC;
        self->unk2c8 = (s32)D_161F20;
        self->unk520 = (s32)D_161F5C;

        if (&self->unk20 != 0)
        {
            self->unk20 = (s32)D_1701D0;
            self->unk2c8 = (s32)D_1701F4;
            self->unk520 = (s32)D_170230;

            if (self->unk480 != 0)
            {
                self->unk520 = (s32)D_15EE20;
            }

            if (&self->unk20 != 0)
            {
                self->unk20 = (s32)D_16F580;
                self->unk2c8 = (s32)D_16F5A4;
                func_003B5F70(self->unk2b0, 0);
                func_002AEB40(&self->unk20, 0);
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_0032D840);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_0032DDE0);

void func_002ABCA0(void* object0);

extern u8 D_3E2730[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

float func_002AEF40(void* object0);

s32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_0032DFC0(BattleClass1652B0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            func_002ABCA0(self);
            self->unk2f90.object = (BattleClass170160*)func_0027BF90(self, D_3E2730, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2f90.slot, 20.0f);
            self->action_step++;
            break;
        case 1:
            if (!(func_002AEF40(&self->part_set) < 37.0f))
            {
                resident_sound_play_at((ResidentSound*)g_sound, 0x209, (ResidentSoundEmitter*)self->sound_emitter, 0, 0, 0x7F, 0);
                self->action_step++;
            }

            break;
        default:
            if (func_002AEF10(&self->part_set) != 0)
            {
                self->unk545_bits.bit2 = 1;
                self->unk545_bits.bit3 = 1;
                self->unk2f90.object = 0;
            }

            break;
    }

    func_0027D8A0(self);
}

struct Battle32E110Object4;

struct Battle32E110Object3
{
    u8 unk00[0x1F0];
    u8 unk1f0[120];
    s32 unk268;
    u8 unk26c[0x2F5];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x617];
    Battle32E110Object4* unkb88;
    u8 unkb8c[0x6C];
    s32 unkbf8[2302];
    FieldVec4A unk2ff0;
};

struct Battle32E110Object
{
    u8 unk00[0x2];
    u16 unk02;
};

struct Battle32E110Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
};

struct Battle32E110Object2
{
    u8 unk00[0x2];
    u16 unk02;
};

float func_002AEF40(void* object0);

void func_0032D070(void* object0, s32 value1, s32 value2, s32 value3);

void func_0027D8A0(void* object0);

void func_0032E110(Battle32E110Object3* self)
{
    u8 state;
    u8 value5612 = self->unk561;

    if (value5612 == 0)
    {
        switch (self->unk570)
        {
            case 0:
                Battle32E110Object* target = (Battle32E110Object*)(self->unkbf8[value5612] + 0x20);

                if (!(func_002AEF40(self->unk1f0) < (float)(u32)target->unk02))
                {
                    func_0032D070(self, 5, 800, 0);
                    func_0032D070(self, 6, 800, 0);
                    func_0032D070(self, 7, 800, 0);
                    resident_sound_play_at((ResidentSound*)g_sound, 0x20A, (ResidentSoundEmitter*)self->unk268, 0, 0, 0x7F, 0);
                    self->unk570++;
                }

                break;
        }
    }

    u8 value561 = self->unk561;

    if (value561 == 6)
    {
        switch (self->unk570)
        {
            case 0:
                self->unk2ff0 = self->unkb88->unk60;
                state = self->unk570 + 1;
                self->unk570 = state;
                break;
            case 1:
                Battle32E110Object2* target2 = (Battle32E110Object2*)(self->unkbf8[value561] + 0x20);

                if (!(func_002AEF40(self->unk1f0) < (float)(u32)target2->unk02))
                {
                    for (s32 i = 0; i < 10; i++)
                    {
                        func_0032D070(self, i, 0x4B0, 0);
                    }

                    resident_sound_play_at((ResidentSound*)g_sound, 0x20A, (ResidentSoundEmitter*)self->unk268, 0, 0, 0x7F, 0);
                    state = self->unk570 + 1;
                    self->unk570 = state;
                    break;
                }

                break;
        }
    }

    func_0027D8A0(self);
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, u32 value2);

void func_0032E310(BattleClass1652B0* self, u8 value, s32 value2)
{
    BattleClass170160* target = self->unk2f90.get();

    if (is_other_object(target, 0) != 0)
    {
        target->unk3a9 = 1;
        target->unk360 = 0.035714287f;
        self->unk2f90.object = 0;
    }

    for (s32 i = 0; i < 2; i++)
    {
        s32 value3000 = self->unk3000[i];

        if (value3000 >= 0)
        {
            resident_sound_stop((ResidentSound*)g_sound, value3000, 0);
            self->unk3000[i] = -1;
        }
    }

    func_0028BDB0(self, value, value2);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_0032E410);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_0032E520);

extern u8 D_3E2660[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E2F58[];
extern u8 D_3E3D68[];

s32 func_00473940(void* object0, void* object1);

void func_0043ADF0(void* object0, s32 value1);

void func_0027D8A0(void* object0);

void func_0032EF50(BattleClass165400* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->unk2f94.object = (BattleEffect*)func_0027BD10(self, D_3E2660, &self->position, &self->rotation, (s32)self->model, &self->unk2f94.slot, 0.0f);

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
                void* result = ((LibScene*)target->model)->func_00473040((char*)D_3E2F58);
                s32 result2 = func_00473940(self->model, D_3E3D68);

                if (result != 0 && result2 != 0)
                {
                    func_0043ADF0(result, result2);
                }
            }

            resident_sound_play_at((ResidentSound*)g_sound, 0x1EF, (ResidentSoundEmitter*)self->unk21c, 0, 0, 0x7F, 0);
            self->action_step++;
            break;
    }

    func_0027D8A0(self);
}

extern u8 D_3E2640[];
extern u8 D_3E2650[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E2F58[];
extern u8 D_3E3D68[];

s32 func_00473940(void* object0, void* object1);

void func_0043ADF0(void* object0, s32 value1);

float func_002AEF40(void* object0);

void func_0027D8A0(void* object0);

void func_0032F0B0(BattleClass165400* self)
{
    void* state;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            if (self->action == 0)
            {
                state = D_3E2640;
            }
            else
            {
                state = D_3E2650;
            }

            self->unk2f94.object = (BattleEffect*)func_0027BD10(self, state, &self->position, &self->rotation, (s32)self->model, &self->unk2f94.slot, 0.0f);

            BattleEffect* target = self->unk2f94.get();

            if (is_other_object(target, 0) != 0)
            {
                void* result = ((LibScene*)target->model)->func_00473040((char*)D_3E2F58);
                s32 result2 = func_00473940(self->model, D_3E3D68);

                if (result != 0 && result2 != 0)
                {
                    func_0043ADF0(result, result2);
                }
            }

            resident_sound_play_at((ResidentSound*)g_sound, 0x1EF, (ResidentSoundEmitter*)self->unk21c, 0, 0, 0x7F, 0);
            self->action_step++;
            break;
        case 1:
            if (self->action == 6 && !(func_002AEF40(&self->part_set) < 62.0f))
            {
                resident_sound_play_at((ResidentSound*)g_sound, 0x1EF, (ResidentSoundEmitter*)self->unk21c, 0, 0, 0x7F, 0);
                self->action_step++;
            }

            break;
    }

    func_0027D8A0(self);
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_0032F280(BattleClass165400* self, u8 value, u8 value2)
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

void func_0032F340(BattleClass165400* self)
{
    switch (self->record->character_id)
    {
        case 0x201:
            self->unk2f90 = 0;
            break;
        case 0x239:
            self->unk2f90 = 1;
            break;
    }

    func_002A1390(self);
}

struct Battle32F3A0Object
{
    u8 unk00[0x2BC];
    s8 unk2bc;
    u8 unk2bd[0x13];
    s8 unk2d0;
};

void func_0032F3A0(Battle32F3A0Object* self)
{
    self->unk2d0 = 1;
    self->unk2bc = 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_0032F3B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_0032F6D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_0032FA80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_0032FCC0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_00320030", func_0032FE70);
