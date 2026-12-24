#include "include_asm.h"
#include "overlays/3454-00/text_002FFF90.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/vector.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/3454-00/battle_objects.h"
#include "main/resident_data.h"
#include "main/utility.h"
#include "main/sound.h"

extern void func_002919A0(void* object);

extern void func_002A1390(void* object);

extern u32 func_473940(u32 value, const void* data);

extern const u8 D_3E3A60[];

struct N57Owner2FECtext_002FFF90
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x2F98];
    u32 unk2fec;
};

struct ConditionalByteUpdate2FE0text_002FFF90
{
    u8 unk00[0xB88];
    u32 comparison;
    u8 unkB8C[0x2454];
    u8 matchFlag;
    u8 updateFlag;
};

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_002FFF90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00300430);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00300600);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00300AE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00300D80);

u8 func_0028FDF0(void* object0, void* object1);

u8 func_00291010(void* object0);

u8 func_00290FD0(void* object0);

u8 func_003ACB20(void* object0, s32 value1, float value2);

s32 func_00301900(BattleClass1627C0* self)
{
    FieldVec4A vector = self->position;
    s32 state = func_0028FDF0(self->target, 0) & 0xFF;
    s32 state3 = 0;
    s32 state2 = 0;
    BattleData_18_70* target = D_1B6468->unk18->unk70;

    do
    {
        void* value78 = target->unk78;

        if (value78 != 0 && state == (func_0028FDF0(value78, 0) & 0xFF) && !func_00291010(value78) && !func_00290FD0(value78) && func_003ACB20(&vector, (s32)value78, 350.0f))
        {
            state3++;
        }

        state2++;
        target = (BattleData_18_70*)((u8*)target + 4);
    } while (state2 < 0xB);

    if (state3 >= 2 && resident_random_fraction() <= 0.5f)
    {
        return 1;
    }

    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00301A20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_003021A0);

s32 func_002AEEA0(void* object0, void* object1);

float func_004CCBE0(void* object0, void* object1);

float func_002928D0(void* object0, void* object1, s32 value2, s32 value3);

float func_002AEF70(void* object0, float value1);

float func_002AEF40(void* object0);

float func_003BCBE0(void* object0, void* object1, s32 value2, float value3);

void func_003023D0(BattleClass1627C0* self)
{
    FieldVec4A vector;
    s32 state;

    switch (self->action_step)
    {
        case 0:
            if (func_002AEEA0(&self->part_set, &state) == 0)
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_003024F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00302960);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00302AE0);

struct Battle302D10Object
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
    s32 unk2fc0;
    u8 unk2fc4[0x8];
    s32 unk2fcc;
    u8 unk2fd0[0x8];
    s32 unk2fd8;
    u8 unk2fdc[0x8];
    s32 unk2fe4;
    u8 unk2fe8[0x3A];
    s8 unk3022;
};

void func_0027FE90(void* object0);

extern u8 D_1627C0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00302D10(Battle302D10Object* self)
{
    func_0027FE90(self);
    self->unk00 = (s32)D_1627C0;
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
    self->unk2fc0 = 0;
    self->unk2fcc = 0;
    self->unk2fd8 = 0;
    self->unk2fe4 = 0;
    self->unk3022 = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00302DA0);

void func_00302DA0(void* object0, void* object1);

void func_00302F80(BattleClass162910* self, void* object)
{
    if (self->action == 20)
    {
        func_00302DA0(self, object);
    }
}

void func_00302FB0(BattleClass162910* self, u32 value)
{
    self->unk2fe1 = 1;

    if (value == (u32)self->target)
    {
        self->unk2fe0 = 1;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00302FD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00303450);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_003037D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00303A80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00303C60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00304390);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00304820);

struct Battle304D30Object;

struct Battle304D30Object
{
    u8 unk00[0x1C];
    s16 unk1c;
    s16 unk1e;
};

float func_002A0720(void* object0, s32 value1);

float func_002709E0(void* object0, s32 value1, s32 value2);

float func_002AEF40(void* object0);

void func_00304D30(BattleClass162910* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;

    switch (self->action_step)
    {
        case 0:
            vector = self->position;
            vector2 = self->target->position;

            if (vector.y - vector2.y < 150.0f && resident_random_fraction() <= 0.8f)
            {
                self->action = 1;
                func_002A0720(self, 5);
                s32 value543 = self->unk543;
                self->unk543_bits.bit4 = 0;
                self->func_slot5C(value543);
                self->func_slot20(self->action * 8 + 40, 0, 0, 0.0f);
                self->unk55f = 0;
                func_002709E0(self, 0, 0);
                return;
            }

            self->action_step++;
            break;
        case 1:
            Battle304D30Object* target = (Battle304D30Object*)self->action_data[self->action];
            target->unk1c = 0xF;
            target->unk1e = 0x2D;
            self->action_step++;
            break;
        case 2:
            if (!(func_002AEF40(&self->part_set) < 15.0f))
            {
                Battle304D30Object* target2 = (Battle304D30Object*)self->action_data[self->action];
                target2->unk1c = 40;
                target2->unk1e = 60;
                self->action_step++;
            }

            break;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00304EF0);

float func_002A0720(void* object0, s32 value1);

float func_002A23E0(void* object0, void* object1, float value2);

float func_002709E0(void* object0, s32 value1, s32 value2);

void func_003051F0(BattleClass162910* self)
{
    if (self->action_step == 0)
    {
        FieldVec4A vector = self->position;
        FieldVec4A vector2 = self->target->position;

        if (!(vector.y - vector2.y < 150.0f))
        {
            self->action = 3;
            func_002A0720(self, 5);
            u8 value543 = self->unk543;
            self->unk543_bits.bit4 = 0;
            self->func_slot5C(value543);
            func_002A23E0(self, self->target, 0.0f);
            self->func_slot20(self->action * 8 + 40, 0, 0, 0.0f);
            self->unk55f = 0;
            func_002709E0(self, 0, 0);
            return;
        }

        if (self->action == 3)
        {
            self->action = 1;
            func_002A0720(self, 5);
            u8 value5432 = self->unk543;
            self->unk543_bits.bit4 = 0;
            self->func_slot5C(value5432);
            self->func_slot20(self->action * 8 + 40, 0, 0, 0.0f);
            self->unk55f = 0;
            func_002709E0(self, 0, 0);
        }

        self->action_step++;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00305380);

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_003054E0(BattleClass162910* self)
{
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        self->unk2f90.release(0.035714287f);
    }
    else
    {
        self->unk2f90.object = 0;
    }
}

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_003055B0(BattleClass162910* self)
{
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        self->unk2f90.release(0.035714287f);
    }
    else
    {
        self->unk2f90.object = 0;
    }
}

