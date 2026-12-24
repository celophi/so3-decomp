#include "include_asm.h"
#include "overlays/3454-00/text_003C1A40.h"
#include "overlays/1067-00/curve_tracks.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/3454-00/battle_objects.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/animation.h"
#include "main/object.h"
#include "main/resident_data.h"
#include "main/sound.h"
#include "overlays/lib/image_model.h"
#include "overlays/3454-00/battle_checks.h"
#include "sdk/main/libkernl_00121940.h"

extern void func_003B06B0(void* object);

struct FloatScaleStateView
{
    u8 pad00[0x28];
    float unk28;
    float unk2C;
    u8 pad30[0x30];
    float unk60;
    u8 pad64[0x0C];
    float unk70;
};

struct ConstantByteSetterOwnertext_003C1A40
{
    u8 unk00[0x528];
    u8 unk528;
};

struct SourceByteStateSetterOwnertext_003C1A40
{
    u8 unk00[0x48];
    u8* unk48;
    void* unk4C;
    u8 unk50;
};

struct TwoWordClearArgStateOwnertext_003C1A40
{
    u8 unk00[0x48];
    u32 unk48;
    u32 unk4C;
    u8 unk50;
};

struct IndexedRecordOwnertext_003C1A40
{
    float first;
    float second;
    u32 value08;
    u32 value0C;
    u32 value10;
    u32 value14;
    u8 pad18[0xC];
    u8 flags24;
    u8 pad25[3];
};

struct IndexedRecordTableOwnertext_003C1A40
{
    u8 pad00[0x460];
    IndexedRecordOwnertext_003C1A40 records[1];
};

struct Battle3C1A40ObjectBase
{
    u8 unk00[0x18];
};

class Battle3C1A40Object : public Battle3C1A40ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle3C1A40Object3
{
    u8 unk00[0x34];
    u8 unk34;
};

float func_003B3710(void* object0);

void func_003C1200(void* object0, s32 value1, s32 value2);

u8 func_003B5CC0(void* object0);

