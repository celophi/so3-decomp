#include "include_asm.h"
#include "overlays/3454-00/text_0022D9B0.h"
#include "overlays/1067-00/curve_tracks.h"
#include "overlays/lib/quad_widget.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/image_animation.h"
#include "main/main.h"
#include "main/resident_data.h"
#include "overlays/lib/field_runtime.h"

extern void func_4C4960(void* object);

extern u8 D_1746A0[];

typedef struct HalfwordSetterOwnertext_0022D9B0
{
    u8 unk00[0x6C];
    u16 unk6c;
} HalfwordSetterOwnertext_0022D9B0;

struct Battle22D9B0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
    u8 unk44[0xC];
    s32 unk50;
};

void func_004C4960(void* object0);

extern u8 D_15E230[];
extern u8 D_15E200[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0022D9B0(Battle22D9B0Object* self)
{
    func_004C4960(self);
    self->unk00 = (s32)D_15E230;
    self->unk40 = 0;
    self->unk50 = 0;
    self->unk00 = (s32)D_15E200;
    return self;
}

struct Battle22DA00Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
    u8 unk44[0xC];
    s32 unk50;
};

void func_004C4960(void* object0);

extern u8 D_15E230[];
extern u8 D_15E1D0[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0022DA00(Battle22DA00Object* self)
{
    func_004C4960(self);
    self->unk00 = (s32)D_15E230;
    self->unk40 = 0;
    self->unk50 = 0;
    self->unk00 = (s32)D_15E1D0;
    return self;
}

struct Battle22DA50Object2
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
    u8 unk44[0xC];
    u8 unk50[32];
    u8 unk70[1];
};

struct Battle22DA50Object
{
    s32 unk00;
    s32 unk04;
};

void func_004C4960(void* object0);

extern u8 D_15E320[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0022DA50(Battle22DA50Object2* self)
{
    func_004C4960(self);
    Battle22DA50Object* target = (Battle22DA50Object*)self->unk50;
    self->unk00 = (s32)D_15E320;
    self->unk40 = 0;

    do
    {
        target->unk04 = 0;
        target->unk00 = 0;
        target++;
    } while ((void*)target != (void*)self->unk70);

    return self;
}

struct Battle22DAB0ObjectBase
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0xC];
};

struct Battle22DAB0ObjectBase20
{
    s32 unk20;
    u8 unk24[0x8C];
    s32 unkb0;
    u8 unkb4[0x40];
    u8 unkf4[136];
    u8 unk17c[112];
    u8 unk1ec[1];
};

struct Battle22DAB0Object : public Battle22DAB0ObjectBase, public Battle22DAB0ObjectBase20
{
};

struct Battle22DAB0Object2
{
    u8 unk00[0x14];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x70];
    s32 unk8c[48];
    u8 unk14c[1];
};

struct Battle226850Object;

void* func_00226850(Battle226850Object* self);

extern u8 D_15E030[];
extern u8 D_15E04C[];
extern u8 D_15E0C0[];

void* func_0022DA50(Battle22DA50Object2* self);

void* func_0022DA00(Battle22DA00Object* self);

struct Battle226610Object;

void* func_00226610(Battle226610Object* self);

s32 func_0022C360(void* object0, s32 value1, s32 value2, s32 value3, s32 value4, void* object5, float value6);

struct Battle22DAB0ObjectLayout
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0xC];
    s32 unk20;
    u8 unk24[0x8C];
    s32 unkb0;
    u8 unkb4[0x40];
    u8 unkf4[136];
    u8 unk17c[112];
    u8 unk1ec[1];
    u8 unk1ed[0x133];
};

struct Battle22DAB0ObjectLayoutInit : Battle22DAB0ObjectLayout
{
    Battle22DAB0ObjectLayoutInit()
    {
        func_00226850((Battle226850Object*)this);
    }

    ~Battle22DAB0ObjectLayoutInit();
};

struct Battle22DAB0ObjectLayoutMade : Battle22DAB0ObjectLayoutInit
{
    Battle22DAB0ObjectLayoutMade()
    {
        unk10 = (s32)D_15E030;
        unk20 = (s32)D_15E04C;
        unkb0 = (s32)D_15E0C0;
        func_0022DA50((Battle22DA50Object2*)unkf4);
        func_0022DA00((Battle22DA00Object*)unk17c);
        func_00226610((Battle226610Object*)unk1ec);
    }
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
s32 func_0022DAB0(Battle22DAB0Object2* self, s32 value, s32 value2)
{
    Battle22DAB0Object* target = (Battle22DAB0Object*)new (0) Battle22DAB0ObjectLayoutMade;

    if (target == 0)
    {
        return 0;
    }

    if (func_0022C360(target, self->unk18, 0, self->unk14, self->unk8c[value2] + 0x3F4, self->unk14c, 300.0f - 32.0f * value) == 0)
    {
        return 0;
    }

    lib_queue_display_object((FieldRuntime*)g_field_runtime, (LibTransformOwner*)((Battle22DAB0ObjectBase20*)target));
    return (s32)target;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022DBE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022E040);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022E810);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022E9E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022EB00);