float func_002628E0(void* object0, void* object1, s32 value2);

float func_002AEF40(void* object0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_00305680(BattleClass162910* self)
{
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    BattleEffect* target = self->unk2f90.object;

    if (target != 0)
    {
        if (func_002AEF40(&self->part_set) < 77.0f)
        {
            bool result = self->unk2f90.is_registered();

            if (result != 0)
            {
                target->unk3a9 = 1;
                target->unk360 = 0.035714287f;
            }

            self->unk2f90.clear();
            return;
        }

        self->unk2f90.object = 0;
    }
}

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_00305760(BattleClass162910* self)
{
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        self->unk2f90.release(0.035714287f);
    }
    else
    {
        self->unk2f90.object = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00305830);

struct Battle3059A0Object
{
    s32 unk00;
    u8 unk04[0x660];
    float unk664;
    u8 unk668[0x34];
    float unk69c;
    u8 unk6a0[0x28F0];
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
    u8 unk2fc0[0x20];
    s8 unk2fe0;
    s8 unk2fe1;
};

void func_0027FE90(void* object0);

extern u8 D_162910[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003059A0(Battle3059A0Object* self)
{
    func_0027FE90(self);
    self->unk00 = (s32)D_162910;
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
    self->unk69c = 10.0f;
    self->unk664 = 0.75f;
    self->unk2fe0 = 0;
    self->unk2fe1 = 0;
    return self;
}

void func_002A1390(void* object0);

extern u8 D_3E3A30[];

extern u8 D_3E3A40[];

void func_00305A30(BattleClass162A60* self)
{
    func_002A1390(self);
    self->unk2fe0 = lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E3A30);
    self->unk2fe4 = (s32)lib_find_named_entry((LibEntryManager*)self->model, (char*)D_3E3A40);
}

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_002D85C0(void* object0);

void func_00305A80(BattleClass162A60* self)
{
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        void* value2f90 = self->unk2f90.object;

        if (value2f90 != 0)
        {
            bool result = self->unk2f90.is_registered();

            if (result != 0)
            {
                func_002D85C0(value2f90);
            }

            self->unk2f90.clear();
        }
    }
    else
    {
        self->unk2f90.object = 0;
    }
}

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_00305B40(BattleClass162A60* self)
{
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        self->unk2f90.release(0.035714287f);
    }
    else
    {
        self->unk2f90.object = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00305C10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00306290);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00306560);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00306920);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00306D60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00306ED0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00307090);

struct FieldByte2FE8
{
    u8 unk00[0x2FE8];
    u8 value;
};

void func_00307350(void* receiver)
{
    FieldByte2FE8* object = (FieldByte2FE8*)receiver;
    func_002919A0(receiver);
    object->value = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00307380);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00307700);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00307890);

void func_00307890(void* object0);

float func_002A0720(void* object0, s32 value1);

float func_002A23E0(void* object0, void* object1, float value2);

float func_002709E0(void* object0, s32 value1, s32 value2);

void func_00307700(void* object0, s32 value1);

void func_0027D920(void* object0);

void func_00307AE0(BattleClass162A60* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;

    switch (self->action)
    {
        case 0:
            func_00307890(self);
            break;
        case 1:
        case 2:
            if (self->unk573 == 0)
            {
                vector = self->position;
                vector2 = self->target->position;

                if (!(vector.y - vector2.y < 150.0f))
                {
                    self->action = 2;
                    func_002A0720(self, 5);
                    s32 value543 = self->unk543;
                    self->unk543_bits.bit4 = 0;
                    self->func_slot5C(value543);
                    func_002A23E0(self, self->target, 0.0f);
                    self->func_slot20(self->action * 8 + 40, 0, 0, 0.0f);
                    self->unk55f = 0;
                    func_002709E0(self, 0, 0);
                    self->unk573 = 100;
                    return;
                }

                if (self->action == 2)
                {
                    self->action = 1;
                    func_002A0720(self, 5);
                    s32 value5432 = self->unk543;
                    self->unk543_bits.bit4 = 0;
                    self->func_slot5C(value5432);
                    self->func_slot20(self->action * 8 + 40, 0, 0, 0.0f);
                    self->unk55f = 0;
                    func_002709E0(self, 0, 0);
                }

                self->unk573 = 1;
            }

            if (self->unk573 <= 0x63)
            {
                func_00307700(self, 0);
                return;
            }

            if (self->unk571 == 0)
            {
                self->unk571 = 2;
            }

            func_00307700(self, self->unk571);

            if (self->unk2fe8 != 0 && self->unk571 <= 4)
            {
                self->action_step = 0;
                self->unk571++;
                self->unk2fe8 = 0;
            }

            break;
        case 7:
            func_00307700(self, 1);
            break;
        default:
            func_0027D920(self);
            break;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00307D30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00307F60);

void func_00307380(void* object0);

void func_0027F800(void* object0);

void func_00308080(BattleClass162A60* self)
{
    if (self->unk544_bits.bit5 != 0)
    {
        if (self->unk2fe9 != 0)
        {
            func_00307380(self);
        }

        if (!(D_1B6468->unk68->unk02 & 0x13))
        {
            self->unk2fe9 = 0;
        }

        func_0027F800(self);
    }
}

struct Battle3080F0Object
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
    s32 unk2fc0;
    u8 unk2fc4[0x25];
    s8 unk2fe9;
};

void func_0027FE90(void* object0);

extern u8 D_162A60[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003080F0(Battle3080F0Object* self)
{
    func_0027FE90(self);
    self->unk00 = (s32)D_162A60;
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
    self->unk2fc0 = 0;
    self->unk2fe9 = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00308170);

struct Battle308440Object2;

struct Battle308440Object
{
    u8 unk00[0x1FB];
    s8 unk1fb;
};

struct Battle308440Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleClass162BB0* unk20;
    BattleClass162BB0* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xF];
};

struct Battle308440Object2
{
    u8 unk00[0x3A5];
    s8 unk3a5;
    s8 unk3a6;
    s8 unk3a7;
};

float func_002628E0(void* object0, void* object1, s32 value2);

s32 func_001F24C0(void* object0, s32 value1);

s32 func_003ACF40(void* object0, void* object1);

s32 func_003AC3F0(void* object0);

float func_002AEF40(void* object0);

float func_002A23E0(void* object0, void* object1, float value2);

s32 func_00264A40(void* object0, s32 value1, void* object2, s32 value3, void* object4, s32 value5);