void func_003C1A40(BattleClass16FEE0* self)
{
    if (has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4) == 0)
    {
        func_003B3710(self);

        if (self->unk39d != 0)
        {
            ((Battle3C1A40Object*)&self->unk290)->func_slot0C();
            return;
        }

        bool state2 = 1;
        s32 state = 0;
        BattleClass16FEE0* target2 = self;

        do
        {
            Battle3C1A40Object3* target = (Battle3C1A40Object3*)&target2->unk240;

            if (target2->unk276 != 0)
            {
                if (D_1B6468->unk68->unk01 >= 6 && target->unk34 <= 2)
                {
                    target->unk34 = 100;
                }

                state2 = 0;
                func_003C1200(self, (s32)target, state);
            }

            state++;
            target2 = (BattleClass16FEE0*)((u8*)target2 + 0x40);
        } while (state < 5);

        if (state2 && !func_003B5CC0(&self->unk290))
        {
            ((Battle3C1A40Object*)&self->unk290)->func_slot0C();
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C1B60);

class Battle3C21B0Object;

struct Battle3C21B0Object2
{
    s32 unk00;
    u8 unk04[0xE4];
    s32 unke8;
    u8 unkec[0x294];
    Battle3C21B0Object* unk380;
};

class Battle3C21B0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_16FEE0[];
extern u8 D_16FF00[];
extern u8 D_15EDC0[];
extern u8 D_15EDE0[];

void func_0027BC40(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C21B0(Battle3C21B0Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16FEE0;
        self->unke8 = (s32)D_16FF00;
        Battle3C21B0Object* target = self->unk380;

        if (target != 0)
        {
            target->func_slot10();
            self->unk380 = 0;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15EDC0;
            self->unke8 = (s32)D_15EDE0;
            func_0027BC40(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3C2260Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x150];
    s32 unk23c;
    u8 unk240[0x20];
    s32 unk260;
    u8 unk264[0x12];
    s8 unk276;
    u8 unk277[0x29];
    s32 unk2a0;
    u8 unk2a4[0x12];
    s8 unk2b6;
    u8 unk2b7[0x29];
    s32 unk2e0;
    u8 unk2e4[0x12];
    s8 unk2f6;
    u8 unk2f7[0x29];
    s32 unk320;
    u8 unk324[0x12];
    s8 unk336;
    u8 unk337[0x29];
    s32 unk360;
    u8 unk364[0x12];
    s8 unk376;
    u8 unk377[0x9];
    s32 unk380;
};

void func_00271160(void* object0);

void func_003B60D0(void* object0);

extern u8 D_16F5E0[];

extern u8 D_16F600[];
extern u8 D_15EDC0[];
extern u8 D_15EDE0[];
extern u8 D_16FEE0[];
extern u8 D_16FF00[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C2260(Battle3C2260Object* self)
{
    func_00271160(self);
    func_003B60D0(self->unkd0);
    self->unk00 = (s32)D_16F5E0;
    self->unke8 = (s32)D_16F600;
    self->unk00 = (s32)D_15EDC0;
    self->unke8 = (s32)D_15EDE0;
    self->unk23c = 0x22;
    self->unk00 = (s32)D_16FEE0;
    self->unke8 = (s32)D_16FF00;
    self->unk260 = 0;
    self->unk276 = 0;
    self->unk2a0 = 0;
    self->unk2b6 = 0;
    self->unk2e0 = 0;
    self->unk2f6 = 0;
    self->unk320 = 0;
    self->unk336 = 0;
    self->unk360 = 0;
    self->unk376 = 0;
    self->unk380 = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C2310);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C2740);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C2E70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C3010);

class Battle3C37C0Object;

struct Battle3C37C0Object4
{
    Battle3C37C0Object* unk00;
    u8 unk04[0xC];
    s32 unk10;
    u8 unk14[0x1C];
};

struct Battle3C37C0Object3
{
    s32 unk00;
    u8 unk04[0xE4];
    s32 unke8;
    u8 unkec[0x164];
    Battle3C37C0Object4 unk250[7];
    u8 unk3a0[0x20];
    s32 unk3c0;
};

class Battle3C37C0Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle3C37C0Object2
{
    s32 unk00;
    s8 unk04;
};

extern u8 D_16FF40[];
extern u8 D_16FF60[];
extern u8 D_15EDC0[];
extern u8 D_15EDE0[];

void func_0027BC40(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C37C0(Battle3C37C0Object3* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16FF40;
        self->unke8 = (s32)D_16FF60;
        s32 value3c0 = self->unk3c0;

        for (s32 i = 0; i < value3c0; i++)
        {
            Battle3C37C0Object* target = self->unk250[i].unk00;

            if (target != 0)
            {
                target->func_slot10();
                self->unk250[i].unk00 = 0;
            }

            s32 value260 = self->unk250[i].unk10;

            if (value260 >= 0)
            {
                BattleData_18_c0* target2 = D_1B6468->unk18->unkc0;

                if (target2 != 0)
                {
                    Battle3C37C0Object2* target3 = (Battle3C37C0Object2*)(((BattleData_18_c0_4*)*(s32*)&target2->unk04)->unk14 + (value260 << 7) + 120);
                    target3->unk04 = 1;
                    target3->unk00 = 0;
                }

                self->unk250[i].unk10 = -1;
            }
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15EDC0;
            self->unke8 = (s32)D_15EDE0;
            func_0027BC40(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3C3900Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x150];
    s32 unk23c;
    u8 unk240[0x10];
    s32 unk250;
    s32 unk254;
    u8 unk258[0x8];
    s32 unk260;
    u8 unk264[0x1];
    s8 unk265;
    u8 unk266[0x1A];
    s32 unk280;
    s32 unk284;
    u8 unk288[0x8];
    s32 unk290;
    u8 unk294[0x1];
    s8 unk295;
    u8 unk296[0x1A];
    s32 unk2b0;
    s32 unk2b4;
    u8 unk2b8[0x8];
    s32 unk2c0;
    u8 unk2c4[0x1];
    s8 unk2c5;
    u8 unk2c6[0x1A];
    s32 unk2e0;
    s32 unk2e4;
    u8 unk2e8[0x8];
    s32 unk2f0;
    u8 unk2f4[0x1];
    s8 unk2f5;
    u8 unk2f6[0x1A];
    s32 unk310;
    s32 unk314;
    u8 unk318[0x8];
    s32 unk320;
    u8 unk324[0x1];
    s8 unk325;
    u8 unk326[0x1A];
    s32 unk340;
    s32 unk344;
    u8 unk348[0x8];
    s32 unk350;
    u8 unk354[0x1];
    s8 unk355;
    u8 unk356[0x1A];
    s32 unk370;
    s32 unk374;
    u8 unk378[0x8];
    s32 unk380;
    u8 unk384[0x1];
    s8 unk385;
    u8 unk386[0x1A];
    s32 unk3a0;
    s32 unk3a4;
    u8 unk3a8[0x8];
    s32 unk3b0;
    u8 unk3b4[0x1];
    s8 unk3b5;
};

void func_00271160(void* object0);

void func_003B60D0(void* object0);

extern u8 D_16F5E0[];

extern u8 D_16F600[];
extern u8 D_15EDC0[];
extern u8 D_15EDE0[];
extern u8 D_16FF40[];
extern u8 D_16FF60[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C3900(Battle3C3900Object* self)
{
    func_00271160(self);
    func_003B60D0(self->unkd0);
    self->unk00 = (s32)D_16F5E0;
    self->unke8 = (s32)D_16F600;
    self->unk00 = (s32)D_15EDC0;
    self->unke8 = (s32)D_15EDE0;
    self->unk23c = 0x22;
    self->unk00 = (s32)D_16FF40;
    self->unke8 = (s32)D_16FF60;
    self->unk250 = 0;
    self->unk254 = 0;
    self->unk260 = -1;
    self->unk265 = 0;
    self->unk280 = 0;
    self->unk284 = 0;
    self->unk290 = -1;
    self->unk295 = 0;
    self->unk2b0 = 0;
    self->unk2b4 = 0;
    self->unk2c0 = -1;
    self->unk2c5 = 0;
    self->unk2e0 = 0;
    self->unk2e4 = 0;
    self->unk2f0 = -1;
    self->unk2f5 = 0;
    self->unk310 = 0;
    self->unk314 = 0;
    self->unk320 = -1;
    self->unk325 = 0;
    self->unk340 = 0;
    self->unk344 = 0;
    self->unk350 = -1;
    self->unk355 = 0;
    self->unk370 = 0;
    self->unk374 = 0;
    self->unk380 = -1;
    self->unk385 = 0;
    self->unk3a0 = 0;
    self->unk3a4 = 0;
    self->unk3b0 = -1;
    self->unk3b5 = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C3A10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C3FC0);

class Battle3C45D0Object2;

struct Battle3C45D0Object
{
    s32 unk00;
    u8 unk04[0xE4];
    s32 unke8;
    u8 unkec[0x178];
    Battle3C45D0Object2* unk264;
    u8 unk268[0x98];
    s32 unk300;
};

class Battle3C45D0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_16FFA0[];
extern u8 D_16FFC0[];
extern u8 D_15EDC0[];
extern u8 D_15EDE0[];

void func_0027BC40(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C45D0(Battle3C45D0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16FFA0;
        self->unke8 = (s32)D_16FFC0;
        s32 value300 = self->unk300;
        s32 state = 0;

        if (0 < value300)
        {
            Battle3C45D0Object* target2 = self;

            do
            {
                Battle3C45D0Object2* target = target2->unk264;

                if (target != 0)
                {
                    target->func_slot10();
                    target2->unk264 = 0;
                }

                state++;
                target2 = (Battle3C45D0Object*)((u8*)target2 + 0x40);
            } while (state < value300);
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15EDC0;
            self->unke8 = (s32)D_15EDE0;
            func_0027BC40(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3C46C0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x150];
    s32 unk23c;
    u8 unk240[0x24];
    s32 unk264;
    u8 unk268[0xE];
    s8 unk276;
    u8 unk277[0x2D];
    s32 unk2a4;
    u8 unk2a8[0xE];
    s8 unk2b6;
    u8 unk2b7[0x2D];
    s32 unk2e4;
    u8 unk2e8[0xE];
    s8 unk2f6;
    u8 unk2f7[0x9];
    s32 unk300;
};

void func_00271160(void* object0);

void func_003B60D0(void* object0);

extern u8 D_16F5E0[];

extern u8 D_16F600[];
extern u8 D_15EDC0[];
extern u8 D_15EDE0[];
extern u8 D_16FFA0[];
extern u8 D_16FFC0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C46C0(Battle3C46C0Object* self)
{
    func_00271160(self);
    func_003B60D0(self->unkd0);
    self->unk00 = (s32)D_16F5E0;
    self->unke8 = (s32)D_16F600;
    self->unk00 = (s32)D_15EDC0;
    self->unke8 = (s32)D_15EDE0;
    self->unk23c = 0x22;
    self->unk00 = (s32)D_16FFA0;
    self->unke8 = (s32)D_16FFC0;
    self->unk264 = 0;
    self->unk276 = 0;
    self->unk2a4 = 0;
    self->unk2b6 = 0;
    self->unk2e4 = 0;
    self->unk2f6 = 0;
    self->unk300 = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C4760);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C4E70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C5190);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C58C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C5AB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C5BB0);

struct Battle3C5C50Object;
class Battle3C5C50Object2;

struct Battle3C5C50Object
{
    u8 unk00[0x28C];
    Battle3C5C50Object2* unk28c;
};

class Battle3C5C50Object2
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

struct Battle3C5C50Object4
{
    FieldVec4A unk00;
};

struct Battle3C5C50Object5
{
    FieldVec4A unk00;
};

u8 func_00291010(void* object0);

u8 func_00290FD0(void* object0);

float func_003ADD30(void* object0, void* object1, void* object2, s32 value3, float value4);

void func_003C5C50(BattleClass15EDC0* self, Battle3C5C50Object4* object, Battle3C5C50Object5* object2, float amount)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    Battle3C5C50Object* target = (Battle3C5C50Object*)self->unk334;

    if (!func_00291010(target) && !func_00290FD0(target))
    {
        Battle3C5C50Object2* target2 = target->unk28c;

        if (target2->unk61 == 0)
        {
            target2->func_slot60();
        }

        vector.x = target2->unk9c;
        vector.y = target2->unkac;
        vector.z = target2->unkbc;
        vector.w = 1.0f;

        if (object != 0)
        {
            vector2 = object->unk00;
        }
        else
        {
            vector2 = self->position;
        }

        if (object2 != 0)
        {
            vector3 = object2->unk00;
        }
        else
        {
            vector3 = self->unk2b0;
        }

        func_003ADD30(&vector2, &vector, &vector3, 0, amount * g_frame_ticks);
        self->unk2b0 = vector3;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C5D60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C5F40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C6240);

struct Battle3C64F0Object2;

struct Battle3C64F0Object
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3C64F0Object2* unk1c;
    s32 unk20;
};

struct Battle3C64F0Object2
{
    s32 unk00[1];
};

extern u8 D_1700C0[];
extern u8 D_15ED70[];

void operator delete[](void* object);

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C64F0(Battle3C64F0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1700C0;

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 i = 0; i < self->unk20; i++)
                {
                    s32 state = self->unk1c->unk00[i];

                    if (state >= 0 && resident_sound_is_active((ResidentSound*)g_sound, state) != 0)
                    {
                        resident_sound_stop((ResidentSound*)g_sound, state, 0);
                        self->unk1c->unk00[i] = -1;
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

struct Battle3C6640Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    u8 unk24[0x1];
    s8 unk25;
    u8 unk26[0xCA];
    s32 unkf0;
    u8 unkf4[0x4];
    s32 unkf8;
    s32 unkfc;
    s8 unk100;
    s8 unk101;
};

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_15BE60[];
extern u8 D_15ED70[];
extern u8 D_1700C0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C6640(Battle3C6640Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15ED70;
    self->unk14 = -1;
    self->unk18 = -1;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk25 = 0;
    self->unk00 = (s32)D_1700C0;
    self->unkf0 = 0;
    self->unkf8 = 0;
    self->unkfc = 0;
    self->unk100 = 0x10;
    self->unk101 = 3;
    return self;
}

struct Battle3C66D0Object
{
    u8 unk00[0x1AC];
    s8 unk1ac;
};

float func_00270480(void* object0, s32 value1);

void func_003C66D0(Battle3C66D0Object* self)
{
    func_00270480(self, 2);
    self->unk1ac = 2;
}

extern u8 D_3E4C00[];

s32 func_00473940(void* object0, void* object1);

extern u8 D_3E4C08[];

extern u8 D_3E4C18[];

void func_003C6700(BattleClass1700F0* self)
{
    void* value50 = (void*)self->model;
    self->unk24c = (void*)func_00473940(value50, D_3E4C00);
    self->unk250 = lib_find_named_entry((LibEntryManager*)value50, (char*)D_3E4C08);
    self->unk254 = lib_find_named_entry((LibEntryManager*)value50, (char*)D_3E4C18);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C6770);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C6D60);

struct Battle3C7BF0Object
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x68];
    s32 unkd8;
    u8 unkdc[0x4];
    float unke0;
    u8 unke4[0xC];
    u8 unkf0[234];
    s8 unk1da;
    u8 unk1db[0x45];
    FieldVec4A unk220;
    u8 unk230[16];
    s32 unk240;
    u8 unk244[0x14];
    float unk258;
    float unk25c;
    float unk260;
    u8 unk264[0x13];
    s8 unk277;
};

u8 func_003B3C00(void* object0, void* object1, s32 value2, s32 value3);

float func_003AD3C0(void* object0, void* object1, void* object2, s32 value3, void* object4, s32 value5, float value6, float value7);

extern u8 D_3E4C50[];

s32 func_004737E0(s32 value0, void* object1);

s32 func_003C7BF0(Battle3C7BF0Object* self, void* object, s32 value, s32 value2)
{
    if (value != 0)
    {
        self->unk277 = 1;
    }

    if (!(func_003B3C00(self, object, value, value2) & 0xFF))
    {
        return 0;
    }

    float result = func_003AD3C0(&self->unk60, self->unkf0, self->unk230, 0, 0, 1, self->unk25c, self->unk260);

    if (!(result < 0.0f))
    {
        self->unke0 = result / self->unk258;
        self->unkd8 = 0;
    }
    else
    {
        self->unke0 = self->unk25c / self->unk258;
        self->unkd8 = 1;
    }

    self->unk240 = func_004737E0(self->unk50, D_3E4C50);
    self->unk220 = self->unk60;
    self->unk1da = 1;
    return 1;
}

struct Battle3C7CE0Object2
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x158];
    s32 unk244;
};

