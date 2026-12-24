#include "include_asm.h"
#include "overlays/3454-00/text_003A1210.h"
#include "overlays/boot/boot.h"
#include "overlays/lib/model.h"
#include "overlays/lib/vector.h"
#include "ee.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/transitions.h"
#include "main/main.h"
#include "overlays/3454-00/battle_data.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/object.h"
#include "main/resident_data.h"
#include "main/sound.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/3454-00/battle_objects.h"

extern u32 func_003AA650(void* item);

extern void func_003AA760(void* item);

extern void func_0039B180(u8* object);

extern u8 D_15EDA0[];
extern u8 D_16EB10[];

struct FieldArgumentStore12
{
    u32 unk00;
    u32 unk04;
    u8 unk08;
    u8 pad09[3];
    void* unk0c;
};

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A1210);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A1420);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A16D0);

void* func_003A1960(void* object)
{
    return object;
}

void* func_003A1970(void* object)
{
    return object;
}

class Battle3A1980Object;

struct Battle3A1980Object2
{
    s32 unk00;
    u8 unk04[0x63C];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
    u8 unk83c[228];
    Battle3A1980Object* unk920;
    u8 unk924[0x118];
    s32 unka3c;
    s32 unka40;
    void* unka44;
    void* unka48;
    s32 unka4c;
};

class Battle3A1980Object
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_16E8C0[];
extern u8 D_16E974[];
extern u8 D_16E9B8[];

void operator delete[](void* object);

extern u8 D_16E480[];
extern u8 D_16E534[];
extern u8 D_16E578[];

void func_00456010(void* object0, s32 value1);