u32 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_00308440(BattleClass162BB0* self)
{
    Battle308440Object4 data;

    if (self->action_step <= 2 && D_1B6468->unk68->unk01 >= 6)
    {
        Battle308440Object* target6 = (Battle308440Object*)self->unkbb8;

        if (target6 != 0)
        {
            target6->unk1fb = 1;
            Battle308440Object* target2 = (Battle308440Object*)self->unkbb8;

            if (target2 != 0)
            {
                func_002628E0(D_1B6468->unk18->unkb8, target2, 20);
                self->unkbb8 = 0;
            }
        }

        self->action_step = 3;
    }

    s32 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            self->action_step = value570 + 1;
            Battle308440Object* target3 = (Battle308440Object*)self->unkbb8;
            void* state = &self->unkcc0;

            if (target3 != 0)
            {
                func_002628E0(D_1B6468->unk18->unkb8, target3, 3);
                self->unkbb8 = 0;
            }

            self->unkbb8 = (void*)func_003ACF40(self, (void*)func_001F24C0(state, 0x24));
            data.unk1c = 0;
            data.unk18 = 0;
            data.unk10 = 0;
            data.unk14 = 0;
            data.unk00 = (s32)state;
            data.unk04 = 0x22;
            data.unk08 = 0x23;
            data.unk0c = (s32)&self->position;
            data.unk30 = 0;
            data.unk14 = (s32)&self->rotation;
            data.unk18 = (s32)self->model;
            data.unk20 = self;
            data.unk24 = self;
            Battle308440Object2* target = (Battle308440Object2*)func_003AC3F0(&data);

            if (target != 0)
            {
                target->unk3a5 = 1;
                target->unk3a6 = 1;
                target->unk3a7 = 0;
                self->unk2f90.pool = data.unk2a;
                self->unk2f90.slot = data.unk28;
                self->unk2f90.serial = data.unk2c;
            }

            self->unk2f90.object = (BattleEffect*)target;
            break;
        case 1:
            if (!(func_002AEF40((void*)((s32)self + 0x1F0)) < 121.0f))
            {
                func_002A23E0(self, self->target, 0.25f);
                self->action_step++;
            }

            break;
        case 2:
            if (!(func_002AEF40((void*)((s32)self + 0x1F0)) < 136.0f))
            {
                self->action_step++;
                Battle308440Object* target7 = (Battle308440Object*)self->unkbb8;

                if (target7 != 0)
                {
                    target7->unk1fb = 1;
                    Battle308440Object* target4 = (Battle308440Object*)self->unkbb8;

                    if (target4 != 0)
                    {
                        func_002628E0(D_1B6468->unk18->unkb8, target4, 20);
                        self->unkbb8 = 0;
                    }
                }

                func_00264A40(D_1B6468->unk18->unk68, 4, self, (s32)self->target, (void*)func_001F24C0(&self->unkcc0, 0x2C), 0);
                return;
            }

            break;
        default:
            if (func_002AEF10((void*)((s32)self + 0x1F0)) != 0)
            {
                func_002A0720(self, 0);
                Battle308440Object* target5 = (Battle308440Object*)self->unkbb8;

                if (target5 != 0)
                {
                    func_002628E0(D_1B6468->unk18->unkb8, target5, 3);
                    self->unkbb8 = 0;
                }
            }

            break;
    }
}

struct Battle3086F0Object
{
    u8 unk00[0x8];
};

s32 func_001F24C0(void* object0, s32 value1);

void func_001F2520(void* object0, void* object1);

float func_002628E0(void* object0, void* object1, s32 value2);

s32 func_003ACF40(void* object0, void* object1);

s32 func_00264A40(void* object0, s32 value1, void* object2, s32 value3, void* object4, s32 value5);