/** Store the low halfword at receiver offset 0x6C. */
void func_0022ECA0(void* object, u32 value)
{
    HalfwordSetterOwnertext_0022D9B0* receiver = (HalfwordSetterOwnertext_0022D9B0*)object;
    receiver->unk6c = value;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022ECB0);

FieldPooledFloatQuaternionTrack::~FieldPooledFloatQuaternionTrack()
{
}

#pragma push
#pragma optimization_level 4
/** @brief Release the drawing storage and the widget base. */
LibGrowQuadWidget::~LibGrowQuadWidget()
{
}
#pragma pop

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", __ct__20LibMessageWindowTextFv);

void* func_0022F060(void* object)
{
    func_4C4960(object);
    *(void**)object = D_1746A0;
    *(u32*)((u8*)object + 0x40) = 0;
    *((u8*)object + 0x38) = 4;
    return object;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", __ct__15LibPageWaitIconFv);

struct Battle22F120Object2;
struct Battle22F120Object3;
struct Battle22F120Object4;

struct Battle22F120Object
{
    u8 unk00[0x10C];
    Battle22F120Object2* unk10c;
    Battle22F120Object4* unk110;
    u8 unk114[0x1C];
    Battle22F120Object3* unk130[1];
};

struct Battle22F120Object2
{
    u8 unk00[0x260];
    s32 unk260;
};

struct Battle22F120Object3
{
    u8 unk00[0x26C];
    s32 unk26c;
};

struct Battle22F120Object4
{
    u8 unk00[0x319];
    s8 unk319;
};

void func_0022F120(Battle22F120Object* value)
{
    Battle22F120Object* target4 = value;
    Battle22F120Object2* target = target4->unk10c;

    if (target != 0)
    {
        target->unk260 = 6;
    }

    for (s32 i = 0; i < 2; i++)
    {
        Battle22F120Object3* target2 = target4->unk130[i];

        if (target2 != 0)
        {
            target2->unk26c = 3;
        }
    }

    s32 state = 0;

    do
    {
        Battle22F120Object4* target3 = target4->unk110;

        if (target3 != 0)
        {
            target3->unk319 = 8;
        }

        state++;
        target4 = (Battle22F120Object*)((u8*)target4 + 4);
    } while (state < 8);
}

struct Battle22F190Object
{
    u8 unk00[0x10C];
    s32 unk10c;
    s32 unk110;
    s32 unk114;
    s32 unk118;
    s32 unk11c;
    s32 unk120;
    s32 unk124;
    s32 unk128;
    s32 unk12c;
    s32 unk130;
    s32 unk134;
    s32 unk138;
    s32 unk13c;
    s32 unk140;
    s32 unk144;
    u8 unk148[0x4];
    s32 unk14c;
    u8 unk150[0x10];
    s32 unk160;
    u8 unk164[0x4];
    s32 unk168;
    s32 unk16c;
    s32 unk170;
    s32 unk174;
};

void func_0022F190(Battle22F190Object* value)
{
    value->unk10c = 0;
    value->unk130 = 0;
    value->unk134 = 0;
    value->unk110 = 0;
    value->unk114 = 0;
    value->unk118 = 0;
    value->unk11c = 0;
    value->unk120 = 0;
    value->unk124 = 0;
    value->unk128 = 0;
    value->unk12c = 0;
    value->unk138 = 0;
    value->unk13c = 0;
    value->unk140 = 0;
    value->unk144 = 0;
    value->unk160 = 0;
    value->unk168 = 0;
    value->unk14c = 0;
    value->unk174 = 0;
    value->unk170 = 0;
    value->unk16c = 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022F1F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022F300);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022F460);

struct Battle22F5E0Object;

struct Battle22F5E0Object2
{
    u8 unk00[0x3C];
    s8 unk3c;
    u8 unk3d[0x13];
    Battle22F5E0Object* unk50;
    s32 unk54;
};

struct Battle22F5E0Object
{
    u8 unk00[0x60];
    u8 unk60;
    u8 unk61[0x3];
};

void func_0022F5E0(Battle22F5E0Object2* self)
{
    s32 state2 = 0;
    Battle22F5E0Object* target = self->unk50;
    s32 state = 0;

    if (0 < self->unk54)
    {
        do
        {
            if (target->unk60 != 0 && !!((LibImageAnimation*)target)->step())
            {
                state2++;
            }

            state++;
            target++;
        } while (state < self->unk54);
    }

    if (state2 > 0)
    {
        self->unk3c = 1;
    }
}

struct Battle22F680Object
{
    s32 unk00;
    u8 unk04[0x3C];
    u8 unk40[16];
    s32 unk50;
};

extern u8 D_15E230[];

void operator delete[](void* object);

void func_004618F0(void* object0, s16 value1);