struct Battle3C7CE0ObjectBase
{
    u8 unk00[0x18];
};

class Battle3C7CE0Object : public Battle3C7CE0ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

extern u8 D_1700F0[];
extern u8 D_170110[];
extern u8 D_16F5E0[];
extern u8 D_16F600[];

void func_003B5F70(void* object0, s32 value1);

void func_002710B0(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C7CE0(Battle3C7CE0Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_1700F0;
        self->unke8 = (s32)D_170110;
        s32 value244 = self->unk244;

        if (value244 != 0)
        {
            ((Battle3C7CE0Object*)(value244 + 0x820))->func_slot0C();
            self->unk244 = 0;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_16F5E0;
            self->unke8 = (s32)D_16F600;
            func_003B5F70(self->unkd0, 0);
            func_002710B0(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3C7DA0Object
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0xC0];
    s8 unk1ac;
    u8 unk1ad[0x93];
    s32 unk240;
    s32 unk244;
    s32 unk248;
    s32 unk24c;
    s32 unk250;
    s32 unk254;
    float unk258;
    float unk25c;
    float unk260;
    float unk264;
    s32 unk268;
    float unk26c;
    s32 unk270;
    u8 unk274[0x2];
    s8 unk276;
    s8 unk277;
    s8 unk278;
    s8 unk279;
};

void func_00271160(void* object0);

void func_003B60D0(void* object0);

extern u8 D_16F5E0[];

extern u8 D_16F600[];
extern u8 D_1700F0[];
extern u8 D_170110[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C7DA0(Battle3C7DA0Object* self)
{
    func_00271160(self);
    func_003B60D0(self->unkd0);
    self->unk00 = (s32)D_16F5E0;
    self->unke8 = (s32)D_16F600;
    self->unk00 = (s32)D_1700F0;
    self->unke8 = (s32)D_170110;
    self->unk1ac = 0;
    self->unk240 = 0;
    self->unk244 = 0;
    self->unk248 = 0;
    self->unk24c = 0;
    self->unk250 = 0;
    self->unk254 = 0;
    self->unk258 = 50.0f;
    self->unk25c = 2000.0f;
    self->unk260 = 100.0f;
    self->unk264 = 400.0f;
    self->unk268 = 0x3B23D70A;
    self->unk26c = 10.0f;
    self->unk270 = 1;
    self->unk276 = 0;
    self->unk277 = 0;
    self->unk278 = 0;
    self->unk279 = 0;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C7E70);

struct Battle3C80E0Object3
{
    u8 unk00[0x28];
};

struct Battle3C80E0Object2
{
    Battle3C80E0Object3 unk00[1];
};

struct Battle3C80E0Object
{
    u8 unk00[0x478];
    float unk478;
};

void func_003C80E0(Battle3C80E0Object2* self, s32 value, float amount)
{
    Battle3C80E0Object* target = (Battle3C80E0Object*)&self->unk00[value];
    target->unk478 = amount;
}

struct Battle3C8100Object
{
    u8 unk00[0x14];
    s32 unk14;
    u8 unk18[0xC];
    u8 unk24;
    u8 unk25[0x3];
};

void func_003C8100(s32 value, s32 value2, s32 value3, s32 value4)
{
    s32 state = value2;
    Battle3C8100Object* target = (Battle3C8100Object*)(value + state * 40 + 0x460);

    while (value3 >= state)
    {
        state++;
        target->unk24 |= 0x10;
        target->unk14 = value4;
        target++;
    }
}

struct Battle3C8150Object2
{
    u8 unk00[0x460];
    u8 unk460[400];
    s32 unk5f0;
};

struct Battle3C8150Object
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0x10];
    u8 unk24;
    u8 unk25[0x3];
};

void func_003C8150(Battle3C8150Object2* self, s32 value)
{
    s32 value5f0 = self->unk5f0;
    Battle3C8150Object* target = (Battle3C8150Object*)self->unk460;
    s32 state = 0;

    while (state < value5f0)
    {
        target->unk24 |= 8;
        target->unk10 = value;
        target++;
        state++;
    }
}

void func_003C8240(IndexedRecordTableOwnertext_003C1A40* self, s32 index, u32 value)
{
    IndexedRecordOwnertext_003C1A40* record = &self->records[index];
    record->flags24 |= 0x10;
    record->value14 = value;
}

void func_003C8270(IndexedRecordTableOwnertext_003C1A40* self, s32 index, u32 value)
{
    IndexedRecordOwnertext_003C1A40* record = &self->records[index];
    record->flags24 |= 0x08;
    record->value10 = value;
}

void func_003C82A0(IndexedRecordTableOwnertext_003C1A40* self, s32 index, u32 value)
{
    IndexedRecordOwnertext_003C1A40* record = &self->records[index];
    record->flags24 |= 0x04;
    record->value0C = value;
}

void func_003C82D0(IndexedRecordTableOwnertext_003C1A40* self, s32 index, u32 value)
{
    IndexedRecordOwnertext_003C1A40* record = &self->records[index];
    record->flags24 |= 0x02;
    record->value08 = value;
}

void func_003C8300(IndexedRecordTableOwnertext_003C1A40* self, s32 index, float first, float second)
{
    IndexedRecordOwnertext_003C1A40* record = &self->records[index];
    record->flags24 |= 0x01;
    record->first = first;
    record->second = second;
}

void func_003C8330(IndexedRecordTableOwnertext_003C1A40* self, s32 index)
{
    IndexedRecordOwnertext_003C1A40* record = &self->records[index];
    record->flags24 |= 0x20;
}

struct Battle3C8350Object
{
    u8 unk00[0x460];
    u8 unk460[1];
};

struct Battle3C8350Object2
{
    u8 unk00[0x26];
    s8 unk26;
    u8 unk27[0x1];
};

void func_003C8350(Battle3C8350Object* self, s8 value)
{
    Battle3C8350Object2* target = (Battle3C8350Object2*)((Battle3C8350Object*)self)->unk460;

    for (s32 i = 0; i < 10; i++)
    {
        target->unk26 = value;
        target++;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C8390);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C83D0);

struct Battle3C8640Object
{
    u8 unk00[0x39A];
    s8 unk39a;
    u8 unk39b[0xBD];
    s8 unk458;
    u8 unk459[0x19B];
    s8 unk5f4;
};

u8 func_003B31B0(void* object0, void* object1, s32 value2);

u8 func_003C8640(Battle3C8640Object* self, void* object, s32 value)
{
    self->unk458 = 0;
    self->unk39a = 2;
    self->unk5f4 = 3;
    return (func_003B31B0(self, object, value) & 0xFF) != 0;
}

struct Battle3C8680Object
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x344];
    s32 unk5f0;
    u8 unk5f4[0x1];
    s8 unk5f5;
    s8 unk5f6;
    s8 unk5f7;
    s8 unk5f8;
    s8 unk5f9;
};