u32 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_003086F0(BattleClass162BB0* self)
{
    Battle3086F0Object data;
    s32 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            self->action_step = value570 + 1;
            void* result = (void*)func_001F24C0(&self->unkcc0, 0x2B);
            func_001F2520(&data, result);
            func_001F2520(&data, (void*)func_001F24C0(&data, 0));
            void* valuebb82 = self->unkbb8;

            if (valuebb82 != 0)
            {
                func_002628E0(D_1B6468->unk18->unkb8, valuebb82, 3);
                self->unkbb8 = 0;
            }

            self->unkbb8 = (void*)func_003ACF40(self, (void*)func_001F24C0(&data, 6));
            func_00264A40(D_1B6468->unk18->unk68, 0xF, self, (s32)self->target, result, 0);
            break;
        default:
            if (func_002AEF10((void*)((s32)self + 0x1F0)) != 0)
            {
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

float func_002AEF40(void* object0);

s32 func_001F24C0(void* object0, s32 value1);

s32 func_00264A40(void* object0, s32 value1, void* object2, s32 value3, void* object4, s32 value5);

u32 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_00308820(BattleClass162BB0* self)
{
    switch (self->action_step)
    {
        case 0:
            if (!(func_002AEF40(&self->part_set) < 90.0f))
            {
                func_00264A40(D_1B6468->unk18->unk68, 7, self, (s32)self->target, (void*)func_001F24C0(&self->unkcc0, 0x2A), 0);
                self->action_step++;
            }

            break;
        default:
            if (func_002AEF10(&self->part_set) != 0)
            {
                func_002A0720(self, 0);
            }

            break;
    }
}

float func_002AEF40(void* object0);

s32 func_001F24C0(void* object0, s32 value1);

s32 func_00264A40(void* object0, s32 value1, void* object2, s32 value3, void* object4, s32 value5);

s32 func_002AEEA0(void* object0, void* object1);

float func_002AEE70(void* object0, u8 value1);

s32 func_002647A0(s32 value0, void* object1);

void func_00264740(void* object0, s32 value1);

u32 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

float func_002628E0(void* object0, void* object1, s32 value2);

void func_003088D0(BattleClass162BB0* self)
{
    float scale;

    switch (self->action_step)
    {
        case 0:
            if (!(func_002AEF40(&self->part_set) < 97.0f))
            {
                self->action_step++;
                s32 result = func_00264A40(D_1B6468->unk18->unk68, 0xB, self, (s32)self->target, (void*)func_001F24C0(&self->unkcc0, 0x29), 0);

                if (result >= 0)
                {
                    self->unk571 = result;
                    return;
                }

                self->unk571 = 0xFF;
            }

            break;
        case 1:
            func_002AEEA0(&self->part_set, &scale);

            if (!(scale < 3.0f))
            {
                func_002AEE70(&self->part_set, 1);
                self->action_step++;
                return;
            }

            break;
        case 2:
            void* value571 = (void*)self->unk571;

            if ((s32)value571 != 0xFF)
            {
                if (func_002647A0((s32)D_1B6468->unk18->unk68, value571) != 0)
                {
                    func_00264740(D_1B6468->unk18->unk68, (s32)value571);
                    func_002AEE70(&self->part_set, 0);
                    self->action_step++;
                    return;
                }
            }
            else
            {
                func_002AEE70(&self->part_set, 0);
                self->action_step++;
                return;
            }

            break;
        default:
            if (func_002AEF10(&self->part_set) != 0)
            {
                func_002A0720(self, 0);
                void* valuebb8 = (void*)(s32)self->unkbb8;

                if (valuebb8 != 0)
                {
                    func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
                    self->unkbb8 = 0;
                }
            }

            break;
    }
}

struct Battle308AB0Object
{
    u8 unk00[0x8];
};

s32 func_001F24C0(void* object0, s32 value1);

void func_001F2520(void* object0, void* object1);

float func_002628E0(void* object0, void* object1, s32 value2);

s32 func_003ACF40(void* object0, void* object1);

s32 func_00264A40(void* object0, s32 value1, void* object2, s32 value3, void* object4, s32 value5);

u32 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

void func_00308AB0(BattleClass162BB0* self)
{
    Battle308AB0Object data;
    s32 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            self->action_step = value570 + 1;
            void* result = (void*)func_001F24C0(&self->unkcc0, 40);
            func_001F2520(&data, result);
            func_001F2520(&data, (void*)func_001F24C0(&data, 0));
            void* valuebb82 = self->unkbb8;

            if (valuebb82 != 0)
            {
                func_002628E0(D_1B6468->unk18->unkb8, valuebb82, 3);
                self->unkbb8 = 0;
            }

            self->unkbb8 = (void*)func_003ACF40(self, (void*)func_001F24C0(&data, 5));
            func_00264A40(D_1B6468->unk18->unk68, 8, self, (s32)self->target, result, 0);
            break;
        default:
            if (func_002AEF10((void*)((s32)self + 0x1F0)) != 0)
            {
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

struct Battle308BE0Object;

struct Battle308BE0Object3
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
    BattleClass162BB0* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

struct Battle308BE0Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x2E8];
    s32 unk33c;
    u8 unk340[0x6A];
    s8 unk3aa;
};

s32 func_003AC5F0(void* object0);

extern u8 D_3E3860[];

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

float func_002AEF40(void* object0);

u32 func_002AEF10(void* object0);

void func_00308BE0(BattleClass162BB0* self)
{
    Battle308BE0Object3 data;
    s32 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            self->action_step = value570 + 1;
            data.unk20 = 0;
            data.unk1c = 0;
            data.unk14 = 0;
            data.unk18 = 0;
            data.unk00 = (s32)&self->unkcc0;
            data.unk04 = 0x18;
            data.unk08 = 0x1A;
            data.unk0c = 0x19;
            data.unk10 = (s32)&self->position;
            data.unk18 = (s32)&self->rotation;
            data.unk1c = (s32)self->model;
            data.unk24 = self;
            data.unk28 = (s32)self->target;
            data.unk2c = 1;
            data.unk30 = self->action;
            data.unk34 = 15.0f;
            Battle308BE0Object* target = (Battle308BE0Object*)func_003AC5F0(&data);

            if (target != 0)
            {
                target->unk3aa = 1;
                target->unk33c = (s32)lib_find_named_entry((LibEntryManager*)target->unk50, (char*)D_3E3860);
                func_003C8390(target, 4, 119.0f, 162.0f);
                self->unk2fc6 = data.unk3a;
                self->unk2fc4 = data.unk38;
                self->unk2fc8 = data.unk3c;
            }

            self->unk2fc0 = target;
            break;
        case 1:
            if (!(func_002AEF40(&self->part_set) < 162.0f))
            {
                self->unk2fc0 = 0;
                self->action_step++;
            }

            break;
        default:
            if (func_002AEF10(&self->part_set) != 0)
            {
                self->func_slot28();
            }

            break;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00308D70);

void func_00308BE0(void* object0);

void func_00308D70();

void func_0027D920(void* object0);

void func_00309030(BattleClass162BB0* self)
{
    switch (self->action)
    {
        case 6:
            func_00308BE0(self);
            return;
        case 2:
        case 7:
            func_00308D70();
            return;
        default:
            func_0027D920(self);
            return;
    }
}

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_003090A0(BattleClass162BB0* self, u8 value)
{
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        BattleEffect* target = self->unk2f90.object;

        if (target != 0)
        {
            bool result = self->unk2f90.is_registered();

            if (result != 0)
            {
                if (value == 0)
                {
                    target->unk39d = 1;
                    target->unk3a8 = 1;
                }
                else
                {
                    target->unk3a9 = 1;
                    target->unk360 = 0.06666667f;
                }
            }

            self->unk2f90.clear();
        }
    }
    else
    {
        self->unk2f90.object = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00309190);

struct Battle309340Object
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
    s32 unk2fc0;
    u8 unk2fc4[0x8];
    s32 unk2fcc;
};

void func_0027FE90(void* object0);

extern u8 D_162BB0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00309340(Battle309340Object* self)
{
    func_0027FE90(self);
    self->unk00 = (s32)D_162BB0;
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
    self->unk2fc0 = 0;
    self->unk2fcc = 0;
    return self;
}

void func_003093C0(void* receiver)
{
    N57Owner2FECtext_002FFF90* object = (N57Owner2FECtext_002FFF90*)receiver;
    func_002A1390(receiver);
    object->unk2fec = func_473940(object->unk50, D_3E3A60);
}

struct Battle309400Object
{
    u8 unk00[0x561];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x616];
    s32 unkb88;
    u8 unkb8c[0x2434];
    s32 unk2fc0[12];
    u8 unk2ff0[0x1];
    s8 unk2ff1;
    s8 unk2ff2;
};

void func_00309400(Battle309400Object* self, s32 value, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6)
{
    self->unk2ff2 = 1;

    if (value == self->unkb88)
    {
        self->unk2ff1 = 1;
    }

    if (self->unk561 == 2 && value6 == 0 && (value4 > 0 || value5 > 0) && self->unk570 == 1)
    {
        self->unk2fc0[self->unk571] = value;
        self->unk571++;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00309480);

class Battle3095F0Object;
class Battle3095F0Object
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

float func_002628E0(void* object0, void* object1, s32 value2);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

float func_002AEF40(void* object0);

void func_003095F0(BattleClass162D00* self, float amount)
{
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    if (amount == 0.0f)
    {
        Battle3095F0Object* target = (Battle3095F0Object*)self->unk2fec;

        if (target != 0)
        {
            target->func_slot84(0);
            FieldVec4A vector = ((Battle3095F0Object*)(Battle3095F0Object*)self->unk2fec)->unk570;
            vector.w = 128.0f;
            Battle3095F0Object* target2 = (Battle3095F0Object*)self->unk2fec;
            target2->unk570 = vector;
            target2->func_slot8C();
        }
    }

    if (D_1B6468->unk68->unk01 <= 5)
    {
        BattleEffect* target3 = self->unk2f90.object;

        if (target3 != 0)
        {
            bool result = self->unk2f90.is_registered();

            if (result && (func_002AEF40(&target3->part_set) <= amount || amount == 0.0f))
            {
                target3->unk3a9 = 1;
                target3->unk360 = 0.035714287f;
            }

            self->unk2f90.clear();
        }
    }
    else
    {
        self->unk2f90.object = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00309750);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00309970);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_00309DB0);