void func_004C48B0(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_0022F680(Battle22F680Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15E230;
        s32 value50 = self->unk50;

        if (value50 != 0)
        {
            if (value50 != 0)
            {
                operator delete[]((void*)(value50 - 0x10));
            }

            self->unk50 = 0;
        }

        func_004618F0(self->unk40, -1);
        func_004C48B0(self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022F720);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022F9C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022FC60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0022FDD0);

struct Battle230080Object
{
    u8 unk00[0x18];
    float unk18;
    float unk1c;
    u8 unk20[0x19];
    s8 unk39;
    u8 unk3a[0x5];
    s8 unk3f;
    u8 unk40[16];
    float unk50;
    float unk54;
    float unk58;
    float unk5c;
    float unk60;
    float unk64;
    float unk68;
    float unk6c;
    s32 unk70;
    s32 unk74;
    float unk78;
    float unk7c;
    u8 unk80[0x4];
    s32 unk84;
};

struct Battle230080Object2
{
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0a;
    s16 unk0c;
    s16 unk0e;
};

struct Battle230080Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
};

s32 func_00230080(Battle230080Object* self, Battle230080Object2* object, Battle230080Object3* object2, s32 value, float amount, float amount2)
{
    self->unk18 = amount;
    self->unk1c = amount2;

    if (lib_allocate_drawing_storage((LibStorageBlock0C*)self->unk40, 0xE) == 0)
    {
        return 0;
    }

    self->unk50 = object->unk00;
    self->unk54 = object->unk02;
    self->unk58 = object->unk04;
    self->unk5c = object->unk06;
    self->unk60 = object->unk08;
    self->unk64 = object->unk0a;
    self->unk68 = object->unk0c;
    self->unk6c = object->unk0e;
    self->unk70 = object2->unk00;
    self->unk74 = object2->unk04;
    *(s32*)&self->unk78 = object2->unk08;
    *(s32*)&self->unk7c = object2->unk0c;
    self->unk7c = 1.0f;
    self->unk78 = 1.0f;
    self->unk84 = 0;

    if (value != 0)
    {
        self->unk3f = 0;
    }

    self->unk39 = 1;
    return 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_002301D0);

struct Battle230410Object2
{
    float unk00;
    u8 unk04[0x114];
};

struct Battle230410Object
{
    u8 unk00[0x402];
    s8 unk402;
    u8 unk403[0x585];
    Battle230410Object2 unk988[1];
};

float func_00230410(Battle230410Object* self)
{
    return self->unk988[self->unk402].unk00;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00230440);

struct Battle230540Object
{
    u8 unk00[0x2BD];
    s8 unk2bd;
    u8 unk2be[0xCF];
    s8 unk38d;
    u8 unk38e[0xD3];
    s8 unk461;
    u8 unk462[0x113];
    s8 unk575;
    u8 unk576[0x113];
    s8 unk689;
    u8 unk68a[0x113];
    s8 unk79d;
    u8 unk79e[0x113];
    s8 unk8b1;
    u8 unk8b2[0x117];
    s8 unk9c9;
    u8 unk9ca[0x117];
    s8 unkae1;
    u8 unkae2[0x117];
    s8 unkbf9;
    u8 unkbfa[0x117];
    s8 unkd11;
};

void func_00230540(Battle230540Object* self, s8 value)
{
    self->unkd11 = value;
    self->unk8b1 = value;
    self->unk9c9 = value;
    self->unkae1 = value;
    self->unkbf9 = value;
    self->unk38d = value;
    self->unk461 = value;
    self->unk575 = value;
    self->unk689 = value;
    self->unk79d = value;
    self->unk2bd = value;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00230570);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00230880);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00230EA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00232D70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_002331C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00233450);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00233670);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00233810);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00233A30);

void func_00233AB0(void* object)
{
    u8* bytes = (u8*)object;

    if (bytes[0x14] == 0)
    {
        bytes[0x16] = 1;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00233AD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00233D70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00233E10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00234150);

struct Battle234420Object
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15[0xA7];
    s32 unkbc;
};

void func_00234420(Battle234420Object* self, s32 value)
{
    if (self->unk14 == 0)
    {
        self->unkbc++;
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00234440);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00234610);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00235830);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00235B70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00235F20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_002362B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_002364F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_002368A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00238E60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_00238ED0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0023B370);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0023B770);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0023BF60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0023C1B0);

struct Battle23C530Object2;
struct Battle23C530Object3;

struct Battle23C530Object
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15[0xB];
    Battle23C530Object2* unk20;
    u8 unk24[0x4];
    s32 unk28;
};

struct Battle23C530Object2
{
    u8 unk00[0x8];
    Battle23C530Object3* unk08;
};

struct Battle23C530Object3
{
    u8 unk00[1];
};

bool func_0023C530(Battle23C530Object* self, s32 value)
{
    if (self->unk14 != 0)
    {
        return 1;
    }

    if (self->unk28 >= 0x20)
    {
        return 1;
    }

    u32 state = value - 0x3BD9;
    return ((self->unk20->unk08->unk00[state >> 3] >> (state & 7)) & 1) != 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0023C590);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0022D9B0", func_0023CE70);