s32 func_003B3430(void* object0);

extern u8 D_170160[];

extern u8 D_170184[];

void func_003C8350(void* object0, s32 value1);

void* func_003C8680(Battle3C8680Object* self)
{
    func_003B3430(self);
    self->unk00 = (s32)D_170160;
    self->unk2a8 = (s32)D_170184;
    func_003C8350(self, 0);
    self->unk5f0 = 0;
    self->unk5f5 = 0;
    self->unk5f6 = 0;
    self->unk5f7 = 0;
    self->unk5f8 = 1;
    self->unk5f9 = 1;
    return self;
}

struct Battle3C86F0Object
{
    u8 unk00[0x338];
    s32 unk338;
    u8 unk33c[0x1BF];
    u8 unk4fb;
};

float func_00234420(void* object0, s32 value1);

void func_003C86F0(Battle3C86F0Object* self)
{
    if (self->unk4fb != 0)
    {
        void* valuef0 = D_1B6468->unk68->unkf0;

        if (valuef0 != 0)
        {
            func_00234420(valuef0, self->unk338);
        }

        self->unk4fb = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C8740);

struct Battle3C8900Object
{
    u8 unk00[0x30];
    s32 unk30;
    u8 unk34[0x10];
    s32 unk44;
};

extern u8 D_16CB10[];
extern u8 D_16BB00[];

void operator delete[](void* object);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C8900(Battle3C8900Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk44 = (s32)D_16CB10;

        if (self != 0)
        {
            self->unk44 = (s32)D_16BB00;
            s32 value30 = self->unk30;

            if (value30 != 0)
            {
                operator delete[]((void*)(value30 - 0x10));
            }

            self->unk30 = 0;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3C8990Object
{
    u8 unk00[0x290];
    u8 unk290[269];
    s8 unk39d;
    u8 unk39e[0xE];
    s8 unk3ac;
    u8 unk3ad[0xC3];
    FieldVec4A unk470;
    u8 unk480[0x40];
    s32 unk4c0;
    u8 unk4c4[0x32];
    u8 unk4f6;
    u8 unk4f7[0x1];
    s8 unk4f8;
    u8 unk4f9[0x4];
    u8 unk4fd;
};

struct Battle3C8990Object2
{
    FieldVec4A unk00;
};

float func_003B41F0(void* object0);

void func_003C8A10(void* object0);

void func_003C8990(Battle3C8990Object* self, s32 value, Battle3C8990Object2* object, void* object2)
{
    if (self->unk4c0 == 0)
    {
        self->unk3ac = 1;
    }

    self->unk470 = object->unk00;
    func_003B41F0(self->unk290);

    if (self->unk4fd == 0)
    {
        if (self->unk4f6 != 0)
        {
            func_003C8A10(self);
            return;
        }

        self->unk4f8 = 0;
        self->unk39d = 0;
        return;
    }

    self->unk39d = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C8A10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C8B30);

struct Battle3C90A0Object
{
    u8 unk00[0x398];
    u8 unk398;
};

u8 func_003B31B0(void* object0, void* object1, s32 value2);

void func_003C90A0(Battle3C90A0Object* self, void* object, s32 value)
{
    self->unk398 |= 0x20;
    func_003B31B0(self, object, value);
}

struct Battle3C90D0Object
{
    u8 unk00[0x178];
    s32 unk178;
    u8 unk17c[0x13F];
    u8 unk2bb;
};

float func_00234420(void* object0, s32 value1);

void func_003C90D0(Battle3C90D0Object* self)
{
    if (self->unk2bb != 0)
    {
        void* valuef0 = D_1B6468->unk68->unkf0;

        if (valuef0 != 0)
        {
            func_00234420(valuef0, self->unk178);
        }

        self->unk2bb = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C9120);

struct Battle3C92E0Object
{
    u8 unk00[0xD0];
    u8 unkd0[269];
    s8 unk1dd;
    u8 unk1de[0xE];
    s8 unk1ec;
    u8 unk1ed[0x43];
    FieldVec4A unk230;
    u8 unk240[0x40];
    s32 unk280;
    u8 unk284[0x32];
    u8 unk2b6;
    u8 unk2b7[0x1];
    s8 unk2b8;
    u8 unk2b9[0x4];
    u8 unk2bd;
};

struct Battle3C92E0Object2
{
    FieldVec4A unk00;
};

float func_003B41F0(void* object0);

void func_003C9360(void* object0);

void func_003C92E0(Battle3C92E0Object* self, s32 value, Battle3C92E0Object2* object)
{
    if (self->unk280 == 0)
    {
        self->unk1ec = 1;
    }

    self->unk230 = object->unk00;
    func_003B41F0(self->unkd0);

    if (self->unk2bd == 0)
    {
        if (self->unk2b6 != 0)
        {
            func_003C9360(self);
            return;
        }

        self->unk2b8 = 0;
        self->unk1dd = 0;
        return;
    }

    self->unk1dd = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C9360);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C9480);

struct Battle3C9A00Object
{
    u8 unk00[0x1D8];
    u8 unk1d8;
};

u8 func_003B3C00(void* object0, void* object1, s32 value2, s32 value3);

void func_003C9A00(Battle3C9A00Object* self, void* object, s32 value, s32 value2)
{
    self->unk1d8 |= 0x20;
    func_003B3C00(self, object, value, value2);
}

struct Battle3C9A30Object
{
    u8 unk00[0x50];
    FieldVec4A unk50;
    s32 unk60;
    u8 unk64[0x14];
    float unk78;
    u8 unk7c[0x17];
    s8 unk93;
};

struct Battle3C9A30Object2
{
    FieldVec4A unk00;
};

void func_003C9A30(Battle3C9A30Object* self, s32 value, Battle3C9A30Object2* object, float amount)
{
    self->unk60 = value;

    if (object != 0)
    {
        self->unk50 = object->unk00;
    }

    self->unk78 = amount;

    if (!(amount <= 0.0f))
    {
        self->unk93 = 1;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C9A70);

struct Battle3C9DF0Object
{
    u8 unk00[0x64];
    s32 unk64;
    s32 unk68;
    u8 unk6c[0x8];
    s32 unk74;
    u8 unk78[0x4];
    s32 unk7c;
    s32 unk80;
    s32 unk84;
    u8 unk88[0x4];
    s32 unk8c;
    s8 unk90;
    s8 unk91;
    u8 unk92[0x2];
    s8 unk94;
    s8 unk95;
    s8 unk96;
    s8 unk97;
    s8 unk98;
    s8 unk99;
    s8 unk9a;
    s8 unk9b;
    u8 unk9c[0x1];
    s8 unk9d;
    u8 unk9e[0x2];
    s32 unka0;
};

extern u8 D_15EE20[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003C9DF0(Battle3C9DF0Object* self)
{
    self->unka0 = (s32)D_15EE20;
    self->unk68 = 0;
    self->unk64 = 0;
    self->unk74 = 0;
    self->unk7c = 0;
    self->unk80 = 0;
    self->unk84 = 0x3D088889;
    self->unk8c = -1;
    self->unk90 = 0xF;
    self->unk91 = 0;
    self->unk94 = 0;
    self->unk95 = 0;
    self->unk96 = 1;
    self->unk97 = 0;
    self->unk98 = 1;
    self->unk99 = 0;
    self->unk9a = 1;
    self->unk9b = 0;
    self->unk9d = 0;
    return self;
}

void func_003C9E60(u8* self)
{
    if (self[0x36C] == 0)
    {
        self[0x36C] = 1;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003C9E80);

struct Battle3CA170Object;

struct Battle3CA170Object2
{
    u8 unk00[0x344];
    Battle3CA170Object* unk344;
    s32 unk348;
};

struct Battle3CA170Object
{
    s32 unk00;
};

u8 func_003B31B0(void* object0, void* object1, s32 value2);

void* operator new[](u32 size, s32 value);

s32 func_003CA170(Battle3CA170Object2* self, void* object, s32 value)
{
    if (!(func_003B31B0(self, object, value) & 0xFF))
    {
        return 0;
    }

    self->unk344 = (Battle3CA170Object*)operator new[](4, 0);
    Battle3CA170Object* target = self->unk344;

    if (target != 0)
    {
        target->unk00 = -1;
        self->unk348 = 1;
    }

    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CA1E0);

struct Battle3CA360Object;
struct Battle3CA360Object3;
struct Battle3CA360Object4;

struct Battle3CA360Object2
{
    u8 unk00[0x124];
    Battle3CA360Object* unk124;
};

struct Battle3CA360Object
{
    Battle3CA360Object3* unk00;
    Battle3CA360Object4* unk04;
};

struct Battle3CA360Object3
{
    u8 unk00[0x380];
    float unk380;
    float unk384;
};

struct Battle3CA360Object4
{
    u8 unk00[0x380];
    float unk380;
    float unk384;
};

void func_003CA360(Battle3CA360Object2* self, float amount, float amount2)
{
    Battle3CA360Object3* target3;
    Battle3CA360Object4* target4;
    Battle3CA360Object* target = self->unk124;

    if (target != 0)
    {
        target3 = target->unk00;
    }
    else
    {
        target3 = 0;
    }

    if (target3 != 0)
    {
        target3->unk380 = amount;
        target3->unk384 = amount;
    }

    Battle3CA360Object* target2 = self->unk124;

    if (target2 != 0)
    {
        target4 = target2->unk04;
    }
    else
    {
        target4 = 0;
    }

    if (target4 != 0)
    {
        target4->unk380 = amount2;
        target4->unk384 = amount2;
    }
}

struct Battle3CA3C0Object;
struct Battle3CA3C0Object2;

struct Battle3CA3C0Object3
{
    u8 unk00[0x124];
    Battle3CA3C0Object2* unk124;
    u8 unk128[0xF8];
    Battle3CA3C0Object* unk220;
};

struct Battle3CA3C0Object
{
    u8 unk00[0x4];
    Battle3CA3C0Object* unk04;
    Battle3CA3C0Object* unk08;
    u8 unk0c[0x38];
    s32 unk44;
    s32 unk48;
};

struct Battle3CA3C0Object2
{
    s32 unk00;
    s32 unk04;
};

void func_003CA3C0(Battle3CA3C0Object3* self, Battle3CA3C0Object* object)
{
    s32 value4;
    s32 state;
    Battle3CA3C0Object* target = self->unk220;

    if (target != 0)
    {
        target->unk04 = object;
        object->unk08 = self->unk220;
    }

    self->unk220 = object;
    Battle3CA3C0Object2* target2 = self->unk124;

    if (target2 != 0)
    {
        value4 = target2->unk04;
    }
    else
    {
        value4 = 0;
    }

    if (target2 != 0)
    {
        state = target2->unk00;
    }
    else
    {
        state = 0;
    }

    object->unk44 = state;
    object->unk48 = value4;
}

class Battle3CA420Object3;
struct Battle3CA420Object4;

class Battle3CA420Object3
{
public:
    virtual void func_slot08(s32 value0);

    Battle3CA420Object4* unk04;
    Battle3CA420Object3* unk08;
    u8 unk0c[0x40];
    u8 unk4c;
};

struct Battle3CA420Object4
{
    u8 unk00[0x8];
    Battle3CA420Object3* unk08;
};

struct Battle3CA420ObjectBase
{
    u8 unk00[0x18];
};

class Battle3CA420Object : public Battle3CA420ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

float func_003B3710(void* object0);

void func_003CA1E0(void* object0);

u8 func_003B5CC0(void* object0);

void func_003CA420(BattleClass170350* self)
{
    Battle3CA420Object3* target3;
    Battle3CA420Object3* target;
    Battle3CA420Object4* target2;

    if (has_missing_bits(D_1B6468->unk68->unk02, self->unk2a4) == 0)
    {
        func_003B3710(self);
        target3 = (Battle3CA420Object3*)self->unk220;

        if (target3 != 0)
        {
            do
            {
                target = target3->unk08;
                func_003CA1E0(target3);

                if (target3->unk4c != 0)
                {
                    target2 = target3->unk04;

                    if (target2 != 0)
                    {
                        target2->unk08 = target;
                    }
                    else
                    {
                        self->unk220 = target;
                    }

                    if (target != 0)
                    {
                        target->unk04 = target2;
                    }

                    if (target3 != 0)
                    {
                        target3->func_slot08(1);
                    }

                    FlushCache(0);
                }

                target3 = target;
            } while (target != 0);
        }

        if (self->unk39d != 0 && !func_003B5CC0(&self->unk290))
        {
            ((Battle3CA420Object*)&self->unk290)->func_slot0C();
        }
    }
}

class Battle3CA540Object;

struct Battle3CA540Object2
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x134];
    Battle3CA540Object* unk220;
};

class Battle3CA540Object
{
public:
    virtual void func_slot08(s32 value0);

    u8 unk04[0x4];
    Battle3CA540Object* unk08;
};

extern u8 D_170350[];
extern u8 D_170370[];
extern u8 D_16F5E0[];
extern u8 D_16F600[];

void func_003B5F70(void* object0, s32 value1);

void func_002710B0(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CA540(Battle3CA540Object2* self, s16 value)
{
    Battle3CA540Object* target;

    if (self != 0)
    {
        self->unk00 = (s32)D_170350;
        self->unke8 = (s32)D_170370;
        Battle3CA540Object* target2 = self->unk220;

        if (target2 != 0)
        {
            do
            {
                target = target2->unk08;

                if (target2 != 0)
                {
                    target2->func_slot08(1);
                }

                target2 = target;
            } while (target != 0);
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_16F5E0;
            self->unke8 = (s32)D_16F600;
            func_003B5F70(self->unkd0, 0);
            func_002710B0(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Func003CA620Object
{
    char unk00[0x50];
    void* unk50;
};

void* func_003CA620(void* object)
{
    return (char*)((Func003CA620Object*)object)->unk50 + 0x60;
}

struct Func003CA630Target
{
    char unk00[0x4C];
    float unk4C;
};

float func_003CA630(void* object)
{
    Func003CA630Target* target = (Func003CA630Target*)((Func003CA620Object*)object)->unk50;
    return target->unk4C;
}

struct Battle3CA640Object
{
    u8 unk00[0x30];
    s32 unk30;
    u8 unk34[0x10];
    s32 unk44;
};

extern u8 D_16CB30[];
extern u8 D_16BB00[];

void operator delete[](void* object);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CA640(Battle3CA640Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk44 = (s32)D_16CB30;

        if (self != 0)
        {
            self->unk44 = (s32)D_16BB00;
            s32 value30 = self->unk30;

            if (value30 != 0)
            {
                operator delete[]((void*)(value30 - 0x10));
            }

            self->unk30 = 0;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CA6D0);

struct Func003CA700Target
{
    char unk00[0x2C];
    float unk2C;
};

float func_003CA700(void* object)
{
    Func003CA700Target* target = (Func003CA700Target*)((Func003CA620Object*)object)->unk50;
    return 0.0078125f * target->unk2C;
}

void func_003CA720(void* object)
{
}

void func_003CA730(void* object)
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CA740);

struct Battle3CA970Object
{
    u8 unk00[0x30];
    s32 unk30;
    u8 unk34[0x10];
    s32 unk44;
};

extern u8 D_16D650[];
extern u8 D_16BB00[];

void operator delete[](void* object);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CA970(Battle3CA970Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk44 = (s32)D_16D650;

        if (self != 0)
        {
            self->unk44 = (s32)D_16BB00;
            s32 value30 = self->unk30;

            if (value30 != 0)
            {
                operator delete[]((void*)(value30 - 0x10));
            }

            self->unk30 = 0;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

void* func_003CAA00(void* object)
{
    return (char*)((Func003CA620Object*)object)->unk50 + 0x20;
}

struct Func003CAA10Target
{
    char unk00[0x57C];
    float unk57C;
};

float func_003CAA10(void* object)
{
    Func003CAA10Target* target = (Func003CAA10Target*)((Func003CA620Object*)object)->unk50;
    return target->unk57C;
}

struct Battle3CAA20Object
{
    u8 unk00[0x30];
    s32 unk30;
    u8 unk34[0x10];
    s32 unk44;
};

extern u8 D_16D690[];
extern u8 D_16BB00[];

void operator delete[](void* object);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CAA20(Battle3CAA20Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk44 = (s32)D_16D690;

        if (self != 0)
        {
            self->unk44 = (s32)D_16BB00;
            s32 value30 = self->unk30;

            if (value30 != 0)
            {
                operator delete[]((void*)(value30 - 0x10));
            }

            self->unk30 = 0;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CAAB0);

struct Battle3CAB10Object
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0x4];
    s32 unk58;
};

void func_003CD9B0(void* object0, s32 value1);

void func_003CAB10(Battle3CAB10Object* self)
{
    func_003CD9B0(self->unk50, self->unk58);
}

struct Battle3CAB30Object
{
    u8 unk00[0xB0C];
    s32 unkb0c;
    s32 unkb10;
    u8 unkb14[0x8];
    float unkb1c;
    float unkb20;
    s32 unkb24;
    s32 unkb28;
    float unkb2c;
};

struct Battle3CAB30Object2
{
    u8 unk00[0xB0C];
    s32 unkb0c;
    s32 unkb10;
    u8 unkb14[0x8];
    float unkb1c;
    float unkb20;
    s32 unkb24;
    s32 unkb28;
    float unkb2c;
};

void func_003CAB30(Battle3CAB30Object* self, Battle3CAB30Object2* object)
{
    ((LibImageModel*)self)->LibImageModel::copy_image_state((LibImageModel*)object);
    self->unkb1c = object->unkb1c;
    self->unkb20 = object->unkb20;
    self->unkb24 = object->unkb24;
    self->unkb28 = object->unkb28;
    self->unkb2c = object->unkb2c;
    self->unkb0c = object->unkb0c;
    self->unkb10 = object->unkb10;
}

s32 func_003CABA0(void* object)
{
    return 3;
}

s32 func_003CABB0(void* object)
{
    return 1;
}

FieldPooledFloatTrack::~FieldPooledFloatTrack()
{
}

void func_003CAC40(void* object)
{
}

s32 func_003CAC50(void* object)
{
    return 1;
}

s32 func_003CAC60(void* object)
{
    return 3;
}

s32 func_003CAC70(void* object)
{
    return 1;
}

void func_003CAC80(void* object)
{
}

struct Battle3CAC90Object2;

struct Battle3CAC90Object
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3CAC90Object2* unk1c;
    s32 unk20;
};

struct Battle3CAC90Object2
{
    s32 unk00[1];
};

extern u8 D_16ED80[];
extern u8 D_15ED70[];

void operator delete[](void* object);

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CAC90(Battle3CAC90Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16ED80;

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 i = 0; i < self->unk20; i++)
                {
                    s32 state = self->unk1c->unk00[i];

                    if (state >= 0 && resident_sound_is_active((ResidentSound*)g_sound, state) != 0)
                    {
                        resident_sound_stop((ResidentSound*)g_sound, state, 0);
                        self->unk1c->unk00[i] = -1;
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

s32 func_003CADE0(void* object)
{
    return 1;
}

struct Battle3CADF0Object
{
    s32 unk00;
};

extern u8 D_16EE20[];
extern u8 D_16BC50[];
extern u8 D_15D380[];

void func_004A8E30(s32 value0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CADF0(Battle3CADF0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16EE20;

        if (self != 0)
        {
            self->unk00 = (s32)D_16BC50;

            if (self != 0)
            {
                self->unk00 = (s32)D_15D380;
                func_004A8E30((s32)self, 0);
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

void func_003CAE70(void* object)
{
}

s32 func_003CAE80(void* object)
{
    return 1;
}

/** @brief Destroy the object. */
BattleClass16F1D0::~BattleClass16F1D0()
{
}

/** Model drawn in bucket 4, with vtables D_158EF0 and D_158FA4 in main data. */
class FieldFootprintModel : public LibModel
{
public:
    virtual ~FieldFootprintModel();

    /** @brief Draw in bucket 4. */
    virtual void set_default_draw_bucket();
};

#pragma push
#pragma optimization_level 4
/** @brief Destroy the model. */
FieldFootprintModel::~FieldFootprintModel()
{
}
#pragma pop

#pragma push
#pragma inline_depth(6)
/** @brief Destroy the object. */
FieldPlayerTrailEffect::~FieldPlayerTrailEffect()
{
}
#pragma pop

void func_003CB000(void* object)
{
    FloatScaleStateView* state = (FloatScaleStateView*)object;
    func_003B06B0(object);
    state->unk70 = 1.0f / state->unk60 * state->unk28;
}

struct Battle3CB040Object
{
    s32 unk00;
};

extern u8 D_16F470[];

void func_003B1410(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CB040(Battle3CB040Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16F470;
        func_003B1410(self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

void func_003CB0A0(void* object)
{
    FloatScaleStateView* state = (FloatScaleStateView*)object;
    func_003B06B0(object);
    state->unk60 = 1.0f / state->unk2C * state->unk28;
}

struct Battle3CB0E0Object
{
    s32 unk00;
};

extern u8 D_16F490[];

void func_003B1410(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CB0E0(Battle3CB0E0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16F490;
        func_003B1410(self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

void func_003CB140(void* object)
{
    FloatScaleStateView* state = (FloatScaleStateView*)object;
    func_003B06B0(object);
    state->unk60 = 1.0f / state->unk2C * state->unk28;
}

void func_003CB180(void* object)
{
}

s32 func_003CB190(void* object)
{
    return 1;
}

s32 func_003CB1A0(void* object)
{
    return 1;
}

class Battle3CB1B0Object2;

struct Battle3CB1B0Object
{
    u8 unk00[0x30];
    Battle3CB1B0Object2* unk30;
};

class Battle3CB1B0Object2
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

};

void func_003CB1B0(Battle3CB1B0Object* self)
{
    self->unk30->func_slotFC();
}

struct Battle3CB1E0ObjectBase
{
    u8 unk00[0xC];
};

class Battle3CB1E0Object : public Battle3CB1E0ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual s32 func_slot18();

};

bool func_003CB1E0(s32 value)
{
    return !((Battle3CB1E0Object*)(value + 0x30))->func_slot18();
}

s32 func_003CB210(void* object)
{
    return 3;
}

s32 func_003CB220(void* object)
{
    return 1;
}

struct Battle3CB230Object2;

struct Battle3CB230Object
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3CB230Object2* unk1c;
    s32 unk20;
};

struct Battle3CB230Object2
{
    s32 unk00[1];
};

extern u8 D_16F8B0[];
extern u8 D_15ED70[];

void operator delete[](void* object);

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CB230(Battle3CB230Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16F8B0;

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 i = 0; i < self->unk20; i++)
                {
                    s32 state = self->unk1c->unk00[i];

                    if (state >= 0 && resident_sound_is_active((ResidentSound*)g_sound, state) != 0)
                    {
                        resident_sound_stop((ResidentSound*)g_sound, state, 0);
                        self->unk1c->unk00[i] = -1;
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

s32 func_003CB380(void* object)
{
    return 1;
}

/** Store 0x1 at receiver offset 0x528. */
void func_003CB390(ConstantByteSetterOwnertext_003C1A40* self)
{
    self->unk528 = 0x1;
}

struct Battle3CB3A0Object
{
    s32 unk00;
    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1B4];
    u8 unk460[160];
    s32 unk500;
};

extern u8 D_16F8E0[];
extern u8 D_16F904[];
extern u8 D_16F940[];
extern u8 D_1701D0[];
extern u8 D_1701F4[];
extern u8 D_170230[];

void func_0027B820(void* object0, s32 value1);

void func_00267EE0(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CB3A0(Battle3CB3A0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16F8E0;
        self->unk2a8 = (s32)D_16F904;
        self->unk500 = (s32)D_16F940;

        if (self != 0)
        {
            self->unk00 = (s32)D_1701D0;
            self->unk2a8 = (s32)D_1701F4;
            self->unk500 = (s32)D_170230;
            func_0027B820(self->unk460, 0);
            func_00267EE0(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3CB450Object
{
    s32 unk00;
    u8 unk04[0x2C];
    u8 unk30[12];
    s32 unk3c;
};

extern u8 D_16F970[];
extern u8 D_16F99C[];
extern u8 D_15EE40[];
extern u8 D_15EE6C[];

void func_0039C0E0(void* object0, s32 value1);

extern u8 D_15EE90[];

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CB450(Battle3CB450Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16F970;
        self->unk3c = (s32)D_16F99C;

        if (self != 0)
        {
            self->unk00 = (s32)D_15EE40;
            self->unk3c = (s32)D_15EE6C;
            func_0039C0E0(self->unk30, 0);

            if (self != 0)
            {
                self->unk00 = (s32)D_15EE90;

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

class Battle3CB530Object2;

struct Battle3CB530Object
{
    u8 unk00[0x30];
    Battle3CB530Object2* unk30;
};

class Battle3CB530Object2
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

};

void func_003CB530(Battle3CB530Object* self)
{
    self->unk30->func_slotFC();
}

struct Battle3CB560ObjectBase
{
    u8 unk00[0xC];
};

class Battle3CB560Object : public Battle3CB560ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual s32 func_slot18();

};

bool func_003CB560(s32 value)
{
    return !((Battle3CB560Object*)(value + 0x30))->func_slot18();
}

struct Battle3CB590Object
{
    s32 unk00;
    u8 unk04[0x38];
    s32 unk3c;
};

extern u8 D_16F9C0[];
extern u8 D_16F9EC[];

void func_003B7710(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CB590(Battle3CB590Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16F9C0;
        self->unk3c = (s32)D_16F9EC;
        func_003B7710(self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** @brief Destroy the object. */
BattleClass16FA10::~BattleClass16FA10()
{
}

/** @brief Destroy the object. */
BattleClass16FA70::~BattleClass16FA70()
{
}

void func_003CB6E0(void* object)
{
}

s32 func_003CB6F0(void* object)
{
    return 3;
}

void func_003CB700(void* object)
{
}

s32 func_003CB710(void* object)
{
    return 1;
}

void func_003CB720(void* object)
{
}

/** @brief Destroy the object. */
BattleClass16FD60::~BattleClass16FD60()
{
}

struct Battle3CB7D0Object
{
    s32 unk00;
    u8 unk04[0xE4];
    s32 unke8;
};

extern u8 D_170000[];
extern u8 D_170020[];
extern u8 D_15EDC0[];
extern u8 D_15EDE0[];

void func_0027BC40(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CB7D0(Battle3CB7D0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_170000;
        self->unke8 = (s32)D_170020;

        if (self != 0)
        {
            self->unk00 = (s32)D_15EDC0;
            self->unke8 = (s32)D_15EDE0;
            func_0027BC40(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3CB860Object
{
    s32 unk00;
    u8 unk04[0xE4];
    s32 unke8;
};

extern u8 D_170060[];
extern u8 D_170080[];
extern u8 D_15EDC0[];
extern u8 D_15EDE0[];

void func_0027BC40(void* object0, s32 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003CB860(Battle3CB860Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_170060;
        self->unke8 = (s32)D_170080;

        if (self != 0)
        {
            self->unk00 = (s32)D_15EDC0;
            self->unke8 = (s32)D_15EDE0;
            func_0027BC40(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** @brief Destroy the object. */
BattleClass1702F0::~BattleClass1702F0()
{
}

s32 func_003CB990(void* object)
{
    return 3;
}

void func_003CB9A0(u8* object)
{
    *(u32*)(object + 0x44) = 0;
}

float func_003CB9B0(void* object)
{
    return 1.0f;
}

s32 func_003CB9C0(void* object)
{
    return 1;
}

s32 func_003CB9D0(void* object)
{
    return 3;
}

void func_003CB9E0(u8* object)
{
    *(u32*)(object + 0x44) = 0;
}

float func_003CB9F0(void* object)
{
    return 1.0f;
}

s32 func_003CBA00(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CBA10);

void func_003CBE90(u8* object, u32 first, u32 second)
{
    *(u32*)(object + 0xB0) = first;
    *(u32*)(object + 0xB4) = second;
}

void func_003CBEA0(u8* object)
{
    *(u32*)(object + 0xB0) = 0;
    *(u32*)(object + 0xB4) = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CBEB0);

s32 func_003CC090(void* object)
{
    return 1;
}

s32 func_003CC0A0(void* object)
{
    return 3;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CC0B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CCF20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CD610);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CD880);

struct Battle3CD950Object2
{
    u8 unk00[0x10];
    s32 unk10;
    s32 unk14;
    u8 unk18[0x8];
    s32 unk20;
    u8 unk24[0x86];
    u8 unkaa;
};

struct Battle3CD950Object
{
    u8 unk00[0x10];
    u8 unk10[200];
    u8 unkd8;
};

s32 func_003CD950(Battle3CD950Object2* self, s32 value)
{
    Battle3CD950Object* target = (Battle3CD950Object*)(self->unk14 + value * 0x110);

    if (self->unkaa == 0 && target->unkd8 != 0)
    {
        return self->unk20 + ((value * self->unk10) << 6) + 0x10;
    }

    return (s32)target->unk10;
}

struct Battle3CD9B0Object3
{
    u8 unk00[0x10];
    s32 unk10;
    s32 unk14;
    u8 unk18[0x8];
    s32 unk20;
};

struct Battle3CD9B0Object
{
    u8 unk00[0x2C];
    float unk2c;
    u8 unk30[0xA8];
    u8 unkd8;
};

struct Battle3CD9B0Object2
{
    u8 unk00[0x2C];
    float unk2c;
};

float func_003CD9B0(Battle3CD9B0Object3* self, s32 value)
{
    Battle3CD9B0Object* target = (Battle3CD9B0Object*)(self->unk14 + value * 0x110);

    if (target->unkd8 != 0)
    {
        Battle3CD9B0Object2* target2 = (Battle3CD9B0Object2*)(self->unk20 + ((value * self->unk10) << 6));
        return 0.0078125f * target2->unk2c;
    }

    return 0.0078125f * target->unk2c;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CDA20);

s32 func_003CDEB0(void* object)
{
    return 1;
}

s32 func_003CDEC0(void* object)
{
    return 3;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CDED0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CED40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CF430);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CF6A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CF770);

void func_003CFE40(SourceByteStateSetterOwnertext_003C1A40* self, u8* first, void* second)
{
    self->unk48 = first;
    self->unk4C = second;
    self->unk50 = self->unk48[0] == 1;
}

void func_003CFE60(TwoWordClearArgStateOwnertext_003C1A40* self, s32 enabled)
{
    self->unk48 = 0;
    self->unk4C = 0;

    if (enabled)
    {
        self->unk50 = 1;
    }
    else
    {
        self->unk50 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003CFE90);

void func_003D0560(SourceByteStateSetterOwnertext_003C1A40* self, u8* first, void* second)
{
    self->unk48 = first;
    self->unk4C = second;
    self->unk50 = self->unk48[0] == 1;
}

void func_003D0580(TwoWordClearArgStateOwnertext_003C1A40* self, s32 enabled)
{
    self->unk48 = 0;
    self->unk4C = 0;

    if (enabled)
    {
        self->unk50 = 1;
    }
    else
    {
        self->unk50 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003D05B0);

void func_003D0C80(SourceByteStateSetterOwnertext_003C1A40* self, u8* first, void* second)
{
    self->unk48 = first;
    self->unk4C = second;
    self->unk50 = self->unk48[0] == 1;
}

void func_003D0CA0(TwoWordClearArgStateOwnertext_003C1A40* self, s32 enabled)
{
    self->unk48 = 0;
    self->unk4C = 0;

    if (enabled)
    {
        self->unk50 = 1;
    }
    else
    {
        self->unk50 = 0;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003C1A40", func_003D0CD0);

void func_003D1360(SourceByteStateSetterOwnertext_003C1A40* self, u8* first, void* second)
{
    self->unk48 = first;
    self->unk4C = second;
    self->unk50 = self->unk48[0] == 1;
}

void func_003D1380(TwoWordClearArgStateOwnertext_003C1A40* self, s32 enabled)
{
    self->unk48 = 0;
    self->unk4C = 0;

    if (enabled)
    {
        self->unk50 = 1;
    }
    else
    {
        self->unk50 = 0;
    }
}

s32 func_003D13B0(void* object)
{
    return 0;
}

void func_003D13C0(void* object)
{
}

float func_003D13D0(void* object)
{
    return 100.0f;
}

void func_003D13E0(void* object)
{
}

void func_003D13F0(void* object)
{
}

void func_003D1400(void* object)
{
}

void func_003D1410(void* object)
{
}

void func_003D1420(void* object)
{
}

void func_003D1430(void* object)
{
}

void func_003D1440(void* object)
{
}

s32 func_003D1450(void* object)
{
    return 0;
}

void func_003D1460(void* object)
{
}

void func_003D1470(void* object)
{
}

void func_003D1480(void* object)
{
}

s32 func_003D1490(void* object)
{
    return 0;
}

void func_003D14A0(void* object)
{
}

void func_003D14B0(void* object)
{
}

void func_003D14C0(void* object)
{
}

void func_003D14D0(void* object)
{
}

void func_003D14E0(void* object)
{
}

s32 func_003D14F0(void* object)
{
    return 0;
}

void func_003D1500(void* object)
{
}

s32 func_003D1510(void* object)
{
    return 0;
}

void func_003D1520(void* object)
{
}

float func_003D1530(void* object)
{
    return 0.0f;
}

void func_003D1540(void* object)
{
}

void func_003D1550(void* object)
{
}

s32 func_003D1560(void* object)
{
    return 0;
}

void func_003D1570(void* object)
{
}

s32 func_003D1580(void* object)
{
    return 0;
}

void func_003D1590(void* object)
{
}

float func_003D15A0(void* object)
{
    return 0.0f;
}

s32 func_003D15B0(void* object)
{
    return 0;
}

void func_003D15C0(void* object)
{
}

float func_003D15D0(void* object)
{
    return 100.0f;
}

void func_003D15E0(void* object)
{
}

void func_003D15F0(void* object)
{
}

void func_003D1600(void* object)
{
}

void func_003D1610(void* object)
{
}

void func_003D1620(void* object)
{
}

void func_003D1630(void* object)
{
}

void func_003D1640(void* object)
{
}

s32 func_003D1650(void* object)
{
    return 0;
}

void func_003D1660(void* object)
{
}

void func_003D1670(void* object)
{
}

void func_003D1680(void* object)
{
}

s32 func_003D1690(void* object)
{
    return 0;
}

void func_003D16A0(void* object)
{
}

void func_003D16B0(void* object)
{
}

void func_003D16C0(void* object)
{
}

void func_003D16D0(void* object)
{
}

void func_003D16E0(void* object)
{
}

s32 func_003D16F0(void* object)
{
    return 0;
}

void func_003D1700(void* object)
{
}

s32 func_003D1710(void* object)
{
    return 0;
}

void func_003D1720(void* object)
{
}

float func_003D1730(void* object)
{
    return 0.0f;
}

void func_003D1740(void* object)
{
}

void func_003D1750(void* object)
{
}

s32 func_003D1760(void* object)
{
    return 0;
}

void func_003D1770(void* object)
{
}

s32 func_003D1780(void* object)
{
    return 0;
}

void func_003D1790(void* object)
{
}

float func_003D17A0(void* object)
{
    return 0.0f;
}

s32 func_003D17B0(void* object)
{
    return 0;
}

void func_003D17C0(void* object)
{
}

float func_003D17D0(void* object)
{
    return 100.0f;
}

void func_003D17E0(void* object)
{
}

void func_003D17F0(void* object)
{
}

void func_003D1800(void* object)
{
}

void func_003D1810(void* object)
{
}

void func_003D1820(void* object)
{
}

void func_003D1830(void* object)
{
}

void func_003D1840(void* object)
{
}

s32 func_003D1850(void* object)
{
    return 0;
}

void func_003D1860(void* object)
{
}

void func_003D1870(void* object)
{
}

void func_003D1880(void* object)
{
}

s32 func_003D1890(void* object)
{
    return 0;
}

void func_003D18A0(void* object)
{
}

void func_003D18B0(void* object)
{
}

void func_003D18C0(void* object)
{
}

void func_003D18D0(void* object)
{
}

void func_003D18E0(void* object)
{
}

s32 func_003D18F0(void* object)
{
    return 0;
}

void func_003D1900(void* object)
{
}

s32 func_003D1910(void* object)
{
    return 0;
}

void func_003D1920(void* object)
{
}

float func_003D1930(void* object)
{
    return 0.0f;
}

void func_003D1940(void* object)
{
}

void func_003D1950(void* object)
{
}

s32 func_003D1960(void* object)
{
    return 0;
}

void func_003D1970(void* object)
{
}

s32 func_003D1980(void* object)
{
    return 0;
}

void func_003D1990(void* object)
{
}

float func_003D19A0(void* object)
{
    return 0.0f;
}

s32 func_003D19B0(void* object)
{
    return 0;
}

void func_003D19C0(void* object)
{
}

float func_003D19D0(void* object)
{
    return 100.0f;
}

void func_003D19E0(void* object)
{
}

void func_003D19F0(void* object)
{
}

void func_003D1A00(void* object)
{
}

void func_003D1A10(void* object)
{
}

void func_003D1A20(void* object)
{
}

void func_003D1A30(void* object)
{
}