struct Battle30A010Object;
class Battle30A010Object2;

struct Battle30A010Object4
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
    BattleClass162D00* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

struct Battle30A010Object
{
    u8 unk00[0x3A5];
    s8 unk3a5;
    s8 unk3a6;
    s8 unk3a7;
};

class Battle30A010Object2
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

s32 func_001F24C0(void* object0, s32 value1);

s32 func_003ACF40(void* object0, void* object1);

s32 func_003AC5F0(void* object0);

void func_003B2F80(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

void func_003C8270(void* object0, s32 value1, u32 value2);

void func_003C8300(void* object0, s32 value1, float value2, float value3);

void func_003C8240(void* object0, s32 value1, u32 value2);

float func_002AEF40(void* object0);

float func_002A23E0(void* object0, void* object1, float value2);

u32 func_002AEF10(void* object0);

float func_002A0720(void* object0, s32 value1);

float func_002628E0(void* object0, void* object1, s32 value2);

void func_0030A010(BattleClass162D00* self)
{
    Battle30A010Object4 data;
    FieldVec4A vector;
    FieldVec4A vector2;
    s32 value570 = self->action_step;

    switch (value570)
    {
        case 0:
            void* state3 = &self->unkcc0;
            self->action_step = value570 + 1;
            self->unkbb8 = (void*)func_003ACF40(self, (void*)func_001F24C0(state3, 0x33));
            data.unk20 = 0;
            data.unk1c = 0;
            data.unk14 = 0;
            data.unk18 = 0;
            data.unk04 = 0x21;
            data.unk08 = 0x23;
            data.unk0c = 0x22;
            data.unk10 = (s32)&self->position;
            data.unk00 = (s32)state3;
            data.unk18 = (s32)&self->rotation;
            data.unk1c = (s32)self->model;
            data.unk20 = 9;
            data.unk24 = self;
            data.unk28 = (s32)self->target;
            data.unk2c = 1;
            data.unk30 = self->action;
            data.unk34 = 10.0f;
            Battle30A010Object* target5 = (Battle30A010Object*)func_003AC5F0(&data);

            if (target5 != 0)
            {
                func_003B2F80(target5, 0, func_001F24C0(state3, 0x24), func_001F24C0(state3, 0x25));
                target5->unk3a5 = 0;
                target5->unk3a6 = 1;
                target5->unk3a7 = 0;
                func_003C8390(target5, 4, 260.0f, 360.0f);
                s32 result2 = func_003C8390(target5, 8, 383.0f, 388.0f);
                s32 result = func_003C8390(target5, 8, 390.0f, 420.0f);
                func_003C8270(target5, result2, 0x20);
                func_003C8300(target5, result2, 20.0f, 50.0f);
                func_003C8240(target5, result2, 0xFF);
                func_003C8270(target5, result, 0x20);
                func_003C8300(target5, result, 20.0f, 20.0f);
                func_003C8240(target5, result, 0xFF);
                self->unk2f90.pool = data.unk3a;
                self->unk2f90.slot = data.unk38;
                self->unk2f90.serial = data.unk3c;
            }

            self->unk2f90.object = (BattleEffect*)target5;
            break;
        case 1:
            void* state = (void*)((s32)self + 0x1F0);

            if (state != 0 && !(func_002AEF40(state) < 60.0f))
            {
                if (self->unk6b8 < 320.0f)
                {
                    self->unk6b8 = 320.0f;
                }

                self->action_step++;
            }

            break;
        case 2:
            void* state2 = (void*)((s32)self + 0x1F0);

            if (state2 != 0 && !(func_002AEF40(state2) < 79.0f))
            {
                Battle30A010Object2* target = (Battle30A010Object2*)self->unk2fec;

                if (target != 0)
                {
                    target->func_slot84(2);
                }

                self->action_timer = 0.0f;
                self->action_step++;
                return;
            }

            break;
        case 3:
            float scale2 = self->action_timer + g_frame_ticks;

            if (!(scale2 < 10.0f))
            {
                scale2 = 10.0f;
                self->action_step = value570 + 1;
            }

            self->action_timer = scale2;
            Battle30A010Object2* target6 = (Battle30A010Object2*)self->unk2fec;

            if (target6 != 0)
            {
                vector = target6->unk570;
                vector.w = 128.0f - 12.8f * scale2;
                Battle30A010Object2* target2 = (Battle30A010Object2*)self->unk2fec;
                target2->unk570 = vector;
                target2->func_slot8C();
                return;
            }

            break;
        case 4:
            if (D_1B6468->unk68->unk01 >= 6)
            {
                self->action_timer = 0.0f;
                self->action_step += 2;
                return;
            }

            if (!(func_002AEF40((void*)((s32)self + 0x1F0)) < 230.0f))
            {
                func_002A23E0(self, self->target, 0.15f);
                self->action_step++;
                return;
            }

            break;
        case 5:
            if (D_1B6468->unk68->unk01 >= 6)
            {
                self->action_timer = 0.0f;
                self->action_step++;
                return;
            }

            if (!(func_002AEF40((void*)((s32)self + 0x1F0)) < 397.0f))
            {
                self->action_timer = 0.0f;
                self->action_step++;
                return;
            }

            break;
        case 6:
            float scale = self->action_timer + g_frame_ticks;

            if (!(scale < 10.0f))
            {
                self->action_step = value570 + 1;
                Battle30A010Object2* target3 = (Battle30A010Object2*)self->unk2fec;
                scale = 10.0f;

                if (target3 != 0)
                {
                    target3->func_slot84(0);
                }
            }

            self->action_timer = scale;
            Battle30A010Object2* target7 = (Battle30A010Object2*)self->unk2fec;

            if (target7 != 0)
            {
                vector2 = target7->unk570;
                vector2.w = 12.8f * scale;
                Battle30A010Object2* target4 = (Battle30A010Object2*)self->unk2fec;
                target4->unk570 = vector2;
                target4->func_slot8C();
                return;
            }

            break;
        default:
            if (func_002AEF10((void*)((s32)self + 0x1F0)) != 0)
            {
                self->unk2f90.object = 0;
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_0030A570);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_0030A720);

struct FieldByte570
{
    u8 unk00[0x570];
    u8 value;
};

void func_0030A850(void* receiver)
{
    FieldByte570* object = (FieldByte570*)receiver;
    func_002919A0(receiver);
    object->value = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_0030A880);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_0030ABD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_0030B000);

struct Battle30B370Object;

struct Battle30B370Object2
{
    u8 unk00[0x1F0];
    u8 unk1f0[881];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x686];
    Battle30B370Object* unkbf8[2290];
    s32 unk2fc0[1];
};