void func_004A8450(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A1980(Battle3A1980Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16E8C0;
        self->unk640 = (s32)D_16E974;
        self->unk838 = (s32)D_16E9B8;
        s32 valuea3c = self->unka3c;

        if (valuea3c != 0)
        {
            operator delete[]((void*)(valuea3c - 0x10));
        }

        self->unka3c = 0;
        s32 valuea40 = self->unka40;

        if (valuea40 != 0)
        {
            operator delete[]((void*)(valuea40 - 0x10));
        }

        self->unka40 = 0;
        operator delete[](self->unka44);
        self->unka44 = 0;
        operator delete[](self->unka48);
        self->unka48 = 0;
        s32 valuea4c = self->unka4c;

        if (valuea4c != 0)
        {
            operator delete[]((void*)(valuea4c - 0x10));
        }

        self->unka4c = 0;
        FlushCache(0);

        if (self != 0)
        {
            self->unk00 = (s32)D_16E480;
            self->unk640 = (s32)D_16E534;
            self->unk838 = (s32)D_16E578;
            Battle3A1980Object* target = self->unk920;

            if (target != 0)
            {
                if (target != 0)
                {
                    target->func_slot08(1);
                }

                self->unk920 = 0;
                FlushCache(0);
            }

            func_00456010(self->unk83c, -1);
            func_004A8450(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3A1AD0Object
{
    s32 unk00;
    u8 unk04[0x63C];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
    u8 unk83c[0xE8];
    s32 unk924;
    u8 unk928[0x28];
    FieldVec4A unk950;
    FieldVec4A unk960;
    u8 unk970[0x98];
    s32 unka08;
    u8 unka0c[0x30];
    s32 unka3c;
    s32 unka40;
    s32 unka44;
    s32 unka48;
    s32 unka4c;
    u8 unka50[0x4];
    s8 unka54;
    s8 unka55;
    s8 unka56;
    s8 unka57;
    s8 unka58;
    s8 unka59;
};

void func_0039B340(void* object0);

extern u8 D_16E8C0[];

extern u8 D_16E974[];
extern u8 D_16E9B8[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A1AD0(Battle3A1AD0Object* self)
{
    func_0039B340(self);
    self->unk00 = (s32)D_16E8C0;
    self->unk640 = (s32)D_16E974;
    self->unk838 = (s32)D_16E9B8;
    self->unk924 = 0;
    self->unka3c = 0;
    self->unka40 = 0;
    self->unka44 = 0;
    self->unka48 = 0;
    self->unka4c = 0;
    clear_vector((LibVector4*)&self->unk950);
    clear_vector((LibVector4*)&self->unk960);
    self->unka08 = 0;
    self->unka54 = 0x10;
    self->unka55 = 0;
    self->unka56 = 0;
    self->unka57 = 0;
    self->unka58 = 0;
    self->unka59 = 0;
    return self;
}

class Battle3A1B60Object;
struct Battle3A1B60Object3;
class Battle3A1B60Object4;

struct Battle3A1B60Object2
{
    u8 unk00[0x2C];
    Battle3A1B60Object* unk2c;
    s32 unk30;
    u8 unk34[0x10];
    Battle3A1B60Object3* unk44;
    u8 unk48[0x1D];
    s8 unk65;
    u8 unk66;
};

class Battle3A1B60Object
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

struct Battle3A1B60Object3
{
    Battle3A1B60Object4* unk00;
};

class Battle3A1B60Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

};

float func_002628E0(void* object0, void* object1, s32 value2);

void func_003A1B60(Battle3A1B60Object2* self)
{
    FieldVec4A vector;
    self->unk65 = 3;
    void* value30 = (void*)self->unk30;

    if (value30 != 0)
    {
        func_002628E0(D_1B6468->unk18->unkb8, value30, 3);
        self->unk30 = 0;
    }

    if (self->unk66 != 0 && self->unk44 != 0)
    {
        Battle3A1B60Object* target = self->unk2c;

        if (target->unk61 == 0)
        {
            target->func_slot60();
        }

        vector.x = target->unk9c;
        vector.y = target->unkac;
        vector.z = target->unkbc;
        vector.w = 1.0f;
        self->unk44->unk00->func_slot20((s32)&vector);
    }
}

struct Battle3A1C20Object2
{
    u8 unk00[0x28];
    s32 unk28;
    u8 unk2c[0x8];
    s32 unk34;
    u8 unk38[0x28];
    s32 unk60;
    u8 unk64[0x1];
    s8 unk65;
    u8 unk66;
};

struct Battle3A1C20Object
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    s32 unk1c;
    float unk20;
    float unk24;
    s32 unk28;
    s8 unk2c;
    s8 unk2d;
    s8 unk2e;
    u8 unk2f[0x1];
    s32 unk30;
    s32 unk34;
    u8 unk38[0x4];
    float unk3c;
    float unk40;
    s32 unk44;
    u8 unk48[0x8];
    s32 unk50;
    u8 unk54[0xC];
};

extern u8 D_16BB00[];
extern u8 D_16D650[];

u8 func_0028FDF0(void* object0, void* object1);

s32 func_003BE670(s32 value0, s32 value1);

struct Battle3A1C20ObjectInit : Battle3A1C20Object
{
    Battle3A1C20ObjectInit()
    {
    }

    ~Battle3A1C20ObjectInit();
};

struct Battle3A1C20ObjectMade : Battle3A1C20ObjectInit
{
    Battle3A1C20ObjectMade()
    {
        unk44 = (s32)D_16BB00;
        unk2c = 0;
        unk2d = 0;
        unk2e = 0;
        unk34 = 0;
        unk3c = 1.0f;
        unk40 = 1.0f;
        unk30 = 0;
        unk44 = (s32)D_16D650;
    }
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void func_003A1C20(Battle3A1C20Object2* self)
{
    Battle3A1C20Object* target2;
    self->unk65 = 2;

    if (self->unk66 != 0 && self->unk34 != 0)
    {
        BattleData_18_c0* target = D_1B6468->unk18->unkc0;

        if (target != 0)
        {
            target2 = new (0) Battle3A1C20ObjectMade;

            if (target2 != 0)
            {
                target2->unk50 = self->unk34;
                void* value28 = (void*)self->unk28;

                if (func_0028FDF0(value28, value28) == 0)
                {
                    target2->unk00 = 32.0f;
                    target2->unk04 = 32.0f;
                    target2->unk08 = 128.0f;
                    target2->unk0c = 128.0f;
                    target2->unk10 = 32.0f;
                    target2->unk14 = 32.0f;
                    target2->unk18 = 128.0f;
                    target2->unk1c = 0;
                }
                else
                {
                    target2->unk00 = 128.0f;
                    target2->unk04 = 32.0f;
                    target2->unk08 = 32.0f;
                    target2->unk0c = 128.0f;
                    target2->unk10 = 128.0f;
                    target2->unk14 = 32.0f;
                    target2->unk18 = 32.0f;
                    target2->unk1c = 0;
                }

                target2->unk20 = 15.0f;
                target2->unk24 = 3.0f;
                target2->unk28 = 0x12;
                self->unk60 = func_003BE670(target->unk00, (s32)target2);
            }
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A1D70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A2630);

class Battle3A3200Object;
class Battle3A3200Object6;
struct Battle3A3200Object8;

struct Battle3A3200Object7
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3A3200Object8* unk1c;
    s32 unk20;
    u8 unk24[0x10];
    s32 unk34;
    s32 unk38;
    s32 unk3c[2];
    Battle3A3200Object* unk44;
    Battle3A3200Object6* unk48;
    u8 unk4c[0x14];
    s32 unk60;
};

struct Battle3A3200ObjectBase
{
    u8 unk00[0xC];
};

class Battle3A3200Object : public Battle3A3200ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle3A3200Object2Base
{
    u8 unk00[0x18];
};

class Battle3A3200Object2 : public Battle3A3200Object2Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle3A3200Object3
{
    s32 unk00;
    s8 unk04;
};

struct Battle3A3200Object4Base
{
    u8 unk00[0x18];
};

class Battle3A3200Object4 : public Battle3A3200Object4Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

struct Battle3A3200Object5Base
{
    u8 unk00[0x18];
};

class Battle3A3200Object5 : public Battle3A3200Object5Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle3A3200Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle3A3200Object8
{
    s32 unk00[1];
};

extern u8 D_16E9D0[];
extern u8 D_15ED70[];

void operator delete[](void* object);

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A3200(Battle3A3200Object7* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16E9D0;
        Battle3A3200Object* target = self->unk44;

        if (target != 0)
        {
            if (target != 0)
            {
                target->func_slot08(1);
            }

            self->unk44 = 0;
        }

        s32 value34 = self->unk34;

        if (value34 != 0)
        {
            ((Battle3A3200Object2*)(value34 + 0x820))->func_slot0C();
            self->unk34 = 0;
            s32 value60 = self->unk60;

            if (value60 >= 0)
            {
                BattleData_18_c0* target3 = D_1B6468->unk18->unkc0;

                if (target3 != 0)
                {
                    Battle3A3200Object3* target4 = (Battle3A3200Object3*)(((BattleData_18_c0_4*)*(s32*)&target3->unk04)->unk14 + (value60 << 7) + 120);
                    target4->unk04 = 1;
                    target4->unk00 = 0;
                }

                self->unk60 = -1;
            }
        }

        s32 value38 = self->unk38;

        if (value38 != 0)
        {
            ((Battle3A3200Object4*)(value38 + 0x820))->func_slot0C();
            self->unk38 = 0;
        }

        for (s32 i = 0; i < 2; i++)
        {
            s32 value3c = self->unk3c[i];

            if (value3c != 0)
            {
                ((Battle3A3200Object5*)(value3c + 0x820))->func_slot0C();
                self->unk3c[i] = 0;
            }
        }

        Battle3A3200Object6* target2 = self->unk48;

        if (target2 != 0)
        {
            target2->func_slot10();
            self->unk48 = 0;
        }

        FlushCache(0);

        if (self != 0)
        {
            self->unk00 = (s32)D_15ED70;

            if (self->unk1c != 0)
            {
                for (s32 j = 0; j < self->unk20; j++)
                {
                    s32 state = self->unk1c->unk00[j];

                    if (state >= 0 && resident_sound_is_active((ResidentSound*)g_sound, state) != 0)
                    {
                        resident_sound_stop((ResidentSound*)g_sound, state, 0);
                        self->unk1c->unk00[j] = -1;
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A3460);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A3620);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A36F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A3890);

struct Battle3A4100ObjectBits59d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle3A4100Object
{
    u8 unk00[0x590];
    s32 unk590;
    u8 unk594[0x9];
    union
    {
        u8 unk59d;
        Battle3A4100ObjectBits59d unk59d_bits;
    };
    u8 unk59e[0x29E];
    u8 unk83c[232];
    void* unk924;
    u8 unk928[0x28];
    s32 unk950;
    u8 unk954[0x10];
    s32 unk964;
};

void* operator new[](u32 size, s32 value);

extern u8 D_1F5DD0[];

s32 func_00142F10(s32 value0, void* object1, void* object2, s32 value3, s32 value4);

u8 func_00455EB0(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

void func_003A3890(void* object0);

s32 func_003A4100(Battle3A4100Object* self)
{
    self->unk59d_bits.bit1 = 1;
    self->unk59d_bits.bit0 = 1;

    if (self->unk590 == 0)
    {
        self->unk590 = 4;
    }

    if (!(((LibModelBase*)self)->set_resource((LibResourceBuffer*)self->unk83c) & 0xFF))
    {
        return 0;
    }

    s32 value964 = self->unk964;
    void* state3 = self->unk83c;
    s32 state2 = value964 + 1;
    s32 state = state2 * state2;
    self->unk950 = func_00142F10((s32)operator new[](state * 0x10 + 0x10, 0), D_1F5DD0, 0, 0x10, state);

    if (self->unk950 == 0)
    {
        return 0;
    }

    if (!(func_00455EB0(state3, 2, (!self->unk924 ? 250 : 300) * (value964 * value964), 2, 8) & 0xFF))
    {
        return 0;
    }

    if (lib_draw_buffer_add_texture((LibDrawBuffer*)state3, (LibImageResource*)self->unk924) < 0)
    {
        return 0;
    }

    func_003A3890(self);
    return 1;
}

class Battle3A4270Object;

struct Battle3A4270Object2
{
    s32 unk00;
    u8 unk04[0x63C];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
    u8 unk83c[228];
    Battle3A4270Object* unk920;
    u8 unk924[0x2C];
    s32 unk950;
};

class Battle3A4270Object
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_16EA00[];
extern u8 D_16EAB4[];
extern u8 D_16EAF8[];

void operator delete[](void* object);

extern u8 D_16E480[];
extern u8 D_16E534[];
extern u8 D_16E578[];

void func_00456010(void* object0, s32 value1);

void func_004A8450(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A4270(Battle3A4270Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16EA00;
        self->unk640 = (s32)D_16EAB4;
        self->unk838 = (s32)D_16EAF8;
        s32 value950 = self->unk950;

        if (value950 != 0)
        {
            operator delete[]((void*)(value950 - 0x10));
        }

        self->unk950 = 0;
        FlushCache(0);

        if (self != 0)
        {
            self->unk00 = (s32)D_16E480;
            self->unk640 = (s32)D_16E534;
            self->unk838 = (s32)D_16E578;
            Battle3A4270Object* target = self->unk920;

            if (target != 0)
            {
                if (target != 0)
                {
                    target->func_slot08(1);
                }

                self->unk920 = 0;
                FlushCache(0);
            }

            func_00456010(self->unk83c, -1);
            func_004A8450(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3A4380Object
{
    s32 unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x5D2];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
    u8 unk83c[0xE4];
    s32 unk920;
    s32 unk924;
    u8 unk928[0x28];
    s32 unk950;
    s32 unk954;
    float unk958;
    s32 unk95c;
    s32 unk960;
    s32 unk964;
    u8 unk968[0x8];
    float unk970;
    s32 unk974;
    float unk978;
    float unk97c;
};

void func_0039B340(void* object0);

extern u8 D_16EA00[];

extern u8 D_16EAB4[];
extern u8 D_16EAF8[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A4380(Battle3A4380Object* self)
{
    func_0039B340(self);
    self->unk00 = (s32)D_16EA00;
    self->unk640 = (s32)D_16EAB4;
    self->unk838 = (s32)D_16EAF8;
    self->unk6c = 0x5005;
    self->unk958 = 1.0f;
    self->unk95c = 0;
    self->unk960 = 0;
    self->unk974 = 1;
    self->unk978 = 5.0f;
    self->unk970 = 1.0f;
    self->unk97c = 1.0f;
    self->unk964 = 6;
    self->unk950 = 0;
    self->unk924 = 0;
    self->unk954 = 0;
    self->unk920 = 0;
    return self;
}

struct Battle3A4420Object
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    float unk3c;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4c;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5c;
    s32 unk60;
    s32 unk64;
    float unk68;
    s32 unk6c;
    s32 unk70;
    float unk74;
    s32 unk78;
    s32 unk7c;
    s32 unk80;
    s32 unk84;
};

void func_003A4420(s32 value, Battle3A4420Object* object)
{
    clear_vector((LibVector4*)&object->unk00);
    object->unk38 = 0;
    object->unk3c = 1.0f;
    object->unk40 = 0;
    object->unk44 = 2;
    object->unk48 = 0;
    object->unk30 = 0;
    object->unk34 = 0;
    object->unk4c = 0;
    object->unk50 = 0;
    clear_vector((LibVector4*)&object->unk10);
    object->unk54 = 0;
    object->unk58 = 0;
    object->unk5c = 0;
    object->unk60 = 0;
    object->unk64 = 0;
    object->unk20 = 128.0f;
    object->unk24 = 128.0f;
    object->unk28 = 128.0f;
    object->unk2c = 128.0f;
    object->unk74 = -1.0f;
    object->unk6c = 0;
    object->unk70 = 0;
    object->unk68 = 1.0f;
    object->unk78 = 0;
    object->unk7c = 0x3DB2B8C2;
    object->unk80 = 100;
    object->unk84 = 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A44C0);

struct Battle3A48C0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16D490[];
extern u8 D_16D554[];
extern u8 D_16D570[];
extern u8 D_16D634[];

void func_003D2B70(void* object0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A48C0(Battle3A48C0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16D490;
        self->unk40 = (s32)D_16D554;

        if (self != 0)
        {
            self->unk00 = (s32)D_16D570;
            self->unk40 = (s32)D_16D634;
            func_003D2B70(self, 0);
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

struct Battle3A4950Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16D570[];
extern u8 D_16D634[];

void func_003D2B70(void* object0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A4950(Battle3A4950Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16D570;
        self->unk40 = (s32)D_16D634;
        func_003D2B70(self, 0);

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

struct Battle3A49C0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16EB30[];
extern u8 D_16EBF4[];
extern u8 D_16D490[];
extern u8 D_16D554[];
extern u8 D_16D570[];
extern u8 D_16D634[];

void func_003D2B70(void* object0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A49C0(Battle3A49C0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16EB30;
        self->unk40 = (s32)D_16EBF4;

        if (self != 0)
        {
            self->unk00 = (s32)D_16D490;
            self->unk40 = (s32)D_16D554;

            if (self != 0)
            {
                self->unk00 = (s32)D_16D570;
                self->unk40 = (s32)D_16D634;
                func_003D2B70(self, 0);
            }
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

s32 func_003A4A70(u8* object)
{
    return *(u32*)(object + 0x14) != 0;
}

struct Battle3A4A80Object
{
    s32 unk00;
    u8 unk04[0x59C];
    s32 unk5a0;
    u8 unk5a4[0x4];
    s32 unk5a8;
    s32 unk5ac;
    u8 unk5b0[0x558];
    s32 unkb08;
};

extern u8 D_16EC10[];
extern u8 D_16ECB0[];
extern u8 D_16ECC0[];
extern u8 D_16ECD8[];
extern u8 D_16ECF8[];
extern u8 D_16DD20[];
extern u8 D_16DDC0[];
extern u8 D_16DDD0[];
extern u8 D_16DDE8[];
extern u8 D_16DE08[];

void func_0046B4A0(void* object0, s16 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A4A80(Battle3A4A80Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16EC10;
        self->unk5a0 = (s32)D_16ECB0;
        self->unk5a8 = (s32)D_16ECC0;
        self->unk5ac = (s32)D_16ECD8;
        self->unkb08 = (s32)D_16ECF8;

        if (self != 0)
        {
            self->unk00 = (s32)D_16DD20;
            self->unk5a0 = (s32)D_16DDC0;
            self->unk5a8 = (s32)D_16DDD0;
            self->unk5ac = (s32)D_16DDE8;
            self->unkb08 = (s32)D_16DE08;
            func_0046B4A0(self, 0);
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

class Battle3A4B50Object2;

struct Battle3A4B50Object3
{
    s32 unk00;
    Battle3A4B50Object2* unk04;
    u8 unk08[0x4];
    s32 unk0c;
};

struct Battle3A4B50ObjectBase
{
    u8 unk00[0x18];
};

class Battle3A4B50Object : public Battle3A4B50ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle3A4B50Object2
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_16EB10[];
extern u8 D_15EDA0[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A4B50(Battle3A4B50Object3* self, s16 value)
{
    if (self != 0)
    {
        self->unk0c = (s32)D_16EB10;
        void* state = (void*)self->unk00;

        if (state != 0)
        {
            lib_image_model_release((LibImageModel*)state);
            ((Battle3A4B50Object*)(self->unk00 + 0xAF0))->func_slot0C();
        }

        Battle3A4B50Object2* target = self->unk04;

        if (target != 0)
        {
            target->func_slot08(1);
        }

        self->unk04 = 0;
        FlushCache(0);

        if (self != 0)
        {
            self->unk0c = (s32)D_15EDA0;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

void* func_003A4C10(FieldArgumentStore12* self)
{
    self->unk0c = D_15EDA0;
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = D_16EB10;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A4C40);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A4D40);

u32 func_003A4FE0(u8* object)
{
    return *(u32*)(object + 0x1C);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A4FF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A5550);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A5680);

extern u8 D_16DD08[];

extern u8 D_16DCF8[];

extern u8 D_16DCE8[];

extern void* __vt__7LibLink;

void* func_003A5B10(void* receiver)
{
    *(void**)receiver = &__vt__7LibLink;
    *(void**)receiver = D_16DCE8;
    *(void**)receiver = D_16DCF8;
    *(void**)receiver = D_16DD08;
    return receiver;
}

struct Battle3A5B50Object
{
    s32 unk00;
    u8 unk04[0x2C];
    s32 unk30;
    s32 unk34;
    s8 unk38;
};

extern u8 D_15BE40[];
extern u8 D_16DCE8[];
extern u8 D_16DCF8[];
extern u8 D_16DCD8[];
extern u8 D_16D478[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A5B50(Battle3A5B50Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_16DCE8;
    self->unk00 = (s32)D_16DCF8;
    self->unk00 = (s32)D_16DCD8;
    self->unk30 = 0;
    self->unk34 = 0;
    self->unk38 = 0;
    self->unk00 = (s32)D_16D478;
    return self;
}

struct Battle3A5BA0Object
{
    s32 unk00;
};

extern u8 D_16D478[];
extern u8 D_16DCD8[];
extern u8 D_16DCF8[];
extern u8 D_16DCE8[];
extern u8 D_15BE40[];

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A5BA0(Battle3A5BA0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16D478;

        if (self != 0)
        {
            self->unk00 = (s32)D_16DCD8;

            if (self != 0)
            {
                self->unk00 = (s32)D_16DCF8;

                if (self != 0)
                {
                    self->unk00 = (s32)D_16DCE8;

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_15BE40;
                    }
                }
            }
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A5C30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A5F20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A5F90);

struct Battle3A61C0Object
{
    u8 unk00[0xC];
    s32 unk0c;
};

extern u8 D_16ED10[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A61C0(Battle3A61C0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk0c = (s32)D_16ED10;

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A6210);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A6600);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A6800);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A70E0);

struct Battle3A7450Object;

struct Battle3A7450Object2
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x138];
    void* unk224;
    u8 unk228[0x318];
    s32 unk540;
    u8 unk544[0xAC];
    Battle3A7450Object* unk5f0;
};

struct Battle3A7450Object
{
    u8 unk00[0x1DD];
    s8 unk1dd;
};

extern u8 D_16ED20[];
extern u8 D_16ED40[];

void operator delete[](void* object);

extern u8 D_16D440[];

void func_004792A0(void* object0, s16 value1);

extern u8 D_16F5E0[];
extern u8 D_16F600[];

s32 func_003B5F70(void* object0, s32 value1);

void func_002710B0(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A7450(Battle3A7450Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16ED20;
        self->unke8 = (s32)D_16ED40;
        operator delete[](self->unk224);
        self->unk224 = 0;
        Battle3A7450Object* target = self->unk5f0;

        if (target != 0)
        {
            target->unk1dd = 1;
            self->unk5f0 = 0;
        }

        FlushCache(0);
        void* state = &self->unk540;

        if (state != 0)
        {
            self->unk540 = (s32)D_16D440;
            func_004792A0(state, 0);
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A7540);

struct Battle3A7680Object
{
    s32 unk00;
};

extern u8 D_16D440[];

void func_004792A0(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A7680(Battle3A7680Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16D440;
        func_004792A0(self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A76E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A7E70);

struct Battle3A82D0Object;

struct Battle3A82D0Object2
{
    u8 unk00[0xC];
    Battle3A82D0Object* unk0c;
    u8 unk10[0x68];
    s32 unk78;
};

struct Battle3A82D0Object
{
    u8 unk00[0x4];
    Battle3A82D0Object* unk04;
};

extern u8 D_16EDA8[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A82D0(Battle3A82D0Object2* self, s16 value)
{
    Battle3A82D0Object* target;

    if (self != 0)
    {
        self->unk78 = (s32)D_16EDA8;
        Battle3A82D0Object* target2 = self->unk0c;

        if (target2 != 0)
        {
            do
            {
                target = target2->unk04;
                operator delete(target2);
                target2 = target;
            } while (target != 0);
        }

        FlushCache(0);
        self->unk0c = 0;

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A8370);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A8610);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A89C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A8F80);

class Battle3A9390Object3;
struct Battle3A9390Object4;

struct Battle3A9390Object2
{
    u8 unk00[0x28];
    u8 unk28[44];
    Battle3A9390Object3* unk54;
    u8 unk58[0x3C];
    float unk94;
    float unk98;
    u8 unk9c;
};

struct Battle3A9390Object
{
    float unk00;
};

struct Battle3A9390Object3Base
{
    Battle3A9390Object4* unk00;
    Battle3A9390Object3* unk04;
    u8 unk08[0x70];
};

class Battle3A9390Object3 : public Battle3A9390Object3Base
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle3A9390Object4
{
    u8 unk00[0x4];
    Battle3A9390Object3* unk04;
};

s32 func_003A7E70(void* object0);

void func_003A89C0(void* object0);

void func_003A9390(Battle3A9390Object2* self)
{
    bool state2;
    Battle3A9390Object* target;
    s32 state;
    float scale2;
    Battle3A9390Object3* target3;
    Battle3A9390Object3* target2;
    Battle3A9390Object4* target4;
    float scale;

    if (D_1B6468->unk68->unk01 <= 8)
    {
        state2 = 0;
        target = (Battle3A9390Object*)self->unk28;
        state = 0;

        do
        {
            scale2 = target->unk00;

            if (!(scale2 <= 0.0f))
            {
                target->unk00 = scale2 - g_frame_ticks;
            }

            state++;
            target++;
        } while (state < 0xB);

        target3 = self->unk54;

        if (target3 != 0)
        {
            do
            {
                target2 = target3->unk04;

                if (func_003A7E70(target3) != 0)
                {
                    target4 = target3->unk00;

                    if (target4 != 0)
                    {
                        target4->unk04 = target2;
                    }
                    else
                    {
                        self->unk54 = target2;
                    }

                    if (target2 != 0)
                    {
                        target2->unk00 = target4;
                    }

                    if (target3 != 0)
                    {
                        target3->func_slot08(1);
                    }

                    state2 = 1;
                }

                target3 = target2;
            } while (target2 != 0);
        }

        if (state2)
        {
            FlushCache(0);
        }

        if (self->unk9c != 0)
        {
            scale = self->unk98 + g_frame_ticks;
            self->unk98 = scale;

            if (!(scale < self->unk94))
            {
                func_003A89C0(self);
                self->unk9c = 0;
            }
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A94F0);

class Battle3A96A0Object;
struct Battle3A96A0Object3;

struct Battle3A96A0Object2
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3A96A0Object3* unk1c;
    s32 unk20;
    u8 unk24[0x30];
    Battle3A96A0Object* unk54;
    u8 unk58[0x4];
    s32 unk5c;
    s32 unk60;
};

struct Battle3A96A0ObjectBase
{
    u8 unk00[0x4];
    Battle3A96A0Object* unk04;
    u8 unk08[0x70];
};

class Battle3A96A0Object : public Battle3A96A0ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle3A96A0Object3
{
    s32 unk00[1];
};

extern u8 D_16EDC0[];

float func_002440D0(void* object0, s32 value1, s32 value2);

extern u8 D_15ED70[];

void operator delete[](void* object);

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003A96A0(Battle3A96A0Object2* self, s16 value)
{
    Battle3A96A0Object* target;

    if (self != 0)
    {
        self->unk00 = (s32)D_16EDC0;
        Battle3A96A0Object* target2 = self->unk54;

        if (target2 != 0)
        {
            do
            {
                target = target2->unk04;

                if (target2 != 0)
                {
                    target2->func_slot08(1);
                }

                target2 = target;
            } while (target != 0);
        }

        FlushCache(0);
        self->unk54 = 0;

        if (self->unk5c != 0)
        {
            func_002440D0(D_1B6468->unk18->unkb4, 0, self->unk60);
            self->unk5c = 0;
        }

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A9850);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A9940);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A9BD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003A9DD0);

class Battle3AA370Object;
class Battle3AA370Object2;
struct Battle3AA370Object4;

struct Battle3AA370Object3
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3AA370Object4* unk1c;
    s32 unk20;
    u8 unk24[0x30];
    Battle3AA370Object* unk54;
    Battle3AA370Object2* unk58;
};

struct Battle3AA370ObjectBase
{
    u8 unk00[0xC];
};

class Battle3AA370Object : public Battle3AA370ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

class Battle3AA370Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

struct Battle3AA370Object4
{
    s32 unk00[1];
};

extern u8 D_16EDF0[];
extern u8 D_15ED70[];

void operator delete[](void* object);

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003AA370(Battle3AA370Object3* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16EDF0;
        Battle3AA370Object* target = self->unk54;

        if (target != 0)
        {
            if (target != 0)
            {
                target->func_slot08(1);
            }

            self->unk54 = 0;
            FlushCache(0);
        }

        Battle3AA370Object2* target2 = self->unk58;

        if (target2 != 0)
        {
            target2->func_slot10();
            self->unk58 = 0;
        }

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003AA510);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003AA650);

struct Battle3AA760Object
{
    u8 unk00[0x34];
    s32 unk34;
    s32 unk38;
    u8 unk3c[0x1];
    s8 unk3d;
};

void func_003AA760(Battle3AA760Object* self, s32 value, u8 value2)
{
    s32 state = value2;

    if (state & 1)
    {
        s32 state2 = self->unk34;

        if (state & 0x10)
        {
            state2 = (state2 & ~0xFF) | (value & 0xFF);
        }

        if (state & 0x20)
        {
            state2 = (state2 & 0xFFFF00FF) | (value & 0xFF00);
        }

        if (state & 0x40)
        {
            state2 = (state2 & 0xFF00FFFF) | (value & 0xFF0000);
        }

        if (state & 0x80)
        {
            state2 = (state2 & 0xFFFFFF) | (value & 0xFF000000);
        }

        self->unk34 = state2;
    }

    if (state & 2)
    {
        s32 state3 = self->unk38;

        if (state & 0x10)
        {
            state3 = (state3 & ~0xFF) | (value & 0xFF);
        }

        if (state & 0x20)
        {
            state3 = (state3 & 0xFFFF00FF) | (value & 0xFF00);
        }

        if (state & 0x40)
        {
            state3 = (state3 & 0xFF00FFFF) | (value & 0xFF0000);
        }

        if (state & 0x80)
        {
            state3 = (state3 & 0xFFFFFF) | (value & 0xFF000000);
        }

        self->unk38 = state3;
    }

    self->unk3d = 1;
}

u32 func_003AA8A0(u8* object)
{
    u32 flags = 0;

    if (object[0x3C] != 0)
    {
        flags |= 1;
    }

    if (object[0x3D] != 0)
    {
        flags |= 4;
    }

    return flags;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003AA8D0);

u32 func_003AA980(u8* object)
{
    void* item = *(void**)(object + 0x920);

    if (item != 0)
    {
        return (u8)func_003AA650(item);
    }

    return 0;
}

void func_003AA9B0(u8* object)
{
    void* item = *(void**)(object + 0x920);

    if (item != 0)
    {
        func_003AA760(item);
    }
}

void func_003AA9E0(u8* object, float value)
{
    u8* item = *(u8**)(object + 0x920);

    if (item != 0)
    {
        *(float*)(item + 0x30) = value / *(float*)(object + 0x950);
        item[0x3C] = 1;
    }
}

void func_003AAA10(u8* object)
{
    if ((*(u16*)(object + 0x6A) & 1) == 0)
    {
        func_0039B180(object);
    }
}

struct Battle3AAA40ObjectBits59d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

class Battle3AAA40Object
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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual u8 func_slot10C();

    u8 unk04[0x66];
    u16 unk6a;
    u8 unk6c[0x524];
    s32 unk590;
    u8 unk594[0x9];
    union
    {
        u8 unk59d;
        Battle3AAA40ObjectBits59d unk59d_bits;
    };
    u8 unk59e[0x29E];
    u8 unk83c[228];
    void* unk920;
    u8 unk924[0x8];
    float unk92c;
    u8 unk930[0x19];
    s8 unk949;
    u8 unk94a[0x6];
    float unk950;
    s32 unk954;
    s32 unk958;
};

float func_003AA760(void* object0, s32 value1, s32 value2);

s32 func_003AAA40(Battle3AAA40Object* self)
{
    u8 state;
    self->unk92c = 2.0f * self->unk950;
    self->unk59d_bits.bit1 = 1;
    self->unk59d_bits.bit0 = 1;

    if (self->unk590 == 0)
    {
        self->unk590 = 4;
    }

    if (!(((LibModelBase*)self)->set_resource((LibResourceBuffer*)self->unk83c) & 0xFF))
    {
        state = 0;
    }
    else if (!(self->func_slot10C() & 0xFF))
    {
        state = 0;
    }
    else
    {
        state = 1;
    }

    if (!(state & 0xFF))
    {
        return 0;
    }

    ((LibModelEntry*)self->unk920)->attach((class LibModel*)self, (LibUpdateList*)g_update_list);
    void* value920 = self->unk920;
    func_003AA760(value920, self->unk954, 0xF1);
    func_003AA760(value920, self->unk958, 0xF2);
    self->unk949 = 1;
    self->unk6a |= 0x380;
    return 1;
}

class Battle3AAB70Object;

struct Battle3AAB70Object2
{
    s32 unk00;
    u8 unk04[0x63C];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
    u8 unk83c[228];
    Battle3AAB70Object* unk920;
};

class Battle3AAB70Object
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_16EE50[];
extern u8 D_16EF04[];
extern u8 D_16EF48[];
extern u8 D_16F240[];
extern u8 D_16F2F4[];
extern u8 D_16F338[];
extern u8 D_16E480[];
extern u8 D_16E534[];
extern u8 D_16E578[];

void func_00456010(void* object0, s32 value1);

void func_004A8450(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003AAB70(Battle3AAB70Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16EE50;
        self->unk640 = (s32)D_16EF04;
        self->unk838 = (s32)D_16EF48;

        if (self != 0)
        {
            self->unk00 = (s32)D_16F240;
            self->unk640 = (s32)D_16F2F4;
            self->unk838 = (s32)D_16F338;

            if (self != 0)
            {
                self->unk00 = (s32)D_16E480;
                self->unk640 = (s32)D_16E534;
                self->unk838 = (s32)D_16E578;
                Battle3AAB70Object* target = self->unk920;

                if (target != 0)
                {
                    if (target != 0)
                    {
                        target->func_slot08(1);
                    }

                    self->unk920 = 0;
                    FlushCache(0);
                }

                func_00456010(self->unk83c, -1);
                func_004A8450(self, 0);
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3AAC80Object;

struct Battle3AAC80Object2
{
    s32 unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x5D2];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
    u8 unk83c[0xE4];
    Battle3AAC80Object* unk920;
    u8 unk924[0x23];
    s8 unk947;
    u8 unk948[0x8];
    s32 unk950;
    s32 unk954;
    s32 unk958;
    s32 unk95c;
};

struct Battle3AAC80Object
{
    s32 unk00;
    u8 unk04[0xB];
    u8 unk0f;
    u8 unk10[0x9];
    s8 unk19;
    u8 unk1a[0x22];
    s8 unk3c;
    s8 unk3d;
};

void func_0039B340(void* object0);

extern u8 D_16F240[];
extern u8 D_16F2F4[];
extern u8 D_16F338[];
extern u8 D_16EE50[];
extern u8 D_16EF04[];
extern u8 D_16EF48[];

void func_004ABA60(void* object0);

extern u8 D_16BC50[];
extern u8 D_16EE20[];

struct Battle3AAC80ObjectInit : Battle3AAC80Object
{
    Battle3AAC80ObjectInit()
    {
        func_004ABA60(this);
    }

    ~Battle3AAC80ObjectInit();
};

struct Battle3AAC80ObjectMade : Battle3AAC80ObjectInit
{
    Battle3AAC80ObjectMade()
    {
        unk00 = (s32)D_16BC50;
        unk00 = (s32)D_16EE20;
        unk19 = 1;
        unk0f = 0x84;
        unk3c = 0;
        unk3d = 0;
    }
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003AAC80(Battle3AAC80Object2* self)
{
    func_0039B340(self);
    self->unk00 = (s32)D_16F240;
    self->unk640 = (s32)D_16F2F4;
    self->unk838 = (s32)D_16F338;
    self->unk950 = 0;
    self->unk954 = 0;
    self->unk958 = 0;
    self->unk95c = 0x10;
    self->unk00 = (s32)D_16EE50;
    self->unk640 = (s32)D_16EF04;
    self->unk838 = (s32)D_16EF48;
    self->unk6c = 0x5004;
    Battle3AAC80Object* target = new (0) Battle3AAC80ObjectMade;

    self->unk920 = target;
    self->unk947 = 5;
    return self;
}

class Battle3AAD70Object;

class Battle3AAD70Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    u8 unk04[0x24];
    Battle3AAD70Object* unk28;
};

struct Battle3AAD70ObjectBase
{
    u8 unk00[0xC];
};

class Battle3AAD70Object : public Battle3AAD70ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual s32 func_slot18();

};

void func_003AAD70(Battle3AAD70Object2* self)
{
    Battle3AAD70Object* target = self->unk28;

    if (target != 0)
    {
        if (target->func_slot18() == 0)
        {
            goto block_3;
        }
    }
    else
    {
    block_3:
        self->func_slot20();
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003AADD0);

class Battle3AAE80Object;
struct Battle3AAE80Object3;

struct Battle3AAE80Object2
{
    s32 unk00;
    u8 unk04[0x18];
    Battle3AAE80Object3* unk1c;
    s32 unk20;
    u8 unk24[0x4];
    Battle3AAE80Object* unk28;
};

struct Battle3AAE80ObjectBase
{
    u8 unk00[0xC];
};

class Battle3AAE80Object : public Battle3AAE80ObjectBase
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle3AAE80Object3
{
    s32 unk00[1];
};

extern u8 D_16EF60[];
extern u8 D_15ED70[];

void operator delete[](void* object);

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003AAE80(Battle3AAE80Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16EF60;
        Battle3AAE80Object* target = self->unk28;

        if (target != 0)
        {
            target->func_slot08(1);
        }

        self->unk28 = 0;
        FlushCache(0);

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

class Battle3AB000Object;

struct Battle3AB000Object2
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
    u8 unk26[0x2];
    Battle3AB000Object* unk28;
    u8 unk2c[0x4];
    u8 unk30[1];
};

struct Battle3AB000ObjectBase
{
    s32 unk00;
    s32 unk04;
    s8 unk08;
    u8 unk09[0x3];
};

class Battle3AB000Object : public Battle3AB000ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10(s32 value0);
};

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_15BE60[];
extern u8 D_15ED70[];
extern u8 D_16EF60[];
extern u8 D_15EDA0[];
extern u8 D_16EF90[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003AB000(Battle3AB000Object2* self)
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
    self->unk00 = (s32)D_16EF60;
    Battle3AB000Object* target2 = (Battle3AB000Object*)operator new(0x10, 0);

    if (target2 != 0)
    {
        *(s32*)((u8*)target2 + 0xC) = (s32)D_15EDA0;
        target2->unk00 = 0;
        target2->unk04 = 0;
        target2->unk08 = 0;
        *(s32*)((u8*)target2 + 0xC) = (s32)D_16EF90;
    }

    self->unk28 = target2;
    Battle3AB000Object* target = self->unk28;

    if (target != 0)
    {
        target->func_slot10((s32)self->unk30);
    }

    return self;
}

struct Battle3AB0F0Object
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    FieldVec4A unk20;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    float unk3c;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    float unk4c;
    float unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5c;
    s32 unk60;
    float unk64;
    float unk68;
    s32 unk6c;
    s32 unk70;
    s32 unk74;
    s32 unk78;
    s32 unk7c;
};

void func_003AB0F0(s32 value, Battle3AB0F0Object* object)
{
    clear_vector((LibVector4*)&object->unk00);
    object->unk38 = 0;
    object->unk3c = 1.0f;
    object->unk40 = 0;
    object->unk44 = 2;
    object->unk48 = 0;
    object->unk30 = 0;
    object->unk34 = 0;
    object->unk4c = 100.0f;
    object->unk50 = 100.0f;
    object->unk54 = 0;
    object->unk58 = 0;
    object->unk5c = 0;
    object->unk60 = 0x12;
    object->unk64 = 1.0f;
    object->unk68 = 1.0f;
    object->unk6c = 0;
    clear_vector((LibVector4*)&object->unk10);
    clear_vector((LibVector4*)&object->unk20);
    object->unk70 = 0;
    object->unk74 = 0;
    object->unk78 = 100;
    object->unk7c = 1;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003AB170);

struct Battle3AB6A0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16CFE0[];
extern u8 D_16D0A4[];
extern u8 D_16D0C0[];
extern u8 D_16D184[];

void func_003D59A0(s32 value0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003AB6A0(Battle3AB6A0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16CFE0;
        self->unk40 = (s32)D_16D0A4;

        if (self != 0)
        {
            self->unk00 = (s32)D_16D0C0;
            self->unk40 = (s32)D_16D184;
            func_003D59A0((s32)self, 0);
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

struct Battle3AB730Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16D0C0[];
extern u8 D_16D184[];

void func_003D59A0(s32 value0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003AB730(Battle3AB730Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16D0C0;
        self->unk40 = (s32)D_16D184;
        func_003D59A0((s32)self, 0);

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

struct Battle3AB7A0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16D280[];
extern u8 D_16D344[];
extern u8 D_16D360[];
extern u8 D_16D424[];

void func_003D60E0(void* object0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003AB7A0(Battle3AB7A0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16D280;
        self->unk40 = (s32)D_16D344;

        if (self != 0)
        {
            self->unk00 = (s32)D_16D360;
            self->unk40 = (s32)D_16D424;
            func_003D60E0(self, 0);
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

struct Battle3AB830Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16D360[];
extern u8 D_16D424[];

void func_003D60E0(void* object0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003AB830(Battle3AB830Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16D360;
        self->unk40 = (s32)D_16D424;
        func_003D60E0(self, 0);

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

struct Battle3AB8A0Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16CF00[];
extern u8 D_16CFC4[];
extern u8 D_16CFE0[];
extern u8 D_16D0A4[];
extern u8 D_16D0C0[];
extern u8 D_16D184[];

void func_003D59A0(s32 value0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003AB8A0(Battle3AB8A0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16CF00;
        self->unk40 = (s32)D_16CFC4;

        if (self != 0)
        {
            self->unk00 = (s32)D_16CFE0;
            self->unk40 = (s32)D_16D0A4;

            if (self != 0)
            {
                self->unk00 = (s32)D_16D0C0;
                self->unk40 = (s32)D_16D184;
                func_003D59A0((s32)self, 0);
            }
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

s32 func_003AB950(u8* object)
{
    return *(u32*)(object + 0x14) != 0;
}

struct Battle3AB960Object
{
    s32 unk00;
    u8 unk04[0x59C];
    s32 unk5a0;
    u8 unk5a4[0x4];
    s32 unk5a8;
    s32 unk5ac;
    u8 unk5b0[0x558];
    s32 unkb08;
};

extern u8 D_16EFB0[];
extern u8 D_16F050[];
extern u8 D_16F060[];
extern u8 D_16F078[];
extern u8 D_16F098[];
extern u8 D_16DD20[];
extern u8 D_16DDC0[];
extern u8 D_16DDD0[];
extern u8 D_16DDE8[];
extern u8 D_16DE08[];

void func_0046B4A0(void* object0, s16 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003AB960(Battle3AB960Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16EFB0;
        self->unk5a0 = (s32)D_16F050;
        self->unk5a8 = (s32)D_16F060;
        self->unk5ac = (s32)D_16F078;
        self->unkb08 = (s32)D_16F098;

        if (self != 0)
        {
            self->unk00 = (s32)D_16DD20;
            self->unk5a0 = (s32)D_16DDC0;
            self->unk5a8 = (s32)D_16DDD0;
            self->unk5ac = (s32)D_16DDE8;
            self->unkb08 = (s32)D_16DE08;
            func_0046B4A0(self, 0);
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

class Battle3ABA30Object2;

struct Battle3ABA30Object3
{
    s32 unk00;
    Battle3ABA30Object2* unk04;
    u8 unk08;
    u8 unk09[0x3];
    s32 unk0c;
};

struct Battle3ABA30ObjectBase
{
    u8 unk00[0x18];
};

class Battle3ABA30Object : public Battle3ABA30ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();
};

class Battle3ABA30Object2
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_16EF90[];
extern u8 D_15EDA0[];

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003ABA30(Battle3ABA30Object3* self, s16 value)
{
    if (self != 0)
    {
        self->unk0c = (s32)D_16EF90;
        void* state = (void*)self->unk00;

        if (state != 0)
        {
            lib_image_model_release((LibImageModel*)state);
            ((Battle3ABA30Object*)(self->unk00 + 0xAF0))->func_slot0C();
        }

        if (self->unk08 != 0)
        {
            Battle3ABA30Object2* target = self->unk04;

            if (target != 0)
            {
                target->func_slot08(1);
            }

            self->unk04 = 0;
        }
        else
        {
            Battle3ABA30Object2* target2 = self->unk04;

            if (target2 != 0)
            {
                target2->func_slot08(1);
            }

            self->unk04 = 0;
        }

        FlushCache(0);

        if (self != 0)
        {
            self->unk0c = (s32)D_15EDA0;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3ABB20Object
{
    s32 unk00;
    u8 unk04[0x3C];
    s32 unk40;
};

extern u8 D_16D1A0[];
extern u8 D_16D264[];
extern u8 D_16D280[];
extern u8 D_16D344[];
extern u8 D_16D360[];
extern u8 D_16D424[];

void func_003D60E0(void* object0, s32 value1);

void func_004350C0(void* object0);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003ABB20(Battle3ABB20Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16D1A0;
        self->unk40 = (s32)D_16D264;

        if (self != 0)
        {
            self->unk00 = (s32)D_16D280;
            self->unk40 = (s32)D_16D344;

            if (self != 0)
            {
                self->unk00 = (s32)D_16D360;
                self->unk40 = (s32)D_16D424;
                func_003D60E0(self, 0);
            }
        }

        if (value > 0)
        {
            func_004350C0(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003ABBD0);

void func_003ABBD0(void* object0);

void func_003AC250(void* self)
{
    u32 stack = ee_use_scratchpad_stack();
    func_003ABBD0(self);
    ee_restore_stack(stack);
}

class Battle3AC290Object;

struct Battle3AC290Object2
{
    u8 unk00[0xA80];
    Battle3AC290Object* unka80;
};

class Battle3AC290Object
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

    virtual s32 func_slotC0();
};

void func_003AC250(void* object0);

void func_003ABBD0(void* object0);

void func_003AC290(Battle3AC290Object2* self)
{
    Battle3AC290Object* target = self->unka80;

    if (target != 0 && target->func_slotC0() != 0)
    {
        if (D_1B6468->unk2c_bits.bit3 == 0)
        {
            D_1B6468->unk2c_bits.bit3 = 1;
            func_003AC250(self);
            D_1B6468->unk2c_bits.bit3 = 0;
            return;
        }

        func_003ABBD0(self);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003AC340);

struct Battle3AC3F0Object7;
struct Battle3AC3F0Object3;
struct Battle3AC3F0Object4;
struct Battle3AC3F0Object6;

class Battle3AC3F0Object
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

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4);

    u8 unk04[0x4C];
    Battle3AC3F0Object6* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x10];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    s32 unk338;
    u8 unk33c[0x5D];
    s8 unk399;
    u8 unk39a[0x5];
    s8 unk39f;
    u8 unk3a0[0x1];
    s8 unk3a1;
    s8 unk3a2;
    u8 unk3a3[0xB5];
    u8 unk458;
};

struct Battle3AC3F0Object5
{
    void* unk00;
    s32 unk04;
    s32 unk08;
    Battle3AC3F0Object7* unk0c;
    Battle3AC3F0Object3* unk10;
    Battle3AC3F0Object4* unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    u8 unk30;
};

struct Battle3AC3F0Object2Base
{
    u8 unk00[0x18];
};

class Battle3AC3F0Object2 : public Battle3AC3F0Object2Base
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

struct Battle3AC3F0Object7
{
    FieldVec4A unk00;
};

struct Battle3AC3F0Object3
{
    FieldVec4A unk00;
};

struct Battle3AC3F0Object4
{
    FieldVec4A unk00;
};

struct Battle3AC3F0Object6
{
    u8 unk00[0x7C];
    s32 unk7c;
};

s32 func_003B3430(void* object0);

s32 func_001F24C0(void* object0, s32 value1);

s32 func_00243E90(void* object0, void* object1, s32 value2, s32 value3);

s32 func_00243E00(void* object0, s32 value1, s32 value2);

void* func_003AC3F0(Battle3AC3F0Object5* self)
{
    s32 result2;
    s32 result3;
    Battle3AC3F0Object* target3 = (Battle3AC3F0Object*)operator new(0x460, 0);

    if (target3 != 0)
    {
        target3 = (Battle3AC3F0Object*)func_003B3430(target3);
    }

    if (target3 != 0)
    {
        target3->unk334 = self->unk24;
        target3->unk338 = self->unk20;
        ((Battle3AC3F0Object2*)&target3->unk290)->func_slot2C();
        target3->unk60 = self->unk0c->unk00;
        Battle3AC3F0Object3* target = self->unk10;

        if (target != 0)
        {
            target3->unk2b0 = target->unk00;
            target3->unk3a2 = 0;
        }

        Battle3AC3F0Object4* target2 = self->unk14;

        if (target2 != 0)
        {
            target3->unk90 = target2->unk00;
        }

        s32 value1c = self->unk1c;

        if (value1c > 0)
        {
            target3->unk399 = value1c;
        }

        s32 value18 = self->unk18;
        s32 state3 = 2;

        if (value18 != 0)
        {
            state3 = 4;
            target3->unk50->unk7c = value18;
        }

        void* state = self->unk00;

        if (state != 0)
        {
            result2 = func_001F24C0(state, self->unk04);
            result3 = func_001F24C0(self->unk00, self->unk08);
        }
        else
        {
            result2 = self->unk04;
            result3 = self->unk08;
        }

        u8 value30 = self->unk30;
        target3->unk458 = value30;
        target3->unk39f = 1;
        target3->unk3a1 = 1;
        u8 state2 = 1;

        if (target3->func_slot54(result2, result3, 0, 0, value30) & 0xFF)
        {
            void* valueb4 = D_1B6468->unk18->unkb4;
            s32 result = func_00243E90(valueb4, target3, 1, state3);

            if (result >= 0)
            {
                target3->unk298 = 3;
                target3->unk29c = 0;
                target3->unk290 = state3;
                state2 = 0;
                target3->unk294 = result;
                self->unk2a = state3;
                self->unk28 = result;
                self->unk2c = func_00243E00(valueb4, state3, result);
            }
        }

        if (!!state2)
        {
            target3->func_slot10();
            target3 = 0;
            FlushCache(0);
        }
    }

    return target3;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003AC5F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003AC860);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003AC8D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003ACB20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003ACB90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003ACC50);

class Battle3ACD10Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

};

struct Battle3ACD10ObjectBase
{
    u8 unk00[0xC];
    Battle3ACD10Object2* unk0c;
    u8 unk10[0x1EC];
    s8 unk1fc;
    u8 unk1fd[0x3];
};

class Battle3ACD10Object : public Battle3ACD10ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);

};

s32 func_002634F0(void* object0);

void func_002631D0(void* object0, void* object1);

s32 func_00262920(void* object0, void* object1);

void* func_003ACD10(Battle3ACD10Object2* self, void* object, s32 value)
{
    if (object == 0)
    {
        if (value != 0)
        {
            self->func_slot10();
        }

        FlushCache(0);
        return 0;
    }

    Battle3ACD10Object* target = (Battle3ACD10Object*)operator new(0x204, 0);

    if (target != 0)
    {
        target = (Battle3ACD10Object*)func_002634F0(target);
    }

    if (target != 0)
    {
        func_002631D0(target, object);

        if (self != 0)
        {
            target->unk0c = self;
            target->unk1fc = value;
        }
        else
        {
            target->unk0c = 0;
            target->unk1fc = 0;
        }

        if (func_00262920(D_1B6468->unk18->unkb8, target) == 0)
        {
            if (target != 0)
            {
                target->func_slot0C(1);
            }

            target = 0;
            FlushCache(0);
        }
    }
    else
    {
        if (value != 0)
        {
            self->func_slot10();
        }

        FlushCache(0);
    }

    return target;
}

struct Battle3ACE50ObjectBase
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x1EC];
    s8 unk1fc;
    u8 unk1fd[0x3];
};

class Battle3ACE50Object : public Battle3ACE50ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);
};

s32 func_002634F0(void* object0);

void func_002631D0(void* object0, void* object1);

s32 func_00262920(void* object0, void* object1);

void* func_003ACE50(BattleEnemyActor* self, void* object)
{
    if (object == 0)
    {
        return 0;
    }

    Battle3ACE50Object* target = (Battle3ACE50Object*)operator new(0x204, 0);

    if (target != 0)
    {
        target = (Battle3ACE50Object*)func_002634F0(target);
    }

    if (target != 0)
    {
        func_002631D0(target, object);

        if (self != 0)
        {
            target->unk0c = (s32)self->sound_emitter;
            target->unk1fc = 0;
        }
        else
        {
            target->unk0c = 0;
            target->unk1fc = 0;
        }

        if (func_00262920(D_1B6468->unk18->unkb8, target) == 0)
        {
            if (target != 0)
            {
                target->func_slot0C(1);
            }

            target = 0;
            FlushCache(0);
        }
    }

    return target;
}

struct Battle3ACF40ObjectBase
{
    u8 unk00[0x8];
    s32 unk08;
    u8 unk0c[0x1F4];
};

class Battle3ACF40Object : public Battle3ACF40ObjectBase
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);

};

s32 func_002634F0(void* object0);

void func_002631D0(void* object0, void* object1);

s32 func_00262920(void* object0, void* object1);

void* func_003ACF40(void* self, void* object)
{
    if (object == 0)
    {
        return 0;
    }

    Battle3ACF40Object* target = (Battle3ACF40Object*)operator new(0x204, 0);

    if (target != 0)
    {
        target = (Battle3ACF40Object*)func_002634F0(target);
    }

    if (target != 0)
    {
        func_002631D0(target, object);
        target->unk08 = (s32)self;

        if (func_00262920(D_1B6468->unk18->unkb8, target) == 0)
        {
            if (target != 0)
            {
                target->func_slot0C(1);
            }

            target = 0;
            FlushCache(0);
        }
    }

    return target;
}

struct Battle3AD010Object;
class Battle3AD010Object5;
struct Battle3AD010Object3;

struct Battle3AD010Object4
{
    u8 unk00[0x3E4];
    Battle3AD010Object* unk3e4;
};

struct Battle3AD010Object
{
    u8 unk00[0xA80];
    Battle3AD010Object5* unka80;
};

class Battle3AD010Object5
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

    virtual s32 func_slot30();
};

struct Battle3AD010Object2
{
    u8 unk00[0x4];
    s32 unk04;
    Battle3AD010Object3* unk08;
};

struct Battle3AD010Object3
{
    s64 unk00;
};

s32 func_003AD010(Battle3AD010Object4* self)
{
    if (self != 0)
    {
        Battle3AD010Object* target3 = self->unk3e4;

        if (target3 != 0)
        {
            Battle3AD010Object2* target = (Battle3AD010Object2*)target3->unka80->func_slot30();

            if (target != 0)
            {
                s32 value4 = target->unk04;
                Battle3AD010Object3* target2 = target->unk08;
                s32 state = 0;

                if (0 < value4)
                {
                loop_4:

                    if (target2->unk00 != 0)
                    {
                        return 1;
                    }

                    state++;
                    target2++;

                    if (state >= value4)
                    {
                        goto block_8;
                    }

                    goto loop_4;
                }
            }
        }
    }

block_8:
    return 0;
}

void* operator new[](u32 size, s32 value);

s32 memcpy_guess(s32 value0, s32 value1, s32 value2);

s32 func_003AD0A0(s32 value, s32 value2)
{
    s32 result = (s32)operator new[](value2 + 0x80, 0);

    if (result != 0)
    {
        memcpy_guess((result + 0x7F) & ~0x7F, value, value2);
    }

    return result;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003AD110);

void func_003AD110(s32 value0);

void func_003AD380(s32 value)
{
    u32 stack = ee_use_scratchpad_stack();
    func_003AD110(value);
    ee_restore_stack(stack);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003AD3C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003AD460);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003AD4F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003AD5A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003AD840);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003ADD30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003ADEB0);

float func_003ADEB0(void* object0, void* object1, s32 value2);

float func_004CC690(float value0);

void func_003ADFB0(void* self, void* object, void* object2, float amount)
{
    FieldVec4A vector;
    clear_vector((LibVector4*)&vector);
    float scale = func_003ADEB0(&vector, object2, 1);
    float result = func_003ADEB0(self, object, 1);

    if (!(result <= scale))
    {
        scale += amount;
        scale = ee_min(scale, result);
    }
    else
    {
        scale -= amount;
        scale = ee_max(scale, result);
    }

    func_004CC690(scale);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003AE050);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003AE190);

struct Battle3AE210Object
{
    u8 unk00[0x950];
    float unk950;
    float unk954;
    u32 unk958;
    float unk95c;
    float unk960;
    u32 unk964;
    float unk968;
};

void func_003AE210(Battle3AE210Object* self, u32 value, u32 value2, float amount, float amount2, float amount3)
{
    self->unk950 = amount;
    s32 state = (value >> 0x18) & 0xFF;
    self->unk958 = value;
    self->unk954 = (float)(u32)state;
    self->unk95c = amount2;
    s32 state2 = (value2 >> 0x18) & 0xFF;
    self->unk964 = value2;
    self->unk960 = (float)(u32)state2;
    self->unk968 = amount3;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003AE2A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003AE940);

struct Battle3AF040ObjectBits59d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

class Battle3AF040Object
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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual u8 func_slot10C();

    virtual u8 func_slot110();

    u8 unk04[0x58C];
    s32 unk590;
    u8 unk594[0x9];
    union
    {
        u8 unk59d;
        Battle3AF040ObjectBits59d unk59d_bits;
    };
    u8 unk59e[0x29E];
    u8 unk83c[306];
    u8 unk96e;
};

s32 func_003AF040(Battle3AF040Object* value)
{
    u8 result;
    value->unk59d_bits.bit1 = 1;
    value->unk59d_bits.bit0 = 1;

    if (value->unk590 == 0)
    {
        value->unk590 = 4;
    }

    if (!(((LibModelBase*)value)->set_resource((LibResourceBuffer*)value->unk83c) & 0xFF))
    {
        return 0;
    }

    if (value->unk96e != 0)
    {
        result = value->func_slot10C();
    }
    else
    {
        result = value->func_slot110();
    }

    if (!(result & 0xFF))
    {
        return 0;
    }

    return 1;
}

class Battle3AF110Object;

struct Battle3AF110Object2
{
    s32 unk00;
    u8 unk04[0x63C];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
    u8 unk83c[228];
    Battle3AF110Object* unk920;
};

class Battle3AF110Object
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_16F0B0[];
extern u8 D_16F164[];
extern u8 D_16F1A8[];
extern u8 D_16E480[];
extern u8 D_16E534[];
extern u8 D_16E578[];

void func_00456010(void* object0, s32 value1);

void func_004A8450(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003AF110(Battle3AF110Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16F0B0;
        self->unk640 = (s32)D_16F164;
        self->unk838 = (s32)D_16F1A8;

        if (self != 0)
        {
            self->unk00 = (s32)D_16E480;
            self->unk640 = (s32)D_16E534;
            self->unk838 = (s32)D_16E578;
            Battle3AF110Object* target = self->unk920;

            if (target != 0)
            {
                if (target != 0)
                {
                    target->func_slot08(1);
                }

                self->unk920 = 0;
                FlushCache(0);
            }

            func_00456010(self->unk83c, -1);
            func_004A8450(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3AF200Object
{
    s32 unk00;
    u8 unk04[0x63C];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
    u8 unk83c[0xE8];
    s32 unk924;
    u8 unk928[0x28];
    s32 unk950;
    s32 unk954;
    s32 unk958;
    s32 unk95c;
    s32 unk960;
    s32 unk964;
    s32 unk968;
    s8 unk96c;
    u8 unk96d;
    s8 unk96e;
};

void func_0039B340(void* object0);

extern u8 D_16F0B0[];

extern u8 D_16F164[];
extern u8 D_16F1A8[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003AF200(Battle3AF200Object* self)
{
    func_0039B340(self);
    self->unk00 = (s32)D_16F0B0;
    self->unk640 = (s32)D_16F164;
    self->unk838 = (s32)D_16F1A8;
    self->unk950 = 0;
    self->unk958 = 0;
    self->unk954 = 0;
    self->unk95c = 0;
    self->unk964 = 0;
    self->unk960 = 0;
    self->unk968 = 0;
    self->unk924 = 0;
    self->unk96c = 0x10;
    self->unk96d = 0xFF;
    self->unk96e = 1;
    return self;
}

class Battle3AF290Object4;

struct Battle3AF290Object2
{
    u8 unk00[0x58];
    Battle3AF290Object4* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x1B0];
    s32 unk220;
    s32 unk224;
};

class Battle3AF290Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);
};

struct Battle3AF290Object3
{
    float unk00;
    float unk04;
    float unk08;
    s32 unk0c;
};

struct Battle3AF290Object
{
    u8 unk00[0x780];
    u8 unk780[120064];
    u8 unk1dc80[1];
};

u8 func_003B3C00(void* object0, void* object1, s32 value2, s32 value3);

float func_00270810(void* object0, void* object1);

float func_00270480(void* object0, s32 value1);

s32 func_003AF290(Battle3AF290Object2* self, Battle3AF290Object* object, s32 value, s32 value2)
{
    FieldVec4A vector;
    Battle3AF290Object3 data;

    if (func_003B3C00(self, object, value, value2) == 0)
    {
        return 0;
    }

    clear_vector((LibVector4*)&vector);
    vector.w = 1.0f;
    vector.y = 10000.0f;
    self->unk60 = vector;
    self->unk58->func_slot20((s32)&vector);
    data.unk00 = 1.0f;
    data.unk04 = 1.0f;
    data.unk08 = 1.0f;
    data.unk0c = 0;
    func_00270810(self, &data);
    func_00270480(self, 2);
    self->unk220 = (s32)object->unk780;
    self->unk224 = (s32)object->unk1dc80;
    return 1;
}

u32 func_003AF360(void* object)
{
    u32* table = *(u32**)object;
    return table[0x220 / 4];
}

struct Battle3AF370Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

extern u8 D_16F230[];

float func_002440D0(void* object0, s32 value1, s32 value2);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003AF370(Battle3AF370Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk08 = (s32)D_16F230;
        s32 value4 = self->unk04;

        if (value4 >= 0)
        {
            func_002440D0(D_1B6468->unk18->unkb4, 2, value4);
            self->unk00 = 0;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

class Battle3AF3F0Object;

struct Battle3AF3F0Object2
{
    Battle3AF3F0Object* unk00;
    s32 unk04;
    s32 unk08;
};

class Battle3AF3F0Object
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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
};

struct Battle3AF3F0Object3
{
    u8 unk00[0x8];
};

extern u8 D_16F230[];

void func_00271160(void* object0);

void func_003B60D0(void* object0);

extern u8 D_16F5E0[];
extern u8 D_16F600[];
extern u8 D_16F1D0[];
extern u8 D_16F1F0[];

void func_001F2520(void* object0, void* object1);

s32 func_001F24C0(void* object0, s32 value1);

s32 func_00243E70(void* object0, void* object1, s32 value2, s32 value3);

struct Battle3AF3F0ObjectLayout
{
    s32 unk00;
    u8 unk04[0xCC];
    u8 unkd0[24];
    s32 unke8;
    u8 unkec[0x144];
};

struct Battle3AF3F0ObjectLayoutInit : Battle3AF3F0ObjectLayout
{
    Battle3AF3F0ObjectLayoutInit()
    {
        func_00271160(this);
    }

    ~Battle3AF3F0ObjectLayoutInit();
};

struct Battle3AF3F0ObjectLayoutMade : Battle3AF3F0ObjectLayoutInit
{
    Battle3AF3F0ObjectLayoutMade()
    {
        func_003B60D0(unkd0);
        unk00 = (s32)D_16F5E0;
        unke8 = (s32)D_16F600;
        unk00 = (s32)D_16F1D0;
        unke8 = (s32)D_16F1F0;
    }
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003AF3F0(Battle3AF3F0Object2* self)
{
    Battle3AF3F0Object3 data;
    self->unk08 = (s32)D_16F230;
    self->unk04 = -1;
    Battle3AF3F0Object* target = (Battle3AF3F0Object*)new (0) Battle3AF3F0ObjectLayoutMade;

    if (target != 0)
    {
        func_001F2520(&data, D_1B6468->unk68->unk84);

        if (target->func_slot50(func_001F24C0(&data, 0), 0, 0) & 0xFF)
        {
            s32 result = func_00243E70(D_1B6468->unk18->unkb4, target, 1, 2);

            if (result >= 0)
            {
                self->unk00 = target;
                self->unk04 = result;
            }
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003AF510);

struct Battle3AF9B0ObjectBits59d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

class Battle3AF9B0Object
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

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual u8 func_slot10C();

    u8 unk04[0x58C];
    s32 unk590;
    u8 unk594[0x9];
    union
    {
        u8 unk59d;
        Battle3AF9B0ObjectBits59d unk59d_bits;
    };
    u8 unk59e[0x29E];
    u8 unk83c[1];
};

s32 func_003AF9B0(Battle3AF9B0Object* self)
{
    self->unk59d_bits.bit1 = 1;
    self->unk59d_bits.bit0 = 1;

    if (self->unk590 == 0)
    {
        self->unk590 = 4;
    }

    if (!(((LibModelBase*)self)->set_resource((LibResourceBuffer*)self->unk83c) & 0xFF))
    {
        return 0;
    }

    return (self->func_slot10C() & 0xFF) != 0;
}

class Battle3AFA50Object;

struct Battle3AFA50Object2
{
    s32 unk00;
    u8 unk04[0x63C];
    s32 unk640;
    u8 unk644[0x1F4];
    s32 unk838;
    u8 unk83c[228];
    Battle3AFA50Object* unk920;
};

class Battle3AFA50Object
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_16F240[];
extern u8 D_16F2F4[];
extern u8 D_16F338[];
extern u8 D_16E480[];
extern u8 D_16E534[];
extern u8 D_16E578[];

void func_00456010(void* object0, s32 value1);

void func_004A8450(void* object0, s16 value1);

void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_003AFA50(Battle3AFA50Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16F240;
        self->unk640 = (s32)D_16F2F4;
        self->unk838 = (s32)D_16F338;

        if (self != 0)
        {
            self->unk00 = (s32)D_16E480;
            self->unk640 = (s32)D_16E534;
            self->unk838 = (s32)D_16E578;
            Battle3AFA50Object* target = self->unk920;

            if (target != 0)
            {
                if (target != 0)
                {
                    target->func_slot08(1);
                }

                self->unk920 = 0;
                FlushCache(0);
            }

            func_00456010(self->unk83c, -1);
            func_004A8450(self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle3AFB40Object
{
    u8 unk00[0x820];
    s32 unk820[1];
};

s32 func_003AFB40(Battle3AFB40Object* self, s32 value, s16 value2)
{
    return self->unk820[value2];
}

struct Battle3AFB60Object;

struct Battle3AFB60Object2
{
    u8 unk00[0x820];
    Battle3AFB60Object* unk820[1];
};

struct Battle3AFB60Object
{
    u8 unk00[0x14];
    s32 unk14;
};

struct Battle3AFB60Object3
{
    s32 unk00;
};

s32 func_003AFB60(Battle3AFB60Object2* self, s32 value, s16 value2, Battle3AFB60Object3* object)
{
    Battle3AFB60Object* target = self->unk820[value2];

    if (target != 0)
    {
        object->unk00 = (s32)target + target->unk14;
        return ((LibTextureCache*)g_texture_cache)->acquire_clut((struct LibImageHeader*)target, value2, 1);
    }

    return 0;
}

struct Battle3AFBD0Object
{
    u8 unk00[0x28];
    float unk28;
    float unk2c;
    u8 unk30[0x18];
    s32 unk48;
    float unk4c;
    float unk50;
    u8 unk54[0x1];
    u8 unk55;
    s8 unk56;
    u8 unk57[0x9];
    float unk60;
    u8 unk64[0x4];
    float unk68;
    float unk6c;
    float unk70;
    u8 unk74;
};

float func_003B0060(void* object0, float value1);

float func_003B02D0(float value0, float value1, float value2);

void func_003AFBD0(Battle3AFBD0Object* self)
{
    if (has_missing_bits(D_1B6468->unk68->unk02, self->unk55) == 0)
    {
        switch (self->unk74)
        {
            case 0:
                func_003B0060(self, self->unk70);
                float scale = self->unk50 + g_frame_ticks;
                self->unk50 = scale;

                if (!(scale < self->unk60))
                {
                    self->unk74++;
                    return;
                }

                break;
            case 1:
                float scale2 = self->unk50 + g_frame_ticks;
                self->unk50 = scale2;

                if (!(scale2 < self->unk6c))
                {
                    self->unk48 = 0x3FC90FDB;
                    self->unk4c = self->unk28;
                    self->unk74++;
                    return;
                }

                break;
            case 2:
                func_003B02D0(self->unk68, 0.0f, self->unk6c);
                float scale3 = self->unk50 + g_frame_ticks;
                self->unk50 = scale3;

                if (!(scale3 < self->unk2c))
                {
                    self->unk56 = 1;
                }

                break;
        }
    }
}

struct Battle3AFCF0Object
{
    u8 unk00[0x2C];
    float unk2c;
    u8 unk30[0x20];
    float unk50;
    u8 unk54[0x1];
    u8 unk55;
    s8 unk56;
    u8 unk57[0x9];
    float unk60;
};

float func_003AFDF0(void* object0, float value1);

void func_003AFCF0(Battle3AFCF0Object* self)
{
    if (has_missing_bits(D_1B6468->unk68->unk02, self->unk55) == 0)
    {
        func_003AFDF0(self, self->unk60);
        float scale = self->unk50 + g_frame_ticks;
        self->unk50 = scale;

        if (!(scale < self->unk2c))
        {
            self->unk56 = 1;
        }
    }
}

struct Battle3AFD70Object
{
    u8 unk00[0x2C];
    float unk2c;
    u8 unk30[0x20];
    float unk50;
    u8 unk54[0x1];
    u8 unk55;
    s8 unk56;
    u8 unk57[0x9];
    float unk60;
};

float func_003B0060(void* object0, float value1);

void func_003AFD70(Battle3AFD70Object* self)
{
    if (has_missing_bits(D_1B6468->unk68->unk02, self->unk55) == 0)
    {
        func_003B0060(self, self->unk60);
        float scale = self->unk50 + g_frame_ticks;
        self->unk50 = scale;

        if (!(scale < self->unk2c))
        {
            self->unk56 = 1;
        }
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003AFDF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003B0060);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003B02D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_003A1210", func_003B06B0);