struct Battle30B370Object
{
    u8 unk00[0x1C];
    s16 unk1c;
    s16 unk1e;
};

u8 func_00291010(void* object0);

u8 func_00290FD0(void* object0);

float func_002928D0(void* object0, void* object1, s32 value2, s32 value3);

float func_002AEF40(void* object0);

void func_0030B370(Battle30B370Object2* value)
{
    switch (value->unk570)
    {
        case 0:
            Battle30B370Object* target2 = value->unkbf8[value->unk561];
            target2->unk1c = 0;
            target2->unk1e = 0;
            value->unk570++;
            value->unk571 = 0;
            break;
        case 1:
            u8 value571 = value->unk571;

            for (s32 i = 0; i < value571; i++)
            {
                void* value2fc0 = (void*)value->unk2fc0[i];

                if (!func_00291010(value2fc0) && !func_00290FD0(value2fc0))
                {
                    FieldVec4A vector;
                    clear_vector((LibVector4*)&vector);
                    vector.y = -11.5f;
                    func_002928D0(value2fc0, &vector, 0, 1);
                }
            }

            value->unk571 = 0;

            if (!(func_002AEF40(value->unk1f0) < 30.0f))
            {
                Battle30B370Object* target = value->unkbf8[value->unk561];
                target->unk1c = 40;
                target->unk1e = -20;
                value->unk570++;
            }

            break;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_0030B4D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_0030B840);

u8 func_0030B840(s32 value0);

void func_0030B370();

u8 func_0030B4D0();

u8 func_0030B000();

u8 func_0030A880();

u8 func_0030ABD0();

void func_0027D920(void* object0);

void func_0030BB60(BattleClass162D00* self)
{
    u8 value561 = self->action;
    s32 state = 0;

    switch (value561)
    {
        case 2:
        case 0:
            if (self->unk2ff3 == 0)
            {
                state = func_0030B840((s32)self) & 0xFF;
            }
            else
            {
                func_0030B370();
            }

            break;
        case 1:
            state = func_0030B4D0() & 0xFF;
            break;
        case 8:
        case 6:
            if (self->unk2ff3 == 0)
            {
                state = func_0030B000() & 0xFF;
            }
            else
            {
                state = func_0030A880() & 0xFF;
            }

            break;
        case 7:
            state = func_0030ABD0() & 0xFF;
            break;
    }

    if (state == 0)
    {
        func_0027D920(self);
    }
}

float func_002628E0(void* object0, void* object1, s32 value2);

void func_003095F0(void* object0, float value1);

void func_0028BDB0(void* object0, u8 value1, u32 value2);

void func_0030BC50(BattleClass162D00* self, u8 value, s32 value2)
{
    self->unk2ff1 = 0;
    self->unk2ff2 = 0;
    self->unk2ff3 = 0;
    void* valuebb8 = (void*)(s32)self->unkbb8;

    if (valuebb8 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, valuebb8, 3);
        self->unkbb8 = 0;
    }

    u8 value561 = self->action;
    u32 state = value;

    if (value561 >= 0x12 && (state - 6 <= 1 || state == 0x10))
    {
        switch (value561)
        {
            case 0x12:
                func_003095F0(self, 57.0f);
                break;
            case 0x13:
                func_003095F0(self, 0.0f);
                break;
            case 20:
                func_003095F0(self, 50.0f);
                break;
            default:
                void* valuebb82 = (void*)(s32)self->unkbb8;

                if (valuebb82 != 0)
                {
                    func_002628E0(D_1B6468->unk18->unkb8, valuebb82, 3);
                    self->unkbb8 = 0;
                }

                break;
        }
    }

    func_0028BDB0(self, value, value2);
}

struct Battle30BD90Object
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
    u8 unk2fc0[0x20];
    s32 unk2fe0;
    u8 unk2fe4[0xD];
    s8 unk2ff1;
    s8 unk2ff2;
    s8 unk2ff3;
};

void func_0027FE90(void* object0);

extern u8 D_162D00[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0030BD90(Battle30BD90Object* self)
{
    func_0027FE90(self);
    self->unk00 = (s32)D_162D00;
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
    self->unk2fe0 = 0;
    self->unk2ff1 = 0;
    self->unk2ff2 = 0;
    self->unk2ff3 = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_0030BE20);

struct Battle30C1F0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x134];
    u8 unk220[160];
    s32 unk2c0;
};

extern u8 D_1621F0[];
extern u8 D_162210[];
extern u8 D_16224C[];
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
void* func_0030C1F0(Battle30C1F0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1621F0;
        self->unke8 = (s32)D_162210;
        self->unk2c0 = (s32)D_16224C;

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_0030C2E0);

extern u8 D_3E3570[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

void func_0027D8A0(void* object0);

void func_0030C580(BattleClass162E50* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk2f94.object = 0;
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->unk2f94.object = (BattleClass170160*)func_0027BF90(self, D_3E3570, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2f94.slot, 0.0f);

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
                func_003B3060(value2fa0, (void*)func_001F24C0(&self->unkcc0, 0x24), 0);
            }

            self->action_step++;
            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_0030C6A0);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, s32 value1, u32 value2);

void func_0030CAE0(BattleClass162E50* self, s32 value, s32 value2)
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

struct Battle30CC10Object;
struct Battle30CC10Object2;

struct Battle30CC10Object5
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
    Battle30CC10Object2* unkbf8[50];
    u8 unkcc0[8912];
    s32 unk2f90;
    s32 unk2f94;
    s32 unk2f98;
    Battle30CC10Object* unk2f9c;
};

struct Battle30CC10Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x2E8];
    s32 unk33c;
    u8 unk340[0x6A];
    s8 unk3aa;
};

struct Battle30CC10Object2
{
    u8 unk00[0x28];
    u8 unk28[44];
    u16 unk54;
};

struct Battle30CC10Object3
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

struct Battle30CC10Object4
{
    u8 unk00[0x2];
    u16 unk02;
};

extern u8 D_3E3520[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E3AE8[];

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

void func_003C82D0(void* object0, s32 value1, u32 value2);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

float func_002AEF40(void* object0);

void func_0027D8A0(void* object0);

void func_0030CC10(Battle30CC10Object5* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk570 = 100;
    }

    u8 value570 = self->unk570;

    switch (value570)
    {
        case 0:
            self->unk2f9c = (Battle30CC10Object*)func_0027BF90(self, D_3E3520, 4, self->unk60, self->unk90, self->unk50, &self->unk2f90, 0.0f);

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f98, self->unk2f90, self->unk2f94) == 0)
            {
                self->unk2f90 = -1;
                self->unk2f94 = -1;
                self->unk2f98 = -1;
                self->unk2f9c = 0;
            }

            Battle30CC10Object* target = self->unk2f9c;

            if (is_other_object(target, 0) != 0)
            {
                target->unk3aa = 1;
                target->unk33c = (s32)lib_find_named_entry((LibEntryManager*)target->unk50, (char*)D_3E3AE8);
                Battle30CC10Object2* target3 = self->unkbf8[self->unk561];
                Battle30CC10Object3* target5 = (Battle30CC10Object3*)target3->unk28;
                s32 value2 = target5->unk02;
                float scale = (float)(u32)value2;
                s32 value4 = target5->unk04;
                float scale2 = (float)(u32)value4;
                func_003C8390(self->unk2f9c, 8, scale, scale2);
                func_003C82D0(self->unk2f9c, 1, target3->unk54);
                Battle30CC10Object* target2 = self->unk2f9c;
                func_003B3060(target2, (void*)func_001F24C0(self->unkcc0, 0x22), 0);
            }

            self->unk570++;
            break;
        case 1:
            Battle30CC10Object4* target4 = (Battle30CC10Object4*)self->unkbf8[self->unk561]->unk28;
            float result = func_002AEF40(self->unk1f0);
            s32 value22 = target4->unk02;
            float scale3 = (float)(u32)value22;

            if (!(result < scale3))
            {
                self->unk570++;
            }

            break;
    }

    func_0027D8A0(self);
}

void func_002ABCA0(void* object0);

extern u8 D_3E3510[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

u32 func_002AEF10(void* object0);

void func_0027D8A0(void* object0);

void func_0030CE50(BattleClass162FA0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk2f90.object = 0;
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            func_002ABCA0(self);
            self->unk2f90.object = (BattleClass170160*)func_0027BF90(self, D_3E3510, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2f90.slot, 0.0f);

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
                func_003B3060(value2f9c, (void*)func_001F24C0(&self->unkcc0, 0x21), 0);
            }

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

struct Battle30CFC0Object;

struct Battle30CFC0Object
{
    u8 unk00[0x28];
    u8 unk28[44];
    u16 unk54;
};

struct Battle30CFC0Object2
{
    u8 unk00[0x2];
    u16 unk02;
    u16 unk04;
};

extern u8 D_3E34F0[];
extern u8 D_3E3500[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

s32 func_003C8390(void* object0, s32 value1, float value2, float value3);

void func_003C82D0(void* object0, s32 value1, u32 value2);

s32 func_001F24C0(void* object0, s32 value1);

void func_003B3060(void* object0, void* object1, s32 value2);

void func_0027D8A0(void* object0);

void func_0030CFC0(BattleClass162FA0* self, s32 value)
{
    s32 state3;
    s32 state2 = state3;
    void* state = (void*)value;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk2f90.object = 0;
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            u8 value5612 = self->action;

            if (value5612 == 0)
            {
                state2 = 0x1F;
                state = D_3E34F0;
            }
            else if (value5612 == 6)
            {
                state2 = 0x20;
                state = D_3E3500;
            }

            self->unk2f90.object = (BattleClass170160*)((void*)func_0027BF90(self, state, 4, &self->position, &self->rotation, (s32)self->model, &self->unk2f90.slot, 0.0f));

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f90.pool, self->unk2f90.slot, self->unk2f90.serial) == 0)
            {
                self->unk2f90.slot = -1;
                self->unk2f90.serial = -1;
                self->unk2f90.pool = -1;
                self->unk2f90.object = 0;
            }

            void* value2f9c = self->unk2f90.object;

            if (is_other_object(value2f9c, 0) != 0)
            {
                u8 value561 = self->action;

                if (value561 == 0)
                {
                    Battle30CFC0Object* target = (Battle30CFC0Object*)self->action_data[value561];
                    Battle30CFC0Object2* target2 = (Battle30CFC0Object2*)target->unk28;
                    s32 value2 = target2->unk02;
                    float scale = (float)(u32)value2;
                    s32 value4 = target2->unk04;
                    float scale2 = (float)(u32)value4;
                    func_003C8390(value2f9c, 8, scale, scale2);
                    func_003C82D0(self->unk2f90.object, 1, target->unk54);
                }

                void* value2f9c2 = self->unk2f90.object;
                func_003B3060(value2f9c2, (void*)func_001F24C0(&self->unkcc0, state2), 0);
            }

            self->action_step++;
            break;
    }

    func_0027D8A0(self);
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u32 value1, u32 value2);

void func_0030D1B0(BattleClass162FA0* self, s32 value, s32 value2)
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

extern u8 D_3E34E0[];

s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

extern u8 D_3E3860[];

void func_0027D8A0(void* object0);

void func_0030D270(BattleClass1630F0* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk2f94.object = 0;
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->unk2f94.object = (BattleClass170160*)((BattleClass170160*)func_0027BF90(self, D_3E34E0, 4, &self->position, &self->rotation, 0, &self->unk2f94.slot, 0.0f));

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
            }

            self->action_step++;
            break;
    }

    func_0027D8A0(self);
}

struct Battle30D390Object;

struct Battle30D390Object3
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x4];
    s32 unk58;
    u8 unk5c[0x4];
    u8 unk60[48];
    u8 unk90[352];
    u8 unk1f0[881];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    s32 unkbf8[2279];
    s32 unk2f94;
    s32 unk2f98;
    s32 unk2f9c;
    Battle30D390Object* unk2fa0;
};

struct Battle30D390Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x2E8];
    s32 unk33c;
    u8 unk340[0x6A];
    s8 unk3aa;
};

struct Battle30D390Object2
{
    u8 unk00[0x2];
    u16 unk02;
};

extern u8 D_3E34C0[];
extern u8 D_3E34D0[];
s32 func_0027BF90(void* object0, void* object1, s32 value2, void* object3, void* object4, s32 value5, void* object6, float value7);
u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);
extern u8 D_3E3860[];
float func_002AEF40(void* object0);
void func_0027D8A0(void* object0);

void func_0030D390(Battle30D390Object3* self, s32 value)
{
    s32 state4;
    s32 state3;
    s32 state2;
    void* state = (void*)value;

    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->unk2fa0 = 0;
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
        case 0:
            u8 value561 = self->unk561;

            if (value561 == 0)
            {
                state = D_3E34C0;
            }
            else if (value561 == 6)
            {
                state = D_3E34D0;
            }

            self->unk2fa0 = (Battle30D390Object*)func_0027BF90(self, state, 4, self->unk60, self->unk90, self->unk50, &self->unk2f94, 0.0f);

            if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2f9c, self->unk2f94, self->unk2f98) == 0)
            {
                self->unk2f94 = -1;
                self->unk2f98 = -1;
                self->unk2f9c = -1;
                self->unk2fa0 = 0;
            }

            Battle30D390Object* target = self->unk2fa0;

            if (is_other_object(target, 0) != 0)
            {
                target->unk3aa = 1;
                target->unk33c = (s32)lib_find_named_entry((LibEntryManager*)target->unk50, (char*)D_3E3860);
            }

            self->unk570++;
            break;
        case 1:
            Battle30D390Object2* target2 = (Battle30D390Object2*)(self->unkbf8[self->unk561] + 0x20);

            if (!(func_002AEF40(self->unk1f0) < (float)(u32)target2->unk02))
            {
                u8 value5612 = self->unk561;

                if (value5612 == 0)
                {
                    state4 = 0x210;
                    state3 = 0x3E8;
                    state2 = 90;
                }
                else if (value5612 == 6)
                {
                    state4 = 0x1D8;
                    state3 = 0x7D0;
                    state2 = 0x7F;
                }

                resident_sound_play_at((ResidentSound*)g_sound, state4, (ResidentSoundEmitter*)self->unk58, 0, 0, state2, state3);
                self->unk570++;
            }

            break;
    }

    func_0027D8A0(self);
}

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_0028BDB0(void* object0, u8 value1, s32 value2);

void func_0030D5B0(BattleClass1630F0* self, u8 value, s32 value2)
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

void func_0030D670(BattleClass1630F0* self)
{
    switch (self->record->character_id)
    {
        case 90:
            self->unk2f90 = 0;
            break;
        case 0x1F2:
            self->unk2f90 = 1;
            break;
        case 0x1F3:
            self->unk2f90 = 2;
            break;
        case 500:
            self->unk2f90 = 3;
            break;
        case 0x1F5:
            self->unk2f90 = 3;
            break;
    }

    func_002A1390(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_0030D720);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_0030E3C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_0030EC50);

extern u8 D_3E3440[];

s32 func_0027BD10(void* object0, void* object1, void* object2, void* object3, s32 value4, void* object5, float value6);

float func_002AEF40(void* object0);

void func_0030EC50(void* object0, s32 value1);

void func_0027D8A0(void* object0);

void func_0030EF00(BattleClass163240* self)
{
    if (D_1B6468->unk68->unk01 >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
        case 0:
            self->unk2f94.object = (BattleEffect*)func_0027BD10(self, D_3E3440, 0, 0, (s32)self->model, &self->unk2f94.slot, 0.0f);
            self->action_step++;
            break;
        case 1:
            if (!(func_002AEF40(&self->part_set) < 56.0f))
            {
                self->action_step++;
                func_0030EC50(self, 3);
            }

            break;
        case 2:
            if (!(func_002AEF40(&self->part_set) < 60.0f))
            {
                self->action_step++;
                func_0030EC50(self, 4);
            }

            break;
        case 3:
            if (!(func_002AEF40(&self->part_set) < 62.0f))
            {
                self->action_step++;
                func_0030EC50(self, 0);
                func_0030EC50(self, 1);
            }

            break;
        case 4:
            if (!(func_002AEF40(&self->part_set) < 64.0f))
            {
                self->action_step++;
                func_0030EC50(self, 5);
            }

            break;
        case 5:
            if (!(func_002AEF40(&self->part_set) < 66.0f))
            {
                self->action_step++;
                func_0030EC50(self, 2);
            }

            break;
    }

    func_0027D8A0(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_0030F0F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_0030F800);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_0030F8C0);

class Battle30FB20Object;
class Battle30FB20Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, s32 value1, s32 value2, float value3);

    u8 unk04[0x28C];
    u8 unk290[864];
    s32 unk5f0;
};

struct Battle30FB20Object2
{
    u8 unk00[0xB0];
    s32 unkb0;
};

u8 func_00243D50(void* object0, s32 value1, s32 value2, s32 value3);

void func_003C8350(void* object0, s32 value1);

float func_002628E0(void* object0, void* object1, s32 value2);

void func_0028BDB0(void* object0, u8 value1, u8 value2);

void func_0030FB20(BattleClass163240* self, u8 value, u8 value2)
{
    if (value2 == 0xC)
    {
        if (func_00243D50(D_1B6468->unk18->unkb4, self->unk2fd4.pool, self->unk2fd4.slot, self->unk2fd4.serial) == 0)
        {
            self->unk2fd4.slot = -1;
            self->unk2fd4.serial = -1;
            self->unk2fd4.pool = -1;
            self->unk2fd4.object = 0;
        }

        Battle30FB20Object* target = (Battle30FB20Object*)self->unk2fd4.object;

        if (is_other_object(target, 0) != 0)
        {
            target->func_slot20(0, 1, 0, 0.0f);
            Battle30FB20Object* target4 = (Battle30FB20Object*)self->unk2fd4.object;
            func_003C8350(target4, 0);
            target4->unk5f0 = 0;
            Battle30FB20Object2* target5 = (Battle30FB20Object2*)((Battle30FB20Object*)(Battle30FB20Object*)self->unk2fd4.object)->unk290;
            void* valueb0 = (void*)target5->unkb0;

            if (valueb0 != 0)
            {
                func_002628E0(D_1B6468->unk18->unkb8, valueb0, 3);
                target5->unkb0 = 0;
            }
        }

        self->unk2fd0 = 1.0f;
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
    self->unk3004 = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_002FFF90", func_0030FD20);

void func_002A1390(void* object0);

void func_0030FF30(BattleClass163240* self)
{
    switch (self->record->character_id)
    {
        case 0x55:
            self->unk2f90 = 0;
            break;
        case 0x1DE:
            self->unk2f90 = 1;
            break;
        case 0x1DF:
            self->unk2f90 = 2;
            break;
        case 480:
            self->unk2f90 = 3;
            break;
        case 0x1E1:
            self->unk2f90 = 4;
            break;
    }

    func_002A1390(self);
}
